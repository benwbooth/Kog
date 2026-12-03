import SwiftUI

struct ChannelInspectorView: View {
    @EnvironmentObject private var store: KogStore
    @Environment(\.dismiss) private var dismiss
    @State private var snapshot = ChannelSnapshot()
    @State private var mode = KogInspectorDefaults.mode
    @State private var follow = true
    @State private var identity = ""
    @State private var windows = [ChannelWindow]()
    @State private var pending: Task<Void, Never>?
    @State private var requestGeneration = 0
    @State private var lastRequest = Date.distantPast
    @State private var roll = PianoRollModel()
    @State private var rollSeparate = true
    @State private var lastLogged = ""

    var body: some View {
        NavigationStack {
            VStack(spacing: 6) {
                Picker("Inspector view", selection: $mode) {
                    Text("Keys").tag(0); Text("Tracker").tag(1); Text("Both").tag(2); Text("MML").tag(3); Text("Roll").tag(4)
                }.pickerStyle(.segmented)
                (Text(snapshot.description.backend).bold().foregroundColor(Palette.accent) + Text("  " + snapshot.description.detail).foregroundColor(Palette.muted))
                    .font(.system(size: 10)).lineLimit(2).frame(maxWidth: .infinity, alignment: .leading)
                if !snapshot.global.isEmpty { Text(snapshot.global.map(\.label).joined(separator: " · ")).font(.system(size: 10)).lineLimit(1) }
                if mode == 3 {
                    MmlScoreView(follow: follow).frame(maxHeight: .infinity)
                }
                if mode == 4 {
                    PianoRollView(model: roll, playing: store.playing, separate: rollSeparate).frame(maxHeight: .infinity)
                }
                if mode == 0 || mode == 2 {
                    ScrollView {
                        LazyVStack(alignment: .leading, spacing: 0) {
                            ForEach(snapshot.channels) { channel in
                                ChannelKeyboardView(channel: channel)
                                Divider().overlay(Palette.border)
                            }
                        }
                    }
                    .background(Palette.panel, in: RoundedRectangle(cornerRadius: 8))
                    // With the tracker below, the keyboards take only what
                    // their channels need (up to about eight rows).
                    .frame(maxHeight: mode == 2 ? min(CGFloat(snapshot.channels.count) * 35 + 2, 300) : .infinity)
                }
                if mode == 1 || mode == 2 {
                    ChannelTrackerView(snapshot: snapshot, follow: follow).frame(maxHeight: .infinity)
                }
            }
            .padding(.horizontal, 8).padding(.vertical, 6).background(Palette.window)
            .navigationTitle("Channel Inspector").navigationBarTitleDisplayMode(.inline)
            .toolbar {
                ToolbarItem(placement: .topBarLeading) { Button(store.playing ? "Pause" : "Play") { store.togglePlayback() } }
                ToolbarItem(placement: .topBarTrailing) {
                    Menu {
                        Toggle("Follow Playback", isOn: $follow)
                        Toggle("A Roll per Channel", isOn: $rollSeparate)
                    } label: { Image(systemName: "slider.horizontal.3") }
                }
                ToolbarItem(placement: .topBarTrailing) { Button("Done") { dismiss() } }
            }
            .task {
                while !Task.isCancelled {
                    await update()
                    if mode == 4 { roll.update(snapshot) }
                    let state = "\(snapshot.description.backend) | \(snapshot.description.kind) | \(snapshot.description.detail) | \(snapshot.channels.count) channels"
                    if state != lastLogged {
                        lastLogged = state
                        let stream = URLComponents(string: store.channelInspectionStream ?? "")?.queryItems?.filter { $0.name != "path" }.map { "\($0.name)=\($0.value ?? "")" }.joined(separator: "&") ?? "none"
                        KogPerf.log.notice("KogPerf inspector: \(state) | device \(store.current?.isDevice == true) | active \(store.channelInspectionActive) | stream \(stream) | at \(String(format: "%.2f", store.channelInspectionPosition))")
                    }
                    try? await Task.sleep(nanoseconds: 33_000_000)
                }
            }
            .onDisappear { requestGeneration += 1; pending?.cancel(); pending = nil }
        }
    }

