import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import Qt.labs.platform as Platform

ApplicationWindow {
    id: root
    required property var app
    title: qsTr("Kog — %1").arg(mode === 3 ? qsTr("MML Score") : qsTr("Channel Inspector"))
    width: Math.min(1800, Screen.desktopAvailableWidth)
    height: 740
    minimumWidth: 640
    minimumHeight: 400
    color: "#10191f"
    palette: KogPalette {
        window: "#10191f"
        windowText: "#d7e6ed"
        text: "#d7e6ed"
        button: "#253944"
        buttonText: "#d7e6ed"
        base: "#192832"
        highlight: "#50c8ef"
    }
    property var frame: ({ channels: [], rows: [], description: {}, global: [] })
    readonly property var channels: frame.channels || []
    property var rows: []
    // Piano roll: bars per channel note from the last half minute.
    property var roll: ({ position: 0, lanes: [], bars: [] })
    readonly property real rollSeconds: 8
    property double rollReceived: 0
    // One roll per channel, or every channel in one.
    property bool rollSeparate: true
    property bool follow: true
    property int mode: 2
    readonly property var modeNames: [qsTr("Keyboards"), qsTr("Tracker"), qsTr("Keyboards + tracker"), qsTr("MML score"), qsTr("Piano roll")]
    // Open (or bring forward) the window showing one view.
    function showMode(next) {
        mode = next
        show()
        raise()
        requestActivate()
    }
    // MML score: the playing bar arrives as highlighted rich text, the other
    // bars are fetched once per score revision by their delegates.
    // Each piece of the MML state is its own property so a change in one (the
    // recording progress message ticks every second) does not rebuild the list.
    property string mmlMessage: ""
    property string mmlHeader: ""
    property int mmlRevision: 0
    readonly property var guide: mmlGuide
    // Only these change while a bar plays, so other bars are not re-laid out.
    property int mmlCurrent: -1
    property string mmlCurrentHtml: ""
    property int lastRefreshMode: -1
    property real lastRefreshPos: -1
    property string lastRefreshState: ""
    property string lastRefreshFile: ""
    property int lastRefreshRev: 0
    property int _fetchedRev: -1
    function refresh() {
        if (!visible || visibility === Window.Minimized) return
        const pstate = app.playback_state || "stopped"
        const isPlaying = pstate === "playing"
        const curPos = Number(app.position_seconds || 0)
        const curFile = String(app.current_file || "")
        if (!isPlaying && !frame.seeking &&
            lastRefreshState === pstate &&
            lastRefreshMode === mode &&
            lastRefreshPos === curPos &&
            lastRefreshFile === curFile &&
            _fetchedRev === lastRefreshRev) {
            return
        }
        lastRefreshState = pstate
        lastRefreshMode = mode
        lastRefreshPos = curPos
        lastRefreshFile = curFile
        _fetchedRev = lastRefreshRev
        if (mode === 3) {
            try {
                const next = JSON.parse(app.mml_state())
                if (next.message !== mmlMessage) mmlMessage = next.message
                if ((next.header || "") !== mmlHeader) mmlHeader = next.header || ""
                // Grow or shrink the list in place: replacing the model would
                // reset the view to the top.
                while (mmlModel.count < next.bars) mmlModel.append({})
                if (mmlModel.count > next.bars) mmlModel.remove(next.bars, mmlModel.count - next.bars)
                if (next.revision !== mmlRevision) mmlRevision = next.revision
                if (next.current !== mmlCurrent) mmlCurrent = next.current
                if (next.currentHtml !== mmlCurrentHtml) mmlCurrentHtml = next.currentHtml
            } catch (_) { }
            return
        }
        if (mode === 4) {
            try {
                roll = JSON.parse(app.piano_roll())
                rollReceived = Date.now()
                pianoRoll.update()
            } catch (_) { }
            return
        }
        try {
            const wantTracker = (mode === 1 || mode === 2)
            const next = JSON.parse(app.channel_snapshot(wantTracker))
            const nextRows = wantTracker ? (next.rows || []) : []
            if (!sameRows(rows, nextRows)) rows = nextRows
            frame = next
        } catch (_) { }
    }
    function sameFields(a, b) {
        if (a.length !== b.length) return false
        for (let i = 0; i < a.length; ++i)
            if (a[i].name !== b[i].name || a[i].value !== b[i].value) return false
        return true
    }
    function sameRows(a, b) {
        if (a.length !== b.length) return false
        for (let i = 0; i < a.length; ++i) {
            const x = a[i], y = b[i]
            if (x.time !== y.time || x.label !== y.label || x.cells.length !== y.cells.length || !sameFields(x.global || [], y.global || [])) return false
            for (let j = 0; j < x.cells.length; ++j) {
                const p = x.cells[j], q = y.cells[j]
                if (p.channel !== q.channel || p.notes !== q.notes || p.instrument !== q.instrument || p.volume !== q.volume || !sameFields(p.effects || [], q.effects || [])) return false
            }
        }
        return true
    }
    function fields(items) { return (items || []).map(f => f.name + " " + f.value).join(" · ") }
    function relativePitch(channel) {
        return (channel.fields || []).some(f => f.name === "Pitch basis" && f.value.indexOf("Relative") === 0)
    }
    function noteText(notes, showOffsets = true) {
        return (notes || []).map(n => {
            const k = Math.round(n.key)
            const names = ["C", "C♯", "D", "D♯", "E", "F", "F♯", "G", "G♯", "A", "A♯", "B"]
            return names[((k % 12) + 12) % 12] + (Math.floor(k / 12) - 1) + (showOffsets && Math.abs(n.key - k) > 0.02 ? " " + Math.round((n.key - k) * 100) + "¢" : "")
        }).join("  ")
    }
    function cellText(row, channel) {
        return (row.cells || []).filter(c => c.channel === channel).map(c =>
            [c.notes, c.instrument, c.volume, fields(c.effects)].filter(v => v).join(" ")).join(" | ")
    }
    // Tracker cells as classic columns: note, instrument, volume, effects.
    // Effects named FX are the tracker's own effect columns; their values
    // stand alone.
    function isFxField(name) {
        if (!name || !name.startsWith("FX")) return false
        for (let i = 2; i < name.length; ++i) {
            const c = name.charCodeAt(i)
            if (c < 48 || c > 57) return false
        }
        return true
    }
    function cellParts(row, channel) {
        const cells = (row.cells || []).filter(c => c.channel === channel)
        const first = key => (cells.find(c => c[key]) || {})[key] || ""
        return [
            cells.map(c => c.notes).filter(v => v).join(" "),
            first("instrument"),
            first("volume"),
            cells.reduce((all, c) => all.concat(c.effects || []), []).map(f => isFxField(f.name) ? f.value : f.name + " " + f.value).join(" ")
        ]
    }
    // Column widths in characters, per channel: they grow to fit what has
    // been shown (within limits) so columns stay put from row to row.
    readonly property var trackerLimits: [[3, 7], [2, 8], [2, 4], [3, 18]]
    property var trackerWidths: ({})
    property string trackerSource: ""
    // Ids of the channels, which change far less often than the 30 Hz frame:
    // tracker layout binds to these so a new frame does not lay it out again.
    property var channelIds: []
    // The newest row already measured; only rows after it are measured.
    property real trackerFitted: -1
    function fitTracker() {
        const source = (frame.description && frame.description.backend || "") + "/" + channelIds.join(",")
        const fresh = source !== trackerSource
        const widths = fresh ? {} : Object.assign({}, trackerWidths)
        let changed = fresh
        const after = fresh ? -1 : trackerFitted
        for (const row of rows) {
            if (row.time <= after) continue
            trackerFitted = Math.max(trackerFitted, row.time)
            for (const id of channelIds) {
                const channel = { id: id }
                const parts = cellParts(row, channel.id)
                const current = widths[channel.id] || trackerLimits.map(l => l[0])
                const next = current.map((w, i) => Math.max(w, Math.min(trackerLimits[i][1], parts[i].length)))
                if (next.some((w, i) => w !== current[i]) || !widths[channel.id]) { widths[channel.id] = next; changed = true }
            }
        }
        trackerSource = source
        if (changed) trackerWidths = widths
    }
    function columnChars(channel) { return trackerWidths[channel] || trackerLimits.map(l => l[0]) }
    // One character of the tracker font, and the width of a channel's column.
    // Use 8px (rather than 6px for Spleen 6x12) so 3-char notes ("D-3", "F#3")
    // and 2-char inst/vol cells never elide under ~7.5px monospace fallback fonts.
    readonly property int trackerChar: 8
    function naturalWidth(channel) {
        const chars = columnChars(channel)
        return (chars[0] + chars[1] + chars[2] + chars[3] + 3) * trackerChar + 12
    }
    // Columns share any room left in the window, so the tracker fills it.
    property real trackerRoom: 0
    readonly property real trackerSpare: channelIds.length
        ? Math.max(0, (trackerRoom - channelIds.reduce((sum, id) => sum + naturalWidth(id), 0)) / channelIds.length) : 0
    function channelWidth(channel) { return naturalWidth(channel) + trackerSpare }
    onRowsChanged: fitTracker()
    FontLoader { source: Qt.resolvedUrl("fonts/spleen-6x12.otf") }
    onChannelsChanged: {
        const ids = channels.map(c => c.id)
        if (ids.join(",") !== channelIds.join(",")) {
            channelIds = ids
            trackerFitted = -1
            fitTracker()
        }
    }
    onModeChanged: { lastRefreshRev += 1; if (visible) refresh() }
    onVisibleChanged: if (visible) { lastRefreshRev += 1; refresh() }
    Timer { interval: 33; repeat: true; running: root.visible && root.visibility !== Window.Minimized; onTriggered: root.refresh() }
    Shortcut { sequence: "Escape"; onActivated: root.hide() }
    header: ToolBar {
        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 12
            anchors.rightMargin: 12
            Label { text: qsTr("Channels"); font.bold: true }
            // Every view is one click away instead of hidden in a drop-down.
            TabBar {
                objectName: "channelInspectorMode"
                currentIndex: root.mode
                Repeater {
                    model: root.modeNames
                    TabButton {
                        required property string modelData
                        required property int index
                        text: modelData
                        width: implicitWidth
                        onClicked: root.mode = index
                    }
                }
            }
            CheckBox {
                objectName: "rollSeparate"
                visible: root.mode === 4
                text: qsTr("A roll per channel")
                checked: root.rollSeparate
                onToggled: { root.rollSeparate = checked; pianoRoll.update() }
            }
            Label { visible: root.mode === 3; text: qsTr("Bars per line") }
            SpinBox {
                objectName: "mmlBarsPerLine"
                visible: root.mode === 3
                from: 1; to: 16; value: 4
                onValueModified: { root.app.set_mml_bars_per_line(value); root.lastRefreshRev += 1; root.refresh() }
            }
            Button {
                objectName: "mmlCopyButton"
                visible: root.mode === 3
                text: qsTr("Copy")
                enabled: root.mmlRevision > 0
                ToolTip.visible: hovered
                ToolTip.text: qsTr("Copy the whole MML score")
                onClicked: {
                    mmlClipboard.text = root.app.mml_text()
                    mmlClipboard.selectAll()
                    mmlClipboard.copy()
                    root.mmlNotice = root.mmlMessage.length ? qsTr("Copied the score recorded so far") : qsTr("Copied the MML score")
                }
            }
            Button {
                objectName: "mmlExportButton"
                visible: root.mode === 3
                text: qsTr("Export…")
                enabled: root.mmlRevision > 0
                ToolTip.visible: hovered
                ToolTip.text: qsTr("Save the MML score as a .mml file")
                onClicked: mmlExportDialog.open()
            }
            Button {
                objectName: "mmlGuideButton"
                visible: root.mode === 3
                text: qsTr("Guide")
                ToolTip.visible: hovered
                ToolTip.text: qsTr("Read the Kog MML guide")
                onClicked: { mmlGuide.show(); mmlGuide.raise(); mmlGuide.requestActivate() }
            }
            Item { Layout.fillWidth: true }
            Label { text: root.frame.seeking ? qsTr("Seeking…") : root.frame.playing ? qsTr("Playing") : qsTr("Paused / stopped") }
            Button { text: root.frame.playing ? qsTr("Pause") : qsTr("Play"); onClicked: root.app.play_pause() }
        }
    }
    ColumnLayout {
        anchors.fill: parent
        anchors.margins: 12
        spacing: 8
        Label {
            text: root.app.now_title || qsTr("Channel Inspector")
            color: "#edf4f7"; font.pixelSize: 19; font.bold: true
            textFormat: Text.PlainText; elide: Text.ElideRight; Layout.fillWidth: true
        }
        Label {
            objectName: "channelCoverage"
            text: ((root.frame.description && root.frame.description.backend) || "") + " · " + ((root.frame.description && root.frame.description.detail) || qsTr("Play a track to inspect its channels."))
            color: "#a8bdc9"; wrapMode: Text.Wrap; textFormat: Text.PlainText; Layout.fillWidth: true
        }
        Label { text: root.fields(root.frame.global); color: "#83d4bb"; textFormat: Text.PlainText; elide: Text.ElideRight; Layout.fillWidth: true }
        Label {
            objectName: "mmlNotice"
            visible: root.mode === 3 && root.mmlNotice.length > 0
            text: root.mmlNotice
            color: "#83d4bb"; textFormat: Text.PlainText; Layout.fillWidth: true
        }
        Label {
            visible: root.mode === 3 && root.mmlMessage.length > 0
            text: root.mmlMessage
            color: "#a8bdc9"; textFormat: Text.PlainText; Layout.fillWidth: true
        }
        ListView {
            id: mmlBars
            objectName: "mmlScore"
            visible: root.mode === 3
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            spacing: 0
            model: ListModel { id: mmlModel }
            boundsBehavior: Flickable.StopAtBounds
            ScrollBar.vertical: ScrollBar { }
            KineticWheelHandler { view: mmlBars; orientation: Qt.Vertical }
            readonly property int playing: root.mmlCurrent
            reuseItems: true
            cacheBuffer: height
            onPlayingChanged: if (root.follow && playing >= 0) positionViewAtIndex(playing, ListView.Beginning)
            header: Text {
                width: mmlBars.width
                text: root.mmlHeader
                textFormat: Text.StyledText; wrapMode: Text.Wrap
                color: "#6f8794"; font.family: "monospace"; font.pixelSize: 12
                bottomPadding: 8
            }
            delegate: Rectangle {
                id: mmlBar
                required property int index
                readonly property bool current: index === root.mmlCurrent
                // Re-fetch when a newer partial or final score arrives.
                readonly property string html: root.mmlRevision > 0 ? root.app.mml_bar(index) : ""
                width: mmlBars.width
                height: barText.implicitHeight + 12
                radius: 0
                color: current ? "#13303b" : index % 2 ? "#111b21" : "#0f171c"
                Rectangle { width: 3; height: parent.height; color: "#50c8ef"; visible: mmlBar.current }
                Text {
                    id: barText
                    objectName: "mmlBarText"
                    x: 8; y: 6
                    width: parent.width - 16
                    text: mmlBar.current && root.mmlCurrentHtml ? root.mmlCurrentHtml : mmlBar.html
                    // StyledText lays out much faster; only the playing bar
                    // needs RichText for its highlight backgrounds.
                    textFormat: mmlBar.current ? Text.RichText : Text.StyledText
                    wrapMode: Text.Wrap
                    color: "#dce3e8"; font.family: "monospace"; font.pixelSize: 12
                }
            }
        }
        // The piano roll draws its bars only when a snapshot arrives, onto a
        // canvas a little wider than the view, and slides that canvas every
        // display frame: the GPU moves it, so it scrolls at the display's full
        // frame rate. Key stripes and labels sit underneath and only redraw
        // when a range changes.
        Item {
            id: pianoRoll
            objectName: "pianoRoll"
            visible: root.mode === 4
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            readonly property real gutter: 34
            readonly property real pixelsPerSecond: Math.max(1, (width - gutter) / root.rollSeconds)
            // Seconds a still-sounding bar is drawn past the snapshot, so it
            // reaches the right edge until the next one.
            readonly property real lead: 0.3
            // The roll's time at the moment the bars were drawn, and now.
            property real paintedAt: 0
            property real clock: 0
            // One band per channel, or one for all, with its key range.
            property var bands: []
            function sameBands(a, b) {
                if (a.length !== b.length) return false
                for (let i = 0; i < a.length; ++i) {
                    const x = a[i], y = b[i]
                    if (x.group !== y.group || x.low !== y.low || x.high !== y.high ||
                        x.top !== y.top || x.height !== y.height || x.row !== y.row) return false
                    const xn = x.names || [], yn = y.names || []
                    if (xn.length !== yn.length) return false
                    for (let j = 0; j < xn.length; ++j) {
                        if (xn[j][0] !== yn[j][0] || xn[j][1] !== yn[j][1]) return false
                    }
                }
                return true
            }
            function layout() {
                const lanes = root.roll.lanes || []
                const groups = root.rollSeparate ? lanes.map((_, index) => index) : (lanes.length ? [-1] : [])
                const half = root.rollSeparate ? 6 : 12
                const band = groups.length ? height / groups.length : height
                const next = groups.map((group, index) => {
                    const played = (group < 0 ? lanes : [lanes[group]]).filter(lane => lane.low <= lane.high)
                    let low = 60 - half, high = 60 + half
                    if (played.length) {
                        low = Math.floor(Math.min(...played.map(lane => lane.low))) - 1
                        high = Math.ceil(Math.max(...played.map(lane => lane.high))) + 1
                        const middle = (low + high) / 2
                        low = Math.min(low, middle - half)
                        high = Math.max(high, middle + half)
                    }
                    return { group: group, low: low, high: high, top: index * band, height: band,
                             row: band / (high - low + 1), names: (group < 0 ? lanes : [lanes[group]]).map(lane => [lane.name, lane.hue]) }
                })
                if (!sameBands(bands, next)) {
                    bands = next
                    rollGrid.requestPaint()
                }
            }
            function update() {
                layout()
                paintedAt = root.roll.position
                if (root.app.playback_state !== "playing") clock = paintedAt
                rollBars.requestPaint()
            }
            onWidthChanged: update()
            onHeightChanged: update()
            // The clock advances by each frame's own duration and eases toward
            // the song position, which arrives in uneven steps from the audio
            // output; a seek snaps it.
            FrameAnimation {
                running: pianoRoll.visible && root.app.playback_state === "playing"
                onTriggered: {
                    const target = root.roll.position + Math.min(pianoRoll.lead, (Date.now() - root.rollReceived) / 1000)
                    let next = pianoRoll.clock + frameTime
                    const error = target - next
                    next = Math.abs(error) > 0.25 ? target : next + error * 0.08
                    pianoRoll.clock = next
                }
            }
            Canvas {
                id: rollGrid
                anchors.fill: parent
                onPaint: {
                    const ctx = getContext("2d")
                    ctx.fillStyle = "#0f171c"
                    ctx.fillRect(0, 0, width, height)
                    ctx.font = "10px monospace"
                    for (const band of pianoRoll.bands) {
                        const y = key => band.top + band.height - (key - band.low + 1) * band.row
                        for (let key = Math.ceil(band.low); key <= band.high; ++key) {
                            if ([1, 3, 6, 8, 10].indexOf(((key % 12) + 12) % 12) >= 0) {
                                ctx.fillStyle = "#121d23"
                                ctx.fillRect(pianoRoll.gutter, y(key), width - pianoRoll.gutter, band.row)
                            }
                            if (key % 12 === 0 && band.row * 12 > 14) {
                                ctx.fillStyle = "#6f8794"
                                ctx.fillText("C" + (key / 12 - 1), 4, y(key) + band.row - 1)
                            }
                        }
                        ctx.fillStyle = "#2a3a44"
                        ctx.fillRect(0, band.top + band.height - 1, width, 1)
                    }
                }
            }
            Item {
                x: pianoRoll.gutter
                width: pianoRoll.width - pianoRoll.gutter
                height: pianoRoll.height
                clip: true
                Canvas {
                    id: rollBars
                    // Shifted left by the time since the bars were drawn.
                    x: -(pianoRoll.clock - pianoRoll.paintedAt) * pianoRoll.pixelsPerSecond
                    width: parent.width + pianoRoll.lead * pianoRoll.pixelsPerSecond
                    height: parent.height
                    renderTarget: Canvas.FramebufferObject
                    onPaint: {
                        const ctx = getContext("2d")
                        ctx.clearRect(0, 0, width, height)
                        const roll = root.roll
                        const lanes = roll.lanes || []
                        const bars = roll.bars || []
                        const bands = pianoRoll.bands || []
                        if (!bands.length || !bars.length) return
                        const since = pianoRoll.paintedAt - root.rollSeconds
                        const pps = pianoRoll.pixelsPerSecond
                        let combinedBand = null
                        const bandByLane = {}
                        for (let bi = 0; bi < bands.length; ++bi) {
                            const b = bands[bi]
                            if (b.group < 0) combinedBand = b
                            else bandByLane[b.group] = b
                        }
                        for (let i = 0; i < bars.length; ++i) {
                            const bar = bars[i]
                            if (bar.end < since) continue
                            const band = combinedBand || bandByLane[bar.lane]
                            if (!band) continue
                            const lane = lanes[bar.lane]
                            if (!lane) continue
                            const start = Math.max(0, (bar.start - since) * pps)
                            const end = bar.end >= roll.position - 0.000001 ? roll.position + pianoRoll.lead : bar.end
                            const endX = (end - since) * pps
                            const barY = band.top + band.height - (bar.key - band.low + 1) * band.row
                            ctx.fillStyle = Qt.hsla(lane.hue / 360, 0.75, 0.6, 0.45 + 0.55 * Math.min(1, bar.velocity))
                            ctx.fillRect(start, barY + 1, Math.max(2, endX - start), Math.max(2, band.row - 2))
                        }
                    }
                }
            }
            // Which channel each band is, in its color, over the bars.
            Repeater {
                model: pianoRoll.bands
                Row {
                    required property var modelData
                    x: pianoRoll.gutter + 6
                    y: modelData.top + 2
                    spacing: 14
                    Repeater {
                        model: parent.modelData.names
                        Text {
                            required property var modelData
                            text: modelData[0]
                            color: Qt.hsla(modelData[1] / 360, 0.75, 0.6, 1)
                            font.family: "monospace"; font.pixelSize: 10
                        }
                    }
                }
            }
        }
        SplitView {
            visible: root.mode < 3
            Layout.fillWidth: true
            Layout.fillHeight: true
            orientation: Qt.Vertical
            ListView {
                id: keyboards
                objectName: "channelKeyboards"
                visible: root.mode !== 1
                clip: true
                spacing: 8
                SplitView.fillHeight: root.mode === 0
                SplitView.preferredHeight: root.height * 0.43
                SplitView.minimumHeight: 100
                model: root.mode === 1 ? 0 : root.channels.length
                reuseItems: true
                cacheBuffer: height
                boundsBehavior: Flickable.StopAtBounds
                maximumFlickVelocity: 12000
                flickDeceleration: 2200
                KineticWheelHandler { view: keyboards; orientation: Qt.Vertical }
                KineticWheelHandler { view: keyboards; orientation: Qt.Horizontal }
                // Keep the full keyboard readable in narrow windows. All
                // channels share the horizontal scroll position.
                contentWidth: Math.max(width, 1742)
                flickableDirection: Flickable.AutoFlickIfNeeded
                ScrollBar.vertical: ScrollBar { }
                ScrollBar.horizontal: ScrollBar { orientation: Qt.Horizontal }
                delegate: Rectangle {
                    required property int index
                    readonly property var channel: root.channels[index] || ({})
                    width: keyboards.contentWidth - 14
                    height: 108
                    radius: 5
                    color: "#192832"
                    RowLayout {
                        anchors.fill: parent; anchors.margins: 8; spacing: 12
                        ColumnLayout {
                            Layout.preferredWidth: 180
                            Layout.minimumWidth: 180
                            Layout.maximumWidth: 180
                            Label { text: channel.name || ""; textFormat: Text.PlainText; color: "#eff5f7"; font.bold: true; elide: Text.ElideRight; Layout.fillWidth: true }
                            Label { text: channel.instrument || channel.kind || ""; textFormat: Text.PlainText; color: "#a8bdc9"; font.pixelSize: 10; wrapMode: Text.Wrap; maximumLineCount: 2; elide: Text.ElideRight; Layout.fillWidth: true }
                            RowLayout {
                                Layout.fillWidth: true
                                spacing: 5
                                Label { text: qsTr("Level"); color: "#a8bdc9"; font.pixelSize: 10 }
                                ProgressBar {
                                    id: channelLevel
                                    objectName: "channelLevelMeter"
                                    from: 0; to: 1
                                    value: Number.isFinite(channel.level) ? Math.max(0, Math.min(1, channel.level)) : 0
                                    Layout.fillWidth: true
                                    Layout.preferredHeight: 8
                                    padding: 0
                                    Accessible.name: qsTr("%1 level").arg(channel.name || "")
                                    background: Rectangle { color: "#33434d"; radius: 3 }
                                    contentItem: Item {
                                        Rectangle {
                                            width: parent.width * channelLevel.position
                                            height: parent.height
                                            color: "#50c8ef"
                                            radius: 3
                                        }
                                    }
                                }
                                Label {
                                    text: Math.round(channelLevel.value * 100) + "%"
                                    color: "#a8bdc9"; font.pixelSize: 10
                                    Layout.minimumWidth: 31
                                    horizontalAlignment: Text.AlignRight
                                }
                            }
                            Label { text: root.noteText(channel.notes, !root.relativePitch(channel)) || (channel.active ? (channel.kind || qsTr("Active")).toUpperCase() : "—"); textFormat: Text.PlainText; color: "#50c8ef"; font.pixelSize: 10; elide: Text.ElideRight; Layout.fillWidth: true }
                        }
                        ColumnLayout {
                            Layout.fillWidth: true
                            ChannelPads {
                                visible: (channel.pads || []).length > 0
                                pads: channel.pads || []
                                Layout.minimumWidth: implicitWidth
                                Layout.preferredWidth: implicitWidth
                                Layout.maximumWidth: implicitWidth
                                Layout.preferredHeight: implicitHeight
                                Layout.alignment: Qt.AlignHCenter
                            }
                            ChannelKeyboard {
                                objectName: "channelKeyboard"
                                visible: (channel.pads || []).length === 0
                                notes: channel.notes || []
                                showPitchOffsets: !root.relativePitch(channel)
                                Layout.minimumWidth: implicitWidth
                                Layout.preferredWidth: implicitWidth
                                Layout.maximumWidth: implicitWidth
                                Layout.preferredHeight: implicitHeight
                                Layout.alignment: Qt.AlignHCenter
                            }
                            Label { text: root.fields(channel.fields); textFormat: Text.PlainText; color: "#91aab8"; font.pixelSize: 10; elide: Text.ElideRight; Layout.fillWidth: true }
                        }
                    }
                }
            }
            ColumnLayout {
                visible: root.mode !== 0
                SplitView.fillHeight: true
                SplitView.minimumHeight: 120
                spacing: 4
                RowLayout {
                    Label { text: qsTr("Tracker · note / instrument / volume / effects"); color: "#b6cbd5"; Layout.fillWidth: true }
                    CheckBox { text: qsTr("Follow playback"); checked: root.follow; onToggled: root.follow = checked }
                }
                // A classic tracker: a small pixel font, one column per
                // channel, and note, instrument, volume and effects each in
                // their own colour.
                Rectangle {
                    Layout.fillWidth: true; Layout.fillHeight: true
                    color: "#070b0e"
                    border.color: "#1d2a32"
                    Flickable {
                        id: trackerHorizontal
                        anchors.fill: parent
                        anchors.margins: 1
                        clip: true
                        readonly property int labelWidth: 13 * root.trackerChar
                        onWidthChanged: root.trackerRoom = width - labelWidth
                        Component.onCompleted: root.trackerRoom = width - labelWidth
                        contentWidth: Math.max(width, labelWidth + root.channelIds.reduce((sum, id) => sum + root.channelWidth(id), 0))
                        contentHeight: height
                        flickableDirection: Flickable.HorizontalFlick
                        ScrollBar.horizontal: ScrollBar { orientation: Qt.Horizontal }
                        KineticWheelHandler { view: trackerHorizontal; orientation: Qt.Horizontal }
                        Column {
                            width: trackerHorizontal.contentWidth
                            height: trackerHorizontal.height - 14
                            Rectangle {
                                width: parent.width; height: 20
                                color: "#101a21"
                                Row {
                                    anchors.verticalCenter: parent.verticalCenter
                                    TrackerText { width: trackerHorizontal.labelWidth; height: 20; leftPadding: 6; text: qsTr("ROW"); color: "#6c8494" }
                                    Repeater {
                                        model: root.mode === 0 ? 0 : root.channels.length
                                        Item {
                                            required property int index
                                            readonly property var channel: root.channels[index] || ({ id: -1, name: "" })
                                            width: root.channelWidth(channel.id); height: 20
                                            Rectangle { width: 1; height: parent.height; color: "#2a3b46" }
                                            TrackerText {
                                                anchors.verticalCenter: parent.verticalCenter
                                                x: 6; width: parent.width - 8
                                                text: String(index + 1).padStart(2, "0") + " " + channel.name
                                                color: "#a9c4d2"
                                            }
                                        }
                                    }
                                }
                            }
                            ListView {
                                id: tracker
                                objectName: "channelTracker"
                                width: parent.width; height: parent.height - 20
                                clip: true
                                model: root.mode === 0 ? 0 : root.rows.length
                                currentIndex: root.frame.current_row === null || root.frame.current_row === undefined ? -1 : root.frame.current_row
                                function followRow() {
                                    if (!root.follow || currentIndex < 0) return
                                    positionViewAtIndex(currentIndex, ListView.Center)
                                    // Rows ahead of the playing one arrive as they are decoded;
                                    // until then keep the view full rather than centred.
                                    if (contentHeight > height) contentY = Math.max(originY, Math.min(contentY, originY + contentHeight - height))
                                }
                                onCurrentIndexChanged: followRow()
                                onCountChanged: followRow()
                                Connections { target: root; function onRowsChanged() { tracker.followRow() } }
                                ScrollBar.vertical: ScrollBar { }
                                KineticWheelHandler { view: tracker; orientation: Qt.Vertical }
                                delegate: Rectangle {
                                    id: trackerRow
                                    required property int index
                                    readonly property var row: root.rows[index] || ({})
                                    readonly property bool current: index === tracker.currentIndex
                                    width: tracker.width
                                    height: row.global && row.global.length ? 28 : 15
                                    color: current ? "#1d4a5e" : index % 4 === 0 ? "#0f171d" : "#070b0e"
                                    Row {
                                        TrackerText {
                                            width: trackerHorizontal.labelWidth; height: 15; leftPadding: 6
                                            text: trackerRow.row.label || ""
                                            color: trackerRow.current ? "#ffffff" : "#d8b85a"
                                        }
                                        Repeater {
                                            model: root.channelIds.length
                                            Item {
                                                id: cell
                                                required property int index
                                                readonly property int channelId: root.channelIds[index] === undefined ? -1 : root.channelIds[index]
                                                readonly property var parts: root.cellParts(trackerRow.row, channelId)
                                                readonly property var chars: root.columnChars(channelId)
                                                width: root.channelWidth(channelId); height: 15
                                                Rectangle { width: 1; height: trackerRow.height; color: "#2a3b46" }
                                                Row {
                                                    x: 6
                                                    spacing: root.trackerChar
                                                    Repeater {
                                                        model: 4
                                                        TrackerText {
                                                            required property int index
                                                            // Effects take any spare room.
                                                            width: cell.chars[index] * root.trackerChar + (index === 3 ? root.trackerSpare : 0)
                                                            height: 15
                                                            readonly property bool empty: !cell.parts[index]
                                                            // Empty fields show as dots, like a tracker.
                                                            text: empty ? (index === 0 ? "---" : "..") : cell.parts[index]
                                                            color: empty ? "#33454f" : ["#eef4f7", "#58c8f0", "#8fdc7c", "#e39cf2"][index]
                                                        }
                                                    }
                                                }
                                                HoverHandler { id: cellHover }
                                                ToolTip.visible: cellHover.hovered && cell.parts.some(p => p.length > 0)
                                                ToolTip.text: cellHover.hovered ? root.cellText(trackerRow.row, cell.channelId) : ""
                                            }
                                        }
                                    }
                                    TrackerText {
                                        visible: !!(trackerRow.row.global && trackerRow.row.global.length)
                                        anchors.left: parent.left; anchors.leftMargin: trackerHorizontal.labelWidth + 6
                                        anchors.bottom: parent.bottom; anchors.bottomMargin: 1
                                        width: Math.max(0, parent.width - trackerHorizontal.labelWidth - 12)
                                        height: 13
                                        text: root.fields(trackerRow.row.global)
                                        color: "#83d4bb"
                                    }
                                }
                            }
                        }
                    }
                }
            }
        }
        Label {
            visible: root.mode < 3 && root.channels.length === 0
            text: root.frame.seeking ? qsTr("Waiting for the decoder to finish seeking…") : qsTr("No channel data at this position.")
            color: "#a8bdc9"; Layout.fillWidth: true
        }
        Label {
            visible: (root.frame.dropped_frames || 0) > 0
            text: qsTr("%1 older snapshots skipped while the view was idle.").arg(root.frame.dropped_frames || 0)
            color: "#dfba78"; font.pixelSize: 10
        }
    }
    MmlGuide { id: mmlGuide; app: root.app }
    // Copies the score to the system clipboard.
    TextEdit { id: mmlClipboard; visible: false }
    property string mmlNotice: ""
    Timer { interval: 4000; running: root.mmlNotice.length > 0; onTriggered: root.mmlNotice = "" }
    Platform.FileDialog {
        id: mmlExportDialog
        title: qsTr("Export MML score")
        fileMode: Platform.FileDialog.SaveFile
        defaultSuffix: "mml"
        nameFilters: [qsTr("Kog MML (*.mml)"), qsTr("All files (*)")]
        currentFile: Platform.StandardPaths.writableLocation(Platform.StandardPaths.DocumentsLocation)
            + "/" + ((root.app.now_title || "score").replace(/[\\/:*?"<>|]/g, "_")) + ".mml"
        onAccepted: {
            const chosen = String(file || currentFile || "")
            const error = root.app.export_mml(chosen)
            root.mmlNotice = error.length ? error : qsTr("Exported %1").arg(decodeURIComponent(chosen.replace(/^file:\/\//, "")))
        }
    }
}
