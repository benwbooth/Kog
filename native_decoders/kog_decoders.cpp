/*
 * Kog Unified In-Process Native Audio Engine (libkog_decoders.so)
 * Pure C/C++, ZERO fork(), ZERO zombies, real-time PipeWire/PulseAudio streaming
 * with live volume, mute, 10-band biquad EQ, instant pause/resume, instant seek,
 * archive extraction (7z/zip/rar/rsn with sibling sidecar/library preservation),
 * and full format coverage across:
 *   - libvgm (.vgm, .vgz, .s98, .dro, .gym) — VGM v1.00..v1.71 + gzipped VGZ
 *   - libgme.so.0 (.spc, .nsf, .nsfe, .gbs, .hes, .kss, .ay, .sap)
 *   - libupse (.psf, .minipsf)
 *   - mgba + psflib (.gsf, .minigsf)
 *   - melonds + psflib (.2sf, .mini2sf)
 *   - lazyusf2 + psflib (.usf, .miniusf)
 *   - highly-theoretical + psflib (.ssf, .minissf, .dsf, .minidsf)
 *   - highly-quixotic + psflib (.qsf, .miniqsf)
 *   - sseqplayer + psflib (.ncsf, .minincsf)
 *   - Play! (.psf2, .minipsf2) [when KOG_HAS_PSF2]
 *   - vgmstream (.xa, .dvi, .brstm, .adx, .dsp, .hca, .wem, .fsb, .bcstm, .bfstm, .strm, .genh, .mib, .gms, etc.)
 *   - libsidplayfp (.sid, .psid, .rsid) [when KOG_HAS_SID]
 *   - Nuked SC-55 (.mid, .midi, .rmi, .kar with Roland SC-55 ROMs) + libADLMIDI fallback (.xmi, .mus, .mid)
 *   - libopenmpt.so.0 (.mod, .xm, .it, .s3m, .mptm, .stm, .mtm, .669, .med, .okt)
 */

#include "kog_decoders.h"

#include <algorithm>
#include <array>
#include <atomic>
#include <cctype>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <filesystem>
#include <fstream>
#include <limits>
#include <memory>
#include <mutex>
#include <sstream>
#include <string>
#include <thread>
#include <unistd.h>
#include <vector>

#include <zlib.h>

#ifdef KOG_HAS_FFMPEG
extern "C" {
#include <libavformat/avformat.h>
#include <libavcodec/avcodec.h>
#include <libswresample/swresample.h>
#include <libavutil/channel_layout.h>
#include <libavutil/dict.h>
#include <libavutil/log.h>
#include <libavutil/samplefmt.h>
}
#endif

/* ── Native Bridge Headers ── */
#ifndef KOG_EMBEDDED
#define KOG_EMBEDDED 1
#endif
#include "inspection.h"
#include "kog_libvgm.h"
#include "vgmstream_bridge.h"
#include "gsf_bridge.h"
#include "usf_bridge.h"
#include "sdsf_bridge.h"
#include "ncsf_bridge.h"
#include "qsf_bridge.h"
#ifdef KOG_HAS_SID
#include "sid_bridge.h"
#endif
#include "adlmidi.h"

/* Nuked SC-55 core headers */
#include "audio.h"
#include "emu.h"
#include "pcm.h"
#include "rom_loader.h"

extern "C" {
#include "upse.h"
void kog_upse_disable_stop(upse_module_t *module);

int kog_twosf_embedded_run(const char *path, uint64_t start_frame,
                           uint32_t length_ms, uint32_t fade_ms,
                           intptr_t descriptor, char *error,
                           size_t error_capacity) noexcept;

#ifdef KOG_HAS_PSF2
int kog_psf2_embedded_run(const char *path, uint64_t start_frame,
                          uint32_t length_ms, uint32_t fade_ms,
                          intptr_t descriptor, char *error,
                          size_t error_capacity) noexcept;
#endif
}

namespace fs = std::filesystem;

/* ── Embedded Helper Hooks ── */
static std::atomic<bool> g_decoder_cancelled{false};

extern "C" bool kog_decoder_cancelled(void) {
    return g_decoder_cancelled.load(std::memory_order_relaxed);
}

extern "C" bool kog_inspection_enabled(void) {
    return false;
}

extern "C" void kog_inspection_publish(double, const KogVoice *, size_t) {}

/* ── Utilities ── */
static std::string to_lower_ascii(std::string s) {
    for (char &c : s) {
        if (c >= 'A' && c <= 'Z') c = static_cast<char>(c - 'A' + 'a');
    }
    return s;
}

static std::string strip_trailing_subsong_digits(const std::string &s) {
    auto hash_pos = s.find_last_of('#');
    if (hash_pos == std::string::npos || hash_pos + 1 >= s.size()) return s;
    for (size_t i = hash_pos + 1; i < s.size(); ++i) {
        if (s[i] < '0' || s[i] > '9') return s;
    }
    return s.substr(0, hash_pos);
}

static std::string path_extension_lower(const std::string &path) {
    std::string p = path;
    auto sep = p.find(" :: ");
    if (sep != std::string::npos) {
        p = p.substr(sep + 4);
    }
    p = strip_trailing_subsong_digits(p);
    auto slash = p.find_last_of("/\\");
    std::string base = (slash == std::string::npos) ? p : p.substr(slash + 1);
    auto dot = base.find_last_of('.');
    if (dot == std::string::npos) return "";
    return to_lower_ascii(base.substr(dot));
}

static std::string path_ext_no_dot(const std::string &path) {
    std::string e = path_extension_lower(path);
    if (!e.empty() && e[0] == '.') return e.substr(1);
    return e;
}

static bool read_file_bytes(const std::string &path, std::vector<uint8_t> &out, size_t max_bytes = 256u * 1024u * 1024u) {
    std::ifstream in(path, std::ios::binary | std::ios::ate);
    if (!in) return false;
    auto sz = in.tellg();
    if (sz <= 0 || static_cast<uint64_t>(sz) > max_bytes) return false;
    out.resize(static_cast<size_t>(sz));
    in.seekg(0, std::ios::beg);
    return static_cast<bool>(in.read(reinterpret_cast<char *>(out.data()), sz));
}

static bool gunzip_if_needed(const std::vector<uint8_t> &in, std::vector<uint8_t> &out) {
    if (in.size() >= 2 && in[0] == 0x1F && in[1] == 0x8B) {
        z_stream zs{};
        zs.next_in = const_cast<Bytef *>(in.data());
        zs.avail_in = static_cast<uInt>(in.size());
        if (inflateInit2(&zs, 16 + MAX_WBITS) != Z_OK) return false;
        out.clear();
        std::array<uint8_t, 32768> buf{};
        int rc = Z_OK;
        while (rc == Z_OK) {
            zs.next_out = buf.data();
            zs.avail_out = static_cast<uInt>(buf.size());
            rc = inflate(&zs, Z_NO_FLUSH);
            size_t got = buf.size() - zs.avail_out;
            if (out.size() + got > 128u * 1024u * 1024u) {
                inflateEnd(&zs);
                return false;
            }
            out.insert(out.end(), buf.begin(), buf.begin() + static_cast<ptrdiff_t>(got));
        }
        inflateEnd(&zs);
        return (rc == Z_STREAM_END || (rc == Z_BUF_ERROR && !out.empty()));
    }
    out = in;
    return true;
}

static bool read_exact_fd(int fd, void *dst, size_t n) {
    uint8_t *p = static_cast<uint8_t *>(dst);
    size_t done = 0;
    while (done < n) {
        ssize_t r = ::read(fd, p + done, n - done);
        if (r < 0) {
            if (errno == EINTR) continue;
            return false;
        }
        if (r == 0) return false;
        done += static_cast<size_t>(r);
    }
    return true;
}

static uint32_t rd_u32_le(const uint8_t *p) {
    return static_cast<uint32_t>(p[0]) |
           (static_cast<uint32_t>(p[1]) << 8) |
           (static_cast<uint32_t>(p[2]) << 16) |
           (static_cast<uint32_t>(p[3]) << 24);
}

static uint64_t rd_u64_le(const uint8_t *p) {
    return static_cast<uint64_t>(rd_u32_le(p)) |
           (static_cast<uint64_t>(rd_u32_le(p + 4)) << 32);
}

/* ── Dynamic Library Loader (NixOS / BenOS store aware) ── */
static std::mutex g_dl_mutex;
static bool g_stores_scanned = false;
static std::vector<std::string> g_ben_entries;
static std::vector<std::string> g_nix_entries;

static void scan_store_once() {
    if (g_stores_scanned) return;
    g_stores_scanned = true;
    auto scan = [](const char *dir, std::vector<std::string> &out) {
        DIR *d = opendir(dir);
        if (!d) return;
        while (struct dirent *e = readdir(d)) {
            if (e->d_name[0] == '.') continue;
            std::string nm(e->d_name);
            if (nm.size() > 4 && nm.compare(nm.size() - 4, 4, ".drv") == 0) continue;
            out.push_back(std::move(nm));
        }
        closedir(d);
    };
    scan("/ben/store", g_ben_entries);
    scan("/nix/store", g_nix_entries);
}

static void *dlopen_store(const std::vector<std::string> &names,
                          const std::vector<std::string> &tokens) {
    std::lock_guard<std::mutex> lk(g_dl_mutex);
    for (const auto &nm : names) {
        if (void *h = dlopen(nm.c_str(), RTLD_NOW | RTLD_LOCAL)) return h;
        std::string sys = "/run/current-system/sw/lib/" + nm;
        if (fs::exists(sys)) {
            if (void *h = dlopen(sys.c_str(), RTLD_NOW | RTLD_LOCAL)) return h;
        }
    }
    scan_store_once();
    for (const auto &ent : g_ben_entries) {
        bool hit = false;
        for (const auto &tok : tokens) {
            if (ent.find(tok) != std::string::npos) { hit = true; break; }
        }
        if (!hit) continue;
        for (const auto &nm : names) {
            std::string cand = "/ben/store/" + ent + "/lib/" + nm;
            if (fs::exists(cand)) {
                if (void *h = dlopen(cand.c_str(), RTLD_NOW | RTLD_LOCAL)) return h;
            }
        }
    }
    for (const auto &ent : g_nix_entries) {
        bool hit = false;
        for (const auto &tok : tokens) {
            if (ent.find(tok) != std::string::npos) { hit = true; break; }
        }
        if (!hit) continue;
        for (const auto &nm : names) {
            std::string cand = "/nix/store/" + ent + "/lib/" + nm;
            if (fs::exists(cand)) {
                if (void *h = dlopen(cand.c_str(), RTLD_NOW | RTLD_LOCAL)) return h;
            }
        }
    }
    return nullptr;
}

/* ── Runtime-loaded PulseAudio Simple API (PipeWire / PulseAudio) ── */
struct pa_sample_spec_compat {
    int format;       /* PA_SAMPLE_S16LE = 3 */
    uint32_t rate;
    uint8_t channels;
};
struct pa_buffer_attr_compat {
    uint32_t maxlength;
    uint32_t tlength;
    uint32_t prebuf;
    uint32_t minreq;
    uint32_t fragsize;
};

struct PulseApi {
    void *handle = nullptr;
    void *(*simple_new)(const char *server, const char *name, int dir, const char *dev,
                        const char *stream_name, const pa_sample_spec_compat *ss,
                        const void *map, const pa_buffer_attr_compat *attr, int *error) = nullptr;
    int (*simple_write)(void *s, const void *data, size_t bytes, int *error) = nullptr;
    int (*simple_drain)(void *s, int *error) = nullptr;
    int (*simple_flush)(void *s, int *error) = nullptr;
    void (*simple_free)(void *s) = nullptr;

    bool init() {
        if (handle) return simple_new && simple_write && simple_free;
        handle = dlopen_store({"libpulse-simple.so.0", "libpulse-simple.so"},
                              {"pulseaudio", "libpulseaudio"});
        if (!handle) return false;
        simple_new   = reinterpret_cast<decltype(simple_new)>(dlsym(handle, "pa_simple_new"));
        simple_write = reinterpret_cast<decltype(simple_write)>(dlsym(handle, "pa_simple_write"));
        simple_drain = reinterpret_cast<decltype(simple_drain)>(dlsym(handle, "pa_simple_drain"));
        simple_flush = reinterpret_cast<decltype(simple_flush)>(dlsym(handle, "pa_simple_flush"));
        simple_free  = reinterpret_cast<decltype(simple_free)>(dlsym(handle, "pa_simple_free"));
        return simple_new && simple_write && simple_free;
    }
};
static PulseApi g_pulse;

/* ── Runtime-loaded libgme.so.0 ── */
struct gme_info_compat {
    int length;
    int intro_length;
    int loop_length;
    int play_length;
    int fade_length;
    int i5, i6, i7, i8, i9, i10, i11, i12, i13, i14, i15;
    const char *system;
    const char *game;
    const char *song;
    const char *author;
    const char *copyright;
    const char *comment;
    const char *dumper;
};

struct GmeApi {
    void *handle = nullptr;
    const char *(*open_file)(const char *path, void **out, int sample_rate) = nullptr;
    const char *(*track_info)(void *emu, gme_info_compat **out, int track) = nullptr;
    void (*free_info)(gme_info_compat *info) = nullptr;
    int (*track_count)(const void *emu) = nullptr;
    int (*voice_count)(const void *emu) = nullptr;
    const char *(*voice_name)(const void *emu, int i) = nullptr;
    const char *(*start_track)(void *emu, int index) = nullptr;
    void (*mute_voices)(void *emu, int mask) = nullptr;
    const char *(*seek)(void *emu, int msec) = nullptr;
    const char *(*play)(void *emu, int count, short *out) = nullptr;
    int (*track_ended)(const void *emu) = nullptr;
    void (*set_fade)(void *emu, int start_msec) = nullptr;
    void (*ignore_silence)(void *emu, int ignore) = nullptr;
    void (*del)(void *emu) = nullptr;

    bool init() {
        if (handle) return open_file && start_track && play && del;
        handle = dlopen_store({"libgme.so.0", "libgme.so"}, {"game-music-emu"});
        if (!handle) return false;
        open_file      = reinterpret_cast<decltype(open_file)>(dlsym(handle, "gme_open_file"));
        track_info     = reinterpret_cast<decltype(track_info)>(dlsym(handle, "gme_track_info"));
        free_info      = reinterpret_cast<decltype(free_info)>(dlsym(handle, "gme_free_info"));
        track_count    = reinterpret_cast<decltype(track_count)>(dlsym(handle, "gme_track_count"));
        voice_count    = reinterpret_cast<decltype(voice_count)>(dlsym(handle, "gme_voice_count"));
        voice_name     = reinterpret_cast<decltype(voice_name)>(dlsym(handle, "gme_voice_name"));
        start_track    = reinterpret_cast<decltype(start_track)>(dlsym(handle, "gme_start_track"));
        mute_voices    = reinterpret_cast<decltype(mute_voices)>(dlsym(handle, "gme_mute_voices"));
        seek           = reinterpret_cast<decltype(seek)>(dlsym(handle, "gme_seek"));
        play           = reinterpret_cast<decltype(play)>(dlsym(handle, "gme_play"));
        track_ended    = reinterpret_cast<decltype(track_ended)>(dlsym(handle, "gme_track_ended"));
        set_fade       = reinterpret_cast<decltype(set_fade)>(dlsym(handle, "gme_set_fade"));
        ignore_silence = reinterpret_cast<decltype(ignore_silence)>(dlsym(handle, "gme_ignore_silence"));
        del            = reinterpret_cast<decltype(del)>(dlsym(handle, "gme_delete"));
        return open_file && start_track && play && del;
    }
};
static GmeApi g_gme;

/* ── Runtime-loaded libopenmpt.so.0 ── */
struct OpenMptApi {
    void *handle = nullptr;
    void *(*create_mem)(const void *data, size_t size, void *logfunc, void *loguser,
                        void *errfunc, void *erruser, int *error, const char **errmsg,
                        const void *ctls) = nullptr;
    void (*destroy)(void *mod) = nullptr;
    double (*get_duration)(void *mod) = nullptr;
    double (*set_pos_sec)(void *mod, double sec) = nullptr;
    const char *(*get_meta)(void *mod, const char *key) = nullptr;
    void (*free_str)(const char *s) = nullptr;
    int32_t (*get_num_ch)(void *mod) = nullptr;
    const char *(*get_ch_name)(void *mod, int32_t idx) = nullptr;
    size_t (*read_float_stereo)(void *mod, int32_t rate, size_t count, float *out) = nullptr;

