use std::fs;
use std::path::{Path, PathBuf};

fn plain_absolute(path: PathBuf) -> PathBuf {
    let text = path.to_string_lossy();
    let text = if let Some(rest) = text.strip_prefix(r"\\?\UNC\") {
        format!(r"\\{rest}")
    } else if let Some(rest) = text.strip_prefix(r"\\?\") {
        rest.to_owned()
    } else {
        text.into_owned()
    };
    PathBuf::from(text.replace('\\', "/"))
}

/// Watch a vendored library's sources without watching its git metadata.
///
/// Cargo watches a directory recursively, and every submodule carries a `.git`
/// file that a plain git operation (status, add, commit) rewrites. Watching the
/// submodule root therefore made every commit look like a source change and
/// rebuilt this crate - and everything downstream - for minutes. Watching the
/// entries instead, skipping `.git`, covers the same sources.
fn watch_native(relative: &str) {
    let root = std::path::Path::new(env!("CARGO_MANIFEST_DIR")).join(relative);
    let Ok(entries) = std::fs::read_dir(&root) else {
        // Missing submodule: the other checks report that properly.
        println!("cargo:rerun-if-changed={relative}");
        return;
    };
    for entry in entries.flatten() {
        if entry.file_name() == ".git" {
            continue;
        }
        println!("cargo:rerun-if-changed={}", entry.path().display());
    }
}

fn main() {
    println!("cargo:rerun-if-changed=build.rs");
    for path in ["inspection.h", "inspection_opl.h", "inspection_snes.h", "qsound_inspection.inc", "yam_inspection.inc", "usf_inspection.c", "libvgm-kog/inspection_devices.hpp", "libvgm-kog/inspection_registers.hpp"] {
        println!("cargo:rerun-if-changed=../../native/{path}");
    }
    println!("cargo:rerun-if-changed=../../native/embedded_stream.h");
    build_spessasynth_midi();
    build_mt32emu();
    build_game_music_emu();
    let ios = std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("ios");
    if ios {
        let native_libs = std::env::var("KOG_IOS_NATIVE_LIB_DIR")
            .expect("ios/native/build.sh supplies the embedded renderer archives");
        println!("cargo:rustc-link-search=native={native_libs}");
        for name in ["kog_syntrax_embedded", "kog_syntrax_core"] {
            println!("cargo:rustc-link-lib=static={name}");
        }
        link_psf2_archives(Path::new(&native_libs), true);
        link_twosf_archives(Path::new(&native_libs), true);
        for name in ["kog_sc55_embedded", "kog_sc55_core"] {
            println!("cargo:rustc-link-lib=static={name}");
        }
        link_sfm_archives(Path::new(&native_libs));
        link_snsf_archives(Path::new(&native_libs));
    } else {
        build_sfm_embedded();
        build_psf2_helper();
        build_twosf_helper();
        build_snsf_embedded();
        build_syntrax_helper();
        if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("android") {
            let native_libs = std::env::var("KOG_ANDROID_NATIVE_LIB_DIR")
                .expect("android/native/build.sh supplies the embedded SC-55 archives");
            println!("cargo:rustc-link-search=native={native_libs}");
            for name in ["kog_sc55_embedded", "kog_sc55_core"] {
                println!("cargo:rustc-link-lib=static={name}");
            }
        } else {
            build_sc55_embedded();
        }
    }
    let libvgm_output = build_libvgm();
    build_adlmidi();
    build_openmpt();
    build_hivelytracker();
    build_ayumi();
    build_sc68();
    build_libkss();
    build_vgmstream();
    build_adplug();
    build_libsidplayfp();
    let mgba_output = build_mgba();
    build_ncsf(&mgba_output);
    build_ffmpeg();
    // Last: it hides only the symbols that clash with the libraries above.
    build_furnace();

    cc::Build::new()
        .cpp(true)
        .std("c++17")
        .include("../../native/opl3w")
        .include("../../native/opl3w/synthlib_opl3w")
        .files([
            "../../native/opl3w/kog_opl3w.cpp",
            "../../native/opl3w/fmopl3lib/opl3.cpp",
            "../../native/opl3w/fmopl3lib/opl3class.cpp",
            "../../native/opl3w/synthlib_opl3w/opl3midi.cpp",
        ])
        .compile("kog_opl3w");

    // Emit this archive after kog_opl3w so static linkers see the dependency
    // after the C++ objects that reference it.
    cc::Build::new()
        .std("c11")
        .include("../../native/opl3w")
        .file("../../native/opl3w/resampler.c")
        .compile("kog_opl3w_resampler");

    cc::Build::new()
        .cpp(true)
        .std("c++17")
        .file("../../native/libvgm-kog/kog_libvgm.cpp")
        .include("../../native/libvgm-kog")
        .include("../../native/libvgm")
        .warnings(false)
        .compile("kog_libvgm");
    link_libvgm(&libvgm_output);
    link_android_compiler_rt();

    watch_native("../../native/opl3w");
}

fn link_android_compiler_rt() {
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("android") {
        return;
    }
    // Play!'s ARM JIT cache flush references __clear_cache. rustc links
    // cdylibs with -nodefaultlibs, so Clang's compiler-rt must be explicit.
    println!("cargo:rerun-if-env-changed=KOG_ANDROID_COMPILER_RT");
    let archive = PathBuf::from(
        std::env::var_os("KOG_ANDROID_COMPILER_RT")
            .expect("android/native/build.sh supplies the Android compiler runtime"),
    );
    if !archive.is_file() {
        panic!(
            "Android compiler runtime archive is missing: {}",
            archive.display()
        );
    }
    let name = archive
        .file_name()
        .and_then(|name| name.to_str())
        .and_then(|name| name.strip_prefix("lib"))
        .and_then(|name| name.strip_suffix(".a"))
        .expect("Android compiler runtime must be a lib*.a archive");
    println!(
        "cargo:rustc-link-search=native={}",
        archive
            .parent()
            .expect("compiler runtime has a directory")
            .display()
    );
    println!("cargo:rustc-link-lib=static={name}");
}

fn build_spessasynth_midi() {
    let source = Path::new("../../native/spessasynth-core/spessasynth_core");
    if !source.join("include/spessasynth/midi/midi.h").is_file() {
        panic!(
            "SpessaSynth Core C submodule is missing; run `git submodule update --init --recursive`"
        );
    }

    let mut config = cmake::Config::new(source);
    config
        .profile("Release")
        .define("SS_BUILD_SHARED", "OFF")
        .define("SS_BUILD_EXAMPLES", "OFF")
        .define("SS_ENABLE_SF3_VORBIS", "OFF")
        .define("SS_ENABLE_SF3_FLAC", "OFF")
        .define("CMAKE_INSTALL_LIBDIR", "lib");

    let mut bridge = cc::Build::new();
    bridge.std("c11").warnings(true).extra_warnings(true);

    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
        // The submodule generates spessasynth_exports.h only for shared MSVC
        // builds, but its public headers include it under _MSC_VER even in the
        // static build used here. Provide the empty-decoration stand-in that
        // non-MSVC platforms get from the headers themselves.
        let exports = PathBuf::from(std::env::var("OUT_DIR").expect("cargo OUT_DIR is set"))
            .join("spessasynth-exports");
        fs::create_dir_all(&exports).expect("create spessasynth exports directory");
        fs::write(
            exports.join("spessasynth_exports.h"),
            "#define SPESSASYNTH_EXPORTS\n#define SPESSASYNTH_NO_EXPORT\n",
        )
        .expect("write spessasynth_exports.h");
        let exports = exports.display().to_string();
        config.cflag(format!("/I{exports}"));
        bridge.include(exports);
    }

    let output = config.build();

    bridge
        .include(output.join("include"))
        .file("../../native/spessasynth_midi_bridge.c")
        .compile("kog_spessasynth_midi_bridge");

    println!("cargo:rustc-link-search=native={}/lib", output.display());
    println!("cargo:rustc-link-lib=static=spessasynth");
    pkg_config::Config::new()
        .cargo_metadata(true)
        .probe("zlib")
        .unwrap_or_else(|error| panic!("zlib is required for compressed XMF support: {error}"));
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
        println!("cargo:rustc-link-lib=m");
        if std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("android") {
            println!("cargo:rustc-link-lib=pthread");
        }
    }

    watch_native("../../native/spessasynth-core/spessasynth_core");
    println!("cargo:rerun-if-changed=../../native/spessasynth_midi_bridge.c");
    println!("cargo:rerun-if-changed=../../native/spessasynth_midi_bridge.h");
}

fn build_mt32emu() {
    let source = Path::new("../../native/munt/mt32emu");
    if !source.join("src/c_interface/c_interface.h").is_file() {
        panic!("Munt submodule is missing; run `git submodule update --init --recursive`");
    }

    let output = cmake::Config::new(source)
        .profile("Release")
        .define("libmt32emu_SHARED", "OFF")
        .define("libmt32emu_C_INTERFACE", "ON")
        .define("libmt32emu_CPP_INTERFACE", "ON")
        .define("libmt32emu_WITH_INTERNAL_RESAMPLER", "ON")
        .define("libmt32emu_BUILD_TESTING", "OFF")
        .define("BUILD_TESTING", "OFF")
        .define("CMAKE_INSTALL_LIBDIR", "lib")
        .build();

    cc::Build::new()
        .cpp(true)
        .std("c++17")
        .include(output.join("include/mt32emu"))
        .file("../../native/mt32emu_bridge.cpp")
        .warnings(true)
        .extra_warnings(true)
        .compile("kog_mt32emu_bridge");

    // Emit Munt after the bridge archive so one-pass static linkers see the
    // referenced C API before its definitions.
    println!("cargo:rustc-link-search=native={}/lib", output.display());
    println!("cargo:rustc-link-lib=static=mt32emu");

    watch_native("../../native/munt/mt32emu");
    println!("cargo:rerun-if-changed=../../native/mt32emu_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/mt32emu_bridge.h");
}

fn build_adlmidi() {
    let source = Path::new("../../native/libadlmidi");
    if !source.join("include/adlmidi.h").is_file() {
        panic!("libADLMIDI submodule is missing; run `git submodule update --init --recursive`");
    }

    let output = cmake::Config::new(source)
        .profile("Release")
        .define("libADLMIDI_STATIC", "ON")
        .define("libADLMIDI_SHARED", "OFF")
        .define("WITH_MIDI_SEQUENCER", "ON")
        .define("WITH_EMBEDDED_BANKS", "ON")
        .define("BUILD_NO_GREY_BANKS", "ON")
        .define("WITH_HQ_RESAMPLER", "OFF")
        .define("WITH_XMI_SUPPORT", "ON")
        .define("USE_DOSBOX_EMULATOR", "OFF")
        .define("USE_NUKED_EMULATOR", "ON")
        .define("USE_OPAL_EMULATOR", "OFF")
        .define("USE_JAVA_EMULATOR", "OFF")
        .define("USE_ESFMU_EMULATOR", "OFF")
        .define("USE_MAME_EMULATOR", "OFF")
        .define("USE_YMFM_EMULATOR", "OFF")
        .define("USE_NUKED_OPL2_LLE_EMULATOR", "OFF")
        .define("USE_NUKED_OPL3_LLE_EMULATOR", "OFF")
        .define("USE_HW_SERIAL", "OFF")
        .define("WITH_MIDIPLAY", "OFF")
        .define("WITH_ADLMIDI2", "OFF")
        .define("WITH_OLD_UTILS", "OFF")
        .define("WITH_MUS2MID", "OFF")
        .define("WITH_XMI2MID", "OFF")
        .define("WITH_MIDIDUMP", "OFF")
        .define("WITH_UNIT_TESTS", "OFF")
        .define("CMAKE_INSTALL_LIBDIR", "lib")
        .build();

    println!("cargo:rustc-link-search=native={}/lib", output.display());
    println!("cargo:rustc-link-lib=static=ADLMIDI");
    watch_native("../../native/libadlmidi");
}

