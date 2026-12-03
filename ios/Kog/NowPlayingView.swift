import SwiftUI
import MediaPlayer

struct NowPlayingView: View {
    @EnvironmentObject private var store: KogStore
    @Environment(\.dismiss) private var dismiss
    @State private var showVisualizer = false
    @State private var showInspector = false
    @State private var showQueue = false
    @State private var showPlaylist = false
    @AppStorage("visualizer_mode") private var visualizerMode = VisualizerMode.spectrum.rawValue
    private var mode: VisualizerMode { VisualizerMode(rawValue: visualizerMode) ?? .spectrum }
    init(initialVisualization: Bool = false) { _showVisualizer = State(initialValue: initialVisualization) }

    var body: some View {
        ZStack {
            VStack(spacing: 18) {
                HStack {
                    Button { dismiss() } label: { Image(systemName: "chevron.down").font(.title3.weight(.semibold)).frame(width: 44, height: 44) }
                        .accessibilityLabel("Close player")
                    Spacer()
                    VStack(spacing: 0) {
                        Text("PLAYING FROM").font(.caption2.weight(.semibold)).foregroundStyle(.white.opacity(0.6))
                        Text(store.workspace.active == "queue" ? "Play Queue" : (store.workspace.activeTab?.name ?? "Play Queue"))
                            .font(.caption.weight(.semibold)).lineLimit(1)
                    }
                    Spacer()
                    Menu {
                        if let track = store.current {
                            Button("Add to Playlist…", systemImage: "text.badge.plus") { showPlaylist = true }
                            if !track.isDevice {
                                Button("Save to iPhone", systemImage: "square.and.arrow.down") { Task { await store.saveFromServer(track) } }
                            }
                        }
                        Button("Channel Inspector", systemImage: "slider.horizontal.3") { showInspector = true }
                        Button(showVisualizer ? "Show Cover" : "Show Visualizer", systemImage: "waveform.path") { withAnimation { showVisualizer.toggle() } }
                        Button("Stop", systemImage: "stop.fill") { store.stop(); dismiss() }
                    } label: { Image(systemName: "ellipsis").font(.title3.weight(.semibold)).frame(width: 44, height: 44) }
                }
                Spacer(minLength: 0)
                Group {
                    if showVisualizer {
                        VStack(spacing: 10) {
                            VisualizerView(audio: store.visualization, mode: mode, playing: store.playing)
                                .aspectRatio(1, contentMode: .fit)
                                .clipShape(RoundedRectangle(cornerRadius: 14, style: .continuous))
                                .onTapGesture { withAnimation { showVisualizer = false } }
                            ScrollView(.horizontal, showsIndicators: false) {
                                HStack(spacing: 8) {
                                    ForEach(VisualizerMode.allCases) { option in
                                        Button { visualizerMode = option.rawValue } label: {
                                            Label(option.label, systemImage: option.symbol).font(.caption.weight(.semibold))
                                                .padding(.horizontal, 10).padding(.vertical, 7)
                                                .background(option == mode ? Palette.accent.opacity(0.35) : .white.opacity(0.1), in: Capsule())
                                        }.buttonStyle(.plain)
                                    }
                                }
                            }
                        }
                    } else if let track = store.current {
                        LargeCover(track: track)
                            .shadow(color: .black.opacity(0.5), radius: 24, y: 12)
                            .scaleEffect(store.playing ? 1 : 0.88)
                            .animation(.spring(response: 0.45, dampingFraction: 0.75), value: store.playing)
                            .onTapGesture { withAnimation { showVisualizer = true } }
                    }
                }
                .frame(maxWidth: 340)
                .frame(maxWidth: .infinity)
                Spacer(minLength: 0)
                HStack(alignment: .center, spacing: 12) {
                    VStack(alignment: .leading, spacing: 3) {
                        Marquee(text: store.current?.label ?? "Not Playing", font: .title3.bold())
                        Marquee(text: subtitle, font: .body).foregroundStyle(.white.opacity(0.65))
                    }
                    .frame(maxWidth: .infinity, alignment: .leading)
                    if let track = store.current {
                        Button { Task { await store.toggleStar(track) } } label: {
                            Image(systemName: store.isStarred(track) ? "star.fill" : "star").font(.title2)
                                .foregroundStyle(store.isStarred(track) ? .yellow : .white.opacity(0.8)).frame(width: 44, height: 44)
                        }.accessibilityLabel(store.isStarred(track) ? "Remove from Favorites" : "Add to Favorites")
                    }
                }
                ProgressBar(clock: store.clock, seek: store.seek)
                HStack(spacing: 0) {
                    control("shuffle", "Shuffle: \(store.shuffle.label)", size: 20, active: store.shuffle != .off) { store.cycleShuffle() }
                    Spacer(minLength: 0)
                    control("backward.fill", "Previous", size: 30) { store.previous() }
                    Spacer(minLength: 0)
                    Button { store.togglePlayback() } label: {
                        Image(systemName: store.playing ? "pause.fill" : "play.fill").font(.system(size: 30))
                            .foregroundStyle(.black).frame(width: 72, height: 72).background(.white, in: Circle())
                            .contentTransition(.symbolEffect(.replace))
                    }.accessibilityLabel(store.playing ? "Pause" : "Play")
                    Spacer(minLength: 0)
                    control("forward.fill", "Next", size: 30) { store.next() }
                    Spacer(minLength: 0)
                    control(store.repeatMode == .one ? "repeat.1" : "repeat", "Repeat: \(store.repeatMode.label)", size: 20, active: store.repeatMode != .off) { store.cycleRepeat() }
                }
                HStack(spacing: 10) {
                    Image(systemName: "speaker.fill").font(.caption).foregroundStyle(.white.opacity(0.6))
                    Slider(value: $store.volume, in: 0...1).tint(.white).accessibilityLabel("Kog volume")
                    Image(systemName: "speaker.wave.3.fill").font(.caption).foregroundStyle(.white.opacity(0.6))
                }
                HStack {
                    Button { Task { await store.toggleRadio() } } label: {
                        Label("Radio", systemImage: "dice.fill").labelStyle(.iconOnly).font(.title3)
                            .foregroundStyle(store.radio ? Palette.accent : .white.opacity(0.7)).frame(width: 44, height: 44)
                    }.accessibilityLabel(store.radio ? "Random Radio on" : "Random Radio")
                    Spacer()
                    Button { showInspector = true } label: {
                        Image(systemName: "slider.horizontal.3").font(.title3).foregroundStyle(.white.opacity(0.7)).frame(width: 44, height: 44)
                    }.accessibilityLabel("Channel Inspector")
                    Spacer()
                    Button { showQueue = true } label: {
                        Image(systemName: "list.bullet").font(.title3).foregroundStyle(.white.opacity(0.7)).frame(width: 44, height: 44)
                    }.accessibilityLabel("Up Next")
                }
            }
            .padding(.horizontal, 24).padding(.bottom, 8)
            .foregroundStyle(.white)
        }
        // Behind, never part of the layout: a filled picture in the same
        // stack made the player as wide as the picture (cut off at the sides).
        .background { backdrop }
        .sheet(isPresented: $showInspector) { ChannelInspectorView().environmentObject(store) }
        .sheet(isPresented: $showQueue) { UpNextSheet().environmentObject(store).presentationDetents([.medium, .large]) }
        .sheet(isPresented: $showPlaylist) { if let track = store.current { AddToPlaylistView(tracks: [track]) } }
        .gesture(DragGesture().onEnded { value in if value.translation.height > 120 { dismiss() } })
        #if DEBUG
        .onAppear { if UserDefaults.standard.bool(forKey: "kogInspector") { Task { try? await Task.sleep(for: .seconds(2)); showInspector = true } } }
        #endif
    }

