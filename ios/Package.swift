// swift-tools-version: 6.0
// Kog's iOS frontend as a Swift package:
// - `KogUI`: hosted UI library imported by Acorn
// - `Kog`: standalone installable iOS app (selected by xtool.yml `product: Kog`)
// The standalone Xcode project (project.yml) continues to work unchanged.

import PackageDescription

let simulator = Context.environment["ACORN_PLATFORM"] == "simulator"
let rustLib = Context.packageDirectory + "/../target/" + (simulator ? "aarch64-apple-ios-sim" : "aarch64-apple-ios") + "/release"
let kogNative = Context.packageDirectory + "/.native-build/" + (simulator ? "simulator" : "device") + "/prefix/lib"
let kogLibs = """
    kog_sc55_embedded kog_sc55_core kog_syntrax_embedded kog_syntrax_core kog_sfm_embedded kog_sfm_core \
    kog_snsf_embedded kog_ares_snsf kog_snsf_psflib kog_psf2_embedded kog_psf2_play_core PlayCore Framework_Http \
    app_shared CodeGen Framework libzstd_zlibwrapper_static xxhash chdr-static zstd lzma kog_twosf_embedded core \
    teakra kog_twosf_psflib kog_twosf_platform bz2 archive kog_liblzma kog_zstd lz4 avformat avcodec avutil \
    swresample c++ z iconv
    """.split(whereSeparator: { $0 == " " || $0 == "\\" || $0 == "\n" }).map(String.init)

let package = Package(
    name: "KogUI",
    platforms: [.iOS(.v18)],
    products: [
        .library(name: "Kog", targets: ["KogApp"]),
        .library(name: "KogUI", targets: ["KogUI"]),
    ],
    targets: [
        .target(
            name: "KogApp",
            dependencies: ["KogUI"],
            path: "Sources/KogApp",
            resources: [.copy("Resources/KogArt")],
            swiftSettings: [.swiftLanguageMode(.v5)],
            linkerSettings: [
                .unsafeFlags(["-L", rustLib, "-L", kogNative]),
                .linkedLibrary("kog_ios_audio"),
                .linkedFramework("Security"),
                .linkedFramework("CoreFoundation"),
                .linkedFramework("AudioToolbox"),
                .linkedFramework("CoreAudio"),
                .linkedFramework("VideoToolbox"),
            ] + kogLibs.map { .linkedLibrary($0) }
        ),
        .target(
            name: "KogUI",
            path: "Kog",
            // The art comes from the host (KogHost.image): SwiftPM hands any
            // .xcassets to Xcode's actool, even to copy it.
            exclude: ["KogApp.swift", "Info.plist", "KogAudio.h", "DeviceVerification.swift", "Assets.xcassets"],
            swiftSettings: [
                .swiftLanguageMode(.v5),
                .define("KOG_NATIVE_AUDIO"),
                .define("KOG_HOSTED"),
            ]
        ),
    ]
)
