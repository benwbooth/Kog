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
#include <chrono>
#include <cmath>
#include <csignal>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <deque>
#include <dirent.h>
#include <dlfcn.h>
#include <errno.h>
#include <filesystem>
#include <fstream>
#include <limits>
#include <map>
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

/* Voice inspection functions compiled into libkog_bridges.a */
size_t kog_libvgm_inspect(kog_libvgm *decoder, KogVoice *out, size_t capacity);
size_t kog_gsf_inspect(KogGsf *decoder, KogVoice *out, size_t capacity, double *ahead);
size_t kog_usf_inspect(KogUsf *decoder, KogVoice *out, size_t capacity);
size_t kog_sdsf_inspect(KogSdsf *decoder, KogVoice *out, size_t capacity);
size_t kog_qsf_inspect(KogQsf *decoder, KogVoice *out, size_t capacity);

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

/* ── Embedded Helper Hooks & Live Channel Inspection Engine ── */
static std::atomic<bool> g_decoder_cancelled{false};
static std::atomic<bool> g_insp_enabled{false};
static std::atomic<bool> g_insp_pinned{false};
static std::atomic<bool> g_insp_live_session{false};
static std::atomic<int>  g_insp_suppress_depth{0};
static std::atomic<int64_t> g_insp_last_query_ms{0};

static int64_t insp_steady_ms() {
    using namespace std::chrono;
    return duration_cast<milliseconds>(steady_clock::now().time_since_epoch()).count();
}

struct InspSuppressGuard {
    InspSuppressGuard()  { g_insp_suppress_depth.fetch_add(1, std::memory_order_acq_rel); }
    ~InspSuppressGuard() { g_insp_suppress_depth.fetch_sub(1, std::memory_order_acq_rel); }
};

struct InspField {
    std::string name;
    std::string value;
    bool operator==(const InspField &o) const { return name == o.name && value == o.value; }
    bool operator!=(const InspField &o) const { return !(*this == o); }
};

struct InspNote {
    float key = 0.0f;
    float velocity = 0.0f;
    bool held = true;
};

struct InspPad {
    std::string label;
    float level = 0.0f;
};

struct InspChannel {
    uint32_t id = 0;
    std::string name;
    std::string kind = "tonal"; /* tonal, noise, sample, percussion, mixed */
    std::vector<InspNote> notes;
    std::string instrument;
    float level = 0.0f;
    float pan = 0.0f;
    bool active = false;
    std::vector<InspField> fields;
    std::vector<InspPad> pads;

    const std::string *field(const char *nm) const {
        for (const auto &f : fields) {
            if (f.name == nm) return &f.value;
        }
        return nullptr;
    }

    bool has_relative_pitch() const {
        const auto *v = field("Pitch basis");
        return v && v->rfind("Relative", 0) == 0;
    }
};

struct InspCell {
    uint32_t channel = 0;
    std::string notes;
    std::string instrument;
    std::string volume;
    std::vector<InspField> effects;
};

struct InspRow {
    double time = 0.0;
    std::string label;
    std::vector<InspCell> cells;
    std::vector<InspField> global;
};

struct InspPianoLane {
    uint32_t id = 0;
    std::string name;
    float hue = 200.0f;
    float low = 127.0f;
    float high = -1.0f;
};

struct InspPianoBar {
    size_t lane = 0;
    float key = 60.0f;
    double start = 0.0;
    double end = 0.0;
    float velocity = 0.8f;
};

struct InspMmlSpan {
    double start = 0.0;
    double end = 0.0;
    float key = -1.0f;
    float velocity = 0.8f;
    bool is_hit = false;
};

struct InspMmlTrack {
    uint32_t ch_id = 0;
    std::string label;
    std::string name;
    std::string kind;
    std::vector<InspMmlSpan> spans;
    int open_span = -1;
};

struct InspMmlToken {
    std::string text;
    const char *color = "#dce3e8";
    bool bold = false;
    double start_sec = -1.0;
    double end_sec = -1.0;
};

struct InspMmlBarBlock {
    int bar_start = 0; /* 0-based bar index */
    int bar_end = 0;   /* exclusive */
    double start_sec = 0.0;
    double end_sec = 0.0;
    std::string plain_text;
    std::vector<InspMmlToken> tokens;
};

static std::string insp_note_name(float key) {
    if (!std::isfinite(key)) return "—";
    int rounded = static_cast<int>(std::lround(key));
    static const char *kNames[12] = {
        "C-", "C#", "D-", "D#", "E-", "F-", "F#", "G-", "G#", "A-", "A#", "B-"
    };
    int semi = ((rounded % 12) + 12) % 12;
    int oct = (rounded - semi) / 12 - 1;
    char buf[16];
    std::snprintf(buf, sizeof(buf), "%s%d", kNames[semi], oct);
    return buf;
}

static std::string insp_mml_track_label(size_t index) {
    std::string out;
    size_t n = index;
    do {
        out.insert(out.begin(), static_cast<char>('A' + (n % 26)));
        if (n < 26) break;
        n = (n / 26) - 1;
    } while (true);
    return out;
}

static void insp_json_escape(std::string &out, const std::string &s) {
    out.push_back('"');
    for (unsigned char c : s) {
        switch (c) {
            case '"':  out += "\\\""; break;
            case '\\': out += "\\\\"; break;
            case '\b': out += "\\b"; break;
            case '\f': out += "\\f"; break;
            case '\n': out += "\\n"; break;
            case '\r': out += "\\r"; break;
            case '\t': out += "\\t"; break;
            default:
                if (c < 0x20) {
                    char buf[8];
                    std::snprintf(buf, sizeof(buf), "\\u%04x", c);
                    out += buf;
                } else if (c >= 0x80) {
                    /* Preserve valid UTF-8 bytes as-is; keep ASCII/UTF-8 safe */
                    out.push_back(static_cast<char>(c));
                } else {
                    out.push_back(static_cast<char>(c));
                }
                break;
        }
    }
    out.push_back('"');
}

static void insp_json_num(std::string &out, double v, int prec = 4) {
    if (!std::isfinite(v)) {
        out += '0';
        return;
    }
    char buf[48];
    int n = std::snprintf(buf, sizeof(buf), "%.*f", prec, v);
    if (n <= 0) { out += '0'; return; }
    /* Trim trailing zeros after decimal point for compact JSON */
    char *dot = std::strchr(buf, '.');
    if (dot) {
        char *end = buf + n - 1;
        while (end > dot && *end == '0') { *end-- = '\0'; }
        if (end == dot) *end = '\0';
    }
    if (std::strcmp(buf, "-0") == 0) { out += '0'; return; }
    out += buf;
}

static std::string insp_html_escape(const std::string &s) {
    std::string out;
    out.reserve(s.size() + 16);
    for (char c : s) {
        switch (c) {
            case '&': out += "&amp;"; break;
            case '<': out += "&lt;"; break;
            case '>': out += "&gt;"; break;
            case '"': out += "&quot;"; break;
            default:  out.push_back(c); break;
        }
    }
    return out;
}

static float insp_lane_hue(size_t idx) {
    return std::fmod(200.0f + static_cast<float>(idx) * 137.508f, 360.0f);
}

static std::string insp_trim_str(const std::string &s) {
    size_t a = 0;
    while (a < s.size() && (s[a] == ' ' || s[a] == '\t' || s[a] == '\r' || s[a] == '\n')) ++a;
    size_t b = s.size();
    while (b > a && (s[b - 1] == ' ' || s[b - 1] == '\t' || s[b - 1] == '\r' || s[b - 1] == '\n')) --b;
    return s.substr(a, b - a);
}

static bool insp_parse_hex_u32(const std::string &s, uint32_t &out) {
    std::string t = insp_trim_str(s);
    if (t.empty()) return false;
    char *end = nullptr;
    unsigned long v = std::strtoul(t.c_str(), &end, 16);
    if (!end || *end != '\0') return false;
    out = static_cast<uint32_t>(v);
    return true;
}

static bool insp_parse_dec_u32(const std::string &s, uint32_t &out) {
    std::string t = insp_trim_str(s);
    if (t.empty()) return false;
    char *end = nullptr;
    unsigned long v = std::strtoul(t.c_str(), &end, 10);
    if (!end || *end != '\0') return false;
    out = static_cast<uint32_t>(v);
    return true;
}

static void insp_remember_sample(std::vector<std::string> &seen, const std::string &addr) {
    auto it = std::find(seen.begin(), seen.end(), addr);
    if (it != seen.end()) {
        seen.erase(it);
    } else if (seen.size() >= 16) {
        seen.erase(seen.begin());
    }
    seen.push_back(addr);
}

static bool insp_noise_pads(const InspChannel &ch, std::vector<std::string> &labels, size_t &lit) {
    auto sixteen = [&](uint32_t l) {
        labels.clear();
        for (uint32_t i = 0; i < 16; ++i) {
            char b[4];
            std::snprintf(b, sizeof(b), "%X", i);
            labels.emplace_back(b);
        }
        lit = std::min<uint32_t>(l, 15u);
        return true;
    };
    uint32_t val = 0;
    if (const auto *f = ch.field("Rate/mode"); f && insp_parse_hex_u32(*f, val)) {
        return sixteen(15u - (val & 0x0Fu));
    }
    if (ch.name.rfind("SN76489", 0) == 0) {
        if (const auto *f = ch.field("Period"); f && insp_parse_dec_u32(*f, val)) {
            labels = {"Low", "Mid", "High", "Tone 3"};
            lit = (val == 64) ? 0 : (val == 32 ? 1 : (val == 16 ? 2 : 3));
            return true;
        }
    }
    if (const auto *f = ch.field("Shift"); f && insp_parse_dec_u32(*f, val)) {
        return sixteen(15u - std::min<uint32_t>(val, 15u));
    }
    if (ch.name.rfind("GB Noise", 0) == 0) {
        if (const auto *f = ch.field("Frequency"); f && insp_parse_hex_u32(*f, val)) {
            return sixteen(15u - ((val >> 4) & 0x0Fu));
        }
    }
    if (ch.name.rfind("HuC6280", 0) == 0) {
        if (const auto *f = ch.field("Noise"); f && insp_parse_hex_u32(*f, val)) {
            return sixteen((val & 0x1Fu) >> 1);
        }
    }
    if (const auto *f = ch.field("Noise"); f && insp_parse_hex_u32(*f, val)) {
        return sixteen(15u - ((val & 0x1Fu) >> 1));
    }
    return false;
}

static void insp_annotate_pads(std::vector<InspChannel> &channels,
                               std::map<uint32_t, std::vector<std::string>> &samples) {
    for (auto &ch : channels) {
        ch.pads.clear();
        if (!ch.notes.empty() ||
            (ch.kind != "noise" && ch.kind != "sample" && ch.kind != "percussion") ||
            ch.field("Pitch basis") != nullptr) {
            continue;
        }
        float lvl = ch.active ? std::max(ch.level, 0.05f) : 0.0f;
        if (ch.kind == "noise") {
            std::vector<std::string> labels;
            size_t lit = 0;
            if (insp_noise_pads(ch, labels, lit)) {
                for (size_t i = 0; i < labels.size(); ++i) {
                    ch.pads.push_back({labels[i], (i == lit) ? lvl : 0.0f});
                }
                continue;
            }
        }
        std::string sample_addr;
        if (const auto *a = ch.field("Address")) {
            sample_addr = *a;
        } else if (ch.kind == "sample" && !ch.instrument.empty()) {
            sample_addr = ch.instrument;
            const std::string pref = "BRR sample ";
            if (sample_addr.rfind(pref, 0) == 0) sample_addr = sample_addr.substr(pref.size());
        }
        if (!sample_addr.empty()) {
            auto &seen = samples[ch.id];
            if (ch.active) insp_remember_sample(seen, sample_addr);
            auto ordered = seen;
            std::sort(ordered.begin(), ordered.end());
            for (const auto &lbl : ordered) {
                ch.pads.push_back({lbl, (lbl == sample_addr) ? lvl : 0.0f});
            }
            if (!ch.pads.empty()) continue;
        }
        const char *fallback = (ch.kind == "noise") ? "Noise" : (ch.kind == "sample" ? "Sample" : "Drums");
        ch.pads.push_back({fallback, lvl});
    }
}

static bool insp_spu_event_cell(const InspChannel *before, const InspChannel &ch, InspCell &out) {
    auto gate = [](const InspChannel &c) {
        const auto *g = c.field("Gate");
        return c.active && (!g || *g != "Off");
    };
    bool down = gate(ch);
    bool was_down = before ? gate(*before) : false;
    bool retrigger = false;
    if (before) {
        const auto *k_now = ch.field("Key on");
        const auto *k_old = before->field("Key on");
        if (k_now && (!k_old || *k_old != *k_now)) retrigger = true;
    }
    bool started = down && (!was_down || retrigger);
    bool stopped = was_down && !down;
    std::vector<InspField> effs;
    for (const auto &f : ch.fields) {
        bool relevant = (f.name == "Pitch rate" || f.name == "ADSR" || f.name == "Volume L/R" ||
                         f.name == "Loop" || f.name == "Reverb" || f.name == "Control");
        if (!relevant) continue;
        if (started) {
            effs.push_back(f);
        } else if (down && f.name != "Pitch rate" && f.name != "Volume L/R" && before) {
            const auto *oldv = before->field(f.name.c_str());
            if (!oldv || *oldv != f.value) effs.push_back(f);
        }
    }
    if (!started && !stopped && effs.empty()) return false;
    out.channel = ch.id;
    if (stopped) {
        out.notes = "OFF";
    } else if (started) {
        for (size_t i = 0; i < ch.notes.size(); ++i) {
            if (i) out.notes += ' ';
            out.notes += insp_note_name(ch.notes[i].key);
        }
    }
    out.instrument = started ? ch.instrument : "";
    if (started) {
        char vb[8];
        int v = static_cast<int>(std::lround(std::clamp(ch.level, 0.0f, 1.0f) * 255.0f));
        std::snprintf(vb, sizeof(vb), "%02X", std::clamp(v, 0, 255));
        out.volume = vb;
    } else {
        out.volume.clear();
    }
    out.effects = std::move(effs);
    return true;
}

