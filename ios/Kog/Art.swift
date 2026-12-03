import SwiftUI
import UIKit

/// Cover art for songs, playlists and mixes. Server songs use the server's
/// cover thumbnails (`/api/art/thumb` names one, `/api/art/thumbs/<name>` is
/// the picture); names are content hashes, so pictures are kept on disk for
/// good. Songs on the phone read their own embedded art. Everything is
/// remembered in memory so a list that redraws shows covers at once.
@MainActor
final class ArtCache {
    static let shared = ArtCache()

    private let images = NSCache<NSString, UIImage>()
    /// Song key → thumbnail name ("" = the song has no cover).
    private var names = [String: String]()
    private var loading = [String: Task<UIImage?, Never>]()
    private let folder: URL = {
        let caches = FileManager.default.urls(for: .cachesDirectory, in: .userDomainMask)[0]
        let url = caches.appendingPathComponent("Kog Covers", isDirectory: true)
        try? FileManager.default.createDirectory(at: url, withIntermediateDirectories: true)
        return url
    }()

    private init() { images.countLimit = 600 }

    /// Covers are fetched a few at a time, so a screen of rows doesn't
    /// compete with the audio stream (on the phone and on the server).
    private var running = 0
    private var waiting = [CheckedContinuation<Void, Never>]()
    private func acquire() async {
        if running < 3 { running += 1; return }
        await withCheckedContinuation { waiting.append($0) }
    }
    private func release() {
        if waiting.isEmpty { running -= 1 } else { waiting.removeFirst().resume() }
    }

    private func key(_ track: Track, large: Bool) -> String {
        // Songs of one album share a cover; the server answers per song.
        "\(large ? "L" : "S")|\(track.kind)|\(track.path)|\(track.kind == "archive" ? track.entry : "")"
    }

    /// The picture if it's already in memory (no flash of the placeholder).
    func cached(_ track: Track, large: Bool = false) -> UIImage? {
        if track.isDevice { return images.object(forKey: key(track, large: false) as NSString) }
        let songKey = key(track, large: large)
        if let name = names[songKey], !name.isEmpty { return images.object(forKey: name as NSString) }
        return nil
    }

    func cached(named name: String) -> UIImage? { images.object(forKey: name as NSString) }

    func image(for track: Track, api: KogAPI, large: Bool = false) async -> UIImage? {
        if let image = cached(track, large: large) { return image }
        if track.kind == "remote" { return nil }
        let songKey = key(track, large: track.isDevice ? false : large)
        if let name = names[songKey], name.isEmpty { return nil }
        if let running = loading[songKey] { return await running.value }
        let task = Task<UIImage?, Never> { [weak self] in
            guard let self else { return nil }
            if track.isDevice { return await self.deviceArt(track, key: songKey) }
            await self.acquire()
            defer { self.release() }
            return await self.serverArt(track, api: api, key: songKey, large: large)
        }
        loading[songKey] = task
        // A row scrolled away stops its lookup (it would wait behind newer ones).
        let image = await withTaskCancellationHandler { await task.value } onCancel: { task.cancel() }
        if loading[songKey] == task { loading[songKey] = nil }
        return image
    }

    func image(named name: String, api: KogAPI) async -> UIImage? {
        if let image = images.object(forKey: name as NSString) { return image }
        if let running = loading["N|" + name] { return await running.value }
        let task = Task<UIImage?, Never> { [weak self] in await self?.picture(name, api: api) }
        loading["N|" + name] = task
        let image = await task.value
        loading["N|" + name] = nil
        return image
    }

    private func serverArt(_ track: Track, api: KogAPI, key songKey: String, large: Bool) async -> UIImage? {
        // 202 = the server is still looking; it usually knows within seconds.
        for attempt in 0..<8 {
            guard !Task.isCancelled else { return nil }
            switch try? await api.thumb(track, large: large) {
            case .image(let name)?:
                names[songKey] = name
                return await picture(name, api: api)
            case .pending?:
                try? await Task.sleep(for: .milliseconds(attempt < 3 ? 700 : 1500))
            case .missing?:
                names[songKey] = ""
                return nil
            case nil:
                return nil
            }
        }
        return nil
    }

    private func picture(_ name: String, api: KogAPI) async -> UIImage? {
        let file = folder.appendingPathComponent(name)
        let data: Data
        if let saved = await Task.detached(priority: .utility, operation: { try? Data(contentsOf: file) }).value {
            data = saved
        } else {
            guard let fetched = try? await api.thumbImage(name) else { return nil }
            data = fetched
            Task.detached(priority: .background) { try? fetched.write(to: file, options: .atomic) }
        }
        guard let image = await Self.decode(data) else { return nil }
        images.setObject(image, forKey: name as NSString)
        return image
    }

