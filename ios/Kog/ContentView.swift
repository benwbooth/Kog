import MediaPlayer
import SwiftUI
import UniformTypeIdentifiers

enum Palette {
    static let window = Color(red: 0.106, green: 0.118, blue: 0.125)
    static let panel = Color(red: 0.137, green: 0.153, blue: 0.165)
    static let raised = Color(red: 0.169, green: 0.188, blue: 0.204)
    static let border = Color(red: 0.204, green: 0.224, blue: 0.239)
    static let muted = Color(red: 0.604, green: 0.627, blue: 0.651)
    static let accent = Color(red: 0.239, green: 0.682, blue: 0.914)
}

enum KogTab: Hashable { case home, library, queue, playlists }

/// Pages pushed inside a tab.
enum KogRoute: Hashable {
    case mix(HomeMix)
    case album(name: String, artist: String)
    case playlist(SavedPlaylist, onDevice: Bool)
}

struct ContentView: View {
    @EnvironmentObject private var store: KogStore
    @Environment(\.scenePhase) private var scenePhase
    @State private var tab: KogTab = .home
    @State private var homePath = NavigationPath()
    @State private var playlistPath = NavigationPath()
    @State private var libraryPath = NavigationPath()
    @State private var queuePath = NavigationPath()
    @State private var showSettings = false
    @State private var showPlayer = false
    @State private var showFilePicker = false
    @State private var showFolderPicker = false
    @State private var showSoundfontPicker = false
    @State private var showSc55Picker = false
    @State private var showMt32Picker = false
    @State private var showCreatePlaylist = false
    @State private var newPlaylistName = ""
    @State private var renameTarget: SavedPlaylist?
    @State private var renamedName = ""
    private var deviceMode: Bool { get { store.libraryOnDevice } nonmutating set { store.libraryOnDevice = newValue } }
    @State private var showTreeRootPicker = false
    @State private var pickRootAfterSettings = false
    @State private var pendingPicker = ""
    @State private var detailsTrack: Track?
    @State private var deletingPlaylist: SavedPlaylist?
    @State private var shareURL: URL?
    @State private var showURL = false
    @State private var urlText = ""
    @State private var showAbout = false
    @State private var confirmEditClear = false

    var body: some View {
        withImporters
    }

    private var tabView: some View {
        TabView(selection: $tab) {
            Tab("Home", systemImage: "house.fill", value: KogTab.home) { homeTab }
            Tab("Library", systemImage: "folder.fill", value: KogTab.library) { libraryTab }
            Tab("Queue", systemImage: "list.bullet", value: KogTab.queue) { queueTab }
            Tab("Playlists", systemImage: "music.note.list", value: KogTab.playlists) { playlistsTab }
        }
    }

    private var homeTab: some View {
            NavigationStack(path: $homePath) {
                HomeView()
                    .toolbar { commonToolbar }
                    .navigationDestination(for: KogRoute.self, destination: routeView)
            }
            .modifier(MiniPlayerInset(open: { showPlayer = true }))
    }

    private var libraryTab: some View {
            NavigationStack(path: $libraryPath) {
                library
                    .navigationTitle(deviceMode ? "On This iPhone" : "Library")
                    .navigationBarTitleDisplayMode(.inline)
                    .toolbar { commonToolbar }
                    .navigationDestination(for: KogRoute.self, destination: routeView)
            }
            .modifier(MiniPlayerInset(open: { showPlayer = true }))
    }

    private var queueTab: some View {
            NavigationStack(path: $queuePath) {
                QueueView(openLibrary: { tab = .library }, showDetails: { detailsTrack = $0 })
                    .navigationTitle(store.workspace.active == "queue" ? "Play Queue" : (store.workspace.activeTab?.name ?? "Playlist"))
                    .navigationBarTitleDisplayMode(.inline)
                    .toolbar { commonToolbar }
                    .navigationDestination(for: KogRoute.self, destination: routeView)
            }
            .modifier(MiniPlayerInset(open: { showPlayer = true }))
    }

    private var playlistsTab: some View {
            NavigationStack(path: $playlistPath) {
                playlists
                    .navigationTitle("Playlists")
                    .toolbar {
                        ToolbarItem(placement: .topBarTrailing) {
                            Button { showCreatePlaylist = true } label: { Image(systemName: "plus") }.accessibilityLabel("Create playlist")
                        }
                        commonToolbar
                    }
                    .navigationDestination(for: KogRoute.self, destination: routeView)
            }
            .modifier(MiniPlayerInset(open: { showPlayer = true }))
    }