fn build_ffmpeg() {
    let libraries = ["libavformat", "libavcodec", "libavutil", "libswresample"];
    let mut includes = Vec::new();
    for library in libraries {
        let metadata = pkg_config::Config::new()
            .cargo_metadata(true)
            .probe(library)
            .unwrap_or_else(|error| {
                panic!(
                    "FFmpeg development library {library} is required; install FFmpeg with pkg-config metadata: {error}"
                )
            });
        includes.extend(metadata.include_paths);
    }
    includes.sort();
    includes.dedup();

    let mut build = cc::Build::new();
    build
        .cpp(true)
        .std("c++17")
        .file("../../native/ffmpeg_bridge.cpp")
        .file("../../native/ffmpeg_encoder_bridge.cpp")
        .warnings(true)
        .extra_warnings(true);
    for include in includes {
        build.include(include);
    }
    build.compile("kog_ffmpeg");

    println!("cargo:rerun-if-changed=../../native/ffmpeg_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/ffmpeg_bridge.h");
    println!("cargo:rerun-if-changed=../../native/ffmpeg_encoder_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/ffmpeg_encoder_bridge.h");
}

/// Libgme's NSF player has no FDS RAM: an FDS image runs from RAM at $6000-$DFFF,
/// bank writes copy ROM pages into it, and it may load from $6000. Without it,
/// FDS rips like Dracula II play silence. (file, exact original, replacement)
const GME_FDS_PATCHES: &[(&str, &str, &str)] = &[
    ("Nsf_Emu.h", r#"	byte sram [0x2000];
"#, r#"	byte sram [0x2000];
	// FDS: $6000-$DFFF is RAM; bank writes copy ROM pages into it.
	byte fds_ram [0x8000];
	bool fds_mode;
	nes_addr_t fds_load_addr;
"#),
    ("Nsf_Emu.cpp", r#"	if ( load_addr < rom_begin || init_addr < rom_begin )
"#, r#"	// FDS images may load into RAM from $6000.
	bool const fds_low = (header_.chip_flags & fds_flag) && load_addr >= sram_addr && init_addr >= sram_addr;
	if ( !fds_low && (load_addr < rom_begin || init_addr < rom_begin) )
"#),
    ("Nsf_Emu.cpp", r#"	pal_only = (header_.speed_flags & 3) == 1;"#, r#"	fds_mode = (header_.chip_flags & fds_flag) != 0;
	fds_load_addr = load_addr;
	pal_only = (header_.speed_flags & 3) == 1;"#),
    ("Nsf_Emu.cpp", r#"	cpu::map_code( sram_addr, sizeof sram, sram );
	for ( int i = 0; i < bank_count; ++i )
		cpu_write( bank_select_addr + i, initial_banks [i] );"#, r#"	cpu::map_code( sram_addr, sizeof sram, sram );
	if ( fds_mode )
	{
		memset( fds_ram, 0, sizeof fds_ram );
		cpu::map_code( sram_addr, sizeof fds_ram, fds_ram );
		bool switched = false;
		for ( int i = 0; i < bank_count; ++i )
			switched |= header_.banks [i] != 0;
		if ( switched )
		{
			cpu_write( 0x5FF6, header_.banks [6] );
			cpu_write( 0x5FF7, header_.banks [7] );
			for ( int i = 0; i < bank_count; ++i )
				cpu_write( bank_select_addr + i, initial_banks [i] );
		}
		else
		{
			// Unswitched: the image sits at its load address, $6000 up.
			int const total = rom.size() / bank_size;
			int const first = (int) (fds_load_addr - sram_addr) / bank_size;
			for ( int slot = 0; slot < 10; ++slot )
			{
				int bank = slot - first;
				if ( bank < 0 || bank >= total )
				{
					if ( slot < 8 ) continue;
					bank = 0;
				}
				cpu_write( 0x5FF6 + slot, bank );
			}
		}
	}
	else
	for ( int i = 0; i < bank_count; ++i )
		cpu_write( bank_select_addr + i, initial_banks [i] );"#),
    ("nes_cpu_io.h", r#"#include "Nsf_Emu.h"
"#, r#"#include "Nsf_Emu.h"
#include <string.h>
"#),
    ("nes_cpu_io.h", r#"	result = *cpu::get_code( addr );
	if ( addr > 0x7FFF )
		goto exit;"#, r#"	result = *cpu::get_code( addr );
	if ( addr > 0x7FFF || (fds_mode && addr > 0x5FFF) )
		goto exit;"#),
    ("nes_cpu_io.h", r#"void Nsf_Emu::cpu_write( nes_addr_t addr, int data )
{
"#, r#"void Nsf_Emu::cpu_write( nes_addr_t addr, int data )
{
	if ( fds_mode )
	{
		unsigned ram = addr - sram_addr;
		if ( ram < sizeof fds_ram )
		{
			fds_ram [ram] = data;
			return;
		}
		unsigned slot = addr - 0x5FF6;
		if ( slot < 10 )
		{
			int32_t offset = rom.mask_addr( data * (int32_t) bank_size );
			if ( offset >= rom.size() )
				set_warning( "Invalid bank" );
			if ( slot < 8 )
				memcpy( fds_ram + slot * bank_size, rom.at_addr( offset ), bank_size );
			else
				cpu::map_code( (slot + 6) * bank_size, bank_size, rom.at_addr( offset ) );
			return;
		}
	}
"#),
];

fn build_game_music_emu() {
    let source = Path::new("../../native/game-music-emu");
    if !source.join("CMakeLists.txt").is_file() {
        panic!(
            "Game Music Emu submodule is missing; run `git submodule update --init --recursive`"
        );
    }

    let overlay = PathBuf::from(std::env::var_os("OUT_DIR").unwrap()).join("gme-inspection-source");
    native_overlay(source, &overlay, &|path, data| {
        let name = path.file_name().and_then(|name| name.to_str()).unwrap_or_default();
        let data = if GME_FDS_PATCHES.iter().any(|(file, _, _)| *file == name) {
            // A Windows checkout may have CRLF line endings; the patches
            // are written with LF.
            let mut text = String::from_utf8(data).unwrap().replace("\r\n", "\n");
            for (_, before, after) in GME_FDS_PATCHES.iter().filter(|(file, _, _)| *file == name) {
                assert_eq!(text.matches(before).count(), 1, "GME FDS overlay needs updating in {name}");
                text = text.replacen(before, after, 1);
            }
            text.into_bytes()
        } else {
            data
        };
        if path.extension().is_some_and(|ext| ext == "h") {
            let mut text = String::from_utf8(data).unwrap();
            text = text.replace("private:", "private: friend struct KogGmeInspector;")
                .replace("protected:", "protected: friend struct KogGmeInspector;");
            if path.file_name().is_some_and(|name| name == "Music_Emu.h") {
                text = text.replacen("public:", "public:\n    bool kog_inspecting = false;", 1);
            }
            text.into_bytes()
        } else if path.file_name().is_some_and(|name| name == "Classic_Emu.cpp") {
            let text = String::from_utf8(data).unwrap();
            assert!(text.contains("int msec = buf->length();"), "GME inspection timing overlay needs updating");
            text.replace("int msec = buf->length();", "int msec = kog_inspecting ? 5 : buf->length();").into_bytes()
        } else { data }
    });
    let output = cmake::Config::new(&overlay)
        .out_dir(PathBuf::from(std::env::var_os("OUT_DIR").unwrap()).join("gme-inspection-build"))
        .profile("Release")
        .define("BUILD_SHARED_LIBS", "OFF")
        .define("GME_BUILD_SHARED", "OFF")
        .define("GME_BUILD_STATIC", "ON")
        .define("GME_BUILD_FRAMEWORK", "OFF")
        .define("GME_BUILD_TESTING", "OFF")
        .define("GME_BUILD_EXAMPLES", "OFF")
        .define("GME_ZLIB", "OFF")
        .define("USE_GME_AY", "ON")
        .define("USE_GME_GBS", "ON")
        .define("USE_GME_GYM", "OFF")
        .define("USE_GME_HES", "ON")
        .define("USE_GME_KSS", "OFF")
        .define("USE_GME_NSF", "ON")
        .define("USE_GME_NSFE", "ON")
        .define("USE_GME_SAP", "ON")
        .define("USE_GME_SPC", "ON")
        .define("USE_GME_VGM", "OFF")
        .define("CMAKE_INSTALL_LIBDIR", "lib")
        .build();

    cc::Build::new().cpp(true).std("c++17").include(overlay.join("gme"))
        .define(if std::env::var("CARGO_CFG_TARGET_ENDIAN").as_deref() == Ok("big") { "BLARGG_BIG_ENDIAN" } else { "BLARGG_LITTLE_ENDIAN" }, "1")
        .include("../../native").file("../../native/gme_inspection.cpp")
        .warnings(false).compile("kog_gme_inspection");
    println!("cargo:rerun-if-changed=../../native/gme_inspection.cpp");
    println!("cargo:rerun-if-changed=../../native/inspection.h");
    // A previous build may leave an uninstrumented libgme in OUT_DIR/lib,
    // which appears earlier in the linker search path. Give this ABI its own
    // archive name so the inspector always links to the matching layout.
    let lib = output.join("lib");
    let (source_name, target_name) = if lib.join("gme.lib").exists() {
        ("gme.lib", "kog_gme.lib")
    } else { ("libgme.a", "libkog_gme.a") };
    std::fs::copy(lib.join(source_name), lib.join(target_name)).expect("copy inspection GME archive");
    println!("cargo:rustc-link-search=native={}", lib.display());
    println!("cargo:rustc-link-lib=static=kog_gme");
    watch_native("../../native/game-music-emu");
}

/// Apply small, version-checked inspection accessors outside pinned submodules.
/// Avoid changing unchanged files so native incremental builds stay incremental.
fn native_overlay(source: &Path, destination: &Path, transform: &dyn Fn(&Path, Vec<u8>) -> Vec<u8>) {
    fs::create_dir_all(destination).unwrap();
    for entry in fs::read_dir(source).unwrap().flatten() {
        if entry.file_name() == ".git" { continue; }
        let target = destination.join(entry.file_name());
        if entry.file_type().unwrap().is_dir() {
            native_overlay(&entry.path(), &target, transform);
        } else if entry.file_type().unwrap().is_file() {
            let bytes = transform(&entry.path(), fs::read(entry.path()).unwrap());
            if fs::read(&target).ok().as_deref() != Some(bytes.as_slice()) { fs::write(target, bytes).unwrap(); }
        }
    }
}

fn build_sfm_embedded() {
    let output = cmake::Config::new("../../native/sfm-embedded")
        .out_dir(PathBuf::from(std::env::var_os("OUT_DIR").unwrap()).join("sfm-embedded"))
        .profile("Release")
        .build();
    link_sfm_archives(&output.join("lib"));
    watch_native("../../native/sfm-embedded");
    watch_native("../../native/cog-gme-sfm");
}

fn link_sfm_archives(root: &Path) {
    println!("cargo:rustc-link-search=native={}", root.display());
    for name in ["kog_sfm_embedded", "kog_sfm_core"] {
        println!("cargo:rustc-link-lib=static={name}");
    }
}

fn build_libvgm() -> std::path::PathBuf {
    let source = Path::new("../../native/libvgm");
    if !source.join("CMakeLists.txt").is_file() {
        panic!("libvgm submodule is missing; run `git submodule update --init --recursive`");
    }

    let mut config = cmake::Config::new(source);
    config
        .profile("Release")
        .define("BUILD_LIBAUDIO", "OFF")
        .define("BUILD_LIBEMU", "ON")
        .define("BUILD_LIBPLAYER", "ON")
        .define("BUILD_TESTS", "OFF")
        .define("BUILD_PLAYER", "OFF")
        .define("BUILD_VGM2WAV", "OFF")
        .define("LIBRARY_TYPE", "STATIC")
        .define("LINK_STATIC_LIBS", "OFF")
        .define("UTIL_LOADERS", "ON")
        .define("UTIL_THREADING", "OFF")
        .define("UTIL_CHARSET_CONV", "ON")
        .define("USE_SANITIZERS", "OFF")
        .define("SNDEMU__ALL", "OFF")
        .define("CMAKE_INSTALL_LIBDIR", "lib");

    // Keep libvgm's broad chip coverage without linking its GPL-2.0-only
    // YMF278B implementation into Kog's GPL-3.0-or-later executable.
    for device in [
        "SNDEMU_SN76496_ALL",
        "SNDEMU_YM2413_ALL",
        "SNDEMU_YM2612_ALL",
        "SNDEMU_YM2151_ALL",
        "SNDEMU_SEGAPCM_ALL",
        "SNDEMU_RF5C68_ALL",
        "SNDEMU_YM2203_ALL",
        "SNDEMU_YM2608_ALL",
        "SNDEMU_YM2610_ALL",
        "SNDEMU_YM3812_ALL",
        "SNDEMU_YM3526_ALL",
        "SNDEMU_Y8950_ALL",
        "SNDEMU_YMF262_ALL",
        "SNDEMU_YMZ280B_ALL",
        "SNDEMU_YMF271_ALL",
        "SNDEMU_AY8910_ALL",
        "SNDEMU_32X_PWM_ALL",
        "SNDEMU_GAMEBOY_ALL",
        "SNDEMU_NESAPU_ALL",
        "SNDEMU_YMW258_ALL",
        "SNDEMU_UPD7759_ALL",
        "SNDEMU_MSM6258_ALL",
        "SNDEMU_MSM6295_ALL",
        "SNDEMU_K051649_ALL",
        "SNDEMU_K054539_ALL",
        "SNDEMU_C6280_ALL",
        "SNDEMU_C140_ALL",
        "SNDEMU_C219_ALL",
        "SNDEMU_K053260_ALL",
        "SNDEMU_POKEY_ALL",
        "SNDEMU_QSOUND_ALL",
        "SNDEMU_SCSP_ALL",
        "SNDEMU_WSWAN_ALL",
        "SNDEMU_VBOY_VSU_ALL",
        "SNDEMU_SAA1099_ALL",
        "SNDEMU_ES5503_ALL",
        "SNDEMU_ES5506_ALL",
        "SNDEMU_X1_010_ALL",
        "SNDEMU_C352_ALL",
        "SNDEMU_GA20_ALL",
        "SNDEMU_MIKEY_ALL",
        "SNDEMU_K007232_ALL",
        "SNDEMU_K005289_ALL",
        "SNDEMU_MSM5205_ALL",
        "SNDEMU_MSM5232_ALL",
        "SNDEMU_BSMT2000_ALL",
        "SNDEMU_ICS2115_ALL",
    ] {
        config.define(device, "ON");
    }

    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        // libvgm's bundled iconv import library is 32-bit. Use the native
        // Windows charset converter for both 32-bit and 64-bit builds.
        config
            .define("UTIL_CHARCNV_ICONV", "OFF")
            .define("UTIL_CHARCNV_WINAPI", "ON");
    }

    let output = config.build();

    watch_native("../../native/libvgm");
    watch_native("../../native/libvgm-kog");
    output
}

fn link_libvgm(output: &Path) {
    println!("cargo:rustc-link-search=native={}/lib", output.display());
    let target = std::env::var("TARGET").unwrap_or_default();
    let msvc_suffix = if target.contains("msvc") {
        match std::env::var("CARGO_CFG_TARGET_POINTER_WIDTH").as_deref() {
            Ok("64") => "_Win64",
            Ok("32") => "_Win32",
            value => panic!("unsupported MSVC pointer width for libvgm: {value:?}"),
        }
    } else {
        ""
    };
    for library in ["vgm-player", "vgm-emu", "vgm-utils"] {
        println!("cargo:rustc-link-lib=static={library}{msvc_suffix}");
    }

    if !target.contains("windows") {
        // zlib is already discovered through pkg-config for SpessaSynth and
        // the PSF decoders. Its MSVC archive is named z.lib, not zlib.lib.
        println!("cargo:rustc-link-lib=z");
        println!("cargo:rustc-link-lib=m");
    }
    if target.contains("apple") {
        println!("cargo:rustc-link-lib=iconv");
    }
}

fn build_openmpt() {
    let source = Path::new("../../native/openmpt");
    if !source.join("libopenmpt/libopenmpt.h").is_file() {
        panic!("OpenMPT submodule is missing; run `git submodule update --init --recursive`");
    }

    // Keep the upstream submodule pristine. A private header accessor and a
    // small C bridge are compiled in an overlay, against the exact pinned core.
    let overlay = PathBuf::from(std::env::var_os("OUT_DIR").unwrap()).join("openmpt-inspection/libopenmpt");
    fs::create_dir_all(&overlay).expect("create OpenMPT inspection overlay");
    for entry in fs::read_dir(source.join("libopenmpt")).unwrap().flatten() {
        if entry.file_type().unwrap().is_file() {
            fs::copy(entry.path(), overlay.join(entry.file_name())).unwrap();
        }
    }
    let header_path = overlay.join("libopenmpt_impl.hpp");
    let header = fs::read_to_string(&header_path).unwrap();
    let anchor = "\tvoid PushToCSoundFileLog( const std::string & text ) const;";
    assert_eq!(header.matches(anchor).count(), 1, "OpenMPT inspection accessor needs updating for this pin");
    fs::write(header_path, header.replace(anchor, &format!("\tOpenMPT::CSoundFile & kog_sound_file() {{ return *m_sndFile; }}\n{anchor}"))).unwrap();
    let c_path = overlay.join("libopenmpt_c.cpp");
    let mut c_source = fs::read_to_string(&c_path).unwrap();
    c_source.push_str(&fs::read_to_string("../../native/openmpt_inspection.inc").unwrap());
    fs::write(c_path, c_source).unwrap();
    println!("cargo:rerun-if-changed=../../native/openmpt_inspection.inc");

    let mut sources = Vec::new();
    for directory in [
        "common",
        "soundlib",
        "soundlib/plugins",
        "soundlib/plugins/dmo",
        "sounddsp",
        "libopenmpt",
    ] {
        sources.extend(cpp_files(&if directory == "libopenmpt" { overlay.clone() } else { source.join(directory) }));
    }
    sources.sort();

    cc::Build::new()
        .cpp(true)
        .std("c++17")
        .include(overlay.parent().unwrap())
        .include(source)
        .include(source.join("src"))
        .include(source.join("common"))
        .include(source.join("include"))
        .define("LIBOPENMPT_BUILD", None)
        .define("MPT_WITH_MINIZ", None)
        .define("MPT_WITH_MINIMP3", None)
        .define("MPT_WITH_STBVORBIS", None)
        .define("mp3dec_init", "kog_openmpt_mp3dec_init")
        .define("mp3dec_decode_frame", "kog_openmpt_mp3dec_decode_frame")
        .files(sources)
        .warnings(false)
        .compile("kog_openmpt");

    for (name, file, include) in [
        (
            "kog_openmpt_miniz",
            "include/miniz/miniz.c",
            "include/miniz",
        ),
        (
            "kog_openmpt_minimp3",
            "include/minimp3/minimp3.c",
            "include/minimp3",
        ),
        (
            "kog_openmpt_stb_vorbis",
            "include/stb_vorbis/stb_vorbis.c",
            "include/stb_vorbis",
        ),
    ] {
        cc::Build::new()
            .std("c11")
            .include(source.join(include))
            .file(source.join(file))
            .define("mp3dec_init", "kog_openmpt_mp3dec_init")
            .define("mp3dec_decode_frame", "kog_openmpt_mp3dec_decode_frame")
            .warnings(false)
            .compile(name);
    }

    watch_native("../../native/openmpt");
}

fn cpp_files(directory: &Path) -> Vec<PathBuf> {
    fs::read_dir(directory)
        .unwrap_or_else(|error| panic!("reading {}: {error}", directory.display()))
        .filter_map(Result::ok)
        .map(|entry| entry.path())
        .filter(|path| path.extension().is_some_and(|extension| extension == "cpp"))
        .collect()
}

fn build_ayumi() {
    let source = Path::new("../../native/ayumi");
    if !source.join("ayumi.c").is_file() {
        panic!("ayumi submodule is missing; run `git submodule update --init --recursive`");
    }
    cc::Build::new()
        .std("c11")
        .include("../../native")
        .files([source.join("ayumi.c"), PathBuf::from("../../native/ym_bridge.c")])
        .warnings(false)
        .compile("kog_ayumi");
    watch_native("../../native/ayumi");
    println!("cargo:rerun-if-changed=../../native/ym_bridge.c");
}

fn build_libkss() {
    let root = Path::new("../../native/libkss");
    if !root.join("src/kssplay.c").is_file() {
        panic!("vendored libkss sources are missing from native/libkss");
    }
    let modules = ["emu2149", "emu2212", "emu2413", "emu76489", "emu8950", "kmz80"];
    let mut build = cc::Build::new();
    // The sources rely on unprototyped `void (*)()` callbacks, which C23
    // (newer compilers' default) rejects.
    build.std("gnu11").define("EXCLUDE_DRIVER_ALL", None).include("../../native").include(root.join("src")).include(root.join("modules"));
    // Other vendored libraries link their own emu2413 and friends; rename
    // every libkss symbol so the copies cannot collide.
    let prefix = Path::new(&std::env::var("CARGO_MANIFEST_DIR").expect("cargo sets CARGO_MANIFEST_DIR"))
        .join("../../native/libkss_prefix.h");
    build.flag("-include").flag(prefix.to_str().expect("UTF-8 source path"));
    for directory in ["src", "src/kss", "src/vm", "src/filters", "src/rconv"] {
        for entry in std::fs::read_dir(root.join(directory)).expect("reading libkss sources") {
            let path = entry.expect("libkss source entry").path();
            if path.extension().is_some_and(|extension| extension == "c") {
                build.file(path);
            }
        }
    }
    for module in modules {
        build.include(root.join("modules").join(module));
        for entry in std::fs::read_dir(root.join("modules").join(module)).expect("reading libkss modules") {
            let path = entry.expect("libkss module entry").path();
            if path.extension().is_some_and(|extension| extension == "c") {
                build.file(path);
            }
        }
    }
    build.file("../../native/libkss_bridge.c").warnings(false).compile("kog_libkss");
    watch_native("../../native/libkss");
    println!("cargo:rerun-if-changed=../../native/libkss_bridge.c");
    println!("cargo:rerun-if-changed=../../native/libkss_prefix.h");
}

fn build_sc68() {
    let root = Path::new("../../native/sc68");
    if !root.join("libsc68/sc68/sc68.h").is_file() {
        panic!("vendored sc68 sources are missing from native/sc68");
    }
    let mut files = Vec::new();
    let file68 = [
        "error68", "file68", "gzip68", "ice68", "init68", "vfs68", "vfs68_ao", "vfs68_curl", "vfs68_fd",
        "vfs68_file", "vfs68_mem", "vfs68_null", "vfs68_z", "msg68", "option68", "registry68", "rsc68",
        "string68", "timedb68", "uri68", "replay68", "endian68",
    ];
    files.extend(file68.iter().map(|name| root.join(format!("file68/src/{name}.c"))));
    files.extend(["api68", "conf68", "libsc68", "mixer68"].iter().map(|name| root.join(format!("libsc68/src/{name}.c"))));
    let io68 = [
        "io68", "mfp_io", "mfpemul", "mw_io", "mwemul", "paula_io", "paulaemul", "shifter_io", "ym_envel",
        "ym_blep", "ym_dump", "ym_io", "ym_puls", "ymemul",
    ];
    files.extend(io68.iter().map(|name| root.join(format!("libsc68/io68/{name}.c"))));
    files.extend(["dial68", "dial_conf", "dial_tsel", "dial_finf"].iter().map(|name| root.join(format!("libsc68/dial68/{name}.c"))));
    files.extend(["unice68_unpack", "unice68_pack", "unice68_version"].iter().map(|name| root.join(format!("unice68/{name}.c"))));
    let emu68 = ["emu68", "error68", "getea68", "inst68", "ioplug68", "mem68", "table68"];
    files.extend(emu68.iter().map(|name| root.join(format!("libsc68/emu68/{name}.c"))));
    files.extend("0123456789ABCDEF".chars().map(|line| root.join(format!("libsc68/emu68/line{line}_68.c"))));
    files.push(PathBuf::from("../../native/sc68-kog/sc68_bridge.c"));
    cc::Build::new()
        .std("gnu99")
        .define("HAVE_CONFIG_H", None)
        // sc68's asserts are debug traps for hardware it doesn't emulate (an
        // MFP timer in event-count or pulse-width mode), and the code after
        // each one already carries on. Left in, one such tune aborts the
        // whole process, as upstream's release builds never do.
        .define("NDEBUG", None)
        .include("../../native/sc68-kog")
        .include(root)
        .include(root.join("file68"))
        .include(root.join("file68/sc68"))
        .include(root.join("libsc68"))
        .include(root.join("libsc68/sc68"))
        .include(root.join("libsc68/emu68"))
        .include(root.join("libsc68/io68"))
        .include(root.join("unice68"))
        .include(root.join("libc68"))
        .files(files)
        .warnings(false)
        .compile("kog_sc68");
    watch_native("../../native/sc68");
    watch_native("../../native/sc68-kog");
}

fn build_hivelytracker() {
    let source = Path::new("../../native/hivelytracker/Replayer_Windows");
    if !source.join("hvl_replay.h").is_file() {
        panic!("HivelyTracker submodule is missing; run `git submodule update --init --recursive`");
    }

    cc::Build::new()
        .std("c11")
        .include(source)
        .include("../../native")
        .flag_if_supported("-fcommon")
        .files([
            source.join("hvl_replay.c"),
            source.join("hvl_tables.c"),
            PathBuf::from("../../native/hively_bridge.c"),
        ])
        .warnings(false)
        .compile("kog_hivelytracker");

    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("windows") {
        println!("cargo:rustc-link-lib=m");
    }
    watch_native("../../native/hivelytracker/Replayer_Windows");
    println!("cargo:rerun-if-changed=../../native/hively_bridge.c");
    println!("cargo:rerun-if-changed=../../native/hively_bridge.h");
}

fn build_vgmstream() {
    let source = Path::new("../../native/vgmstream");
    if !source.join("CMakeLists.txt").is_file() {
        panic!("vgmstream submodule is missing; run `git submodule update --init --recursive`");
    }

    let target = std::env::var("TARGET").unwrap_or_default();
    let mut includes = Vec::new();
    for library in ["libavformat", "libavcodec", "libavutil", "libswresample"] {
        let metadata = pkg_config::Config::new()
            .cargo_metadata(false)
            .probe(library)
            .expect("vgmstream uses Kog's existing FFmpeg libraries");
        includes.extend(metadata.include_paths);
    }
    includes.sort();
    includes.dedup();
    let include_paths = includes
        .iter()
        .map(|path| plain_absolute(path.clone()).to_string_lossy().into_owned())
        .collect::<Vec<_>>()
        .join(";");
    let output = cmake::Config::new("../../native/vgmstream-kog")
        .profile("Release")
        .define("KOG_FFMPEG_INCLUDE_DIRS", include_paths)
        .define("CMAKE_INSTALL_LIBDIR", "lib")
        .build();

    cc::Build::new()
        .std("c11")
        .include(source.join("src"))
        .file("../../native/vgmstream_bridge.c")
        .warnings(false)
        .compile("kog_vgmstream_bridge");

    println!("cargo:rustc-link-search=native={}/lib", output.display());
    for name in [
        "kog_vgmstream",
        "mpg123",
        "vorbisfile",
        "vorbis",
        "ogg",
        "kog_atrac9",
        "kog_speex",
        "kog_celt0061",
        "kog_celt0110",
    ] {
        println!("cargo:rustc-link-lib=static={name}");
    }
    for name in [
        "vgmstream-kog",
        "mpg123",
        "ogg",
        "vorbis",
        "libatrac9",
        "speex",
        "celt-0061",
        "celt-0110",
    ] {
        watch_native(&format!("../../native/{name}"));
    }
    if !target.contains("windows") {
        println!("cargo:rustc-link-lib=m");
    }

    watch_native("../../native/vgmstream");
    println!("cargo:rerun-if-changed=../../native/vgmstream_bridge.c");
    println!("cargo:rerun-if-changed=../../native/vgmstream_bridge.h");
}

fn build_adplug() {
    let adplug = Path::new("../../native/adplug");
    let binio = Path::new("../../native/libbinio");
    if !adplug.join("src/adplug.h").is_file() || !binio.join("src/binio.h.in").is_file() {
        panic!("AdPlug submodules are missing; run `git submodule update --init --recursive`");
    }

    let generated = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("kog-libbinio");
    fs::create_dir_all(&generated).expect("create libbinio generated-header directory");
    let binio_header = fs::read_to_string(binio.join("src/binio.h.in"))
        .expect("read libbinio header template")
        .replace("@ENABLE_STRING@", "1")
        .replace("@ENABLE_IOSTREAM@", "1")
        .replace("@ISO_STDLIB@", "1")
        .replace("@WITH_MATH@", "1")
        .replace("@TYPE_INT@", "long long")
        .replace("@TYPE_FLOAT@", "long double");
    fs::write(generated.join("binio.h"), binio_header).expect("write configured libbinio header");
    let adplug_version = fs::read_to_string(adplug.join("src/version.h.in"))
        .expect("read AdPlug version-header template")
        .replace("@VERSION@", "2.3.4-beta");
    fs::write(generated.join("version.h"), adplug_version)
        .expect("write configured AdPlug version header");

    let mut adplug_cpp = cpp_files(&adplug.join("src"));
    adplug_cpp.push(PathBuf::from("../../native/adplug_bridge.cpp"));
    adplug_cpp.sort();

    let target = std::env::var("TARGET").unwrap_or_default();
    let mut adplug_build = cc::Build::new();
    adplug_build
        .cpp(true)
        .std("c++17")
        .include(adplug.join("src"))
        .include(binio.join("src"))
        .include(&generated)
        .files(adplug_cpp)
        .warnings(false);
    if target.contains("windows") {
        adplug_build
            .define("WIN32", None)
            .define("stricmp", "_stricmp");
    } else {
        adplug_build
            .define("stricmp", "strcasecmp")
            .flag("-include")
            .flag("strings.h");
    }
    define_adplug_opl_symbols(&mut adplug_build);
    adplug_build.compile("kog_adplug");

    let mut adplug_c = cc::Build::new();
    adplug_c
        .std("c11")
        .include(adplug.join("src"))
        .files([
            adplug.join("src/adlibemu.c"),
            adplug.join("src/debug.c"),
            adplug.join("src/fmopl.c"),
            adplug.join("src/nukedopl.c"),
        ])
        .warnings(false);
    if target.contains("windows") {
        adplug_c.define("WIN32", None);
    }
    define_adplug_opl_symbols(&mut adplug_c);
    adplug_c.compile("kog_adplug_c");

    cc::Build::new()
        .cpp(true)
        .std("c++17")
        .include(binio.join("src"))
        .include(&generated)
        .files([
            binio.join("src/binio.cpp"),
            binio.join("src/binfile.cpp"),
            binio.join("src/binwrap.cpp"),
            binio.join("src/binstr.cpp"),
        ])
        .warnings(false)
        .compile("kog_libbinio");

    watch_native("../../native/adplug");
    watch_native("../../native/libbinio");
    println!("cargo:rerun-if-changed=../../native/adplug_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/adplug_bridge.h");
}

fn define_adplug_opl_symbols(build: &mut cc::Build) {
    for (symbol, namespaced) in [
        ("OPL3_Generate", "kog_adplug_OPL3_Generate"),
        (
            "OPL3_GenerateResampled",
            "kog_adplug_OPL3_GenerateResampled",
        ),
        ("OPL3_Reset", "kog_adplug_OPL3_Reset"),
        ("OPL3_WriteReg", "kog_adplug_OPL3_WriteReg"),
        ("OPL3_WriteRegBuffered", "kog_adplug_OPL3_WriteRegBuffered"),
        ("OPL3_GenerateStream", "kog_adplug_OPL3_GenerateStream"),
    ] {
        build.define(symbol, namespaced);
    }
}

fn build_libsidplayfp() {
    let source = Path::new("../../native/libsidplayfp");
    if !source.join("src/sidplayfp/sidplayfp.h").is_file() {
        panic!("libsidplayfp submodule is missing; run `git submodule update --init --recursive`");
    }

    let generated = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("kog-libsidplayfp");
    let generated_api = generated.join("sidplayfp");
    let generated_residfp = generated.join("residfp");
    fs::create_dir_all(&generated_api).expect("create libsidplayfp generated API directory");
    fs::create_dir_all(&generated_residfp).expect("create reSIDfp generated-header directory");

    let sid_version = fs::read_to_string(source.join("src/sidplayfp/sidversion.h.in"))
        .expect("read libsidplayfp version-header template")
        .replace("@LIB_MAJOR@", "2")
        .replace("@LIB_MINOR@", "4")
        // The pinned development suffix is `0a`; this numeric macro is not
        // consumed by the library, while PACKAGE_VERSION carries the exact
        // printable version below.
        .replace("@LIB_LEVEL@", "0");
    fs::write(generated_api.join("sidversion.h"), sid_version)
        .expect("write configured libsidplayfp version header");

    let have_builtin_expect = if std::env::var("TARGET").unwrap_or_default().contains("msvc") {
        "0"
    } else {
        "1"
    };
    let residfp_defs =
        fs::read_to_string(source.join("src/builders/residfp-builder/residfp/siddefs-fp.h.in"))
            .expect("read reSIDfp configuration-header template")
            .replace("@RESID_BRANCH_HINTS@", "1")
            .replace("@HAVE_BUILTIN_EXPECT@", have_builtin_expect)
            .replace("@PACKAGE_VERSION@", "2.4.0a")
            .replace("@RESID_INLINING@", "1")
            .replace("@RESID_INLINE@", "inline");
    fs::write(generated_residfp.join("siddefs-fp.h"), residfp_defs)
        .expect("write configured reSIDfp header");

    let main_sources = [
        "src/EventScheduler.cpp",
        "src/player.cpp",
        "src/psiddrv.cpp",
        "src/mixer.cpp",
        "src/reloc65.cpp",
        "src/sidemu.cpp",
        "src/c64/c64.cpp",
        "src/c64/mmu.cpp",
        "src/c64/VIC_II/mos656x.cpp",
        "src/c64/CPU/mos6510.cpp",
        "src/c64/CPU/mos6510debug.cpp",
        "src/c64/CIA/interrupt.cpp",
        "src/c64/CIA/mos652x.cpp",
        "src/c64/CIA/SerialPort.cpp",
        "src/c64/CIA/timer.cpp",
        "src/c64/CIA/tod.cpp",
        "src/sidplayfp/sidplayfp.cpp",
        "src/sidplayfp/sidbuilder.cpp",
        "src/sidplayfp/SidConfig.cpp",
        "src/sidplayfp/SidInfo.cpp",
        "src/sidplayfp/SidTune.cpp",
        "src/sidplayfp/SidTuneInfo.cpp",
        "src/sidtune/MUS.cpp",
        "src/sidtune/p00.cpp",
        "src/sidtune/prg.cpp",
        "src/sidtune/PSID.cpp",
        "src/sidtune/SidTuneBase.cpp",
        "src/sidtune/SidTuneTools.cpp",
        "src/utils/iniParser.cpp",
        "src/utils/md5Factory.cpp",
        "src/utils/SidDatabase.cpp",
        "src/utils/MD5/MD5.cpp",
        "src/builders/residfp-builder/residfp-builder.cpp",
        "src/builders/residfp-builder/residfp-emu.cpp",
        "src/builders/residfp-builder/residfp/Dac.cpp",
        "src/builders/residfp-builder/residfp/EnvelopeGenerator.cpp",
        "src/builders/residfp-builder/residfp/ExternalFilter.cpp",
        "src/builders/residfp-builder/residfp/Filter.cpp",
        "src/builders/residfp-builder/residfp/Filter6581.cpp",
        "src/builders/residfp-builder/residfp/Filter8580.cpp",
        "src/builders/residfp-builder/residfp/FilterModelConfig6581.cpp",
        "src/builders/residfp-builder/residfp/FilterModelConfig8580.cpp",
        "src/builders/residfp-builder/residfp/Integrator6581.cpp",
        "src/builders/residfp-builder/residfp/Integrator8580.cpp",
        "src/builders/residfp-builder/residfp/OpAmp.cpp",
        "src/builders/residfp-builder/residfp/SID.cpp",
        "src/builders/residfp-builder/residfp/Spline.cpp",
        "src/builders/residfp-builder/residfp/WaveformCalculator.cpp",
        "src/builders/residfp-builder/residfp/WaveformGenerator.cpp",
        "src/builders/residfp-builder/residfp/resample/SincResampler.cpp",
        "src/builders/residfp-builder/residfp/version.cc",
    ];

    let mut build = cc::Build::new();
    build
        .cpp(true)
        .std("c++17")
        .include(&generated)
        .include(&generated_residfp)
        .include(source.join("src"))
        .include(source.join("src/sidtune"))
        .include("../../native/libsidplayfp-generated/sidtune")
        .include(source.join("src/builders/residfp-builder"))
        .include(source.join("src/builders/residfp-builder/residfp"))
        .define("HAVE_CXX11", None)
        .define("HAVE_CXX14", None)
        .define("PACKAGE_NAME", "\"libsidplayfp\"")
        .define("PACKAGE_VERSION", "\"2.4.0a\"")
        .define("PACKAGE_URL", "\"https://github.com/kode54/libsidplayfp\"")
        .define("VERSION", "\"2.4.0a\"")
        .files(main_sources.iter().map(|path| source.join(path)))
        .file("../../native/sid_bridge.cpp")
        .warnings(false)
        .compile("kog_libsidplayfp");

    watch_native("../../native/libsidplayfp");
    watch_native("../../native/libsidplayfp-generated");
    println!("cargo:rerun-if-changed=../../native/sid_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/sid_bridge.h");
}

fn build_mgba() -> PathBuf {
    let source = Path::new("../../native/mgba");
    if !source.join("CMakeLists.txt").is_file() {
        panic!("mGBA submodule is missing; run `git submodule update --init --recursive`");
    }

    let output_directory =
        PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR")).join("mgba");
    let mut config = cmake::Config::new(source);
    config
        .out_dir(output_directory)
        .profile("Release")
        .define("BUILD_STATIC", "ON")
        .define("BUILD_SHARED", "OFF")
        .define("DISABLE_FRONTENDS", "ON")
        .define("DISABLE_DEPS", "ON")
        // Kog links only the core; upstream's Windows path demands an epoxy
        // acknowledgement unless the library-only build is selected.
        .define("LIBMGBA_ONLY", "ON")
        .define("M_CORE_GBA", "ON")
        .define("M_CORE_GB", "OFF")
        .define("ENABLE_DEBUGGERS", "OFF")
        .define("ENABLE_GDB_STUB", "OFF")
        .define("ENABLE_SCRIPTING", "OFF")
        .define("BUILD_QT", "OFF")
        .define("BUILD_SDL", "OFF")
        .define("BUILD_GL", "OFF")
        .define("BUILD_GLES2", "OFF")
        .define("BUILD_GLES3", "OFF")
        .define("BUILD_TEST", "OFF")
        .define("BUILD_SUITE", "OFF")
        .define("BUILD_CINEMA", "OFF")
        .define("BUILD_HEADLESS", "OFF")
        .define("BUILD_EXAMPLE", "OFF")
        .define("BUILD_PYTHON", "OFF")
        .define("BUILD_LIBRETRO", "OFF")
        .define("BUILD_LTO", "OFF")
        .define("USE_FFMPEG", "OFF")
        .define("USE_ZLIB", "OFF")
        .define("USE_MINIZIP", "OFF")
        .define("USE_PNG", "OFF")
        .define("USE_LIBZIP", "OFF")
        .define("USE_SQLITE3", "OFF")
        .define("USE_ELF", "OFF")
        .define("USE_LUA", "OFF")
        .define("USE_JSON_C", "OFF")
        .define("USE_FREETYPE", "OFF")
        .define("USE_LZMA", "OFF")
        .define("USE_DISCORD_RPC", "OFF")
        // mGBA replaces CMAKE_INSTALL_LIBDIR with "." on native Windows.
        // Set its project-specific destination so Cargo can find mgba.lib in
        // the same installed lib directory used on Unix.
        .define("LIBDIR", "lib")
        .define("CMAKE_INSTALL_LIBDIR", "lib");
    // mGBA's utility CRC function otherwise collides with zlib's public
    // crc32 symbol when both static archives are linked into Kog.
    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
        config.cflag("/Dcrc32=kog_mgba_crc32");
    } else {
        config.cflag("-Dcrc32=kog_mgba_crc32");
    }
    let output = config.build();

    watch_native("../../native/mgba");
    output
}

fn build_ncsf(mgba_output: &Path) {
    let player = Path::new("../../native/sseqplayer");
    let psflib = Path::new("../../native/psflib");
    let qsf_core = Path::new("../../native/highly-quixotic/Core");
    let sdsf_core = Path::new("../../native/highly-theoretical/Core");
    let usf_core = Path::new("../../native/lazyusf2");
    if !player.join("Player.h").is_file()
        || !psflib.join("psflib.h").is_file()
        || !qsf_core.join("qsound.h").is_file()
        || !sdsf_core.join("sega.h").is_file()
        || !usf_core.join("usf/usf.h").is_file()
    {
        panic!(
            "SSEQPlayer, psflib, Highly Quixotic, Highly Theoretical, or LazyUSF2 submodules are missing; run `git submodule update --init --recursive`"
        );
    }

    let zlib = pkg_config::Config::new()
        .cargo_metadata(true)
        .probe("zlib")
        .unwrap_or_else(|error| panic!("zlib is required for NCSF/psflib support: {error}"));

    let mut player_sources = cpp_files(player);
    player_sources.push(PathBuf::from("../../native/ncsf_bridge.cpp"));
    player_sources.push(PathBuf::from("../../native/qsf_bridge.cpp"));
    player_sources.push(PathBuf::from("../../native/sdsf_bridge.cpp"));
    player_sources.push(PathBuf::from("../../native/usf_bridge.cpp"));
    player_sources.sort();
    let mut player_build = cc::Build::new();
    player_build
        .cpp(true)
        .std("c++17")
        .include(player)
        .include(psflib)
        .include(qsf_core)
        .include(sdsf_core)
        .include(usf_core)
        .include(usf_core.join("usf"))
        .include(mgba_output.join("include"))
        // This structural feature is present in mGBA's target compile
        // definitions but omitted from its generated flags.h at this pin.
        .define("ENABLE_DIRECTORIES", None)
        .file("../../native/gsf_bridge.cpp")
        .files(player_sources)
        .warnings(false);
    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("gnu")
        || player_build.get_compiler().is_like_gnu()
    {
        // SSEQPlayer's pre-C++11 libstdc++ shims conflict with modern GNU
        // libstdc++, also when GCC builds for a Windows (MSVC) target.
        // libc++ and MSVC select their own standard implementation.
        player_build.define("_LIBCPP_VERSION", "1");
    }
    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
        // mGBA's headers pull in windows.h, whose min/max macros collide
        // with the std:: forms used across these bridges. Every TU here
        // also compiles without the macro on Linux, so this is safe.
        player_build.define("NOMINMAX", None);
    }
    player_build.compile("kog_sseqplayer");

    // Highly Quixotic is Cog's QSF engine. Generate two narrowly patched C
    // translation units: upstream's non-static C99 inline helpers otherwise
    // fail to link, and its original ROM access assumes trusted game data.
    // Keeping these changes in OUT_DIR leaves the pinned dependency pristine.
    let qsf_generated = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("highly-quixotic");
    fs::create_dir_all(&qsf_generated).expect("create Highly Quixotic generated directory");

    let qsound_source = fs::read_to_string(qsf_core.join("qsound.c"))
        .expect("read Highly Quixotic qsound.c")
        .replace("\r\n", "\n");
    let original_banked_maps = r#"static void recompute_banked_rom_areas(struct QSOUND_STATE *state) {
  set_memory_map_rom_area(
    state->map_op + 1,
    state->z80_rom      + state->bank_ofs,
    state->z80_rom_size - state->bank_ofs
  );
  set_memory_map_rom_area(
    state->map_read + 1,
    state->z80_rom      + state->bank_ofs,
    state->z80_rom_size - state->bank_ofs
  );
}"#;
    let bounded_banked_maps = r#"static void recompute_banked_rom_areas(struct QSOUND_STATE *state) {
  uint8 *bank_rom = safe_rom_area;
  sint32 bank_rom_size = 0;
  if(state->z80_rom != NULL && state->bank_ofs < state->z80_rom_size) {
    bank_rom = state->z80_rom + state->bank_ofs;
    bank_rom_size = (sint32)(state->z80_rom_size - state->bank_ofs);
  }
  set_memory_map_rom_area(state->map_op + 1, bank_rom, bank_rom_size);
  set_memory_map_rom_area(state->map_read + 1, bank_rom, bank_rom_size);
}"#;
    assert!(
        qsound_source.contains(original_banked_maps),
        "Highly Quixotic qsound.c changed; re-audit Kog's banked-ROM safety patch"
    );
    fs::write(
        qsf_generated.join("qsound.c"),
        qsound_source.replace(original_banked_maps, bounded_banked_maps),
    )
    .expect("write bounded Highly Quixotic qsound.c");

    let qsound_ctr_source = fs::read_to_string(qsf_core.join("qsound_ctr.c"))
        .expect("read Highly Quixotic qsound_ctr.c")
        .replace("\r\n", "\n");
    assert!(
        qsound_ctr_source.contains("#define INLINE __inline")
            && qsound_ctr_source.contains("#define INLINE inline"),
        "Highly Quixotic qsound_ctr.c changed; re-audit Kog's inline patch"
    );
    let original_sample_read =
        "\trom_addr = (bank << 16) | (address << 0);\n\t\n\tsample_data = chip->romData[rom_addr];";
    let bounded_sample_read = "\trom_addr = (bank << 16) | (address << 0);\n\tif (rom_addr >= chip->romSize)\n\t\treturn 0;\n\t\n\tsample_data = chip->romData[rom_addr];";
    assert!(
        qsound_ctr_source.contains(original_sample_read),
        "Highly Quixotic qsound_ctr.c changed; re-audit Kog's sample-ROM safety patch"
    );
    let original_rom_allocation = "\tchip->romData = (UINT8*)realloc(chip->romData, memsize);\n\tchip->romSize = memsize;\n\tchip->romMask = pow2_mask(memsize);\n\tmemset(chip->romData, 0xFF, memsize);";
    let checked_rom_allocation = "\tUINT8* newRomData = (UINT8*)realloc(chip->romData, memsize);\n\tif (!newRomData)\n\t{\n\t\tfree(chip->romData);\n\t\tchip->romData = NULL;\n\t\tchip->romSize = 0;\n\t\tchip->romMask = 0;\n\t\treturn;\n\t}\n\tchip->romData = newRomData;\n\tchip->romSize = memsize;\n\tchip->romMask = pow2_mask(memsize);\n\tmemset(chip->romData, 0xFF, memsize);";
    assert!(
        qsound_ctr_source.contains(original_rom_allocation),
        "Highly Quixotic qsound_ctr.c changed; re-audit Kog's sample-ROM allocation patch"
    );
    let original_rom_write_guard = "\tif (offset > chip->romSize)\n\t\treturn;";
    let checked_rom_write_guard = "\tif (!chip->romData || offset >= chip->romSize)\n\t\treturn;";
    assert!(
        qsound_ctr_source.contains(original_rom_write_guard),
        "Highly Quixotic qsound_ctr.c changed; re-audit Kog's sample-ROM write patch"
    );
    let qsound_ctr_source = qsound_ctr_source
        .replace("#define INLINE __inline", "#define INLINE static __inline")
        .replace("#define INLINE inline", "#define INLINE static inline")
        .replace(original_sample_read, bounded_sample_read)
        .replace(original_rom_allocation, checked_rom_allocation)
        .replace(original_rom_write_guard, checked_rom_write_guard);
    let qsound_ctr_source = format!(
        "{qsound_ctr_source}\n\nint kog_qsoundc_has_rom(void* info, UINT32 size)\n{{\n\tstruct qsound_chip* chip = (struct qsound_chip*)info;\n\treturn chip && chip->romData && chip->romSize == size;\n}}\n\nvoid kog_qsoundc_cleanup(void* info)\n{{\n\tstruct qsound_chip* chip = (struct qsound_chip*)info;\n\tif (!chip)\n\t\treturn;\n\tfree(chip->romData);\n\tchip->romData = NULL;\n\tchip->romSize = 0;\n\tchip->romMask = 0;\n}}\n"
    );
    let qsound_ctr_source = qsound_ctr_source + &fs::read_to_string("../../native/qsound_inspection.inc").unwrap();
    fs::write(qsf_generated.join("qsound_ctr.c"), qsound_ctr_source)
        .expect("write bounded Highly Quixotic qsound_ctr.c");

    let mut qsf_build = cc::Build::new();
    qsf_build
        .std("c11")
        .include(qsf_core)
        .include("../../native")
        .define("EMU_COMPILE", None)
        .define("HAVE_STDINT_H", None)
        .files([
            qsf_generated.join("qsound.c"),
            qsf_generated.join("qsound_ctr.c"),
            qsf_core.join("kabuki.c"),
            qsf_core.join("z80.c"),
        ])
        .warnings(false);
    match std::env::var("CARGO_CFG_TARGET_ENDIAN").as_deref() {
        Ok("big") => qsf_build.define("EMU_BIG_ENDIAN", None),
        _ => qsf_build.define("EMU_LITTLE_ENDIAN", None),
    };
    qsf_build.compile("kog_highly_quixotic");

    // Highly Theoretical is Cog's underlying SSF/DSF engine. Build its
    // GPLv2-or-later C68k path rather than the separately licensed optional
    // Musashi or Starscream cores. Two generated source patches preserve the
    // pinned submodule while fixing a pointer conversion and modern 64-bit
    // portability warnings already addressed by Cog's local copy.
    let sdsf_generated = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("highly-theoretical");
    fs::create_dir_all(&sdsf_generated).expect("create Highly Theoretical generated directory");

    let satsound_source = fs::read_to_string(sdsf_core.join("satsound.c"))
        .expect("read Highly Theoretical satsound.c")
        .replace("\r\n", "\n");
    let original_fetch = "C68k_Set_Fetch(SCPUSTATE, 0x00000, 0x7FFFF, RAMBYTEPTR);";
    assert_eq!(
        satsound_source.matches(original_fetch).count(),
        2,
        "Highly Theoretical satsound.c changed; re-audit Kog's C68k pointer patch"
    );
    fs::write(
        sdsf_generated.join("satsound.c"),
        satsound_source.replace(
            original_fetch,
            "C68k_Set_Fetch(SCPUSTATE, 0x00000, 0x7FFFF, (pointer)RAMBYTEPTR);",
        ),
    )
    .expect("write portable Highly Theoretical satsound.c");

    let yam_source = fs::read_to_string(sdsf_core.join("yam.c"))
        .expect("read Highly Theoretical yam.c")
        .replace("\r\n", "\n");
    let original_calling_convention =
        "#ifndef _WIN32\n#define __cdecl\n#define __fastcall __attribute__((regparm(3)))\n#endif";
    let portable_calling_convention = "#ifndef _WIN32\n#define __cdecl\n#ifdef __aarch64__\n#define __fastcall\n#else\n#define __fastcall __attribute__((regparm(3)))\n#endif\n#endif";
    assert!(
        yam_source.contains(original_calling_convention),
        "Highly Theoretical yam.c changed; re-audit Kog's calling-convention patch"
    );
    fs::write(
        sdsf_generated.join("yam.c"),
        yam_source.replace(original_calling_convention, portable_calling_convention)
            + &fs::read_to_string("../../native/yam_inspection.inc").unwrap(),
    )
    .expect("write portable Highly Theoretical yam.c");

    let mut sdsf_build = cc::Build::new();
    sdsf_build
        .std("c11")
        .include(sdsf_core)
        .include("../../native")
        .include(sdsf_core.join("c68k"))
        .define("EMU_COMPILE", None)
        .define("HAVE_STDINT_H", None)
        .define("C68K_NO_JUMP_TABLE", None)
        .files([
            sdsf_core.join("sega.c"),
            sdsf_core.join("dcsound.c"),
            sdsf_generated.join("satsound.c"),
            sdsf_generated.join("yam.c"),
            sdsf_core.join("arm.c"),
            sdsf_core.join("c68k/c68k.c"),
            sdsf_core.join("c68k/c68kexec.c"),
        ])
        .warnings(false);
    match std::env::var("CARGO_CFG_TARGET_ENDIAN").as_deref() {
        Ok("big") => sdsf_build.define("EMU_BIG_ENDIAN", None),
        _ => sdsf_build.define("EMU_LITTLE_ENDIAN", None),
    };
    sdsf_build.compile("kog_highly_theoretical");

    // LazyUSF2 is Cog's underlying USF engine. Its upstream CMake file is
    // hard-coded to x86-64, so select the maintained dynarec only where it is
    // supported and retain the cached interpreter on every other target.
    let mut usf_sources = vec![
        "ai/ai_controller.c",
        "api/callbacks.c",
        "debugger/dbg_decoder.c",
        "main/main.c",
        "main/rom.c",
        "main/savestates.c",
        "main/util.c",
        "memory/memory.c",
        "pi/cart_rom.c",
        "pi/pi_controller.c",
        "r4300/cached_interp.c",
        "r4300/cp0.c",
        "r4300/cp1.c",
        "r4300/exception.c",
        "r4300/interupt.c",
        "r4300/mi_controller.c",
        "r4300/pure_interp.c",
        "r4300/r4300.c",
        "r4300/r4300_core.c",
        "r4300/recomp.c",
        "r4300/reset.c",
        "r4300/tlb.c",
        "rdp/rdp_core.c",
        "ri/rdram.c",
        "ri/rdram_detection_hack.c",
        "ri/ri_controller.c",
        "rsp/rsp_core.c",
        "rsp_hle/alist.c",
        "rsp_hle/alist_audio.c",
        "rsp_hle/alist_naudio.c",
        "rsp_hle/alist_nead.c",
        "rsp_hle/audio.c",
        "rsp_hle/cicx105.c",
        "rsp_hle/hle.c",
        "rsp_hle/hvqm.c",
        "rsp_hle/jpeg.c",
        "rsp_hle/memory.c",
        "rsp_hle/mp3.c",
        "rsp_hle/musyx.c",
        "rsp_hle/plugin.c",
        "rsp_hle/re2.c",
        "rsp_lle/rsp.c",
        "si/cic.c",
        "si/game_controller.c",
        "si/n64_cic_nus_6105.c",
        "si/pif.c",
        "si/si_controller.c",
        "usf/barray.c",
        "usf/resampler.c",
        "usf/usf.c",
        "vi/vi_controller.c",
    ];
    let target_arch = std::env::var("CARGO_CFG_TARGET_ARCH").unwrap_or_default();
    let mut usf_build = cc::Build::new();
    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
        usf_build.std("c11");
        // cl does not predefine WIN32 (only _WIN32); lazyusf2's m64p API
        // headers select their MSVC declarations with it, and otherwise
        // emit GCC __attribute syntax that MSVC cannot parse.
        usf_build.define("WIN32", None);
        if std::env::var("CARGO_CFG_TARGET_POINTER_WIDTH").as_deref() == Ok("64") {
            // LazyUSF2 calls __control87_2, which the MSVC CRT does not
            // provide on 64-bit targets. Force-include Kog's compatible
            // _controlfp_s wrapper before LazyUSF2's fpu.h.
            usf_build
                .include("../../native")
                .flag("/FI../../native/lazyusf2_msvc_fenv.h");
        }
    } else {
        // Upstream's CMake build uses compiler extensions and relies on the
        // POSIX strdup declaration exposed by GNU/Clang's gnu11 mode.
        usf_build.std("gnu11");
    }
    usf_build.include(usf_core).warnings(false);
    // lazyusf2's interpreter tables include zlib.h; MSVC has no default
    // system include path for it.
    for include in &zlib.include_paths {
        usf_build.include(include);
    }
    let msvc = std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc");
    match target_arch.as_str() {
        // The x86 dynarecs are written in GNU inline assembly, which MSVC
        // cannot assemble; MSVC takes the portable interpreter instead.
        "x86_64" if !msvc => {
            usf_build
                .define("DYNAREC", None)
                .define("ARCH_MIN_SSE2", None);
            usf_sources.extend([
                "r4300/x86_64/assemble.c",
                "r4300/x86_64/gbc.c",
                "r4300/x86_64/gcop0.c",
                "r4300/x86_64/gcop1.c",
                "r4300/x86_64/gcop1_d.c",
                "r4300/x86_64/gcop1_l.c",
                "r4300/x86_64/gcop1_s.c",
                "r4300/x86_64/gcop1_w.c",
                "r4300/x86_64/gr4300.c",
                "r4300/x86_64/gregimm.c",
                "r4300/x86_64/gspecial.c",
                "r4300/x86_64/gtlb.c",
                "r4300/x86_64/regcache.c",
                "r4300/x86_64/rjump.c",
            ]);
        }
        "x86" if !msvc => {
            usf_build
                .define("DYNAREC", None)
                .define("ARCH_MIN_SSE2", None);
            usf_sources.extend([
                "r4300/x86/assemble.c",
                "r4300/x86/gbc.c",
                "r4300/x86/gcop0.c",
                "r4300/x86/gcop1.c",
                "r4300/x86/gcop1_d.c",
                "r4300/x86/gcop1_l.c",
                "r4300/x86/gcop1_s.c",
                "r4300/x86/gcop1_w.c",
                "r4300/x86/gr4300.c",
                "r4300/x86/gregimm.c",
                "r4300/x86/gspecial.c",
                "r4300/x86/gtlb.c",
                "r4300/x86/regcache.c",
                "r4300/x86/rjump.c",
            ]);
        }
        "aarch64" => {
            usf_build.define("ARCH_MIN_ARM_NEON", None);
            usf_sources.push("r4300/empty_dynarec.c");
        }
        _ => usf_sources.push("r4300/empty_dynarec.c"),
    }
    usf_build.files(usf_sources.iter().map(|source| usf_core.join(source)));
    usf_build.file("../../native/usf_inspection.c");
    usf_build.compile("kog_lazyusf2");

    // Emit psflib after the C++ archive so one-pass static linkers see the
    // parser dependency after the NCSF, GSF, and QSF bridge references.
    let mut psf_build = cc::Build::new();
    psf_build
        .std("c11")
        .include(psflib)
        .file(psflib.join("psflib.c"))
        .warnings(false);
    for include in &zlib.include_paths {
        psf_build.include(include);
    }
    psf_build.compile("kog_psflib");

    println!(
        "cargo:rustc-link-search=native={}/lib",
        mgba_output.display()
    );
    println!("cargo:rustc-link-lib=static=mgba");
    let target = std::env::var("TARGET").unwrap_or_default();
    if target.contains("windows") {
        println!("cargo:rustc-link-lib=ws2_32");
        println!("cargo:rustc-link-lib=shlwapi");
    } else {
        println!("cargo:rustc-link-lib=m");
        if !target.contains("android") {
            println!("cargo:rustc-link-lib=pthread");
        }
    }
    if target.contains("apple") {
        println!("cargo:rustc-link-lib=framework=Foundation");
    }

    watch_native("../../native/sseqplayer");
    watch_native("../../native/psflib");
    watch_native("../../native/highly-quixotic");
    watch_native("../../native/highly-theoretical");
    watch_native("../../native/lazyusf2");
    println!("cargo:rerun-if-changed=../../native/lazyusf2_msvc_fenv.h");
    println!("cargo:rerun-if-changed=../../native/ncsf_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/ncsf_bridge.h");
    println!("cargo:rerun-if-changed=../../native/gsf_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/gsf_bridge.h");
    println!("cargo:rerun-if-changed=../../native/qsf_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/qsf_bridge.h");
    println!("cargo:rerun-if-changed=../../native/sdsf_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/sdsf_bridge.h");
    println!("cargo:rerun-if-changed=../../native/usf_bridge.cpp");
    println!("cargo:rerun-if-changed=../../native/usf_bridge.h");
}

/// Furnace's engine (GPL-2.0-or-later) for FamiTracker, Furnace and DefleMask
/// modules. The pinned checkout is configured headless as its own top-level
/// project; `native/furnace-kog/kog_furnace.cmake` is injected after its
/// `project()` and turns the engine sources into the `kog_furnace` library.
fn build_furnace() {
    let source = Path::new("../../native/furnace");
    if !source.join("src/engine/engine.h").is_file() || !source.join("extern/fmt/CMakeLists.txt").is_file() {
        panic!("Furnace sources are missing; run `git submodule update --init --recursive`");
    }
    let source = plain_absolute(source.canonicalize().expect("canonicalize the Furnace source directory"));
    let bridge = plain_absolute(
        Path::new("../../native/furnace-kog/kog_furnace.cmake")
            .canonicalize()
            .expect("canonicalize the Furnace bridge"),
    );
    let mut config = cmake::Config::new(&source);
    // Furnace requires Cocoa on every Apple target, but only its GUI uses it
    // and iOS has none: satisfy the lookup with Foundation instead.
    // On Android Furnace builds its SDL app (IS_MOBILE, an SDL config
    // directory) unless it thinks it is in Termux; Kog wants the plain engine.
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("android") {
        config.define("TERMUX", "ON");
    }
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("ios") {
        config.define("COCOA", "-framework Foundation");
        // iOS makes executables app bundles by default, and Furnace's unused
        // tracker executable has no bundle install rule.
        config.define("CMAKE_MACOSX_BUNDLE", "OFF");
    }
    let output = config
        .out_dir(PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR")).join("furnace"))
        .profile("Release")
        .define("CMAKE_PROJECT_furnace_INCLUDE", &bridge)
        .define("BUILD_GUI", "OFF")
        .define("USE_SDL2", "OFF")
        .define("USE_SNDFILE", "OFF")
        .define("USE_RTMIDI", "OFF")
        .define("USE_BACKWARD", "OFF")
        .define("USE_FREETYPE", "OFF")
        .define("WITH_JACK", "OFF")
        .define("WITH_PORTAUDIO", "OFF")
        .define("WITH_LOCALE", "OFF")
        .define("WITH_INSTRUMENTS", "OFF")
        .define("WITH_WAVETABLES", "OFF")
        .define("WITH_RENDER_OPENGL", "OFF")
        .define("WITH_RENDER_OPENGL1", "OFF")
        .define("WITH_RENDER_SDL", "OFF")
        // Kog already links the system zlib; a second static copy would clash.
        .define("SYSTEM_ZLIB", "ON")
        .build_target("kog_furnace")
        .build();
    let build = output.join("build");
    if std::env::var("CARGO_CFG_TARGET_ENV").as_deref() == Ok("msvc") {
        // MSVC has no `ld -r` or objcopy to merge Furnace and hide its
        // clashing copies. Its linker only takes an object from a library to
        // resolve a symbol still missing, so a chip core another decoder
        // already brought in is simply not taken again; the executables link
        // with /FORCE:MULTIPLE (.cargo/config.toml) for the rare partial
        // overlap.
        for name in ["kog_furnace", "fmt", "fftw3"] {
            let library = find_file(&build, &format!("{name}.lib"))
                .unwrap_or_else(|| panic!("Furnace's build did not produce {name}.lib"));
            println!("cargo:rustc-link-search=native={}", library.parent().unwrap().display());
            println!("cargo:rustc-link-lib=static={name}");
        }
        println!("cargo:rustc-link-lib=z");
        // Furnace's Windows code finds its config folder through the shell.
        println!("cargo:rustc-link-lib=shell32");
        println!("cargo:rustc-link-lib=shlwapi");
        watch_native("../../native/furnace-kog");
        println!("cargo:rerun-if-changed=../../native/furnace/src");
        return;
    }
    // Furnace vendors chip cores and helpers (blip_buf, emu2413, Nuked-OPL3,
    // reSIDfp...) that other decoders link too. Merge it into one object, then
    // make Furnace's copies of anything clashing private to it. (Hiding
    // everything would also hide C++ COMDAT template copies, which the final
    // link must still merge.)
    let apple = std::env::var("CARGO_CFG_TARGET_VENDOR").as_deref() == Ok("apple");
    let archives = [
        build.join("libkog_furnace.a"),
        build.join("extern/fmt/libfmt.a"),
        build.join("extern/fftw/libfftw3.a"),
    ];
    let compiler = cc::Build::new().cpp(true).get_compiler();
    // Prefer the toolchain's own LLVM tools (the Android NDK ships them next
    // to clang); fall back to NM/OBJCOPY or the host's.
    // The cross toolchain's own LLVM tools first: a host shell's NM/OBJCOPY
    // (Nix sets them) cannot read Android objects.
    let tool = |name: &str, env: &str, fallback: &str| -> PathBuf {
        let beside = compiler.path().parent().map(|dir| dir.join(name));
        match beside {
            Some(path) if path.is_file() => path,
            _ => std::env::var(env).map(PathBuf::from).unwrap_or_else(|_| PathBuf::from(fallback)),
        }
    };
    let nm = tool("llvm-nm", "NM", "nm");
    let merge = |output: &Path, hidden: Option<&Path>| {
        let mut link = std::process::Command::new(compiler.path());
        link.args(compiler.args());
        link.args(["-r", "-nostdlib"]);
        if apple {
            // Apple's ld -r makes private externs local by default.
            link.arg("-Wl,-all_load");
            if let Some(list) = hidden {
                link.arg(format!("-Wl,-unexported_symbols_list,{}", list.display()));
            }
            link.args(&archives);
        } else {
            link.arg("-Wl,--whole-archive").args(&archives).arg("-Wl,--no-whole-archive");
        }
        link.arg("-o").arg(output).status().expect("run the linker to merge Furnace").success()
    };
    let strong = |path: &Path| -> std::collections::BTreeSet<String> {
        let output = std::process::Command::new(&nm)
            .args(["-g", "--defined-only"])
            .arg(path)
            .output()
            .expect("run nm");
        String::from_utf8_lossy(&output.stdout)
            .lines()
            .filter_map(|line| {
                let mut fields = line.split_whitespace();
                let (_, kind, name) = (fields.next()?, fields.next()?, fields.next()?);
                matches!(kind, "T" | "D" | "B" | "R" | "S").then(|| name.to_owned())
            })
            .collect()
    };
    // Strong symbols of the other native libraries Furnace must not clash with.
    let out_dir = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"));
    let theirs = {
        let mut theirs = std::collections::BTreeSet::new();
        let mut roots = vec![out_dir.clone()];
        // iOS's renderer archives come prebuilt from ios/native/build.sh.
        if let Ok(native_libs) = std::env::var("KOG_IOS_NATIVE_LIB_DIR") {
            roots.push(PathBuf::from(native_libs));
        }
        while let Some(directory) = roots.pop() {
            let Ok(entries) = fs::read_dir(&directory) else { continue };
            for entry in entries.flatten() {
                let path = entry.path();
                if path.starts_with(out_dir.join("furnace")) {
                    continue;
                }
                if path.is_dir() {
                    roots.push(path);
                } else if path.extension().is_some_and(|extension| extension == "a") {
                    theirs.extend(strong(&path));
                }
            }
        }
        theirs
    };
    let clashing = |ours: &std::collections::BTreeSet<String>| -> Vec<String> {
        ours.intersection(&theirs)
            .filter(|name| !name.trim_start_matches('_').starts_with("kog_furnace_"))
            .cloned()
            .collect()
    };
    let bundle = build.join("libkog_furnace_bundle.a");
    let _ = std::fs::remove_file(&bundle);
    let archiver = cc::Build::new().get_archiver();
    let merged = build.join("kog_furnace_merged.o");
    if merge(&merged, None) {
        let clashes = clashing(&strong(&merged));
        if !clashes.is_empty() {
            let list = build.join("kog_furnace_localize.txt");
            fs::write(&list, clashes.join("\n")).expect("write the Furnace symbol list");
            if apple {
                assert!(merge(&merged, Some(&list)), "hiding Furnace's clashing symbols failed");
            } else {
                let objcopy = tool("llvm-objcopy", "OBJCOPY", "objcopy");
                let status = std::process::Command::new(&objcopy)
                    .arg(format!("--localize-symbols={}", list.display()))
                    .arg(&merged)
                    .status()
                    .expect("run objcopy on Furnace");
                assert!(status.success(), "hiding Furnace's clashing symbols failed");
            }
        }
        let mut archive = std::process::Command::new(archiver.get_program());
        archive.args(archiver.get_args()).arg("rcs").arg(&bundle).arg(&merged);
        assert!(archive.status().expect("archive Furnace").success(), "archiving Furnace failed");
    } else {
        // No relocatable link (`ld -r`): Apple targets built off a Mac link
        // with LLVM's ld64.lld, which has none. Give Furnace's clashing
        // symbols a private name in every one of its objects instead: the
        // same effect (its own calls keep reaching its own copies).
        assert!(apple, "merging Furnace into one object failed");
        let ar = archiver.get_program().to_owned();
        let objcopy = tool("llvm-objcopy", "OBJCOPY", "llvm-objcopy");
        let mut ours = std::collections::BTreeSet::new();
        for archive in &archives {
            ours.extend(strong(archive));
        }
        let clashes = clashing(&ours);
        let list = build.join("kog_furnace_redefine.txt");
        let lines: Vec<String> = clashes
            .iter()
            .map(|name| {
                let bare = name.trim_start_matches('_');
                let prefix = &name[..name.len() - bare.len()];
                format!("{name} {prefix}kog_furnace_private_{bare}")
            })
            .collect();
        fs::write(&list, lines.join("\n")).expect("write the Furnace symbol list");
        // Rename inside each archive (objcopy rewrites every member; same-named
        // members, common in CMake builds, stay distinct), then join them.
        let mut renamed = Vec::new();
        for (i, archive) in archives.iter().enumerate() {
            let out = build.join(format!("kog_furnace_renamed_{i}.a"));
            let mut c = std::process::Command::new(&objcopy);
            if !clashes.is_empty() {
                c.arg(format!("--redefine-syms={}", list.display()));
            }
            let status = c.arg(archive).arg(&out).status().expect("run objcopy on Furnace");
            assert!(status.success(), "renaming Furnace's clashing symbols in {} failed", archive.display());
            renamed.push(out);
        }
        // `qL`: append the archives' members, not the archives themselves.
        let status = std::process::Command::new(&ar).arg("qcsL").arg(&bundle).args(&renamed).status().expect("archive Furnace");
        assert!(status.success(), "archiving Furnace failed");
    }

    println!("cargo:rustc-link-search=native={}", build.display());
    println!("cargo:rustc-link-lib=static=kog_furnace_bundle");
    println!("cargo:rustc-link-lib=z");
    watch_native("../../native/furnace-kog");
    println!("cargo:rerun-if-changed=../../native/furnace/src");
}

/// The first file called `name` under `directory`, searched depth first.
fn find_file(directory: &Path, name: &str) -> Option<PathBuf> {
    let mut entries: Vec<_> = fs::read_dir(directory).ok()?.flatten().map(|entry| entry.path()).collect();
    entries.sort();
    if let Some(found) = entries.iter().find(|path| path.is_file() && path.file_name().is_some_and(|file| file == name)) {
        return Some(found.clone());
    }
    entries.iter().filter(|path| path.is_dir()).find_map(|path| find_file(path, name))
}

fn build_psf2_helper() {
    let helper = Path::new("../../native/psf2-helper");
    let play = Path::new("../../native/play");
    if !helper.join("CMakeLists.txt").is_file()
        || !play.join("License.txt").is_file()
        || !play
            .join("deps/Framework/build_cmake/Framework/CMakeLists.txt")
            .exists()
        || !play.join("deps/CodeGen/CMakeLists.txt").exists()
        || !play
            .join("deps/Dependencies/zstd/build/cmake/CMakeLists.txt")
            .exists()
    {
        panic!(
            "Play! PSF2 helper sources are missing; run `git submodule update --init --recursive`"
        );
    }

    let play = plain_absolute(
        play.canonicalize()
            .expect("canonicalize the Play! source directory"),
    );
    let output_directory =
        PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR")).join("psf2-helper");
    let mut config = cmake::Config::new(helper);
    config
        .out_dir(output_directory)
        .profile("Release")
        .define("PLAY_SOURCE", &play)
        .define("ENABLE_AMAZON_S3", "OFF")
        // libchdr's bundled zlib CMake renames a tracked source header during
        // out-of-tree configuration. Use the system zlib so Cargo builds stay
        // reproducible and the pinned Play! submodule remains immutable.
        .define("WITH_SYSTEM_ZLIB", "ON");
    let output = config.build();
    let executable_name = if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        "kog-psf2-helper.exe"
    } else {
        "kog-psf2-helper"
    };
    let executable = output.join("bin").join(executable_name);
    if !executable.is_file() {
        panic!(
            "Play! PSF2 helper build did not install {}",
            executable.display()
        );
    }

    println!(
        "cargo:rustc-env=KOG_BUILD_PSF2_HELPER={}",
        executable.display()
    );
    link_psf2_archives(&output.join("build"), false);
    watch_native("../../native/psf2-helper");
    watch_native("../../native/play");
}

/// Link the same Play! static core on all in-process targets. The helper
/// executable remains a protocol regression target.
fn link_psf2_archives(root: &Path, ios: bool) {
    let windows = std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows");
    let archives = [
        "kog_psf2_embedded",
        "kog_psf2_play_core",
        "PlayCore",
        "Framework_Http",
        "app_shared",
        "CodeGen",
        "Framework",
        "libzstd_zlibwrapper_static",
        "xxhash",
        "chdr-static",
        "zstd",
        "lzma",
    ];
    for name in archives {
        // Play!'s bundled zstd builds a distinct static archive on MSVC when
        // its shared and static targets are both enabled.
        let link_name = if windows && name == "zstd" {
            "zstd_static"
        } else {
            name
        };
        let filename = if windows {
            format!("{link_name}.lib")
        } else {
            format!("lib{name}.a")
        };
        let archive = if ios {
            root.join(&filename)
        } else {
            find_archive(root, &filename).unwrap_or_else(|| {
                panic!(
                    "PSF2 build did not produce {filename} under {}",
                    root.display()
                )
            })
        };
        if !archive.is_file() {
            panic!("PSF2 archive is missing: {}", archive.display());
        }
        println!(
            "cargo:rustc-link-search=native={}",
            archive.parent().unwrap().display()
        );
        println!("cargo:rustc-link-lib=static={link_name}");
    }
    // CMake either finds the system bzip2, or builds its bundled copy.
    if !ios {
        let bz2_name = if windows { "bz2.lib" } else { "libbz2.a" };
        if let Some(archive) = find_archive(root, bz2_name) {
            println!(
                "cargo:rustc-link-search=native={}",
                archive.parent().unwrap().display()
            );
            println!("cargo:rustc-link-lib=static=bz2");
        } else {
            println!("cargo:rustc-link-lib=bz2");
        }
    } else {
        println!("cargo:rustc-link-lib=bz2");
    }
    println!("cargo:rustc-link-lib=z");
    if windows {
        for name in ["winmm", "wininet", "ws2_32"] {
            println!("cargo:rustc-link-lib={name}");
        }
    }
    if !ios && std::env::var("CARGO_CFG_TARGET_OS").as_deref() != Ok("android") {
        // These are optional in Play!'s CMake build. Probe in the same build
        // environment so the linker sees only the dependencies it selected.
        // Android cross builds must never discover the host's x86_64 copies.
        let _ = pkg_config::Config::new().probe("openssl");
        let _ = pkg_config::Config::new().probe("icu-uc");
    }
}

fn find_archive(root: &Path, filename: &str) -> Option<PathBuf> {
    let mut directories = vec![root.to_path_buf()];
    while let Some(directory) = directories.pop() {
        for entry in std::fs::read_dir(directory).ok()?.flatten() {
            let path = entry.path();
            if path.is_dir() {
                directories.push(path);
            } else if path.file_name().is_some_and(|name| name == filename) {
                return Some(path);
            }
        }
    }
    None
}

fn link_twosf_archives(root: &Path, ios: bool) {
    for name in [
        "kog_twosf_embedded",
        "core",
        "teakra",
        "kog_twosf_psflib",
        "kog_twosf_platform",
    ] {
        let filename = format!("lib{name}.a");
        let archive = if ios {
            root.join(&filename)
        } else {
            find_archive(root, &filename).unwrap_or_else(|| {
                panic!(
                    "2SF build did not produce {filename} under {}",
                    root.display()
                )
            })
        };
        if !archive.is_file() {
            panic!("2SF archive is missing: {}", archive.display());
        }
        println!(
            "cargo:rustc-link-search=native={}",
            archive.parent().unwrap().display()
        );
        println!("cargo:rustc-link-lib=static={name}");
    }
    println!("cargo:rustc-link-lib=z");
    let target_os = std::env::var("CARGO_CFG_TARGET_OS").unwrap_or_default();
    let target_env = std::env::var("CARGO_CFG_TARGET_ENV").unwrap_or_default();
    if !ios && (target_os == "android" || target_os == "linux" && target_env != "musl") {
        println!("cargo:rustc-link-lib=dl");
    }
}

fn build_twosf_helper() {
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        // The pinned melonDS core leans on GCC-only constructs (inline asm,
        // variable-length arrays, __builtin_*), so it cannot be compiled by
        // MSVC without patching the submodule. Emit the expected build path so
        // psf.rs compiles; playback reports a clear error unless the user
        // supplies a helper via KOG_2SF_HELPER or a sibling binary.
        let unbuilt = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
            .join("twosf-helper")
            .join("bin")
            .join("kog-2sf-helper.exe");
        println!("cargo:rustc-env=KOG_BUILD_2SF_HELPER={}", unbuilt.display());
        watch_native("../../native/twosf-helper");
        watch_native("../../native/melonds");
        return;
    }

    let helper = Path::new("../../native/twosf-helper");
    let melonds = Path::new("../../native/melonds");
    let psflib = Path::new("../../native/psflib");
    if !helper.join("CMakeLists.txt").is_file()
        || !melonds.join("src/NDS.h").is_file()
        || !psflib.join("psflib.h").is_file()
    {
        panic!(
            "melonDS 2SF helper sources are missing; run `git submodule update --init --recursive`"
        );
    }

    let melonds = plain_absolute(
        melonds
            .canonicalize()
            .expect("canonicalize the melonDS source directory"),
    );
    let psflib = plain_absolute(
        psflib
            .canonicalize()
            .expect("canonicalize the psflib source directory"),
    );
    let output_directory = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("twosf-helper");
    let output = cmake::Config::new(helper)
        .out_dir(output_directory)
        .profile("Release")
        .define("MELONDS_SOURCE", &melonds)
        .define("PSFLIB_SOURCE", &psflib)
        .build();
    let executable_name = if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        "kog-2sf-helper.exe"
    } else {
        "kog-2sf-helper"
    };
    let executable = output.join("bin").join(executable_name);
    if !executable.is_file() {
        panic!(
            "melonDS 2SF helper build did not install {}",
            executable.display()
        );
    }

    println!(
        "cargo:rustc-env=KOG_BUILD_2SF_HELPER={}",
        executable.display()
    );
    link_twosf_archives(&output.join("build"), false);
    watch_native("../../native/twosf-helper");
    watch_native("../../native/melonds");
}

fn build_snsf_embedded() {
    let psflib = plain_absolute(Path::new("../../native/psflib").canonicalize().unwrap());
    let output = cmake::Config::new("../../native/snsf-ares")
        .out_dir(PathBuf::from(std::env::var_os("OUT_DIR").unwrap()).join("snsf-ares"))
        .profile("Release")
        .define("PSFLIB_SOURCE", psflib)
        .build();
    link_snsf_archives(&output.join("lib"));
    watch_native("../../native/snsf-ares");
    watch_native("../../native/ares-snsf");
    watch_native("../../native/psflib");
}

fn link_snsf_archives(root: &Path) {
    println!("cargo:rustc-link-search=native={}", root.display());
    for name in ["kog_snsf_embedded", "kog_ares_snsf", "kog_snsf_psflib"] {
        println!("cargo:rustc-link-lib=static={name}");
    }
    println!("cargo:rustc-link-lib=z");
    if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        println!("cargo:rustc-link-lib=ws2_32");
        println!("cargo:rustc-link-lib=shell32");
    }
}

