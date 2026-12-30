#!/usr/bin/env bash
set -euo pipefail

# Reproducible build script for libkog_decoders.so
# Extracts vendored C/C++ decoder sources from local git submodules (.git/modules/native/*)
# and Kog's main:native/* bridge files into /tmp/kog-decoders-build/src (never polluting git),
# builds all static archives in parallel, links out/libkog_decoders.so, and installs a copy
# to ~/.local/share/kog/lib/libkog_decoders.so.

SCRIPT_DIR="$(cd "$(dirname "${BASH_SOURCE[0]}")" && pwd)"
REPO_ROOT="$(cd "${SCRIPT_DIR}/.." && pwd)"
BUILD_ROOT="${KOG_DECODERS_BUILD_DIR:-/tmp/kog-decoders-build}"
SRC_ROOT="${BUILD_ROOT}/src/native"
LIB_DIR="${BUILD_ROOT}/lib"
INC_DIR="${BUILD_ROOT}/include"
OUT_SO="${REPO_ROOT}/out/libkog_decoders.so"
INSTALL_SO="${HOME}/.local/share/kog/lib/libkog_decoders.so"
JOBS="$(nproc 2>/dev/null || echo 8)"

CLEAN=0
LIBS_ONLY=0
SKIP_PSF2=0
for arg in "$@"; do
    case "$arg" in
        --clean) CLEAN=1 ;;
        --libs-only) LIBS_ONLY=1 ;;
        --skip-psf2) SKIP_PSF2=1 ;;
    esac
done

if [ "$CLEAN" = "1" ]; then
    rm -rf "${BUILD_ROOT}"
fi
mkdir -p "${SRC_ROOT}" "${LIB_DIR}" "${INC_DIR}" "${REPO_ROOT}/out" "$(dirname "${INSTALL_SO}")"

# ── Locate tools and system dev packages ──
find_bin() {
    local name="$1"
    shift
    if command -v "$name" >/dev/null 2>&1; then
        command -v "$name"
        return 0
    fi
    for pat in "$@"; do
        for cand in $pat; do
            if [ -x "$cand" ]; then
                echo "$cand"
                return 0
            fi
        done
    done
    return 1
}

CMAKE="$(find_bin cmake /nix/store/*-cmake-*/bin/cmake /ben/store/cmake-*/bin/cmake)"
NINJA="$(find_bin ninja /ben/store/ninja-1.13*/bin/ninja /ben/store/ninja-*/bin/ninja /nix/store/*ninja*/bin/ninja || true)"
PKGCFG="$(find_bin pkg-config /ben/store/pkgconf-3*/bin/pkg-config /ben/store/pkgconf-*/bin/pkg-config /nix/store/*pkg-config*/bin/pkg-config || true)"
CC="${CC:-$(command -v clang || command -v gcc)}"
CXX="${CXX:-$(command -v clang++ || command -v g++)}"

# Find zlib dev + lib
ZLIB_PREFIX=""
for d in /ben/store/zlib-1.4-* /ben/store/zlib-* /nix/store/*-zlib-*-dev; do
    if [ -f "${d}/include/zlib.h" ]; then
        ZLIB_PREFIX="$d"
        break
    fi
done
ZLIB_INC="${ZLIB_PREFIX}/include"
ZLIB_LIB=""
for cand in "${ZLIB_PREFIX}/lib/libz.so" /ben/store/zlib-1.4-*/lib/libz.so /nix/store/*-zlib-1.3*/lib/libz.so; do
    if [ -f "$cand" ]; then
        ZLIB_LIB="$cand"
        break
    fi
done
ZLIB_LIBDIR="$(dirname "${ZLIB_LIB}")"

