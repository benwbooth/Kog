import SwiftUI

/// The desktop's Home tab: the server's mixes (Daily Mixes, Discover Weekly,
/// albums you haven't played, …) as shelves of cover tiles.
struct HomeView: View {
    @EnvironmentObject private var store: KogStore

    var body: some View {
        ScrollView {
            LazyVStack(alignment: .leading, spacing: 26) {
                if let home = store.home, !home.sections.isEmpty {
                    if let current = store.current { nowPlayingCard(current) }
                    ForEach(home.sections) { section in
                        shelf(section)
                    }
                    if home.thin {
                        Text("Mixes get better as you listen. Kog learns from what you play on any device.")
                            .font(.footnote).foregroundStyle(Palette.muted).padding(.horizontal, 16)
                    }
                } else if store.homeLoading {
                    ProgressView("Loading your mixes…").frame(maxWidth: .infinity).padding(.top, 120)
                } else if store.server.isEmpty {
                    ContentUnavailableView("Connect to Kog", systemImage: "server.rack",
                                           description: Text("Home shows mixes made from your Kog server's library. Add your server in Settings."))
                        .padding(.top, 60)
                } else {
                    ContentUnavailableView {
                        Label("No Mixes Yet", systemImage: "sparkles")
                    } description: {
                        Text("Kog makes mixes once it has read some of your library and seen what you play.")
                    } actions: {
                        Button("Make Mixes Now") { Task { await store.loadHome(refresh: true) } }.buttonStyle(.borderedProminent)
                    }.padding(.top, 60)
                }
            }
            .padding(.vertical, 12)
        }
        .background(Palette.window)
        .navigationTitle(greeting)
        .refreshable { await store.loadHome(refresh: false) }
        .task { if store.home == nil { await store.loadHome() } }
    }

    private var greeting: String {
        switch Calendar.current.component(.hour, from: Date()) {
        case 5..<12: return "Good Morning"
        case 12..<18: return "Good Afternoon"
        default: return "Good Evening"
        }
    }

    private func nowPlayingCard(_ track: Track) -> some View {
        HStack(spacing: 12) {
            CoverArt(track: track, size: 56, radius: 8)
            VStack(alignment: .leading, spacing: 2) {
                Text(store.playing ? "PLAYING" : "PAUSED").font(.caption2.weight(.bold)).foregroundStyle(Palette.accent)
                Text(track.label).font(.headline).lineLimit(1)
                Text(track.detail.isEmpty ? FormatName.of(track) : track.detail).font(.caption).foregroundStyle(Palette.muted).lineLimit(1)
            }
            Spacer(minLength: 0)
            Button { store.togglePlayback() } label: {
                Image(systemName: store.playing ? "pause.fill" : "play.fill").font(.title3)
                    .frame(width: 44, height: 44).background(Palette.accent.opacity(0.2), in: Circle())
            }.accessibilityLabel(store.playing ? "Pause" : "Play")
        }
        .padding(12)
        .background(Palette.panel, in: RoundedRectangle(cornerRadius: 14, style: .continuous))
        .padding(.horizontal, 16)
    }

    private func shelf(_ section: HomeSection) -> some View {
        VStack(alignment: .leading, spacing: 10) {
            Text(section.title).font(.title2.bold()).padding(.horizontal, 16)
            ScrollView(.horizontal, showsIndicators: false) {
                LazyHStack(alignment: .top, spacing: 14) {
                    ForEach(section.mixes) { mix in
                        NavigationLink(value: KogRoute.mix(mix)) { MixCard(mix: mix, wide: section.id == "made") }
                            .buttonStyle(.plain)
                            .contextMenu {
                                Button("Play", systemImage: "play.fill") { store.playMix(mix.songs) }
                                Button("Shuffle", systemImage: "shuffle") { store.playMix(mix.songs, shuffle: true) }
                                Button("Add to Queue", systemImage: "text.badge.plus") { store.add(mix.songs) }
                            }
                    }
                }
                .padding(.horizontal, 16)
            }
            .scrollClipDisabled()
        }
    }
}

private struct MixCard: View {
    let mix: HomeMix
    var wide = false