    private var subtitle: String {
        guard let track = store.current else { return "" }
        return track.detail.isEmpty ? FormatName.of(track) : track.detail
    }

    /// The cover, blurred, behind everything.
    private var backdrop: some View {
        ZStack {
            Palette.window
            if let track = store.current, let image = ArtCache.shared.cached(track, large: true) ?? ArtCache.shared.cached(track) {
                Color.clear.overlay { Image(uiImage: image).resizable().scaledToFill().blur(radius: 60).opacity(0.7) }.clipped()
            }
            LinearGradient(colors: [.black.opacity(0.15), .black.opacity(0.65)], startPoint: .top, endPoint: .bottom)
        }
        .ignoresSafeArea()
        .animation(.easeInOut(duration: 0.4), value: store.current?.id)
    }

    private func control(_ symbol: String, _ label: String, size: CGFloat, active: Bool = false, action: @escaping () -> Void) -> some View {
        Button(action: action) {
            Image(systemName: symbol).font(.system(size: size)).foregroundStyle(active ? Palette.accent : .white).frame(width: 52, height: 52)
        }.accessibilityLabel(label)
    }
}

/// The scrubber: watches only the clock, so the rest of the player isn't
/// redrawn twice a second.
private struct ProgressBar: View {
    @ObservedObject var clock: PlaybackClock
    let seek: (Double) -> Void
    @State private var scrubbing = false
    @State private var scrubPosition = 0.0