static bool insp_changes_row(const std::vector<InspChannel> &prev,
                             const std::vector<InspChannel> &curr,
                             const std::vector<InspField> &global,
                             double time_sec,
                             InspRow &out) {
    out.time = time_sec;
    out.cells.clear();
    out.global = global;
    for (const auto &ch : curr) {
        const InspChannel *before = nullptr;
        for (const auto &p : prev) {
            if (p.id == ch.id) { before = &p; break; }
        }
        if (ch.has_relative_pitch()) {
            InspCell cell;
            if (insp_spu_event_cell(before, ch, cell)) {
                out.cells.push_back(std::move(cell));
            }
            continue;
        }
        auto note_keys = [](const InspChannel &c) {
            std::vector<int> ks;
            ks.reserve(c.notes.size());
            for (const auto &n : c.notes) ks.push_back(static_cast<int>(std::lround(n.key)));
            return ks;
        };
        bool changed = false;
        if (!before) {
            changed = ch.active || !ch.notes.empty();
        } else {
            if (before->active != ch.active || before->instrument != ch.instrument || note_keys(*before) != note_keys(ch)) {
                changed = true;
            } else {
                const auto *ko1 = before->field("Key on");
                const auto *ko2 = ch.field("Key on");
                const auto *g1 = before->field("Gate");
                const auto *g2 = ch.field("Gate");
                if ((ko1 ? *ko1 : "") != (ko2 ? *ko2 : "") || (g1 ? *g1 : "") != (g2 ? *g2 : "")) {
                    changed = true;
                }
            }
        }
        if (!changed) continue;
        InspCell cell;
        cell.channel = ch.id;
        if (!ch.active) {
            cell.notes = "OFF";
        } else if (const auto *pb = ch.field("Pitch basis"); pb && pb->rfind("Drum map", 0) == 0) {
            for (size_t i = 0; i < ch.notes.size(); ++i) {
                if (i) cell.notes += ' ';
                char sb[16];
                int sn = static_cast<int>(std::lround(ch.notes[i].key)) - 35;
                std::snprintf(sb, sizeof(sb), "S%02d", std::max(0, sn));
                cell.notes += sb;
            }
        } else if (ch.notes.empty()) {
            for (char c : ch.kind) cell.notes.push_back(static_cast<char>(std::toupper(static_cast<unsigned char>(c))));
        } else {
            for (size_t i = 0; i < ch.notes.size(); ++i) {
                if (i) cell.notes += ' ';
                cell.notes += insp_note_name(ch.notes[i].key);
            }
        }
        cell.instrument = ch.instrument;
        char vb[8];
        int v = static_cast<int>(std::lround(std::clamp(ch.level, 0.0f, 1.0f) * 255.0f));
        std::snprintf(vb, sizeof(vb), "%02X", std::clamp(v, 0, 255));
        cell.volume = vb;
        cell.effects = ch.fields;
        out.cells.push_back(std::move(cell));
    }
    if (out.cells.empty()) return false;
    char lbuf[32];
    std::snprintf(lbuf, sizeof(lbuf), "%08.3f", time_sec);
    out.label = lbuf;
    return true;
}

class InspectionEngine {
public:
    static constexpr size_t kMaxTrackerRows = 256;
    static constexpr size_t kSnapshotTrackerRows = 96;
    static constexpr double kPianoHistorySec = 30.0;
    static constexpr float  kPianoBarStep = 0.5f;
    static constexpr size_t kMaxMmlSpansPerTrack = 4096;

    std::mutex mutex;
    std::string backend;
    std::string kind = "unavailable";
    std::string detail;
    std::string title;
    double position = 0.0;
    double bpm = 120.0;
    bool playing = false;
    bool seeking = false;
    uint64_t dropped_frames = 0;

    std::vector<InspChannel> channels;
    std::vector<InspField> global;
    std::map<uint32_t, std::vector<std::string>> seen_samples;
    std::deque<InspRow> rows;

    /* Piano roll state */
    double roll_position = 0.0;
    std::vector<InspPianoLane> roll_lanes;
    std::vector<InspPianoBar> roll_bars;
    std::vector<size_t> roll_open;

    /* Live MML accumulation & cached formatted blocks */
    std::vector<InspMmlTrack> mml_tracks;
    double mml_max_sec = 0.0;
    uint64_t mml_data_gen = 0;
    uint64_t mml_cache_gen = 0;
    int32_t mml_cache_bpl = 0;
    uint64_t mml_revision = 0;
    std::string mml_header_plain;
    std::string mml_header_html;
    std::vector<InspMmlBarBlock> mml_blocks;

    void reset_for_track(const std::string &dec_backend,
                         const std::string &insp_kind,
                         const std::string &insp_detail,
                         const std::string &track_title) {
        std::lock_guard<std::mutex> lk(mutex);
        backend = dec_backend;
        kind = insp_kind;
        detail = insp_detail;
        title = track_title;
        position = 0.0;
        bpm = 120.0;
        playing = true;
        seeking = false;
        dropped_frames = 0;
        channels.clear();
        global.clear();
        seen_samples.clear();
        rows.clear();
        clear_roll_locked();
        clear_mml_locked();
    }

    void on_stop() {
        std::lock_guard<std::mutex> lk(mutex);
        playing = false;
        seeking = false;
        for (auto &ch : channels) {
            ch.active = false;
            ch.level = 0.0f;
            ch.notes.clear();
            for (auto &p : ch.pads) p.level = 0.0f;
        }
    }

    void on_pause(bool p) {
        std::lock_guard<std::mutex> lk(mutex);
        playing = !p;
    }

    void on_seek(double new_pos) {
        std::lock_guard<std::mutex> lk(mutex);
        position = new_pos;
        seeking = false;
        rows.clear();
        clear_roll_locked();
        for (auto &tr : mml_tracks) tr.open_span = -1;
    }

    void set_seeking(bool s) {
        std::lock_guard<std::mutex> lk(mutex);
        seeking = s;
    }

    void publish_voices(double time_sec, const KogVoice *voices, size_t count) {
        std::vector<InspChannel> next_ch;
        next_ch.reserve(count);
        for (size_t i = 0; i < count; ++i) {
            const KogVoice &v = voices[i];
            InspChannel ch;
            ch.id = v.id;
            ch.name.assign(v.name, strnlen(v.name, sizeof(v.name)));
            ch.instrument.assign(v.instrument, strnlen(v.instrument, sizeof(v.instrument)));
            switch (v.kind) {
                case 1:  ch.kind = "noise"; break;
                case 2:  ch.kind = "sample"; break;
                case 3:  ch.kind = "percussion"; break;
                case 4:  ch.kind = "mixed"; break;
                default: ch.kind = "tonal"; break;
            }
            ch.active = (v.active != 0);
            ch.level = std::isfinite(v.level) ? std::clamp(v.level, 0.0f, 1.0f) : 0.0f;
            ch.pan   = std::isfinite(v.pan)   ? std::clamp(v.pan, -1.0f, 1.0f) : 0.0f;
            std::string det(v.details, strnlen(v.details, sizeof(v.details)));
            size_t pos = 0;
            bool held = true;
            double pitch_rate_hz = 0.0;
            bool has_pitch_basis = false;
            while (pos < det.size()) {
                size_t sep = det.find(" | ", pos);
                std::string item = (sep == std::string::npos) ? det.substr(pos) : det.substr(pos, sep - pos);
                if (!item.empty()) {
                    size_t eq = item.find('=');
                    std::string fn = (eq == std::string::npos) ? "State" : item.substr(0, eq);
                    std::string fv = (eq == std::string::npos) ? item : item.substr(eq + 1);
                    if (fn == "Gate" && fv == "Off") held = false;
                    if (fn == "Pitch basis") has_pitch_basis = true;
                    if (fn == "Pitch rate" && !fv.empty()) {
                        char *endp = nullptr;
                        double hz = std::strtod(fv.c_str(), &endp);
                        if (endp != fv.c_str() && std::isfinite(hz) && hz > 20.0) {
                            pitch_rate_hz = hz;
                        }
                    }
                    ch.fields.push_back({std::move(fn), std::move(fv)});
                }
                if (sep == std::string::npos) break;
                pos = sep + 3;
            }
            if (ch.active && std::isfinite(v.key) && v.key >= 0.0f && v.key <= 127.5f) {
                ch.notes.push_back({v.key, ch.level > 0.0f ? ch.level : 0.5f, held});
            } else if (ch.active && ch.kind == "sample" && pitch_rate_hz > 20.0) {
                double rel_key = 60.0 + 12.0 * std::log2(pitch_rate_hz / 16384.0);
                float clamped = static_cast<float>(std::clamp(rel_key, 0.0, 127.0));
                ch.notes.push_back({clamped, ch.level > 0.0f ? ch.level : 0.5f, held});
                if (!has_pitch_basis) {
                    ch.fields.insert(ch.fields.begin(), {"Pitch basis", "Relative (C4 = 16384 Hz)"});
                }
            }
            next_ch.push_back(std::move(ch));
        }
        publish_rich(time_sec, std::move(next_ch), {}, nullptr, -1.0);
    }

    void publish_rich(double time_sec,
                      std::vector<InspChannel> next_ch,
                      std::vector<InspField> next_global,
                      const InspRow *native_row,
                      double detected_bpm) {
        if (!std::isfinite(time_sec) || time_sec < 0.0) time_sec = 0.0;
        std::lock_guard<std::mutex> lk(mutex);
        if (detected_bpm >= 20.0 && detected_bpm <= 400.0) {
            bpm = detected_bpm;
        }
        std::sort(next_ch.begin(), next_ch.end(), [](const InspChannel &a, const InspChannel &b) {
            return a.id < b.id;
        });
        insp_annotate_pads(next_ch, seen_samples);

        /* Build / record tracker row */
        if (native_row && !native_row->label.empty()) {
            bool dup = !rows.empty() && rows.back().label == native_row->label;
            if (!dup) {
                InspRow r = *native_row;
                r.time = time_sec;
                if (rows.size() >= kMaxTrackerRows) rows.pop_front();
                rows.push_back(std::move(r));
            }
        } else {
            InspRow diff;
            if (insp_changes_row(channels, next_ch, next_global, time_sec, diff)) {
                if (rows.size() >= kMaxTrackerRows) rows.pop_front();
                rows.push_back(std::move(diff));
            }
        }

        /* Update piano roll & MML score */
        update_roll_locked(time_sec, next_ch);
        update_mml_locked(time_sec, next_ch);

        position = time_sec;
        channels = std::move(next_ch);
        if (!next_global.empty()) global = std::move(next_global);
    }

    std::string build_snapshot_json(bool include_tracker, bool live_playing, bool live_paused, double live_pos_sec) {
        std::lock_guard<std::mutex> lk(mutex);
        bool eff_playing = live_playing && !live_paused;
        double eff_pos = (position > 0.0) ? position : live_pos_sec;

        std::string out;
        out.reserve(8192);
        out += "{\"version\":1,\"description\":{\"backend\":";
        insp_json_escape(out, backend);
        out += ",\"kind\":";
        insp_json_escape(out, kind);
        out += ",\"detail\":";
        insp_json_escape(out, detail.empty() ? (backend.empty() ? "Play a track to inspect its channels." : backend) : detail);
        out += "},\"position\":";
        insp_json_num(out, eff_pos, 4);
        out += ",\"playing\":";
        out += (eff_playing ? "true" : "false");
        out += ",\"seeking\":";
        out += (seeking ? "true" : "false");

        /* channels */
        out += ",\"channels\":[";
        for (size_t i = 0; i < channels.size(); ++i) {
            if (i) out += ',';
            const auto &ch = channels[i];
            out += "{\"id\":";
            out += std::to_string(ch.id);
            out += ",\"name\":";
            insp_json_escape(out, ch.name);
            out += ",\"kind\":";
            insp_json_escape(out, ch.kind);
            out += ",\"instrument\":";
            insp_json_escape(out, ch.instrument);
            out += ",\"level\":";
            insp_json_num(out, ch.level, 3);
            out += ",\"pan\":";
            insp_json_num(out, ch.pan, 3);
            out += ",\"active\":";
            out += (ch.active ? "true" : "false");
            out += ",\"notes\":[";
            for (size_t ni = 0; ni < ch.notes.size(); ++ni) {
                if (ni) out += ',';
                out += "{\"key\":";
                insp_json_num(out, ch.notes[ni].key, 3);
                out += ",\"velocity\":";
                insp_json_num(out, ch.notes[ni].velocity, 3);
                out += ",\"held\":";
                out += (ch.notes[ni].held ? "true" : "false");
                out += '}';
            }
            out += "],\"fields\":[";
            for (size_t fi = 0; fi < ch.fields.size(); ++fi) {
                if (fi) out += ',';
                out += "{\"name\":";
                insp_json_escape(out, ch.fields[fi].name);
                out += ",\"value\":";
                insp_json_escape(out, ch.fields[fi].value);
                out += '}';
            }
            out += ']';
            if (!ch.pads.empty()) {
                out += ",\"pads\":[";
                for (size_t pi = 0; pi < ch.pads.size(); ++pi) {
                    if (pi) out += ',';
                    out += "{\"label\":";
                    insp_json_escape(out, ch.pads[pi].label);
                    out += ",\"level\":";
                    insp_json_num(out, ch.pads[pi].level, 3);
                    out += '}';
                }
                out += ']';
            }
            out += '}';
        }
        out += ']';

        /* rows & current_row */
        out += ",\"rows\":[";
        int64_t cur_row = -1;
        if (include_tracker && !rows.empty()) {
            size_t start = (rows.size() > kSnapshotTrackerRows) ? (rows.size() - kSnapshotTrackerRows) : 0;
            size_t emitted = 0;
            for (size_t ri = start; ri < rows.size(); ++ri) {
                if (emitted) out += ',';
                const auto &r = rows[ri];
                out += "{\"time\":";
                insp_json_num(out, r.time, 4);
                out += ",\"label\":";
                insp_json_escape(out, r.label);
                out += ",\"cells\":[";
                for (size_t ci = 0; ci < r.cells.size(); ++ci) {
                    if (ci) out += ',';
                    const auto &c = r.cells[ci];
                    out += "{\"channel\":";
                    out += std::to_string(c.channel);
                    out += ",\"notes\":";
                    insp_json_escape(out, c.notes);
                    out += ",\"instrument\":";
                    insp_json_escape(out, c.instrument);
                    out += ",\"volume\":";
                    insp_json_escape(out, c.volume);
                    out += ",\"effects\":[";
                    for (size_t ei = 0; ei < c.effects.size(); ++ei) {
                        if (ei) out += ',';
                        out += "{\"name\":";
                        insp_json_escape(out, c.effects[ei].name);
                        out += ",\"value\":";
                        insp_json_escape(out, c.effects[ei].value);
                        out += '}';
                    }
                    out += "]}";
                }
                out += "],\"global\":[";
                for (size_t gi = 0; gi < r.global.size(); ++gi) {
                    if (gi) out += ',';
                    out += "{\"name\":";
                    insp_json_escape(out, r.global[gi].name);
                    out += ",\"value\":";
                    insp_json_escape(out, r.global[gi].value);
                    out += '}';
                }
                out += "]}";
                emitted++;
            }
            if (emitted > 0) cur_row = static_cast<int64_t>(emitted - 1);
        }
        out += "],\"current_row\":";
        if (cur_row >= 0) out += std::to_string(cur_row);
        else out += "null";

        /* global */
        out += ",\"global\":[";
        for (size_t gi = 0; gi < global.size(); ++gi) {
            if (gi) out += ',';
            out += "{\"name\":";
            insp_json_escape(out, global[gi].name);
            out += ",\"value\":";
            insp_json_escape(out, global[gi].value);
            out += '}';
        }
        out += "],\"dropped_frames\":";
        out += std::to_string(dropped_frames);
        out += '}';
        return out;
    }