    @MainActor private func update() async {
        guard store.channelInspectionActive, let track = store.current else { snapshot = ChannelSnapshot(); return }
        let stream = store.channelInspectionStream ?? ""
        let key = track.id + stream
        if identity != key {
            identity = key; windows.removeAll(); snapshot = ChannelSnapshot()
            requestGeneration += 1; pending?.cancel(); pending = nil; lastRequest = .distantPast
        }
        if track.isDevice {
            let result = await store.localChannelSnapshot()
            if store.current?.id == track.id { snapshot = result }
            return
        }
        let position = store.channelInspectionPosition
        let current = windows.first { $0.contains(position) }
        if let current { snapshot = current.snapshot(at: position, playing: store.playing) }
        else { snapshot = ChannelSnapshot(description: ChannelDescription(backend: "Remote decoder", kind: "pending", detail: "Waiting for channel data from the streaming decoder…")) }
        let requested: Double?
        if let current {
            requested = position > current.end - 0.3 && !windows.contains(where: { $0.start >= current.end }) ? current.end + 0.001 : nil
        } else { requested = position }
        guard let requested, pending == nil, Date().timeIntervalSince(lastRequest) >= 0.4 else { return }
        lastRequest = Date(); let generation = requestGeneration
        pending = Task { @MainActor in
            defer { if requestGeneration == generation { pending = nil } }
            do {
                let reply = try await store.api.channelWindow(stream: stream, position: requested)
                guard !Task.isCancelled, identity == key, requestGeneration == generation else { return }
                if let window = reply.window {
                    windows.removeAll { $0.start == window.start }; windows.append(window)
                    if windows.count > 3 { windows.removeFirst(windows.count - 3) }
                } else if windows.isEmpty { snapshot.description.detail = reply.detail ?? "Waiting for channel data…" }
            } catch {
                KogPerf.log.notice("KogPerf inspector request failed: \(error)")
                if !Task.isCancelled, identity == key, windows.isEmpty { snapshot.description.detail = error.localizedDescription }
            }
        }
    }
}

/// One channel as one dense row: name, a thin 88-key keyboard with the
/// sounding keys lit, the notes and instrument under it, and a level bar.
/// Tap for the channel's controls and effects.
private struct ChannelKeyboardView: View {
    let channel: MusicalChannel
    @State private var details = false
    private var level: Double { channel.level.isFinite ? min(1, max(0, channel.level)) : 0 }

    var body: some View {
        VStack(alignment: .leading, spacing: 2) {
            HStack(alignment: .center, spacing: 6) {
                Text(channel.name).font(.system(size: 10, weight: .semibold)).lineLimit(2)
                    .foregroundStyle(channel.active ? .white : Palette.muted)
                    .frame(width: 58, alignment: .leading)
                VStack(alignment: .leading, spacing: 1) {
                    MiniKeyboard(notes: channel.notes, relative: channel.fields.contains { $0.name == "Pitch basis" && $0.value.hasPrefix("Relative") })
                        .frame(height: 16)
                    HStack(spacing: 6) {
                        Text(channel.notes.isEmpty ? (channel.active ? channel.kind.uppercased() : "—") : channel.notes.map { $0.name + ($0.held ? "" : "~") }.joined(separator: " "))
                            .font(.system(size: 9, design: .monospaced)).lineLimit(1)
                        Spacer(minLength: 0)
                        Text(channel.instrument).font(.system(size: 9)).foregroundStyle(Palette.muted).lineLimit(1)
                    }
                }
                ZStack(alignment: .bottom) {
                    Capsule().fill(Palette.muted.opacity(0.25))
                    Capsule().fill(Palette.accent).frame(height: 28 * level)
                }
                .frame(width: 4, height: 28)
                .accessibilityLabel("\(channel.name) level \(Int((level * 100).rounded())) percent")
            }
            if details && !channel.fields.isEmpty {
                Text(channel.fields.map(\.label).joined(separator: " · ")).font(.system(size: 9))
                    .foregroundStyle(Palette.muted).frame(maxWidth: .infinity, alignment: .leading).padding(.leading, 64)
            }
        }
        .padding(.vertical, 3).padding(.horizontal, 6)
        .contentShape(.rect)
        .onTapGesture { withAnimation(.snappy) { details.toggle() } }
    }
}