    var body: some View {
        let side: CGFloat = wide ? 168 : 140
        VStack(alignment: .leading, spacing: 6) {
            CoverCollage(tracks: mix.coverSongs, symbol: symbol)
                .frame(width: side, height: side)
                .shadow(color: .black.opacity(0.35), radius: 6, y: 3)
            Text(mix.title).font(.subheadline.weight(.semibold)).foregroundStyle(.white).lineLimit(1)
            Text(mix.subtitle.isEmpty ? "\(mix.songs.count) songs" : mix.subtitle)
                .font(.caption).foregroundStyle(Palette.muted).lineLimit(2).multilineTextAlignment(.leading)
        }
        .frame(width: side, alignment: .leading)
    }

    private var symbol: String {
        switch mix.kind {
        case "weekly": return "sparkles"
        case "album": return "square.stack"
        case "artist": return "person.fill"
        case "year": return "calendar"
        case "new": return "plus.circle.fill"
        default: return "music.note.list"
        }
    }
}

/// A short name for a song's format when it has no tags ("NSF", "SPC").
enum FormatName {
    static func of(_ track: Track) -> String {
        let name = track.entry.isEmpty ? (track.name.isEmpty ? track.path : track.name) : track.entry
        return URL(fileURLWithPath: name).pathExtension.uppercased()
    }
}

// MARK: Song lists (mixes, albums, playlists)

/// One song in a list: its cover, title, artist and album, length.
struct SongRow: View {
    @EnvironmentObject private var store: KogStore
    let track: Track
    var number: Int?
    var showArt = true

    var body: some View {
        HStack(spacing: 12) {
            if let number {
                Text("\(number)").font(.subheadline.monospacedDigit()).foregroundStyle(Palette.muted).frame(minWidth: 22)
            }
            if showArt { CoverArt(track: track, size: 46) }
            VStack(alignment: .leading, spacing: 2) {
                Text(track.label).font(.body).foregroundStyle(isCurrent ? Palette.accent : .white).lineLimit(1)
                Text(subtitle).font(.caption).foregroundStyle(Palette.muted).lineLimit(1)
            }
            .frame(maxWidth: .infinity, alignment: .leading)
            if store.isStarred(track) { Image(systemName: "star.fill").font(.caption2).foregroundStyle(.yellow) }
            if track.duration > 0 {
                Text(clock(track.duration)).font(.caption.monospacedDigit()).foregroundStyle(Palette.muted)
            }
        }
        .contentShape(.rect)
    }

    private var isCurrent: Bool { store.current.map { $0.id == track.id } ?? false }
    private var subtitle: String {
        let parts = [track.artist, track.album].filter { !$0.isEmpty }
        return parts.isEmpty ? FormatName.of(track) : parts.joined(separator: " · ")
    }
}

func clock(_ milliseconds: Int64) -> String {
    let seconds = Int(milliseconds / 1000)
    return seconds >= 3600 ? String(format: "%d:%02d:%02d", seconds / 3600, seconds / 60 % 60, seconds % 60)
                           : String(format: "%d:%02d", seconds / 60, seconds % 60)
}

/// Header of a song list page: cover, title, details, Play and Shuffle.
private struct CollectionHeader<Cover: View>: View {
    let title: String
    let subtitle: String
    let detail: String
    let cover: Cover
    let play: () -> Void
    let shuffle: () -> Void

    var body: some View {
        VStack(spacing: 14) {
            cover.frame(width: 230, height: 230).shadow(color: .black.opacity(0.45), radius: 16, y: 8)
            VStack(spacing: 4) {
                Text(title).font(.title2.bold()).multilineTextAlignment(.center)
                if !subtitle.isEmpty {
                    Text(subtitle).font(.subheadline).foregroundStyle(Palette.accent).multilineTextAlignment(.center).lineLimit(2)
                }
                Text(detail).font(.caption).foregroundStyle(Palette.muted)
            }
            HStack(spacing: 12) {
                Button(action: play) { Label("Play", systemImage: "play.fill").frame(maxWidth: .infinity, minHeight: 34) }
                Button(action: shuffle) { Label("Shuffle", systemImage: "shuffle").frame(maxWidth: .infinity, minHeight: 34) }
            }
            .buttonStyle(.bordered).tint(Palette.accent).font(.headline)
        }
        .padding(.horizontal, 20).padding(.vertical, 8)
        .frame(maxWidth: .infinity)
    }
}

