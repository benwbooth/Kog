import AVFoundation
import MediaToolbox
import SwiftUI

/// The audio callbacks only copy a bounded window. Drawing and spectrum work
/// run on the UI clock, and a busy UI never blocks the audio render thread.
final class AudioVisualization: @unchecked Sendable {
    private static let size = 2048
    private let lock = NSLock()
    /// The newest samples, a ring (the desktop's analysis uses 2048).
    private var ring = [Float](repeating: 0, count: AudioVisualization.size)
    private var cursor = 0
    private var updated = Date.distantPast
    private var sampleRate = 48_000.0
    private var processingFormat = AudioStreamBasicDescription()

    func reset() { lock.lock(); ring = [Float](repeating: 0, count: Self.size); updated = .distantPast; lock.unlock() }
    func accept(_ buffers: UnsafePointer<AudioBufferList>, frames: Int, format: AudioStreamBasicDescription) {
        guard frames > 0, format.mFormatID == kAudioFormatLinearPCM,
              lock.try() else { return }
        defer { lock.unlock() }
        let list = UnsafeMutableAudioBufferListPointer(UnsafeMutablePointer(mutating: buffers))
        guard let buffer = list.first, let data = buffer.mData else { return }
        let channels = max(1, Int(buffer.mNumberChannels))
        let count = min(frames, Self.size)
        if format.mFormatFlags & kAudioFormatFlagIsFloat != 0 && format.mBitsPerChannel == 32 {
            let source = data.assumingMemoryBound(to: Float.self)
            for i in 0..<count { ring[(cursor + i) % Self.size] = source[i * channels] }
        } else if format.mFormatFlags & kAudioFormatFlagIsSignedInteger != 0 && format.mBitsPerChannel == 16 {
            let source = data.assumingMemoryBound(to: Int16.self)
            for i in 0..<count { ring[(cursor + i) % Self.size] = Float(source[i * channels]) / 32768 }
        } else { return }
        cursor = (cursor + count) % Self.size
        sampleRate = format.mSampleRate; updated = Date()
    }
    /// The window, oldest first; empty when nothing has played lately.
    func snapshot() -> (samples: [Float], rate: Double) {
        lock.lock(); defer { lock.unlock() }
        guard Date().timeIntervalSince(updated) < 0.4 else { return ([], sampleRate) }
        return (Array(ring[cursor...] + ring[..<cursor]), sampleRate)
    }
    /// The desktop visualizer's frame: 256 scope samples and 40 bands (0…1).
    func frame() -> (wave: [Float], bands: [Float]) {
        let (samples, rate) = snapshot()
        guard !samples.isEmpty else { return ([], []) }
        #if KOG_NATIVE_AUDIO
        var wave = [Float](repeating: 0, count: 256), bands = [Float](repeating: 0, count: 40)
        samples.withUnsafeBufferPointer { input in
            wave.withUnsafeMutableBufferPointer { w in
                bands.withUnsafeMutableBufferPointer { b in
                    visualizerFrame(input.baseAddress!, input.count, UInt32(rate), w.baseAddress!, b.baseAddress!)
                }
            }
        }
        return (wave, bands)
        #else
        return (Array(samples.suffix(256)), [])
        #endif
    }
    /// The playing row's six-bar meter, measured as the desktop does.
    func levels() -> [Float] {
        let (samples, rate) = snapshot()
        guard !samples.isEmpty else { return [] }
        #if KOG_NATIVE_AUDIO
        var levels = [Float](repeating: 0, count: 8)
        let count = samples.withUnsafeBufferPointer { input in
            levels.withUnsafeMutableBufferPointer { meterLevels(input.baseAddress!, input.count, UInt32(rate), $0.baseAddress!) }
        }
        return Array(levels.prefix(count))
        #else
        return []
        #endif
    }
    @MainActor func attach(to item: AVPlayerItem) async {
        guard let track = try? await item.asset.loadTracks(withMediaType: .audio).first, !Task.isCancelled else { return }
        let retained = Unmanaged.passRetained(self).toOpaque()
        var callbacks = MTAudioProcessingTapCallbacks(version: kMTAudioProcessingTapCallbacksVersion_0,
            clientInfo: retained,
            init: { _, client, storage in storage.pointee = client },
            finalize: { tap in Unmanaged<AudioVisualization>.fromOpaque(MTAudioProcessingTapGetStorage(tap)).release() },
            prepare: { tap, _, format in
                Unmanaged<AudioVisualization>.fromOpaque(MTAudioProcessingTapGetStorage(tap)).takeUnretainedValue().processingFormat = format.pointee
            }, unprepare: nil,
            process: { tap, count, _, buffers, provided, flags in
                guard MTAudioProcessingTapGetSourceAudio(tap, count, buffers, flags, nil, provided) == noErr else { return }
                let visualization = Unmanaged<AudioVisualization>.fromOpaque(MTAudioProcessingTapGetStorage(tap)).takeUnretainedValue()
                visualization.accept(buffers, frames: provided.pointee, format: visualization.processingFormat)
            })
        var tap: MTAudioProcessingTap?
        guard MTAudioProcessingTapCreate(kCFAllocatorDefault, &callbacks, kMTAudioProcessingTapCreationFlag_PostEffects, &tap) == noErr,
              let tap else { Unmanaged<AudioVisualization>.fromOpaque(retained).release(); return }
        let parameters = AVMutableAudioMixInputParameters(track: track)
        parameters.audioTapProcessor = tap
        let mix = AVMutableAudioMix(); mix.inputParameters = [parameters]
        item.audioMix = mix
    }
}