    private var rooted: some View {
        tabView
        .modifier(MiniPlayerAccessory(open: { showPlayer = true }))
        .onChange(of: store.route) { _, route in
            guard let route else { return }
            store.route = nil
            showPlayer = false
            switch tab {
            case .home: homePath.append(route)
            case .library: libraryPath.append(route)
            case .queue: queuePath.append(route)
            case .playlists: playlistPath.append(route)
            }
        }
        .onChange(of: tab) { _, now in if now == .playlists { Task { await store.loadPlaylists() } } }
        .tint(Palette.accent)
        .overlay(alignment: .top) {
            if let notice = store.downloadNotice {
                Label(notice, systemImage: "checkmark.circle.fill")
                    .font(.subheadline).lineLimit(2)
                    .padding(.horizontal, 14).padding(.vertical, 10)
                    .background(Palette.raised, in: RoundedRectangle(cornerRadius: 12))
                    .padding(.horizontal, 16).padding(.top, 60)
            }
        }
        .task(id: scenePhase) {
            guard scenePhase == .active else { return }
            while !Task.isCancelled {
                await store.checkConnection()
                do { try await Task.sleep(for: .seconds(10)) }
                catch { return }
            }
        }
        .onChange(of: store.signInNeeded, initial: true) { _, needed in
            if needed { store.signInNeeded = false; showSettings = true }
        }
    }

    private var withSheets: some View {
        rooted
        .sheet(isPresented: $showSettings, onDismiss: {
            if pickRootAfterSettings {
                pickRootAfterSettings = false
                showTreeRootPicker = true
            }
            switch pendingPicker {
            case "files": showFilePicker = true
            case "folder": showFolderPicker = true
            case "soundfont": showSoundfontPicker = true
            case "sc55": showSc55Picker = true
            case "mt32": showMt32Picker = true
            default: break
            }
            pendingPicker = ""
        }) { settings }
        .sheet(isPresented: $showTreeRootPicker) {
            NavigationStack { ServerRootPicker(store: store) }
        }
        .fullScreenCover(isPresented: $showPlayer) { NowPlayingView() }
        .sheet(item: $detailsTrack) { TrackDetailsView(track: $0) }
        .sheet(isPresented: Binding(get: { shareURL != nil }, set: { if !$0 { shareURL = nil } })) {
            if let url = shareURL { ShareSheet(items: [url]) }
        }
        .sheet(isPresented: $showAbout) { AboutView() }
        .onOpenURL { url in if url.isFileURL { Task { await store.importFiles([url]); deviceMode = true; tab = .library } } }
        .onAppear {
            if store.server.isEmpty { tab = store.queue.isEmpty ? .library : .queue }
            #if DEBUG
            // Screenshot runs: -kogTab home|library|queue|playlists, -kogPlayer 1.
            switch UserDefaults.standard.string(forKey: "kogTab") {
            case "library": tab = .library
            case "queue": tab = .queue
            case "playlists": tab = .playlists
            case "home": tab = .home
            default: break
            }
            if UserDefaults.standard.bool(forKey: "kogPlayMix") {
                Task {
                    for _ in 0..<40 where store.home == nil { try? await Task.sleep(for: .milliseconds(250)) }
                    if let mix = store.home?.sections.first?.mixes.first { store.playMix(mix.songs) }
                }
            }
            if UserDefaults.standard.bool(forKey: "kogPlayer") {
                Task { try? await Task.sleep(for: .seconds(4)); showPlayer = true }
            }
            #endif
        }
        .alert("Add music URL", isPresented: $showURL) {
            TextField("https://…", text: $urlText).keyboardType(.URL).textInputAutocapitalization(.never)
            Button("Add") { let text = urlText; Task { await store.addURL(text) }; urlText = "" }
            Button("Cancel", role: .cancel) { urlText = "" }
        }
        .confirmationDialog("Delete this playlist?", isPresented: Binding(get: { deletingPlaylist != nil }, set: { if !$0 { deletingPlaylist = nil } }), titleVisibility: .visible) {
            if let playlist = deletingPlaylist {
                Button("Delete \(playlist.name)", role: .destructive) { Task { await store.deletePlaylist(playlist) }; deletingPlaylist = nil }
            }
        }
    }