/// The context menu every song list shares.
struct SongMenu: View {
    @EnvironmentObject private var store: KogStore
    let track: Track
    let showDetails: (Track) -> Void

    var body: some View {
        Button("Play", systemImage: "play.fill") { store.add([track], play: true) }
        Button("Add to Queue", systemImage: "text.badge.plus") { store.add([track]) }
        if !track.album.isEmpty && !track.isDevice {
            Button("Go to Album", systemImage: "square.stack") {
                store.route = .album(name: track.album, artist: track.metadata["albumArtist"] ?? "")
            }
        }
        Button(store.isStarred(track) ? "Remove from Favorites" : "Add to Favorites", systemImage: store.isStarred(track) ? "star.slash" : "star") {
            Task { await store.toggleStar(track) }
        }
        if !track.isDevice && (track.kind == "local" || track.kind == "archive") {
            Button("Save to iPhone", systemImage: "square.and.arrow.down") { Task { await store.saveFromServer(track) } }
        }
        Button("Details", systemImage: "info.circle") { showDetails(track) }
    }
}

struct MixView: View {
    @EnvironmentObject private var store: KogStore
    let mix: HomeMix
    let showDetails: (Track) -> Void
    @State private var showSave = false

    var body: some View {
        List {
            CollectionHeader(title: mix.title, subtitle: mix.subtitle,
                             detail: "\(mix.songs.count) songs · \(formatLength(milliseconds: mix.length))",
                             cover: CoverCollage(tracks: mix.coverSongs),
                             play: { store.playMix(mix.songs) }, shuffle: { store.playMix(mix.songs, shuffle: true) })
                .listRowBackground(Color.clear).listRowSeparator(.hidden)
            ForEach(Array(mix.songs.enumerated()), id: \.offset) { index, song in
                Button { store.playMix(mix.songs, start: index) } label: { SongRow(track: song) }
                    .buttonStyle(.plain)
                    .listRowBackground(Palette.window)
                    .contextMenu { SongMenu(track: song, showDetails: showDetails) }
            }
        }
        .listStyle(.plain).scrollContentBackground(.hidden).background(Palette.window)
        .navigationTitle(mix.title).navigationBarTitleDisplayMode(.inline)
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) {
                Menu {
                    Button("Add to Queue", systemImage: "text.badge.plus") { store.add(mix.songs) }
                    Button("Save as Playlist", systemImage: "square.and.arrow.down") { showSave = true }
                } label: { Image(systemName: "ellipsis.circle") }
            }
        }
        .sheet(isPresented: $showSave) { AddToPlaylistView(tracks: mix.songs) }
    }
}

struct AlbumView: View {
    @EnvironmentObject private var store: KogStore
    let name: String
    let artist: String
    let showDetails: (Track) -> Void
    @State private var album: KogAlbum?
    @State private var loaded = false

    var body: some View {
        List {
            if let album {
                CollectionHeader(title: album.album, subtitle: album.artist,
                                 detail: ([album.year.map(String.init)].compactMap { $0 } + ["\(album.songs.count) songs", formatLength(milliseconds: album.lengthMs)]).joined(separator: " · "),
                                 cover: Group { if let first = album.songs.first { LargeCover(track: first) } else { CoverCollage() } },
                                 play: { store.playMix(album.songs) }, shuffle: { store.playMix(album.songs, shuffle: true) })
                    .listRowBackground(Color.clear).listRowSeparator(.hidden)
                ForEach(Array(album.songs.enumerated()), id: \.offset) { index, song in
                    Button { store.playMix(album.songs, start: index) } label: { SongRow(track: song, number: index + 1, showArt: false) }
                        .buttonStyle(.plain)
                        .listRowBackground(Palette.window)
                        .contextMenu { SongMenu(track: song, showDetails: showDetails) }
                }
            } else if loaded {
                ContentUnavailableView("Album not found", systemImage: "square.stack")
            } else {
                ProgressView().frame(maxWidth: .infinity).padding(.top, 80).listRowBackground(Color.clear)
            }
        }
        .listStyle(.plain).scrollContentBackground(.hidden).background(Palette.window)
        .navigationTitle(name).navigationBarTitleDisplayMode(.inline)
        .task { if album == nil { album = await store.album(name, artist: artist); loaded = true } }
    }
}

