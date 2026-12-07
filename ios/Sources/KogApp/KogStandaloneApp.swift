import CoreText
import KogUI
import SwiftUI
import UIKit

@main
struct KogStandaloneApp: App {
    init() {
        KogHost.defaultServer = "https://kog.benwbooth-nixos.duckdns.org"
        if let font = Bundle.module.url(forResource: "spleen-6x12", withExtension: "otf", subdirectory: "KogArt") {
            CTFontManagerRegisterFontsForURL(font as CFURL, .process, nil)
        }
        KogHost.image = { name in
            Bundle.module.path(forResource: name, ofType: "png", inDirectory: "KogArt").flatMap(UIImage.init(contentsOfFile:))
        }
    }

    var body: some Scene {
        WindowGroup {
            KogSectionView()
        }
    }
}