    var body: some View {
        let length = max(clock.duration, 0.01)
        VStack(spacing: 2) {
            Slider(value: Binding(get: { min(scrubbing ? scrubPosition : clock.position, length) }, set: { scrubPosition = $0 }), in: 0...length) { editing in
                if editing { scrubPosition = clock.position; scrubbing = true }
                else { seek(scrubPosition); scrubbing = false }
            }
            .tint(.white).disabled(clock.duration <= 0).accessibilityLabel("Playback position")
            HStack {
                Text(time(scrubbing ? scrubPosition : clock.position))
                Spacer()
                Text("-" + time(max(0, clock.duration - (scrubbing ? scrubPosition : clock.position))))
            }
            .font(.caption.monospacedDigit()).foregroundStyle(.white.opacity(0.6))
        }
    }
    private func time(_ seconds: Double) -> String {
        let value = seconds.isFinite ? max(0, Int(seconds)) : 0
        return value >= 3600 ? String(format: "%d:%02d:%02d", value / 3600, value / 60 % 60, value % 60) : String(format: "%d:%02d", value / 60, value % 60)
    }
}

/// What plays next, from the full player.
private struct UpNextSheet: View {
    @EnvironmentObject private var store: KogStore
    var body: some View {
        NavigationStack {
            List {
                let start = max(0, store.currentIndex)
                ForEach(Array(store.queue.indices.dropFirst(start).prefix(200)), id: \.self) { index in
                    Button { store.activateQueueIndex(index) } label: { SongRow(track: store.queue[index]) }
                        .buttonStyle(.plain)
                        .listRowBackground(index == store.currentIndex ? Palette.raised : Palette.window)
                }
            }
            .listStyle(.plain).scrollContentBackground(.hidden).background(Palette.window)
            .navigationTitle("Up Next").navigationBarTitleDisplayMode(.inline)
        }
    }
}

struct ShareSheet: UIViewControllerRepresentable {
    var items: [Any]
    func makeUIViewController(context: Context) -> UIActivityViewController { UIActivityViewController(activityItems: items, applicationActivities: nil) }
    func updateUIViewController(_ controller: UIActivityViewController, context: Context) {}
}
struct AboutView: View {
    @Environment(\.dismiss) private var dismiss
    var body: some View {
        NavigationStack {
            List {
                Section("Kog \(Bundle.main.infoDictionary?["CFBundleShortVersionString"] as? String ?? "")") {
                    Text("Music on your server and on your iPhone. Powered by Kog's shared Rust audio and library backend.")
                    Link("Source code", destination: URL(string: "https://github.com/benwbooth/Kog")!)
                }
                Section("Licenses") {
                    ForEach(["LICENSE", "THIRD_PARTY_NOTICES.md"], id: \.self) { file in
                        NavigationLink(file == "LICENSE" ? "Kog license" : "Third-party notices") {
                            ScrollView { Text(resource(file)).font(.caption.monospaced()).textSelection(.enabled).padding() }.navigationTitle("Licenses")
                        }
                    }
                }
            }.navigationTitle("About Kog").toolbar { ToolbarItem(placement: .confirmationAction) { Button("Done") { dismiss() } } }
        }
    }
    private func resource(_ name: String) -> String {
        guard let url = Bundle.main.url(forResource: name, withExtension: nil), let text = try? String(contentsOf: url, encoding: .utf8) else { return "See the source repository for license texts." }
        return text
    }
}