    private var withImporters: some View {
        withSheets
        .fileImporter(isPresented: $showFilePicker, allowedContentTypes: [.item], allowsMultipleSelection: true) { result in
            if case .success(let urls) = result { Task { await store.importFiles(urls) } }
            else if case .failure(let error) = result { store.error = error.localizedDescription }
        }
        .fileImporter(isPresented: $showFolderPicker, allowedContentTypes: [.folder]) { result in
            if case .success(let url) = result { Task { await store.importFiles([url]) } }
            else if case .failure(let error) = result { store.error = error.localizedDescription }
        }
        .fileImporter(isPresented: $showSoundfontPicker, allowedContentTypes: [.item]) { result in
            if case .success(let url) = result { Task { await store.importMidiAsset(url, kind: "soundfont") } }
            else if case .failure(let error) = result { store.error = error.localizedDescription }
        }
        .fileImporter(isPresented: $showSc55Picker, allowedContentTypes: [.folder]) { result in
            if case .success(let url) = result { Task { await store.importMidiAsset(url, kind: "sc55") } }
            else if case .failure(let error) = result { store.error = error.localizedDescription }
        }
        .fileImporter(isPresented: $showMt32Picker, allowedContentTypes: [.folder]) { result in
            if case .success(let url) = result { Task { await store.importMidiAsset(url, kind: "mt32") } }
            else if case .failure(let error) = result { store.error = error.localizedDescription }
        }
        .alert("New playlist", isPresented: $showCreatePlaylist) {
            TextField("Playlist name", text: $newPlaylistName)
            Button("Create") {
                let name = newPlaylistName.trimmingCharacters(in: .whitespacesAndNewlines)
                if !name.isEmpty { Task { await store.createPlaylist(name) } }
                newPlaylistName = ""
            }
            Button("Cancel", role: .cancel) { newPlaylistName = "" }
        }
        .alert("Rename playlist", isPresented: Binding(get: { renameTarget != nil }, set: { if !$0 { renameTarget = nil } })) {
            TextField("Playlist name", text: $renamedName)
            Button("Save") {
                if let target = renameTarget {
                    let name = renamedName.trimmingCharacters(in: .whitespacesAndNewlines)
                    if !name.isEmpty { Task { await store.renamePlaylist(target, name: name) } }
                }
                renameTarget = nil
            }
            Button("Cancel", role: .cancel) { renameTarget = nil }
        }
        .alert("Kog", isPresented: Binding(get: { store.error != nil }, set: { if !$0 { store.error = nil } })) {
            Button("OK") { store.error = nil }
        } message: { Text(store.error ?? "") }
        .confirmationDialog("Clear all tracks from the queue?", isPresented: $confirmEditClear, titleVisibility: .visible) {
            Button("Clear Play Queue", role: .destructive) { store.workspaceCommand(["op": "clear"]) }
        }
    }

    @ToolbarContentBuilder private var commonToolbar: some ToolbarContent {
        #if KOG_HOSTED
        if let home = KogHost.homeButton { ToolbarItem(placement: .topBarLeading) { home() } }
        #endif
        ToolbarItem(placement: .topBarTrailing) {
            HStack(spacing: 4) {
                if store.pendingAdds > 0 || store.radioBusy { ProgressView().accessibilityLabel("Preparing tracks") }
                Menu {
                    Button("Add URL…", systemImage: "link") { showURL = true }
                    Button("Import files…", systemImage: "square.and.arrow.down") { showFilePicker = true }
                    Button("Import folder…", systemImage: "folder.badge.plus") { showFolderPicker = true }
                    Divider()
                    Picker("Shuffle", systemImage: "shuffle", selection: Binding(get: { store.shuffle }, set: { store.selectShuffle($0) })) { ForEach(ShuffleMode.allCases) { Text($0.label).tag($0) } }
                        .pickerStyle(.menu)
                    Picker("Repeat", systemImage: "repeat", selection: Binding(get: { store.repeatMode }, set: { store.selectRepeat($0) })) { ForEach(RepeatMode.allCases) { Text($0.label).tag($0) } }
                        .pickerStyle(.menu)
                    Button { Task { await store.toggleRadio() } } label: {
                        Label(store.radio ? "Turn Random Radio Off" : "Random Radio", systemImage: store.radio ? "checkmark" : "die.face.5")
                    }
                    if store.radio { Button("Reshuffle Radio", systemImage: "shuffle") { Task { await store.reshuffleRadio() } } }
                    Divider()
                    Button("Settings…", systemImage: "gearshape") { showSettings = true }
                    Button("About Kog", systemImage: "info.circle") { showAbout = true }
                } label: {
                    Image(systemName: "ellipsis.circle")
                }.accessibilityLabel("More")
                Button { showSettings = true } label: {
                    Image(systemName: store.connected || store.server.isEmpty ? "gearshape" : "exclamationmark.icloud")
                        .foregroundStyle(store.connected || store.server.isEmpty ? Palette.accent : .orange)
                }.accessibilityLabel(store.connected ? "Settings" : "Settings (not connected)")
            }
        }
    }