struct PlaylistView: View {
    @EnvironmentObject private var store: KogStore
    let playlist: SavedPlaylist
    let onDevice: Bool
    let showDetails: (Track) -> Void
    let openInQueue: () -> Void
    let rename: () -> Void
    let delete: () -> Void
    let export: () -> Void
    @State private var tracks: [Track]?
    @State private var filter = ""

    private var api: KogAPI { onDevice ? store.deviceAPI : store.api }
    private var shown: [(Int, Track)] {
        let all = Array((tracks ?? []).enumerated())
        guard !filter.isEmpty else { return all }
        return all.filter { "\($0.1.label) \($0.1.artist) \($0.1.album)".localizedCaseInsensitiveContains(filter) }
    }

    var body: some View {
        List {
            CollectionHeader(title: playlist.name, subtitle: playlist.id == 0 ? "Your starred songs" : "",
                             detail: "\(tracks?.count ?? playlist.entryCount) songs" + (tracks.map { " · " + formatLength(milliseconds: $0.reduce(0) { $0 + $1.duration }) } ?? ""),
                             cover: CoverCollage(names: onDevice ? [] : store.playlistCovers[playlist.id] ?? [],
                                                 symbol: playlist.id == 0 ? "star.fill" : "music.note.list",
                                                 tint: playlist.id == 0 ? .yellow : Palette.accent),
                             play: { if let tracks { store.playMix(tracks) } },
                             shuffle: { if let tracks { store.playMix(tracks, shuffle: true) } })
                .listRowBackground(Color.clear).listRowSeparator(.hidden)
            if let tracks {
                ForEach(shown, id: \.0) { index, song in
                    Button { store.playMix(tracks, start: index) } label: { SongRow(track: song) }
                        .buttonStyle(.plain)
                        .listRowBackground(Palette.window)
                        .contextMenu { SongMenu(track: song, showDetails: showDetails) }
                }
                .onDelete(perform: filter.isEmpty ? remove : nil)
            } else {
                ProgressView().frame(maxWidth: .infinity).padding(.top, 40).listRowBackground(Color.clear)
            }
        }
        .listStyle(.plain).scrollContentBackground(.hidden).background(Palette.window)
        .searchable(text: $filter, prompt: "Find in playlist")
        .navigationTitle(playlist.name).navigationBarTitleDisplayMode(.inline)
        .toolbar {
            ToolbarItem(placement: .topBarTrailing) {
                Menu {
                    Button("Add to Queue", systemImage: "text.badge.plus") { if let tracks { store.add(tracks) } }
                    Button("Edit in Queue Tab", systemImage: "rectangle.stack") { openInQueue() }
                    Button("Export M3U…", systemImage: "square.and.arrow.up") { export() }
                    if playlist.id > 0 {
                        Button("Add Play Queue", systemImage: "text.badge.plus") {
                            Task { await store.appendToPlaylist(playlist, tracks: store.queue); await load() }
                        }
                        Button("Duplicate", systemImage: "doc.on.doc") { Task { await store.duplicatePlaylist(playlist) } }
                        Button("Remove Missing Files", systemImage: "doc.badge.ellipsis") { Task { await store.prunePlaylist(playlist); await load() } }
                        Button("Rename…", systemImage: "pencil") { rename() }
                        Button("Delete", systemImage: "trash", role: .destructive) { delete() }
                    }
                } label: { Image(systemName: "ellipsis.circle") }
            }
        }
        .refreshable { await load() }
        .task { if tracks == nil { await load() } }
    }

    private func load() async {
        do { tracks = try await api.playlist(playlist.id) }
        catch { store.error = error.localizedDescription; tracks = tracks ?? [] }
    }

    private func remove(_ offsets: IndexSet) {
        guard var current = tracks else { return }
        let removed = offsets.map { current[$0] }
        current.remove(atOffsets: offsets)
        tracks = current
        Task {
            do {
                if playlist.id == 0 { for track in removed where store.isStarred(track) { await store.toggleStar(track) } }
                else { try await api.replacePlaylist(playlist.id, tracks: current) }
                await store.loadPlaylists()
            } catch { store.error = error.localizedDescription; await load() }
        }
    }
}

// MARK: Mini player

struct MiniPlayer: View {
    @EnvironmentObject private var store: KogStore
    let open: () -> Void