    bool init() {
        if (handle) return create_mem && destroy && read_float_stereo;
        handle = dlopen_store({"libopenmpt.so.0", "libopenmpt.so"}, {"libopenmpt"});
        if (!handle) return false;
        create_mem        = reinterpret_cast<decltype(create_mem)>(dlsym(handle, "openmpt_module_create_from_memory2"));
        destroy           = reinterpret_cast<decltype(destroy)>(dlsym(handle, "openmpt_module_destroy"));
        get_duration      = reinterpret_cast<decltype(get_duration)>(dlsym(handle, "openmpt_module_get_duration_seconds"));
        set_pos_sec       = reinterpret_cast<decltype(set_pos_sec)>(dlsym(handle, "openmpt_module_set_position_seconds"));
        get_meta          = reinterpret_cast<decltype(get_meta)>(dlsym(handle, "openmpt_module_get_metadata"));
        free_str          = reinterpret_cast<decltype(free_str)>(dlsym(handle, "openmpt_free_string"));
        get_num_ch        = reinterpret_cast<decltype(get_num_ch)>(dlsym(handle, "openmpt_module_get_num_channels"));
        get_ch_name       = reinterpret_cast<decltype(get_ch_name)>(dlsym(handle, "openmpt_module_get_channel_name"));
        read_float_stereo = reinterpret_cast<decltype(read_float_stereo)>(dlsym(handle, "openmpt_module_read_interleaved_float_stereo"));
        return create_mem && destroy && read_float_stereo;
    }
};
static OpenMptApi g_openmpt;

/* ── Runtime-loaded libarchive.so.13 ── */
struct ArchiveApi {
    void *handle = nullptr;
    void *(*read_new)(void) = nullptr;
    int (*support_filter_all)(void *a) = nullptr;
    int (*support_format_all)(void *a) = nullptr;
    int (*open_filename)(void *a, const char *filename, size_t block_size) = nullptr;
    int (*next_header)(void *a, void **entry) = nullptr;
    const char *(*entry_pathname)(void *entry) = nullptr;
    ssize_t (*read_data)(void *a, void *buff, size_t len) = nullptr;
    int (*read_data_skip)(void *a) = nullptr;
    int (*read_free)(void *a) = nullptr;

    bool init() {
        if (handle) return read_new && open_filename && next_header && read_data && read_free;
        handle = dlopen_store({"libarchive.so.13", "libarchive.so"}, {"libarchive"});
        if (!handle) return false;
        read_new           = reinterpret_cast<decltype(read_new)>(dlsym(handle, "archive_read_new"));
        support_filter_all = reinterpret_cast<decltype(support_filter_all)>(dlsym(handle, "archive_read_support_filter_all"));
        support_format_all = reinterpret_cast<decltype(support_format_all)>(dlsym(handle, "archive_read_support_format_all"));
        open_filename      = reinterpret_cast<decltype(open_filename)>(dlsym(handle, "archive_read_open_filename"));
        next_header        = reinterpret_cast<decltype(next_header)>(dlsym(handle, "archive_read_next_header"));
        entry_pathname     = reinterpret_cast<decltype(entry_pathname)>(dlsym(handle, "archive_entry_pathname"));
        read_data          = reinterpret_cast<decltype(read_data)>(dlsym(handle, "archive_read_data"));
        read_data_skip     = reinterpret_cast<decltype(read_data_skip)>(dlsym(handle, "archive_read_data_skip"));
        read_free          = reinterpret_cast<decltype(read_free)>(dlsym(handle, "archive_read_free"));
        return read_new && open_filename && next_header && read_data && read_free;
    }
};
static ArchiveApi g_archive;

/* ── Archive Extraction Helper (with sibling xSF/sidecar extraction & RAII cleanup) ── */
static std::atomic<uint64_t> g_arc_seq{1};

static std::string normalize_arc_member(std::string s) {
    for (char &c : s) if (c == '\\') c = '/';
    while (s.size() >= 2 && s[0] == '.' && s[1] == '/') s.erase(0, 2);
    while (!s.empty() && s[0] == '/') s.erase(0, 1);
    return s;
}

static bool is_sibling_support_ext(const std::string &ext) {
    static const char *kExts[] = {
        ".psflib", ".2sflib", ".gsflib", ".usflib", ".ssflib", ".dsflib",
        ".ncsflib", ".qsflib", ".psf2lib", ".snsflib", ".txth", ".txtp",
        ".bnk", ".ibk", ".rom", ".bin", ".dat", ".str", ".m3u"
    };
    for (const char *e : kExts) {
        if (ext == e) return true;
    }
    return false;
}

static bool is_nested_archive_ext(const std::string &ext) {
    static const char *kExts[] = {
        ".zip", ".7z", ".rar", ".gz", ".tar", ".rsn", ".vgm7z", ".tgz", ".bz2", ".xz"
    };
    for (const char *e : kExts) {
        if (ext == e) return true;
    }
    return false;
}

struct ExtractedFile {
    fs::path temp_dir;
    std::string resolved_path;

    ~ExtractedFile() {
        if (!temp_dir.empty()) {
            std::error_code ec;
            fs::remove_all(temp_dir, ec);
        }
    }

    bool extract_member(const std::string &arc_path,
                        const std::string &want_raw,
                        const fs::path &dest_dir,
                        int depth,
                        std::string &out_resolved,
                        std::string &err) {
        if (depth > 6) {
            err = "Archive nesting depth exceeded: " + want_raw;
            return false;
        }
        std::string want = normalize_arc_member(want_raw);
        if (want.empty()) {
            err = "Empty archive member path";
            return false;
        }
        if (!fs::exists(arc_path)) {
            err = "Archive not found: " + arc_path;
            return false;
        }

        std::string want_dir;
        auto slash = want.find_last_of('/');
        if (slash != std::string::npos) want_dir = want.substr(0, slash + 1);
        std::string want_dir_low = to_lower_ascii(want_dir);
        std::string want_low = to_lower_ascii(want);

        /* Precompute candidate nested archive prefixes (e.g. "inner.mod.zip/inner.mod") */
        struct NestedCand {
            std::string prefix;
            std::string prefix_low;
            std::string rest;
        };
        std::vector<NestedCand> nested_cands;
        for (size_t pos = want.find('/'); pos != std::string::npos; pos = want.find('/', pos + 1)) {
            std::string pref = want.substr(0, pos);
            std::string rest = want.substr(pos + 1);
            if (!pref.empty() && !rest.empty() && is_nested_archive_ext(path_extension_lower(pref))) {
                nested_cands.push_back({pref, to_lower_ascii(pref), rest});
            }
        }

        void *a = g_archive.read_new();
        if (!a) { err = "archive_read_new failed"; return false; }
        if (g_archive.support_filter_all) g_archive.support_filter_all(a);
        if (g_archive.support_format_all) g_archive.support_format_all(a);
        if (g_archive.open_filename(a, arc_path.c_str(), 65536) != 0) {
            g_archive.read_free(a);
            err = "libarchive failed to open: " + arc_path;
            return false;
        }

        std::error_code ec;
        void *entry = nullptr;
        std::string found_path;
        std::string nested_arc_path;
        std::string nested_rest;

        while (g_archive.next_header(a, &entry) == 0) {
            const char *pn = g_archive.entry_pathname ? g_archive.entry_pathname(entry) : nullptr;
            if (!pn) {
                if (g_archive.read_data_skip) g_archive.read_data_skip(a);
                continue;
            }
            std::string cur = normalize_arc_member(pn);
            if (cur.empty() || cur.back() == '/' || cur.find("..") != std::string::npos) {
                if (g_archive.read_data_skip) g_archive.read_data_skip(a);
                continue;
            }
            std::string cur_low = to_lower_ascii(cur);
            bool exact = (cur == want || cur_low == want_low);
            bool nested_hit = false;
            std::string hit_rest;
            if (!exact && nested_arc_path.empty() && !nested_cands.empty()) {
                for (const auto &nc : nested_cands) {
                    if (cur == nc.prefix || cur_low == nc.prefix_low) {
                        nested_hit = true;
                        hit_rest = nc.rest;
                        break;
                    }
                }
            }
            bool sibling = false;
            if (!exact && !nested_hit) {
                std::string cur_ext = path_extension_lower(cur);
                if (is_sibling_support_ext(cur_ext)) {
                    /* Extract sibling support libs in same folder or archive root */
                    if (want_dir.empty() ||
                        cur.rfind(want_dir, 0) == 0 ||
                        cur_low.rfind(want_dir_low, 0) == 0 ||
                        cur.find('/') == std::string::npos) {
                        sibling = true;
                    }
                }
            }
            if (!exact && !nested_hit && !sibling) {
                if (g_archive.read_data_skip) g_archive.read_data_skip(a);
                continue;
            }
            fs::path out_p = dest_dir / cur;
            fs::create_directories(out_p.parent_path(), ec);
            std::ofstream out(out_p, std::ios::binary);
            if (!out) {
                if (g_archive.read_data_skip) g_archive.read_data_skip(a);
                continue;
            }
            std::array<char, 32768> buf{};
            while (true) {
                ssize_t got = g_archive.read_data(a, buf.data(), buf.size());
                if (got <= 0) break;
                out.write(buf.data(), got);
            }
            out.close();
            if (exact) {
                found_path = out_p.string();
            } else if (nested_hit) {
                nested_arc_path = out_p.string();
                nested_rest = std::move(hit_rest);
                /* Inner archive is self-contained; stop scanning potentially huge outer archive */
                break;
            }
        }
        g_archive.read_free(a);

        if (!found_path.empty()) {
            out_resolved = found_path;
            return true;
        }
        if (!nested_arc_path.empty()) {
            fs::path inner_dir = dest_dir / ("_nested_" + std::to_string(depth + 1));
            fs::create_directories(inner_dir, ec);
            if (ec) {
                err = "Failed to create nested archive temp dir";
                return false;
            }
            return extract_member(nested_arc_path, nested_rest, inner_dir, depth + 1, out_resolved, err);
        }
        err = "Member not found in archive: " + want;
        return false;
    }

    bool prepare(const std::string &raw_path, std::string &err) {
        auto sep = raw_path.find(" :: ");
        if (sep == std::string::npos) {
            resolved_path = raw_path;
            return true;
        }
        std::string arc_path = raw_path.substr(0, sep);
        std::string want = raw_path.substr(sep + 4);
        if (!fs::exists(arc_path)) {
            err = "Archive not found: " + arc_path;
            return false;
        }
        if (!g_archive.init()) {
            err = "libarchive.so.13 unavailable for archive playback";
            return false;
        }
        uint64_t id = g_arc_seq.fetch_add(1, std::memory_order_relaxed);
        temp_dir = fs::path("/tmp") / ("kog-arc-" + std::to_string(::getpid()) + "-" + std::to_string(id));
        std::error_code ec;
        fs::create_directories(temp_dir, ec);
        if (ec) {
            err = "Failed to create archive temp dir";
            return false;
        }
        return extract_member(arc_path, want, temp_dir, 0, resolved_path, err);
    }
};

/* ── 10-Band Peaking Biquad Equalizer ── */
struct BiquadBand {
    float b0 = 1.0f, b1 = 0.0f, b2 = 0.0f, a1 = 0.0f, a2 = 0.0f;
    float z1[2] = {0.0f, 0.0f};
    float z2[2] = {0.0f, 0.0f};
    bool active = false;

    void configure(float fs_hz, float f0_hz, float gain_db) {
        if (std::fabs(gain_db) < 0.05f || f0_hz >= fs_hz * 0.45f) {
            active = false;
            b0 = 1.0f; b1 = b2 = a1 = a2 = 0.0f;
            return;
        }
        active = true;
        constexpr float kPi = 3.14159265358979323846f;
        float A = std::pow(10.0f, gain_db / 40.0f);
        float w0 = 2.0f * kPi * f0_hz / fs_hz;
        float cw = std::cos(w0);
        float sw = std::sin(w0);
        float Q = 1.41421356f;
        float alpha = sw / (2.0f * Q);
        float a0 = 1.0f + alpha / A;
        b0 = (1.0f + alpha * A) / a0;
        b1 = (-2.0f * cw) / a0;
        b2 = (1.0f - alpha * A) / a0;
        a1 = (-2.0f * cw) / a0;
        a2 = (1.0f - alpha / A) / a0;
    }

    inline float process(int ch, float x) {
        if (!active) return x;
        float y = b0 * x + z1[ch];
        z1[ch] = b1 * x - a1 * y + z2[ch];
        z2[ch] = b2 * x - a2 * y;
        return y;
    }

    void reset() {
        z1[0] = z1[1] = z2[0] = z2[1] = 0.0f;
    }
};

struct EqProcessor {
    static constexpr float kFreqs[10] = {32, 64, 125, 250, 500, 1000, 2000, 4000, 8000, 16000};
    BiquadBand bands[10];
    bool enabled = false;

    void configure(float sr, bool en, const int32_t gains[10]) {
        enabled = en;
        for (int i = 0; i < 10; ++i) {
            bands[i].configure(sr, kFreqs[i], en ? static_cast<float>(gains[i]) : 0.0f);
        }
    }

    void reset() {
        for (auto &b : bands) b.reset();
    }

    void process_stereo(float *interleaved, size_t frames) {
        if (!enabled) return;
        bool any = false;
        for (const auto &b : bands) if (b.active) { any = true; break; }
        if (!any) return;
        for (size_t i = 0; i < frames; ++i) {
            float l = interleaved[i * 2];
            float r = interleaved[i * 2 + 1];
            for (int bi = 0; bi < 10; ++bi) {
                if (bands[bi].active) {
                    l = bands[bi].process(0, l);
                    r = bands[bi].process(1, r);
                }
            }
            interleaved[i * 2] = l;
            interleaved[i * 2 + 1] = r;
        }
    }
};

/* ── Abstract Decoder Interface ── */
struct DecoderMeta {
    std::string decoder_name;
    std::string title;
    std::string artist;
    std::string album;
    std::string system_name;
    uint32_t sample_rate = 44100;
    uint32_t channels = 2;
    uint64_t total_frames = 0;
    std::vector<std::string> voices;
};

class DecoderBase {
public:
    virtual ~DecoderBase() = default;
    DecoderMeta meta;
    std::unique_ptr<ExtractedFile> archive_guard;

    /* Renders stereo float frames (interleaved L, R). Returns frames rendered, 0 on EOF, <0 on error. */
    virtual int64_t render_stereo(float *out_stereo, size_t frames) = 0;
    /* Seek to target frame; returns true on success. */
    virtual bool seek_frame(uint64_t frame) = 0;
    /* Optional live hardware voice mute mask (bit i = mute voice i). */
    virtual void set_mute_mask(int32_t /*mask*/) {}
};

/* ── 1. libvgm Decoder (.vgm, .vgz, .s98, .dro, .gym) ── */
class LibVgmDecoder final : public DecoderBase {
    kog_libvgm *dec = nullptr;
public:
    ~LibVgmDecoder() override {
        if (dec) kog_libvgm_destroy(dec);
    }

    bool open(const std::string &path, int32_t loop_count, int32_t untimed_secs, std::string &err) {
        std::vector<uint8_t> raw, data;
        if (!read_file_bytes(path, raw)) {
            err = "Failed to read VGM file: " + path;
            return false;
        }
        if (!gunzip_if_needed(raw, data)) {
            err = "Failed to decompress VGZ file: " + path;
            return false;
        }
        char errbuf[256] = {};
        uint32_t loops = (loop_count < 1) ? 2u : static_cast<uint32_t>(loop_count);
        uint32_t limit_ms = (untimed_secs > 0 && loop_count <= 0)
            ? static_cast<uint32_t>(untimed_secs) * 1000u : 0u;
        dec = kog_libvgm_create(data.data(), data.size(), nullptr, 0,
                                44100, loops, limit_ms, 44100 * 4, 44100,
                                errbuf, sizeof(errbuf));
        if (!dec) {
            err = errbuf[0] ? errbuf : "libvgm failed to open file";
            return false;
        }
        meta.decoder_name = "libvgm";
        meta.sample_rate = 44100;
        meta.channels = 2;
        meta.total_frames = kog_libvgm_total_frames(dec);
        if (const char *s = kog_libvgm_title(dec)) meta.title = s;
        if (const char *s = kog_libvgm_artist(dec)) meta.artist = s;
        if (const char *s = kog_libvgm_album(dec)) meta.album = s;
        if (const char *s = kog_libvgm_codec(dec)) meta.system_name = s;
        meta.voices = {"Left", "Right"};
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!dec) return 0;
        size_t got = kog_libvgm_render(dec, out, frames);
        return static_cast<int64_t>(got);
    }

    bool seek_frame(uint64_t frame) override {
        if (!dec) return false;
        return kog_libvgm_seek(dec, frame) == 0;
    }
};