    @ViewBuilder private func routeView(_ route: KogRoute) -> some View {
        switch route {
        case .mix(let mix): MixView(mix: mix, showDetails: { detailsTrack = $0 })
        case .album(let name, let artist): AlbumView(name: name, artist: artist, showDetails: { detailsTrack = $0 })
        case .playlist(let playlist, let onDevice):
            PlaylistView(playlist: playlist, onDevice: onDevice, showDetails: { detailsTrack = $0 },
                         openInQueue: { store.openPlaylistTab(playlist); tab = .queue },
                         rename: { beginRename(playlist) }, delete: { deletingPlaylist = playlist },
                         export: { Task { shareURL = await store.exportPlaylist(playlist) } })
        }
    }

    private var library: some View {
        VStack(spacing: 0) {
            HStack(spacing: 8) {
                Picker("Library", selection: Binding(get: { deviceMode }, set: { deviceMode = $0; if $0 { store.scanImports() } })) {
                    Text("Server").tag(false); Text("On This iPhone").tag(true)
                }.pickerStyle(.segmented)
                if store.importing { ProgressView() }
            }
            .padding(.horizontal, 12).padding(.vertical, 6)
            if deviceMode { deviceLibrary }
            else { serverLibrary }
        }
    }

    private func modeButton(_ title: String, selected: Bool, action: @escaping () -> Void) -> some View {
        Button(action: action) { Text(title).font(.subheadline.weight(selected ? .semibold : .regular))
            .foregroundStyle(selected ? Palette.accent : Palette.muted).frame(minHeight: 42) }
    }

    private var serverLibrary: some View {
        VStack(spacing: 0) {
            HStack(spacing: 8) {
                Image(systemName: "magnifyingglass").foregroundStyle(Palette.muted)
                TextField("Search files and folders", text: Binding(get: { store.searchText }, set: store.search))
                    .textInputAutocapitalization(.never).autocorrectionDisabled()
                if !store.searchText.isEmpty {
                    Button { store.search("") } label: { Image(systemName: "xmark.circle.fill").foregroundStyle(Palette.muted) }
                        .accessibilityLabel("Clear search")
                }
            }
            .padding(.horizontal, 12).frame(height: 40).background(Palette.raised, in: RoundedRectangle(cornerRadius: 10))
            .padding(.horizontal, 12).padding(.vertical, 8)
            HStack(spacing: 6) {
                if store.searchText.isEmpty, let listing = store.listing,
                   !listing.parent.isEmpty && listing.path != store.activeTreeRoot {
                    Button { Task { await store.browse(listing.parent) } } label: {
                        Image(systemName: "chevron.left").frame(width: 38, height: 40)
                    }.accessibilityLabel("Parent folder")
                }
                Text(store.searchText.isEmpty ? (store.listing?.path.components(separatedBy: "/").last ?? "Library") : "Search results")
                    .lineLimit(1).font(.caption.weight(.semibold)).foregroundStyle(Palette.muted)
                Spacer()
                if store.searching {
                    Button { Task { await store.toggleSearchPause() } } label: {
                        Label("\(store.searchScanned) scanned", systemImage: store.searchPaused ? "play.fill" : "pause.fill").font(.caption2)
                    }.frame(minHeight: 44).accessibilityLabel(store.searchPaused ? "Resume search" : "Pause search")
                }
                Menu {
                    Button("Choose tree root…", systemImage: "folder.badge.gearshape") { showTreeRootPicker = true }
                    if let listing = store.listing, !listing.isArchive {
                        Button("Use this folder as tree root", systemImage: "folder.badge.checkmark") {
                            Task { await store.setTreeRoot(listing.path) }
                        }
                    }
                    if !store.treeRoot.isEmpty {
                        Button("Reset to server library", systemImage: "arrow.uturn.backward") {
                            Task { await store.setTreeRoot("") }
                        }
                    }
                } label: { Image(systemName: "folder.badge.gearshape").frame(width: 44, height: 42) }
                    .accessibilityLabel("Library tree root")
                Button { Task { await store.browse(store.listing?.path ?? store.activeTreeRoot) } } label: {
                    Image(systemName: "arrow.clockwise").frame(width: 44, height: 44)
                }.accessibilityLabel("Refresh folder")
            }
            .padding(.horizontal, 10).frame(height: 42).background(Palette.panel)
            if store.server.isEmpty && store.listing == nil {
                emptyView("Connect to a Kog server", detail: "You can also play files stored on this iPhone.") {
                    deviceMode = true
                }
            } else {
                let folders = store.searchText.isEmpty ? (store.listing?.directories ?? []) : store.searchFolders
                let files = store.searchText.isEmpty ? (store.listing?.files ?? []) : store.searchTracks
                List {
                    ForEach(folders) { folder in
                        HStack(spacing: 10) {
                            Button { Task { await store.browse(folder.path) } } label: {
                                KogArt.image("kog_folder").resizable().scaledToFit().frame(width: 23, height: 23)
                                Text(folder.name).lineLimit(1).frame(maxWidth: .infinity, alignment: .leading)
                            }.buttonStyle(.plain)
                            Button { Task { await store.addFolder(folder) } } label: { Image(systemName: "plus").frame(width: 44, height: 44) }
                                .accessibilityLabel("Add folder to queue")
                        }.frame(minHeight: 46).listRowBackground(Palette.window)
                        .contextMenu {
                            if !folder.isArchive {
                                Button("Use as tree root", systemImage: "folder.badge.checkmark") {
                                    Task { await store.setTreeRoot(folder.path) }
                                }
                            }
                        }
                    }
                    ForEach(files) { track in
                        TrackRow(track: track, action: { Task { await store.addFile(track, play: true) } }, add: {
                            Task { await store.addFile(track) }
                        })
                        .contextMenu {
                            Button("Track details", systemImage: "info.circle") { Task { detailsTrack = (try? await store.api.metadata([track]))?.first ?? track } }
                            downloadMenuItem(track)
                        }
                    }
                }.listStyle(.plain).scrollContentBackground(.hidden)
            }
        }
    }

