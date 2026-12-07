#!/usr/bin/env bash
set -euo pipefail
ios_dir=$(cd "$(dirname "$0")/.." && pwd)
kog_root=$(cd "$ios_dir/.." && pwd)
acorn=${ACORN_DIR:-$(cd "$kog_root/../acorn" && pwd)}
# Strip host /etc/profiles paths not mounted inside the Nix FHS env (breaks mGBA pandoc detection).
PATH=$(tr ':' '\n' <<<"$PATH" | grep -v '^/etc/profiles/' | paste -sd: -)
export PATH="$acorn/scripts/apple-shims:$PATH"
platform=${ACORN_PLATFORM:-device}
case $platform in
  device) triple=aarch64-apple-ios; plat=iPhoneOS; clang_target=arm64-apple-ios18.0 ;;
  simulator) triple=aarch64-apple-ios-sim; plat=iPhoneSimulator; clang_target=arm64-apple-ios18.0-simulator ;;
  *) echo "build-rust: ACORN_PLATFORM is device or simulator" >&2; exit 2 ;;
esac
tv=${triple//-/_}
TV=$(tr '[:lower:]' '[:upper:]' <<<"$tv")
sdk=$(ls -d "$HOME"/.swiftpm/swift-sdks/darwin.artifactbundle/Developer/Platforms/$plat.platform/Developer/SDKs/$plat[0-9]*.sdk | sort -V | tail -1)
[[ -d $sdk ]] || { echo "build-rust: no $plat SDK (run acorn/scripts/xtool setup)" >&2; exit 1; }

export IPHONEOS_DEPLOYMENT_TARGET=18.0
export SDKROOT=$sdk
export "CC_$tv=apple-clang"
export "CFLAGS_$tv=--target=$clang_target -isysroot $sdk"
export "CXX_$tv=apple-clang++"
export "CXXFLAGS_$tv=--target=$clang_target -isysroot $sdk"
export "AR_$tv=llvm-ar"
export "CARGO_TARGET_${TV}_LINKER=clang"

kog_build=$ios_dir/.native-build/$platform
if [[ ${KOG_NATIVE:-} == 1 || ! -f $kog_build/prefix/lib/libavcodec.a || ! -f $kog_build/prefix/lib/libkog_twosf_embedded.a ]]; then
  NATIVE_JOBS=${NATIVE_JOBS:-12} "$ios_dir/native/build.sh" "$platform"
fi

art="$ios_dir/Sources/KogApp/Resources/KogArt"
mkdir -p "$art"
for png in "$ios_dir"/Kog/Assets.xcassets/*.imageset/*.png; do
  cmp -s "$png" "$art/$(basename "$png")" || cp "$png" "$art/"
done
cmp -s "$kog_root/qml/fonts/spleen-6x12.otf" "$art/spleen-6x12.otf" || cp "$kog_root/qml/fonts/spleen-6x12.otf" "$art/"

cd "$kog_root"
KOG_IOS_NATIVE_LIB_DIR="$kog_build/prefix/lib" \
CMAKE_TOOLCHAIN_FILE="$kog_build/ios.toolchain.cmake" \
CMAKE_GENERATOR=Ninja \
PKG_CONFIG_LIBDIR="$kog_build/prefix/lib/pkgconfig" \
PKG_CONFIG_ALLOW_CROSS=1 \
  cargo rustc --release --target "$triple" -p kog-ios-audio --lib --crate-type staticlib
echo "build-rust: $(du -h "target/$triple/release/libkog_ios_audio.a" | cut -f1) libkog_ios_audio.a ($platform)"
