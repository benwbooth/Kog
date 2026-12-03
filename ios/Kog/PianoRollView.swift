import SwiftUI

#if KOG_NATIVE_AUDIO
@_silgen_name("kog_piano_roll_new") private func rollNew() -> OpaquePointer?
@_silgen_name("kog_piano_roll_free") private func rollFree(_ roll: OpaquePointer?)
@_silgen_name("kog_piano_roll_update") private func rollUpdate(_ roll: OpaquePointer?, _ snapshot: UnsafePointer<CChar>?) -> UnsafeMutablePointer<CChar>?
@_silgen_name("kog_audio_string_free") private func rollStringFree(_ value: UnsafeMutablePointer<CChar>)
#endif

/// The piano roll as the desktop draws it (ChannelInspector.qml): each
/// channel's notes as bars at their pitch, scrolling left as the song plays,
/// built by the shared Rust roll from the inspector's snapshots.
struct RollLane: Decodable, Equatable { var id: Int; var name: String; var hue: Double; var low: Double; var high: Double }
struct RollBar: Decodable, Equatable { var lane: Int; var key: Double; var start: Double; var end: Double; var velocity: Double }
struct RollView: Decodable, Equatable {
    var position = 0.0
    var lanes = [RollLane]()
    var bars = [RollBar]()
}

final class PianoRollModel {
    #if KOG_NATIVE_AUDIO
    private let roll = rollNew()
    #endif
    private let encoder: JSONEncoder = { let e = JSONEncoder(); e.keyEncodingStrategy = .convertToSnakeCase; return e }()
    private(set) var view = RollView()
    private(set) var received = Date()

    deinit {
        #if KOG_NATIVE_AUDIO
        rollFree(roll)
        #endif
    }

    func update(_ snapshot: ChannelSnapshot) {
        #if KOG_NATIVE_AUDIO
        guard let data = try? encoder.encode(snapshot), let json = String(data: data, encoding: .utf8) else { return }
        guard let reply = json.withCString({ rollUpdate(roll, $0) }) else { return }
        defer { rollStringFree(reply) }
        if let next = try? JSONDecoder().decode(RollView.self, from: Data(String(cString: reply).utf8)) { view = next; received = Date() }
        #endif
    }
}

struct PianoRollView: View {
    let model: PianoRollModel
    let playing: Bool
    var separate = true
    private static let seconds = 8.0
    private static let lead = 0.3
    private static let gutter = 34.0

    var body: some View {
        // The model is a plain class: everything that depends on it sits in
        // the timeline, which redraws (the empty-roll text outside it never
        // went away).
        TimelineView(.animation(paused: !playing)) { timeline in
            ZStack {
                Canvas { context, size in
                    let roll = model.view
                    let clock = roll.position + (playing ? min(Self.lead, timeline.date.timeIntervalSince(model.received)) : 0)
                    draw(&context, size: size, roll: roll, clock: clock)
                }
                if model.view.lanes.isEmpty {
                    Text(playing ? "Waiting for notes…" : "Play a song to see its notes.").font(.caption).foregroundStyle(Palette.muted)
                }
            }
        }
        .background(Color(red: 0.059, green: 0.090, blue: 0.110))
        .clipShape(RoundedRectangle(cornerRadius: 10))
    }

    private struct Band { var lanes: [Int]; var low: Double; var high: Double; var top: Double; var height: Double }

    private func bands(_ roll: RollView, height: Double) -> [Band] {
        let groups: [[Int]] = separate ? roll.lanes.indices.map { [$0] } : (roll.lanes.isEmpty ? [] : [Array(roll.lanes.indices)])
        let half = separate ? 6.0 : 12.0
        let size = groups.isEmpty ? height : height / Double(groups.count)
        return groups.enumerated().map { index, lanes in
            let played = lanes.map { roll.lanes[$0] }.filter { $0.low <= $0.high }
            var low = 60 - half, high = 60 + half
            if !played.isEmpty {
                low = floor(played.map(\.low).min()!) - 1
                high = ceil(played.map(\.high).max()!) + 1
                let middle = (low + high) / 2
                low = min(low, middle - half); high = max(high, middle + half)
            }
            return Band(lanes: lanes, low: low, high: high, top: Double(index) * size, height: size)
        }
    }

    private func draw(_ context: inout GraphicsContext, size: CGSize, roll: RollView, clock: Double) {
        let perSecond = max(1, (size.width - Self.gutter) / Self.seconds)
        let since = clock - Self.seconds
        for band in bands(roll, height: size.height) {
            let row = band.height / (band.high - band.low + 1)
            func y(_ key: Double) -> Double { band.top + band.height - (key - band.low + 1) * row }
            var key = ceil(band.low)
            while key <= band.high {
                if [1, 3, 6, 8, 10].contains((Int(key) % 12 + 12) % 12) {
                    context.fill(Path(CGRect(x: Self.gutter, y: y(key), width: size.width - Self.gutter, height: row)),
                                 with: .color(Color(red: 0.071, green: 0.114, blue: 0.137)))
                }
                if Int(key) % 12 == 0 && row * 12 > 14 {
                    context.draw(Text("C\(Int(key) / 12 - 1)").font(.system(size: 9, design: .monospaced)).foregroundColor(Color(red: 0.435, green: 0.529, blue: 0.58)),
                                 at: CGPoint(x: 4, y: y(key) + row / 2), anchor: .leading)
                }
                key += 1
            }
            for bar in roll.bars where bar.end >= since && band.lanes.contains(bar.lane) {
                let lane = roll.lanes[bar.lane]
                let start = max(Self.gutter, Self.gutter + (bar.start - since) * perSecond)
                let end = bar.end >= roll.position - 0.000001 ? clock : bar.end
                let x2 = Self.gutter + (end - since) * perSecond
                context.fill(Path(CGRect(x: start, y: y(bar.key) + 1, width: max(2, x2 - start), height: max(2, row - 2))),
                             with: .color(Color(hue: lane.hue / 360, saturation: 0.65, brightness: 0.85).opacity(0.45 + 0.55 * min(1, bar.velocity))))
            }
            context.fill(Path(CGRect(x: 0, y: band.top + band.height - 1, width: size.width, height: 1)), with: .color(Color(red: 0.165, green: 0.227, blue: 0.267)))
            let names = band.lanes.map { roll.lanes[$0] }
            for (i, lane) in names.prefix(4).enumerated() {
                context.draw(Text(lane.name).font(.caption2.weight(.semibold)).foregroundColor(Color(hue: lane.hue / 360, saturation: 0.6, brightness: 0.95)),
                             at: CGPoint(x: Self.gutter + 6 + Double(i) * 70, y: band.top + 8), anchor: .leading)
            }
        }
    }
}