fn build_syntrax_helper() {
    let helper = Path::new("../../native/syntrax-helper");
    let syntrax = Path::new("../../native/syntrax-c");
    if !helper.join("CMakeLists.txt").is_file() || !syntrax.join("jaytrax.c").is_file() {
        panic!(
            "syntrax-c JXS helper sources are missing; run `git submodule update --init --recursive`"
        );
    }

    let syntrax = plain_absolute(
        syntrax
            .canonicalize()
            .expect("canonicalize the syntrax-c source directory"),
    );
    let output_directory = PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR"))
        .join("syntrax-helper");
    let output = cmake::Config::new(helper)
        .out_dir(output_directory)
        .profile("Release")
        .define("SYNTRAX_SOURCE", &syntrax)
        .build();
    let executable_name = if std::env::var("CARGO_CFG_TARGET_OS").as_deref() == Ok("windows") {
        "kog-syntrax-helper.exe"
    } else {
        "kog-syntrax-helper"
    };
    let executable = output.join("bin").join(executable_name);
    if !executable.is_file() {
        panic!(
            "syntrax-c JXS helper build did not install {}",
            executable.display()
        );
    }

    println!(
        "cargo:rustc-env=KOG_BUILD_SYNTRAX_HELPER={}",
        executable.display()
    );
    println!("cargo:rustc-link-search=native={}/lib", output.display());
    println!("cargo:rustc-link-lib=static=kog_syntrax_embedded");
    println!("cargo:rustc-link-lib=static=kog_syntrax_core");
    watch_native("../../native/syntrax-helper");
    watch_native("../../native/syntrax-c");
}