#if KOG_NATIVE_AUDIO
@_silgen_name("kog_visualizer_frame")
private func visualizerFrame(_ samples: UnsafePointer<Float>, _ count: Int, _ rate: UInt32,
                             _ wave: UnsafeMutablePointer<Float>, _ bands: UnsafeMutablePointer<Float>)
@_silgen_name("kog_meter_levels")
private func meterLevels(_ samples: UnsafePointer<Float>, _ count: Int, _ rate: UInt32, _ levels: UnsafeMutablePointer<Float>) -> Int
#endif

/// The desktop's visualizations (Visualizer.qml / AudioVisualization.qml).
enum VisualizerMode: String, CaseIterable, Identifiable {
    case spectrum, waveform, spectrogram, radial, mirrored, trails
    var id: String { rawValue }
    var label: String {
        switch self {
        case .spectrum: "Spectrum"
        case .waveform: "Oscilloscope"
        case .spectrogram: "Spectrogram"
        case .radial: "Radial Spectrum"
        case .mirrored: "Mirrored Spectrum"
        case .trails: "Waveform Trails"
        }
    }
    var symbol: String {
        switch self {
        case .spectrum: "chart.bar.fill"
        case .waveform: "waveform.path"
        case .spectrogram: "square.grid.3x3.fill"
        case .radial: "sun.max.fill"
        case .mirrored: "chart.bar.xaxis"
        case .trails: "water.waves"
        }
    }
}

/// What a visualization remembers between frames (falling bars, history).
private final class VisualizerMemory {
    var displayed = [Float]()
    var spectra = [[Float]]()
    var waves = [[Float]]()
    var mode: VisualizerMode?
    static let historyLimit = 96
    func advance(_ frame: (wave: [Float], bands: [Float]), mode: VisualizerMode) {
        if mode != self.mode { spectra.removeAll(); waves.removeAll(); self.mode = mode }
        displayed = frame.bands.indices.map { max(frame.bands[$0], (displayed.indices.contains($0) ? displayed[$0] : 0) * 0.86) }
        if mode == .spectrogram, !frame.bands.isEmpty {
            spectra.append(frame.bands); if spectra.count > Self.historyLimit { spectra.removeFirst() }
        } else if mode == .trails, !frame.wave.isEmpty {
            waves.append(frame.wave); if waves.count > 10 { waves.removeFirst() }
        }
    }
}

struct VisualizerView: View {
    let audio: AudioVisualization
    var mode: VisualizerMode = .spectrum
    var playing = true
    var background = true
    @State private var memory = VisualizerMemory()
    private static let low = Color(red: 0.259, green: 0.875, blue: 0.639)
    private static let high = Color(red: 0.271, green: 0.729, blue: 1.0)
    private static let grid = Color(red: 0.141, green: 0.196, blue: 0.231)

    var body: some View {
        TimelineView(.animation(minimumInterval: 1.0 / 30, paused: !playing)) { _ in
            Canvas { context, size in
                let frame: (wave: [Float], bands: [Float]) = playing ? audio.frame() : ([], [])
                memory.advance(frame, mode: mode)
                draw(&context, size: size, wave: frame.wave)
            }
        }
        .background(background ? Color(red: 0.063, green: 0.098, blue: 0.122) : .clear)
        .accessibilityLabel("Live \(mode.label.lowercased())")
    }

    private func color(_ t: Double) -> Color {
        Color(red: 0.259 + (0.271 - 0.259) * t, green: 0.875 + (0.729 - 0.875) * t, blue: 0.639 + (1.0 - 0.639) * t)
    }

