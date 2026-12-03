import SwiftUI
import UIKit

/// Kog inside another app (acorn): the whole frontend as one view, and the
/// few hooks the host needs to share one audio session between its apps.
/// The standalone Kog app doesn't use this.
@MainActor
public enum KogHost {
    /// Called right before Kog starts playing, so the host can pause
    /// whatever else it was playing.
    public static var willStartPlayback: (() -> Void)?
    weak static var store: KogStore?
    /// A button at the start of Kog's header that leaves Kog (acorn's
    /// "‹ Acorn", back to its folder).
    public static var homeButton: (() -> AnyView)?
    /// Kog's art by asset name ("kog_format_nes"), from the host's bundle
    /// (the host copies the PNGs from Assets.xcassets).
    public static var image: ((String) -> UIImage?)?
    /// The server to use while Settings has none (the host's own server).
    /// Settings can still change it.
    public static var defaultServer: String?

    /// The host gave the audio to another of its apps.
    public static func pause() {
        if let store, store.playing { store.togglePlayback() }
    }
    public static func play() {
        if let store, !store.playing { store.togglePlayback() }
    }
    public static func next() { store?.next() }
    public static func previous() { store?.previous() }
    public static var isPlaying: Bool { store?.playing ?? false }
}

/// Kog's root view for a host app.
public struct KogSectionView: View {
    @StateObject private var store = KogStore()

    public init() {}

    public var body: some View {
        ContentView()
            .environmentObject(store)
            // Kog is a dark app; only its own views (not the host's window).
            .environment(\.colorScheme, .dark)
            .onAppear { KogHost.store = store }
    }
}

/// Kog's art: the asset catalog in the Kog app, the host's copy when hosted.
@MainActor
enum KogArt {
    /// The host reads its copies from disk: once each, not on every redraw.
    private static var loaded = [String: UIImage]()
    static func image(_ name: String) -> Image {
        #if KOG_HOSTED
        if let ui = loaded[name] { return Image(uiImage: ui) }
        if let ui = KogHost.image?(name) { loaded[name] = ui; return Image(uiImage: ui) }
        #endif
        return Image(name)
    }
}