    private var deviceTitle: String {
        let path = store.devicePath
        if path.isEmpty || path == store.importsURL.path { return "Files on this iPhone" }
        if path.hasPrefix("kog-archive:") {
            let parameters = URLComponents(string: path)?.queryItems ?? []
            let entry = parameters.first { $0.name == "entry" }?.value ?? ""
            let archive = parameters.first { $0.name == "archive" }?.value ?? ""
            return URL(fileURLWithPath: entry.isEmpty ? archive : entry).lastPathComponent
        }
        return URL(fileURLWithPath: path).lastPathComponent
    }

    private var deviceLibrary: some View {
        VStack(spacing: 0) {
            HStack {
                Image(systemName: "magnifyingglass").foregroundStyle(Palette.muted)
                TextField("Search device files", text: Binding(get: { store.searchText }, set: store.search)).autocorrectionDisabled().textInputAutocapitalization(.never)
                if !store.searchText.isEmpty { Button { store.search("") } label: { Image(systemName: "xmark.circle.fill").frame(width: 44, height: 44) }.accessibilityLabel("Clear search") }
            }.padding(.horizontal, 12).frame(minHeight: 44).background(Palette.raised)
            if store.searching {
                Button { Task { await store.toggleSearchPause() } } label: {
                    Label("\(store.searchScanned) items searched", systemImage: store.searchPaused ? "play.fill" : "pause.fill").font(.caption)
                }.frame(minHeight: 44)
            }
            HStack(spacing: 4) {
                if let parent = store.deviceListing?.parent, !parent.isEmpty, store.devicePath != store.activeDeviceRoot {
                    Button { store.search(""); store.browseDevice(parent) } label: {
                        Image(systemName: "chevron.left").frame(width: 40, height: 44)
                    }.accessibilityLabel("Parent folder")
                }
                Menu {
                    if store.deviceListing?.isArchive == false {
                        Button("Use this folder as tree root") { store.setDeviceRoot(store.devicePath) }
                    }
                    Button("Reset tree root") { store.setDeviceRoot(store.importsURL.path) }
                    Button("Refresh folder") { store.browseDevice(store.devicePath) }
                } label: { Image(systemName: "folder.badge.gearshape").frame(width: 44, height: 44) }.accessibilityLabel("Device tree root")
                Text(deviceTitle).lineLimit(1).font(.caption.weight(.semibold)).foregroundStyle(Palette.muted)
                Spacer()
                Button { showFolderPicker = true } label: { Image(systemName: "folder.badge.plus").frame(width: 44, height: 44) }
                    .accessibilityLabel("Import folder")
                Button { showFilePicker = true } label: { Image(systemName: "plus").frame(width: 44, height: 44) }
                    .accessibilityLabel("Import files")
            }.padding(.horizontal, 10).frame(height: 46).background(Palette.panel)
            let folders = store.searchText.isEmpty ? (store.deviceListing?.directories ?? []) : store.searchFolders
            let files = store.searchText.isEmpty ? store.deviceFiles : store.searchTracks
            if folders.isEmpty && files.isEmpty && !store.importing {
                emptyView("No imported music", detail: "Import files or a folder from Files to play offline.") { showFilePicker = true }
            } else {
                List {
                    ForEach(folders) { folder in
                        HStack(spacing: 10) {
                            Button { store.search(""); store.browseDevice(folder.path) } label: {
                                if ["zip", "7z", "rar", "rsn"].contains(URL(fileURLWithPath: folder.name).pathExtension.lowercased()) {
                                    FormatIcon(track: Track(kind: "device", path: folder.path, name: folder.name))
                                } else {
                                    KogArt.image("kog_folder").resizable().scaledToFit().frame(width: 23, height: 23)
                                }
                                Text(folder.name).lineLimit(1).frame(maxWidth: .infinity, alignment: .leading)
                            }.buttonStyle(.plain)
                            Button { Task { await store.addDeviceFolder(folder) } } label: {
                                Image(systemName: "plus").frame(width: 44, height: 44)
                            }.accessibilityLabel("Add folder to queue")
                        }.frame(minHeight: 46).listRowBackground(Palette.window)
                    }
                    ForEach(files) { track in
                        TrackRow(track: track, action: {
                            Task { await store.addFile(track, play: true) }
                        }, add: { Task { await store.addFile(track) } })
                        .contextMenu {
                            Button("Track details", systemImage: "info.circle") { Task { detailsTrack = (try? await store.deviceAPI.metadata([track]))?.first ?? track } }
                            Button(store.isStarred(track) ? "Unstar" : "Star", systemImage: "star") { Task { await store.toggleStar(track) } }
                            if !track.path.hasPrefix("kog-archive:") {
                                Button("Delete imported file", systemImage: "trash", role: .destructive) {
                                    store.deleteDeviceFile(track)
                                }
                            }
                        }
                    }
                }.listStyle(.plain).scrollContentBackground(.hidden)
            }
        }
    }