    std::string build_piano_roll_json(double live_pos_sec) {
        std::lock_guard<std::mutex> lk(mutex);
        double pos = (roll_position > 0.0) ? roll_position : live_pos_sec;
        std::string out;
        out.reserve(4096);
        out += "{\"position\":";
        insp_json_num(out, pos, 4);
        out += ",\"lanes\":[";
        for (size_t i = 0; i < roll_lanes.size(); ++i) {
            if (i) out += ',';
            const auto &ln = roll_lanes[i];
            out += "{\"id\":";
            out += std::to_string(ln.id);
            out += ",\"name\":";
            insp_json_escape(out, ln.name);
            out += ",\"hue\":";
            insp_json_num(out, ln.hue, 2);
            out += ",\"low\":";
            insp_json_num(out, ln.low, 2);
            out += ",\"high\":";
            insp_json_num(out, ln.high, 2);
            out += '}';
        }
        out += "],\"bars\":[";
        double min_end = pos - 10.0;
        double max_start = pos + 0.5;
        size_t emitted = 0;
        for (size_t i = 0; i < roll_bars.size(); ++i) {
            const auto &b = roll_bars[i];
            if (b.end < min_end || b.start > max_start) continue;
            if (emitted++) out += ',';
            out += "{\"lane\":";
            out += std::to_string(b.lane);
            out += ",\"key\":";
            insp_json_num(out, b.key, 3);
            out += ",\"start\":";
            insp_json_num(out, b.start, 4);
            out += ",\"end\":";
            insp_json_num(out, b.end, 4);
            out += ",\"velocity\":";
            insp_json_num(out, b.velocity, 3);
            out += '}';
        }
        out += "]}";
        return out;
    }

    std::string build_mml_state_json(int32_t bars_per_line, bool live_playing, double live_pos_sec) {
        std::lock_guard<std::mutex> lk(mutex);
        int32_t bpl = std::clamp(bars_per_line <= 0 ? 4 : bars_per_line, 1, 64);
        rebuild_mml_cache_locked(bpl);

        double eff_pos = (position > 0.0) ? position : live_pos_sec;
        int64_t cur_idx = -1;
        for (size_t i = 0; i < mml_blocks.size(); ++i) {
            if (eff_pos >= mml_blocks[i].start_sec - 0.001 && eff_pos <= mml_blocks[i].end_sec + 0.001) {
                cur_idx = static_cast<int64_t>(i);
            }
        }
        if (cur_idx < 0 && !mml_blocks.empty()) {
            cur_idx = static_cast<int64_t>(mml_blocks.size() - 1);
        }

        std::string msg;
        if (mml_blocks.empty()) {
            msg = live_playing ? "Recording live channels into MML score…" : "Play a song to see its MML score.";
        }

        std::string cur_html;
        if (cur_idx >= 0 && static_cast<size_t>(cur_idx) < mml_blocks.size()) {
            cur_html = render_mml_block_html(mml_blocks[static_cast<size_t>(cur_idx)], eff_pos, true);
        }

        std::string out;
        out.reserve(2048);
        out += "{\"revision\":";
        out += std::to_string(mml_revision);
        out += ",\"message\":";
        insp_json_escape(out, msg);
        out += ",\"bars\":";
        out += std::to_string(mml_blocks.size());
        out += ",\"current\":";
        out += std::to_string(cur_idx);
        out += ",\"header\":";
        insp_json_escape(out, mml_header_html);
        out += ",\"currentHtml\":";
        insp_json_escape(out, cur_html);
        out += '}';
        return out;
    }

    std::string build_mml_bar_html(int32_t index, int32_t bars_per_line) {
        std::lock_guard<std::mutex> lk(mutex);
        int32_t bpl = std::clamp(bars_per_line <= 0 ? 4 : bars_per_line, 1, 64);
        rebuild_mml_cache_locked(bpl);
        if (index < 0 || static_cast<size_t>(index) >= mml_blocks.size()) return "";
        return render_mml_block_html(mml_blocks[static_cast<size_t>(index)], -1.0, false);
    }

    std::string build_mml_export_text(int32_t bars_per_line) {
        std::lock_guard<std::mutex> lk(mutex);
        int32_t def_bpl = (mml_cache_bpl > 0) ? mml_cache_bpl : 4;
        int32_t bpl = std::clamp(bars_per_line <= 0 ? def_bpl : bars_per_line, 1, 64);
        rebuild_mml_cache_locked(bpl);
        if (mml_header_plain.empty()) return "";
        std::string out = mml_header_plain;
        for (const auto &blk : mml_blocks) {
            out += "\n";
            out += blk.plain_text;
        }
        return out;
    }

private:
    void clear_roll_locked() {
        roll_position = 0.0;
        roll_lanes.clear();
        roll_bars.clear();
        roll_open.clear();
    }

    void clear_mml_locked() {
        mml_tracks.clear();
        mml_max_sec = 0.0;
        mml_data_gen = 0;
        mml_cache_gen = 0;
        mml_cache_bpl = 0;
        mml_revision = 0;
        mml_header_plain.clear();
        mml_header_html.clear();
        mml_blocks.clear();
    }

    void update_roll_locked(double pos, const std::vector<InspChannel> &chs) {
        if (pos < roll_position - 0.05 || pos > roll_position + 2.0) {
            clear_roll_locked();
        }
        std::vector<size_t> still_open;
        for (const auto &ch : chs) {
            if (!ch.active) continue;
            size_t lane = SIZE_MAX;
            for (size_t i = 0; i < roll_lanes.size(); ++i) {
                if (roll_lanes[i].id == ch.id) {
                    lane = i;
                    if (!ch.name.empty() && roll_lanes[i].name != ch.name) {
                        roll_lanes[i].name = ch.name;
                    }
                    break;
                }
            }
            if (lane == SIZE_MAX) {
                lane = roll_lanes.size();
                roll_lanes.push_back({ch.id, ch.name, insp_lane_hue(lane), 127.0f, -1.0f});
            }
            for (const auto &note : ch.notes) {
                if (note.velocity <= 0.0f || !std::isfinite(note.key)) continue;
                auto &ln = roll_lanes[lane];
                if (ln.low > ln.high) {
                    ln.low = note.key;
                    ln.high = note.key;
                } else {
                    if (note.key < ln.low) ln.low = note.key;
                    if (note.key > ln.high) ln.high = note.key;
                }
                size_t found = SIZE_MAX;
                for (size_t idx : roll_open) {
                    const auto &b = roll_bars[idx];
                    if (b.lane == lane && std::fabs(b.key - note.key) < kPianoBarStep &&
                        std::find(still_open.begin(), still_open.end(), idx) == still_open.end()) {
                        found = idx;
                        break;
                    }
                }
                if (found != SIZE_MAX) {
                    roll_bars[found].end = pos;
                    still_open.push_back(found);
                } else {
                    size_t ni = roll_bars.size();
                    roll_bars.push_back({lane, note.key, pos, pos, note.velocity});
                    still_open.push_back(ni);
                }
            }
        }
        for (size_t idx : roll_open) {
            if (std::find(still_open.begin(), still_open.end(), idx) == still_open.end()) {
                if (pos > roll_bars[idx].end) roll_bars[idx].end = pos;
            }
        }
        roll_open = std::move(still_open);
        roll_position = pos;
        size_t expired = 0;
        while (expired < roll_bars.size() && roll_bars[expired].end < pos - kPianoHistorySec) {
            ++expired;
        }
        if (expired > 0) {
            roll_bars.erase(roll_bars.begin(), roll_bars.begin() + static_cast<ptrdiff_t>(expired));
            std::vector<size_t> adjusted;
            adjusted.reserve(roll_open.size());
            for (size_t idx : roll_open) {
                if (idx >= expired) adjusted.push_back(idx - expired);
            }
            roll_open = std::move(adjusted);
        }
    }

    void update_mml_locked(double pos, const std::vector<InspChannel> &chs) {
        if (pos > mml_max_sec) mml_max_sec = pos;
        bool mutated = false;
        for (const auto &ch : chs) {
            size_t ti = SIZE_MAX;
            for (size_t i = 0; i < mml_tracks.size(); ++i) {
                if (mml_tracks[i].ch_id == ch.id) { ti = i; break; }
            }
            bool has_sound = ch.active && (!ch.notes.empty() || ch.kind == "noise" || ch.kind == "percussion");
            if (ti == SIZE_MAX) {
                if (!has_sound) continue;
                ti = mml_tracks.size();
                InspMmlTrack tr;
                tr.ch_id = ch.id;
                tr.label = insp_mml_track_label(ti);
                tr.name = ch.name.empty() ? ("Channel " + std::to_string(ch.id + 1)) : ch.name;
                tr.kind = ch.kind;
                mml_tracks.push_back(std::move(tr));
                mutated = true;
            }
            auto &tr = mml_tracks[ti];
            if (!ch.name.empty() && tr.name != ch.name) tr.name = ch.name;

            if (has_sound) {
                bool is_hit = ch.notes.empty();
                float key = is_hit ? -1.0f : ch.notes[0].key;
                float vel = is_hit ? std::max(ch.level, 0.2f) : ch.notes[0].velocity;
                if (tr.open_span >= 0 && static_cast<size_t>(tr.open_span) < tr.spans.size()) {
                    auto &sp = tr.spans[static_cast<size_t>(tr.open_span)];
                    bool same = (sp.is_hit == is_hit) && (is_hit || std::fabs(sp.key - key) < 0.5f) && (pos >= sp.start);
                    if (same) {
                        if (pos > sp.end) {
                            sp.end = pos;
                            mutated = true;
                        }
                    } else {
                        if (pos > sp.end) sp.end = pos;
                        tr.open_span = -1;
                    }
                }
                if (tr.open_span < 0 && tr.spans.size() < kMaxMmlSpansPerTrack) {
                    tr.open_span = static_cast<int>(tr.spans.size());
                    tr.spans.push_back({pos, pos + 0.05, key, vel, is_hit});
                    mutated = true;
                }
            } else {
                if (tr.open_span >= 0 && static_cast<size_t>(tr.open_span) < tr.spans.size()) {
                    auto &sp = tr.spans[static_cast<size_t>(tr.open_span)];
                    if (pos > sp.end) sp.end = pos;
                    tr.open_span = -1;
                    mutated = true;
                }
            }
        }
        if (mutated) {
            mml_data_gen++;
        }
    }

    static std::string quantize_len_str(int ticks_32) {
        /* Quarter note = 8 thirty-second notes (ticks_32); whole note = 32 */
        if (ticks_32 >= 32) return "1";
        if (ticks_32 >= 24) return "2.";
        if (ticks_32 >= 16) return "2";
        if (ticks_32 >= 12) return "4.";
        if (ticks_32 >= 8)  return "4";
        if (ticks_32 >= 6)  return "8.";
        if (ticks_32 >= 4)  return "8";
        if (ticks_32 >= 3)  return "16.";
        if (ticks_32 >= 2)  return "16";
        return "32";
    }

    static int quantize_len_ticks(int ticks_32) {
        if (ticks_32 >= 32) return 32;
        if (ticks_32 >= 24) return 24;
        if (ticks_32 >= 16) return 16;
        if (ticks_32 >= 12) return 12;
        if (ticks_32 >= 8)  return 8;
        if (ticks_32 >= 6)  return 6;
        if (ticks_32 >= 4)  return 4;
        if (ticks_32 >= 3)  return 3;
        if (ticks_32 >= 2)  return 2;
        return 1;
    }

    static std::string mml_pitch_str(int midi_key) {
        static const char *kNotes[12] = {
            "c", "c+", "d", "d+", "e", "f", "f+", "g", "g+", "a", "a+", "b"
        };
        int semi = ((midi_key % 12) + 12) % 12;
        return kNotes[semi];
    }

    static int mml_octave(int midi_key) {
        int semi = ((midi_key % 12) + 12) % 12;
        return (midi_key - semi) / 12 - 1;
    }