    private func draw(_ context: inout GraphicsContext, size: CGSize, wave: [Float]) {
        let padding = min(24, size.height * 0.08)
        let w = size.width - padding * 2, h = size.height - padding * 2
        let gradient = GraphicsContext.Shading.linearGradient(Gradient(colors: [Self.low, Self.high]), startPoint: CGPoint(x: 0, y: size.height), endPoint: CGPoint(x: size.width, y: 0))
        switch mode {
        case .spectrogram:
            let limit = VisualizerMemory.historyLimit
            let columns = memory.spectra.count
            let dx = w / Double(limit)
            for (column, values) in memory.spectra.enumerated() {
                let dy = h / Double(max(1, values.count))
                for (band, value) in values.enumerated() {
                    let t = Double(max(0, min(1, value)))
                    let fill = Color(red: 0.03 + 0.22 * t, green: 0.09 + 0.78 * t, blue: 0.14 + 0.68 * sin(t * .pi / 2))
                    context.fill(Path(CGRect(x: padding + Double(limit - columns + column) * dx, y: size.height - padding - Double(band + 1) * dy,
                                             width: ceil(dx), height: ceil(dy))), with: .color(fill))
                }
            }
        case .radial:
            let center = CGPoint(x: size.width / 2, y: size.height / 2)
            let radius = min(w, h) * 0.21, reach = min(w, h) * 0.25
            let count = memory.displayed.count
            for (i, strength) in memory.displayed.enumerated() where strength >= 0.004 {
                let angle = Double(i) * .pi * 2 / Double(count) - .pi / 2
                var path = Path()
                path.move(to: CGPoint(x: center.x + cos(angle) * radius, y: center.y + sin(angle) * radius))
                path.addLine(to: CGPoint(x: center.x + cos(angle) * (radius + reach * Double(strength)), y: center.y + sin(angle) * (radius + reach * Double(strength))))
                context.stroke(path, with: .color(color(Double(i) / Double(max(1, count - 1)))), style: StrokeStyle(lineWidth: max(1, min(6, radius * 0.07)), lineCap: .round))
            }
            context.stroke(Path(ellipseIn: CGRect(x: center.x - radius * 0.82, y: center.y - radius * 0.82, width: radius * 1.64, height: radius * 1.64)), with: .color(Self.grid), lineWidth: 1)
        case .waveform, .trails:
            gridLines(&context, size: size, padding: padding, h: h)
            let traces = mode == .trails ? memory.waves : [wave]
            for (age, trace) in traces.enumerated() where trace.count > 1 {
                var path = Path()
                for (i, value) in trace.enumerated() {
                    let point = CGPoint(x: padding + w * Double(i) / Double(trace.count - 1), y: size.height / 2 - Double(value) * h * 0.48)
                    if i == 0 { path.move(to: point) } else { path.addLine(to: point) }
                }
                var layer = context
                layer.opacity = pow(Double(age + 1) / Double(traces.count), 2) * (age == traces.count - 1 ? 1 : 0.4)
                layer.stroke(path, with: gradient, lineWidth: 2)
            }
        case .spectrum, .mirrored:
            gridLines(&context, size: size, padding: padding, h: h)
            let bars = memory.displayed
            let stride = w / Double(max(1, bars.count))
            let width = max(1, stride - min(3, stride * 0.22))
            for (i, value) in bars.enumerated() {
                let bar = Double(value) * h
                let x = padding + Double(i) * stride
                if mode == .mirrored {
                    context.fill(Path(CGRect(x: x, y: size.height / 2 - bar / 2, width: width, height: bar / 2)), with: gradient)
                    var faint = context; faint.opacity = 0.3
                    faint.fill(Path(CGRect(x: x, y: size.height / 2, width: width, height: bar / 2)), with: gradient)
                } else {
                    context.fill(Path(CGRect(x: x, y: size.height - padding - bar, width: width, height: bar)), with: gradient)
                }
            }
        }
    }

    private func gridLines(_ context: inout GraphicsContext, size: CGSize, padding: Double, h: Double) {
        for i in 1..<4 {
            let y = padding + h * Double(i) / 4
            var line = Path(); line.move(to: CGPoint(x: padding, y: y)); line.addLine(to: CGPoint(x: size.width - padding, y: y))
            context.stroke(line, with: .color(Self.grid), lineWidth: 1)
        }
    }
}

/// The playing row's level meter: six bars, as the desktop's playing row
/// (and the Dynamic Island) show.
struct LevelMeter: View {
    let audio: AudioVisualization
    var playing = true
    var tint: Color = .white

    var body: some View {
        TimelineView(.animation(minimumInterval: 1.0 / 20, paused: !playing)) { _ in
            Canvas { context, size in
                let levels = playing ? audio.levels() : []
                let count = 6
                let gap = size.width * 0.08
                let width = (size.width - gap * Double(count - 1)) / Double(count)
                for i in 0..<count {
                    let level = Double(i < levels.count ? levels[i] : 0)
                    let height = max(width, size.height * max(0.12, min(1, level)))
                    let rect = CGRect(x: Double(i) * (width + gap), y: (size.height - height) / 2, width: width, height: height)
                    context.fill(Path(roundedRect: rect, cornerRadius: width / 2), with: .color(tint))
                }
            }
        }
        .accessibilityLabel("Playing")
    }
}

/// Older callers: the waveform or the spectrum.
struct WaveformView: View {
    let audio: AudioVisualization
    var spectrum = false
    var playing = true
    var body: some View {
        VisualizerView(audio: audio, mode: spectrum ? .spectrum : .waveform, playing: playing, background: false)
    }
}