/// A piano keyboard from A0 to C8 that fits its width.
private struct MiniKeyboard: View {
    let notes: [ChannelNote]
    var relative = false
    private static let low = 21, high = 108

    var body: some View {
        Canvas { context, size in
            let whites = (Self.low...Self.high).filter { ![1, 3, 6, 8, 10].contains($0 % 12) }.count
            let whiteWidth = size.width / Double(whites)
            var lit = [Int: ChannelNote]()
            for note in notes where note.key.isFinite { lit[Int(note.key.rounded())] = note }
            for pass in [false, true] {
                var white = 0
                for key in Self.low...Self.high {
                    let black = [1, 3, 6, 8, 10].contains(key % 12)
                    if black == pass {
                        let note = lit[key]
                        let x = Double(white) * whiteWidth - (black ? whiteWidth * 0.32 : 0)
                        let width = black ? whiteWidth * 0.64 : max(1, whiteWidth - 0.5)
                        let height = black ? size.height * 0.6 : size.height
                        let color: Color = note.map { $0.held ? Color(red: 0.31, green: 0.76, blue: 0.97) : Color(red: 0.44, green: 0.85, blue: 0.67) }
                            ?? (black ? Color(red: 0.09, green: 0.11, blue: 0.13) : Color(red: 0.86, green: 0.87, blue: 0.89))
                        context.fill(Path(CGRect(x: x, y: 0, width: width, height: height)), with: .color(color))
                        if let note, !relative, abs(note.key - note.key.rounded()) > 0.25 {
                            let bend = x + width / 2 + (note.key - note.key.rounded()) * width
                            context.fill(Path(CGRect(x: bend - 0.75, y: 1, width: 1.5, height: height - 2)), with: .color(.orange))
                        }
                    }
                    if !black { white += 1 }
                }
            }
        }
        .accessibilityHidden(true)
    }
}