/* ── 2. libgme Decoder (.spc, .nsf, .nsfe, .gbs, .hes, .kss, .ay, .sap) ── */
class GmeDecoder final : public DecoderBase {
    void *emu = nullptr;
    uint64_t pos_frames = 0;
    std::vector<short> tmp;
public:
    ~GmeDecoder() override {
        if (emu && g_gme.del) g_gme.del(emu);
    }

    bool open(const std::string &path, int32_t subsong, int32_t loop_count, int32_t untimed_secs, int32_t mute_mask, std::string &err) {
        if (!g_gme.init()) {
            err = "libgme.so.0 not available";
            return false;
        }
        const char *ge = g_gme.open_file(path.c_str(), &emu, 44100);
        if (ge || !emu) {
            err = ge ? ge : "libgme rejected file";
            return false;
        }
        int tc = g_gme.track_count ? g_gme.track_count(emu) : 1;
        int track_idx = (subsong >= 0 && subsong < tc) ? subsong : 0;
        /* For multi-track GME containers (e.g. HES/NSF/GBS) with no explicit subsong,
         * skip empty/stop slot 0 if it produces pure silence and start at the first audible track. */
        if (subsong < 0 && tc > 1) {
            std::vector<short> probe_buf(44100);
            for (int cand = 0; cand < std::min(tc, 8); ++cand) {
                if (g_gme.start_track(emu, cand) != nullptr) continue;
                if (g_gme.play(emu, static_cast<int>(probe_buf.size()), probe_buf.data()) != nullptr) continue;
                int64_t peak = 0;
                for (short s : probe_buf) {
                    int64_t a = s < 0 ? -static_cast<int64_t>(s) : static_cast<int64_t>(s);
                    if (a > peak) peak = a;
                }
                if (peak > 64) {
                    track_idx = cand;
                    break;
                }
            }
        }
        int32_t dur_ms = (untimed_secs > 0 ? untimed_secs : 180) * 1000;
        if (g_gme.track_info && g_gme.free_info) {
            gme_info_compat *info = nullptr;
            if (g_gme.track_info(emu, &info, track_idx) == nullptr && info) {
                if (info->length > 0) dur_ms = info->length;
                else if (info->intro_length >= 0 && info->loop_length > 0) {
                    int lc = (loop_count < 1) ? 2 : loop_count;
                    dur_ms = info->intro_length + info->loop_length * lc;
                } else if (info->play_length > 0) {
                    dur_ms = info->play_length;
                }
                if (info->system) meta.system_name = info->system;
                if (info->game) meta.album = info->game;
                if (info->song) meta.title = info->song;
                if (info->author) meta.artist = info->author;
                g_gme.free_info(info);
            }
        }
        if (g_gme.voice_count && g_gme.voice_name) {
            int vc = g_gme.voice_count(emu);
            for (int i = 0; i < vc && i < 16; ++i) {
                const char *vn = g_gme.voice_name(emu, i);
                if (vn) meta.voices.emplace_back(vn);
            }
        }
        if (const char *se = g_gme.start_track(emu, track_idx)) {
            err = se;
            return false;
        }
        if (g_gme.set_fade && dur_ms > 0) {
            g_gme.set_fade(emu, dur_ms);
        }
        if (g_gme.mute_voices && mute_mask != 0) {
            g_gme.mute_voices(emu, mute_mask);
        }
        meta.decoder_name = "libgme";
        meta.sample_rate = 44100;
        meta.channels = 2;
        meta.total_frames = static_cast<uint64_t>(dur_ms) * 44100ULL / 1000ULL;
        pos_frames = 0;
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!emu) return 0;
        if (g_gme.track_ended && g_gme.track_ended(emu)) return 0;
        if (meta.total_frames > 0 && pos_frames >= meta.total_frames + 44100 * 6) return 0;
        tmp.resize(frames * 2);
        if (g_gme.play(emu, static_cast<int>(frames * 2), tmp.data()) != nullptr) return 0;
        constexpr float kInv = 1.0f / 32768.0f;
        for (size_t i = 0; i < frames * 2; ++i) {
            out[i] = static_cast<float>(tmp[i]) * kInv;
        }
        pos_frames += frames;
        return static_cast<int64_t>(frames);
    }

    bool seek_frame(uint64_t frame) override {
        if (!emu || !g_gme.seek) return false;
        int ms = static_cast<int>(frame * 1000ULL / 44100ULL);
        if (g_gme.seek(emu, ms) == nullptr) {
            pos_frames = frame;
            return true;
        }
        return false;
    }

    void set_mute_mask(int32_t mask) override {
        if (emu && g_gme.mute_voices) g_gme.mute_voices(emu, mask);
    }
};

/* ── 3. libupse Decoder (.psf, .minipsf) ── */
static void *upse_open_cb(const char *path, const char *mode) { return std::fopen(path, mode); }
static size_t upse_read_cb(void *ptr, size_t sz, size_t nm, void *f) { return std::fread(ptr, sz, nm, static_cast<FILE *>(f)); }
static int upse_seek_cb(void *f, long off, int wh) { return std::fseek(static_cast<FILE *>(f), off, wh); }
static int upse_close_cb(void *f) { return std::fclose(static_cast<FILE *>(f)); }
static long upse_tell_cb(void *f) { return std::ftell(static_cast<FILE *>(f)); }
static const upse_iofuncs_t kUpseIo = {upse_open_cb, upse_read_cb, upse_seek_cb, upse_close_cb, upse_tell_cb};
static std::mutex g_upse_mutex;

class UpsePsfDecoder final : public DecoderBase {
    upse_module_t *mod = nullptr;
    std::string file_path;
    uint64_t main_frames = 0;
    uint64_t fade_frames = 0;
    uint64_t total_frames = 0;
    uint64_t pos_frames = 0;
    std::vector<int16_t> fifo;
    size_t fifo_off = 0;

    bool reopen_internal(std::string &err) {
        std::lock_guard<std::mutex> lk(g_upse_mutex);
        if (mod) {
            upse_module_close(mod);
            mod = nullptr;
        }
        upse_module_init();
        mod = upse_module_open(file_path.c_str(), &kUpseIo);
        if (!mod || !mod->metadata) {
            if (mod) { upse_module_close(mod); mod = nullptr; }
            err = "libupse rejected PSF file: " + file_path;
            return false;
        }
        kog_upse_disable_stop(mod);
        fifo.clear();
        fifo_off = 0;
        pos_frames = 0;
        return true;
    }

public:
    ~UpsePsfDecoder() override {
        std::lock_guard<std::mutex> lk(g_upse_mutex);
        if (mod) upse_module_close(mod);
    }

    bool open(const std::string &path, int32_t untimed_secs, std::string &err) {
        file_path = path;
        if (!reopen_internal(err)) return false;
        uint32_t len_ms = mod->metadata->length > 0
            ? static_cast<uint32_t>(mod->metadata->length)
            : static_cast<uint32_t>(untimed_secs > 0 ? untimed_secs : 180) * 1000u;
        uint32_t fd_ms = mod->metadata->fade > 0
            ? static_cast<uint32_t>(mod->metadata->fade)
            : 5000u;
        main_frames = static_cast<uint64_t>(len_ms) * 44100ULL / 1000ULL;
        fade_frames = static_cast<uint64_t>(fd_ms) * 44100ULL / 1000ULL;
        total_frames = main_frames + fade_frames;

        meta.decoder_name = "libupse";
        meta.sample_rate = 44100;
        meta.channels = 2;
        meta.total_frames = total_frames;
        meta.system_name = "PlayStation (PSF)";
        if (mod->metadata->title) meta.title = mod->metadata->title;
        if (mod->metadata->artist) meta.artist = mod->metadata->artist;
        if (mod->metadata->game) meta.album = mod->metadata->game;
        meta.voices = {"SPU L", "SPU R"};
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!mod || pos_frames >= total_frames) return 0;
        size_t wanted = static_cast<size_t>(std::min<uint64_t>(frames, total_frames - pos_frames));
        size_t done = 0;
        constexpr float kInv = 1.0f / 32768.0f;

        while (done < wanted) {
            if (fifo_off >= fifo.size()) {
                s16 *samples = nullptr;
                int rendered = 0;
                {
                    std::lock_guard<std::mutex> lk(g_upse_mutex);
                    rendered = upse_eventloop_render(mod, &samples);
                }
                if (rendered <= 0 || !samples) break;
                fifo.assign(samples, samples + rendered * 2);
                fifo_off = 0;
            }
            size_t avail_frames = (fifo.size() - fifo_off) / 2;
            size_t take = std::min(wanted - done, avail_frames);
            for (size_t i = 0; i < take; ++i) {
                float gain = 1.0f;
                if (pos_frames >= main_frames && fade_frames > 0) {
                    uint64_t rem = (total_frames > pos_frames) ? (total_frames - pos_frames) : 0;
                    gain = static_cast<float>(rem) / static_cast<float>(fade_frames);
                }
                out[(done + i) * 2]     = static_cast<float>(fifo[fifo_off + i * 2]) * kInv * gain;
                out[(done + i) * 2 + 1] = static_cast<float>(fifo[fifo_off + i * 2 + 1]) * kInv * gain;
                pos_frames++;
            }
            fifo_off += take * 2;
            done += take;
        }
        return static_cast<int64_t>(done);
    }

    bool seek_frame(uint64_t target) override {
        if (target > total_frames) target = total_frames;
        if (target < pos_frames) {
            std::string err;
            if (!reopen_internal(err)) return false;
        }
        std::array<float, 2048> discard{};
        while (pos_frames < target) {
            size_t chunk = static_cast<size_t>(std::min<uint64_t>(1024, target - pos_frames));
            if (render_stereo(discard.data(), chunk) <= 0) break;
        }
        return true;
    }
};

/* ── 4. Bridge-based xSF Decoders (GSF, USF, SSF/DSF, NCSF, QSF) ── */
template <typename Handle,
          Handle *(*OpenFn)(const char *, uint32_t, uint32_t),
          void (*FreeFn)(Handle *),
          uint32_t (*RateFn)(const Handle *),
          uint64_t (*TotalFn)(const Handle *),
          const char *(*TitleFn)(const Handle *),
          const char *(*ArtistFn)(const Handle *),
          const char *(*AlbumFn)(const Handle *),
          int64_t (*RenderFn)(Handle *, float *, size_t),
          int64_t (*SeekFn)(Handle *, uint64_t),
          const char *(*ErrFn)(void)>
class XsfBridgeDecoder final : public DecoderBase {
    Handle *h = nullptr;
public:
    ~XsfBridgeDecoder() override {
        if (h) FreeFn(h);
    }

    bool open(const std::string &path, const char *dec_name, const char *sys_name,
              int32_t untimed_secs, std::string &err) {
        uint32_t def_ms = static_cast<uint32_t>(untimed_secs > 0 ? untimed_secs : 180) * 1000u;
        h = OpenFn(path.c_str(), def_ms, 5000u);
        if (!h) {
            const char *le = ErrFn ? ErrFn() : nullptr;
            err = (le && le[0]) ? le : (std::string(dec_name) + " failed to open " + path);
            return false;
        }
        meta.decoder_name = dec_name;
        meta.system_name = sys_name;
        meta.sample_rate = RateFn ? RateFn(h) : 44100;
        if (meta.sample_rate == 0) meta.sample_rate = 44100;
        meta.channels = 2;
        meta.total_frames = TotalFn ? TotalFn(h) : 0;
        if (TitleFn)  if (const char *s = TitleFn(h))  meta.title = s;
        if (ArtistFn) if (const char *s = ArtistFn(h)) meta.artist = s;
        if (AlbumFn)  if (const char *s = AlbumFn(h))  meta.album = s;
        meta.voices = {"Left", "Right"};
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!h) return 0;
        return RenderFn(h, out, frames);
    }

    bool seek_frame(uint64_t frame) override {
        if (!h || !SeekFn) return false;
        return SeekFn(h, frame) >= 0;
    }
};

using GsfDecoder  = XsfBridgeDecoder<KogGsf,  kog_gsf_open,  kog_gsf_free,  kog_gsf_sample_rate,  kog_gsf_total_frames,  kog_gsf_title,  kog_gsf_artist,  kog_gsf_album,  kog_gsf_render,  kog_gsf_seek,  kog_gsf_last_error>;
using UsfDecoder  = XsfBridgeDecoder<KogUsf,  kog_usf_open,  kog_usf_free,  kog_usf_sample_rate,  kog_usf_total_frames,  kog_usf_title,  kog_usf_artist,  kog_usf_album,  kog_usf_render,  kog_usf_seek,  kog_usf_last_error>;
using SdsfDecoder = XsfBridgeDecoder<KogSdsf, kog_sdsf_open, kog_sdsf_free, kog_sdsf_sample_rate, kog_sdsf_total_frames, kog_sdsf_title, kog_sdsf_artist, kog_sdsf_album, kog_sdsf_render, kog_sdsf_seek, kog_sdsf_last_error>;
using NcsfDecoder = XsfBridgeDecoder<KogNcsf, kog_ncsf_open, kog_ncsf_free, kog_ncsf_sample_rate, kog_ncsf_total_frames, kog_ncsf_title, kog_ncsf_artist, kog_ncsf_album, kog_ncsf_render, kog_ncsf_seek, kog_ncsf_last_error>;
using QsfDecoder  = XsfBridgeDecoder<KogQsf,  kog_qsf_open,  kog_qsf_free,  kog_qsf_sample_rate,  kog_qsf_total_frames,  kog_qsf_title,  kog_qsf_artist,  kog_qsf_album,  kog_qsf_render,  kog_qsf_seek,  kog_qsf_last_error>;

/* ── 5. Pipe-Streamed Embedded Decoders (melonDS 2SF & Play! PSF2) ── */
using EmbeddedRunFn = int (*)(const char *, uint64_t, uint32_t, uint32_t, intptr_t, char *, size_t) noexcept;

class PipeEmbeddedDecoder final : public DecoderBase {
    EmbeddedRunFn run_fn = nullptr;
    std::string file_path;
    uint32_t length_ms = 180000;
    uint32_t fade_ms = 5000;
    int read_fd = -1;
    std::thread worker;
    std::string worker_err;
    uint64_t main_frames = 0;
    uint64_t pos_frames = 0;
    std::vector<uint8_t> raw_buf;

    void stop_worker() {
        g_decoder_cancelled.store(true, std::memory_order_release);
        if (read_fd >= 0) {
            ::close(read_fd);
            read_fd = -1;
        }
        if (worker.joinable()) {
            worker.join();
        }
        g_decoder_cancelled.store(false, std::memory_order_release);
    }

