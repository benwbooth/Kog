pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls

Rectangle {
    id: root

    required property var theme
    required property var app
    property string savedLayout: ""
    property string sortColumn: "index"
    property bool sortAscending: true
    property real availableWidth: width
    property var columns: []
    property bool layoutReady: false
    property string menuColumn: "index"
    property string resizingColumn: ""
    property real resizingWidth: 0

    property var visibleColumns: []
    // Each text column's content width, capped at its saved width (only
    // whether the content is narrower matters). A column is never drawn
    // wider than its widest value; narrower stays the user's choice.
    property var fitted: ({})
    // Fitted widths per tab, so returning to a tab shows its columns at
    // once instead of refitting them over every row again.
    property string cacheKey: ""
    property var fittedCache: ({})
    property double restoredAt: 0
    onCacheKeyChanged: {
        refitTimer.stop()
        const cached = fittedCache[cacheKey]
        if (cached) {
            fitted = cached
            restoredAt = Date.now()
        } else {
            Qt.callLater(refreshFitted)
        }
    }
    // Columns whose cells are not text keep their saved width.
    readonly property var fixedColumns: ["star", "status", "rating"]
    readonly property real totalWidth: {
        let total = 0
        for (const column of visibleColumns)
            total += effectiveColumnWidth(column)
        return total
    }

    signal sortRequested(string column)
    signal columnLayoutChanged(string layout)

    // The header is an island: a rounded box with a little room above and
    // below, apart from the rows.
    implicitHeight: 36
    implicitWidth: totalWidth
    // The bar ends with the last column; past it the list shows through.
    color: "transparent"
    clip: true

    readonly property color baseColor: theme.base
    readonly property bool darkTheme: 0.2126 * baseColor.r + 0.7152 * baseColor.g
        + 0.0722 * baseColor.b < 0.5

    // The island's depth: a soft shadow under it, a gradient lit from above
    // and a faint highlight along its top edge.
    Repeater {
        model: [{ dy: 3, spread: 2, alpha: 0.18 }, { dy: 2, spread: 1, alpha: 0.28 },
            { dy: 1, spread: 0, alpha: 0.4 }]
        Rectangle {
            required property var modelData
            z: -2
            x: 4 - modelData.spread
            y: 4 + modelData.dy - modelData.spread
            width: island.width + 2 * modelData.spread
            height: island.height + 2 * modelData.spread
            radius: island.radius + modelData.spread
            color: root.darkTheme ? Qt.rgba(0, 0, 0, modelData.alpha)
                : Qt.rgba(0.08, 0.12, 0.24, modelData.alpha * 0.35)
        }
    }

    Rectangle {
        id: island
        z: -1
        x: 4
        y: 4
        width: Math.min(root.width, root.totalWidth) - 4
        height: root.height - 8
        radius: 5
        gradient: Gradient {
            GradientStop { position: 0; color: root.darkTheme ? "#1d2333" : "#ffffff" }
            GradientStop { position: 1; color: root.darkTheme ? "#05060a" : "#e8ebf3" }
        }
        // A hairline at a fractional display scale is spread over two device
        // pixels and fades; a little lighter, it reads as a crisp outline
        // against the glow.
        border.color: Qt.lighter(root.theme.mid, 1.4)

        Rectangle {
            x: island.radius
            y: 1
            width: island.width - 2 * island.radius
            height: 1
            color: root.darkTheme ? Qt.rgba(1, 1, 1, 0.09) : Qt.rgba(1, 1, 1, 0.9)
        }
    }

    // The rows' name columns are 12px (numbers 11px); measure at the larger.
    FontMetrics {
        id: columnFontMetrics
        font.family: Qt.application.font.family
        font.pixelSize: 12
    }
    FontMetrics {
        id: headerFontMetrics
        font.family: Qt.application.font.family
        font.pixelSize: 11
        font.bold: true
    }

    function makeColumn(identifier, label, menuLabel, width, minimumWidth,
            maximumWidth, visible, alignment, flexible) {
        return {
            "id": identifier,
            "label": label,
            "menuLabel": menuLabel,
            "width": width,
            "minimumWidth": minimumWidth,
            "maximumWidth": maximumWidth,
            "visible": visible,
            "alignment": alignment,
            "flexible": flexible
        }
    }

    function defaultColumns() {
        return [
            makeColumn("index", "#", qsTr("Index"), 54, 28, 64, true,
                Text.AlignRight, false),
            makeColumn("star", "", qsTr("Star"), 40, 28, 64, true,
                Text.AlignHCenter, false),
            makeColumn("status", "", qsTr("Status"), 38, 38, 38, true,
                Text.AlignHCenter, false),
            makeColumn("rating", qsTr("Rating"), qsTr("Rating"), 78, 48, 128, true,
                Text.AlignLeft, false),
            makeColumn("title", qsTr("Title"), qsTr("Title"), 220, 96, 32768, true,
                Text.AlignLeft, true),
            makeColumn("album", qsTr("Album"), qsTr("Album"), 220, 96, 32768, true,
                Text.AlignLeft, true),
            makeColumn("artist", qsTr("Artist"), qsTr("Artist"), 190, 96, 32768, true,
                Text.AlignLeft, true),
            makeColumn("albumartist", qsTr("Album Artist"), qsTr("Album Artist"),
                150, 96, 32768, false, Text.AlignLeft, true),
            makeColumn("composer", qsTr("Composer"), qsTr("Composer"), 151, 96,
                32768, false, Text.AlignLeft, true),
            makeColumn("length", qsTr("Length"), qsTr("Length"), 70, 44, 160, true,
                Text.AlignRight, false),
            makeColumn("filesizebytes", qsTr("Size (bytes)"), qsTr("File Size (Bytes)"),
                110, 82, 1024, false, Text.AlignRight, false),
            makeColumn("filesize", qsTr("Size"), qsTr("File Size"), 88, 60, 1024,
                true, Text.AlignRight, false),
            makeColumn("date", qsTr("Year"), qsTr("Year"), 58, 42, 160, true,
                Text.AlignRight, false),
            makeColumn("genre", qsTr("Genre"), qsTr("Genre"), 120, 48, 32768, true,
                Text.AlignLeft, true),
            makeColumn("track", "№", qsTr("Track"), 54, 32, 96, true,
                Text.AlignRight, false),
            makeColumn("playcount", qsTr("Plays"), qsTr("Play Count"), 71, 42, 120,
                false, Text.AlignRight, false),
            makeColumn("path", qsTr("Path"), qsTr("Path"), 180, 64, 32768, false,
                Text.AlignLeft, true),
            makeColumn("filename", qsTr("Filename"), qsTr("Filename"), 180, 64,
                32768, false, Text.AlignLeft, true),
            makeColumn("codec", qsTr("Codec"), qsTr("Codec"), 80, 48, 1024, false,
                Text.AlignLeft, false),
            makeColumn("samplerate", qsTr("Sample Rate"), qsTr("Sample Rate"), 92,
                64, 1024, false, Text.AlignRight, false),
            makeColumn("bitspersample", qsTr("Bits"), qsTr("Bits Per Sample"), 64,
                48, 1024, false, Text.AlignRight, false),
            makeColumn("bitrate", qsTr("Bitrate"), qsTr("Bitrate"), 84, 56, 1024,
                false, Text.AlignRight, false)
        ]
    }

    function copyColumn(column) {
        return makeColumn(column.id, column.label, column.menuLabel, column.width,
            column.minimumWidth, column.maximumWidth, column.visible,
            column.alignment, column.flexible)
    }

    function columnIndex(identifier) {
        for (let index = 0; index < columns.length; ++index) {
            if (columns[index].id === identifier)
                return index
        }
        return -1
    }

    function columnVisible(identifier) {
        const index = columnIndex(identifier)
        return index >= 0 && columns[index].visible
    }

    function effectiveColumnWidth(column) {
        if (column.id === resizingColumn)
            return resizingWidth
        const content = fitted[column.id]
        return content === undefined ? column.width : Math.min(column.width, content)
    }

    property bool _suppressColumnsRefit: false

    function _columnsEqual(a, b) {
        if (!a || !b || a.length !== b.length)
            return false
        for (let i = 0; i < a.length; ++i) {
            if (a[i].id !== b[i].id || a[i].visible !== b[i].visible
                    || Math.abs(a[i].width - b[i].width) > 0.5)
                return false
        }
        return true
    }

    function _fittedEqual(a, b) {
        const ak = Object.keys(a)
        const bk = Object.keys(b)
        if (ak.length !== bk.length)
            return false
        for (let i = 0; i < ak.length; ++i) {
            if (a[ak[i]] !== b[ak[i]])
                return false
        }
        return true
    }

    function refreshFitted() {
        const wantGrow = Date.now() < growUntil || fontRefitPending
        const next = ({})
        const typical = wantGrow ? ({}) : null
        for (const column of visibleColumns) {
            if (fixedColumns.indexOf(column.id) < 0) {
                const pair = measureColumnWidths(column)
                next[column.id] = Math.min(column.width, pair.max)
                if (wantGrow)
                    typical[column.id] = pair.typical
            }
        }
        if (!_fittedEqual(fitted, next))
            fitted = next
        if (cacheKey.length > 0)
            fittedCache[cacheKey] = next
        if (wantGrow)
            growToContent(typical)
    }
    // Songs just loaded or added: widen text columns to their content (up to
    // each column's maximum), so new rows aren't cut off. Their details can
    // arrive a little after the rows, hence a short window rather than once.
    property double growUntil: 0
    // Names moved to Ubuntu at 12px, wider than widths fitted to the old
    // font. Each text column grows to its content once, on the first songs
    // after that change; widths narrowed by hand later stay as they are.
    readonly property string fontRefitKey: "qml/PlaylistHeader/ubuntuRefit"
    property bool fontRefitPending: false
    function growToContent(measuredTypical) {
        const updated = columns.map(copyColumn)
        let changed = false
        for (const column of updated) {
            if (!column.visible || fixedColumns.indexOf(column.id) >= 0)
                continue
            const rawW = measuredTypical && measuredTypical[column.id] !== undefined
                ? measuredTypical[column.id]
                : fittedColumnWidth(column)
            const width = Math.max(column.minimumWidth,
                Math.min(column.maximumWidth, rawW))
            if (width > column.width + 0.5) {
                column.width = width
                changed = true
            }
        }
        if (changed) {
            _suppressColumnsRefit = true
            columns = updated
            _suppressColumnsRefit = false
            persistLayout()
        }
        if (fontRefitPending && root.app.playlist_count > 0) {
            fontRefitPending = false
            root.app.save_ui_setting(fontRefitKey, "true")
        }
    }
    // The revision moves with every session update (playback progress
    // included), so content changes refit at most a few times a second.
    Timer {
        id: refitTimer
        interval: 400
        onTriggered: root.refreshFitted()
    }
    function scheduleRefit() {
        // The tab switch itself also bumps the revision; its cached widths
        // already fit.
        if (Date.now() - restoredAt < 100)
            return
        if (!refitTimer.running)
            refitTimer.start()
    }
    Connections {
        target: root.app
        function onPlaylist_revisionChanged() { root.scheduleRefit() }
        function onPlaylist_countChanged() {
            root.growUntil = Date.now() + 3000
            root.restoredAt = 0
            root.scheduleRefit()
        }
    }
    onColumnsChanged: {
        visibleColumns = (columns || []).filter(column => column.visible)
        if (_suppressColumnsRefit)
            return
        fittedCache = ({})
        restoredAt = 0
        scheduleRefit()
    }

    function setColumnWidth(identifier, width) {
        const index = columnIndex(identifier)
        if (index < 0)
            return
        const clamped = Math.max(Math.min(columns[index].minimumWidth, 16),
            Math.min(columns[index].maximumWidth, width))
        if (Math.abs(columns[index].width - clamped) <= 0.5)
            return
        const updated = columns.map(copyColumn)
        // Narrower than the contents is the user's choice, down to a sliver.
        updated[index].width = clamped
        columns = updated
    }

    function restoreLayout() {
        const defaults = defaultColumns()
        const value = savedLayout.trim()
        if (value.length === 0) {
            columns = defaults
            return
        }

        if (value.indexOf(";") >= 0) {
            const entries = value.split(";")
            const restored = []
            const seen = []
            let valid = entries.length > 0 && entries.length <= defaults.length
            let visibleCount = 0
            for (let entryIndex = 0; valid && entryIndex < entries.length; ++entryIndex) {
                const fields = entries[entryIndex].split(",")
                const defaultIndex = fields.length === 3
                    ? defaults.findIndex(column => column.id === fields[0].trim())
                    : -1
                const width = fields.length === 3 ? Number(fields[1]) : Number.NaN
                const visibility = fields.length === 3 ? fields[2].trim() : ""
                valid = defaultIndex >= 0 && seen.indexOf(defaultIndex) < 0
                    && Number.isFinite(width) && (visibility === "0" || visibility === "1")
                if (!valid)
                    break
                const column = copyColumn(defaults[defaultIndex])
                // The same sliver floor as dragging a column narrower.
                column.width = Math.max(Math.min(column.minimumWidth, 16),
                    Math.min(column.maximumWidth, width))
                column.visible = visibility === "1"
                visibleCount += column.visible ? 1 : 0
                seen.push(defaultIndex)
                restored.push(column)
            }
            if (valid && visibleCount > 0) {
                // Layouts saved before the star column carry one fewer
                // entry: splice any missing column back in at its default
                // position instead of discarding the saved widths.
                for (let defaultIndex = 0; defaultIndex < defaults.length; ++defaultIndex) {
                    if (seen.indexOf(defaultIndex) < 0) {
                        restored.splice(defaultIndex, 0, copyColumn(defaults[defaultIndex]));
                        seen.push(defaultIndex);
                    }
                }
                if (!_columnsEqual(columns, restored))
                    columns = restored
                return
            }
        } else {
            const widths = value.split(",").map(width => Number(width.trim()))
            const legacyIdentifiers = ["index", "rating", "title", "artist", "album",
                "length", "date", "genre", "track"]
            let valid = widths.length === legacyIdentifiers.length
            for (let index = 0; valid && index < widths.length; ++index)
                valid = Number.isFinite(widths[index])
            if (valid) {
                for (let index = 0; index < legacyIdentifiers.length; ++index) {
                    const target = defaults.find(column =>
                        column.id === legacyIdentifiers[index])
                    target.width = Math.max(target.minimumWidth,
                        Math.min(target.maximumWidth, widths[index]))
                }
                columns = defaults
                return
            }
        }
        columns = defaults
    }

    function encodedLayout() {
        return columns.map(column => column.id + "," + column.width.toFixed(2)
            + "," + (column.visible ? "1" : "0")).join(";")
    }

    function persistLayout() {
        columnLayoutChanged(encodedLayout())
    }

    function toggleColumn(identifier) {
        const index = columnIndex(identifier)
        if (index < 0)
            return
        if (columns[index].visible && visibleColumns.length === 1)
            return
        const updated = columns.map(copyColumn)
        updated[index].visible = !updated[index].visible
        columns = updated
        persistLayout()
    }

    function visiblePosition(identifier) {
        for (let index = 0; index < visibleColumns.length; ++index) {
            if (visibleColumns[index].id === identifier)
                return index
        }
        return -1
    }

    function canMoveColumn(identifier, direction) {
        const position = visiblePosition(identifier)
        return position >= 0 && position + direction >= 0
            && position + direction < visibleColumns.length
    }

    function moveColumn(identifier, direction) {
        if (!canMoveColumn(identifier, direction))
            return
        const position = visiblePosition(identifier)
        const neighborIdentifier = visibleColumns[position + direction].id
        const sourceIndex = columnIndex(identifier)
        const neighborIndex = columnIndex(neighborIdentifier)
        const updated = columns.map(copyColumn)
        const temporary = updated[sourceIndex]
        updated[sourceIndex] = updated[neighborIndex]
        updated[neighborIndex] = temporary
        columns = updated
        persistLayout()
    }

    // Single-pass column measurement with bounded sampling for large playlists
    // (all rows up to 200; first 120 + 80 evenly spaced rows for larger lists),
    // returning both max and 90th-percentile widths so refreshFitted + growToContent
    // never scan the playlist twice.
    function measureColumnWidths(column) {
        // PlaylistRow reserves 26 px before title text for the format icon,
        // 6 px after it, and 6 px on each side of other text cells.
        const inset = column.id === "title" ? 36 : 18
        const headerWidth = headerFontMetrics.advanceWidth(
            column.label.length > 0 ? column.label + "  ▼" : "▶")
        const count = root.app.playlist_count
        const widths = []
        let maxW = headerWidth
        if (count <= 200) {
            for (let row = 0; row < count; ++row) {
                const w = columnFontMetrics.advanceWidth(root.app.track_value_at(row, column.id))
                widths.push(w)
                if (w > maxW) maxW = w
            }
        } else {
            for (let row = 0; row < 120; ++row) {
                const w = columnFontMetrics.advanceWidth(root.app.track_value_at(row, column.id))
                widths.push(w)
                if (w > maxW) maxW = w
            }
            const rest = count - 120
            const stride = rest / 80.0
            for (let s = 0; s < 80; ++s) {
                const row = Math.min(count - 1, 120 + Math.floor(s * stride))
                const w = columnFontMetrics.advanceWidth(root.app.track_value_at(row, column.id))
                widths.push(w)
                if (w > maxW) maxW = w
            }
        }
        const typW = Math.max(headerWidth, typicalWidth(widths))
        return {
            max: Math.min(column.maximumWidth, Math.ceil(maxW + inset)),
            typical: Math.min(column.maximumWidth, Math.ceil(typW + inset))
        }
    }

    // The width a column's values need: by default all but a few outliers
    // (automatic fitting), or with allValues every one (the content cap,
    // dragging, and a fit asked for by double-clicking a divider).
    function fittedColumnWidth(column, limit, allValues) {
        const cap = limit === undefined ? column.maximumWidth : limit
        const pair = measureColumnWidths(column)
        return Math.min(cap, allValues ? pair.max : pair.typical)
    }

    // The width that fits 90% of the values whole: the 90th-percentile
    // width. Fewer than 8 values fit the widest. The web player shares this rule (kog_playback_policy::
    // column_fit); the terminal player fits every value.
    function typicalWidth(widths) {
        if (widths.length === 0)
            return 0
        const sorted = widths.slice().sort((a, b) => a - b)
        const widest = sorted[sorted.length - 1]
        if (sorted.length < 8)
            return widest
        const index = Math.min(sorted.length, Math.max(1, Math.ceil(sorted.length * 0.9))) - 1
        return sorted[index]
    }

    function autoFitColumn(identifier) {
        const index = columnIndex(identifier)
        if (index < 0)
            return
        setColumnWidth(identifier, fittedColumnWidth(columns[index]))
        persistLayout()
    }

    function autoFitAllColumns(allValues) {
        // Publish the widths together. Every columns assignment recreates the
        // header and visible row cell delegates, which is costly for playlists.
        const updated = columns.map(copyColumn)
        let changed = false
        for (const column of updated) {
            if (column.visible) {
                const nextW = Math.max(column.minimumWidth,
                    Math.min(column.maximumWidth, fittedColumnWidth(column, undefined, allValues)))
                if (Math.abs(column.width - nextW) > 0.5) {
                    column.width = nextW
                    changed = true
                }
            }
        }
        if (changed) {
            columns = updated
            persistLayout()
        }
    }

    function resetLayout() {
        columns = defaultColumns()
        persistLayout()
    }

    Component.onCompleted: {
        restoreLayout()
        layoutReady = true
        // Only the play queue's header can store the flag; the tabs share
        // its column layout, so its refit covers them too.
        if (typeof root.app.load_ui_setting === "function")
            fontRefitPending = root.app.load_ui_setting(fontRefitKey, "false") !== "true"
    }
    onSavedLayoutChanged: if (layoutReady && savedLayout !== encodedLayout())
        restoreLayout()

    component HeaderCell: Rectangle {
        id: cell

        required property var column

        width: root.effectiveColumnWidth(column)
        height: parent ? parent.height : (root.height - 8)
        radius: 4
        color: headerHover.hovered ? root.theme.button : "transparent"
        Accessible.role: Accessible.Button
        Accessible.name: qsTr("Sort by %1").arg(column.menuLabel)

        Rectangle {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            width: 1
            // Short dividers, well inside the island, as in the demo.
            height: Math.round(parent.height * 0.42)
            color: root.theme.mid
        }

        Text {
            anchors.fill: parent
            anchors.leftMargin: 7
            anchors.rightMargin: 7
            // The star and status columns are marked by small glyphs.
            text: (cell.column.id === "star" ? "★"
                    : cell.column.id === "status" ? "●" : cell.column.label)
                + (root.sortColumn === cell.column.id
                ? (root.sortAscending ? "  ▲" : "  ▼")
                : "")
            // Quiet labels; the sorted column stands out in full colour.
            color: root.theme.buttonText
            opacity: root.sortColumn === cell.column.id ? 1 : 0.65
            font.family: "Ubuntu Nerd Font Propo"
            font.pixelSize: cell.column.id === "status" ? 7 : 11
            horizontalAlignment: cell.column.alignment
            verticalAlignment: Text.AlignVCenter
            elide: Text.ElideRight
        }

        HoverHandler { id: headerHover }

        MouseArea {
            anchors.fill: parent
            anchors.rightMargin: 5
            acceptedButtons: Qt.LeftButton | Qt.RightButton
            cursorShape: Qt.PointingHandCursor
            onClicked: mouse => {
                if (mouse.button === Qt.RightButton) {
                    root.menuColumn = cell.column.id
                    columnMenu.popup()
                } else {
                    root.sortRequested(cell.column.id)
                }
            }
        }
    }

    Row {
        anchors.fill: parent
        // Match the island's vertical bounds (y: 4, height: root.height - 8)
        // so labels and dividers sit vertically centered inside the island.
        anchors.topMargin: 4
        anchors.bottomMargin: 4

        Repeater {
            model: root.visibleColumns

            HeaderCell {
                required property var modelData
                column: modelData
            }
        }
    }

    // Keep the mouse grab and the column model stable throughout a drag.
    // Committing the model only on release avoids recreating every visible
    // playlist cell on each pointer movement.
    MouseArea {
        id: separatorDrag

        property string dragColumn: ""
        property real previousX: 0
        property real dragMaximum: 0

        function boundaryIndexAt(x) {
            let edge = 0
            for (let index = 0; index < root.visibleColumns.length; ++index) {
                edge += root.effectiveColumnWidth(root.visibleColumns[index])
                if (x <= edge + 5)
                    return x >= edge - 5 ? index : -1
            }
            return -1
        }

        anchors.fill: parent
        z: 2
        acceptedButtons: Qt.LeftButton
        hoverEnabled: true
        cursorShape: mouseX > root.totalWidth ? Qt.ArrowCursor
            : boundaryIndexAt(mouseX) >= 0
            ? Qt.SplitHCursor : Qt.PointingHandCursor
        onPressed: mouse => {
            const index = boundaryIndexAt(mouse.x)
            if (index < 0) {
                mouse.accepted = false
                return
            }
            dragColumn = root.visibleColumns[index].id
            const column = root.visibleColumns[index]
            // Start from the width on screen; a text column can be dragged
            // narrower than its contents but never wider.
            dragMaximum = root.fixedColumns.indexOf(column.id) < 0
                ? Math.min(column.maximumWidth, root.fittedColumnWidth(column, undefined, true))
                : column.maximumWidth
            root.resizingWidth = root.effectiveColumnWidth(column)
            root.resizingColumn = dragColumn
            previousX = mouse.x
            mouse.accepted = true
        }
        onPositionChanged: mouse => {
            if (dragColumn.length === 0)
                return
            const index = root.columnIndex(dragColumn)
            if (index >= 0) {
                const column = root.columns[index]
                root.resizingWidth = Math.max(Math.min(column.minimumWidth, 16),
                    Math.min(dragMaximum,
                        root.resizingWidth + mouse.x - previousX))
            }
            previousX = mouse.x
        }
        onReleased: {
            if (dragColumn.length > 0) {
                const index = root.columnIndex(dragColumn)
                const changed = index >= 0
                    && root.columns[index].width !== root.resizingWidth
                if (changed)
                    root.setColumnWidth(dragColumn, root.resizingWidth)
                root.resizingColumn = ""
                if (changed)
                    root.persistLayout()
            }
            dragColumn = ""
        }
        onCanceled: {
            root.resizingColumn = ""
            dragColumn = ""
        }
        onDoubleClicked: mouse => {
            root.resizingColumn = ""
            dragColumn = ""
            // Fitting asked for by hand includes the outliers.
            if (boundaryIndexAt(mouse.x) >= 0)
                root.autoFitAllColumns(true)
            mouse.accepted = true
        }
    }

    KogMenu {
        id: columnMenu

        KogMenuItem {
            text: qsTr("Move Column Left")
            icon.name: "go-previous"
            enabled: root.canMoveColumn(root.menuColumn, -1)
            onTriggered: root.moveColumn(root.menuColumn, -1)
        }
        KogMenuItem {
            text: qsTr("Move Column Right")
            icon.name: "go-next"
            enabled: root.canMoveColumn(root.menuColumn, 1)
            onTriggered: root.moveColumn(root.menuColumn, 1)
        }
        KogMenuItem {
            text: qsTr("Auto-Fit Column")
            onTriggered: root.autoFitColumn(root.menuColumn)
        }
        KogMenuItem {
            text: qsTr("Auto-Fit All Columns")
            onTriggered: root.autoFitAllColumns()
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Album")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("album")
            onTriggered: root.toggleColumn("album")
        }
        KogMenuItem {
            text: qsTr("Album Artist")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("albumartist")
            onTriggered: root.toggleColumn("albumartist")
        }
        KogMenuItem {
            text: qsTr("Artist")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("artist")
            onTriggered: root.toggleColumn("artist")
        }
        KogMenuItem {
            text: qsTr("Bitrate")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("bitrate")
            onTriggered: root.toggleColumn("bitrate")
        }
        KogMenuItem {
            text: qsTr("Bits Per Sample")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("bitspersample")
            onTriggered: root.toggleColumn("bitspersample")
        }
        KogMenuItem {
            text: qsTr("Codec")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("codec")
            onTriggered: root.toggleColumn("codec")
        }
        KogMenuItem {
            text: qsTr("Composer")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("composer")
            onTriggered: root.toggleColumn("composer")
        }
        KogMenuItem {
            text: qsTr("Filename")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("filename")
            onTriggered: root.toggleColumn("filename")
        }
        KogMenuItem {
            text: qsTr("File Size")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("filesize")
            onTriggered: root.toggleColumn("filesize")
        }
        KogMenuItem {
            text: qsTr("File Size (Bytes)")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("filesizebytes")
            onTriggered: root.toggleColumn("filesizebytes")
        }
        KogMenuItem {
            text: qsTr("Genre")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("genre")
            onTriggered: root.toggleColumn("genre")
        }
        KogMenuItem {
            text: qsTr("Index")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("index")
            onTriggered: root.toggleColumn("index")
        }
        KogMenuItem {
            text: qsTr("Length")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("length")
            onTriggered: root.toggleColumn("length")
        }
        KogMenuItem {
            text: qsTr("Path")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("path")
            onTriggered: root.toggleColumn("path")
        }
        KogMenuItem {
            text: qsTr("Play Count")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("playcount")
            onTriggered: root.toggleColumn("playcount")
        }
        KogMenuItem {
            text: qsTr("Rating")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("rating")
            onTriggered: root.toggleColumn("rating")
        }
        KogMenuItem {
            text: qsTr("Sample Rate")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("samplerate")
            onTriggered: root.toggleColumn("samplerate")
        }
        KogMenuItem {
            text: qsTr("Status")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("status")
            onTriggered: root.toggleColumn("status")
        }
        KogMenuItem {
            text: qsTr("Title")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("title")
            onTriggered: root.toggleColumn("title")
        }
        KogMenuItem {
            text: qsTr("Track")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("track")
            onTriggered: root.toggleColumn("track")
        }
        KogMenuItem {
            text: qsTr("Year")
            icon.name: checked ? "view-visible" : "view-hidden"
            checkable: true
            checked: root.columnVisible("date")
            onTriggered: root.toggleColumn("date")
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Reset Columns")
            icon.name: "edit-undo"
            onTriggered: root.resetLayout()
        }
    }
}