private struct ChannelTrackerView: View {
    let snapshot: ChannelSnapshot
    let follow: Bool
    /// Column widths in characters per channel; they grow to fit the rows
    /// shown so columns stay put, and start over for a new source.
    @State private var widths = [Int: [Int]]()
    @State private var source = ""
    // The Spleen 6x12 pixel font, as in the desktop and web trackers.
    // 9 pt (not its native 12): more rows and channels on a phone screen.
    private let pixel = Font.custom("Spleen 6x12", fixedSize: 9)
    private let char: CGFloat = 4.5
    private let colours: [Color] = [Color(red: 0.93, green: 0.96, blue: 0.97), Color(red: 0.35, green: 0.78, blue: 0.94),
                                    Color(red: 0.56, green: 0.86, blue: 0.49), Color(red: 0.89, green: 0.61, blue: 0.95)]
    private func chars(_ channel: Int) -> [Int] { widths[channel] ?? TrackerColumns.limits.map(\.0) }
    private func columnWidth(_ channel: Int) -> CGFloat { CGFloat(chars(channel).reduce(0, +) + 3) * char + 10 }
    private func fit() {
        let next = "\(snapshot.description.backend)/\(snapshot.channels.count)"
        var grown = next == source ? widths : [:]
        for row in snapshot.rows {
            for channel in snapshot.channels {
                let parts = TrackerColumns.parts(row.cells.filter { $0.channel == channel.id })
                let current = grown[channel.id] ?? TrackerColumns.limits.map(\.0)
                grown[channel.id] = current.indices.map { max(current[$0], min(TrackerColumns.limits[$0].1, parts[$0].count)) }
            }
        }
        source = next
        if grown != widths { widths = grown }
    }
    var body: some View {
        ScrollViewReader { reader in
            ScrollView([.horizontal,.vertical]) {
                LazyVStack(alignment:.leading,spacing:0) {
                    HStack(spacing:0) {
                        Text("ROW").foregroundStyle(Color(red: 0.42, green: 0.52, blue: 0.58)).frame(width:char * 13,alignment:.leading)
                        ForEach(Array(snapshot.channels.enumerated()),id:\.element.id) { index,channel in
                            Text(String(format:"%02d ",index + 1) + channel.name).lineLimit(1)
                                .foregroundStyle(Color(red: 0.66, green: 0.77, blue: 0.82))
                                .frame(width:columnWidth(channel.id),alignment:.leading)
                        }
                        Text("SONG").foregroundStyle(Color(red: 0.42, green: 0.52, blue: 0.58))
                    }.padding(.vertical,3).padding(.leading,5).background(Color(red: 0.06, green: 0.1, blue: 0.13))
                    ForEach(Array(snapshot.rows.enumerated()),id:\.offset) { index,row in
                        let current = snapshot.currentRow == index
                        HStack(spacing:0) {
                            Text(row.label).foregroundStyle(current ? .white : Color(red: 0.85, green: 0.72, blue: 0.35))
                                .frame(width:char * 13,alignment:.leading)
                            ForEach(snapshot.channels) { channel in
                                let parts = TrackerColumns.parts(row.cells.filter { $0.channel == channel.id })
                                let chars = chars(channel.id)
                                HStack(spacing:char) {
                                    ForEach(0..<4,id:\.self) { column in
                                        let blank = parts[column].isEmpty
                                        Text(blank ? (column == 0 ? "---" : "..") : parts[column]).lineLimit(1)
                                            .foregroundStyle(blank ? Color(red: 0.2, green: 0.27, blue: 0.31) : colours[column])
                                            .frame(width:CGFloat(chars[column]) * char,alignment:.leading).clipped()
                                    }
                                }
                                .padding(.leading,5)
                                .frame(width:columnWidth(channel.id),alignment:.leading)
                                .overlay(alignment:.leading) { Rectangle().fill(Color(red: 0.16, green: 0.23, blue: 0.27)).frame(width:1) }
                            }
                            Text(row.global.map { "\($0.name) \($0.value)" }.joined(separator:" ")).lineLimit(1)
                                .foregroundStyle(Color(red: 0.51, green: 0.83, blue: 0.73))
                        }
                        .padding(.leading,4).frame(height:11.5)
                        .background(current ? Color(red: 0.11, green: 0.29, blue: 0.37) : index % 4 == 0 ? Color(red: 0.06, green: 0.09, blue: 0.11) : Color.clear)
                        .id(index)
                    }
                }
                .font(pixel)
            }
            // Short content sits at the top-left (a two-way scroll view
            // centers it, leaving a gap above the rows).
            .defaultScrollAnchor(.topLeading)
            .background(Color(red: 0.03, green: 0.04, blue: 0.05))
            .onAppear(perform: fit)
            .onChange(of:snapshot.rows) { _,_ in fit() }
            .onChange(of:snapshot.currentRow) { _,index in if follow,let index { reader.scrollTo(index,anchor:UnitPoint(x: 0, y: 0.5)) } }
            .onChange(of:snapshot.rows.first?.time) { _,_ in if follow,let index=snapshot.currentRow { reader.scrollTo(index,anchor:UnitPoint(x: 0, y: 0.5)) } }
        }
    }
}

/// Debug builds: `-kogInspectorMode N` opens the inspector on a view
/// (0 keys, 1 tracker, 2 both, 3 MML, 4 roll) for screenshot runs.
enum KogInspectorDefaults {
    static var mode: Int {
        #if DEBUG
        if let mode = UserDefaults.standard.object(forKey: "kogInspectorMode") as? Int { return mode }
        if let text = UserDefaults.standard.string(forKey: "kogInspectorMode"), let mode = Int(text) { return mode }
        #endif
        return 2
    }
}