    bool start_worker(uint64_t start_frame, bool parse_meta, std::string &err) {
        stop_worker();
        g_decoder_cancelled.store(false, std::memory_order_release);
        int fds[2] = {-1, -1};
        if (::pipe(fds) != 0) {
            err = "pipe() failed for embedded decoder";
            return false;
        }
        read_fd = fds[0];
        int write_fd = fds[1];
        worker_err.clear();

        worker = std::thread([this, start_frame, write_fd]() {
            char ebuf[512] = {};
            int rc = run_fn(file_path.c_str(), start_frame, length_ms, fade_ms,
                            static_cast<intptr_t>(write_fd), ebuf, sizeof(ebuf));
            if (rc != 0 && ebuf[0]) {
                worker_err = ebuf;
            }
        });

        /* Parse KOGPSF1 header:
         * 8 bytes magic ("KOGPSF1\0")
         * u32 proto_ver, u32 format_ver, u32 sample_rate, u32 channels
         * u64 total_frames, u64 main_frames
         * 5 x u32 field_len, followed by 5 fields (title, artist, album, genre, date) */
        uint8_t hdr[8 + 16 + 16 + 20] = {};
        if (!read_exact_fd(read_fd, hdr, sizeof(hdr))) {
            stop_worker();
            err = !worker_err.empty() ? worker_err : "Embedded decoder closed before header";
            return false;
        }
        if (std::memcmp(hdr, "KOGPSF1\0", 8) != 0) {
            stop_worker();
            err = "Invalid embedded decoder stream magic";
            return false;
        }
        uint32_t sr = rd_u32_le(hdr + 16);
        uint32_t ch = rd_u32_le(hdr + 20);
        uint64_t tot = rd_u64_le(hdr + 24);
        uint64_t mf  = rd_u64_le(hdr + 32);
        std::array<uint32_t, 5> flens{};
        for (int i = 0; i < 5; ++i) flens[i] = rd_u32_le(hdr + 40 + i * 4);
        std::array<std::string, 5> fields{};
        for (int i = 0; i < 5; ++i) {
            if (flens[i] > 65536) {
                stop_worker();
                err = "Embedded header metadata too large";
                return false;
            }
            if (flens[i] > 0) {
                fields[i].resize(flens[i]);
                if (!read_exact_fd(read_fd, fields[i].data(), flens[i])) {
                    stop_worker();
                    err = "Truncated embedded metadata";
                    return false;
                }
            }
        }
        if (parse_meta) {
            meta.sample_rate = (sr >= 8000 && sr <= 192000) ? sr : 44100;
            meta.channels = (ch >= 1 && ch <= 2) ? ch : 2;
            meta.total_frames = tot;
            main_frames = mf;
            meta.title = fields[0];
            meta.artist = fields[1];
            meta.album = fields[2];
        }
        pos_frames = start_frame;
        return true;
    }

public:
    ~PipeEmbeddedDecoder() override {
        stop_worker();
    }

    bool open(EmbeddedRunFn fn, const char *dec_name, const char *sys_name,
              const std::string &path, int32_t untimed_secs, std::string &err) {
        run_fn = fn;
        file_path = path;
        length_ms = static_cast<uint32_t>(untimed_secs > 0 ? untimed_secs : 180) * 1000u;
        fade_ms = 5000u;
        meta.decoder_name = dec_name;
        meta.system_name = sys_name;
        meta.voices = {"Left", "Right"};
        return start_worker(0, true, err);
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (read_fd < 0) return 0;
        const size_t ch = meta.channels ? meta.channels : 2;
        const size_t bytes_per_frame = ch * 2;
        const size_t need_bytes = frames * bytes_per_frame;
        raw_buf.resize(need_bytes);
        size_t got_bytes = 0;
        while (got_bytes < need_bytes) {
            ssize_t r = ::read(read_fd, raw_buf.data() + got_bytes, need_bytes - got_bytes);
            if (r < 0) {
                if (errno == EINTR) continue;
                break;
            }
            if (r == 0) break;
            got_bytes += static_cast<size_t>(r);
        }
        size_t got_frames = got_bytes / bytes_per_frame;
        constexpr float kInv = 1.0f / 32768.0f;
        uint64_t fade_len = (meta.total_frames > main_frames) ? (meta.total_frames - main_frames) : 0;
        for (size_t i = 0; i < got_frames; ++i) {
            float gain = 1.0f;
            if (fade_len > 0 && pos_frames >= main_frames) {
                uint64_t rem = (meta.total_frames > pos_frames) ? (meta.total_frames - pos_frames) : 0;
                gain = static_cast<float>(rem) / static_cast<float>(fade_len);
            }
            const uint8_t *p = raw_buf.data() + i * bytes_per_frame;
            int16_t l = static_cast<int16_t>(static_cast<uint16_t>(p[0]) | (static_cast<uint16_t>(p[1]) << 8));
            int16_t r = (ch == 2)
                ? static_cast<int16_t>(static_cast<uint16_t>(p[2]) | (static_cast<uint16_t>(p[3]) << 8))
                : l;
            out[i * 2]     = static_cast<float>(l) * kInv * gain;
            out[i * 2 + 1] = static_cast<float>(r) * kInv * gain;
            pos_frames++;
        }
        return static_cast<int64_t>(got_frames);
    }

    bool seek_frame(uint64_t frame) override {
        std::string err;
        return start_worker(frame, false, err);
    }
};

/* ── 6. vgmstream Decoder (.xa, .dvi, .brstm, .adx, .dsp, .hca, .wem, .fsb, .bcstm, .strm, .genh, etc.) ── */
class VgmstreamDecoder final : public DecoderBase {
    KogVgmstream *dec = nullptr;
    uint32_t src_ch = 2;
    std::vector<float> multi_buf;
public:
    ~VgmstreamDecoder() override {
        if (dec) kog_vgmstream_free(dec);
    }

    bool open(const std::string &path, int32_t loop_count, std::string &err) {
        int verr = 0;
        double lc = (loop_count < 1) ? 2.0 : static_cast<double>(loop_count);
        dec = kog_vgmstream_open(path.c_str(), 0, lc, 5.0, &verr);
        if (!dec) {
            err = "vgmstream failed to open: " + path + " (code " + std::to_string(verr) + ")";
            return false;
        }
        meta.decoder_name = "vgmstream";
        meta.sample_rate = kog_vgmstream_sample_rate(dec);
        if (meta.sample_rate == 0) meta.sample_rate = 44100;
        src_ch = kog_vgmstream_channels(dec);
        if (src_ch == 0) src_ch = 2;
        meta.channels = 2;
        meta.total_frames = kog_vgmstream_total_frames(dec);
        if (const char *s = kog_vgmstream_title(dec)) meta.title = s;
        if (const char *s = kog_vgmstream_artist(dec)) meta.artist = s;
        if (const char *s = kog_vgmstream_album(dec)) meta.album = s;
        if (const char *s = kog_vgmstream_codec(dec)) meta.system_name = s;
        for (uint32_t i = 0; i < src_ch && i < 16; ++i) {
            meta.voices.push_back("CH " + std::to_string(i + 1));
        }
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!dec) return 0;
        if (src_ch == 2) {
            return kog_vgmstream_render(dec, out, frames);
        }
        multi_buf.resize(frames * src_ch);
        int64_t got = kog_vgmstream_render(dec, multi_buf.data(), frames);
        if (got <= 0) return got;
        for (int64_t i = 0; i < got; ++i) {
            if (src_ch == 1) {
                float s = multi_buf[i];
                out[i * 2] = s;
                out[i * 2 + 1] = s;
            } else {
                /* Downmix multi-channel to stereo */
                float l = 0.0f, r = 0.0f;
                for (uint32_t c = 0; c < src_ch; ++c) {
                    if ((c & 1) == 0) l += multi_buf[i * src_ch + c];
                    else              r += multi_buf[i * src_ch + c];
                }
                float scale = 2.0f / static_cast<float>(src_ch);
                out[i * 2] = l * scale;
                out[i * 2 + 1] = r * scale;
            }
        }
        return got;
    }

    bool seek_frame(uint64_t frame) override {
        if (!dec) return false;
        (void)kog_vgmstream_seek(dec, frame);
        return true;
    }
};

/* ── 7. libsidplayfp Decoder (.sid, .psid, .rsid) ── */
#ifdef KOG_HAS_SID
class SidDecoder final : public DecoderBase {
    KogSid *dec = nullptr;
public:
    ~SidDecoder() override {
        if (dec) kog_sid_free(dec);
    }

    bool open(const std::string &path, int32_t subsong, int32_t untimed_secs, std::string &err) {
        std::vector<uint8_t> data;
        if (!read_file_bytes(path, data)) {
            err = "Failed to read SID file: " + path;
            return false;
        }
        uint32_t play_secs = static_cast<uint32_t>(untimed_secs > 0 ? untimed_secs : 180);
        /* kog_sid_open takes 0-based subsong index and converts to 1-based selectSong(subsong + 1) internally */
        uint32_t sid_sub = (subsong >= 0) ? static_cast<uint32_t>(subsong) : 0u;
        dec = kog_sid_open(data.data(), data.size(), sid_sub, 44100, play_secs, 3000);
        if (!dec) {
            const char *le = kog_sid_last_error();
            err = (le && le[0]) ? le : "libsidplayfp failed to open SID file";
            return false;
        }
        meta.decoder_name = "libsidplayfp";
        meta.sample_rate = kog_sid_sample_rate(dec);
        if (meta.sample_rate == 0) meta.sample_rate = 44100;
        meta.channels = 2;
        meta.total_frames = kog_sid_total_frames(dec);
        if (const char *s = kog_sid_title(dec)) meta.title = s;
        if (const char *s = kog_sid_artist(dec)) meta.artist = s;
        if (const char *s = kog_sid_format(dec)) meta.system_name = s;
        else meta.system_name = "Commodore 64 (SID)";
        meta.voices = {"SID Voice 1", "SID Voice 2", "SID Voice 3"};
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!dec) return 0;
        return kog_sid_render(dec, out, frames);
    }

    bool seek_frame(uint64_t frame) override {
        if (!dec) return false;
        return kog_sid_seek(dec, frame) >= 0;
    }
};
#endif

/* ── 8. Standard MIDI File (SMF / RMID) Parser + Nuked SC-55 Hardware Emulator ── */
struct MidiEvent {
    uint64_t tick = 0;
    uint64_t timestamp_ns = 0;
    uint32_t order = 0;
    std::vector<uint8_t> bytes;
};

struct ParsedMidi {
    std::vector<MidiEvent> events;
    uint64_t total_ns = 0;
    std::string title;
};

static bool parse_smf_bytes(const std::vector<uint8_t> &raw, ParsedMidi &out) {
    const uint8_t *p = raw.data();
    size_t n = raw.size();
    /* Unwrap RIFF RMID (.rmi) if present */
    if (n > 20 && std::memcmp(p, "RIFF", 4) == 0 && std::memcmp(p + 8, "RMID", 4) == 0) {
        size_t pos = 12;
        while (pos + 8 <= n) {
            uint32_t csz = rd_u32_le(p + pos + 4);
            if (std::memcmp(p + pos, "data", 4) == 0 && pos + 8 + csz <= n) {
                p = p + pos + 8;
                n = csz;
                break;
            }
            pos += 8 + csz + (csz & 1);
        }
    }
    if (n < 14 || std::memcmp(p, "MThd", 4) != 0) return false;
    auto rd_be16 = [](const uint8_t *b) -> uint16_t { return (static_cast<uint16_t>(b[0]) << 8) | b[1]; };
    auto rd_be32 = [](const uint8_t *b) -> uint32_t {
        return (static_cast<uint32_t>(b[0]) << 24) | (static_cast<uint32_t>(b[1]) << 16) |
               (static_cast<uint32_t>(b[2]) << 8) | b[3];
    };
    uint32_t hdr_len = rd_be32(p + 4);
    if (hdr_len < 6 || 8 + hdr_len > n) return false;
    uint16_t num_tracks = rd_be16(p + 10);
    uint16_t division = rd_be16(p + 12);
    if (division == 0 || (division & 0x8000)) division = 480; /* fallback for SMPTE */

    struct TempoPoint { uint64_t tick; uint32_t us_per_qn; uint32_t order; };
    std::vector<TempoPoint> tempos;
    tempos.push_back({0, 500000, 0}); /* default 120 BPM */

    std::vector<MidiEvent> evs;
    uint32_t order_seq = 1;
    uint64_t max_tick = 0;
    size_t pos = 8 + hdr_len;

    for (uint16_t tr = 0; tr < num_tracks && pos + 8 <= n; ++tr) {
        if (std::memcmp(p + pos, "MTrk", 4) != 0) {
            uint32_t skip = rd_be32(p + pos + 4);
            pos += 8 + skip;
            continue;
        }
        uint32_t trk_len = rd_be32(p + pos + 4);
        pos += 8;
        size_t end = std::min(n, pos + trk_len);
        uint64_t tick = 0;
        uint8_t running_status = 0;

        auto read_vlq = [&](uint32_t &val) -> bool {
            val = 0;
            for (int i = 0; i < 4 && pos < end; ++i) {
                uint8_t b = p[pos++];
                val = (val << 7) | (b & 0x7F);
                if (!(b & 0x80)) return true;
            }
            return false;
        };

        while (pos < end) {
            uint32_t delta = 0;
            if (!read_vlq(delta)) break;
            tick += delta;
            if (tick > max_tick) max_tick = tick;
            if (pos >= end) break;

            uint8_t status = p[pos];
            if (status & 0x80) {
                pos++;
                if (status < 0xF0) running_status = status;
            } else {
                if (!running_status) break;
                status = running_status;
            }

            if (status == 0xFF) {
                if (pos >= end) break;
                uint8_t meta_type = p[pos++];
                uint32_t mlen = 0;
                if (!read_vlq(mlen) || pos + mlen > end) break;
                if (meta_type == 0x51 && mlen == 3) {
                    uint32_t us = (static_cast<uint32_t>(p[pos]) << 16) |
                                  (static_cast<uint32_t>(p[pos + 1]) << 8) |
                                  p[pos + 2];
                    if (us > 0) tempos.push_back({tick, us, order_seq++});
                } else if (meta_type == 0x03 && out.title.empty() && mlen > 0 && mlen < 128) {
                    out.title.assign(reinterpret_cast<const char *>(p + pos), mlen);
                }
                pos += mlen;
                if (meta_type == 0x2F) break; /* End of track */
            } else if (status == 0xF0 || status == 0xF7) {
                uint32_t slen = 0;
                if (!read_vlq(slen) || pos + slen > end) break;
                MidiEvent ev;
                ev.tick = tick;
                ev.order = order_seq++;
                if (status == 0xF0) ev.bytes.push_back(0xF0);
                ev.bytes.insert(ev.bytes.end(), p + pos, p + pos + slen);
                if (!ev.bytes.empty()) evs.push_back(std::move(ev));
                pos += slen;
            } else {
                uint8_t hi = status & 0xF0;
                size_t dlen = (hi == 0xC0 || hi == 0xD0) ? 1 : 2;
                if (pos + dlen > end) break;
                MidiEvent ev;
                ev.tick = tick;
                ev.order = order_seq++;
                ev.bytes.push_back(status);
                for (size_t k = 0; k < dlen; ++k) ev.bytes.push_back(p[pos++]);
                evs.push_back(std::move(ev));
            }
        }
        pos = end;
    }
    if (evs.empty()) return false;

    std::sort(tempos.begin(), tempos.end(), [](const TempoPoint &a, const TempoPoint &b) {
        return a.tick != b.tick ? a.tick < b.tick : a.order < b.order;
    });
    std::sort(evs.begin(), evs.end(), [](const MidiEvent &a, const MidiEvent &b) {
        return a.tick != b.tick ? a.tick < b.tick : a.order < b.order;
    });

    auto tick_to_ns = [&](uint64_t target_tick) -> uint64_t {
        uint64_t ns = 0;
        uint64_t cur_tick = 0;
        uint32_t cur_us = 500000;
        for (const auto &tp : tempos) {
            if (tp.tick >= target_tick) break;
            if (tp.tick > cur_tick) {
                uint64_t dt = tp.tick - cur_tick;
                ns += (dt * static_cast<uint64_t>(cur_us) * 1000ULL) / division;
                cur_tick = tp.tick;
            }
            cur_us = tp.us_per_qn;
        }
        if (target_tick > cur_tick) {
            ns += ((target_tick - cur_tick) * static_cast<uint64_t>(cur_us) * 1000ULL) / division;
        }
        return ns;
    };

    for (auto &ev : evs) {
        ev.timestamp_ns = tick_to_ns(ev.tick);
    }
    out.total_ns = tick_to_ns(max_tick) + 2000000000ULL; /* +2s reverb tail */
    out.events = std::move(evs);
    return true;
}

/* Cached booted Nuked SC-55 emulator with instant snapshot restore */
struct Sc55Snapshot {
    std::vector<uint8_t> mcu, submcu, timer, pcm;
};
struct Sc55Cached {
    std::mutex mutex;
    std::unique_ptr<Emulator> emu;
    Sc55Snapshot idle;
    uint32_t sample_rate = 0;
    std::string model;
    bool booted = false;

    static void discard_cb(void *, const AudioFrame<int32_t> &) {}