    private func deviceArt(_ track: Track, key songKey: String) async -> UIImage? {
        #if KOG_NATIVE_AUDIO
        let path = track.path
        let data = await Task.detached(priority: .utility) { NativeAudioCatalog.artwork(path: path) }.value
        guard let data, let image = await Self.decode(data) else { names[songKey] = ""; return nil }
        images.setObject(image, forKey: songKey as NSString)
        return image
        #else
        return nil
        #endif
    }

    /// Decoded off the main thread, ready to draw.
    private static func decode(_ data: Data) async -> UIImage? {
        await Task.detached(priority: .utility) {
            guard let image = UIImage(data: data) else { return nil }
            return image.preparingForDisplay() ?? image
        }.value
    }
}

/// A song's cover, or its format's icon on a tile while there is none.
struct CoverArt: View {
    @EnvironmentObject private var store: KogStore
    let track: Track
    var size: CGFloat = 44
    var radius: CGFloat = 6
    var large = false
    @State private var image: UIImage?

    var body: some View {
        ZStack {
            if let shown = image ?? ArtCache.shared.cached(track, large: large) {
                Image(uiImage: shown).resizable().scaledToFill()
            } else {
                Rectangle().fill(Palette.raised)
                FormatIcon(track: track, side: max(16, size * 0.5))
            }
        }
        .frame(width: size, height: size)
        .clipShape(RoundedRectangle(cornerRadius: radius, style: .continuous))
        .task(id: track.id) {
            image = await ArtCache.shared.image(for: track, api: store.api, large: large)
        }
    }
}

/// A large square cover that fills its width (Now Playing, album pages).
struct LargeCover: View {
    @EnvironmentObject private var store: KogStore
    let track: Track
    @State private var image: UIImage?

    var body: some View {
        Color.clear.aspectRatio(1, contentMode: .fit)
            .overlay {
                if let shown = image ?? ArtCache.shared.cached(track, large: true) ?? ArtCache.shared.cached(track) {
                    // The whole cover (box art is rarely square), over a
                    // blurred copy of itself filling the square.
                    ZStack {
                        Image(uiImage: shown).resizable().scaledToFill().blur(radius: 24).opacity(0.6)
                        Image(uiImage: shown).resizable().scaledToFit()
                    }
                } else {
                    ZStack {
                        LinearGradient(colors: [Palette.raised, Palette.panel], startPoint: .topLeading, endPoint: .bottomTrailing)
                        FormatIcon(track: track, side: 96).opacity(0.85)
                    }
                }
            }
            .clipShape(RoundedRectangle(cornerRadius: 14, style: .continuous))
            .task(id: track.id) {
                if image == nil { image = ArtCache.shared.cached(track) }
                if let large = await ArtCache.shared.image(for: track, api: store.api, large: true) { image = large }
            }
    }
}

/// A picture by thumbnail name (playlist tiles).
struct NamedThumb: View {
    @EnvironmentObject private var store: KogStore
    let name: String
    @State private var image: UIImage?

    var body: some View {
        ZStack {
            Rectangle().fill(Palette.raised)
            if let shown = image ?? ArtCache.shared.cached(named: name) {
                Image(uiImage: shown).resizable().scaledToFill()
            }
        }
        .clipped()
        .task(id: name) { image = await ArtCache.shared.image(named: name, api: store.api) }
    }
}

/// Four covers in a square (or one when there's only one), like the
/// desktop's playlist and mix tiles.
struct CoverCollage: View {
    var tracks: [Track] = []
    var names: [String] = []
    var symbol = "music.note.list"
    var tint = Palette.accent

    var body: some View {
        Color.clear.aspectRatio(1, contentMode: .fit)
            .overlay {
                GeometryReader { geometry in
                    let side = geometry.size.width
                    let count = names.isEmpty ? tracks.count : names.count
                    if count == 0 {
                        ZStack {
                            LinearGradient(colors: [tint.opacity(0.75), tint.opacity(0.25)], startPoint: .topLeading, endPoint: .bottomTrailing)
                            Image(systemName: symbol).font(.system(size: side * 0.32, weight: .semibold)).foregroundStyle(.white.opacity(0.9))
                        }
                    } else if count < 4 {
                        cell(0, side: side)
                    } else {
                        VStack(spacing: 0) {
                            HStack(spacing: 0) { cell(0, side: side / 2); cell(1, side: side / 2) }
                            HStack(spacing: 0) { cell(2, side: side / 2); cell(3, side: side / 2) }
                        }
                    }
                }
            }
            .clipShape(RoundedRectangle(cornerRadius: 10, style: .continuous))
    }

    @ViewBuilder private func cell(_ index: Int, side: CGFloat) -> some View {
        if names.isEmpty { CoverArt(track: tracks[index], size: side, radius: 0) }
        else { NamedThumb(name: names[index]).frame(width: side, height: side) }
    }
}