    void rebuild_mml_cache_locked(int32_t bpl) {
        if (mml_tracks.empty()) {
            mml_blocks.clear();
            mml_header_plain.clear();
            mml_header_html.clear();
            return;
        }
        /* Re-encode when bars_per_line changed OR new MML note data arrived */
        if (mml_cache_bpl == bpl && mml_cache_gen == mml_data_gen && !mml_blocks.empty()) {
            return;
        }
        mml_cache_bpl = bpl;
        mml_cache_gen = mml_data_gen;
        mml_revision++;

        double eff_bpm = (bpm >= 20.0 && bpm <= 400.0) ? bpm : 120.0;
        double bar_sec = (60.0 / eff_bpm) * 4.0; /* 4/4 bar duration in seconds */
        double step_sec = bar_sec / 32.0;        /* 1/32nd note step */

        /* Header */
        std::ostringstream hp;
        std::ostringstream hh;
        hp << "#KOG-MML 1\n";
        hh << "<font color=\"#6f8794\">#KOG-MML 1</font><br/>";
        if (!title.empty()) {
            hp << "; title " << title << "\n";
            hh << "<font color=\"#7d9aa8\">; title " << insp_html_escape(title) << "</font><br/>";
        }
        if (!backend.empty()) {
            hp << "; backend " << backend << "\n";
            hh << "<font color=\"#7d9aa8\">; backend " << insp_html_escape(backend) << "</font><br/>";
        }
        char tbuf[64];
        std::snprintf(tbuf, sizeof(tbuf), "%.1f", eff_bpm);
        hp << "#tempo " << tbuf << "\n";
        hh << "<font color=\"#6f8794\">#tempo </font><font color=\"#c3e88d\">" << tbuf << "</font><br/>";
        for (const auto &tr : mml_tracks) {
            hp << "#track " << tr.label << " " << tr.name << " (" << tr.kind << ")\n";
            hh << "<font color=\"#6f8794\">#track </font><font color=\"#ffcb6b\"><b>"
               << insp_html_escape(tr.label) << "</b></font> <font color=\"#dce3e8\">"
               << insp_html_escape(tr.name) << "</font> <font color=\"#7d9aa8\">("
               << insp_html_escape(tr.kind) << ")</font><br/>";
        }
        mml_header_plain = hp.str();
        mml_header_html = hh.str();
        /* Trim trailing <br/> */
        if (mml_header_html.size() >= 5 && mml_header_html.compare(mml_header_html.size() - 5, 5, "<br/>") == 0) {
            mml_header_html.erase(mml_header_html.size() - 5);
        }

        int total_bars = std::max(1, static_cast<int>(std::floor(mml_max_sec / bar_sec)) + 1);
        int num_blocks = (total_bars + bpl - 1) / bpl;
        mml_blocks.clear();
        mml_blocks.reserve(static_cast<size_t>(num_blocks));

        for (int bi = 0; bi < num_blocks; ++bi) {
            int b0 = bi * bpl;
            int b1 = std::min(total_bars, b0 + bpl);
            InspMmlBarBlock blk;
            blk.bar_start = b0;
            blk.bar_end = b1;
            blk.start_sec = b0 * bar_sec;
            blk.end_sec = b1 * bar_sec;

            /* Comment header line: "; bar 1" or "; bar 1-4" */
            std::string comment = (b1 - b0 == 1)
                ? ("; bar " + std::to_string(b0 + 1))
                : ("; bar " + std::to_string(b0 + 1) + "-" + std::to_string(b1));
            blk.plain_text += comment + "\n";
            blk.tokens.push_back({comment, "#7d9aa8", false, -1.0, -1.0});
            blk.tokens.push_back({"\n", "#dce3e8", false, -1.0, -1.0});

            for (const auto &tr : mml_tracks) {
                std::string prefix = tr.label + ": ";
                blk.plain_text += prefix;
                blk.tokens.push_back({tr.label, "#ffcb6b", true, -1.0, -1.0});
                blk.tokens.push_back({": ", "#7d9aa8", false, -1.0, -1.0});

                int cur_oct = -99;
                for (int b = b0; b < b1; ++b) {
                    if (b > b0) {
                        blk.plain_text += "| ";
                        blk.tokens.push_back({"| ", "#46606e", false, -1.0, -1.0});
                    }
                    double bs = b * bar_sec;
                    double be = (b + 1) * bar_sec;
                    int cursor = 0; /* 0..32 */

                    /* Find spans overlapping [bs, be) */
                    for (const auto &sp : tr.spans) {
                        if (sp.end <= bs || sp.start >= be) continue;
                        double s0 = std::max(sp.start, bs);
                        double s1 = std::min(sp.end, be);
                        int st = std::clamp(static_cast<int>(std::lround((s0 - bs) / step_sec)), 0, 31);
                        int et = std::clamp(static_cast<int>(std::lround((s1 - bs) / step_sec)), st + 1, 32);
                        if (st > cursor) {
                            /* Emit rest(s) */
                            int rem = st - cursor;
                            while (rem > 0) {
                                int take = quantize_len_ticks(rem);
                                std::string rlen = quantize_len_str(take);
                                blk.plain_text += "r" + rlen + " ";
                                blk.tokens.push_back({"r", "#5f7482", false, -1.0, -1.0});
                                blk.tokens.push_back({rlen + " ", "#6fb3d9", false, -1.0, -1.0});
                                rem -= take;
                            }
                            cursor = st;
                        }
                        if (et <= cursor) continue;
                        int dur = et - cursor;
                        double tok_s = bs + cursor * step_sec;
                        double tok_e = bs + et * step_sec;
                        if (sp.is_hit) {
                            std::string dlen = quantize_len_str(dur);
                            blk.plain_text += "x" + dlen + " ";
                            blk.tokens.push_back({"x" + dlen, "#f78c6c", true, tok_s, tok_e});
                            blk.tokens.push_back({" ", "#dce3e8", false, -1.0, -1.0});
                        } else {
                            int mk = static_cast<int>(std::lround(sp.key));
                            int oct = mml_octave(mk);
                            if (oct != cur_oct) {
                                if (cur_oct == -99 || std::abs(oct - cur_oct) > 1) {
                                    std::string ostr = "o" + std::to_string(oct);
                                    blk.plain_text += ostr + " ";
                                    blk.tokens.push_back({ostr, "#c792ea", false, -1.0, -1.0});
                                    blk.tokens.push_back({" ", "#dce3e8", false, -1.0, -1.0});
                                } else if (oct == cur_oct + 1) {
                                    blk.plain_text += "> ";
                                    blk.tokens.push_back({">", "#c792ea", false, -1.0, -1.0});
                                    blk.tokens.push_back({" ", "#dce3e8", false, -1.0, -1.0});
                                } else {
                                    blk.plain_text += "< ";
                                    blk.tokens.push_back({"<", "#c792ea", false, -1.0, -1.0});
                                    blk.tokens.push_back({" ", "#dce3e8", false, -1.0, -1.0});
                                }
                                cur_oct = oct;
                            }
                            std::string pstr = mml_pitch_str(mk);
                            std::string dlen = quantize_len_str(dur);
                            blk.plain_text += pstr + dlen + " ";
                            blk.tokens.push_back({pstr + dlen, "#f4f7f9", true, tok_s, tok_e});
                            blk.tokens.push_back({" ", "#dce3e8", false, -1.0, -1.0});
                        }
                        cursor = et;
                    }
                    if (cursor < 32) {
                        int rem = 32 - cursor;
                        while (rem > 0) {
                            int take = quantize_len_ticks(rem);
                            std::string rlen = quantize_len_str(take);
                            blk.plain_text += "r" + rlen + " ";
                            blk.tokens.push_back({"r", "#5f7482", false, -1.0, -1.0});
                            blk.tokens.push_back({rlen + " ", "#6fb3d9", false, -1.0, -1.0});
                            rem -= take;
                        }
                    }
                }
                blk.plain_text += "\n";
                blk.tokens.push_back({"\n", "#dce3e8", false, -1.0, -1.0});
            }
            mml_blocks.push_back(std::move(blk));
        }
    }

    static std::string render_mml_block_html(const InspMmlBarBlock &blk, double active_pos, bool highlight) {
        std::string html;
        html.reserve(blk.plain_text.size() * 4);
        bool any_lit = false;
        for (const auto &tok : blk.tokens) {
            if (tok.text == "\n") {
                html += "<br/>";
                continue;
            }
            std::string esc = insp_html_escape(tok.text);
            std::string piece = tok.bold ? ("<b>" + esc + "</b>") : esc;
            bool lit = highlight && tok.start_sec >= 0.0 &&
                       active_pos >= tok.start_sec - 0.06 && active_pos <= tok.end_sec + 0.06;
            if (lit) {
                any_lit = true;
                html += "<span style=\"background-color:#50c8ef;color:#0b1016\">";
                html += piece;
                html += "</span>";
            } else {
                html += "<font color=\"";
                html += tok.color;
                html += "\">";
                html += piece;
                html += "</font>";
            }
        }
        while (html.size() >= 5 && html.compare(html.size() - 5, 5, "<br/>") == 0) {
            html.erase(html.size() - 5);
        }
        if (any_lit) {
            return "<p style=\"white-space:pre-wrap\">" + html + "</p>";
        }
        return html;
    }
};

static InspectionEngine g_insp;

static void insp_touch_active() {
    g_insp_last_query_ms.store(insp_steady_ms(), std::memory_order_relaxed);
    g_insp_enabled.store(true, std::memory_order_release);
}

extern "C" bool kog_decoder_cancelled(void) {
    return g_decoder_cancelled.load(std::memory_order_relaxed);
}

extern "C" bool kog_inspection_enabled(void) {
    if (g_insp_suppress_depth.load(std::memory_order_acquire) > 0) return false;
    if (!g_insp_live_session.load(std::memory_order_acquire)) return false;
    return g_insp_pinned.load(std::memory_order_acquire) ||
           g_insp_enabled.load(std::memory_order_acquire);
}

extern "C" void kog_inspection_publish(double position, const KogVoice *voices, size_t count) {
    if (!voices || count == 0) return;
    if (g_insp_suppress_depth.load(std::memory_order_acquire) > 0) return;
    if (!g_insp_live_session.load(std::memory_order_acquire)) return;
    g_insp.publish_voices(position, voices, count);
}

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
    /* Live channel/pattern inspection symbols */
    int32_t (*get_cur_order)(void *mod) = nullptr;
    int32_t (*get_cur_pattern)(void *mod) = nullptr;
    int32_t (*get_cur_row)(void *mod) = nullptr;
    int32_t (*get_cur_speed)(void *mod) = nullptr;
    double (*get_cur_tempo2)(void *mod) = nullptr;
    int32_t (*get_cur_tempo)(void *mod) = nullptr;
    float (*get_ch_vu_mono)(void *mod, int32_t ch) = nullptr;
    float (*get_ch_vu_left)(void *mod, int32_t ch) = nullptr;
    float (*get_ch_vu_right)(void *mod, int32_t ch) = nullptr;
    const char *(*fmt_pat_cmd)(void *mod, int32_t pat, int32_t row, int32_t ch, int32_t cmd) = nullptr;
    uint8_t (*get_pat_cmd)(void *mod, int32_t pat, int32_t row, int32_t ch, int32_t cmd) = nullptr;
    int32_t (*get_num_inst)(void *mod) = nullptr;
    const char *(*get_inst_name)(void *mod, int32_t idx) = nullptr;
    int32_t (*get_num_samp)(void *mod) = nullptr;
    const char *(*get_samp_name)(void *mod, int32_t idx) = nullptr;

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
        get_cur_order     = reinterpret_cast<decltype(get_cur_order)>(dlsym(handle, "openmpt_module_get_current_order"));
        get_cur_pattern   = reinterpret_cast<decltype(get_cur_pattern)>(dlsym(handle, "openmpt_module_get_current_pattern"));
        get_cur_row       = reinterpret_cast<decltype(get_cur_row)>(dlsym(handle, "openmpt_module_get_current_row"));
        get_cur_speed     = reinterpret_cast<decltype(get_cur_speed)>(dlsym(handle, "openmpt_module_get_current_speed"));
        get_cur_tempo2    = reinterpret_cast<decltype(get_cur_tempo2)>(dlsym(handle, "openmpt_module_get_current_tempo2"));
        get_cur_tempo     = reinterpret_cast<decltype(get_cur_tempo)>(dlsym(handle, "openmpt_module_get_current_tempo"));
        get_ch_vu_mono    = reinterpret_cast<decltype(get_ch_vu_mono)>(dlsym(handle, "openmpt_module_get_current_channel_vu_mono"));
        get_ch_vu_left    = reinterpret_cast<decltype(get_ch_vu_left)>(dlsym(handle, "openmpt_module_get_current_channel_vu_left"));
        get_ch_vu_right   = reinterpret_cast<decltype(get_ch_vu_right)>(dlsym(handle, "openmpt_module_get_current_channel_vu_right"));
        fmt_pat_cmd       = reinterpret_cast<decltype(fmt_pat_cmd)>(dlsym(handle, "openmpt_module_format_pattern_row_channel_command"));
        get_pat_cmd       = reinterpret_cast<decltype(get_pat_cmd)>(dlsym(handle, "openmpt_module_get_pattern_row_channel_command"));
        get_num_inst      = reinterpret_cast<decltype(get_num_inst)>(dlsym(handle, "openmpt_module_get_num_instruments"));
        get_inst_name     = reinterpret_cast<decltype(get_inst_name)>(dlsym(handle, "openmpt_module_get_instrument_name"));
        get_num_samp      = reinterpret_cast<decltype(get_num_samp)>(dlsym(handle, "openmpt_module_get_num_samples"));
        get_samp_name     = reinterpret_cast<decltype(get_samp_name)>(dlsym(handle, "openmpt_module_get_sample_name"));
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
    /* Optional live channel inspection snapshot (called when Channel Inspector is active). */
    virtual void publish_inspection(double /*time_sec*/) {}
    virtual const char *inspection_kind() const { return "registers"; }
    virtual std::string inspection_detail() const {
        return !meta.system_name.empty() ? meta.system_name : meta.decoder_name;
    }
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

    void publish_inspection(double time_sec) override {
        if (!dec) return;
        KogVoice voices[64];
        size_t n = kog_libvgm_inspect(dec, voices, 64);
        if (n > 0) kog_inspection_publish(time_sec, voices, n);
    }

    std::string inspection_detail() const override {
        return meta.system_name.empty() ? "Live sound-chip register inspection" : ("Live chip registers · " + meta.system_name);
    }
};

/* ── 2. libgme Decoder (.spc, .nsf, .nsfe, .gbs, .hes, .kss, .ay, .sap) ── */
static double gme_estimate_pitch_hz(const float *buf, size_t len, double sr) {
    /* YIN cumulative mean normalized difference on an isolated single-voice waveform */
    if (!buf || len < 512) return 0.0;
    const size_t W = len / 2;       /* 512 samples for 1024-sample window */
    const size_t tau_min = 7;       /* ~3150 Hz at 22050 Hz */
    const size_t tau_max = std::min<size_t>(W - 2, 500); /* ~44 Hz at 22050 Hz */
    if (tau_max <= tau_min + 2) return 0.0;

    /* Remove DC offset */
    double mean = 0.0;
    for (size_t i = 0; i < len; ++i) mean += buf[i];
    mean /= static_cast<double>(len);

    std::vector<float> x(len);
    double energy = 0.0;
    for (size_t i = 0; i < len; ++i) {
        float v = static_cast<float>(buf[i] - mean);
        x[i] = v;
        energy += static_cast<double>(v) * static_cast<double>(v);
    }
    if (energy < 1e-5) return 0.0;

    std::vector<double> d(tau_max + 1, 0.0);
    std::vector<double> cmnd(tau_max + 1, 1.0);
    double running_sum = 0.0;
    for (size_t tau = 1; tau <= tau_max; ++tau) {
        double sum = 0.0;
        for (size_t j = 0; j < W; ++j) {
            double diff = static_cast<double>(x[j]) - static_cast<double>(x[j + tau]);
            sum += diff * diff;
        }
        d[tau] = sum;
        running_sum += sum;
        cmnd[tau] = (running_sum > 1e-12) ? (sum * static_cast<double>(tau) / running_sum) : 1.0;
    }

    /* Pick first dip below threshold 0.18, or global best below 0.35 */
    size_t best_tau = 0;
    for (size_t tau = tau_min; tau < tau_max; ++tau) {
        if (cmnd[tau] < 0.18) {
            while (tau + 1 < tau_max && cmnd[tau + 1] < cmnd[tau]) ++tau;
            best_tau = tau;
            break;
        }
    }
    if (best_tau == 0) {
        double best_val = 0.35;
        for (size_t tau = tau_min; tau < tau_max; ++tau) {
            if (cmnd[tau] < best_val) {
                best_val = cmnd[tau];
                best_tau = tau;
            }
        }
    }
    if (best_tau == 0) return 0.0;

    /* Parabolic interpolation for sub-sample frequency precision */
    double refined = static_cast<double>(best_tau);
    if (best_tau > 1 && best_tau < tau_max) {
        double s0 = cmnd[best_tau - 1];
        double s1 = cmnd[best_tau];
        double s2 = cmnd[best_tau + 1];
        double denom = 2.0 * (2.0 * s1 - s2 - s0);
        if (std::fabs(denom) > 1e-9) {
            double delta = (s2 - s0) / denom;
            if (std::fabs(delta) < 1.0) refined += delta;
        }
    }
    return (refined > 1.0) ? (sr / refined) : 0.0;
}

class GmeDecoder final : public DecoderBase {
    void *emu = nullptr;
    std::string file_path;
    int track_idx = 0;
    uint64_t pos_frames = 0;
    std::vector<short> tmp;

    /* Lazy isolated per-voice shadow emulators (allocated ONLY while Channel Inspector is active) */
    static constexpr int kShadowRate = 22050;
    static constexpr size_t kShadowWin = 1024;
    struct ShadowVoice {
        void *emu = nullptr;
        std::string name;
        uint32_t kind = 0; /* 0 tonal, 1 noise, 2 sample */
        std::array<float, kShadowWin> ring{};
        size_t ring_pos = 0;
        float last_rms = 0.0f;
        float last_pan = 0.0f;
        double last_hz = 0.0;
    };
    std::vector<ShadowVoice> shadows;
    bool shadows_init = false;
    uint64_t shadow_frames_44k = 0;
    std::vector<short> shadow_tmp;

    void close_shadows() {
        for (auto &sv : shadows) {
            if (sv.emu && g_gme.del) g_gme.del(sv.emu);
            sv.emu = nullptr;
        }
        shadows.clear();
        shadows_init = false;
    }

