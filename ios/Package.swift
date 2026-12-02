// swift-tools-version: 6.0
// Kog's iOS frontend as a Swift package, for apps that host it (acorn, the
// "folder" app that bundles Ben's apps into one install). The standalone Kog
// app still builds from project.yml with Xcode; this package leaves out its
// @main entry, Info.plist and asset catalog (the host supplies the art).
//
// The host links Kog's Rust and native libraries itself (kog-ios-audio and
// the C decoders from native/build.sh).

import PackageDescription

let package = Package(
    name: "KogUI",
    platforms: [.iOS(.v18)],
    products: [
        .library(name: "KogUI", targets: ["KogUI"]),
    ],
    targets: [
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