    bool ensure_booted(const fs::path &rom_dir, std::string &err) {
        if (booted && emu) return true;
        if (!fs::is_directory(rom_dir)) {
            err = "SC-55 ROM directory not found";
            return false;
        }
        common::LoadRomsetResult loaded;
        common::RomOverrides overrides{};
        auto load_err = common::LoadRomset(rom_dir, "", common::RomLoader::Hashing, overrides, loaded);
        if (load_err != common::LoadRomsetError{}) {
            err = std::string("SC-55 ROM load failed: ") + common::ToCString(load_err);
            return false;
        }
        auto e = std::make_unique<Emulator>();
        if (!e->Init({.lcd_backend = nullptr, .nvram_filename = {}})) {
            err = "Nuked SC-55 Init failed";
            return false;
        }
        e->SetSampleCallback(discard_cb, nullptr);
        if (!e->LoadRoms(loaded.romset, loaded.romset_info)) {
            err = "Nuked SC-55 LoadRoms failed";
            return false;
        }
        loaded.Purge();
        e->Reset();
        e->PostSystemReset(EMU_SystemReset::GS_RESET);
        for (uint32_t s = 0; s < 24000000U; ++s) e->Step();

        sample_rate = PCM_GetOutputFrequency(e->GetPCM());
        if (sample_rate < 8000 || sample_rate > 192000) sample_rate = 32000;

        auto save_bytes = [](const auto &obj) {
            const auto *b = reinterpret_cast<const uint8_t *>(&obj);
            return std::vector<uint8_t>(b, b + sizeof(obj));
        };
        mcu_t &mcu = e->GetMCU();
        idle.mcu    = save_bytes(mcu);
        idle.submcu = save_bytes(*mcu.sm);
        idle.timer  = save_bytes(*mcu.timer);
        idle.pcm    = save_bytes(e->GetPCM());
        emu = std::move(e);
        model = "Roland SC-55 (Nuked)";
        booted = true;
        return true;
    }

    void restore_idle() {
        if (!booted || !emu) return;
        mcu_t &mcu = emu->GetMCU();
        submcu_t &sm = *mcu.sm;
        mcu_timer_t &tm = *mcu.timer;
        std::memcpy(&mcu, idle.mcu.data(), idle.mcu.size());
        std::memcpy(&sm, idle.submcu.data(), idle.submcu.size());
        std::memcpy(&tm, idle.timer.data(), idle.timer.size());
        std::memcpy(&emu->GetPCM(), idle.pcm.data(), idle.pcm.size());
        emu->SetSampleCallback(discard_cb, nullptr);
    }
};
static Sc55Cached g_sc55;

class Sc55MidiDecoder final : public DecoderBase {
    ParsedMidi midi;
    size_t ev_idx = 0;
    uint64_t sim_ns = 0;
    uint64_t ns_per_step = 500;
    uint64_t pos_frames = 0;
    std::vector<float> ring;
    size_t ring_off = 0;
    bool active = false;

    static void sample_cb(void *ctx, const AudioFrame<int32_t> &input) {
        auto *self = static_cast<Sc55MidiDecoder *>(ctx);
        AudioFrame<int16_t> out16;
        Normalize(input, out16);
        constexpr float kInv = 1.0f / 32768.0f;
        self->ring.push_back(static_cast<float>(out16.left) * kInv);
        self->ring.push_back(static_cast<float>(out16.right) * kInv);
    }

    void reset_state() {
        g_sc55.restore_idle();
        ns_per_step = g_sc55.emu->GetMCU().is_mk1 ? 600ULL : 500ULL;
        ev_idx = 0;
        sim_ns = 0;
        pos_frames = 0;
        ring.clear();
        ring_off = 0;
    }

public:
    static fs::path find_rom_dir() {
        const char *home = std::getenv("HOME");
        if (!home) return {};
        fs::path p1 = fs::path(home) / ".local/share/kog/roms/sc55/v1.21";
        if (fs::is_directory(p1)) return p1;
        fs::path p2 = fs::path(home) / ".local/share/kog/roms/sc55";
        if (fs::is_directory(p2)) return p2;
        return {};
    }

    bool open(const std::string &path, std::string &err) {
        fs::path rom_dir = find_rom_dir();
        if (rom_dir.empty()) {
            err = "SC-55 ROMs not installed";
            return false;
        }
        std::vector<uint8_t> raw;
        if (!read_file_bytes(path, raw)) {
            err = "Failed to read MIDI file: " + path;
            return false;
        }
        if (!parse_smf_bytes(raw, midi)) {
            err = "Not a valid Standard MIDI File";
            return false;
        }
        std::lock_guard<std::mutex> lk(g_sc55.mutex);
        if (!g_sc55.ensure_booted(rom_dir, err)) return false;
        reset_state();
        meta.decoder_name = "nuked-sc55";
        meta.system_name = g_sc55.model;
        meta.title = midi.title;
        meta.sample_rate = g_sc55.sample_rate;
        meta.channels = 2;
        meta.total_frames = (midi.total_ns * meta.sample_rate) / 1000000000ULL;
        meta.voices = {"SC-55 L", "SC-55 R"};
        active = true;
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!active || pos_frames >= meta.total_frames) return 0;
        size_t wanted = static_cast<size_t>(std::min<uint64_t>(frames, meta.total_frames - pos_frames));
        std::lock_guard<std::mutex> lk(g_sc55.mutex);
        if (!g_sc55.emu) return 0;
        g_sc55.emu->SetSampleCallback(sample_cb, this);
        while ((ring.size() - ring_off) < wanted * 2) {
            if (ring_off > 4096) {
                ring.erase(ring.begin(), ring.begin() + static_cast<ptrdiff_t>(ring_off));
                ring_off = 0;
            }
            while (ev_idx < midi.events.size() && sim_ns >= midi.events[ev_idx].timestamp_ns) {
                g_sc55.emu->PostMIDI(std::span<const uint8_t>(midi.events[ev_idx].bytes));
                ev_idx++;
            }
            /* Step in small bursts for efficiency */
            for (int k = 0; k < 64; ++k) {
                g_sc55.emu->Step();
                sim_ns += ns_per_step;
                if (ev_idx < midi.events.size() && sim_ns >= midi.events[ev_idx].timestamp_ns) break;
            }
            if (sim_ns > midi.total_ns + 5000000000ULL) break;
        }
        g_sc55.emu->SetSampleCallback(Sc55Cached::discard_cb, nullptr);
        size_t avail = (ring.size() - ring_off) / 2;
        size_t take = std::min(wanted, avail);
        std::memcpy(out, ring.data() + ring_off, take * 2 * sizeof(float));
        ring_off += take * 2;
        pos_frames += take;
        return static_cast<int64_t>(take);
    }

    bool seek_frame(uint64_t target) override {
        if (!active) return false;
        if (target > meta.total_frames) target = meta.total_frames;
        std::lock_guard<std::mutex> lk(g_sc55.mutex);
        if (target < pos_frames) reset_state();
        g_sc55.emu->SetSampleCallback(Sc55Cached::discard_cb, nullptr);
        uint64_t target_ns = (target * 1000000000ULL) / meta.sample_rate;
        while (sim_ns < target_ns) {
            while (ev_idx < midi.events.size() && sim_ns >= midi.events[ev_idx].timestamp_ns) {
                g_sc55.emu->PostMIDI(std::span<const uint8_t>(midi.events[ev_idx].bytes));
                ev_idx++;
            }
            g_sc55.emu->Step();
            sim_ns += ns_per_step;
        }
        ring.clear();
        ring_off = 0;
        pos_frames = target;
        return true;
    }
};

/* ── 9. libADLMIDI Decoder (OPL3 MIDI / XMI / MUS / fallback) ── */
class AdlMidiDecoder final : public DecoderBase {
    ADL_MIDIPlayer *adl = nullptr;
    std::vector<short> tmp;
public:
    ~AdlMidiDecoder() override {
        if (adl) adl_close(adl);
    }

    bool open(const std::string &path, std::string &err) {
        adl = adl_init(44100);
        if (!adl) { err = "adl_init failed"; return false; }
        adl_setNumChips(adl, 4);
        adl_setBank(adl, 72); /* General MIDI bank */
        adl_setLoopEnabled(adl, 0);
        if (adl_openFile(adl, path.c_str()) != 0) {
            const char *ae = adl_errorInfo(adl);
            err = (ae && ae[0]) ? ae : "libADLMIDI failed to open file";
            return false;
        }
        meta.decoder_name = "libadlmidi";
        meta.system_name = "OPL3 FM MIDI (libADLMIDI)";
        meta.sample_rate = 44100;
        meta.channels = 2;
        double dur = adl_totalTimeLength(adl);
        meta.total_frames = (dur > 0.0) ? static_cast<uint64_t>(dur * 44100.0) : 0;
        if (const char *t = adl_metaMusicTitle(adl)) meta.title = t;
        meta.voices = {"OPL3 L", "OPL3 R"};
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!adl) return 0;
        tmp.resize(frames * 2);
        int got = adl_play(adl, static_cast<int>(frames * 2), tmp.data());
        if (got <= 0) return 0;
        constexpr float kInv = 1.0f / 32768.0f;
        for (int i = 0; i < got; ++i) out[i] = static_cast<float>(tmp[i]) * kInv;
        return got / 2;
    }

    bool seek_frame(uint64_t frame) override {
        if (!adl) return false;
        adl_positionSeek(adl, static_cast<double>(frame) / 44100.0);
        return true;
    }
};

/* ── 10. libopenmpt Decoder (.mod, .xm, .it, .s3m, .mptm, etc.) ── */
class OpenMptDecoder final : public DecoderBase {
    void *mod = nullptr;
public:
    ~OpenMptDecoder() override {
        if (mod && g_openmpt.destroy) g_openmpt.destroy(mod);
    }

    bool open(const std::string &path, std::string &err) {
        if (!g_openmpt.init()) {
            err = "libopenmpt.so.0 not available";
            return false;
        }
        std::vector<uint8_t> data;
        if (!read_file_bytes(path, data, 64u * 1024u * 1024u)) {
            err = "Failed to read tracker module: " + path;
            return false;
        }
        mod = g_openmpt.create_mem(data.data(), data.size(), nullptr, nullptr, nullptr, nullptr, nullptr, nullptr, nullptr);
        if (!mod) {
            err = "libopenmpt rejected module: " + path;
            return false;
        }
        meta.decoder_name = "libopenmpt";
        meta.sample_rate = 44100;
        meta.channels = 2;
        if (g_openmpt.get_duration) {
            double d = g_openmpt.get_duration(mod);
            if (d > 0.0) meta.total_frames = static_cast<uint64_t>(d * 44100.0);
        }
        if (g_openmpt.get_meta && g_openmpt.free_str) {
            auto rd_m = [&](const char *k) -> std::string {
                const char *v = g_openmpt.get_meta(mod, k);
                if (!v) return "";
                std::string s(v);
                g_openmpt.free_str(v);
                return s;
            };
            meta.title = rd_m("title");
            meta.artist = rd_m("artist");
            meta.system_name = rd_m("type_long");
        }
        if (g_openmpt.get_num_ch) {
            int32_t nc = g_openmpt.get_num_ch(mod);
            for (int32_t i = 0; i < nc && i < 16; ++i) {
                std::string nm = "CH " + std::to_string(i + 1);
                if (g_openmpt.get_ch_name && g_openmpt.free_str) {
                    if (const char *cn = g_openmpt.get_ch_name(mod, i)) {
                        if (cn[0]) nm = cn;
                        g_openmpt.free_str(cn);
                    }
                }
                meta.voices.push_back(std::move(nm));
            }
        }
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!mod) return 0;
        return static_cast<int64_t>(g_openmpt.read_float_stereo(mod, 44100, frames, out));
    }

    bool seek_frame(uint64_t frame) override {
        if (!mod || !g_openmpt.set_pos_sec) return false;
        g_openmpt.set_pos_sec(mod, static_cast<double>(frame) / 44100.0);
        return true;
    }
};

#ifdef KOG_HAS_FFMPEG
/* ── 11. FFmpeg Decoder (.mp3, .flac, .ogg, .opus, .m4a, .wav, .aac, .wma, .ape, .wv, etc.) ── */
class FfmpegDecoder final : public DecoderBase {
    AVFormatContext *fmt_ctx = nullptr;
    AVCodecContext *codec_ctx = nullptr;
    SwrContext *swr_ctx = nullptr;
    AVPacket *pkt = nullptr;
    AVFrame *frame = nullptr;
    int audio_stream_idx = -1;
    int swr_in_rate = 0;
    int swr_in_fmt = -1;
    int swr_in_ch = 0;
    std::vector<float> fifo;
    size_t fifo_off = 0;
    bool eof_read = false;
    bool decoder_flushed = false;
    bool swr_flushed = false;

    bool ensure_swr(int in_rate, AVSampleFormat in_fmt, const AVChannelLayout &in_layout) {
        int ch = in_layout.nb_channels > 0 ? in_layout.nb_channels : 2;
        if (in_rate <= 0) in_rate = 44100;
        if (swr_ctx && swr_in_rate == in_rate && swr_in_fmt == static_cast<int>(in_fmt) && swr_in_ch == ch) {
            return true;
        }
        if (swr_ctx) {
            swr_free(&swr_ctx);
        }
        AVChannelLayout out_layout{};
        av_channel_layout_default(&out_layout, 2);
        AVChannelLayout src_layout{};
        if (in_layout.nb_channels > 0 && in_layout.order != AV_CHANNEL_ORDER_UNSPEC) {
            av_channel_layout_copy(&src_layout, &in_layout);
        } else {
            av_channel_layout_default(&src_layout, ch);
        }
        int rc = swr_alloc_set_opts2(&swr_ctx,
                                     &out_layout, AV_SAMPLE_FMT_FLT, 44100,
                                     &src_layout, in_fmt, in_rate,
                                     0, nullptr);
        av_channel_layout_uninit(&out_layout);
        av_channel_layout_uninit(&src_layout);
        if (rc < 0 || !swr_ctx) {
            if (swr_ctx) swr_free(&swr_ctx);
            return false;
        }
        if (swr_init(swr_ctx) < 0) {
            swr_free(&swr_ctx);
            return false;
        }
        swr_in_rate = in_rate;
        swr_in_fmt = static_cast<int>(in_fmt);
        swr_in_ch = ch;
        return true;
    }

    void append_converted_frame(AVFrame *f) {
        if (!f || f->nb_samples <= 0) return;
        AVSampleFormat fmt = static_cast<AVSampleFormat>(f->format);
        int sr = f->sample_rate > 0 ? f->sample_rate : (codec_ctx->sample_rate > 0 ? codec_ctx->sample_rate : 44100);
        if (!ensure_swr(sr, fmt, f->ch_layout)) return;
        int max_out = swr_get_out_samples(swr_ctx, f->nb_samples);
        if (max_out <= 0) return;
        size_t old_sz = fifo.size();
        fifo.resize(old_sz + static_cast<size_t>(max_out) * 2);
        uint8_t *dst_planes[1] = { reinterpret_cast<uint8_t *>(fifo.data() + old_sz) };
        int got = swr_convert(swr_ctx, dst_planes, max_out,
                              const_cast<const uint8_t **>(f->extended_data), f->nb_samples);
        if (got > 0) {
            fifo.resize(old_sz + static_cast<size_t>(got) * 2);
        } else {
            fifo.resize(old_sz);
        }
    }

    void flush_swr() {
        if (!swr_ctx || swr_flushed) return;
        swr_flushed = true;
        int max_out = swr_get_out_samples(swr_ctx, 0);
        if (max_out <= 0) max_out = 256;
        size_t old_sz = fifo.size();
        fifo.resize(old_sz + static_cast<size_t>(max_out) * 2);
        uint8_t *dst_planes[1] = { reinterpret_cast<uint8_t *>(fifo.data() + old_sz) };
        int got = swr_convert(swr_ctx, dst_planes, max_out, nullptr, 0);
        if (got > 0) {
            fifo.resize(old_sz + static_cast<size_t>(got) * 2);
        } else {
            fifo.resize(old_sz);
        }
    }

    static std::string read_tag(AVDictionary *dict, const char *key) {
        if (!dict) return "";
        AVDictionaryEntry *e = av_dict_get(dict, key, nullptr, 0);
        return (e && e->value) ? std::string(e->value) : "";
    }

public:
    ~FfmpegDecoder() override {
        if (frame) av_frame_free(&frame);
        if (pkt) av_packet_free(&pkt);
        if (swr_ctx) swr_free(&swr_ctx);
        if (codec_ctx) avcodec_free_context(&codec_ctx);
        if (fmt_ctx) avformat_close_input(&fmt_ctx);
    }