# Find ffmpeg dev + lib (for vgmstream)
FFMPEG_DEV=""
for d in /nix/store/*-ffmpeg-8.1.3-dev /nix/store/*-ffmpeg-8.0.1-dev /nix/store/*-ffmpeg-9.0.2-dev /nix/store/*-ffmpeg-*-dev; do
    if [ -f "${d}/include/libavformat/avformat.h" ]; then
        FFMPEG_DEV="$d"
        break
    fi
done
FFMPEG_INC=""
FFMPEG_LIBDIR=""
FFMPEG_LIBS=""
if [ -n "${FFMPEG_DEV}" ] && [ -n "${PKGCFG}" ]; then
    FFMPEG_INC="${FFMPEG_DEV}/include"
    FFMPEG_LIBDIR="$(PKG_CONFIG_PATH="${FFMPEG_DEV}/lib/pkgconfig" "${PKGCFG}" --variable=libdir libavformat 2>/dev/null || true)"
    if [ -d "${FFMPEG_LIBDIR}" ]; then
        FFMPEG_LIBS="-L${FFMPEG_LIBDIR} -Wl,-rpath,${FFMPEG_LIBDIR} -lavformat -lavcodec -lswresample -lavutil"
    fi
fi

# Find libsidplayfp dev + lib
SIDPLAY_PREFIX=""
for d in /nix/store/*-libsidplayfp-2.*; do
    if [ -f "${d}/include/sidplayfp/sidplayfp.h" ] && [ -f "${d}/lib/libsidplayfp.so.6" ]; then
        SIDPLAY_PREFIX="$d"
        break
    fi
done

CMAKE_GEN_ARGS=()
if [ -n "${NINJA}" ]; then
    CMAKE_GEN_ARGS=(-G Ninja -DCMAKE_MAKE_PROGRAM="${NINJA}")
fi

echo "==> Tools: CC=${CC} CXX=${CXX} CMAKE=${CMAKE} NINJA=${NINJA:-make} JOBS=${JOBS}"
echo "==> Deps:  ZLIB=${ZLIB_INC} (${ZLIB_LIB}) FFMPEG=${FFMPEG_DEV:-none} SIDPLAY=${SIDPLAY_PREFIX:-none}"

# ── Extract bridge files from main:native/ and submodules from .git/modules/native/ ──
extract_main_tree() {
    local subpath="$1"
    local dest="${SRC_ROOT}/${subpath}"
    if [ -e "${dest}" ]; then return 0; fi
    mkdir -p "$(dirname "${dest}")"
    if git -C "${REPO_ROOT}" cat-file -t "main:native/${subpath}" 2>/dev/null | grep -q "^tree$"; then
        mkdir -p "${dest}"
        git -C "${REPO_ROOT}" archive main "native/${subpath}" | tar -x --strip-components=1 -C "${SRC_ROOT}"
    else
        git -C "${REPO_ROOT}" show "main:native/${subpath}" > "${dest}"
    fi
}

extract_submodule() {
    local name="$1"
    local dest="${SRC_ROOT}/${name}"
    if [ -f "${dest}/.kog_extracted" ]; then return 0; fi
    local gitdir="${REPO_ROOT}/.git/modules/native/${name}"
    if [ ! -d "${gitdir}" ]; then
        echo "WARNING: missing local submodule ${gitdir}" >&2
        return 1
    fi
    rm -rf "${dest}"
    mkdir -p "${dest}"
    git --git-dir="${gitdir}" --work-tree=/tmp archive HEAD | tar -x -C "${dest}"
    touch "${dest}/.kog_extracted"
}

echo "==> Extracting native bridges & submodules into ${SRC_ROOT}..."
for f in \
    inspection.h inspection_opl.h inspection_snes.h inspection_standalone.h embedded_stream.h \
    libvgm-kog vgmstream-kog psf-helper twosf-helper sc55-helper psf2-helper \
    vgmstream_bridge.c vgmstream_bridge.h \
    gsf_bridge.cpp gsf_bridge.h \
    usf_bridge.cpp usf_bridge.h usf_inspection.c \
    sdsf_bridge.cpp sdsf_bridge.h yam_inspection.inc \
    ncsf_bridge.cpp ncsf_bridge.h \
    qsf_bridge.cpp qsf_bridge.h qsound_inspection.inc \
    sid_bridge.cpp sid_bridge.h; do
    extract_main_tree "$f"
done

for sub in \
    libvgm vgmstream ogg vorbis mpg123 libatrac9 speex celt-0061 celt-0110 \
    libupse mgba melonds lazyusf2 highly-theoretical highly-quixotic sseqplayer psflib \
    nuked-sc55 libadlmidi; do
    extract_submodule "$sub"
done

# Helper for common CMake flags
cmake_build() {
    local name="$1"
    local srcdir="$2"
    shift 2
    local bdir="${BUILD_ROOT}/b_${name}"
    local idir="${BUILD_ROOT}/i_${name}"
    if [ -f "${idir}/.kog_built" ]; then
        echo "==> [${name}] cached"
        return 0
    fi
    echo "==> [${name}] configuring & building..."
    mkdir -p "${bdir}" "${idir}"
    "${CMAKE}" -S "${srcdir}" -B "${bdir}" \
        "${CMAKE_GEN_ARGS[@]}" \
        -DCMAKE_BUILD_TYPE=Release \
        -DCMAKE_C_COMPILER="${CC}" \
        -DCMAKE_CXX_COMPILER="${CXX}" \
        -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
        -DCMAKE_INSTALL_PREFIX="${idir}" \
        -DCMAKE_INSTALL_LIBDIR=lib \
        -DZLIB_INCLUDE_DIR="${ZLIB_INC}" \
        -DZLIB_LIBRARY="${ZLIB_LIB}" \
        "$@" >/dev/null
    "${CMAKE}" --build "${bdir}" -j "${JOBS}" >/dev/null
    "${CMAKE}" --install "${bdir}" >/dev/null
    touch "${idir}/.kog_built"
    echo "==> [${name}] OK"
}

# ── 1. libvgm ──
cmake_build libvgm "${SRC_ROOT}/libvgm" \
    -DBUILD_LIBAUDIO=OFF -DBUILD_LIBEMU=ON -DBUILD_LIBPLAYER=ON \
    -DBUILD_TESTS=OFF -DBUILD_PLAYER=OFF -DBUILD_VGM2WAV=OFF \
    -DLIBRARY_TYPE=STATIC -DLINK_STATIC_LIBS=OFF \
    -DUTIL_LOADERS=ON -DUTIL_THREADING=OFF -DUTIL_CHARSET_CONV=ON \
    -DUSE_SANITIZERS=OFF -DSNDEMU__ALL=OFF \
    -DSNDEMU_SN76496_ALL=ON -DSNDEMU_YM2413_ALL=ON -DSNDEMU_YM2612_ALL=ON \
    -DSNDEMU_YM2151_ALL=ON -DSNDEMU_SEGAPCM_ALL=ON -DSNDEMU_RF5C68_ALL=ON \
    -DSNDEMU_YM2203_ALL=ON -DSNDEMU_YM2608_ALL=ON -DSNDEMU_YM2610_ALL=ON \
    -DSNDEMU_YM3812_ALL=ON -DSNDEMU_YM3526_ALL=ON -DSNDEMU_Y8950_ALL=ON \
    -DSNDEMU_YMF262_ALL=ON -DSNDEMU_YMZ280B_ALL=ON -DSNDEMU_YMF271_ALL=ON \
    -DSNDEMU_AY8910_ALL=ON -DSNDEMU_32X_PWM_ALL=ON -DSNDEMU_GAMEBOY_ALL=ON \
    -DSNDEMU_NESAPU_ALL=ON -DSNDEMU_YMW258_ALL=ON -DSNDEMU_UPD7759_ALL=ON \
    -DSNDEMU_MSM6258_ALL=ON -DSNDEMU_MSM6295_ALL=ON -DSNDEMU_K051649_ALL=ON \
    -DSNDEMU_K054539_ALL=ON -DSNDEMU_C6280_ALL=ON -DSNDEMU_C140_ALL=ON \
    -DSNDEMU_C219_ALL=ON -DSNDEMU_K053260_ALL=ON -DSNDEMU_POKEY_ALL=ON \
    -DSNDEMU_QSOUND_ALL=ON -DSNDEMU_SCSP_ALL=ON -DSNDEMU_WSWAN_ALL=ON \
    -DSNDEMU_VBOY_VSU_ALL=ON -DSNDEMU_SAA1099_ALL=ON -DSNDEMU_ES5503_ALL=ON \
    -DSNDEMU_ES5506_ALL=ON -DSNDEMU_X1_010_ALL=ON -DSNDEMU_C352_ALL=ON \
    -DSNDEMU_GA20_ALL=ON -DSNDEMU_MIKEY_ALL=ON -DSNDEMU_K007232_ALL=ON \
    -DSNDEMU_K005289_ALL=ON -DSNDEMU_MSM5205_ALL=ON -DSNDEMU_MSM5232_ALL=ON \
    -DSNDEMU_BSMT2000_ALL=ON -DSNDEMU_ICS2115_ALL=ON

# ── 2. vgmstream ──
VGMSTREAM_EXTRA=()
if [ -n "${FFMPEG_INC}" ] && [ -n "${FFMPEG_LIBS}" ]; then
    VGMSTREAM_EXTRA+=(-DKOG_FFMPEG_INCLUDE_DIRS="${FFMPEG_INC}")
fi
cmake_build vgmstream "${SRC_ROOT}/vgmstream-kog" "${VGMSTREAM_EXTRA[@]}"

# ── 3. mgba (for GSF) ──
cmake_build mgba "${SRC_ROOT}/mgba" \
    -DBUILD_STATIC=ON -DBUILD_SHARED=OFF -DDISABLE_FRONTENDS=ON -DDISABLE_DEPS=ON \
    -DLIBMGBA_ONLY=ON -DM_CORE_GBA=ON -DM_CORE_GB=OFF \
    -DENABLE_DEBUGGERS=OFF -DENABLE_GDB_STUB=OFF -DENABLE_SCRIPTING=OFF \
    -DBUILD_QT=OFF -DBUILD_SDL=OFF -DBUILD_GL=OFF -DBUILD_GLES2=OFF -DBUILD_GLES3=OFF \
    -DBUILD_TEST=OFF -DBUILD_SUITE=OFF -DBUILD_CINEMA=OFF -DBUILD_HEADLESS=OFF \
    -DBUILD_EXAMPLE=OFF -DBUILD_PYTHON=OFF -DBUILD_LIBRETRO=OFF -DBUILD_LTO=OFF \
    -DUSE_FFMPEG=OFF -DUSE_ZLIB=OFF -DUSE_MINIZIP=OFF -DUSE_PNG=OFF -DUSE_LIBZIP=OFF \
    -DUSE_SQLITE3=OFF -DUSE_ELF=OFF -DUSE_LUA=OFF -DUSE_JSON_C=OFF -DUSE_FREETYPE=OFF \
    -DUSE_LZMA=OFF -DUSE_DISCORD_RPC=OFF -DLIBDIR=lib \
    -DCMAKE_C_FLAGS="-fPIC -Dcrc32=kog_mgba_crc32"

# ── 4. melonds / twosf-helper (for 2SF / mini2sf) ──
cmake_build twosf "${SRC_ROOT}/twosf-helper" \
    -DMELONDS_SOURCE="${SRC_ROOT}/melonds" \
    -DPSFLIB_SOURCE="${SRC_ROOT}/psflib" \
    -DCMAKE_CXX_FLAGS="-fPIC -w" -DCMAKE_C_FLAGS="-fPIC -w"

# ── 5. nuked-sc55 (for MIDI on Roland SC-55 ROMs) ──
cmake_build sc55 "${SRC_ROOT}/sc55-helper" \
    -DNUKED_SC55_SOURCE="${SRC_ROOT}/nuked-sc55" \
    -DKOG_SC55_EMBEDDED=ON

# ── 6. libadlmidi (OPL3 MIDI fallback & XMI/MUS) ──
cmake_build adlmidi "${SRC_ROOT}/libadlmidi" \
    -DlibADLMIDI_STATIC=ON -DlibADLMIDI_SHARED=OFF \
    -DWITH_MIDI_SEQUENCER=ON -DWITH_EMBEDDED_BANKS=ON -DBUILD_NO_GREY_BANKS=ON \
    -DWITH_HQ_RESAMPLER=OFF -DWITH_XMI_SUPPORT=ON \
    -DUSE_DOSBOX_EMULATOR=OFF -DUSE_NUKED_EMULATOR=ON \
    -DUSE_OPAL_EMULATOR=OFF -DUSE_JAVA_EMULATOR=OFF -DUSE_ESFMU_EMULATOR=OFF \
    -DUSE_MAME_EMULATOR=OFF -DUSE_YMFM_EMULATOR=OFF \
    -DUSE_NUKED_OPL2_LLE_EMULATOR=OFF -DUSE_NUKED_OPL3_LLE_EMULATOR=OFF \
    -DUSE_HW_SERIAL=OFF -DWITH_MIDIPLAY=OFF -DWITH_ADLMIDI2=OFF \
    -DWITH_OLD_UTILS=OFF -DWITH_MUS2MID=OFF -DWITH_XMI2MID=OFF \
    -DWITH_MIDIDUMP=OFF -DWITH_UNIT_TESTS=OFF

# ── 7. Direct-compiled C/C++ archives (psflib, libupse, lazyusf2, highly-theoretical, highly-quixotic, sseqplayer, bridges) ──
if [ ! -f "${LIB_DIR}/libkog_bridges.a" ]; then
    echo "==> [bridges] compiling psflib, libupse, lazyusf2, highly-theoretical, highly-quixotic, sseqplayer, and bridges..."
    OBJ="${BUILD_ROOT}/obj_bridges"
    rm -rf "${OBJ}"
    mkdir -p "${OBJ}/gen_sdsf" "${OBJ}/gen_qsf"

    # Patch satsound.c and yam.c (identical to kog-native/build.rs)
    python3 - << PYEOF
import pathlib
src = pathlib.Path("${SRC_ROOT}/highly-theoretical/Core")
gen = pathlib.Path("${OBJ}/gen_sdsf")
s = (src / "satsound.c").read_text().replace("\r\n", "\n")
s = s.replace("C68k_Set_Fetch(SCPUSTATE, 0x00000, 0x7FFFF, RAMBYTEPTR);",
              "C68k_Set_Fetch(SCPUSTATE, 0x00000, 0x7FFFF, (pointer)RAMBYTEPTR);")
(gen / "satsound.c").write_text(s)

y = (src / "yam.c").read_text().replace("\r\n", "\n")
y = y.replace(
    "#ifndef _WIN32\n#define __cdecl\n#define __fastcall __attribute__((regparm(3)))\n#endif",
    "#ifndef _WIN32\n#define __cdecl\n#ifdef __aarch64__\n#define __fastcall\n#else\n#define __fastcall __attribute__((regparm(3)))\n#endif\n#endif"
) + pathlib.Path("${SRC_ROOT}/yam_inspection.inc").read_text()
(gen / "yam.c").write_text(y)

# Patch qsound for qsound_inspection.inc, static inline, and kog_qsoundc helpers
qsrc = pathlib.Path("${SRC_ROOT}/highly-quixotic/Core")
qgen = pathlib.Path("${OBJ}/gen_qsf")
(qgen / "qsound.c").write_text((qsrc / "qsound.c").read_text())
qctr = (qsrc / "qsound_ctr.c").read_text().replace("\r\n", "\n")
qctr = qctr.replace("#define INLINE __inline", "#define INLINE static __inline")
qctr = qctr.replace("#define INLINE inline", "#define INLINE static inline")
qctr += """
int kog_qsoundc_has_rom(void* info, UINT32 size) {
    struct qsound_chip* chip = (struct qsound_chip*)info;
    return chip && chip->romData && chip->romSize == size;
}
void kog_qsoundc_cleanup(void* info) {
    struct qsound_chip* chip = (struct qsound_chip*)info;
    if (!chip) return;
    free(chip->romData);
    chip->romData = NULL;
    chip->romSize = 0;
    chip->romMask = 0;
}
"""
qctr += "\n" + pathlib.Path("${SRC_ROOT}/qsound_inspection.inc").read_text()
(qgen / "qsound_ctr.c").write_text(qctr)
PYEOF

    # Build a small parallel compile command list and run via xargs -P JOBS
    CMDFILE="${OBJ}/cmds.txt"
    : > "${CMDFILE}"
    idx=0
    add_c() {
        local f="$1"; shift
        idx=$((idx + 1))
        printf '%s -O2 -fPIC -w -c %q -o %q %s\n' "${CC}" "$f" "${OBJ}/o_${idx}.o" "$*" >> "${CMDFILE}"
    }
    add_cxx() {
        local f="$1"; shift
        idx=$((idx + 1))
        printf '%s -O2 -fPIC -std=c++17 -w -c %q -o %q %s\n' "${CXX}" "$f" "${OBJ}/o_${idx}.o" "$*" >> "${CMDFILE}"
    }

    # psflib
    add_c "${SRC_ROOT}/psflib/psflib.c" "-std=c11 -I${SRC_ROOT}/psflib -I${ZLIB_INC}"

    # libupse (PSF1)
    UPSE_FLAGS="-std=gnu11 -DEMU_COMPILE -DEMU_LITTLE_ENDIAN -DLSB_FIRST=1 -DPSS_STYLE=1 -I${SRC_ROOT}/libupse -I${ZLIB_INC}"
    add_c "${SRC_ROOT}/psf-helper/upse_compat.c" "${UPSE_FLAGS}"
    for f in \
        Neill/spu.c Neill/spucore.c upse_bios_manager.c upse_container_xsf.c \
        upse_eventloop.c upse_filesystem.c upse_loader.c upse_loader_psf1.c \
        upse_loader_psf2.c upse_module.c upse_ps1_bios_base.c upse_ps1_counters.c \
        upse_ps1_dma_manager.c upse_ps1_executive.c upse_ps1_gpu.c upse_ps1_hal.c \
        upse_ps1_memory_manager.c upse_ps1_spu_base.c upse_ps1_spu_dma_handler.c \
        upse_ps1_spu_lowpass_filter.c upse_ps1_spu_nyquist_filter.c \
        upse_ps1_spu_register_io.c upse_ps2_iop_base.c upse_r3000_abstract.c \
        upse_r3000_bytecode_evaluator.c upse_string.c upse_util.c; do
        add_c "${SRC_ROOT}/libupse/${f}" "${UPSE_FLAGS}"
    done

    # highly-theoretical (SSF/DSF)
    SDSF_FLAGS="-std=c11 -DEMU_COMPILE -DHAVE_STDINT_H -DC68K_NO_JUMP_TABLE -DEMU_LITTLE_ENDIAN -I${SRC_ROOT}/highly-theoretical/Core -I${SRC_ROOT}/highly-theoretical/Core/c68k -I${SRC_ROOT}"
    for f in sega.c dcsound.c arm.c c68k/c68k.c; do
        add_c "${SRC_ROOT}/highly-theoretical/Core/${f}" "${SDSF_FLAGS}"
    done
    # c68kexec.c has a massive opcode switch; -O0 compiles in ~1.2s CPU instead of >3m under clang -O2
    add_c "${SRC_ROOT}/highly-theoretical/Core/c68k/c68kexec.c" "-O0 ${SDSF_FLAGS}"
    add_c "${OBJ}/gen_sdsf/satsound.c" "${SDSF_FLAGS}"
    add_c "${OBJ}/gen_sdsf/yam.c" "${SDSF_FLAGS}"

    # highly-quixotic (QSF)
    QSF_FLAGS="-std=c11 -DEMU_COMPILE -DHAVE_STDINT_H -DEMU_LITTLE_ENDIAN -I${SRC_ROOT}/highly-quixotic/Core -I${SRC_ROOT}"
    for f in kabuki.c z80.c; do
        add_c "${SRC_ROOT}/highly-quixotic/Core/${f}" "${QSF_FLAGS}"
    done
    add_c "${OBJ}/gen_qsf/qsound.c" "${QSF_FLAGS}"
    add_c "${OBJ}/gen_qsf/qsound_ctr.c" "${QSF_FLAGS}"

    # lazyusf2 (USF/N64)
    USF_FLAGS="-std=gnu11 -DDYNAREC -DARCH_MIN_SSE2 -I${SRC_ROOT}/lazyusf2 -I${ZLIB_INC}"
    for f in \
        ai/ai_controller.c api/callbacks.c debugger/dbg_decoder.c \
        main/main.c main/rom.c main/savestates.c main/util.c \
        memory/memory.c pi/cart_rom.c pi/pi_controller.c \
        r4300/cached_interp.c r4300/cp0.c r4300/cp1.c r4300/exception.c \
        r4300/interupt.c r4300/mi_controller.c r4300/pure_interp.c \
        r4300/r4300.c r4300/r4300_core.c r4300/recomp.c r4300/reset.c r4300/tlb.c \
        rdp/rdp_core.c ri/rdram.c ri/rdram_detection_hack.c ri/ri_controller.c \
        rsp/rsp_core.c rsp_hle/alist.c rsp_hle/alist_audio.c rsp_hle/alist_naudio.c \
        rsp_hle/alist_nead.c rsp_hle/audio.c rsp_hle/cicx105.c rsp_hle/hle.c \
        rsp_hle/hvqm.c rsp_hle/jpeg.c rsp_hle/memory.c rsp_hle/mp3.c \
        rsp_hle/musyx.c rsp_hle/plugin.c rsp_hle/re2.c rsp_lle/rsp.c \
        si/cic.c si/game_controller.c si/n64_cic_nus_6105.c si/pif.c si/si_controller.c \
        usf/barray.c usf/resampler.c usf/usf.c vi/vi_controller.c \
        r4300/x86_64/assemble.c r4300/x86_64/gbc.c r4300/x86_64/gcop0.c \
        r4300/x86_64/gcop1.c r4300/x86_64/gcop1_d.c r4300/x86_64/gcop1_l.c \
        r4300/x86_64/gcop1_s.c r4300/x86_64/gcop1_w.c r4300/x86_64/gr4300.c \
        r4300/x86_64/gregimm.c r4300/x86_64/gspecial.c r4300/x86_64/gtlb.c \
        r4300/x86_64/regcache.c r4300/x86_64/rjump.c; do
        add_c "${SRC_ROOT}/lazyusf2/${f}" "${USF_FLAGS}"
    done
    add_c "${SRC_ROOT}/usf_inspection.c" "${USF_FLAGS} -I${SRC_ROOT}"

    # sseqplayer + bridges (gsf, usf, sdsf, ncsf, qsf)
    BRIDGE_INC="-I${SRC_ROOT} -I${SRC_ROOT}/sseqplayer -I${SRC_ROOT}/psflib -I${SRC_ROOT}/highly-quixotic/Core -I${SRC_ROOT}/highly-theoretical/Core -I${SRC_ROOT}/lazyusf2 -I${SRC_ROOT}/lazyusf2/usf -I${BUILD_ROOT}/i_mgba/include -DENABLE_DIRECTORIES -D_LIBCPP_VERSION=1"
    for f in "${SRC_ROOT}/sseqplayer"/*.cpp; do
        add_cxx "$f" "${BRIDGE_INC}"
    done
    for f in gsf_bridge.cpp usf_bridge.cpp sdsf_bridge.cpp ncsf_bridge.cpp qsf_bridge.cpp; do
        add_cxx "${SRC_ROOT}/${f}" "${BRIDGE_INC}"
    done

    # kog_libvgm.cpp
    add_cxx "${SRC_ROOT}/libvgm-kog/kog_libvgm.cpp" "-I${SRC_ROOT} -I${SRC_ROOT}/libvgm-kog -I${SRC_ROOT}/libvgm -I${BUILD_ROOT}/i_libvgm/include"

    # vgmstream_bridge.c
    add_c "${SRC_ROOT}/vgmstream_bridge.c" "-std=c11 -I${SRC_ROOT} -I${SRC_ROOT}/vgmstream/src"

    # sid_bridge.cpp (against system libsidplayfp)
    if [ -n "${SIDPLAY_PREFIX}" ]; then
        add_cxx "${SRC_ROOT}/sid_bridge.cpp" "-I${SRC_ROOT} -I${SIDPLAY_PREFIX}/include -I${SIDPLAY_PREFIX}/include/sidplayfp/builders"
    fi

    echo "==> [bridges] compiling ${idx} translation units across ${JOBS} cores..."
    python3 - << 'PYCOMP' "${CMDFILE}" "${JOBS}"
import sys, shlex, subprocess
from concurrent.futures import ThreadPoolExecutor, as_completed
cmds = [line.strip() for line in open(sys.argv[1]) if line.strip()]
jobs = int(sys.argv[2])
errs = []
def run_one(cmd):
    r = subprocess.run(shlex.split(cmd), capture_output=True, text=True)
    if r.returncode != 0:
        return (cmd, r.stderr)
    return None
with ThreadPoolExecutor(max_workers=jobs) as ex:
    futs = [ex.submit(run_one, c) for c in cmds]
    for f in as_completed(futs):
        res = f.result()
        if res:
            errs.append(res)
if errs:
    for cmd, err in errs[:5]:
        print("FAILED:", cmd, file=sys.stderr)
        print(err, file=sys.stderr)
    sys.exit(1)
PYCOMP
    ar rcs "${LIB_DIR}/libkog_bridges.a" "${OBJ}"/*.o
    echo "==> [bridges] OK (${LIB_DIR}/libkog_bridges.a)"
else
    echo "==> [bridges] cached"
fi

# ── 8. Optional Play! PSF2 decoder (extract play + its nested deps submodules) ──
PSF2_FLAGS=""
PSF2_LIBS=""
if [ "${SKIP_PSF2}" = "0" ]; then
    if [ ! -f "${BUILD_ROOT}/i_psf2/.kog_built" ]; then
        if [ ! -f "${SRC_ROOT}/play/.kog_extracted" ]; then
            echo "==> [psf2] extracting Play! and nested submodules..."
            if extract_submodule play; then
                for dep in AltKit CodeGen Dependencies Framework Nuanceur libchdr; do
                    dep_git="${REPO_ROOT}/.git/modules/native/play/modules/deps/${dep}"
                    if [ -d "${dep_git}" ]; then
                        mkdir -p "${SRC_ROOT}/play/deps/${dep}"
                        git --git-dir="${dep_git}" --work-tree=/tmp archive HEAD | tar -x -C "${SRC_ROOT}/play/deps/${dep}"
                    fi
                done
            fi
        fi
        # Check if Dependencies itself has nested submodules (zstd/etc.)
        if [ -d "${REPO_ROOT}/.git/modules/native/play/modules/deps/Dependencies/modules" ]; then
            for sub in "${REPO_ROOT}/.git/modules/native/play/modules/deps/Dependencies/modules"/*; do
                [ -d "$sub" ] || continue
                sname="$(basename "$sub")"
                if [ ! -f "${SRC_ROOT}/play/deps/Dependencies/${sname}/.kog_extracted" ]; then
                    mkdir -p "${SRC_ROOT}/play/deps/Dependencies/${sname}"
                    git --git-dir="${sub}" --work-tree=/tmp archive HEAD | tar -x -C "${SRC_ROOT}/play/deps/Dependencies/${sname}" || true
                    touch "${SRC_ROOT}/play/deps/Dependencies/${sname}/.kog_extracted"
                fi
            done
        fi
        echo "==> [psf2] configuring & building Play! PSF2 embedded..."
        mkdir -p "${BUILD_ROOT}/b_psf2" "${BUILD_ROOT}/i_psf2"
        if "${CMAKE}" -S "${SRC_ROOT}/psf2-helper" -B "${BUILD_ROOT}/b_psf2" \
            "${CMAKE_GEN_ARGS[@]}" \
            -DCMAKE_BUILD_TYPE=Release \
            -DCMAKE_C_COMPILER="${CC}" \
            -DCMAKE_CXX_COMPILER="${CXX}" \
            -DCMAKE_POSITION_INDEPENDENT_CODE=ON \
            -DCMAKE_INSTALL_PREFIX="${BUILD_ROOT}/i_psf2" \
            -DCMAKE_INSTALL_LIBDIR=lib \
            -DPLAY_SOURCE="${SRC_ROOT}/play" \
            -DZLIB_INCLUDE_DIR="${ZLIB_INC}" \
            -DZLIB_LIBRARY="${ZLIB_LIB}" >/dev/null 2>"${BUILD_ROOT}/psf2_err.log" \
           && "${CMAKE}" --build "${BUILD_ROOT}/b_psf2" --target kog_psf2_embedded -j "${JOBS}" >/dev/null 2>>"${BUILD_ROOT}/psf2_err.log"; then
            touch "${BUILD_ROOT}/i_psf2/.kog_built"
            echo "==> [psf2] OK"
        else
            echo "==> [psf2] skipped (see ${BUILD_ROOT}/psf2_err.log)"
        fi
    else
        echo "==> [psf2] cached"
    fi
    if [ -f "${BUILD_ROOT}/i_psf2/.kog_built" ]; then
        PSF2_FLAGS="-DKOG_HAS_PSF2=1"
        PSF2_LIBS="$(find "${BUILD_ROOT}/b_psf2" -name '*.a' | tr '\n' ' ')"
    fi
fi

if [ "${LIBS_ONLY}" = "1" ]; then
    echo "==> Static decoder archives ready in ${BUILD_ROOT}."
    exit 0
fi

# ── 9. Compile kog_decoders.cpp and link libkog_decoders.so ──
echo "==> Linking ${OUT_SO}..."
SID_FLAGS=""
SID_LIBS=""
if [ -n "${SIDPLAY_PREFIX}" ]; then
    SID_FLAGS="-DKOG_HAS_SID=1"
    SID_LIBS="-L${SIDPLAY_PREFIX}/lib -Wl,-rpath,${SIDPLAY_PREFIX}/lib -lsidplayfp"
fi
FFMPEG_FLAGS=""
if [ -n "${FFMPEG_INC}" ] && [ -n "${FFMPEG_LIBS}" ]; then
    FFMPEG_FLAGS="-DKOG_HAS_FFMPEG=1 -I${FFMPEG_INC}"
fi

# Note: omit libkog_twosf_psflib.a because psflib.o is already inside libkog_bridges.a
"${CXX}" -shared -O2 -fPIC -std=c++23 \
    "${SCRIPT_DIR}/kog_decoders.cpp" \
    -I"${SCRIPT_DIR}" \
    -I"${SRC_ROOT}" \
    -I"${SRC_ROOT}/libvgm-kog" \
    -I"${SRC_ROOT}/libupse" \
    -I"${SRC_ROOT}/nuked-sc55/src/backend" \
    -I"${SRC_ROOT}/nuked-sc55/src/common" \
    -I"${SRC_ROOT}/nuked-sc55/src" \
    -I"${BUILD_ROOT}/b_sc55" \
    -I"${BUILD_ROOT}/i_adlmidi/include" \
    -I"${ZLIB_INC}" \
    ${FFMPEG_FLAGS} ${SID_FLAGS} ${PSF2_FLAGS} \
    -Wl,--start-group \
    "${LIB_DIR}/libkog_bridges.a" \
    "${BUILD_ROOT}/i_libvgm/lib/libvgm-player.a" \
    "${BUILD_ROOT}/i_libvgm/lib/libvgm-emu.a" \
    "${BUILD_ROOT}/i_libvgm/lib/libvgm-utils.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libkog_vgmstream.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libmpg123.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libvorbisfile.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libvorbis.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libogg.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libkog_atrac9.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libkog_speex.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libkog_celt0061.a" \
    "${BUILD_ROOT}/i_vgmstream/lib/libkog_celt0110.a" \
    "${BUILD_ROOT}/i_mgba/lib/libmgba.a" \
    "${BUILD_ROOT}/i_twosf/lib/libkog_twosf_embedded.a" \
    "${BUILD_ROOT}/i_twosf/lib/libkog_twosf_platform.a" \
    "${BUILD_ROOT}/i_twosf/lib/libcore.a" \
    "${BUILD_ROOT}/i_twosf/lib/libteakra.a" \
    "${BUILD_ROOT}/i_sc55/lib/libkog_sc55_embedded.a" \
    "${BUILD_ROOT}/i_sc55/lib/libkog_sc55_core.a" \
    "${BUILD_ROOT}/i_adlmidi/lib/libADLMIDI.a" \
    ${PSF2_LIBS} \
    -Wl,--end-group \
    -L"${ZLIB_LIBDIR}" -Wl,-rpath,"${ZLIB_LIBDIR}" -lz \
    ${FFMPEG_LIBS} \
    ${SID_LIBS} \
    -lpthread -ldl -lm \
    -o "${OUT_SO}"

cp -f "${OUT_SO}" "${INSTALL_SO}"
ls -lh "${OUT_SO}" "${INSTALL_SO}"
echo "==> Done! Installed libkog_decoders.so"
