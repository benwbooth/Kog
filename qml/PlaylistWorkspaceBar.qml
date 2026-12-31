import QtQuick
import QtQuick.Controls
import QtQuick.Layouts
import QtQuick.Templates as T

Item {
    id: bar
    required property var app
    required property var workspaceState
    KogPalette { id: defaultPalette }
    property var palette: defaultPalette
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
            const delta = bar.dragX < 28 ? -12 : bar.dragX > bar.width - 28 ? 12 : 0
            tabFlick.contentX = Math.max(0, Math.min(Math.max(0, tabFlick.contentWidth - tabFlick.width), tabFlick.contentX + delta))
            bar.updateTabDrop(bar.dragX, bar.dragY)
        }
    }
    Rectangle {
        z: 10; x: bar.dropX; y: 2; width: 3; height: parent.height - 4
        color: bar.palette.highlight; visible: bar.draggedKey !== "" && bar.dropX >= 0
    }
    function tabAtPoint(from, x, y) {
        const point = from.mapToItem(tabFlick, x, y)
        if (!visible || point.x < 0 || point.x >= tabFlick.width || point.y < 0 || point.y >= tabFlick.height)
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
        tabs.queueRevealCurrent()
    }
    function syncActive() {
        if (tabs && tabs.count === entries.length) {
            tabs.setCurrentIndex(Math.max(0, entries.findIndex(tab => tab.key === workspaceState.active)))
            tabs.queueRevealCurrent()
        }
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
    readonly property bool overflowing: tabs.implicitWidth > tabFlick.width + 1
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
        background: Rectangle {
            radius: 4
            color: tabListButton.down ? bar.palette.mid
                : (tabListButton.hovered ? bar.palette.alternateBase : "transparent")
        }
        contentItem: Text {
            text: tabListButton.text
            font: tabListButton.font
            color: bar.palette.buttonText
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
        }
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
    Flickable {
        id: tabFlick
        anchors.left: parent.left
        anchors.top: parent.top
        anchors.bottom: parent.bottom
        anchors.right: tabListButton.visible ? tabListButton.left : parent.right
        clip: true
        interactive: bar.overflowing && bar.draggedKey === ""
        flickableDirection: Flickable.HorizontalFlick
        boundsBehavior: Flickable.StopAtBounds
        contentWidth: tabs.width
        contentHeight: height
        onWidthChanged: tabs.queueRevealCurrent()

        TabBar {
            id: tabs
            objectName: "playlistTabBar"
            x: 0
            y: 0
            padding: 0
            spacing: 1
            width: Math.max(0, implicitWidth)
            height: tabFlick.height
            // No bar of its own: the playlist's blue glow shows through, as in
            // Earshot, and the tabs float on it.
            background: Item { implicitHeight: 30 }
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
                if (bar.draggedKey !== "" || tabFlick.width <= 0 || currentIndex < 0 || currentIndex >= count)
                    return
                const item = itemAt(currentIndex)
                if (!item) return
                revealing = true
                const maxScroll = Math.max(0, tabFlick.contentWidth - tabFlick.width)
                const itemLeft = item.x
                const itemRight = item.x + item.width
                if (maxScroll <= 0) {
                    tabFlick.contentX = 0
                } else if (itemLeft < tabFlick.contentX) {
                    tabFlick.contentX = Math.max(0, Math.min(maxScroll, itemLeft))
                } else if (itemRight > tabFlick.contentX + tabFlick.width) {
                    tabFlick.contentX = Math.max(0, Math.min(maxScroll, itemRight - tabFlick.width))
                }
                revealing = false
            }
            onImplicitWidthChanged: queueRevealCurrent()
            onCurrentIndexChanged: {
                queueRevealCurrent()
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
    }
    Component {
        id: tabButton
        T.TabButton {
            id: tab
            required property string tabKey
            required property string title
            required property bool dirty
            // Kog draws the tab itself (below), so the label is always ours.
            readonly property bool nativePaintedLabel: true
            text: title + (dirty ? " •" : "")
            implicitWidth: Math.max(56, Math.ceil(tabLabel.implicitWidth) + leftPadding + rightPadding)
            implicitHeight: Math.max(34, Math.ceil(tabLabel.implicitHeight) + topPadding + bottomPadding)
            topPadding: 8
            bottomPadding: 8
            leftPadding: 12
            readonly property bool pinned: tabKey === "queue" || tabKey === "home"
            rightPadding: !pinned ? closeButton.width + 12 : leftPadding
            // Flat, softly rounded tabs over the glow, as in Earshot: the
            // open tab is a raised pill with an accent underline, others
            // light up on hover.
            background: Item {
                implicitHeight: 34
                Rectangle {
                    id: tabBg
                    anchors.fill: parent
                    anchors.topMargin: 3
                    anchors.bottomMargin: 2
                    anchors.leftMargin: 2
                    anchors.rightMargin: 2
                    radius: 6
                    border.width: 0
                    color: tab.checked ? bar.palette.button
                        : (tab.hovered ? bar.palette.alternateBase : "transparent")
                    Behavior on color { ColorAnimation { duration: 120 } }
                }
                Rectangle {
                    anchors.horizontalCenter: parent.horizontalCenter
                    anchors.bottom: parent.bottom
                    width: Math.max(0, parent.width - 20)
                    height: 2
                    radius: 1
                    color: bar.palette.accent
                    visible: tab.checked
                }
            }
            contentItem: tabLabel
            Text {
                id: tabLabel
                objectName: "playlistTabLabel"
                text: tab.text
                font.family: "Ubuntu Nerd Font Propo"
                font.pixelSize: 16
                font.weight: Font.Normal
                color: tab.checked ? bar.palette.buttonText
                    : Qt.rgba(bar.palette.buttonText.r, bar.palette.buttonText.g,
                        bar.palette.buttonText.b, 0.66)
                horizontalAlignment: Text.AlignLeft
                verticalAlignment: Text.AlignVCenter
                elide: Text.ElideRight
            }
            property bool handledByMouseArea: false
            onClicked: {
                if (tab.handledByMouseArea) {
                    tab.handledByMouseArea = false
                    return
                }
                if (bar.workspaceState.active !== tab.tabKey)
                    bar.send({op: "focus", key: tab.tabKey})
            }
            opacity: bar.draggedKey === tab.tabKey ? 0.55 : 1
            MouseArea {
                anchors.fill: parent
                anchors.rightMargin: closeButton.visible ? closeButton.width + 6 : 0
                enabled: !bar.workspaceState.pending_close
                preventStealing: true
                property real startX: 0
                property real startY: 0
                onPressed: mouse => { tab.handledByMouseArea = true; startX = mouse.x; startY = mouse.y; bar.dragCanceled = false }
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
                    } else if (!bar.dragCanceled && bar.workspaceState.active !== tab.tabKey) {
                        bar.send({op: "focus", key: tab.tabKey})
                    }
                    bar.cancelTabDrag()
                }
                onCanceled: { tab.handledByMouseArea = false; bar.cancelTabDrag() }
            }
            Rectangle {
                anchors.fill: parent
                color: "transparent"
                border.width: 2
                border.color: bar.palette.highlight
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
                padding: 0
                text: "×"
                font.family: "Ubuntu Nerd Font Propo"
                font.pixelSize: 16
                display: AbstractButton.TextOnly
                flat: true
                background: Rectangle {
                    radius: 4
                    color: closeButton.down ? bar.palette.mid
                        : (closeButton.hovered ? (tab.checked ? bar.palette.alternateBase : bar.palette.button) : "transparent")
                    Behavior on color { ColorAnimation { duration: 120 } }
                }
                contentItem: Text {
                    text: closeButton.text
                    font: closeButton.font
                    color: bar.palette.buttonText
                    horizontalAlignment: Text.AlignHCenter
                    verticalAlignment: Text.AlignVCenter
                }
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