    bool open(const std::string &path, std::string &err) {
        static std::once_flag log_once;
        std::call_once(log_once, []() { av_log_set_level(AV_LOG_QUIET); });

        if (avformat_open_input(&fmt_ctx, path.c_str(), nullptr, nullptr) < 0 || !fmt_ctx) {
            err = "FFmpeg failed to open: " + path;
            return false;
        }
        if (avformat_find_stream_info(fmt_ctx, nullptr) < 0) {
            err = "FFmpeg failed to find stream info: " + path;
            return false;
        }
        const AVCodec *codec = nullptr;
        audio_stream_idx = av_find_best_stream(fmt_ctx, AVMEDIA_TYPE_AUDIO, -1, -1, &codec, 0);
        if (audio_stream_idx < 0 || !codec) {
            err = "FFmpeg found no audio stream: " + path;
            return false;
        }
        AVStream *st = fmt_ctx->streams[audio_stream_idx];
        codec_ctx = avcodec_alloc_context3(codec);
        if (!codec_ctx) {
            err = "FFmpeg avcodec_alloc_context3 failed";
            return false;
        }
        if (avcodec_parameters_to_context(codec_ctx, st->codecpar) < 0) {
            err = "FFmpeg avcodec_parameters_to_context failed";
            return false;
        }
        codec_ctx->pkt_timebase = st->time_base;
        if (avcodec_open2(codec_ctx, codec, nullptr) < 0) {
            err = "FFmpeg avcodec_open2 failed";
            return false;
        }
        pkt = av_packet_alloc();
        frame = av_frame_alloc();
        if (!pkt || !frame) {
            err = "FFmpeg packet/frame allocation failed";
            return false;
        }
        if (codec_ctx->sample_fmt != AV_SAMPLE_FMT_NONE && codec_ctx->sample_rate > 0) {
            ensure_swr(codec_ctx->sample_rate, codec_ctx->sample_fmt, codec_ctx->ch_layout);
        }

        meta.decoder_name = "ffmpeg";
        meta.sample_rate = 44100;
        meta.channels = 2;
        meta.system_name = (codec->name && codec->name[0]) ? std::string(codec->name) : "FFmpeg";
        if (fmt_ctx->duration != AV_NOPTS_VALUE && fmt_ctx->duration > 0) {
            meta.total_frames = static_cast<uint64_t>(
                (static_cast<double>(fmt_ctx->duration) / static_cast<double>(AV_TIME_BASE)) * 44100.0);
        } else if (st->duration != AV_NOPTS_VALUE && st->duration > 0) {
            meta.total_frames = static_cast<uint64_t>(
                av_q2d(st->time_base) * static_cast<double>(st->duration) * 44100.0);
        }
        meta.title = read_tag(fmt_ctx->metadata, "title");
        if (meta.title.empty()) meta.title = read_tag(st->metadata, "title");
        meta.artist = read_tag(fmt_ctx->metadata, "artist");
        if (meta.artist.empty()) meta.artist = read_tag(st->metadata, "artist");
        meta.album = read_tag(fmt_ctx->metadata, "album");
        if (meta.album.empty()) meta.album = read_tag(st->metadata, "album");
        if (codec_ctx->ch_layout.nb_channels == 1) {
            meta.voices = {"Mono"};
        } else {
            meta.voices = {"Left", "Right"};
        }
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!fmt_ctx || !codec_ctx || !pkt || !frame) return 0;
        while ((fifo.size() - fifo_off) < frames * 2) {
            if (fifo_off >= 4096) {
                fifo.erase(fifo.begin(), fifo.begin() + static_cast<ptrdiff_t>(fifo_off));
                fifo_off = 0;
            }
            int rc = avcodec_receive_frame(codec_ctx, frame);
            if (rc == 0) {
                append_converted_frame(frame);
                av_frame_unref(frame);
                continue;
            }
            if (rc == AVERROR_EOF) {
                flush_swr();
                break;
            }
            if (rc != AVERROR(EAGAIN)) {
                break;
            }
            if (eof_read) {
                if (!decoder_flushed) {
                    avcodec_send_packet(codec_ctx, nullptr);
                    decoder_flushed = true;
                    continue;
                }
                flush_swr();
                break;
            }
            int rrc = av_read_frame(fmt_ctx, pkt);
            if (rrc < 0) {
                eof_read = true;
                if (!decoder_flushed) {
                    avcodec_send_packet(codec_ctx, nullptr);
                    decoder_flushed = true;
                }
                continue;
            }
            if (pkt->stream_index == audio_stream_idx) {
                avcodec_send_packet(codec_ctx, pkt);
            }
            av_packet_unref(pkt);
        }
        size_t avail = (fifo.size() - fifo_off) / 2;
        size_t take = std::min(frames, avail);
        if (take > 0) {
            std::memcpy(out, fifo.data() + fifo_off, take * 2 * sizeof(float));
            fifo_off += take * 2;
        }
        return static_cast<int64_t>(take);
    }

    bool seek_frame(uint64_t target_frame) override {
        if (!fmt_ctx || !codec_ctx || audio_stream_idx < 0) return false;
        AVStream *st = fmt_ctx->streams[audio_stream_idx];
        int rc = -1;
        if (st && st->time_base.den > 0 && st->time_base.num > 0) {
            int64_t ts = av_rescale_q(static_cast<int64_t>(target_frame), AVRational{1, 44100}, st->time_base);
            if (st->start_time != AV_NOPTS_VALUE) ts += st->start_time;
            rc = av_seek_frame(fmt_ctx, audio_stream_idx, ts, AVSEEK_FLAG_BACKWARD);
        }
        if (rc < 0) {
            int64_t target_us = av_rescale(static_cast<int64_t>(target_frame), AV_TIME_BASE, 44100);
            rc = av_seek_frame(fmt_ctx, -1, target_us, AVSEEK_FLAG_BACKWARD);
        }
        if (rc < 0) return false;
        avcodec_flush_buffers(codec_ctx);
        if (swr_ctx) {
            swr_free(&swr_ctx);
            swr_in_rate = 0;
            swr_in_fmt = -1;
            swr_in_ch = 0;
        }
        fifo.clear();
        fifo_off = 0;
        eof_read = false;
        decoder_flushed = false;
        swr_flushed = false;
        return true;
    }
};
#endif

/* ── Format Classification & Unified Decoder Factory ── */
static bool is_standard_audio_ext(const std::string &ext) {
    static const char *kStd[] = {
        ".mp3", ".flac", ".ogg", ".opus", ".m4a", ".wav", ".aac", ".wma",
        ".wv", ".ape", ".alac", ".mp4", ".m4b", ".webm", ".mka", ".oga",
        ".aif", ".aiff"
    };
    for (const char *s : kStd) if (ext == s) return true;
    return false;
}

static bool is_libvgm_ext(const std::string &ext) {
    return ext == ".vgm" || ext == ".vgz" || ext == ".s98" || ext == ".dro" || ext == ".gym";
}

static bool is_gme_ext(const std::string &ext) {
    return ext == ".spc" || ext == ".nsf" || ext == ".nsfe" || ext == ".gbs" ||
           ext == ".hes" || ext == ".kss" || ext == ".ay" || ext == ".sap";
}

static bool is_psf1_ext(const std::string &ext) {
    return ext == ".psf" || ext == ".minipsf";
}

static bool is_psf2_ext(const std::string &ext) {
    return ext == ".psf2" || ext == ".minipsf2";
}

static bool is_gsf_ext(const std::string &ext) {
    return ext == ".gsf" || ext == ".minigsf";
}

static bool is_2sf_ext(const std::string &ext) {
    return ext == ".2sf" || ext == ".mini2sf";
}

static bool is_usf_ext(const std::string &ext) {
    return ext == ".usf" || ext == ".miniusf";
}

static bool is_sdsf_ext(const std::string &ext) {
    return ext == ".ssf" || ext == ".minissf" || ext == ".dsf" || ext == ".minidsf";
}

static bool is_ncsf_ext(const std::string &ext) {
    return ext == ".ncsf" || ext == ".minincsf";
}

static bool is_qsf_ext(const std::string &ext) {
    return ext == ".qsf" || ext == ".miniqsf";
}

static bool is_sid_ext(const std::string &ext) {
    return ext == ".sid" || ext == ".psid" || ext == ".rsid";
}

static bool is_midi_ext(const std::string &ext) {
    return ext == ".mid" || ext == ".midi" || ext == ".rmi" || ext == ".kar" || ext == ".xmi" || ext == ".mus";
}

static bool is_openmpt_ext(const std::string &ext) {
    static const char *kMod[] = {
        ".mod", ".xm", ".it", ".s3m", ".mptm", ".stm", ".mtm", ".669", ".med", ".okt", ".umx", ".mo3"
    };
    for (const char *s : kMod) if (ext == s) return true;
    return false;
}

static bool is_vgmstream_ext(const std::string &ext_no_dot) {
    if (ext_no_dot.empty()) return false;
    if (kog_vgmstream_supports_extension(ext_no_dot.c_str())) return true;
    static const char *kExtra[] = {
        "xa", "dvi", "brstm", "adx", "dsp", "hca", "wem", "fsb", "bcstm", "bfstm",
        "strm", "genh", "mib", "gms", "pcm", "tak", "vag", "ss2", "ads", "ast",
        "aix", "hps", "idsp", "rsd", "rwsd", "rwar", "bfwav", "bcwav", "lwav", "logg"
    };
    for (const char *e : kExtra) if (ext_no_dot == e) return true;
    return false;
}

