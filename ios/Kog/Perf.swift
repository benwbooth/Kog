import AVFoundation
import Foundation
import os

/// Where the time goes on the phone: UI-thread stalls, how often the store
/// makes views redraw, slow backend calls. Read with the device log
/// (`idevicesyslog -p Acorn | grep KogPerf`); cheap enough to leave on.
enum KogPerf {
    /// NSLog: it reaches the USB device log (idevicesyslog) for sure; the
    /// unified Logger's lines from the app didn't show up there.
    /// Public, or the device log shows only "<private>".
    struct Log { func notice(_ text: String) { os_log("%{public}@", log: .default, type: .default, text) } }
    static let log = Log()

    private static let lock = NSLock()
    private static var worstStall = 0
    private static var gaps = 0
    /// Counted for the 30-second summary.
    static func noteGap() { lock.lock(); gaps += 1; lock.unlock() }
    private static func noteStall(_ ms: Int) { lock.lock(); worstStall = max(worstStall, ms); lock.unlock() }
    /// Every 30 s: proof the log works, and how the last 30 s went.
    private static func summary(playing: Bool) {
        lock.lock(); let stall = worstStall, count = gaps; worstStall = 0; gaps = 0; lock.unlock()
        let session = AVAudioSession.sharedInstance()
        log.notice("KogPerf summary: playing \(playing), worst UI stall \(stall) ms, audio gaps \(count), output latency \(Int((session.outputLatency + session.ioBufferDuration) * 1000)) ms on \(session.currentRoute.outputs.first?.portType.rawValue ?? "?")")
    }

    /// A thread that asks the main thread to answer every 50 ms and logs
    /// whenever it took much longer.
    static func startWatchdog() {
        log.notice("KogPerf started")
        let thread = Thread {
            var ticks = 0
            while true {
                let asked = DispatchTime.now()
                let answered = DispatchSemaphore(value: 0)
                DispatchQueue.main.async { answered.signal() }
                answered.wait()
                let ms = Double(DispatchTime.now().uptimeNanoseconds - asked.uptimeNanoseconds) / 1e6
                noteStall(Int(ms))
                if ms > 50 { log.notice("KogPerf main thread stalled \(Int(ms)) ms") }
                ticks += 1
                if ticks % 600 == 0 { summary(playing: KogPerf.playing) }
                Thread.sleep(forTimeInterval: 0.05)
            }
        }
        thread.qualityOfService = .utility
        thread.name = "KogPerf watchdog"
        thread.start()
    }

    /// Set by the store; read by the summary.
    nonisolated(unsafe) static var playing = false

    static func time<T>(_ label: @autoclosure () -> String, over limit: Double = 8, _ work: () throws -> T) rethrows -> T {
        let start = DispatchTime.now()
        defer {
            let ms = Double(DispatchTime.now().uptimeNanoseconds - start.uptimeNanoseconds) / 1e6
            if ms > limit { let text = label(); log.notice("KogPerf \(text) took \(Int(ms)) ms") }
        }
        return try work()
    }
}