    static uint32_t classify_gme_voice_kind(const std::string &nm) {
        std::string lo = to_lower_ascii(nm);
        if (lo.find("noise") != std::string::npos) return 1;
        if (lo.find("dmc") != std::string::npos || lo.find("pcm") != std::string::npos ||
            lo.find("sample") != std::string::npos || lo.find("dac") != std::string::npos) return 2;
        return 0;
    }

    void ensure_shadows() {
        if (shadows_init || file_path.empty() || !g_gme.open_file || !g_gme.mute_voices) return;
        shadows_init = true;
        int vc = (emu && g_gme.voice_count) ? std::min(g_gme.voice_count(emu), 8) : 0;
        if (vc <= 0) return;
        int ms = static_cast<int>(pos_frames * 1000ULL / 44100ULL);
        for (int i = 0; i < vc; ++i) {
            void *se = nullptr;
            if (g_gme.open_file(file_path.c_str(), &se, kShadowRate) != nullptr || !se) continue;
            if (g_gme.start_track(se, track_idx) != nullptr) {
                g_gme.del(se);
                continue;
            }
            if (g_gme.ignore_silence) g_gme.ignore_silence(se, 1);
            g_gme.mute_voices(se, ~(1 << i));
            if (ms > 0 && g_gme.seek) g_gme.seek(se, ms);
            ShadowVoice sv;
            sv.emu = se;
            const char *vn = g_gme.voice_name ? g_gme.voice_name(emu, i) : nullptr;
            sv.name = (vn && vn[0]) ? std::string(vn) : ("Voice " + std::to_string(i + 1));
            sv.kind = classify_gme_voice_kind(sv.name);
            shadows.push_back(std::move(sv));
        }
        shadow_frames_44k = pos_frames;
    }

    void advance_shadows_to(uint64_t target_44k) {
        if (shadows.empty() || target_44k <= shadow_frames_44k) return;
        uint64_t delta_44k = target_44k - shadow_frames_44k;
        size_t sframes = static_cast<size_t>((delta_44k * kShadowRate) / 44100ULL);
        if (sframes == 0) return;
        if (sframes > 2048) sframes = 2048;
        shadow_tmp.resize(sframes * 2);
        constexpr float kInv = 1.0f / 32768.0f;
        for (auto &sv : shadows) {
            if (!sv.emu) continue;
            if (g_gme.play(sv.emu, static_cast<int>(sframes * 2), shadow_tmp.data()) != nullptr) continue;
            double sum_l = 0.0, sum_r = 0.0, sum_m = 0.0;
            for (size_t i = 0; i < sframes; ++i) {
                float l = static_cast<float>(shadow_tmp[i * 2]) * kInv;
                float r = static_cast<float>(shadow_tmp[i * 2 + 1]) * kInv;
                float m = 0.5f * (l + r);
                sum_l += static_cast<double>(l) * l;
                sum_r += static_cast<double>(r) * r;
                sum_m += static_cast<double>(m) * m;
                sv.ring[sv.ring_pos] = m;
                sv.ring_pos = (sv.ring_pos + 1) % kShadowWin;
            }
            float rms_l = static_cast<float>(std::sqrt(sum_l / static_cast<double>(sframes)));
            float rms_r = static_cast<float>(std::sqrt(sum_r / static_cast<double>(sframes)));
            sv.last_rms = static_cast<float>(std::sqrt(sum_m / static_cast<double>(sframes)));
            float lr_sum = rms_l + rms_r;
            sv.last_pan = (lr_sum > 1e-4f) ? std::clamp((rms_r - rms_l) / lr_sum, -1.0f, 1.0f) : 0.0f;
            if (sv.kind == 0 && sv.last_rms > 0.004f) {
                float ordered[kShadowWin];
                size_t tail = kShadowWin - sv.ring_pos;
                std::memcpy(ordered, sv.ring.data() + sv.ring_pos, tail * sizeof(float));
                if (sv.ring_pos > 0) std::memcpy(ordered + tail, sv.ring.data(), sv.ring_pos * sizeof(float));
                sv.last_hz = gme_estimate_pitch_hz(ordered, kShadowWin, static_cast<double>(kShadowRate));
            } else {
                sv.last_hz = 0.0;
            }
        }
        shadow_frames_44k = target_44k;
    }

public:
    ~GmeDecoder() override {
        close_shadows();
        if (emu && g_gme.del) g_gme.del(emu);
    }

    bool open(const std::string &path, int32_t subsong, int32_t loop_count, int32_t untimed_secs, int32_t mute_mask, std::string &err) {
        if (!g_gme.init()) {
            err = "libgme.so.0 not available";
            return false;
        }
        file_path = path;
        const char *ge = g_gme.open_file(path.c_str(), &emu, 44100);
        if (ge || !emu) {
            err = ge ? ge : "libgme rejected file";
            return false;
        }
        int tc = g_gme.track_count ? g_gme.track_count(emu) : 1;
        track_idx = (subsong >= 0 && subsong < tc) ? subsong : 0;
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
            if (shadows_init) {
                for (auto &sv : shadows) {
                    if (sv.emu) g_gme.seek(sv.emu, ms);
                    sv.ring.fill(0.0f);
                    sv.ring_pos = 0;
                }
                shadow_frames_44k = frame;
            }
            return true;
        }
        return false;
    }

    void set_mute_mask(int32_t mask) override {
        if (emu && g_gme.mute_voices) g_gme.mute_voices(emu, mask);
    }

    void publish_inspection(double time_sec) override {
        if (!emu) return;
        ensure_shadows();
        advance_shadows_to(pos_frames);
        if (shadows.empty()) return;
        KogVoice out_v[16];
        KogVoices voices{out_v, 16};
        for (const auto &sv : shadows) {
            bool active = sv.last_rms > 0.004f;
            float lvl = active ? std::clamp(sv.last_rms * 3.5f, 0.05f, 1.0f) : 0.0f;
            auto &v = voices.add(sv.name.c_str(), sv.kind, active, sv.kind == 0 ? sv.last_hz : 0.0, lvl, sv.last_pan);
            if (!meta.system_name.empty()) {
                std::snprintf(v.instrument, sizeof(v.instrument), "%s", meta.system_name.c_str());
            }
            if (active && sv.kind == 0 && sv.last_hz > 0.0) {
                std::snprintf(v.details, sizeof(v.details), "Frequency=%.2f Hz | Level=%d%%",
                              sv.last_hz, static_cast<int>(std::lround(lvl * 100.0f)));
            } else if (active) {
                std::snprintf(v.details, sizeof(v.details), "Level=%d%%",
                              static_cast<int>(std::lround(lvl * 100.0f)));
            }
        }
        if (voices.count > 0) kog_inspection_publish(time_sec, out_v, voices.count);
    }

    std::string inspection_detail() const override {
        return meta.system_name.empty() ? "Live isolated hardware voice inspection" : ("Live voices · " + meta.system_name);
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
static size_t gsf_inspect_wrap(KogGsf *h, KogVoice *out, size_t cap) {
    double ahead = 0.0;
    return kog_gsf_inspect(h, out, cap, &ahead);
}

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
          const char *(*ErrFn)(void),
          size_t (*InspectFn)(Handle *, KogVoice *, size_t)>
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

    void publish_inspection(double time_sec) override {
        if (!h || !InspectFn) return;
        KogVoice voices[64];
        size_t n = InspectFn(h, voices, 64);
        if (n > 0) kog_inspection_publish(time_sec, voices, n);
    }
};

using GsfDecoder  = XsfBridgeDecoder<KogGsf,  kog_gsf_open,  kog_gsf_free,  kog_gsf_sample_rate,  kog_gsf_total_frames,  kog_gsf_title,  kog_gsf_artist,  kog_gsf_album,  kog_gsf_render,  kog_gsf_seek,  kog_gsf_last_error,  gsf_inspect_wrap>;
using UsfDecoder  = XsfBridgeDecoder<KogUsf,  kog_usf_open,  kog_usf_free,  kog_usf_sample_rate,  kog_usf_total_frames,  kog_usf_title,  kog_usf_artist,  kog_usf_album,  kog_usf_render,  kog_usf_seek,  kog_usf_last_error,  kog_usf_inspect>;
using SdsfDecoder = XsfBridgeDecoder<KogSdsf, kog_sdsf_open, kog_sdsf_free, kog_sdsf_sample_rate, kog_sdsf_total_frames, kog_sdsf_title, kog_sdsf_artist, kog_sdsf_album, kog_sdsf_render, kog_sdsf_seek, kog_sdsf_last_error, kog_sdsf_inspect>;
using NcsfDecoder = XsfBridgeDecoder<KogNcsf, kog_ncsf_open, kog_ncsf_free, kog_ncsf_sample_rate, kog_ncsf_total_frames, kog_ncsf_title, kog_ncsf_artist, kog_ncsf_album, kog_ncsf_render, kog_ncsf_seek, kog_ncsf_last_error, kog_ncsf_inspection>;
using QsfDecoder  = XsfBridgeDecoder<KogQsf,  kog_qsf_open,  kog_qsf_free,  kog_qsf_sample_rate,  kog_qsf_total_frames,  kog_qsf_title,  kog_qsf_artist,  kog_qsf_album,  kog_qsf_render,  kog_qsf_seek,  kog_qsf_last_error,  kog_qsf_inspect>;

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

    void publish_inspection(double time_sec) override {
        if (!dec) return;
        uint8_t regs[32 * 3] = {};
        uint32_t count = std::min<uint32_t>(kog_sid_registers(dec, regs, 3), 3u);
        double clock = kog_sid_clock(dec);
        if (clock <= 0.0) clock = 985248.0;
        std::vector<InspChannel> chs;
        std::vector<InspField> glob;
        for (uint32_t chip = 0; chip < count; ++chip) {
            const uint8_t *r = regs + chip * 32;
            uint8_t vol = r[24] & 15u;
            uint16_t cutoff = static_cast<uint16_t>(r[21] & 7u) | (static_cast<uint16_t>(r[22]) << 3);
            char fb[96];
            std::snprintf(fb, sizeof(fb), "cutoff %03X resonance %X routing %X",
                          cutoff, (r[23] >> 4) & 0xF, r[23] & 0xF);
            glob.push_back({"SID " + std::to_string(chip + 1) + " filter", fb});
            for (uint32_t voice = 0; voice < 3; ++voice) {
                const uint8_t *d = r + voice * 7;
                uint16_t freq = static_cast<uint16_t>(d[0]) | (static_cast<uint16_t>(d[1]) << 8);
                uint16_t pw = static_cast<uint16_t>(d[2]) | (static_cast<uint16_t>(d[3] & 15u) << 8);
                uint8_t ctrl = d[4];
                bool gate = (ctrl & 1u) != 0;
                bool noise = (ctrl & 0x80u) != 0;
                bool active = gate && ((ctrl & 0xF0u) != 0) && ((ctrl & 8u) == 0);
                double hz = static_cast<double>(freq) * clock / 16777216.0;
                std::string wave;
                auto add_w = [&](uint8_t bit, const char *nm) {
                    if (ctrl & bit) { if (!wave.empty()) wave += " + "; wave += nm; }
                };
                add_w(0x10, "Triangle");
                add_w(0x20, "Saw");
                add_w(0x40, "Pulse");
                add_w(0x80, "Noise");

                InspChannel ch;
                ch.id = chip * 3 + voice;
                ch.name = "SID " + std::to_string(chip + 1) + " · Voice " + std::to_string(voice + 1);
                ch.kind = noise ? "noise" : "tonal";
                ch.instrument = wave;
                ch.active = active;
                ch.level = active ? (static_cast<float>(vol) / 15.0f) : 0.0f;
                ch.pan = 0.0f;
                if (active && !noise) {
                    float key = kog_frequency_key(hz);
                    if (key >= 0.0f && key <= 127.5f) {
                        ch.notes.push_back({key, ch.level, gate});
                    }
                }
                char tmpb[64];
                std::snprintf(tmpb, sizeof(tmpb), "%04X · %.2f Hz", freq, hz);
                ch.fields.push_back({"Frequency", tmpb});
                std::snprintf(tmpb, sizeof(tmpb), "%03X", pw);
                ch.fields.push_back({"Pulse width", tmpb});
                ch.fields.push_back({"Gate", gate ? "On" : "Off"});
                std::snprintf(tmpb, sizeof(tmpb), "%02X %02X", d[5], d[6]);
                ch.fields.push_back({"ADSR", tmpb});
                std::snprintf(tmpb, sizeof(tmpb), "%02X", ctrl);
                ch.fields.push_back({"Control", tmpb});
                ch.fields.push_back({"Volume", std::to_string(vol)});
                chs.push_back(std::move(ch));
            }
        }
        if (!chs.empty()) g_insp.publish_rich(time_sec, std::move(chs), std::move(glob), nullptr, -1.0);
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

struct MidiChannelTracker {
    struct NoteState {
        float velocity = 0.0f;
        bool held = true;
    };
    struct ChState {
        bool seen = false;
        uint8_t program = 0;
        uint8_t volume = 100;
        uint8_t expr = 127;
        uint8_t pan = 64;
        bool sustain = false;
        float bend_semi = 0.0f;
        std::map<uint8_t, NoteState> notes;
    };
    std::array<ChState, 16> chs{};

    static const char *gm_name(uint8_t p) {
        static const char *kGm[128] = {
            "Acoustic Grand Piano", "Bright Acoustic Piano", "Electric Grand Piano", "Honky-tonk Piano",
            "Electric Piano 1", "Electric Piano 2", "Harpsichord", "Clavinet",
            "Celesta", "Glockenspiel", "Music Box", "Vibraphone",
            "Marimba", "Xylophone", "Tubular Bells", "Dulcimer",
            "Drawbar Organ", "Percussive Organ", "Rock Organ", "Church Organ",
            "Reed Organ", "Accordion", "Harmonica", "Tango Accordion",
            "Acoustic Guitar (nylon)", "Acoustic Guitar (steel)", "Electric Guitar (jazz)", "Electric Guitar (clean)",
            "Electric Guitar (muted)", "Overdriven Guitar", "Distortion Guitar", "Guitar Harmonics",
            "Acoustic Bass", "Electric Bass (finger)", "Electric Bass (pick)", "Fretless Bass",
            "Slap Bass 1", "Slap Bass 2", "Synth Bass 1", "Synth Bass 2",
            "Violin", "Viola", "Cello", "Contrabass",
            "Tremolo Strings", "Pizzicato Strings", "Orchestral Harp", "Timpani",
            "String Ensemble 1", "String Ensemble 2", "Synth Strings 1", "Synth Strings 2",
            "Choir Aahs", "Voice Oohs", "Synth Voice", "Orchestra Hit",
            "Trumpet", "Trombone", "Tuba", "Muted Trumpet",
            "French Horn", "Brass Section", "Synth Brass 1", "Synth Brass 2",
            "Soprano Sax", "Alto Sax", "Tenor Sax", "Baritone Sax",
            "Oboe", "English Horn", "Bassoon", "Clarinet",
            "Piccolo", "Flute", "Recorder", "Pan Flute",
            "Blown Bottle", "Shakuhachi", "Whistle", "Ocarina",
            "Lead 1 (square)", "Lead 2 (sawtooth)", "Lead 3 (calliope)", "Lead 4 (chiff)",
            "Lead 5 (charang)", "Lead 6 (voice)", "Lead 7 (fifths)", "Lead 8 (bass + lead)",
            "Pad 1 (new age)", "Pad 2 (warm)", "Pad 3 (polysynth)", "Pad 4 (choir)",
            "Pad 5 (bowed)", "Pad 6 (metallic)", "Pad 7 (halo)", "Pad 8 (sweep)",
            "FX 1 (rain)", "FX 2 (soundtrack)", "FX 3 (crystal)", "FX 4 (atmosphere)",
            "FX 5 (brightness)", "FX 6 (goblins)", "FX 7 (echoes)", "FX 8 (sci-fi)",
            "Sitar", "Banjo", "Shamisen", "Koto",
            "Kalimba", "Bagpipe", "Fiddle", "Shanai",
            "Tinkle Bell", "Agogo", "Steel Drums", "Woodblock",
            "Taiko Drum", "Melodic Tom", "Synth Drum", "Reverse Cymbal",
            "Guitar Fret Noise", "Breath Noise", "Seashore", "Bird Tweet",
            "Telephone Ring", "Helicopter", "Applause", "Gunshot"
        };
        return kGm[p & 127];
    }

    void reset() {
        for (auto &c : chs) c = ChState{};
    }

    void apply(const std::vector<uint8_t> &bytes) {
        if (bytes.empty()) return;
        uint8_t st = bytes[0];
        if (st < 0x80 || st >= 0xF0) return;
        uint8_t cmd = st & 0xF0;
        uint8_t ch = st & 0x0F;
        auto &c = chs[ch];
        c.seen = true;
        if (cmd == 0x90 && bytes.size() >= 3) {
            uint8_t k = bytes[1] & 127;
            uint8_t v = bytes[2] & 127;
            if (v > 0) {
                c.notes[k] = {static_cast<float>(v) / 127.0f, true};
            } else {
                auto it = c.notes.find(k);
                if (it != c.notes.end()) {
                    if (c.sustain) it->second.held = false;
                    else c.notes.erase(it);
                }
            }
        } else if (cmd == 0x80 && bytes.size() >= 3) {
            uint8_t k = bytes[1] & 127;
            auto it = c.notes.find(k);
            if (it != c.notes.end()) {
                if (c.sustain) it->second.held = false;
                else c.notes.erase(it);
            }
        } else if (cmd == 0xC0 && bytes.size() >= 2) {
            c.program = bytes[1] & 127;
        } else if (cmd == 0xB0 && bytes.size() >= 3) {
            uint8_t cc = bytes[1] & 127;
            uint8_t val = bytes[2] & 127;
            if (cc == 7) c.volume = val;
            else if (cc == 11) c.expr = val;
            else if (cc == 10) c.pan = val;
            else if (cc == 64) {
                c.sustain = (val >= 64);
                if (!c.sustain) {
                    for (auto it = c.notes.begin(); it != c.notes.end(); ) {
                        if (!it->second.held) it = c.notes.erase(it);
                        else ++it;
                    }
                }
            } else if (cc == 120 || cc == 123) {
                c.notes.clear();
            }
        } else if (cmd == 0xE0 && bytes.size() >= 3) {
            int raw = (static_cast<int>(bytes[1] & 127)) | (static_cast<int>(bytes[2] & 127) << 7);
            c.bend_semi = (static_cast<float>(raw - 8192) / 8192.0f) * 2.0f;
        }
    }

    void publish(double time_sec) const {
        std::vector<InspChannel> out;
        for (uint32_t i = 0; i < 16; ++i) {
            const auto &c = chs[i];
            if (!c.seen) continue;
            InspChannel ic;
            ic.id = i;
            ic.name = "MIDI Ch " + std::to_string(i + 1);
            ic.kind = (i == 9) ? "percussion" : "tonal";
            ic.instrument = (i == 9) ? "GM Percussion" : gm_name(c.program);
            float vol_scale = (static_cast<float>(c.volume) / 127.0f) * (static_cast<float>(c.expr) / 127.0f);
            float max_vel = 0.0f;
            for (const auto &[k, ns] : c.notes) {
                float vel = std::clamp(ns.velocity * vol_scale, 0.01f, 1.0f);
                if (vel > max_vel) max_vel = vel;
                ic.notes.push_back({static_cast<float>(k) + (i == 9 ? 0.0f : c.bend_semi), vel, ns.held});
            }
            ic.active = !ic.notes.empty();
            ic.level = ic.active ? max_vel : 0.0f;
            ic.pan = (static_cast<float>(c.pan) - 64.0f) / 64.0f;
            ic.fields.push_back({"Program", std::to_string(c.program + 1)});
            ic.fields.push_back({"Volume", std::to_string(c.volume)});
            if (c.sustain) ic.fields.push_back({"Sustain", "On"});
            out.push_back(std::move(ic));
        }
        if (!out.empty()) g_insp.publish_rich(time_sec, std::move(out), {}, nullptr, -1.0);
    }
};

class Sc55MidiDecoder final : public DecoderBase {
    ParsedMidi midi;
    MidiChannelTracker midi_insp;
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
        midi_insp.reset();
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
                midi_insp.apply(midi.events[ev_idx].bytes);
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
                midi_insp.apply(midi.events[ev_idx].bytes);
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

    void publish_inspection(double time_sec) override {
        midi_insp.publish(time_sec);
    }

    const char *inspection_kind() const override { return "events"; }
};

/* ── 9. libADLMIDI Decoder (OPL3 MIDI / XMI / MUS / fallback) ── */
class AdlMidiDecoder final : public DecoderBase {
    ADL_MIDIPlayer *adl = nullptr;
    std::vector<short> tmp;
    ParsedMidi smf_shadow;
    bool has_smf = false;
    size_t smf_idx = 0;
    MidiChannelTracker midi_insp;
    uint64_t pos_frames = 0;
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
        std::vector<uint8_t> raw;
        if (read_file_bytes(path, raw) && parse_smf_bytes(raw, smf_shadow)) {
            has_smf = true;
            smf_idx = 0;
            midi_insp.reset();
        }
        pos_frames = 0;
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
        pos_frames += static_cast<uint64_t>(got / 2);
        if (has_smf) {
            uint64_t cur_ns = (pos_frames * 1000000000ULL) / 44100ULL;
            while (smf_idx < smf_shadow.events.size() && smf_shadow.events[smf_idx].timestamp_ns <= cur_ns) {
                midi_insp.apply(smf_shadow.events[smf_idx].bytes);
                smf_idx++;
            }
        }
        return got / 2;
    }

    bool seek_frame(uint64_t frame) override {
        if (!adl) return false;
        adl_positionSeek(adl, static_cast<double>(frame) / 44100.0);
        pos_frames = frame;
        if (has_smf) {
            midi_insp.reset();
            smf_idx = 0;
            uint64_t cur_ns = (pos_frames * 1000000000ULL) / 44100ULL;
            while (smf_idx < smf_shadow.events.size() && smf_shadow.events[smf_idx].timestamp_ns <= cur_ns) {
                midi_insp.apply(smf_shadow.events[smf_idx].bytes);
                smf_idx++;
            }
        }
        return true;
    }

    void publish_inspection(double time_sec) override {
        if (has_smf) midi_insp.publish(time_sec);
    }

    const char *inspection_kind() const override { return has_smf ? "events" : "registers"; }
};