fn build_sc55_embedded() {
    let helper = Path::new("../../native/sc55-helper");
    let nuked_sc55 = Path::new("../../native/nuked-sc55");
    if !helper.join("CMakeLists.txt").is_file() || !nuked_sc55.join("src/backend/emu.h").is_file() {
        panic!(
            "Nuked SC-55 renderer sources are missing; run `git submodule update --init --recursive`"
        );
    }

    let nuked_sc55 = plain_absolute(
        nuked_sc55
            .canonicalize()
            .expect("canonicalize the Nuked SC-55 source directory"),
    );
    let output_directory =
        PathBuf::from(std::env::var_os("OUT_DIR").expect("Cargo sets OUT_DIR")).join("sc55-helper");
    let output = cmake::Config::new(helper)
        .out_dir(output_directory)
        .profile("Release")
        .define("KOG_SC55_EMBEDDED", "ON")
        .define("NUKED_SC55_SOURCE", &nuked_sc55)
        .build();
    println!("cargo:rustc-link-search=native={}/lib", output.display());
    println!("cargo:rustc-link-lib=static=kog_sc55_embedded");
    println!("cargo:rustc-link-lib=static=kog_sc55_core");
    watch_native("../../native/sc55-helper");
    watch_native("../../native/nuked-sc55");
}
