import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

FocusScope {
    id: editor
    required property var app
    required property var workspaceState
    required property var theme
    property var queueSelection: []
    property bool compact: false
    // "list" (the column table), "rows" (two-line rows with album art) or
    // "grid" (cover tiles); the compact skin always lists.
    property string viewMode: "list"
    readonly property string shownMode: compact ? "list" : viewMode
    // The cover grid and cover flow both show album tiles.
    readonly property bool tileMode: shownMode === "grid" || shownMode === "flow"
    // The fields the rows view shows, as a flat list; the window keeps it.
    property var rowLines: ["title", "artist", "album", "format", "length", "path"]
    property var defaultRowLines: rowLines
    signal rowLinesRequested(var lines)
    // Rows view rows are as tall as their wrapped text; this is only an
    // estimate where no row is laid out to measure.
    readonly property real rowHeight: shownMode === "rows" ? 76 : 24
    readonly property Item focusView: tileMode ? coverGrid : list
    property var searchModel: fallbackSearch
    property string searchQuery: ""
    property string sortColumn: "index"
    property bool sortAscending: true
    property int dropTarget: -1
    // Main window: one editor per open tab, each kept alive so switching tabs
    // shows it as it was left. Empty means follow whichever tab is active.
    property string tabKey: ""
    readonly property bool live: tabKey.length === 0 || workspaceState.active === tabKey
    property var frozenState: ({})
    // Checks the new state itself: `live` may not have caught up with it yet.
    onWorkspaceStateChanged: if (tabKey.length === 0 || workspaceState.active === tabKey) frozenState = workspaceState
    readonly property var shownState: (live ? workspaceState : frozenState) || ({})
    readonly property string activeKey: tabKey.length > 0 ? tabKey : (workspaceState.active || "")
    // Moves only when this tab's rows, their metadata or stars changed, and
    // only while it is in front, so switching tabs never re-renders them.
    property int revision: 0
    property int seenGeneration: -1
    function bump() {
        revision += 1
        seenGeneration = app.workspace_tab_generation(activeKey)
    }
    Connections {
        target: editor.app
        enabled: editor.live
        function onWorkspace_revisionChanged() { editor.bumpIfChanged() }
        function onPlaylist_revisionChanged() { editor.bumpIfChanged() }
        // Metadata for a big playlist arrives for a long time; refreshing
        // every visible cell for each batch made scrolling stutter.
        function onWorkspace_metadata_revisionChanged() { if (!metadataBump.running) metadataBump.start() }
    }
    // Keep the playing song in view as playback moves on (shuffle, next).
    // Switching to the tab keeps where it was scrolled; only a song change
    // while it is in front moves the view.
    readonly property int playingRow: rowData.current_index
    property bool switching: false
    onPlayingRowChanged: if (!switching) Qt.callLater(revealPlaying)
    // Set while the playing song could not be shown yet (its row not laid
    // out, as at startup when playback resumes); retried as rows arrive.
    property bool revealPending: false
    function revealPlaying() {
        if (!live || playingRow < 0)
            return
        const at = rows.indexOf(playingRow)
        if (tileMode) {
            revealPending = at < 0 || coverGrid.height <= 0
            if (!revealPending)
                coverGrid.positionViewAtIndex(at, GridView.Contain)
            return
        }
        revealPending = at < 0 || list.height <= 0
        if (revealPending)
            return
        // Leave a row already in full view alone; otherwise bring it to the
        // middle, clear of the horizontal scroll bar along the bottom edge.
        const row = list.itemAtIndex(at)
        const top = list.contentY, bottom = list.contentY + list.height - list.horizontalScrollGutter
        if (!row || row.y < top || row.y + row.height > bottom)
            list.positionViewAtIndex(at, ListView.Center)
    }
    onRowsChanged: if (revealPending) Qt.callLater(revealPlaying)
    Timer {
        id: metadataBump
        interval: 1000
        // Never mid-scroll: wait until the list has been still for a moment.
        onTriggered: if (scrollSave.running) restart(); else editor.bumpIfChanged()
    }
    function bumpIfChanged() {
        if (app.workspace_tab_generation(activeKey) !== seenGeneration) bump()
    }
    onLiveChanged: {
        switching = true
        Qt.callLater(() => {
            editor.switching = false
            if (editor.live) editor.bumpIfChanged()
        })
    }
    onActiveKeyChanged: {
        dropTarget = -1
        scrollSave.stop()
        Qt.callLater(restoreScroll)
    }
    // Each tab keeps where it was scrolled to. Saving waits until scrolling
    // settles so the jump while switching tabs is never recorded.
    property var scrollPositions: ({})
    Timer {
        id: scrollSave
        interval: 150
        onTriggered: {
            editor.scrollPositions[editor.activeKey] = Qt.point(list.contentX, list.contentY)
            // Missing song info loads from the top of the view on.
            const top = list.indexAt(0, list.contentY + 1)
            if (top >= 0 && top < editor.rows.length
                    && JSON.parse(editor.app.service_capabilities || "{}").metadataHints)
                editor.app.workspace_tab_first_visible(editor.activeKey, editor.rows[top])
        }
    }
    function restoreScroll() {
        const saved = scrollPositions[activeKey]
        list.contentX = saved ? saved.x : 0
        list.contentY = saved ? saved.y : list.originY
        scrollSave.stop()
        // A tab seen for the first time opens at its playing song.
        if (!saved && live && playingRow >= 0)
            revealPlaying()
    }
    onVisibleChanged: if (!visible) dropTarget = -1
    signal openVisualizer()
    readonly property var tab: (shownState.tabs || []).find(item => item.key === shownState.active) || ({})
    readonly property var actions: shownState.actions || ({})
    readonly property var selection: shownState.selected || []
    readonly property var selectedRowSet: {
        const map = ({})
        const sel = selection || []
        for (let i = 0; i < sel.length; ++i)
            map[sel[i]] = true
        return map
    }
    // Replaced only when the shown rows really change: every row and cell
    // binds to it.
    property var rows: []
    // A tab not yet shown still lays out its rows (their song info loads in
    // the background), so switching to it shows them at once.
    readonly property int parkedCount: {
        if (tabKey.length === 0 || live || (shownState.entry_count !== undefined && shownState.entry_count >= 0) || (shownState.entries && shownState.entries.length > 0)) return 0
        const parked = (workspaceState.tabs || []).find(item => item.key === tabKey)
        return parked ? parked.count : 0
    }
    readonly property int entryCount: {
        if (shownState.entry_count !== undefined && shownState.entry_count >= 0)
            return shownState.entry_count
        if (shownState.entries && shownState.entries.length > 0)
            return shownState.entries.length
        return parkedCount
    }
    onParkedCountChanged: updateRows()
    onEntryCountChanged: updateRows()
    function updateRows() {
        const words = searchQuery.toLowerCase().trim().split(/\s+/).filter(word => word.length > 0)
        const count = entryCount
        const next = []
        for (let index = 0; index < count; ++index) {
            if (words.length === 0) {
                next.push(index)
                continue
            }
            const text = ["title", "artist", "albumartist", "album", "genre", "composer", "filename"]
                .map(column => String(app.workspace_tab_value_at(activeKey, index, column))).join("\n").toLowerCase()
            if (words.every(word => text.indexOf(word) >= 0))
                next.push(index)
        }
        if (next.length !== rows.length || next.some((value, index) => value !== rows[index]))
            rows = next
    }
    onRevisionChanged: updateRows()
    onShownStateChanged: updateRows()
    Component.onCompleted: updateRows()
    function send(command) { app.workspace_command(JSON.stringify(command)) }
    function dropIndex(x, y) {
        if (!actions.append || x < 0 || x >= list.width - list.verticalScrollGutter
                || y < 0 || y >= list.height - list.horizontalScrollGutter)
            return -1
        // Rows view rows vary in height: find the row under the point.
        const contentPosition = y + list.contentY
        const row = list.indexAt(1, contentPosition)
        if (row < 0)
            return contentPosition <= list.originY ? 0 : rows.length
        const item = list.itemAtIndex(row)
        return Math.max(0, Math.min(rows.length,
            item && contentPosition >= item.y + item.height / 2 ? row + 1 : row))
    }
    function choose(index, modifiers) {
        const range = !!(modifiers & Qt.ShiftModifier)
        const toggle = !!(modifiers & (Qt.ControlModifier | Qt.MetaModifier))
        send({op: "selection", command: {op: "choose", index: index,
            gesture: range ? (toggle ? "add_range" : "range") : (toggle ? "toggle" : "replace")}})
        list.currentIndex = rows.indexOf(index)
        focusView.forceActiveFocus()
    }
    function selectAll() { send({op: "select", indices: rows}) }
    function activate(index) {
        send({op: "activate", index: index})
        list.currentIndex = rows.indexOf(index)
        focusView.forceActiveFocus()
    }
    function moveCursor(delta, modifiers) {
        if (!rows.length) return
        const next = Math.max(0, Math.min(rows.length - 1, list.currentIndex + delta))
        choose(rows[next], modifiers)
        if (tileMode)
            coverGrid.positionViewAtIndex(next, GridView.Contain)
        else
            list.positionViewAtIndex(next, ListView.Contain)
    }
    function sortBy(column) {
        if (!actions.append) return
        sortAscending = column === sortColumn ? !sortAscending : true
        sortColumn = column
        app.workspace_sort(column, !sortAscending)
    }
    function openContext(index, modifiers) {
        if (index >= 0 && !selectedRowSet[index]) choose(index, modifiers)
        focusView.forceActiveFocus()
        contextMenu.popup()
    }
    onSearchQueryChanged: {
        updateRows()
        if (visible) send({op: "selection", command: {op: "clear"}})
    }
    Keys.onDeletePressed: send({op: "remove"})

    // The same row and column controls as the play queue, backed by draft
    // metadata. Editing this model never changes the playback queue.
    QtObject {
        id: rowData
        readonly property int playlist_revision: editor.revision
        readonly property int playlist_count: editor.rows.length
        // The playing row moves without the queue index changing (a new
        // playlist start lands at the same index), so also follow the
        // workspace, whose revision moves whenever its playing row does.
        readonly property int current_index: {
            playlist_revision
            editor.app.current_index
            editor.app.workspace_revision
            return editor.live ? editor.app.workspace_current_index() : -1
        }
        readonly property string playback_state: editor.app.playback_state
        readonly property string current_file: editor.app.current_file
        readonly property real audio_level_low: editor.app.audio_level_low
        readonly property real audio_level_low_mid: editor.app.audio_level_low_mid
        readonly property real audio_level_mid: editor.app.audio_level_mid
        readonly property real audio_level_high_mid: editor.app.audio_level_high_mid
        readonly property real audio_level_high: editor.app.audio_level_high
        readonly property real audio_level_air: editor.app.audio_level_air
        function track_value_at(row, column) { return editor.app.workspace_tab_value_at(editor.activeKey, editor.rows[row], column) }
        function track_number_at(row) { return String(editor.rows[row] + 1) }
        function track_status_message_at(row) { return track_value_at(row, "status_message") }
        function track_missing_at(row) { return track_value_at(row, "missing") === "true" }
        function play_pause() { editor.app.play_pause() }
        function toggle_stars(row) { editor.app.workspace_toggle_stars(String(editor.rows[Number(row)])) }
        readonly property int desktop_art_revision: editor.app.desktop_art_revision
        function track_cover_at(row) { return editor.app.workspace_tab_cover_at(editor.activeKey, editor.rows[row]) }
        function track_tile_at(row) { return editor.app.workspace_tab_tile_at(editor.activeKey, editor.rows[row]) }
        function tags_pending() { return editor.app.workspace_tab_tags_pending(editor.activeKey) }
        function track_known_image_at(row, tile) { return editor.app.workspace_tab_known_image_at(editor.activeKey, editor.rows[row], tile) }
    }
    QtObject {
        id: fallbackSearch
        function highlightedName(text) { return text }
        function icon_name() { return "kog-format-audio" }
    }
    ColumnLayout {
        anchors.fill: parent
        spacing: 0
        Item {
            id: headerViewport
            visible: editor.shownMode === "list" && !editor.compact
            Layout.fillWidth: true
            // Runs over the scroll bar's gutter too, so the header island
            // is not cut short of the pane's edge there.
            Layout.preferredHeight: header.implicitHeight
            clip: true
            PlaylistHeader {
                id: header
                objectName: "workspacePlaylistHeader"
                x: -list.contentX
                width: Math.max(headerViewport.width, totalWidth)
                height: implicitHeight
                availableWidth: headerViewport.width - list.verticalScrollGutter
                theme: editor.theme
                app: rowData
                cacheKey: editor.activeKey
                savedLayout: editor.app.playlist_column_layout
                sortColumn: editor.sortColumn
                sortAscending: editor.sortAscending
                onSortRequested: column => editor.sortBy(column)
                onColumnLayoutChanged: layout => editor.app.save_playlist_column_layout(layout)
            }
        }
        PlaylistSortBar {
            visible: editor.shownMode !== "list"
            Layout.fillWidth: true
            Layout.preferredHeight: implicitHeight
            theme: editor.theme
            orderLabel: qsTr("Playlist Order")
            showLines: editor.shownMode === "rows" || editor.shownMode === "flow"
            rowLines: editor.rowLines
            defaultRowLines: editor.defaultRowLines
            onRowLinesRequested: lines => editor.rowLinesRequested(lines)
            sortColumn: editor.sortColumn
            sortAscending: editor.sortAscending
            onSortRequested: column => editor.sortBy(column)
        }
        Label {
            visible: text.length > 0
            Layout.fillWidth: true
            padding: 8
            text: editor.tab.loading ? qsTr("Loading playlist…") : editor.shownState.error || ""
            wrapMode: Text.WordWrap
            color: editor.theme.text
        }
        ListView {
            id: list
            objectName: "workspacePlaylistView"
            visible: !editor.tileMode
            onHeightChanged: if (editor.revealPending) Qt.callLater(editor.revealPlaying)
            Layout.fillWidth: true
            Layout.fillHeight: true
            clip: true
            model: editor.rows.length
            reuseItems: true
            cacheBuffer: Math.min(height * 1.5, 1200)
            boundsBehavior: Flickable.StopAtBounds
            readonly property real verticalScrollGutter: verticalBar.visible ? verticalBar.implicitWidth + 4 : 0
            readonly property real horizontalScrollGutter: horizontalBar.visible ? horizontalBar.implicitHeight + 4 : 0
            contentWidth: editor.compact || editor.shownMode === "rows" ? width
                : Math.max(width, header.totalWidth + verticalScrollGutter)
            flickableDirection: Flickable.AutoFlickDirection
            maximumFlickVelocity: 12000
            flickDeceleration: 2200
            keyNavigationEnabled: false
            Keys.onReturnPressed: if (currentIndex >= 0) editor.activate(editor.rows[currentIndex])
            Keys.onEnterPressed: if (currentIndex >= 0) editor.activate(editor.rows[currentIndex])
            Keys.onUpPressed: event => { editor.moveCursor(-1, event.modifiers); event.accepted = true }
            Keys.onDownPressed: event => { editor.moveCursor(1, event.modifiers); event.accepted = true }
            Keys.onPressed: event => {
                if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && event.modifiers & Qt.ShiftModifier)) {
                    editor.openContext(-1, Qt.NoModifier)
                    event.accepted = true
                } else if (event.key === Qt.Key_A && event.modifiers & (Qt.ControlModifier | Qt.MetaModifier)) {
                    editor.selectAll()
                    event.accepted = true
                }
            }
            delegate: editor.compact ? classicRow : (editor.shownMode === "rows" ? cardRow : tableRow)
            onContentYChanged: { scrollSave.restart(); verticalBar.flash() }
            onContentXChanged: { scrollSave.restart(); horizontalBar.flash() }
            // Away from the window's right edge, so the pointer grabs the
            // pill rather than the window's resize border.
            ScrollBar.vertical: FadingScrollBar { id: verticalBar; edgeInset: 10 }
            ScrollBar.horizontal: FadingScrollBar { id: horizontalBar; orientation: Qt.Horizontal }
            footer: Item { width: 1; height: list.horizontalScrollGutter }
            KineticWheelHandler { view: list; orientation: Qt.Vertical }
            KineticWheelHandler { view: list; orientation: Qt.Horizontal }
            Item {
                anchors.fill: parent
                z: -1
                Repeater {
                    model: list.count === 0 && !editor.compact ? Math.ceil(list.height / 24) : 0
                    Rectangle {
                        required property int index
                        x: 6; y: index * 24 + 3
                        width: Math.max(0, list.width - 12 - list.verticalScrollGutter)
                        height: 18; radius: 4
                        visible: index % 2 === 1
                        color: editor.theme.alternateBase
                    }
                }
                MouseArea {
                    anchors.fill: parent
                    acceptedButtons: Qt.RightButton
                    onClicked: editor.openContext(-1, Qt.NoModifier)
                }
            }
        }
        PlaylistCoverGrid {
            id: coverGrid
            objectName: "workspaceCoverGrid"
            visible: editor.tileMode
            Layout.fillWidth: true
            Layout.fillHeight: true
            rowCount: visible ? editor.rows.length : 0
            app: rowData
            theme: editor.theme
            searchModel: editor.searchModel
            searchQuery: editor.searchQuery
            selectionTest: row => !!editor.selectedRowSet[editor.rows[row]]
            groupSource: () => editor.app.workspace_tab_album_groups(editor.activeKey,
                JSON.stringify(editor.rows))
            groupScope: editor.activeKey
            libraryAlbums: editor.activeKey.startsWith("mix:")
            rowLines: editor.rowLines
            flow: editor.shownMode === "flow"
            onPressed: (row, modifiers, button) => {
                if (button === Qt.RightButton) editor.openContext(editor.rows[row], modifiers)
                else editor.choose(editor.rows[row], modifiers)
            }
            onActivated: row => editor.activate(editor.rows[row])
            onOpenVisualizer: editor.openVisualizer()
            Keys.onReturnPressed: if (list.currentIndex >= 0) editor.activate(editor.rows[list.currentIndex])
            Keys.onEnterPressed: if (list.currentIndex >= 0) editor.activate(editor.rows[list.currentIndex])
            Keys.onPressed: event => {
                if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && event.modifiers & Qt.ShiftModifier)) {
                    editor.openContext(-1, Qt.NoModifier)
                    event.accepted = true
                } else if (event.key === Qt.Key_A && event.modifiers & (Qt.ControlModifier | Qt.MetaModifier)) {
                    editor.selectAll()
                    event.accepted = true
                }
            }
            onVisibleChanged: if (visible) Qt.callLater(() => {
                if (list.currentIndex >= 0)
                    coverGrid.positionViewAtIndex(list.currentIndex, GridView.Contain)
                else
                    editor.revealPlaying()
            })
        }
    }
    TextMetrics {
        id: editorTableAlbumMetrics
        font.family: "Ubuntu Nerd Font Propo"
        font.pixelSize: 12
    }
    TextMetrics {
        id: editorCardAlbumMetrics
        font.family: "Ubuntu Nerd Font Propo"
        font.pixelSize: 11
    }
    Component {
        id: tableRow
        PlaylistRow {
            required property int index
            width: Math.max(0, list.contentWidth - list.verticalScrollGutter)
            app: rowData
            columns: header
            albumMetrics: editorTableAlbumMetrics
            searchModel: editor.searchModel
            searchQuery: editor.searchQuery
            theme: editor.theme
            rowIndex: index
            selected: !!editor.selectedRowSet[editor.rows[index]]
            onOpenVisualizer: editor.openVisualizer()
            onPressed: (row, modifiers, button) => {
                if (button === Qt.RightButton) editor.openContext(editor.rows[row], modifiers)
                else editor.choose(editor.rows[row], modifiers)
            }
            onActivated: row => editor.activate(editor.rows[row])
            onDragStarted: row => {
                if (editor.actions.append && !editor.selectedRowSet[editor.rows[row]])
                    editor.choose(editor.rows[row], Qt.NoModifier)
            }
            onDragMoved: (viewX, viewY) => editor.dropTarget = editor.dropIndex(viewX, viewY)
            onDragFinished: (viewX, viewY) => {
                const target = editor.dropIndex(viewX, viewY)
                editor.dropTarget = -1
                if (target < 0) return
                editor.app.workspace_move(target === editor.rows.length ? editor.entryCount : editor.rows[target])
            }
            onDragCanceled: editor.dropTarget = -1
        }
    }
    Component {
        id: cardRow
        PlaylistCardRow {
            required property int index
            width: Math.max(0, list.width - list.verticalScrollGutter)
            app: rowData
            albumMetrics: editorCardAlbumMetrics
            searchModel: editor.searchModel
            searchQuery: editor.searchQuery
            theme: editor.theme
            rowIndex: index
            lines: editor.rowLines
            selected: !!editor.selectedRowSet[editor.rows[index]]
            onOpenVisualizer: editor.openVisualizer()
            onPressed: (row, modifiers, button) => {
                if (button === Qt.RightButton) editor.openContext(editor.rows[row], modifiers)
                else editor.choose(editor.rows[row], modifiers)
            }
            onActivated: row => editor.activate(editor.rows[row])
            onDragStarted: row => {
                if (editor.actions.append && !editor.selectedRowSet[editor.rows[row]])
                    editor.choose(editor.rows[row], Qt.NoModifier)
            }
            onDragMoved: (viewX, viewY) => editor.dropTarget = editor.dropIndex(viewX, viewY)
            onDragFinished: (viewX, viewY) => {
                const target = editor.dropIndex(viewX, viewY)
                editor.dropTarget = -1
                if (target < 0) return
                editor.app.workspace_move(target === editor.rows.length ? editor.entryCount : editor.rows[target])
            }
            onDragCanceled: editor.dropTarget = -1
        }
    }
    PlaylistDropIndicator {
        objectName: "workspaceDropIndicator"
        rowHeight: editor.rowHeight
        view: list
        target: editor.dropTarget
        color: editor.theme.highlight
        rightInset: list.verticalScrollGutter
        bottomInset: list.horizontalScrollGutter
    }
    Component {
        id: classicRow
        Rectangle {
            required property int index
            readonly property bool selected: !!editor.selectedRowSet[editor.rows[index]]
            readonly property int revision: rowData.playlist_revision
            width: list.width; height: 13
            color: selected ? editor.theme.highlight : editor.theme.base
            Text {
                x: 2; y: 1; width: parent.width - 40; height: 12
                text: { parent.revision; return rowData.track_number_at(index) + ". " + rowData.track_value_at(index, "title") }
                textFormat: Text.PlainText; font.pixelSize: 9; elide: Text.ElideRight
                color: parent.selected ? editor.theme.highlightedText : editor.theme.text
            }
            Text {
                anchors.right: parent.right; anchors.rightMargin: 2; y: 1
                text: { parent.revision; return rowData.track_value_at(index, "length") }
                font.pixelSize: 9; color: editor.theme.text
            }
            MouseArea {
                anchors.fill: parent
                acceptedButtons: Qt.LeftButton | Qt.RightButton
                onClicked: event => event.button === Qt.RightButton
                    ? editor.openContext(editor.rows[index], event.modifiers) : editor.choose(editor.rows[index], event.modifiers)
                onDoubleClicked: editor.activate(editor.rows[index])
            }
        }
    }
    KogMenu {
        id: contextMenu
        objectName: "workspaceContextMenu"
        KogMenuItem { text: qsTr("Play Now"); icon.name: "media-playback-start"; enabled: !!editor.actions.queue; onTriggered: editor.send({op:"queue", action:"play_now"}) }
        KogMenuItem { text: qsTr("Play Next"); enabled: !!editor.actions.queue; onTriggered: editor.send({op:"queue", action:"play_next"}) }
        KogMenuItem { text: qsTr("Add to Queue"); enabled: !!editor.actions.queue; onTriggered: editor.send({op:"queue", action:"add_to_queue"}) }
        KogMenuSeparator {}
        KogMenuItem { text: qsTr("Add Play Queue"); enabled: !!editor.actions.add_play_queue; onTriggered: editor.app.workspace_add_queue_selection("all") }
        KogMenuItem { text: qsTr("Add Queue Selection"); enabled: !!editor.actions.add_queue_selection; onTriggered: editor.app.workspace_add_queue_selection(editor.queueSelection.join(",")) }
        KogMenuItem { text: qsTr("Remove Selected"); icon.name: "edit-delete"; enabled: !!editor.actions.remove; onTriggered: editor.send({op:"remove"}) }
        KogMenuItem { text: qsTr("Move Up"); enabled: !!editor.actions.move_up; onTriggered: editor.send({op:"nudge", delta:-1}) }
        KogMenuItem { text: qsTr("Move Down"); enabled: !!editor.actions.move_down; onTriggered: editor.send({op:"nudge", delta:1}) }
        KogMenuSeparator {}
        KogMenuItem { text: qsTr("Undo"); icon.name: "edit-undo"; enabled: !!editor.actions.undo; onTriggered: editor.send({op:"undo"}) }
        KogMenuItem { text: qsTr("Redo"); icon.name: "edit-redo"; enabled: !!editor.actions.redo; onTriggered: editor.send({op:"redo"}) }
        KogMenuItem { text: qsTr("Select All"); enabled: !!editor.actions.select_all; onTriggered: editor.selectAll() }
        KogMenuItem { text: qsTr("Clear Selection"); enabled: !!editor.actions.clear_selection; onTriggered: editor.send({op:"selection", command:{op:"clear"}}) }
        KogMenuSeparator {}
        KogMenuItem { text: qsTr("Save"); icon.name: "document-save"; enabled: !!editor.actions.save; onTriggered: editor.send({op:"save"}) }
        KogMenuItem { text: qsTr("Reload"); icon.name: "view-refresh"; enabled: !!editor.actions.reload; onTriggered: editor.send({op:"reload"}) }
    }
}
