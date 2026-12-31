pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl as ControlsImpl

Item {
    id: root

    required property var app
    required property int rowIndex
    required property var columns
    required property var theme
    required property var searchModel
    property string searchQuery: ""
    property bool selected: false
    property bool hovered: false
    property int revision: app.playlist_revision
    readonly property string statusMessage: {
        revision
        return app.track_status_message_at(rowIndex)
    }
    // The row's queue number can change after current_index does (a
    // restored queue fills in after the resumed song starts), so this
    // re-checks on every playlist revision too.
    readonly property bool isCurrentTrack: {
        revision
        return app.current_index >= 0
            && Number(app.track_number_at(rowIndex)) === app.current_index + 1
    }
    readonly property bool isPlaying: isCurrentTrack
        && app.playback_state === "playing"
    readonly property bool isActiveTrack: isCurrentTrack
        && app.playback_state !== "stopped"
    readonly property bool darkRows: 0.2126 * theme.base.r + 0.7152 * theme.base.g
        + 0.0722 * theme.base.b < 0.5
    // Earshot's muted text: two thirds of the way from the background to the
    // text colour, for the number columns.
    readonly property color mutedText: Qt.rgba(
        theme.base.r + (theme.text.r - theme.base.r) * 0.66,
        theme.base.g + (theme.text.g - theme.base.g) * 0.66,
        theme.base.b + (theme.text.b - theme.base.b) * 0.66, 1)

    signal pressed(int rowIndex, int modifiers, int button)
    signal activated(int rowIndex)
    signal openVisualizer()
    signal dragStarted(int rowIndex)
    signal dragMoved(real viewX, real viewY)
    signal dragFinished(real viewX, real viewY)
    signal dragCanceled()

    // True when the x position (in row coordinates) lands inside the
    // star column. Cells start at x=0 with no row-level margins, so the
    // hit test just walks the visible column widths.
    function starColumnHit(x) {
        const column = columnAt(x)
        return column !== null && column.id === "star"
    }

    function columnAt(x) {
        let offset = 0
        const cols = columns.visibleColumns
        for (let i = 0; i < cols.length; i++) {
            const column = cols[i]
            const width = columns.effectiveColumnWidth(column)
            if (x >= offset && x < offset + width)
                return column
            offset += width
        }
        return null
    }

    // Shared TextMetrics hoisted onto the parent view so rows don't each own one.
    property var albumMetrics: null

    // True when x lands on the album text inside the "album" column (empty
    // trailing space in a wide column still selects the row).
    function albumHit(x) {
        if (x < 0 || !albumMetrics || !ApplicationWindow.window || !ApplicationWindow.window.openLibraryAlbum)
            return false
        let offset = 0
        const cols = columns.visibleColumns
        for (let i = 0; i < cols.length; i++) {
            const column = cols[i]
            const width = columns.effectiveColumnWidth(column)
            if (x >= offset && x < offset + width) {
                if (column.id !== "album")
                    return false
                const album = String(root.app.track_value_at(root.rowIndex, "album"))
                if (album.trim().length === 0)
                    return false
                albumMetrics.text = album
                return x >= offset + 4 && x <= offset + Math.min(width, 6 + albumMetrics.advanceWidth + 6)
            }
            offset += width
        }
        return false
    }

    // Grayed out once playback proves the file is gone; skipped over
    // by next/previous/auto-advance from then on.
    readonly property bool isMissing: {
        root.revision
        return root.app.track_missing_at(root.rowIndex)
    }

    // Per-row star state for the unified tooltip below.
    readonly property bool rowStarred: {
        root.revision
        return String(root.app.track_value_at(root.rowIndex, "star")).length > 0
    }

    // Single tooltip for the whole row, driven by the proven rowPointer
    // hover path. It shows a field's contents only when the cell cuts them
    // off (elided, or partly scrolled out of view), plus a track's status
    // message (why it failed or is missing) over its empty cells. One
    // tooltip means no competing popups and no hover-event races.
    readonly property string hoverTip: {
        root.revision
        if (rowPointer.hoverX < 0)
            return ""
        const column = root.columnAt(rowPointer.hoverX)
        if (column === null)
            return root.statusMessage
        if (column.id === "star" || column.id === "status")
            return ""
        const value = String(root.app.track_value_at(root.rowIndex, column.id))
        if (value.length === 0)
            return root.statusMessage
        return root.cellCutOff(column, value) ? value : ""
    }

    // Whether a cell shows less than all of its text: its label elides it
    // (measured with the label's own font and padding), or the cell runs
    // past either side of the list's viewport.
    function cellCutOff(column, value) {
        const index = columns.visibleColumns.findIndex(visible => visible.id === column.id)
        const cell = index >= 0 ? cellRepeater.itemAt(index) : null
        if (cell === null)
            return false
        if (cell.elided)
            return true
        const view = root.ListView.view
        if (!view)
            return false
        const left = cell.mapToItem(view, 0, 0).x
        const right = left + cell.width
        const viewportRight = view.width - (view.verticalScrollGutter || 0)
        return left < -0.5 || right > viewportRight + 0.5
    }

    implicitHeight: 24
    height: implicitHeight

    // Hoisted per-row cover settle timer (1 timer per row instead of 1 per Cell)
    // and shared trackPath lookup so non-title cells never create timers or poll art.
    readonly property string trackPath: {
        revision
        return String(app.track_value_at(rowIndex, "path"))
    }
    property bool coverWanted: false
    onTrackPathChanged: {
        coverWanted = false
        if (trackPath.length > 0)
            coverSettle.restart()
        else
            coverSettle.stop()
    }
    Component.onCompleted: if (trackPath.length > 0) coverSettle.restart()
    Timer {
        id: coverSettle
        interval: 150
        onTriggered: root.coverWanted = true
    }

    ListView.onPooled: {
        root.hovered = false
        root.coverWanted = false
        coverSettle.stop()
        rowPointer.manualDragging = false
        rowPointer.suppressNextClick = false
        rowPointer.hoverX = -1
        rowPointer.hoverViewX = -1
        rowPointer.hoverViewY = -1
        tipTimer.stop()
        fieldTip.visible = false
    }

    Rectangle {
        anchors.fill: parent
        anchors.leftMargin: 6
        anchors.rightMargin: 6
        anchors.topMargin: 2
        anchors.bottomMargin: 2
        radius: 4
        color: root.selected
            ? root.theme.highlight
            : (root.hovered
                ? root.theme.button
                : (root.rowIndex % 2 ? root.theme.alternateBase : "transparent"))
    }

    component Cell: Item {
        id: cell

        required property var column
        property string text: ""
        objectName: "playlistCell_" + column.id

        width: root.columns.effectiveColumnWidth(column)
        height: root.height

        // The title column carries the track's format icon, the same art
        // the file tree shows, resolved through the tree model so archive
        // members and subsongs agree with it.
        readonly property string formatIcon: {
            if (cell.column.id !== "title")
                return ""
            if (root.trackPath.length === 0)
                return "kog-format-audio"
            const name = String(root.searchModel.icon_name(root.trackPath))
            return name.startsWith("kog-format-") ? name : "kog-format-audio"
        }
        readonly property bool customIcon:
            formatIcon.startsWith("kog-format-")
        readonly property bool useLightIcon: root.selected
            || (0.2126 * root.theme.base.r
                + 0.7152 * root.theme.base.g
                + 0.0722 * root.theme.base.b) < 0.5
        readonly property string coverUrl: {
            if (cell.column.id !== "title" || !root.coverWanted)
                return ""
            // Again when the row's tags arrive, which name its album.
            root.revision
            root.app.desktop_art_revision
            return String(root.app.track_cover_at(root.rowIndex))
        }
        readonly property string iconExt: {
            if (cell.column.id !== "title" || formatIcon !== "kog-format-paper")
                return ""
            const dot = root.trackPath.lastIndexOf(".")
            if (dot < 0)
                return ""
            return root.trackPath.slice(dot + 1).toUpperCase().slice(0, 3)
        }

        Item {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            width: 18
            height: 18
            visible: cell.customIcon

            Image {
                id: coverImage
                anchors.fill: parent
                source: cell.coverUrl
                sourceSize.width: 36
                sourceSize.height: 36
                visible: status === Image.Ready
                asynchronous: true
                cache: true
                smooth: true
                mipmap: true
                fillMode: Image.PreserveAspectFit
            }
            Image {
                anchors.fill: parent
                visible: !coverImage.visible
                source: cell.customIcon
                    ? Qt.resolvedUrl("icons/" + cell.formatIcon
                        + (cell.useLightIcon ? "-light" : "") + ".svg")
                    : ""
                sourceSize.width: 18
                sourceSize.height: 18
                fillMode: Image.PreserveAspectFit
                mipmap: true
            }
            Label {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                visible: cell.iconExt.length > 0 && !coverImage.visible
                text: cell.iconExt
                font.pixelSize: 7
                font.bold: true
                horizontalAlignment: Text.AlignHCenter
                color: cell.useLightIcon ? "#ffffff" : "#111111"
            }
        }

        readonly property alias elided: cellLabel.elided

        SearchHighlightLabel {
            id: cellLabel
            anchors.fill: parent
            leftPadding: cell.column.id === "title" ? 26 : 6
            rightPadding: 6
            sourceText: cell.text
            // Paths and filenames clip at the edge rather than ending in "…".
            clipText: cell.column.id === "path" || cell.column.id === "filename"
            query: root.searchQuery
            searchModel: root.searchModel
            wholeQuery: true
            visible: (cell.column.id !== "status" || !root.isActiveTrack)
                && cell.column.id !== "star"
            // The playing song's title takes the accent, as in Earshot.
            color: root.selected
                ? root.theme.highlightedText
                : (root.isMissing ? root.theme.placeholderText
                    : (root.isActiveTrack && cell.column.id === "title"
                        ? root.theme.accent
                        // Numbers (index, length, size, year, track) are
                        // quieter than the names beside them.
                        : (cell.column.alignment === Text.AlignRight
                            ? root.mutedText : root.theme.text)))
            font.pixelSize: cell.column.alignment === Text.AlignRight ? 11 : 12
            font.underline: cell.column.id === "album" && root.hovered && rowPointer.overAlbum
            horizontalAlignment: cell.column.alignment
            verticalAlignment: Text.AlignVCenter
        }

        readonly property bool starred: cell.text.length > 0

        Image {
            anchors.centerIn: parent
            width: 16
            height: 16
            visible: cell.column.id === "star"
            source: Qt.resolvedUrl(cell.starred
                ? "icons/star-filled.svg"
                : "icons/star-outline.svg")
            opacity: cell.starred ? 1 : (starMouse.containsMouse ? 0.9 : 0.45)
            fillMode: Image.PreserveAspectFit
            mipmap: true
            Accessible.name: qsTr("Star")
        }

        MouseArea {
            id: starMouse
            anchors.fill: parent
            visible: cell.column.id === "star"
            // Hover and cursor only: clicks are handled by rowPointer's
            // star hit test, which sits above this area and would
            // otherwise swallow them (and double-toggle if both fired).
            acceptedButtons: Qt.NoButton
            hoverEnabled: true
            cursorShape: Qt.PointingHandCursor
            Accessible.name: cell.starred ? qsTr("Unstar") : qsTr("Star")
            Accessible.role: Accessible.Button
        }

        Loader {
            anchors.centerIn: parent
            width: 34
            height: 14
            active: cell.column.id === "status" && root.isActiveTrack
            visible: active

            sourceComponent: Item {
                id: playbackIndicator

                ControlsImpl.IconImage {
                    anchors.left: parent.left
                    anchors.verticalCenter: parent.verticalCenter
                    width: 13
                    height: 13
                    sourceSize.width: 13
                    sourceSize.height: 13
                    name: root.isPlaying
                        ? "media-playback-start"
                        : "media-playback-pause"
                    color: root.selected
                        ? root.theme.highlightedText
                        : root.theme.accent
                }

                WaveformMeter {
                    id: playingWaveform
                    anchors.right: parent.right
                    anchors.verticalCenter: parent.verticalCenter
                    width: 24
                    height: 22
                    visible: root.isPlaying
                    app: root.app
                    highlighted: root.selected
                    highlightColor: root.theme.highlightedText
                    dark: root.darkRows
                }
            }
        }
    }

    Row {
        anchors.fill: parent

        Repeater {
            id: cellRepeater
            model: root.columns.visibleColumns

            Cell {
                required property var modelData
                column: modelData
                text: {
                    root.revision
                    return root.app.track_value_at(root.rowIndex, modelData.id)
                }
            }
        }
    }

    MouseArea {
        id: rowPointer
        property real pressX: 0
        property real pressY: 0
        property bool manualDragging: false
        property bool suppressNextClick: false

        anchors.fill: parent
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        hoverEnabled: true
        preventStealing: true
        scrollGestureEnabled: false
        property real hoverX: -1
        readonly property bool overStar: hoverX >= 0 && root.starColumnHit(hoverX)
        readonly property bool overAlbum: hoverX >= 0 && root.albumHit(hoverX)
        cursorShape: overStar || overAlbum ? Qt.PointingHandCursor : Qt.ArrowCursor
        // The cursor in view coordinates, kept as properties so the tooltip's
        // bindings re-evaluate on every hover move. A mapToItem call inside a
        // binding is opaque to QML: it evaluates once, goes stale when the
        // view scrolls or the pooled delegate is reused, and pinned the tip
        // to wherever the row was first created.
        property real hoverViewX: -1
        property real hoverViewY: -1
        onEntered: {
            root.hovered = true
            hoverX = -1
        }
        onExited: {
            root.hovered = false
            hoverX = -1
            hoverViewX = -1
            hoverViewY = -1
        }
        onPressed: mouse => {
            pressX = mouse.x
            pressY = mouse.y
            manualDragging = false
            // A drag released over another row never delivers the click
            // this flag swallows, so a new press must not inherit it.
            suppressNextClick = false
        }
        onPositionChanged: mouse => {
            hoverX = mouse.x
            const view = root.ListView.view
            const viewPoint = view ? root.mapToItem(view, mouse.x, mouse.y)
                : Qt.point(-1, -1)
            hoverViewX = viewPoint.x
            hoverViewY = viewPoint.y
            if ((mouse.buttons & Qt.LeftButton) === 0)
                return
            if (!manualDragging
                    && (Math.abs(mouse.x - pressX)
                        >= Application.styleHints.startDragDistance
                        || Math.abs(mouse.y - pressY)
                        >= Application.styleHints.startDragDistance)) {
                manualDragging = true
                root.dragStarted(root.rowIndex)
            }
            if (!manualDragging)
                return
            const point = root.mapToItem(root.ListView.view,
                mouse.x, mouse.y)
            root.dragMoved(point.x, point.y)
        }
        onClicked: mouse => {
            if (suppressNextClick) {
                suppressNextClick = false
                return
            }
            const column = root.columnAt(mouse.x)
            if (mouse.button === Qt.LeftButton && root.isPlaying
                    && column && column.id === "status") {
                root.openVisualizer()
                return
            }
            // Star column toggles the star without touching selection:
            // rowPointer sits above the star cell, so this is the only
            // click path that reliably reaches it.
            if (root.starColumnHit(mouse.x)) {
                root.app.toggle_stars(String(root.rowIndex))
                return
            }
            if (mouse.button === Qt.LeftButton && mouse.modifiers === Qt.NoModifier
                    && root.albumHit(mouse.x)) {
                ApplicationWindow.window.openLibraryAlbum(
                    String(root.app.track_value_at(root.rowIndex, "album")),
                    String(root.app.track_value_at(root.rowIndex, "albumartist")))
                return
            }
            root.pressed(root.rowIndex, mouse.modifiers, mouse.button)
        }
        onDoubleClicked: mouse => {
            const column = root.columnAt(mouse.x)
            if (root.isPlaying && column && column.id === "status") {
                root.openVisualizer()
                return
            }
            if (root.starColumnHit(mouse.x))
                return
            root.activated(root.rowIndex)
        }
        onReleased: mouse => {
            if (manualDragging) {
                const point = root.mapToItem(root.ListView.view,
                    mouse.x, mouse.y)
                root.dragFinished(point.x, point.y)
                suppressNextClick = true
                mouse.accepted = true
            }
            manualDragging = false
        }
        onCanceled: {
            manualDragging = false
            suppressNextClick = false
            root.dragCanceled()
        }
        onHoverXChanged: {
            if (hoverX < 0 || manualDragging || root.hoverTip.length === 0) {
                tipTimer.stop()
                fieldTip.visible = false
            } else {
                tipTimer.restart()
            }
        }
    }

    Timer {
        id: tipTimer
        interval: 650
        repeat: false
        onTriggered: {
            if (rowPointer.hoverX >= 0 && !rowPointer.manualDragging
                    && root.hoverTip.length > 0)
                fieldTip.visible = true
        }
    }

    // Field tooltip as an explicitly positioned popup: the attached
    // ToolTip cannot take coordinates, and its default placement lands
    // mid-row. This one follows the cursor: just above it, flipped below
    // when the row hugs the pane top.
    Popup {
        id: fieldTip
        // Parent to the view, not the row: the row lives inside the
        // horizontally scrolled content, so row-local coordinates inherit
        // contentX and push the tip off the left edge of the pane.
        parent: root.ListView.view
        readonly property Item viewport: root.ListView.view
        // Wide enough for whatever the cell elided — the whole point of the
        // tip is the full text — with wrapping only past this cap.
        width: Math.min(tipLabel.implicitWidth + 18, 560)
        height: tipLabel.implicitHeight + 12
        x: {
            if (!viewport || rowPointer.hoverViewX < 0)
                return 0
            return Math.round(Math.max(4, Math.min(
                rowPointer.hoverViewX - width / 2,
                viewport.width - width - 4)))
        }
        y: {
            if (!viewport || rowPointer.hoverViewY < 0)
                return 0
            const above = rowPointer.hoverViewY - height - 6
            if (above >= 4)
                return Math.round(above)
            return Math.round(Math.min(viewport.height - height - 4,
                rowPointer.hoverViewY + 20))
        }
        modal: false
        focus: false
        closePolicy: Popup.NoAutoClose
        padding: 0
        opacity: 0.96

        background: Rectangle {
            radius: 5
            color: root.theme.window
            border.width: 1
            border.color: root.theme.mid
        }
        contentItem: Label {
            id: tipLabel
            width: fieldTip.availableWidth
            leftPadding: 9
            rightPadding: 9
            topPadding: 6
            bottomPadding: 6
            text: root.hoverTip
            color: root.theme.text
            font.pixelSize: 12
            wrapMode: Text.Wrap
            verticalAlignment: Text.AlignVCenter
        }
    }

}
