import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Item {
    id: bar
    required property var app
    required property var workspaceState
    property string appendTarget: ""
    property string draggedKey: ""
    property bool dragCanceled: false
    property bool syncingTabs: false
    property real dragX: 0
    property real dragY: 0
    property var dropBefore: undefined
    property real dropX: -1
    readonly property var entries: workspaceState.tabs || []
    readonly property bool multipleTabs: entries.length > 1
    visible: multipleTabs
    implicitHeight: multipleTabs ? Math.max(tabs.implicitHeight, 30) : 0
    function send(command) { app.workspace_command(JSON.stringify(command)) }
    function updateTabDrop(x, y) {
        dragX = x; dragY = y; dropX = -1; dropBefore = undefined
        if (x < 0 || x > width || y < 0 || y > height) return
        for (let index = 0; index < tabs.count; ++index) {
            const item = tabs.itemAt(index)
            if (item.tabKey === draggedKey) continue
            const point = item.mapToItem(bar, 0, 0)
            if (x < point.x + item.width / 2) {
                dropBefore = item.tabKey; dropX = Math.max(1, point.x); return
            }
        }
        dropBefore = null
        const last = tabs.itemAt(tabs.count - 1)
        dropX = Math.min(width - 2, last.mapToItem(bar, last.width, 0).x)
    }
    function cancelTabDrag() { draggedKey = ""; dropBefore = undefined; dropX = -1 }
    Shortcut {
        sequence: "Escape"
        enabled: bar.draggedKey !== ""
        onActivated: { bar.dragCanceled = true; bar.cancelTabDrag() }
    }
    Timer {
        interval: 40; repeat: true; running: bar.draggedKey !== ""
        onTriggered: {
            if (bar.dragY < 0 || bar.dragY > bar.height) return
            const view = tabs.contentItem
            const delta = bar.dragX < 28 ? -12 : bar.dragX > bar.width - 28 ? 12 : 0
            view.contentX = Math.max(0, Math.min(Math.max(0, view.contentWidth - view.width), view.contentX + delta))
            bar.updateTabDrop(bar.dragX, bar.dragY)
        }
    }
    Rectangle {
        z: 10; x: bar.dropX; y: 2; width: 3; height: parent.height - 4
        color: tabs.palette.highlight; visible: bar.draggedKey !== "" && bar.dropX >= 0
    }
    function tabAtPoint(from, x, y) {
        const point = from.mapToItem(tabs, x, y)
        if (!visible || point.x < 0 || point.x >= tabs.width || point.y < 0 || point.y >= tabs.height)
            return ""
        for (let index = 0; index < tabs.count; ++index) {
            const item = tabs.itemAt(index)
            const local = from.mapToItem(item, x, y)
            if (local.x >= 0 && local.x < item.width && local.y >= 0 && local.y < item.height)
                return item.tabKey
        }
        return ""
    }
    // Workspace snapshots replace their array on every revision. Reconcile
    // native controls by key so TabBar keeps ownership of existing buttons.
    function syncTabs() {
        if (!tabs) return
        syncingTabs = true
        for (let index = 0; index < entries.length; ++index) {
            const entry = entries[index]
            let existing = index
            while (existing < tabs.count && tabs.itemAt(existing).tabKey !== entry.key)
                ++existing
            if (existing === tabs.count)
                tabs.insertItem(index, tabButton.createObject(bar, {
                    tabKey: entry.key, title: entry.name, dirty: !!entry.dirty
                }))
            else {
                if (existing !== index) tabs.moveItem(existing, index)
                const item = tabs.itemAt(index)
                item.title = entry.name
                item.dirty = !!entry.dirty
            }
        }
        while (tabs.count > entries.length) {
            const item = tabs.takeItem(tabs.count - 1)
            item.destroy()
        }
        syncActive()
        syncingTabs = false
    }
    function syncActive() {
        if (tabs && tabs.count === entries.length)
            tabs.setCurrentIndex(Math.max(0, entries.findIndex(tab => tab.key === workspaceState.active)))
    }
    onEntriesChanged: syncTabs()
    onWorkspaceStateChanged: Qt.callLater(syncActive)
    Component.onCompleted: syncTabs()
    TabButton {
        id: tabMetrics
        visible: false
        text: qsTr("Play Queue")
        font: tabs.font
    }
    // When the tabs overflow the bar, a ▾ at its end lists every tab.
    readonly property bool overflowing: !!tabs.contentItem
        && tabs.contentItem.contentWidth > tabs.width + 1
    ToolButton {
        id: tabListButton
        objectName: "playlistTabList"
        anchors.right: parent.right
        anchors.rightMargin: 4
        anchors.verticalCenter: parent.verticalCenter
        width: 28
        height: 28
        visible: bar.overflowing
        flat: true
        text: "▾"
        display: AbstractButton.TextOnly
        Accessible.name: qsTr("All playlist tabs")
        onClicked: tabListMenu.popup(tabListButton, tabListButton.width - tabListMenu.width,
            tabListButton.height)
    }
    KogMenu {
        id: tabListMenu
        Instantiator {
            model: bar.entries
            delegate: KogMenuItem {
                required property var modelData
                text: modelData.name + (modelData.dirty ? " •" : "")
                checkable: true
                checked: modelData.key === bar.workspaceState.active
                onTriggered: bar.send({op: "focus", key: modelData.key})
            }
            onObjectAdded: (index, object) => tabListMenu.insertItem(index, object)
            onObjectRemoved: (index, object) => tabListMenu.removeItem(object)
        }
    }
    TabBar {
        id: tabs
        objectName: "playlistTabBar"
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: tabListButton.visible ? tabListButton.left : parent.right
        clip: true
        // No bar of its own: the playlist's blue glow shows through, as in
        // Earshot, and the tabs float on it.
        background: Item {}
        // Keep the style's view. Replacing KDE's eagerly created ListView
        // leaves it attached to contentModel, where it can steal tab buttons
        // into its hidden content item when the model moves them.
        property bool revealQueued: false
        property bool revealing: false
        function queueRevealCurrent() {
            if (revealing || revealQueued) return
            revealQueued = true
            Qt.callLater(revealCurrent)
        }
        function revealCurrent() {
            revealQueued = false
            if (revealing) return
            const view = contentItem
            if (bar.draggedKey === "" && view.width > 0 && currentIndex >= 0 && currentIndex < count) {
                revealing = true
                view.positionViewAtIndex(currentIndex, ListView.Contain)
                revealing = false
            }
        }
        Binding {
            target: tabs.contentItem
            property: "implicitHeight"
            value: tabMetrics.implicitHeight
        }
        // Container also feeds view index changes back into TabBar. Wait
        // for reconciliation before updating the view to avoid reentry.
        Binding {
            target: tabs.contentItem
            property: "currentIndex"
            value: tabs.currentIndex
            delayed: true
        }
        Binding {
            target: tabs.contentItem
            property: "interactive"
            value: bar.draggedKey === ""
        }
        Binding {
            target: tabs.contentItem
            property: "snapMode"
            value: bar.draggedKey !== "" ? ListView.NoSnap : ListView.SnapToItem
        }
        Binding {
            target: tabs.contentItem
            property: "highlightRangeMode"
            value: bar.draggedKey !== "" ? ListView.NoHighlightRange : ListView.ApplyRange
        }
        Connections {
            target: tabs.contentItem
            function onWidthChanged() { tabs.queueRevealCurrent() }
            function onContentWidthChanged() { tabs.queueRevealCurrent() }
            function onCurrentIndexChanged() { tabs.queueRevealCurrent() }
        }
        onCurrentIndexChanged: {
            if (bar.syncingTabs) return
            Qt.callLater(function() {
                // Model updates can change the current index while bindings are
                // evaluating. Dispatch keyboard navigation after they settle.
                const entry = bar.entries[tabs.currentIndex]
                if (tabs.activeFocus && entry && tabs.count === bar.entries.length
                        && entry.key !== bar.workspaceState.active)
                    bar.send({op: "focus", key: entry.key})
            })
        }
    }
    Component {
        id: tabButton
        TabButton {
            id: tab
            required property string tabKey
            required property string title
            required property bool dirty
            // Kog draws the tab itself (below), so the label is always ours.
            readonly property bool nativePaintedLabel: true
            text: title + (dirty ? " •" : "")
            width: implicitWidth
            implicitWidth: Math.ceil(implicitContentWidth) + leftPadding + rightPadding
            leftPadding: 12
            readonly property bool pinned: tabKey === "queue" || tabKey === "home"
            rightPadding: !pinned ? closeButton.width + 12 : leftPadding
            // Flat, softly rounded tabs over the glow, as in Earshot: the
            // open tab is a raised pill with an accent underline, others
            // light up on hover.
            background: Item {
                implicitHeight: 30
                Rectangle {
                    anchors.fill: parent
                    anchors.topMargin: 3
                    anchors.bottomMargin: 2
                    anchors.leftMargin: 2
                    anchors.rightMargin: 2
                    radius: 6
                    color: tab.checked ? tab.palette.button
                        : (tab.hovered ? tab.palette.alternateBase : "transparent")
                    Behavior on color { ColorAnimation { duration: 120 } }
                }
                Rectangle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    width: parent.width - 20
                    height: 2
                    radius: 1
                    color: tab.palette.accent
                    visible: tab.checked
                }
            }
            contentItem: tabLabel
            Text {
                id: tabLabel
                objectName: "playlistTabLabel"
                text: tab.text
                font.family: "Ubuntu Nerd Font Propo"
                font.pixelSize: 13
                color: tab.checked ? tab.palette.buttonText
                    : Qt.rgba(tab.palette.buttonText.r, tab.palette.buttonText.g,
                        tab.palette.buttonText.b, 0.66)
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            onClicked: bar.send({op: "focus", key: tab.tabKey})
            opacity: bar.draggedKey === tab.tabKey ? 0.55 : 1
            MouseArea {
                anchors.fill: parent
                anchors.rightMargin: closeButton.visible ? closeButton.width + 6 : 0
                enabled: !bar.workspaceState.pending_close
                preventStealing: true
                property real startX: 0
                property real startY: 0
                onPressed: mouse => { startX = mouse.x; startY = mouse.y; bar.dragCanceled = false }
                onPositionChanged: mouse => {
                    if (!pressed || bar.dragCanceled) return
                    if (!bar.draggedKey && Math.abs(mouse.x - startX) + Math.abs(mouse.y - startY) > Qt.styleHints.startDragDistance)
                        bar.draggedKey = tab.tabKey
                    if (bar.draggedKey) {
                        const point = mapToItem(bar, mouse.x, mouse.y)
                        bar.updateTabDrop(point.x, point.y)
                    }
                }
                onReleased: mouse => {
                    if (bar.draggedKey) {
                        const point = mapToItem(bar, mouse.x, mouse.y)
                        bar.updateTabDrop(point.x, point.y)
                        if (bar.dropBefore !== undefined)
                            bar.send({op: "move_tab", key: bar.draggedKey, before: bar.dropBefore})
                    } else if (!bar.dragCanceled) bar.send({op: "focus", key: tab.tabKey})
                    bar.cancelTabDrag()
                }
                onCanceled: bar.cancelTabDrag()
            }
            Rectangle {
                anchors.fill: parent
                color: "transparent"
                border.width: 2
                border.color: tab.palette.highlight
                visible: bar.appendTarget === tab.tabKey
                radius: 3
            }
            Accessible.name: text + (tab.dirty ? qsTr("; unsaved changes") : "")
            ToolTip.visible: hovered
            ToolTip.delay: 700
            ToolTip.text: text
            ToolButton {
                id: closeButton
                objectName: "closePlaylistTab"
                visible: !tab.pinned
                anchors.right: parent.right
                anchors.rightMargin: 6
                anchors.verticalCenter: parent.verticalCenter
                width: 24; height: 24
                text: "×"
                font.pixelSize: 16
                display: AbstractButton.TextOnly
                flat: true
                Accessible.name: qsTr("Close %1").arg(tab.title)
                ToolTip.visible: hovered
                ToolTip.delay: 700
                ToolTip.text: Accessible.name
                onClicked: bar.send({op: "close", key: tab.tabKey})
            }
        }
    }
    Dialog {
        id: closeDialog
        parent: Overlay.overlay
        anchors.centerIn: parent
        modal: true
        title: qsTr("Save playlist changes?")
        visible: bar.visible && !!bar.Window.window && bar.Window.window.visible && !!bar.workspaceState.pending_close
        closePolicy: Popup.NoAutoClose
        Label { text: qsTr("The playlist has unsaved changes.") }
        footer: DialogButtonBox {
            Button { text: qsTr("Save"); onClicked: bar.send({op: "resolve_close", choice: "save"}) }
            Button { text: qsTr("Discard"); onClicked: bar.send({op: "resolve_close", choice: "discard"}) }
            Button { text: qsTr("Cancel"); onClicked: bar.send({op: "resolve_close", choice: "cancel"}) }
        }
    }
}