/* ── 10. libopenmpt Decoder (.mod, .xm, .it, .s3m, .mptm, etc.) ── */
static bool openmpt_parse_note_str(const std::string &s, float &out_key, bool &is_off) {
    is_off = false;
    if (s.size() < 3) return false;
    if (s == "===" || s == "^^^" || s == "~~~" || s == "OFF") {
        is_off = true;
        return false;
    }
    int semi = -1;
    switch (std::toupper(static_cast<unsigned char>(s[0]))) {
        case 'C': semi = 0; break;
        case 'D': semi = 2; break;
        case 'E': semi = 4; break;
        case 'F': semi = 5; break;
        case 'G': semi = 7; break;
        case 'A': semi = 9; break;
        case 'B': semi = 11; break;
        default: return false;
    }
    if (s[1] == '#' || s[1] == '+') semi += 1;
    else if (s[1] == 'b') semi -= 1;
    else if (s[1] != '-') return false;
    if (s[2] < '0' || s[2] > '9') return false;
    int oct = s[2] - '0';
    int key = (oct + 1) * 12 + semi;
    if (key < 0 || key > 127) return false;
    out_key = static_cast<float>(key);
    return true;
}

static std::string openmpt_clean_dots(const std::string &s) {
    bool all_dots = !s.empty();
    for (char c : s) {
        if (c != '.' && c != ' ') { all_dots = false; break; }
    }
    return all_dots ? "" : insp_trim_str(s);
}

class OpenMptDecoder final : public DecoderBase {
    void *mod = nullptr;
    int32_t num_ch = 0;
    std::vector<std::string> ch_names;
    std::vector<std::string> inst_names;
    std::vector<std::string> samp_names;
    struct ChTrackState {
        float last_key = -1.0f;
        bool held = false;
        std::string last_inst;
        std::string last_vol;
        std::string last_fx;
    };
    std::vector<ChTrackState> ch_state;
    int32_t last_pat = -1, last_ord = -1, last_row = -1;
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
            num_ch = std::clamp(g_openmpt.get_num_ch(mod), 0, 64);
            ch_names.clear();
            ch_state.assign(static_cast<size_t>(num_ch), ChTrackState{});
            for (int32_t i = 0; i < num_ch; ++i) {
                std::string nm = "Channel " + std::to_string(i + 1);
                if (g_openmpt.get_ch_name && g_openmpt.free_str) {
                    if (const char *cn = g_openmpt.get_ch_name(mod, i)) {
                        if (cn[0]) nm = cn;
                        g_openmpt.free_str(cn);
                    }
                }
                ch_names.push_back(nm);
                if (i < 16) meta.voices.push_back(nm);
            }
        }
        if (g_openmpt.get_num_inst && g_openmpt.get_inst_name && g_openmpt.free_str) {
            int32_t ni = std::clamp(g_openmpt.get_num_inst(mod), 0, 256);
            for (int32_t i = 0; i < ni; ++i) {
                const char *s = g_openmpt.get_inst_name(mod, i);
                inst_names.emplace_back(s ? s : "");
                if (s) g_openmpt.free_str(s);
            }
        }
        if (g_openmpt.get_num_samp && g_openmpt.get_samp_name && g_openmpt.free_str) {
            int32_t ns = std::clamp(g_openmpt.get_num_samp(mod), 0, 256);
            for (int32_t i = 0; i < ns; ++i) {
                const char *s = g_openmpt.get_samp_name(mod, i);
                samp_names.emplace_back(s ? s : "");
                if (s) g_openmpt.free_str(s);
            }
        }
        last_pat = last_ord = last_row = -1;
        return true;
    }

    int64_t render_stereo(float *out, size_t frames) override {
        if (!mod) return 0;
        return static_cast<int64_t>(g_openmpt.read_float_stereo(mod, 44100, frames, out));
    }

    bool seek_frame(uint64_t frame) override {
        if (!mod || !g_openmpt.set_pos_sec) return false;
        g_openmpt.set_pos_sec(mod, static_cast<double>(frame) / 44100.0);
        last_pat = last_ord = last_row = -1;
        for (auto &cs : ch_state) cs = ChTrackState{};
        return true;
    }

    void publish_inspection(double time_sec) override {
        if (!mod || num_ch <= 0) return;
        int32_t pat = g_openmpt.get_cur_pattern ? g_openmpt.get_cur_pattern(mod) : 0;
        int32_t ord = g_openmpt.get_cur_order   ? g_openmpt.get_cur_order(mod)   : 0;
        int32_t row = g_openmpt.get_cur_row     ? g_openmpt.get_cur_row(mod)     : 0;
        int32_t spd = g_openmpt.get_cur_speed   ? g_openmpt.get_cur_speed(mod)   : 6;
        double tempo = 125.0;
        if (g_openmpt.get_cur_tempo2) tempo = g_openmpt.get_cur_tempo2(mod);
        else if (g_openmpt.get_cur_tempo) tempo = static_cast<double>(g_openmpt.get_cur_tempo(mod));

        bool row_changed = (pat != last_pat || ord != last_ord || row != last_row);
        InspRow native_row;
        bool has_native_row = false;
        if (row_changed && g_openmpt.fmt_pat_cmd && g_openmpt.free_str) {
            last_pat = pat; last_ord = ord; last_row = row;
            char lbuf[32];
            std::snprintf(lbuf, sizeof(lbuf), "%02X:%02X:%02X", ord & 0xFF, pat & 0xFF, row & 0xFF);
            native_row.label = lbuf;
            native_row.time = time_sec;
            has_native_row = true;
            for (int32_t c = 0; c < num_ch; ++c) {
                auto fmt = [&](int32_t cmd) -> std::string {
                    const char *s = g_openmpt.fmt_pat_cmd(mod, pat, row, c, cmd);
                    if (!s) return "";
                    std::string r(s);
                    g_openmpt.free_str(s);
                    return r;
                };
                std::string note_s = openmpt_clean_dots(fmt(0));
                std::string inst_s = openmpt_clean_dots(fmt(1));
                std::string vol_s  = openmpt_clean_dots(fmt(2) + fmt(4));
                std::string fx_s   = openmpt_clean_dots(fmt(3) + fmt(5));

                auto &cs = ch_state[static_cast<size_t>(c)];
                if (!note_s.empty()) {
                    float parsed_key = -1.0f;
                    bool is_off = false;
                    if (openmpt_parse_note_str(note_s, parsed_key, is_off)) {
                        cs.last_key = parsed_key;
                        cs.held = true;
                    } else if (is_off) {
                        cs.held = false;
                    }
                }
                if (!inst_s.empty()) {
                    int idx = static_cast<int>(std::strtol(inst_s.c_str(), nullptr, 10));
                    std::string nm;
                    if (idx > 0 && static_cast<size_t>(idx - 1) < inst_names.size() && !inst_names[static_cast<size_t>(idx - 1)].empty()) {
                        nm = inst_names[static_cast<size_t>(idx - 1)];
                    } else if (idx > 0 && static_cast<size_t>(idx - 1) < samp_names.size() && !samp_names[static_cast<size_t>(idx - 1)].empty()) {
                        nm = samp_names[static_cast<size_t>(idx - 1)];
                    }
                    cs.last_inst = nm.empty() ? inst_s : (inst_s + " " + nm);
                }
                if (!vol_s.empty()) cs.last_vol = vol_s;
                if (!fx_s.empty()) cs.last_fx = fx_s;

                InspCell cell;
                cell.channel = static_cast<uint32_t>(c);
                cell.notes = note_s;
                cell.instrument = inst_s;
                cell.volume = vol_s;
                if (!fx_s.empty()) cell.effects.push_back({"FX", fx_s});
                native_row.cells.push_back(std::move(cell));
            }
        }

        std::vector<InspChannel> chs;
        chs.reserve(static_cast<size_t>(num_ch));
        for (int32_t c = 0; c < num_ch; ++c) {
            float vu_m = g_openmpt.get_ch_vu_mono  ? g_openmpt.get_ch_vu_mono(mod, c)  : 0.0f;
            float vu_l = g_openmpt.get_ch_vu_left  ? g_openmpt.get_ch_vu_left(mod, c)  : vu_m;
            float vu_r = g_openmpt.get_ch_vu_right ? g_openmpt.get_ch_vu_right(mod, c) : vu_m;
            float lvl = std::clamp(vu_m, 0.0f, 1.0f);
            float pan = (vu_l + vu_r > 1e-4f) ? std::clamp((vu_r - vu_l) / (vu_l + vu_r), -1.0f, 1.0f) : 0.0f;
            const auto &cs = ch_state[static_cast<size_t>(c)];

            InspChannel ic;
            ic.id = static_cast<uint32_t>(c);
            ic.name = ch_names[static_cast<size_t>(c)];
            ic.kind = "sample";
            ic.instrument = cs.last_inst;
            ic.level = lvl;
            ic.pan = pan;
            ic.active = (lvl > 0.004f) || (cs.held && cs.last_key >= 0.0f);
            if (ic.active && cs.last_key >= 0.0f) {
                ic.notes.push_back({cs.last_key, std::max(lvl, 0.2f), cs.held});
            }
            if (!cs.last_fx.empty()) ic.fields.push_back({"FX", cs.last_fx});
            chs.push_back(std::move(ic));
        }

        char tbuf[32];
        std::snprintf(tbuf, sizeof(tbuf), "%.2f BPM", tempo);
        std::vector<InspField> glob = {
            {"Order", std::to_string(ord)},
            {"Pattern", std::to_string(pat)},
            {"Row", std::to_string(row)},
            {"Speed", std::to_string(spd)},
            {"Tempo", tbuf}
        };
        g_insp.publish_rich(time_sec, std::move(chs), std::move(glob), has_native_row ? &native_row : nullptr, tempo);
    }

    const char *inspection_kind() const override { return "patterns"; }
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