static std::unique_ptr<DecoderBase> open_any_decoder(const std::string &raw_path_in,
                                                     int32_t loop_count,
                                                     int32_t untimed_secs,
                                                     int32_t mute_mask,
                                                     std::string &err) {
    std::string raw_path = raw_path_in;
    int32_t subsong = -1;
    /* Support optional trailing #<digits> subsong selector:
     * - For archive paths ("arc :: member#N"): always strip #<digits> from the member part.
     * - For local paths ("file#N"): strip #<digits> when the verbatim path doesn't exist on disk. */
    auto parse_trailing_subsong = [](const std::string &s, std::string &stripped, int32_t &out_sub) -> bool {
        auto hash_pos = s.find_last_of('#');
        if (hash_pos == std::string::npos || hash_pos + 1 >= s.size()) return false;
        std::string frag = s.substr(hash_pos + 1);
        for (char c : frag) {
            if (c < '0' || c > '9') return false;
        }
        out_sub = static_cast<int32_t>(std::strtol(frag.c_str(), nullptr, 10));
        stripped = s.substr(0, hash_pos);
        return true;
    };

    auto sep = raw_path.find(" :: ");
    if (sep != std::string::npos) {
        std::string arc_part = raw_path.substr(0, sep);
        std::string mem_part = raw_path.substr(sep + 4);
        std::string clean_mem;
        if (parse_trailing_subsong(mem_part, clean_mem, subsong)) {
            raw_path = arc_part + " :: " + clean_mem;
        }
    } else {
        std::string clean_local;
        int32_t parsed_sub = -1;
        if (parse_trailing_subsong(raw_path, clean_local, parsed_sub) && !fs::exists(raw_path)) {
            subsong = parsed_sub;
            raw_path = clean_local;
        }
    }

    auto arc = std::make_unique<ExtractedFile>();
    if (!arc->prepare(raw_path, err)) return nullptr;
    const std::string path = arc->resolved_path;
    const std::string ext = path_extension_lower(path);
    const std::string ext_nd = path_ext_no_dot(path);

    auto attach = [&](std::unique_ptr<DecoderBase> d) -> std::unique_ptr<DecoderBase> {
        if (d) d->archive_guard = std::move(arc);
        return d;
    };

    if (is_libvgm_ext(ext)) {
        auto d = std::make_unique<LibVgmDecoder>();
        if (d->open(path, loop_count, untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_gme_ext(ext)) {
        auto d = std::make_unique<GmeDecoder>();
        if (d->open(path, subsong, loop_count, untimed_secs, mute_mask, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_psf1_ext(ext)) {
        auto d = std::make_unique<UpsePsfDecoder>();
        if (d->open(path, untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
#ifdef KOG_HAS_PSF2
    if (is_psf2_ext(ext)) {
        auto d = std::make_unique<PipeEmbeddedDecoder>();
        if (d->open(kog_psf2_embedded_run, "play-psf2", "PlayStation 2 (PSF2)", path, untimed_secs, err))
            return attach(std::move(d));
        return nullptr;
    }
#endif
    if (is_gsf_ext(ext)) {
        auto d = std::make_unique<GsfDecoder>();
        if (d->open(path, "mgba", "Game Boy Advance (GSF)", untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_2sf_ext(ext)) {
        auto d = std::make_unique<PipeEmbeddedDecoder>();
        if (d->open(kog_twosf_embedded_run, "melonds", "Nintendo DS (2SF)", path, untimed_secs, err))
            return attach(std::move(d));
        return nullptr;
    }
    if (is_usf_ext(ext)) {
        auto d = std::make_unique<UsfDecoder>();
        if (d->open(path, "lazyusf2", "Nintendo 64 (USF)", untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_sdsf_ext(ext)) {
        auto d = std::make_unique<SdsfDecoder>();
        const char *sys = (ext == ".dsf" || ext == ".minidsf") ? "Dreamcast (DSF)" : "Sega Saturn (SSF)";
        if (d->open(path, "highly-theoretical", sys, untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_ncsf_ext(ext)) {
        auto d = std::make_unique<NcsfDecoder>();
        if (d->open(path, "sseqplayer", "Nintendo DS (NCSF)", untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
    if (is_qsf_ext(ext)) {
        auto d = std::make_unique<QsfDecoder>();
        if (d->open(path, "highly-quixotic", "Capcom QSound (QSF)", untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
#ifdef KOG_HAS_SID
    if (is_sid_ext(ext)) {
        auto d = std::make_unique<SidDecoder>();
        if (d->open(path, subsong, untimed_secs, err)) return attach(std::move(d));
        return nullptr;
    }
#endif
    if (is_midi_ext(ext)) {
        if (ext == ".mid" || ext == ".midi" || ext == ".rmi" || ext == ".kar") {
            std::string sc_err;
            auto sc = std::make_unique<Sc55MidiDecoder>();
            if (sc->open(path, sc_err)) return attach(std::move(sc));
        }
        auto adl = std::make_unique<AdlMidiDecoder>();
        if (adl->open(path, err)) return attach(std::move(adl));
        return nullptr;
    }
    if (is_openmpt_ext(ext)) {
        auto d = std::make_unique<OpenMptDecoder>();
        if (d->open(path, err)) return attach(std::move(d));
        return nullptr;
    }
#ifdef KOG_HAS_FFMPEG
    if (is_standard_audio_ext(ext)) {
        std::string ff_err;
        auto d = std::make_unique<FfmpegDecoder>();
        if (d->open(path, ff_err)) return attach(std::move(d));
        /* For .wav, fall through to vgmstream in case it is a special game ADPCM WAV */
        if (ext != ".wav") {
            err = ff_err;
            return nullptr;
        }
    }
#endif
    /* vgmstream handles .xa, .dvi, .brstm, .adx, .dsp, .bcstm, .strm, .genh, .mib, .gms, special .wav, etc. */
    if (is_vgmstream_ext(ext_nd) || ext == ".wav") {
        auto d = std::make_unique<VgmstreamDecoder>();
        if (d->open(path, loop_count, err)) return attach(std::move(d));
        return nullptr;
    }

    /* Last-chance fallback: try vgmstream, then FFmpeg for unknown containers */
    {
        auto d = std::make_unique<VgmstreamDecoder>();
        if (d->open(path, loop_count, err)) return attach(std::move(d));
    }
#ifdef KOG_HAS_FFMPEG
    {
        auto d = std::make_unique<FfmpegDecoder>();
        if (d->open(path, err)) return attach(std::move(d));
    }
#endif
    if (err.empty()) err = "Unsupported format: " + ext;
    return nullptr;
}

/* ── Real-Time 512-Point Radix-2 FFT Spectrum & Oscilloscope Analyzer (Zero Audio-Thread Allocations) ── */
struct RealtimeAnalyzer {
    static constexpr size_t kN = 512;
    static constexpr size_t kHalf = kN / 2;
    static constexpr size_t kBands6 = 6;
    static constexpr size_t kBands40 = 40;
    static constexpr size_t kWave128 = 128;

    float hann[kN];
    uint16_t bitrev[kN];
    float tw_re[kHalf];
    float tw_im[kHalf];

    uint32_t cached_sr = 0;
    float f40_lo[kBands40];
    float f40_hi[kBands40];

    float mono[kN];
    float re[kN];
    float im[kN];
    float mag[kHalf];

    float smooth6[kBands6];
    float smooth40[kBands40];

    RealtimeAnalyzer() {
        constexpr float kTwoPi = 6.28318530717958647692f;
        for (size_t i = 0; i < kN; ++i) {
            hann[i] = 0.5f * (1.0f - std::cos(kTwoPi * static_cast<float>(i) / static_cast<float>(kN - 1)));
            uint16_t x = static_cast<uint16_t>(i);
            uint16_t r = 0;
            for (int b = 0; b < 9; ++b) {
                r = static_cast<uint16_t>((r << 1) | (x & 1));
                x >>= 1;
            }
            bitrev[i] = r;
        }
        for (size_t k = 0; k < kHalf; ++k) {
            float ang = -kTwoPi * static_cast<float>(k) / static_cast<float>(kN);
            tw_re[k] = std::cos(ang);
            tw_im[k] = std::sin(ang);
        }
        update_sr(44100);
        reset();
    }

    void update_sr(uint32_t sr) {
        if (sr == 0) sr = 44100;
        if (sr == cached_sr) return;
        cached_sr = sr;
        float f_min = 30.0f;
        float f_max = std::min(18000.0f, static_cast<float>(sr) * 0.45f);
        if (f_max <= f_min * 2.0f) f_max = f_min * 2.0f;
        float ratio = f_max / f_min;
        for (size_t b = 0; b < kBands40; ++b) {
            f40_lo[b] = f_min * std::pow(ratio, static_cast<float>(b) / static_cast<float>(kBands40));
            f40_hi[b] = f_min * std::pow(ratio, static_cast<float>(b + 1) / static_cast<float>(kBands40));
        }
    }

    void reset() {
        std::memset(smooth6, 0, sizeof(smooth6));
        std::memset(smooth40, 0, sizeof(smooth40));
    }

    void fft_inplace() {
        for (size_t len = 2; len <= kN; len <<= 1) {
            size_t half = len >> 1;
            size_t step = kN / len;
            for (size_t i = 0; i < kN; i += len) {
                size_t tw_idx = 0;
                for (size_t j = 0; j < half; ++j) {
                    float wr = tw_re[tw_idx];
                    float wi = tw_im[tw_idx];
                    tw_idx += step;
                    size_t u = i + j;
                    size_t v = u + half;
                    float tr = wr * re[v] - wi * im[v];
                    float ti = wr * im[v] + wi * re[v];
                    float ur = re[u];
                    float ui = im[u];
                    re[u] = ur + tr;
                    im[u] = ui + ti;
                    re[v] = ur - tr;
                    im[v] = ui - ti;
                }
            }
        }
    }

    static inline float db_to_norm(float amp) {
        float db = 20.0f * std::log10(amp + 1e-6f);
        float n = (db + 54.0f) / 48.0f;
        if (n < 0.0f) return 0.0f;
        if (n > 1.0f) return 1.0f;
        return n;
    }

    float sample_band_amp(float f_lo, float f_hi, float sr) const {
        float df = sr / static_cast<float>(kN);
        float bf_lo = f_lo / df;
        float bf_hi = f_hi / df;
        float max_bin = static_cast<float>(kHalf - 1);
        if (bf_lo > max_bin) bf_lo = max_bin;
        if (bf_hi > max_bin) bf_hi = max_bin;

        if (bf_hi - bf_lo < 1.0f) {
            float bf = 0.5f * (bf_lo + bf_hi);
            if (bf <= 1.0f) {
                return mag[1] * (0.72f + 0.28f * bf);
            }
            size_t b0 = static_cast<size_t>(bf);
            if (b0 >= kHalf - 1) return mag[kHalf - 1];
            float frac = bf - static_cast<float>(b0);
            return mag[b0] * (1.0f - frac) + mag[b0 + 1] * frac;
        }

        size_t k0 = static_cast<size_t>(std::max(1.0f, std::floor(bf_lo)));
        size_t k1 = static_cast<size_t>(std::min(max_bin, std::ceil(bf_hi)));
        if (k1 < k0) k1 = k0;
        float sum_sq = 0.0f;
        float peak = 0.0f;
        size_t count = (k1 - k0) + 1;
        for (size_t k = k0; k <= k1; ++k) {
            float m = mag[k];
            sum_sq += m * m;
            if (m > peak) peak = m;
        }
        float rms = std::sqrt(sum_sq / static_cast<float>(count));
        return std::max(rms, 0.72f * peak);
    }

    void analyze(const float *stereo, size_t nf, uint32_t sample_rate,
                 double out_lvl6[kBands6], float out_spec40[kBands40], float out_wave128[kWave128]) {
        update_sr(sample_rate);
        size_t n = std::min(nf, kN);
        float sum = 0.0f;
        for (size_t i = 0; i < n; ++i) {
            float m = 0.5f * (stereo[i * 2] + stereo[i * 2 + 1]);
            mono[i] = m;
            sum += m;
        }
        for (size_t i = n; i < kN; ++i) {
            mono[i] = 0.0f;
        }
        float dc = (n > 0) ? (sum / static_cast<float>(n)) : 0.0f;

        size_t wsrc = (n > 0) ? n : kN;
        for (size_t i = 0; i < kWave128; ++i) {
            size_t idx = (i * wsrc) / kWave128;
            float v = mono[idx];
            if (v > 1.0f) v = 1.0f;
            else if (v < -1.0f) v = -1.0f;
            out_wave128[i] = v;
        }

        for (size_t i = 0; i < kN; ++i) {
            uint16_t bi = bitrev[i];
            re[bi] = (mono[i] - dc) * hann[i];
            im[bi] = 0.0f;
        }
        fft_inplace();

        constexpr float kScale = 4.0f / static_cast<float>(kN);
        for (size_t k = 0; k < kHalf; ++k) {
            mag[k] = std::hypot(re[k], im[k]) * kScale;
        }

        static constexpr float kEdges6[7] = {20.0f, 120.0f, 350.0f, 1000.0f, 3000.0f, 8000.0f, 18000.0f};
        float sr_f = static_cast<float>(cached_sr);
        for (size_t b = 0; b < kBands6; ++b) {
            float raw = db_to_norm(sample_band_amp(kEdges6[b], kEdges6[b + 1], sr_f));
            float alpha = (raw > smooth6[b]) ? 0.65f : 0.22f;
            smooth6[b] += alpha * (raw - smooth6[b]);
            out_lvl6[b] = static_cast<double>(smooth6[b]);
        }
        for (size_t b = 0; b < kBands40; ++b) {
            float raw = db_to_norm(sample_band_amp(f40_lo[b], f40_hi[b], sr_f));
            float alpha = (raw > smooth40[b]) ? 0.70f : 0.25f;
            smooth40[b] += alpha * (raw - smooth40[b]);
            out_spec40[b] = smooth40[b];
        }
    }
};

/* ── Persistent In-Process Playback Engine (Single Dedicated Pthread) ── */
struct VisSnapshot {
    double levels6[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    float spectrum40[40] = {};
    float wave128[128] = {};
    bool has_data = false;
};

struct EngineState {
    std::mutex ctrl_mutex;
    std::thread play_thread;

    std::atomic<bool> stop_req{false};
    std::atomic<bool> playing{false};
    std::atomic<bool> paused{false};
    std::atomic<bool> eof_flag{false};
    std::atomic<bool> err_flag{false};
    std::atomic<int64_t> pos_ms{0};
    std::atomic<int64_t> dur_ms{0};

    std::atomic<int32_t> vol_pct{75};
    std::atomic<bool> muted{false};
    std::atomic<int32_t> mute_mask{0};
    std::atomic<uint32_t> mute_gen{0};

    std::atomic<bool> eq_enabled{false};
    std::atomic<int32_t> eq_bands[10]{};
    std::atomic<uint32_t> eq_gen{0};

    std::atomic<bool> seek_pending{false};
    std::atomic<int64_t> seek_target_ms{0};

    std::mutex str_mutex;
    std::string last_error;
    std::string active_decoder;

    std::mutex vis_mutex;
    VisSnapshot vis;

    void clear_vis() {
        std::lock_guard<std::mutex> lk(vis_mutex);
        std::memset(vis.levels6, 0, sizeof(vis.levels6));
        std::memset(vis.spectrum40, 0, sizeof(vis.spectrum40));
        std::memset(vis.wave128, 0, sizeof(vis.wave128));
        vis.has_data = false;
    }

    void publish_vis(const double l6[6], const float s40[40], const float w128[128]) {
        std::lock_guard<std::mutex> lk(vis_mutex);
        std::memcpy(vis.levels6, l6, sizeof(vis.levels6));
        std::memcpy(vis.spectrum40, s40, sizeof(vis.spectrum40));
        std::memcpy(vis.wave128, w128, sizeof(vis.wave128));
        vis.has_data = true;
    }

    void set_error(const std::string &e) {
        std::lock_guard<std::mutex> lk(str_mutex);
        last_error = e;
        err_flag.store(true, std::memory_order_release);
    }

    void set_decoder_name(const std::string &d) {
        std::lock_guard<std::mutex> lk(str_mutex);
        active_decoder = d;
    }

    void stop_unlocked() {
        stop_req.store(true, std::memory_order_release);
        g_decoder_cancelled.store(true, std::memory_order_release);
        if (play_thread.joinable()) {
            play_thread.join();
        }
        playing.store(false, std::memory_order_release);
        paused.store(false, std::memory_order_release);
        g_decoder_cancelled.store(false, std::memory_order_release);
        clear_vis();
    }
};

static EngineState g_eng;

/* ── Probe Storage (for simple FFI getters) ── */
struct ProbeCache {
    std::mutex mutex;
    bool ok = false;
    int64_t duration_sec = 0;
    double rms_db = -999.0;
    std::string decoder;
    std::string title;
    std::string artist;
    std::string album;
    std::string system_name;
    std::string rms_label = "N/A";
    std::string error;
    std::vector<std::string> voices;
};
static ProbeCache g_probe;

static double compute_rms_dbfs(const float *samples, size_t count) {
    if (!samples || count == 0) return -999.0;
    double sum_sq = 0.0;
    for (size_t i = 0; i < count; ++i) {
        double v = static_cast<double>(samples[i]);
        sum_sq += v * v;
    }
    double rms = std::sqrt(sum_sq / static_cast<double>(count));
    if (rms <= 1e-9) return -999.0;
    return 20.0 * std::log10(rms);
}

static std::string format_rms_label(double db) {
    if (db <= -120.0) return "-inf dBFS";
    char buf[32];
    std::snprintf(buf, sizeof(buf), "%.1f dBFS", db);
    return buf;
}

/* ── Public C API ── */
extern "C" {

int32_t kog_dec_init(void) {
    /* Ignore SIGPIPE so cancelling pipe-streamed embedded decoders never kills Kog */
    std::signal(SIGPIPE, SIG_IGN);
    g_pulse.init();
    g_gme.init();
    g_openmpt.init();
    g_archive.init();
    return 1;
}

void kog_dec_shutdown(void) {
    std::lock_guard<std::mutex> lk(g_eng.ctrl_mutex);
    g_eng.stop_unlocked();
}

const char *kog_dec_list_decoders(void) {
    static std::string list;
    if (list.empty()) {
        kog_dec_init();
        std::vector<std::string> d;
        d.push_back("libvgm");
        if (g_gme.init()) d.push_back("libgme");
        d.push_back("libupse");
#ifdef KOG_HAS_PSF2
        d.push_back("play-psf2");
#endif
        d.push_back("mgba");
        d.push_back("melonds");
        d.push_back("lazyusf2");
        d.push_back("highly-theoretical");
        d.push_back("highly-quixotic");
        d.push_back("sseqplayer");
        d.push_back("vgmstream");
#ifdef KOG_HAS_SID
        d.push_back("libsidplayfp");
#endif
        d.push_back("nuked-sc55");
        d.push_back("libadlmidi");
        if (g_openmpt.init()) d.push_back("libopenmpt");
#ifdef KOG_HAS_FFMPEG
        d.push_back("ffmpeg");
#endif
        if (g_archive.init()) d.push_back("libarchive");
        for (size_t i = 0; i < d.size(); ++i) {
            if (i) list += ",";
            list += d[i];
        }
    }
    return list.c_str();
}

int32_t kog_dec_can_handle(const char *path) {
    if (!path || !path[0]) return 0;
    std::string p(path);
    /* Archive paths ("arc :: member"): always extract & decode via libkog_decoders */
    if (p.find(" :: ") != std::string::npos) return 1;
    std::string ext = path_extension_lower(p);
#ifdef KOG_HAS_FFMPEG
    if (is_standard_audio_ext(ext)) return 1;
#else
    if (is_standard_audio_ext(ext)) return 0;
#endif
    if (is_libvgm_ext(ext) || is_gme_ext(ext) || is_psf1_ext(ext) ||
        is_gsf_ext(ext) || is_2sf_ext(ext) || is_usf_ext(ext) ||
        is_sdsf_ext(ext) || is_ncsf_ext(ext) || is_qsf_ext(ext) ||
        is_midi_ext(ext) || is_openmpt_ext(ext)) {
        return 1;
    }
#ifdef KOG_HAS_SID
    if (is_sid_ext(ext)) return 1;
#endif
#ifdef KOG_HAS_PSF2
    if (is_psf2_ext(ext)) return 1;
#endif
    if (is_vgmstream_ext(path_ext_no_dot(p))) return 1;
    return 0;
}

void kog_dec_set_eq_bands(int32_t eq_enabled, const int32_t *bands_10) {
    g_eng.eq_enabled.store(eq_enabled != 0, std::memory_order_release);
    if (bands_10) {
        for (int i = 0; i < 10; ++i) {
            int32_t v = std::clamp(bands_10[i], -12, 12);
            g_eng.eq_bands[i].store(v, std::memory_order_relaxed);
        }
    }
    g_eng.eq_gen.fetch_add(1, std::memory_order_release);
}

void kog_dec_set_eq_str(int32_t eq_enabled, const char *bands_csv) {
    int32_t arr[10] = {0};
    if (bands_csv && bands_csv[0]) {
        std::stringstream ss(bands_csv);
        std::string tok;
        int idx = 0;
        while (idx < 10 && std::getline(ss, tok, ',')) {
            arr[idx++] = std::clamp(static_cast<int32_t>(std::strtol(tok.c_str(), nullptr, 10)), -12, 12);
        }
    }
    kog_dec_set_eq_bands(eq_enabled, arr);
}

void kog_dec_set_volume(int32_t vol_pct, int32_t muted) {
    g_eng.vol_pct.store(std::clamp(vol_pct, 0, 100), std::memory_order_release);
    g_eng.muted.store(muted != 0, std::memory_order_release);
}

void kog_dec_set_mute_mask(int32_t mute_mask) {
    g_eng.mute_mask.store(mute_mask, std::memory_order_release);
    g_eng.mute_gen.fetch_add(1, std::memory_order_release);
}

int32_t kog_dec_set_pause(int32_t paused) {
    bool p = (paused != 0);
    g_eng.paused.store(p, std::memory_order_release);
    if (p) {
        g_eng.clear_vis();
    }
    return 1;
}

int32_t kog_dec_seek_ms(int64_t pos_ms) {
    if (!g_eng.playing.load(std::memory_order_acquire)) return 0;
    if (pos_ms < 0) pos_ms = 0;
    g_eng.seek_target_ms.store(pos_ms, std::memory_order_release);
    g_eng.seek_pending.store(true, std::memory_order_release);
    g_eng.pos_ms.store(pos_ms, std::memory_order_release);
    return 1;
}

void kog_dec_stop(void) {
    std::lock_guard<std::mutex> lk(g_eng.ctrl_mutex);
    g_eng.stop_unlocked();
}

int32_t kog_dec_play(const char *path,
                     int64_t start_ms,
                     int32_t vol_pct,
                     int32_t muted,
                     int32_t mute_mask,
                     int32_t loop_count,
                     int32_t untimed_secs) {
    if (!path || !path[0]) return 0;
    kog_dec_init();

    std::lock_guard<std::mutex> lk(g_eng.ctrl_mutex);
    g_eng.stop_unlocked();

    g_eng.stop_req.store(false, std::memory_order_release);
    g_eng.eof_flag.store(false, std::memory_order_release);
    g_eng.err_flag.store(false, std::memory_order_release);
    g_eng.paused.store(false, std::memory_order_release);
    g_eng.seek_pending.store(false, std::memory_order_release);
    g_eng.vol_pct.store(std::clamp(vol_pct, 0, 100), std::memory_order_release);
    g_eng.muted.store(muted != 0, std::memory_order_release);
    g_eng.mute_mask.store(mute_mask, std::memory_order_release);
    g_eng.pos_ms.store(start_ms > 0 ? start_ms : 0, std::memory_order_release);
    g_eng.dur_ms.store(0, std::memory_order_release);
    {
        std::lock_guard<std::mutex> slk(g_eng.str_mutex);
        g_eng.last_error.clear();
        g_eng.active_decoder.clear();
    }

    /* Open decoder synchronously on play() so errors are reported IMMEDIATELY (never silent failure!) */
    std::string err;
    std::unique_ptr<DecoderBase> dec = open_any_decoder(path, loop_count, untimed_secs, mute_mask, err);
    if (!dec) {
        g_eng.set_error(err);
        return 0;
    }

    uint32_t sr = dec->meta.sample_rate ? dec->meta.sample_rate : 44100;
    uint64_t total_f = dec->meta.total_frames;
    int64_t total_ms = (total_f > 0) ? static_cast<int64_t>((total_f * 1000ULL) / sr) : 0;
    g_eng.dur_ms.store(total_ms, std::memory_order_release);
    g_eng.set_decoder_name(dec->meta.decoder_name);

    uint64_t start_frame = 0;
    if (start_ms > 0) {
        start_frame = (static_cast<uint64_t>(start_ms) * sr) / 1000ULL;
        dec->seek_frame(start_frame);
    }

    /* Open PipeWire / PulseAudio Simple sink */
    if (!g_pulse.init()) {
        g_eng.set_error("libpulse-simple.so.0 unavailable");
        return 0;
    }
    pa_sample_spec_compat ss{};
    ss.format = 3; /* PA_SAMPLE_S16LE */
    ss.rate = sr;
    ss.channels = 2;
    pa_buffer_attr_compat battr{};
    uint32_t target_bytes = (sr / 20) * 4; /* ~50ms low-latency buffer for instant pause/seek/volume */
    battr.maxlength = target_bytes * 4;
    battr.tlength   = target_bytes;
    battr.prebuf    = static_cast<uint32_t>(-1);
    battr.minreq    = static_cast<uint32_t>(-1);
    battr.fragsize  = static_cast<uint32_t>(-1);
    int pa_err = 0;
    void *pa = g_pulse.simple_new(nullptr, "Kog", 1 /* PA_STREAM_PLAYBACK */, nullptr,
                                  "Kog Audio", &ss, nullptr, &battr, &pa_err);
    if (!pa) {
        g_eng.set_error("pa_simple_new failed (code " + std::to_string(pa_err) + ")");
        return 0;
    }

    g_eng.playing.store(true, std::memory_order_release);

    /* Transfer ownership of dec + pa to dedicated playback pthread */
    DecoderBase *raw_dec = dec.release();
    g_eng.play_thread = std::thread([raw_dec, pa, sr, start_frame]() {
        std::unique_ptr<DecoderBase> decoder(raw_dec);
        EqProcessor eq;
        RealtimeAnalyzer analyzer;
        double lv6[6] = {};
        float sp40[40] = {};
        float w128[128] = {};
        uint32_t last_eq_gen = UINT32_MAX;
        uint32_t last_mute_gen = g_eng.mute_gen.load(std::memory_order_acquire);
        uint64_t played_frames = start_frame;

        constexpr size_t kChunkFrames = 512; /* ~11.6ms at 44.1kHz -> ultra-responsive volume/pause/seek */
        std::vector<float> fbuf(kChunkFrames * 2);
        std::vector<int16_t> sbuf(kChunkFrames * 2);
        bool was_paused = false;

        while (!g_eng.stop_req.load(std::memory_order_acquire)) {
            /* Handle live seek */
            if (g_eng.seek_pending.exchange(false, std::memory_order_acq_rel)) {
                int64_t tms = g_eng.seek_target_ms.load(std::memory_order_acquire);
                uint64_t tf = (tms > 0) ? (static_cast<uint64_t>(tms) * sr) / 1000ULL : 0ULL;
                if (decoder->seek_frame(tf)) {
                    played_frames = tf;
                    eq.reset();
                    analyzer.reset();
                    if (g_pulse.simple_flush) {
                        int fe = 0;
                        g_pulse.simple_flush(pa, &fe);
                    }
                }
            }

            /* Handle live pause */
            if (g_eng.paused.load(std::memory_order_acquire)) {
                if (!was_paused) {
                    analyzer.reset();
                    g_eng.clear_vis();
                    if (g_pulse.simple_flush) {
                        int fe = 0;
                        g_pulse.simple_flush(pa, &fe);
                    }
                    was_paused = true;
                }
                ::usleep(12000);
                continue;
            }
            was_paused = false;

            /* Sync live EQ */
            uint32_t eg = g_eng.eq_gen.load(std::memory_order_acquire);
            if (eg != last_eq_gen) {
                last_eq_gen = eg;
                int32_t gains[10];
                for (int i = 0; i < 10; ++i) gains[i] = g_eng.eq_bands[i].load(std::memory_order_relaxed);
                eq.configure(static_cast<float>(sr), g_eng.eq_enabled.load(std::memory_order_acquire), gains);
            }

            /* Sync live hardware voice mute mask */
            uint32_t mg = g_eng.mute_gen.load(std::memory_order_acquire);
            if (mg != last_mute_gen) {
                last_mute_gen = mg;
                decoder->set_mute_mask(g_eng.mute_mask.load(std::memory_order_acquire));
            }

            int64_t got = decoder->render_stereo(fbuf.data(), kChunkFrames);
            if (got < 0) {
                g_eng.clear_vis();
                g_eng.set_error("Decoder render error");
                break;
            }
            if (got == 0) {
                g_eng.clear_vis();
                if (!g_eng.stop_req.load(std::memory_order_acquire)) {
                    if (g_pulse.simple_drain) {
                        int de = 0;
                        g_pulse.simple_drain(pa, &de);
                    }
                    g_eng.eof_flag.store(true, std::memory_order_release);
                }
                break;
            }

            size_t nf = static_cast<size_t>(got);
            eq.process_stereo(fbuf.data(), nf);

            /* Real-time 512-pt FFT spectrum + 128-sample oscilloscope analysis (pre-volume/mute) */
            analyzer.analyze(fbuf.data(), nf, sr, lv6, sp40, w128);
            if (!g_eng.paused.load(std::memory_order_acquire) && !g_eng.stop_req.load(std::memory_order_acquire)) {
                g_eng.publish_vis(lv6, sp40, w128);
            }

            float gain = g_eng.muted.load(std::memory_order_acquire)
                ? 0.0f
                : (static_cast<float>(g_eng.vol_pct.load(std::memory_order_acquire)) / 100.0f);

            for (size_t i = 0; i < nf * 2; ++i) {
                float v = fbuf[i] * gain;
                if (v > 1.0f) v = 1.0f;
                else if (v < -1.0f) v = -1.0f;
                sbuf[i] = static_cast<int16_t>(std::lrintf(v * 32767.0f));
            }

            int we = 0;
            if (g_pulse.simple_write(pa, sbuf.data(), nf * 4, &we) < 0) {
                if (!g_eng.stop_req.load(std::memory_order_acquire)) {
                    g_eng.set_error("pa_simple_write failed (code " + std::to_string(we) + ")");
                }
                break;
            }
            played_frames += nf;
            g_eng.pos_ms.store(static_cast<int64_t>((played_frames * 1000ULL) / sr), std::memory_order_release);
        }

        g_eng.clear_vis();
        if (g_eng.stop_req.load(std::memory_order_acquire) && g_pulse.simple_flush) {
            int fe = 0;
            g_pulse.simple_flush(pa, &fe);
        }
        g_pulse.simple_free(pa);
        g_eng.playing.store(false, std::memory_order_release);
    });

    return 1;
}

int32_t kog_dec_is_playing(void) { return g_eng.playing.load(std::memory_order_acquire) ? 1 : 0; }
int32_t kog_dec_is_paused(void)  { return g_eng.paused.load(std::memory_order_acquire) ? 1 : 0; }
int64_t kog_dec_position_ms(void){ return g_eng.pos_ms.load(std::memory_order_acquire); }
int64_t kog_dec_duration_ms(void){ return g_eng.dur_ms.load(std::memory_order_acquire); }
int32_t kog_dec_is_eof(void)     { return g_eng.eof_flag.load(std::memory_order_acquire) ? 1 : 0; }
int32_t kog_dec_has_error(void)  { return g_eng.err_flag.load(std::memory_order_acquire) ? 1 : 0; }

const char *kog_dec_last_error(void) {
    static thread_local std::string copy;
    std::lock_guard<std::mutex> lk(g_eng.str_mutex);
    copy = g_eng.last_error;
    return copy.c_str();
}

const char *kog_dec_active_decoder(void) {
    static thread_local std::string copy;
    std::lock_guard<std::mutex> lk(g_eng.str_mutex);
    copy = g_eng.active_decoder;
    return copy.c_str();
}

int32_t kog_dec_get_levels_6(double *out_6) {
    if (!out_6) return 0;
    if (!g_eng.playing.load(std::memory_order_acquire) ||
        g_eng.paused.load(std::memory_order_acquire) ||
        g_eng.eof_flag.load(std::memory_order_acquire)) {
        for (int i = 0; i < 6; ++i) out_6[i] = 0.0;
        return 0;
    }
    std::lock_guard<std::mutex> lk(g_eng.vis_mutex);
    if (!g_eng.vis.has_data) {
        for (int i = 0; i < 6; ++i) out_6[i] = 0.0;
        return 0;
    }
    for (int i = 0; i < 6; ++i) {
        out_6[i] = g_eng.vis.levels6[i];
    }
    return 1;
}

const char *kog_dec_get_visualizer_json(void) {
    static thread_local std::string json_buf;
    float spec[40] = {};
    float wave[128] = {};
    bool active = g_eng.playing.load(std::memory_order_acquire) &&
                  !g_eng.paused.load(std::memory_order_acquire) &&
                  !g_eng.eof_flag.load(std::memory_order_acquire);
    if (active) {
        std::lock_guard<std::mutex> lk(g_eng.vis_mutex);
        if (g_eng.vis.has_data) {
            std::memcpy(spec, g_eng.vis.spectrum40, sizeof(spec));
            std::memcpy(wave, g_eng.vis.wave128, sizeof(wave));
        } else {
            active = false;
        }
    }
    json_buf.clear();
    json_buf.reserve(1536);
    json_buf += "{\"wave\":[";
    char num[24];
    for (int i = 0; i < 128; ++i) {
        if (i) json_buf += ',';
        float v = active ? wave[i] : 0.0f;
        if (std::fabs(v) < 0.0005f) {
            json_buf += '0';
        } else {
            int n = std::snprintf(num, sizeof(num), "%.3f", static_cast<double>(v));
            if (n > 0) json_buf.append(num, static_cast<size_t>(n));
        }
    }
    json_buf += "],\"spectrum\":[";
    for (int i = 0; i < 40; ++i) {
        if (i) json_buf += ',';
        float v = active ? spec[i] : 0.0f;
        if (v < 0.0005f) {
            json_buf += '0';
        } else {
            int n = std::snprintf(num, sizeof(num), "%.3f", static_cast<double>(v));
            if (n > 0) json_buf.append(num, static_cast<size_t>(n));
        }
    }
    json_buf += "]}";
    return json_buf.c_str();
}

/* ── Probe & Direct PCM RMS Verification ── */
int32_t kog_dec_decode_rms(const char *path,
                           int32_t max_frames,
                           double *out_rms_db,
                           int64_t *out_frames_decoded,
                           char *out_decoder,
                           size_t out_decoder_cap,
                           char *out_error,
                           size_t out_error_cap) {
    if (out_rms_db) *out_rms_db = -999.0;
    if (out_frames_decoded) *out_frames_decoded = 0;
    if (out_decoder && out_decoder_cap) out_decoder[0] = '\0';
    if (out_error && out_error_cap) out_error[0] = '\0';
    if (!path || !path[0]) return 0;

    kog_dec_init();
    std::string err;
    auto dec = open_any_decoder(path, 2, 180, 0, err);
    if (!dec) {
        if (out_error && out_error_cap) std::snprintf(out_error, out_error_cap, "%s", err.c_str());
        return 0;
    }
    if (out_decoder && out_decoder_cap) {
        std::snprintf(out_decoder, out_decoder_cap, "%s", dec->meta.decoder_name.c_str());
    }
    size_t target = (max_frames > 0) ? static_cast<size_t>(max_frames) : 44100u;
    std::vector<float> pcm;
    pcm.reserve(target * 2);
    std::array<float, 2048> chunk{};
    size_t total = 0;
    while (total < target) {
        size_t want = std::min<size_t>(1024, target - total);
        int64_t got = dec->render_stereo(chunk.data(), want);
        if (got <= 0) break;
        pcm.insert(pcm.end(), chunk.begin(), chunk.begin() + got * 2);
        total += static_cast<size_t>(got);
    }
    if (out_frames_decoded) *out_frames_decoded = static_cast<int64_t>(total);
    if (out_rms_db) *out_rms_db = compute_rms_dbfs(pcm.data(), pcm.size());
    return total > 0 ? 1 : 0;
}

int32_t kog_dec_probe_file(const char *path, int32_t loop_count, int32_t untimed_secs) {
    std::lock_guard<std::mutex> lk(g_probe.mutex);
    g_probe.ok = false;
    g_probe.duration_sec = 0;
    g_probe.rms_db = -999.0;
    g_probe.decoder.clear();
    g_probe.title.clear();
    g_probe.artist.clear();
    g_probe.album.clear();
    g_probe.system_name.clear();
    g_probe.rms_label = "N/A";
    g_probe.error.clear();
    g_probe.voices.clear();

    if (!path || !path[0]) return 0;
    kog_dec_init();

    std::string err;
    auto dec = open_any_decoder(path, loop_count, untimed_secs, 0, err);
    if (!dec) {
        g_probe.error = err;
        return 0;
    }

    uint32_t sr = dec->meta.sample_rate ? dec->meta.sample_rate : 44100;
    g_probe.ok = true;
    g_probe.decoder = dec->meta.decoder_name;
    g_probe.title = dec->meta.title;
    g_probe.artist = dec->meta.artist;
    g_probe.album = dec->meta.album;
    g_probe.system_name = dec->meta.system_name;
    g_probe.voices = dec->meta.voices;
    g_probe.duration_sec = (dec->meta.total_frames > 0)
        ? static_cast<int64_t>(dec->meta.total_frames / sr)
        : (untimed_secs > 0 ? untimed_secs : 0);

    /* Decode up to ~2.5s for real PCM RMS measurement (breaks immediately on pass 0 once audible > -40 dBFS) */
    std::vector<float> buf(2048 * 2);
    double best_db = -999.0;
    for (int pass = 0; pass < 40; ++pass) {
        int64_t got = dec->render_stereo(buf.data(), 2048);
        if (got <= 0) break;
        double db = compute_rms_dbfs(buf.data(), static_cast<size_t>(got) * 2);
        if (db > best_db) best_db = db;
        if (best_db > -40.0) break;
    }
    g_probe.rms_db = best_db;
    g_probe.rms_label = format_rms_label(best_db);
    return 1;
}

const char *kog_dec_probe_decoder(void)      { return g_probe.decoder.c_str(); }
const char *kog_dec_probe_title(void)        { return g_probe.title.c_str(); }
const char *kog_dec_probe_artist(void)       { return g_probe.artist.c_str(); }
const char *kog_dec_probe_album(void)        { return g_probe.album.c_str(); }
const char *kog_dec_probe_system(void)       { return g_probe.system_name.c_str(); }
int64_t     kog_dec_probe_duration_sec(void) { return g_probe.duration_sec; }
const char *kog_dec_probe_rms_label(void)    { return g_probe.rms_label.c_str(); }
double      kog_dec_probe_rms_db(void)       { return g_probe.rms_db; }
int32_t     kog_dec_probe_voice_count(void)  { return static_cast<int32_t>(g_probe.voices.size()); }
const char *kog_dec_probe_voice_name(int32_t index) {
    if (index < 0 || static_cast<size_t>(index) >= g_probe.voices.size()) return "";
    return g_probe.voices[static_cast<size_t>(index)].c_str();
}
const char *kog_dec_probe_error(void)        { return g_probe.error.c_str(); }

} /* extern "C" */