    @ViewBuilder private func downloadMenuItem(_ track: Track) -> some View {
        if track.kind == "local" || track.kind == "archive" {
            Button("Save to iPhone", systemImage: "square.and.arrow.down") {
                Task { await store.saveFromServer(track) }
            }.disabled(store.downloading.contains(track.id))
        }
    }

    private var playlists: some View {
        ScrollView {
            VStack(alignment: .leading, spacing: 16) {
                Picker("Playlist location", selection: $store.playlistOnDevice) { Text("Server").tag(false); Text("On This iPhone").tag(true) }
                    .pickerStyle(.segmented)
                if store.playlists.isEmpty {
                    ContentUnavailableView {
                        Label("No Playlists", systemImage: "music.note.list")
                    } description: {
                        Text(store.playlistOnDevice ? "Playlists on this iPhone work offline." : "Create a playlist here or in Kog on your computer.")
                    } actions: {
                        Button("New Playlist") { showCreatePlaylist = true }.buttonStyle(.borderedProminent)
                    }.padding(.top, 40)
                } else {
                    LazyVGrid(columns: [GridItem(.adaptive(minimum: 150), spacing: 16)], spacing: 18) {
                        ForEach(store.playlists) { playlist in
                            NavigationLink(value: KogRoute.playlist(playlist, onDevice: store.playlistOnDevice)) {
                                VStack(alignment: .leading, spacing: 6) {
                                    CoverCollage(names: store.playlistOnDevice ? [] : store.playlistCovers[playlist.id] ?? [],
                                                 symbol: playlist.id == 0 ? "star.fill" : "music.note.list",
                                                 tint: playlist.id == 0 ? .yellow : Palette.accent)
                                    Text(playlist.name).font(.subheadline.weight(.semibold)).foregroundStyle(.white).lineLimit(1)
                                    Text("\(playlist.entryCount) songs").font(.caption).foregroundStyle(Palette.muted)
                                }
                            }
                            .buttonStyle(.plain)
                            .contextMenu { playlistActions(playlist) }
                        }
                    }
                }
            }
            .padding(16)
        }
        .background(Palette.window)
        .refreshable { await store.loadPlaylists() }
    }

    @ViewBuilder private func playlistActions(_ playlist: SavedPlaylist) -> some View {
        Button("Open in tab", systemImage: "rectangle.on.rectangle") { store.openPlaylistTab(playlist); tab = .queue }
        Button("Export M3U…", systemImage: "square.and.arrow.up") { Task { shareURL = await store.exportPlaylist(playlist) } }
        if playlist.id != 0 {
            Button("Add queue to playlist", systemImage: "text.badge.plus") { Task { await store.appendToPlaylist(playlist, tracks: store.queue) } }
            Button("Duplicate", systemImage: "doc.on.doc") { Task { await store.duplicatePlaylist(playlist) } }
            Button("Remove missing files", systemImage: "doc.badge.ellipsis") { Task { await store.prunePlaylist(playlist) } }
            Button("Rename", systemImage: "pencil") { beginRename(playlist) }
            Button("Delete", systemImage: "trash", role: .destructive) { deletingPlaylist = playlist }
        }
    }

