import Foundation
import os

/// Where the time goes on the phone: UI-thread stalls, how often the store
/// makes views redraw, slow backend calls. Read with the device log
/// (`idevicesyslog -p Acorn | grep KogPerf`); cheap enough to leave on.
enum KogPerf {
    static let log = Logger(subsystem: "org.kog.player", category: "perf")

    /// A thread that asks the main thread to answer every 50 ms and logs
    /// whenever it took much longer.
    static func startWatchdog() {
        log.notice("KogPerf started")
        let thread = Thread {
            while true {
                let asked = DispatchTime.now()
                let answered = DispatchSemaphore(value: 0)
                DispatchQueue.main.async { answered.signal() }
                answered.wait()
                let ms = Double(DispatchTime.now().uptimeNanoseconds - asked.uptimeNanoseconds) / 1e6
                if ms > 80 { log.notice("KogPerf main thread stalled \(Int(ms)) ms") }
                Thread.sleep(forTimeInterval: 0.05)
            }
        }
        thread.qualityOfService = .utility
        thread.name = "KogPerf watchdog"
        thread.start()
    }

    static func time<T>(_ label: @autoclosure () -> String, over limit: Double = 8, _ work: () throws -> T) rethrows -> T {
        let start = DispatchTime.now()
        defer {
            let ms = Double(DispatchTime.now().uptimeNanoseconds - start.uptimeNanoseconds) / 1e6
            if ms > limit { let text = label(); log.notice("KogPerf \(text) took \(Int(ms)) ms") }
        }
        return try work()
    }
}
