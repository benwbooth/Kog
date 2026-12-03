import SwiftUI

struct QueueView: View {
    @EnvironmentObject private var store: KogStore
    var openLibrary: () -> Void
    var showDetails: (Track) -> Void
    @State private var showVisualizer = false
    @State private var playlistTracks: [Track]?
    @State private var selecting = false
    private var selected: Set<Int> { store.queueSelection }
    @State private var showSave = false
    @State private var name = ""
    @State private var saveOnDevice = false
    @State private var confirmClear = false
    @State private var editMode = EditMode.inactive
    private var rows: [Int] { store.filteredQueueIndices() }
    var body: some View {
        VStack(spacing: 0) {
            PlaylistWorkspaceTabs()
            if store.workspace.active == "queue" { queueContent }
            else { PlaylistWorkspaceEditor(queueSelection: selected.sorted().compactMap { store.queue.indices.contains($0) ? store.queue[$0] : nil }) }
        }
        .onChange(of: store.queueSelection) { _, selection in if !selection.isEmpty { selecting = true } }
    }
    private var queueContent: some View {
        VStack(spacing: 0) {
            if store.queue.isEmpty {
                ContentUnavailableView {
                    Label("Nothing Queued", systemImage: "music.note.list")
                } description: { Text("Play a mix from Home, or add songs from your library.") }
                actions: { Button("Browse Music", action: openLibrary).buttonStyle(.borderedProminent) }
            } else {
                List {
                    Section {
                        ForEach(rows, id: \.self) { index in
                            row(index)
                        }
                        .onDelete { offsets in store.remove(IndexSet(offsets.map { rows[$0] })) }
                        .onMove { source, destination in if store.queueFilter.isEmpty { store.move(source, to: destination) } }
                        .moveDisabled(!store.queueFilter.isEmpty || selecting)
                    } header: {
                        Text(selecting ? "\(selected.count) selected" : (rows.count == store.queue.count ? "\(store.queue.count) songs" : "\(rows.count) of \(store.queue.count) songs"))
                            .font(.caption).foregroundStyle(Palette.muted)
                    }
                }
                .listStyle(.plain).scrollContentBackground(.hidden).scrollDismissesKeyboard(.interactively)
                .environment(\.editMode, $editMode)
            }
        }
        .background(Palette.window)
        .searchable(text: $store.queueFilter, placement: .navigationBarDrawer(displayMode: .automatic), prompt: "Find in queue")
        .toolbar {
            ToolbarItem(placement: .topBarLeading) {
                Menu {
                    Button(selecting ? "Done Selecting" : "Select", systemImage: "checkmark.circle") { selecting.toggle(); store.selectQueue(["op": "clear"]) }
                    Button(editMode.isEditing ? "Done Reordering" : "Reorder", systemImage: "arrow.up.arrow.down") {
                        withAnimation { editMode = editMode.isEditing ? .inactive : .active }
                    }.disabled(!store.queueFilter.isEmpty || store.queue.isEmpty)
                    Menu("Edit", systemImage: "pencil") { PlaylistEditCommands { confirmClear = true } }
                    if selecting {
                        Button("Add Selected to Playlist…", systemImage: "text.badge.plus") { playlistTracks = selected.sorted().map { store.queue[$0] } }.disabled(selected.isEmpty)
                    }
                    Button("Save Queue as Playlist…", systemImage: "square.and.arrow.down") {
                        saveOnDevice = store.queue.allSatisfy(\.isDevice); showSave = true
                    }.disabled(store.queue.isEmpty)
                    Button("Clear Queue", systemImage: "trash", role: .destructive) { confirmClear = true }.disabled(store.queue.isEmpty)
                } label: { Image(systemName: selecting || editMode.isEditing ? "checkmark.circle.fill" : "line.3.horizontal.decrease.circle") }
                    .accessibilityLabel("Queue actions")
            }
        }
        .sheet(isPresented: $showVisualizer) { NowPlayingView(initialVisualization: true) }
        .sheet(isPresented: Binding(get: { playlistTracks != nil }, set: { if !$0 { playlistTracks = nil } })) {
            if let tracks = playlistTracks { AddToPlaylistView(tracks: tracks) }
        }
        .confirmationDialog("Clear all tracks from the queue?", isPresented: $confirmClear, titleVisibility: .visible) {
            Button("Clear queue", role: .destructive) { store.clearQueue() }
        }
        .sheet(isPresented: $showSave) {
            NavigationStack {
                Form {
                    TextField("Playlist name", text: $name)
                    Picker("Save to", selection: $saveOnDevice) { Text("Server").tag(false); Text("On this iPhone").tag(true) }
                    Text("Device playlists work offline. Server playlists are available on your other devices.").font(.caption)
                }.navigationTitle("Save queue").toolbar {
                    ToolbarItem(placement: .cancellationAction) { Button("Cancel") { showSave = false } }
                    ToolbarItem(placement: .confirmationAction) {
                        Button("Save") { let title = name; store.playlistOnDevice = saveOnDevice; Task { await store.createPlaylist(title, saveQueue: true) }; showSave = false; name = "" }
                            .disabled(name.trimmingCharacters(in: .whitespacesAndNewlines).isEmpty)
                    }
                }
            }.presentationDetents([.medium, .large])
        }
    }
    @ViewBuilder private func row(_ index: Int) -> some View {
        let track = store.queue[index]
        let current = index == store.currentIndex
        HStack(spacing: 10) {
            if selecting {
                Image(systemName: selected.contains(index) ? "checkmark.circle.fill" : "circle")
                    .font(.title3).foregroundStyle(selected.contains(index) ? Palette.accent : Palette.muted)
                    .accessibilityLabel("Select \(track.label)")
            }
            ZStack {
                CoverArt(track: track, size: 44)
                if current {
                    RoundedRectangle(cornerRadius: 6).fill(.black.opacity(0.45)).frame(width: 44, height: 44)
                    if store.playing {
                        WaveformView(audio: store.visualization, playing: true).frame(width: 30, height: 22)
                    } else {
                        Image(systemName: "pause.fill").font(.caption).foregroundStyle(.white)
                    }
                }
            }
            VStack(alignment: .leading, spacing: 2) {
                Text(track.label).foregroundStyle(current ? Palette.accent : .white).fontWeight(current ? .semibold : .regular).lineLimit(1)
                Text(track.detail.isEmpty ? FormatName.of(track) : track.detail).font(.caption).foregroundStyle(Palette.muted).lineLimit(1)
            }
            .frame(maxWidth: .infinity, alignment: .leading)
            if let position = store.queuedIndices.firstIndex(of: index) {
                Text("\(position + 1)").font(.caption2.bold()).foregroundStyle(Palette.window)
                    .frame(width: 18, height: 18).background(Palette.accent, in: Circle())
                    .accessibilityLabel("Plays next, number \(position + 1)")
            }
            if store.stopAfterIndices.contains(index) { Image(systemName: "stop.circle").foregroundStyle(Palette.muted).accessibilityLabel("Stops after this") }
            if store.isStarred(track) { Image(systemName: "star.fill").font(.caption2).foregroundStyle(.yellow) }
            if track.duration > 0 { Text(clock(track.duration)).font(.caption.monospacedDigit()).foregroundStyle(Palette.muted) }
        }
        .frame(minHeight: 50)
        .contentShape(.rect)
        .onTapGesture {
            if selecting { toggle(index) }
            else if current { if store.playing { showVisualizer = true } else { store.togglePlayback() } }
            else { store.activateQueueIndex(index) }
        }
        .listRowInsets(EdgeInsets(top: 3, leading: 14, bottom: 3, trailing: 12))
        .listRowBackground(current ? Palette.raised : Palette.window)
        .swipeActions(edge: .leading) {
            Button { store.toggleQueued(index) } label: { Label("Play Next", systemImage: "text.line.first.and.arrowtriangle.forward") }.tint(Palette.accent)
            Button { Task { await store.toggleStar(track) } } label: { Label("Star", systemImage: store.isStarred(track) ? "star.slash" : "star") }.tint(.yellow)
        }
        .contextMenu {
            Button("Play", systemImage: "play.fill") { store.playIndex(index) }
            Button(store.queuedIndices.contains(index) ? "Remove from Play Next" : "Play Next", systemImage: "text.line.first.and.arrowtriangle.forward") { store.toggleQueued(index) }
            Button(store.stopAfterIndices.contains(index) ? "Cancel Stop After" : "Stop After This", systemImage: "stop.circle") { store.toggleStopAfter(index) }
            if !track.album.isEmpty && !track.isDevice {
                Button("Go to Album", systemImage: "square.stack") {
                    store.route = .album(name: track.album, artist: track.metadata["albumArtist"] ?? "")
                }
            }
            Button("Show in Library", systemImage: "folder") { Task { await store.reveal(track); openLibrary() } }
            Button(store.isStarred(track) ? "Remove from Favorites" : "Add to Favorites", systemImage: "star") { Task { await store.toggleStar(track) } }
            if !track.isDevice {
                Button("Save to iPhone", systemImage: "square.and.arrow.down") { Task { await store.saveFromServer(track) } }
            }
            Button("Add to Playlist…", systemImage: "text.badge.plus") { playlistTracks = [track] }
            Button("Details", systemImage: "info.circle") { showDetails(track) }
            Button("Select", systemImage: "checkmark.circle") { selecting = true; store.selectQueue(["op": "set", "indices": [index], "anchor": index]) }
            Button("Remove", systemImage: "trash", role: .destructive) { store.remove(IndexSet(integer: index)) }
        }
    }
    private func toggle(_ index: Int) { store.selectQueue(["op": "choose", "index": index, "gesture": "toggle"]) }
}

struct TrackDetailsView: View {
    var track: Track
    @Environment(\.dismiss) private var dismiss
    var body: some View {
        NavigationStack {
            List {
                ForEach(Array(track.detailRows.enumerated()), id: \.offset) { _, row in
                    VStack(alignment: .leading, spacing: 5) {
                        Text(row.0).font(.caption).foregroundStyle(.secondary)
                        Text(row.1).textSelection(.enabled)
                    }.padding(.vertical, 3)
                }
            }.navigationTitle("Track details").navigationBarTitleDisplayMode(.inline)
                .toolbar { ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } } }
        }
    }
}