    var body: some View {
        if let track = store.current {
            HStack(spacing: 10) {
                CoverArt(track: track, size: 34, radius: 6)
                VStack(alignment: .leading, spacing: 0) {
                    Text(track.label).font(.subheadline.weight(.medium)).lineLimit(1)
                    Text(track.detail.isEmpty ? FormatName.of(track) : track.detail).font(.caption).foregroundStyle(.secondary).lineLimit(1)
                }
                Spacer(minLength: 0)
                Button { store.togglePlayback() } label: {
                    Image(systemName: store.playing ? "pause.fill" : "play.fill").font(.title3).frame(width: 40, height: 40)
                }.accessibilityLabel(store.playing ? "Pause" : "Play")
                Button { store.next() } label: { Image(systemName: "forward.fill").font(.title3).frame(width: 40, height: 40) }
                    .accessibilityLabel("Next")
            }
            .foregroundStyle(.white)
            .padding(.horizontal, 12)
            .contentShape(.rect)
            .onTapGesture(perform: open)
        }
    }
}

/// iOS 26's tab bar accessory where there is one.
struct MiniPlayerAccessory: ViewModifier {
    @EnvironmentObject private var store: KogStore
    let open: () -> Void
    func body(content: Content) -> some View {
        if #available(iOS 26.1, *) {
            content.tabViewBottomAccessory(isEnabled: store.current != nil) { MiniPlayer(open: open) }
        } else {
            content
        }
    }
}

/// Older iOS: the mini player sits above each tab's content.
struct MiniPlayerInset: ViewModifier {
    @EnvironmentObject private var store: KogStore
    let open: () -> Void
    func body(content: Content) -> some View {
        if #available(iOS 26.1, *) {
            content
        } else {
            content.safeAreaInset(edge: .bottom) {
                if store.current != nil {
                    MiniPlayer(open: open).frame(height: 56)
                        .background(.regularMaterial, in: RoundedRectangle(cornerRadius: 14, style: .continuous))
                        .padding(.horizontal, 10).padding(.bottom, 4)
                }
            }
        }
    }
}

/// One line of text that scrolls when it doesn't fit (the full player's
/// title, like Apple Music's): waits, scrolls through, starts over.
struct Marquee: View {
    let text: String
    var font: Font = .body
    var speed: Double = 32
    @State private var textWidth: CGFloat = 0
    @State private var boxWidth: CGFloat = 0
    @State private var start = Date()
    private let gap: CGFloat = 40
    private let pause: Double = 2.5

    var body: some View {
        let overflow = textWidth > boxWidth + 1 && boxWidth > 0
        // Sized like an ordinary one-line label (never wider than offered:
        // a fixed-size one here made the whole player wider than the screen).
        Text(text).font(font).lineLimit(1).hidden()
            .frame(maxWidth: .infinity, alignment: .leading)
            .overlay(alignment: .leading) {
                GeometryReader { box in
                    TimelineView(.animation(paused: !overflow)) { timeline in
                        let cycle = Double(textWidth + gap) / speed
                        let t = timeline.date.timeIntervalSince(start).truncatingRemainder(dividingBy: cycle + pause)
                        let offset = overflow ? -CGFloat(max(0, t - pause) * speed) : 0
                        HStack(spacing: gap) {
                            Text(text).font(font).lineLimit(1).fixedSize()
                            if overflow { Text(text).font(font).lineLimit(1).fixedSize() }
                        }
                        .offset(x: offset)
                    }
                    .onAppear { boxWidth = box.size.width }
                    .onChange(of: box.size.width) { _, width in boxWidth = width }
                }
                .clipped()
                .mask {
                    if overflow {
                        LinearGradient(stops: [.init(color: .clear, location: 0), .init(color: .black, location: 0.04),
                                               .init(color: .black, location: 0.92), .init(color: .clear, location: 1)],
                                       startPoint: .leading, endPoint: .trailing)
                    } else { Rectangle() }
                }
            }
            .background {
                Text(text).font(font).lineLimit(1).fixedSize().hidden()
                    .background(GeometryReader { measured in
                        Color.clear.onAppear { textWidth = measured.size.width }
                            .onChange(of: measured.size.width) { _, width in textWidth = width }
                    })
            }
            .onChange(of: text) { _, _ in start = Date() }
            .accessibilityElement().accessibilityLabel(text)
    }
}