    private func beginRename(_ playlist: SavedPlaylist) {
        renamedName = playlist.name
        renameTarget = playlist
    }

    private func emptyView(_ title: String, detail: String, action: @escaping () -> Void) -> some View {
        VStack(spacing: 12) {
            Spacer()
            Image(systemName: "music.note.list").font(.system(size: 38)).foregroundStyle(Palette.muted)
            Text(title).font(.headline)
            Text(detail).font(.subheadline).foregroundStyle(Palette.muted).multilineTextAlignment(.center)
            Button("Get started", action: action).buttonStyle(.borderedProminent)
            Spacer()
        }.padding(24).frame(maxWidth: .infinity)
    }

    private var settings: some View {
        NavigationStack {
            Form {
                Section {
                    TextField("http://host:8420", text: $store.server)
                        .textInputAutocapitalization(.never).autocorrectionDisabled().keyboardType(.URL)
                    SecureField("Access token", text: $store.token)
                    TextField("Username (optional)", text: $store.username).textInputAutocapitalization(.never)
                    SecureField("Password (optional)", text: $store.password)
                    Picker("Stream codec", selection: Binding(get: { store.codec }, set: store.selectCodec)) {
                        Text("AAC").tag("aac"); Text("Opus").tag("opus"); Text("FLAC").tag("flac")
                    }
                    Button("Connect") { store.saveSettings(); showSettings = false }
                    if store.connected { Label("Connected", systemImage: "checkmark.circle.fill").foregroundStyle(.green) }
                } header: {
                    Text("Kog server")
                } footer: {
                    if !store.connected && !store.server.isEmpty {
                        Text("Sign in with an access token or your username and password, then tap Connect.")
                    }
                }
                Section("On this iPhone") {
                    Button("Import files") { pendingPicker = "files"; showSettings = false }
                    Button("Import folder") { pendingPicker = "folder"; showSettings = false }
                    Text("Imported music stays in Kog's Documents and can play without a server.")
                        .font(.caption).foregroundStyle(Palette.muted)
                }
                Section("Library tree root") {
                    Text(store.activeTreeRoot.isEmpty ? "Server library" : store.activeTreeRoot)
                        .font(.caption).textSelection(.enabled)
                    Button("Choose folder…") {
                        pickRootAfterSettings = true
                        showSettings = false
                    }.disabled(store.server.isEmpty)
                    if !store.treeRoot.isEmpty {
                        Button("Reset to server library") { Task { await store.setTreeRoot("") } }
                    }
                    Text("Saved for this server. Search and Random Radio use this folder and its subfolders.")
                        .font(.caption).foregroundStyle(Palette.muted)
                }
                Section("Playback") {
                    Picker("Shuffle", selection: Binding(get: { store.shuffle }, set: { store.selectShuffle($0) })) { ForEach(ShuffleMode.allCases) { Text($0.label).tag($0) } }
                    Picker("Repeat", selection: Binding(get: { store.repeatMode }, set: { store.selectRepeat($0) })) { ForEach(RepeatMode.allCases) { Text($0.label).tag($0) } }
                    Toggle("Track notifications", isOn: Binding(get: { store.notifyTracks }, set: { value in Task { await store.setNotifications(value) } }))
                }
                Section("MIDI synthesis") {
                    Picker("Server synth", selection: Binding(get: { store.midiEngine },
                                                             set: { store.selectMidiEngine($0) })) {
                        Text("OPL3").tag("opl3windows")
                        Text("SoundFont").tag("rustysynth-sf2")
                        Text("SC-55").tag("nuked-sc55")
                        Text("MT-32").tag("munt-mt32")
                    }
                    .disabled(!store.connected)
                    Picker("On-device synth", selection: Binding(get: { store.localMidiEngine },
                                                               set: { store.selectLocalMidiEngine($0) })) {
                        Text("OPL3").tag("opl3windows")
                        Text("SoundFont").tag("rustysynth-sf2")
                        Text("SC-55").tag("nuked-sc55")
                        Text("MT-32").tag("munt-mt32")
                    }
                    Button("Import SF2 SoundFont") { pendingPicker = "soundfont"; showSettings = false }
                    Button("Import SC-55 ROM folder") { pendingPicker = "sc55"; showSettings = false }
                    Button("Import MT-32 ROM folder") { pendingPicker = "mt32"; showSettings = false }
                    if store.soundfontReady { Text("SF2 ready").font(.caption).foregroundStyle(Palette.muted) }
                    if store.sc55RomsReady { Text("SC-55 ROMs ready").font(.caption).foregroundStyle(Palette.muted) }
                    if store.mt32RomsReady { Text("MT-32 ROMs ready").font(.caption).foregroundStyle(Palette.muted) }
                    Text("Device files use imported assets. SC-55 and MT-32 need their own ROM folders.")
                        .font(.caption).foregroundStyle(Palette.muted)
                }
            }
            .scrollContentBackground(.hidden).background(Palette.window)
            .navigationTitle("Settings").navigationBarTitleDisplayMode(.inline)
            .toolbar { ToolbarItem(placement: .topBarTrailing) { Button("Done") { store.saveSettings(); showSettings = false } } }
        }
    }
}