/* ── Exact Port of kog_playback_policy::waveform (6-Band Dynamic Island Meter) ── */
static constexpr size_t   kWaveformBars            = 6;
static constexpr uint32_t kWaveformUpdatesPerSec   = 20;
static constexpr float    kWaveformStopsHz[7]      = {20.0f, 81.0f, 170.0f, 527.0f, 1500.0f, 4500.0f, 10000.0f};
static constexpr float    kWaveformAmplitudeGain   = 0.6f;
static constexpr float    kWaveformExponentialGain = 0.4f;
static constexpr float    kWaveformFreqExponent    = -0.15f;
static constexpr double   kWaveformAdjustment[5]   = {0.0, 3.840823, -8.182433, 7.772333, -2.430722};

static size_t waveform_next_pow2_min4(size_t len) {
    size_t n = 4;
    while (n < len) {
        n <<= 1;
    }
    return n;
}

static size_t waveform_frame_len_impl(uint32_t sample_rate) {
    double half_update = std::ceil(static_cast<double>(sample_rate) / static_cast<double>(kWaveformUpdatesPerSec)) * 0.5;
    size_t shift = static_cast<size_t>(std::llround(std::log2(std::max(2.0, half_update))));
    if (shift > 20) shift = 20;
    return static_cast<size_t>(1) << shift;
}

static void waveform_fft_inplace(float *real, float *imag, size_t n) {
    size_t j = 0;
    for (size_t i = 1; i < n; ++i) {
        size_t bit = n >> 1;
        while ((j & bit) != 0) {
            j ^= bit;
            bit >>= 1;
        }
        j |= bit;
        if (i < j) {
            std::swap(real[i], real[j]);
            std::swap(imag[i], imag[j]);
        }
    }
    constexpr double kPiD = 3.14159265358979323846;
    for (size_t len = 2; len <= n; len <<= 1) {
        double angle = -2.0 * kPiD / static_cast<double>(len);
        size_t half = len >> 1;
        for (size_t start = 0; start < n; start += len) {
            for (size_t k = 0; k < half; ++k) {
                double ang = angle * static_cast<double>(k);
                float wr = static_cast<float>(std::cos(ang));
                float wi = static_cast<float>(std::sin(ang));
                size_t a = start + k;
                size_t b = a + half;
                float tr = real[b] * wr - imag[b] * wi;
                float ti = real[b] * wi + imag[b] * wr;
                real[b] = real[a] - tr;
                imag[b] = imag[a] - ti;
                real[a] += tr;
                imag[a] += ti;
            }
        }
    }
}

static void waveform_levels_with_scratch(const float *samples, size_t len, uint32_t sample_rate,
                                         std::vector<float> &real, std::vector<float> &imag,
                                         double out_6[6]) {
    if (!out_6) return;
    size_t n = waveform_next_pow2_min4(len);
    if (real.size() != n) real.resize(n);
    if (imag.size() != n) imag.resize(n);
    std::fill(real.begin(), real.end(), 0.0f);
    std::fill(imag.begin(), imag.end(), 0.0f);
    constexpr float kPiF = 3.14159265358979323846f;
    if (samples) {
        for (size_t i = 0; i < len; ++i) {
            float phase = 2.0f * kPiF * static_cast<float>(i) / static_cast<float>(n);
            real[i] = samples[i] * 0.8165f * (1.0f - std::cos(phase));
        }
    }
    waveform_fft_inplace(real.data(), imag.data(), n);
    size_t half = n / 2;
    float scale = 2.0f / static_cast<float>(half);
    auto magnitude = [&](size_t i) -> float {
        float re = (i == 0) ? real[0] : real[i];
        float im = (i == 0) ? real[half] : imag[i];
        return 2.0f * std::sqrt(re * re + im * im) * scale;
    };

    float bands[kWaveformBars] = {};
    float bin_hz = static_cast<float>(sample_rate) / static_cast<float>(2 * half);
    size_t band = 0;
    for (size_t i = 0; i < half; ++i) {
        if (band == kWaveformBars) break;
        float frequency = static_cast<float>(i) * bin_hz;
        float low = kWaveformStopsHz[band];
        float high = kWaveformStopsHz[band + 1];
        if (frequency >= low && frequency <= high) {
            bands[band] += magnitude(i);
            continue;
        }
        if (5 > band && frequency >= high) {
            for (;;) {
                band += 1;
                if (5 <= band || frequency < kWaveformStopsHz[band + 1]) break;
            }
        }
        if (band < kWaveformBars) {
            bands[band] += magnitude(i) / (high - low);
        }
    }

    for (size_t idx = 0; idx < kWaveformBars; ++idx) {
        float compressed = std::pow(bands[idx] * kWaveformAmplitudeGain, kWaveformExponentialGain);
        double x = static_cast<double>((1.0f + static_cast<float>(idx) * kWaveformFreqExponent) * compressed);
        double curve = 0.0;
        double xp = 1.0;
        for (int p = 0; p < 5; ++p) {
            curve += kWaveformAdjustment[p] * xp;
            xp *= x;
        }
        float v = compressed * static_cast<float>(curve);
        if (!(v >= 0.0f)) v = 0.0f;
        if (v > 1.0f) v = 1.0f;
        out_6[idx] = static_cast<double>(v);
    }
}

struct WaveformAnalyzer {
    uint32_t sample_rate = 44100;
    uint32_t update_interval = 2205;
    std::vector<float> frame;
    std::vector<float> ordered;
    std::vector<float> scratch_re;
    std::vector<float> scratch_im;
    size_t cursor = 0;
    uint32_t since_update = 0;
    double levels[kWaveformBars] = {};

    void init(uint32_t sr) {
        sample_rate = (sr > 0) ? sr : 44100u;
        update_interval = std::max<uint32_t>(1u, sample_rate / kWaveformUpdatesPerSec);
        size_t flen = waveform_frame_len_impl(sample_rate);
        size_t n = waveform_next_pow2_min4(flen);
        frame.assign(flen, 0.0f);
        ordered.assign(flen, 0.0f);
        scratch_re.assign(n, 0.0f);
        scratch_im.assign(n, 0.0f);
        cursor = 0;
        since_update = 0;
        std::memset(levels, 0, sizeof(levels));
    }

    bool push(float mono_sample) {
        if (frame.empty()) return false;
        frame[cursor] = mono_sample;
        cursor = (cursor + 1) % frame.size();
        since_update += 1;
        if (since_update < update_interval) {
            return false;
        }
        since_update = 0;
        size_t tail = frame.size() - cursor;
        if (tail > 0) {
            std::memcpy(ordered.data(), frame.data() + cursor, tail * sizeof(float));
        }
        if (cursor > 0) {
            std::memcpy(ordered.data() + tail, frame.data(), cursor * sizeof(float));
        }
        waveform_levels_with_scratch(ordered.data(), ordered.size(), sample_rate,
                                     scratch_re, scratch_im, levels);
        return true;
    }

    void reset() {
        std::fill(frame.begin(), frame.end(), 0.0f);
        cursor = 0;
        since_update = 0;
        std::memset(levels, 0, sizeof(levels));
    }
};

/* ── Exact Port of kog_audio::visualizer (Lock-Free AudioTap + 2048-pt 40-Band Spectrum + 256-Sample Scope) ── */
struct AudioTap {
    static constexpr size_t kSize = 2048;
    static constexpr size_t kWaveLen = 256;
    static constexpr size_t kBands40 = 40;

    std::array<std::atomic<uint32_t>, kSize> samples;
    std::atomic<size_t> cursor{0};
    std::atomic<uint32_t> rate{48000};

    AudioTap() {
        for (auto &s : samples) {
            s.store(0u, std::memory_order_relaxed);
        }
    }

    static inline uint32_t float_to_bits(float v) {
        uint32_t bits = 0;
        std::memcpy(&bits, &v, sizeof(bits));
        return bits;
    }

    static inline float bits_to_float(uint32_t bits) {
        float v = 0.0f;
        std::memcpy(&v, &bits, sizeof(bits));
        return v;
    }

    void set_rate(uint32_t r) {
        rate.store(r > 0 ? r : 48000u, std::memory_order_relaxed);
    }

    uint32_t get_rate() const {
        return rate.load(std::memory_order_relaxed);
    }

    void push(float sample) {
        size_t cur = cursor.load(std::memory_order_relaxed);
        float clamped = std::isfinite(sample) ? std::clamp(sample, -1.0f, 1.0f) : 0.0f;
        samples[cur % kSize].store(float_to_bits(clamped), std::memory_order_relaxed);
        cursor.store(cur + 1, std::memory_order_release);
    }

    void reset() {
        for (auto &s : samples) {
            s.store(0u, std::memory_order_relaxed);
        }
    }

    void snapshot(bool playing, float out[kSize]) const {
        size_t cur = cursor.load(std::memory_order_acquire);
        if (!playing) {
            std::memset(out, 0, kSize * sizeof(float));
            return;
        }
        for (size_t i = 0; i < kSize; ++i) {
            uint32_t bits = samples[(cur + i) % kSize].load(std::memory_order_relaxed);
            out[i] = bits_to_float(bits);
        }
    }
};

static inline size_t visualizer_bitrev_11(size_t x) {
    size_t r = 0;
    for (int b = 0; b < 11; ++b) {
        r = (r << 1) | (x & 1u);
        x >>= 1;
    }
    return r;
}

static void visualizer_spectrum_impl(const float *mono_2048, uint32_t rate, float out_40[40]) {
    if (!out_40) return;
    constexpr size_t kSize = AudioTap::kSize;
    constexpr float kTauF = 6.28318530717958647692f;
    float real[kSize] = {};
    float imag[kSize] = {};
    if (mono_2048) {
        for (size_t i = 0; i < kSize; ++i) {
            size_t reversed = visualizer_bitrev_11(i);
            float w = 0.5f - 0.5f * std::cos(kTauF * static_cast<float>(i) / static_cast<float>(kSize - 1));
            real[reversed] = mono_2048[i] * w;
        }
    }
    for (size_t length = 2; length <= kSize; length <<= 1) {
        size_t half = length >> 1;
        for (size_t start = 0; start < kSize; start += length) {
            for (size_t k = 0; k < half; ++k) {
                float angle = -kTauF * static_cast<float>(k) / static_cast<float>(length);
                float s = std::sin(angle);
                float c = std::cos(angle);
                size_t a = start + k;
                size_t b = a + half;
                float r = c * real[b] - s * imag[b];
                float im = s * real[b] + c * imag[b];
                real[b] = real[a] - r;
                imag[b] = imag[a] - im;
                real[a] += r;
                imag[a] += im;
            }
        }
    }
    float top = std::max(40.0f, std::min(static_cast<float>(rate) * 0.5f, 20000.0f));
    float denom = static_cast<float>(std::max<uint32_t>(rate, 1u));
    auto bin = [&](int edge) -> size_t {
        float f = 30.0f * std::pow(top / 30.0f, static_cast<float>(edge) / 40.0f) * static_cast<float>(kSize) / denom;
        long long rounded = std::llround(static_cast<double>(f));
        if (rounded < 1) return 1;
        if (rounded > static_cast<long long>(kSize / 2)) return kSize / 2;
        return static_cast<size_t>(rounded);
    };
    for (int band = 0; band < 40; ++band) {
        size_t low = bin(band);
        size_t high = std::min<size_t>(std::max<size_t>(bin(band + 1), low + 1), kSize / 2 + 1);
        float magnitude = 0.0f;
        for (size_t i = low; i < high; ++i) {
            float m = std::hypot(real[i], imag[i]) * 4.0f / static_cast<float>(kSize);
            if (m > magnitude) magnitude = m;
        }
        float val = (20.0f * std::log10(std::max(magnitude, 1e-6f)) + 72.0f) / 72.0f;
        if (!(val >= 0.0f)) val = 0.0f;
        if (val > 1.0f) val = 1.0f;
        out_40[band] = val;
    }
}

/* ── Persistent In-Process Playback Engine (Single Dedicated Pthread) ── */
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

    std::mutex levels_mutex;
    double levels6[6] = {0.0, 0.0, 0.0, 0.0, 0.0, 0.0};
    bool has_levels = false;

    AudioTap tap;

    void clear_vis() {
        {
            std::lock_guard<std::mutex> lk(levels_mutex);
            std::memset(levels6, 0, sizeof(levels6));
            has_levels = false;
        }
        tap.reset();
    }

    void publish_levels6(const double l6[6]) {
        std::lock_guard<std::mutex> lk(levels_mutex);
        std::memcpy(levels6, l6, sizeof(levels6));
        has_levels = true;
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
        g_insp_live_session.store(false, std::memory_order_release);
        if (play_thread.joinable()) {
            play_thread.join();
        }
        playing.store(false, std::memory_order_release);
        paused.store(false, std::memory_order_release);
        g_decoder_cancelled.store(false, std::memory_order_release);
        g_insp.on_stop();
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
    g_insp.on_pause(p);
    if (p) {
        g_eng.clear_vis();
    }
    return 1;
}