private struct ServerRootPicker: View {
    @ObservedObject var store: KogStore
    @Environment(\.dismiss) private var dismiss
    @State private var listing: Listing?
    @State private var path = ""
    @State private var loading = false
    @State private var failure: String?

    var body: some View {
        VStack(spacing: 0) {
            HStack {
                TextField("Server folder path", text: $path)
                    .textInputAutocapitalization(.never).autocorrectionDisabled()
                    .submitLabel(.go).onSubmit { Task { await load(path) } }
                    .accessibilityLabel("Server folder path")
                Button { Task { await load(path) } } label: {
                    Image(systemName: "arrow.right.circle.fill").frame(width: 44, height: 44)
                }.accessibilityLabel("Go to folder").disabled(loading)
            }.padding(.horizontal, 16)
            if let failure {
                Text(failure).font(.callout).foregroundStyle(.red).padding(.horizontal, 16)
            }
            List {
                Button { Task { await load("") } } label: {
                    Label("Server library", systemImage: "house")
                }
                if let listing, listing.path != store.libraryRoot, !listing.parent.isEmpty {
                    Button { Task { await load(listing.parent) } } label: {
                        Label("Parent folder", systemImage: "arrow.up")
                    }
                }
                if let listing {
                    ForEach(listing.directories.filter { !$0.isArchive }) { folder in
                        Button { Task { await load(folder.path) } } label: {
                            HStack {
                                Label(folder.name, systemImage: "folder")
                                    .frame(maxWidth: .infinity, alignment: .leading)
                                if folder.path == store.activeTreeRoot {
                                    Image(systemName: "checkmark").foregroundStyle(Palette.accent)
                                }
                                Image(systemName: "chevron.right").foregroundStyle(Palette.muted)
                            }.frame(minHeight: 32)
                        }
                    }
                }
            }.disabled(loading).scrollContentBackground(.hidden)
            Button {
                guard let listing else { return }
                loading = true
                Task {
                    if await store.setTreeRoot(listing.path) { dismiss() }
                    else { failure = store.error; store.error = nil }
                    loading = false
                }
            } label: {
                Text("Use this folder").font(.headline).frame(maxWidth: .infinity, minHeight: 44)
            }
            .buttonStyle(.borderedProminent).disabled(listing == nil || loading)
            .padding(16)
        }
        .overlay { if loading { ProgressView().controlSize(.large) } }
        .background(Palette.window)
        .navigationTitle("Library tree root").navigationBarTitleDisplayMode(.inline)
        .toolbar { ToolbarItem(placement: .cancellationAction) { Button("Cancel") { dismiss() } } }
        .task { await load(store.activeTreeRoot) }
    }

    @MainActor private func load(_ requested: String) async {
        guard !loading else { return }
        loading = true; failure = nil
        defer { loading = false }
        do {
            let directory = try await store.api.browse(requested.trimmingCharacters(in: .whitespacesAndNewlines))
            guard !directory.isArchive else {
                throw KogError.response("Choose a folder rather than an archive.")
            }
            listing = directory
            path = directory.path
        } catch { failure = error.localizedDescription }
    }
}

struct TrackRow: View {
    let track: Track
    let action: () -> Void
    let add: () -> Void

    var body: some View {
        HStack(spacing: 10) {
            Button(action: action) {
                FormatIcon(track: track).frame(width: 25)
                VStack(alignment: .leading, spacing: 2) {
                    Text(track.label).foregroundStyle(.white).lineLimit(1)
                    if !track.detail.isEmpty { Text(track.detail).font(.caption).foregroundStyle(Palette.muted).lineLimit(1) }
                }.frame(maxWidth: .infinity, alignment: .leading)
            }.buttonStyle(.plain)
            Button(action: add) { Image(systemName: "plus").frame(width: 44, height: 44) }
                .accessibilityLabel("Add to queue")
        }
        .frame(minHeight: 46).listRowBackground(Palette.window)
    }

}