int32_t kog_dec_seek_ms(int64_t pos_ms) {
    if (!g_eng.playing.load(std::memory_order_acquire)) return 0;
    if (pos_ms < 0) pos_ms = 0;
    g_insp.set_seeking(true);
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

    /* Reset inspection buffer BEFORE opening decoder so embedded pipe workers (2SF/PSF2)
     * can publish early voices cleanly from frame 0. */
    g_insp.reset_for_track("", "registers", "", "");
    g_insp_live_session.store(true, std::memory_order_release);

    /* Open decoder synchronously on play() so errors are reported IMMEDIATELY (never silent failure!) */
    std::string err;
    std::unique_ptr<DecoderBase> dec = open_any_decoder(path, loop_count, untimed_secs, mute_mask, err);
    if (!dec) {
        g_insp_live_session.store(false, std::memory_order_release);
        g_insp.on_stop();
        g_eng.set_error(err);
        return 0;
    }

    {
        std::lock_guard<std::mutex> ilk(g_insp.mutex);
        g_insp.backend = dec->meta.decoder_name;
        g_insp.kind = dec->inspection_kind();
        g_insp.detail = dec->inspection_detail();
        g_insp.title = dec->meta.title;
        g_insp.playing = true;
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
    g_eng.play_thread = std::thread([raw_dec, pa_init = pa, ss, battr, sr, start_frame]() mutable {
        std::unique_ptr<DecoderBase> decoder(raw_dec);
        void *pa = pa_init;
        auto open_pa = [&ss, &battr](int *err_out) -> void * {
            int err = 0;
            void *s = g_pulse.simple_new(nullptr, "Kog", 1 /* PA_STREAM_PLAYBACK */, nullptr,
                                         "Kog Audio", &ss, nullptr, &battr, &err);
            if (err_out) *err_out = err;
            return s;
        };
        EqProcessor eq;
        WaveformAnalyzer wf_analyzer;
        wf_analyzer.init(sr);
        g_eng.tap.set_rate(sr);
        g_eng.tap.reset();
        uint32_t last_eq_gen = UINT32_MAX;
        uint32_t last_mute_gen = g_eng.mute_gen.load(std::memory_order_acquire);
        uint64_t played_frames = start_frame;

        constexpr size_t kChunkFrames = 512; /* ~11.6ms at 44.1kHz -> ultra-responsive volume/pause/seek */
        constexpr size_t kResumeFadeFrames = 256; /* ~5.3-5.8ms linear ramp after reopening sink to avoid click/pop */
        std::vector<float> fbuf(kChunkFrames * 2);
        std::vector<int16_t> sbuf(kChunkFrames * 2);
        bool was_paused = false;
        size_t fade_in_pos = kResumeFadeFrames;

        while (!g_eng.stop_req.load(std::memory_order_acquire)) {
            /* Handle live seek */
            if (g_eng.seek_pending.exchange(false, std::memory_order_acq_rel)) {
                int64_t tms = g_eng.seek_target_ms.load(std::memory_order_acquire);
                uint64_t tf = (tms > 0) ? (static_cast<uint64_t>(tms) * sr) / 1000ULL : 0ULL;
                if (decoder->seek_frame(tf)) {
                    played_frames = tf;
                    eq.reset();
                    wf_analyzer.reset();
                    g_eng.clear_vis();
                    g_insp.on_seek(static_cast<double>(tf) / static_cast<double>(sr));
                    if (pa && g_pulse.simple_flush) {
                        int fe = 0;
                        g_pulse.simple_flush(pa, &fe);
                    }
                } else {
                    g_insp.set_seeking(false);
                }
            }

            /* Handle live pause: fully disconnect PipeWire/PulseAudio stream so output device is released */
            if (g_eng.paused.load(std::memory_order_acquire)) {
                if (!was_paused) {
                    wf_analyzer.reset();
                    g_eng.clear_vis();
                    if (pa) {
                        if (g_pulse.simple_flush) {
                            int fe = 0;
                            g_pulse.simple_flush(pa, &fe);
                        }
                        g_pulse.simple_free(pa);
                        pa = nullptr;
                    }
                    was_paused = true;
                }
                ::usleep(12000);
                continue;
            }
            was_paused = false;

            /* Reopen PipeWire/PulseAudio stream on resume (binds to current default output sink) */
            if (!pa) {
                int pa_err = 0;
                pa = open_pa(&pa_err);
                if (!pa) {
                    g_eng.set_error("pa_simple_new failed on resume (code " + std::to_string(pa_err) + ")");
                    break;
                }
                fade_in_pos = 0;
            }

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
                wf_analyzer.reset();
                g_eng.clear_vis();
                g_eng.set_error("Decoder render error");
                break;
            }
            if (got == 0) {
                wf_analyzer.reset();
                g_eng.clear_vis();
                if (!g_eng.stop_req.load(std::memory_order_acquire)) {
                    if (pa && g_pulse.simple_drain) {
                        int de = 0;
                        g_pulse.simple_drain(pa, &de);
                    }
                    g_eng.eof_flag.store(true, std::memory_order_release);
                }
                break;
            }

            size_t nf = static_cast<size_t>(got);
            eq.process_stereo(fbuf.data(), nf);

            /* Feed lock-free AudioTap (for on-demand Visualizer) & 20 Hz Dynamic Island WaveformAnalyzer (pre-volume/mute) */
            if (!g_eng.paused.load(std::memory_order_acquire) && !g_eng.stop_req.load(std::memory_order_acquire)) {
                for (size_t i = 0; i < nf; ++i) {
                    float mono = 0.5f * (fbuf[i * 2] + fbuf[i * 2 + 1]);
                    g_eng.tap.push(mono);
                    if (wf_analyzer.push(mono)) {
                        if (!g_eng.paused.load(std::memory_order_acquire) &&
                            !g_eng.stop_req.load(std::memory_order_acquire)) {
                            g_eng.publish_levels6(wf_analyzer.levels);
                        }
                    }
                }
            }

            float gain = g_eng.muted.load(std::memory_order_acquire)
                ? 0.0f
                : (static_cast<float>(g_eng.vol_pct.load(std::memory_order_acquire)) / 100.0f);

            for (size_t i = 0; i < nf; ++i) {
                float frame_gain = gain;
                if (fade_in_pos < kResumeFadeFrames) {
                    frame_gain *= static_cast<float>(fade_in_pos) / static_cast<float>(kResumeFadeFrames);
                    ++fade_in_pos;
                }
                float vl = fbuf[i * 2] * frame_gain;
                float vr = fbuf[i * 2 + 1] * frame_gain;
                if (vl > 1.0f) vl = 1.0f;
                else if (vl < -1.0f) vl = -1.0f;
                if (vr > 1.0f) vr = 1.0f;
                else if (vr < -1.0f) vr = -1.0f;
                sbuf[i * 2] = static_cast<int16_t>(std::lrintf(vl * 32767.0f));
                sbuf[i * 2 + 1] = static_cast<int16_t>(std::lrintf(vr * 32767.0f));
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

            /* Live Channel Inspector voice capture (zero overhead when Channel Inspector is closed) */
            if (g_insp_enabled.load(std::memory_order_acquire) &&
                !g_insp_pinned.load(std::memory_order_acquire)) {
                int64_t last_q = g_insp_last_query_ms.load(std::memory_order_relaxed);
                if (last_q > 0 && (insp_steady_ms() - last_q) > 5000) {
                    g_insp_enabled.store(false, std::memory_order_release);
                }
            }
            if (kog_inspection_enabled()) {
                decoder->publish_inspection(static_cast<double>(played_frames) / static_cast<double>(sr));
            }
        }

        g_insp_live_session.store(false, std::memory_order_release);
        g_insp.on_stop();
        g_eng.clear_vis();
        if (pa) {
            if (g_eng.stop_req.load(std::memory_order_acquire) && g_pulse.simple_flush) {
                int fe = 0;
                g_pulse.simple_flush(pa, &fe);
            }
            g_pulse.simple_free(pa);
            pa = nullptr;
        }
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
    std::lock_guard<std::mutex> lk(g_eng.levels_mutex);
    if (!g_eng.has_levels) {
        for (int i = 0; i < 6; ++i) out_6[i] = 0.0;
        return 0;
    }
    for (int i = 0; i < 6; ++i) {
        out_6[i] = g_eng.levels6[i];
    }
    return 1;
}

const char *kog_dec_get_visualizer_json(void) {
    static thread_local std::string json_buf;
    bool active = g_eng.playing.load(std::memory_order_acquire) &&
                  !g_eng.paused.load(std::memory_order_acquire) &&
                  !g_eng.eof_flag.load(std::memory_order_acquire);
    float samples[AudioTap::kSize];
    g_eng.tap.snapshot(active, samples);
    float spec[AudioTap::kBands40] = {};
    if (active) {
        visualizer_spectrum_impl(samples, g_eng.tap.get_rate(), spec);
    }
    const float *wave = samples + (AudioTap::kSize - AudioTap::kWaveLen);
    json_buf.clear();
    json_buf.reserve(3072);
    json_buf += "{\"wave\":[";
    char num[24];
    for (size_t i = 0; i < AudioTap::kWaveLen; ++i) {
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
    for (size_t i = 0; i < AudioTap::kBands40; ++i) {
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

void kog_dec_set_inspection_enabled(int32_t enabled) {
    bool on = (enabled != 0);
    g_insp_pinned.store(on, std::memory_order_release);
    g_insp_enabled.store(on, std::memory_order_release);
    if (on) g_insp_last_query_ms.store(insp_steady_ms(), std::memory_order_relaxed);
}

const char *kog_dec_channel_snapshot_json(int32_t include_tracker) {
    static thread_local std::string json_buf;
    insp_touch_active();
    bool playing = g_eng.playing.load(std::memory_order_acquire);
    bool paused = g_eng.paused.load(std::memory_order_acquire);
    double pos_sec = static_cast<double>(g_eng.pos_ms.load(std::memory_order_acquire)) / 1000.0;
    json_buf = g_insp.build_snapshot_json(include_tracker != 0, playing, paused, pos_sec);
    return json_buf.c_str();
}

const char *kog_dec_piano_roll_json(void) {
    static thread_local std::string json_buf;
    insp_touch_active();
    double pos_sec = static_cast<double>(g_eng.pos_ms.load(std::memory_order_acquire)) / 1000.0;
    json_buf = g_insp.build_piano_roll_json(pos_sec);
    return json_buf.c_str();
}

const char *kog_dec_mml_state_json(int32_t bars_per_line) {
    static thread_local std::string json_buf;
    insp_touch_active();
    bool playing = g_eng.playing.load(std::memory_order_acquire) &&
                   !g_eng.paused.load(std::memory_order_acquire);
    double pos_sec = static_cast<double>(g_eng.pos_ms.load(std::memory_order_acquire)) / 1000.0;
    json_buf = g_insp.build_mml_state_json(bars_per_line, playing, pos_sec);
    return json_buf.c_str();
}

const char *kog_dec_mml_bar_html(int32_t index, int32_t bars_per_line) {
    static thread_local std::string html_buf;
    insp_touch_active();
    html_buf = g_insp.build_mml_bar_html(index, bars_per_line);
    return html_buf.c_str();
}

const char *kog_dec_mml_export_text(void) {
    static thread_local std::string text_buf;
    insp_touch_active();
    text_buf = g_insp.build_mml_export_text(0);
    return text_buf.c_str();
}

size_t kog_dec_waveform_frame_len(uint32_t sample_rate) {
    return waveform_frame_len_impl(sample_rate);
}

void kog_dec_waveform_levels(const float *mono, size_t len, uint32_t sample_rate, double *out_6) {
    if (!out_6) return;
    std::vector<float> real, imag;
    waveform_levels_with_scratch(mono, len, sample_rate, real, imag, out_6);
}

void kog_dec_visualizer_spectrum(const float *mono_2048, uint32_t sample_rate, float *out_40) {
    visualizer_spectrum_impl(mono_2048, sample_rate, out_40);
}

/* ── Probe & Direct PCM RMS Verification ── */
// Each request owns a decoder independent of desktop playback.
void *kog_dec_open_wav(const char *path, uint64_t *length) {
    if (!path || !length) return nullptr;
    kog_dec_init();
    InspSuppressGuard guard;
    std::string error;
    auto decoder = open_any_decoder(path, 2, 180, 0, error);
    if (!decoder || !decoder->meta.sample_rate) return nullptr;
    auto frames = decoder->meta.total_frames;
    if (!frames) frames = uint64_t(decoder->meta.sample_rate) * 180;
    if (frames > (UINT32_MAX - 36) / 4) return nullptr;
    *length = 44 + frames * 4;
    return decoder.release();
}

static bool write_audio(int fd, const unsigned char *data, size_t length) {
    while (length) {
        auto written = ::write(fd, data, length);
        if (written <= 0) return false;
        length -= written;
        data += written;
    }
    return true;
}

static void stream_wav(DecoderBase &decoder, int fd, uint64_t length, uint64_t start, uint64_t end) {
    InspSuppressGuard guard;
    const uint32_t frames = (length - 44) / 4;
    const uint32_t rate = decoder.meta.sample_rate;
    unsigned char header[44] = "RIFF    WAVEfmt ";
    auto put = [&](int offset, uint32_t value) {
        for (int i = 0; i < 4; ++i) header[offset+i] = value >> (8*i);
    };
    put(4, 36 + frames * 4);
    put(16, 16);
    put(20, 1 | (2 << 16));
    put(24, rate);
    put(28, rate * 4);
    put(32, 4 | (16 << 16));
    std::memcpy(header + 36, "data", 4);
    put(40, frames * 4);
    if (start < 44) {
        if (!write_audio(fd, header + start, std::min<uint64_t>(44, end) - start)) return;
        start = 44;
    }
    if (start >= end) return;
    uint64_t frame = (start - 44) / 4;
    if (frame && !decoder.seek_frame(frame)) return;
    std::array<float, 8192> samples{};
    std::array<unsigned char, 16384> bytes{};
    while (start < end) {
        auto want = std::min<uint64_t>(4096, (end - 44 + 3) / 4 - frame);
        auto got = decoder.render_stereo(samples.data(), want);
        if (got < 0 || uint64_t(got) > want) return;
        if (!got) {
            // Some emulators stop on silence before their declared duration.
            bytes.fill(0);
            got = want;
        } else {
            for (int64_t i = 0; i < got * 2; ++i) {
                auto value = static_cast<uint16_t>(std::lrint(std::clamp(samples[i], -1.f, 1.f) * 32767));
                bytes[2*i] = value;
                bytes[2*i+1] = value >> 8;
            }
        }
        auto skip = (start - 44) % 4;
        auto count = std::min<uint64_t>(end - start, got * 4 - skip);
        if (!write_audio(fd, bytes.data() + skip, count)) return;
        start += count;
        frame += got;
    }
}

void kog_dec_send_wav(DecoderBase *decoder, int socket, uint64_t length, uint64_t start, uint64_t end) {
    std::unique_ptr<DecoderBase> owner(decoder);
    if (start >= end || end > length) return;
    int fd = ::dup(socket);
    if (fd < 0) return;
    std::thread([owner = std::move(owner), fd, length, start, end]() {
        stream_wav(*owner, fd, length, start, end);
        ::close(fd);
    }).detach();
}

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
    InspSuppressGuard suppress_insp;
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
    InspSuppressGuard suppress_insp;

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
