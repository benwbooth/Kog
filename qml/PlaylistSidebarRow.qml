import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

FocusScope {
    id: row
    required property int pid
    required property string name
    required property int entryCount
    required property var theme
    property bool selected: false
    property bool renaming: false
    property bool canAppend: true
    property string destinationName: qsTr("Play Queue")
    // The playlist's first cover, filling the icon, made off the UI thread;
    // empty while there are none, when the playlist mark (Favorites' star)
    // shows instead.
    property string coverUrl: ""
    readonly property bool favorite: pid === 0
    readonly property bool history: pid === -9000
    readonly property bool darkTheme: 0.2126 * theme.base.r
        + 0.7152 * theme.base.g + 0.0722 * theme.base.b < 0.5
    readonly property bool dragging: pointer.dragging
    signal selectedWithModifiers(int modifiers)
    signal opened()
    signal appendRequested()
    signal contextRequested()
    signal renameAccepted(string name)
    signal renameCancelled()
    signal navigationRequested(int delta, int modifiers)
    signal dragStarted()
    signal dragMoved(real x, real y)
    signal dragFinished(real x, real y)
    signal dragCancelled()
    implicitHeight: 21
    Accessible.role: Accessible.ListItem
    Accessible.name: name
    Accessible.selected: selected
    Keys.onReturnPressed: opened()
    Keys.onEnterPressed: opened()
    Keys.onUpPressed: event => { navigationRequested(-1, event.modifiers); event.accepted = true }
    Keys.onDownPressed: event => { navigationRequested(1, event.modifiers); event.accepted = true }
    Keys.onPressed: event => {
        if (event.key === Qt.Key_Menu || (event.key === Qt.Key_F10 && event.modifiers & Qt.ShiftModifier)) {
            contextRequested()
            event.accepted = true
        }
    }
    Rectangle {
        anchors.fill: parent
        radius: 4
        visible: row.selected || hover.hovered || row.activeFocus
        color: row.selected ? row.theme.highlight : row.theme.button
        border.width: row.activeFocus ? 1 : 0
        border.color: row.theme.highlight
    }
    RowLayout {
        anchors.fill: parent
        anchors.leftMargin: 8
        anchors.rightMargin: 42
        spacing: 6
        Item {
            Layout.preferredWidth: 16
            Layout.preferredHeight: 16
            Image {
                id: coverImage
                anchors.fill: parent
                source: row.coverUrl
                visible: status === Image.Ready
                asynchronous: true
                cache: true
                smooth: true
                mipmap: true
                fillMode: Image.PreserveAspectFit
            }
            Image {
                visible: !coverImage.visible
                anchors.centerIn: parent
                width: row.favorite ? 14 : 16
                height: width
                source: Qt.resolvedUrl(row.favorite
                    ? "icons/star-filled.svg"
                    : (row.history ? "icons/history" : "icons/kog-format-playlist")
                        + (row.selected || row.darkTheme ? "-light" : "") + ".svg")
                sourceSize.width: width * 2
                sourceSize.height: height * 2
                fillMode: Image.PreserveAspectFit
                mipmap: true
            }
        }
        Label {
            id: nameLabel
            Layout.fillWidth: true
            visible: !row.renaming
            text: row.name
            font.family: "Ubuntu Nerd Font Propo"
            font.pixelSize: 12
            color: row.selected ? row.theme.highlightedText : row.theme.text
            elide: Text.ElideRight
            // The whole name, only when the row cuts it short.
            ToolTip.visible: hover.hovered && truncated && !pointer.dragging
            ToolTip.delay: 600
            ToolTip.text: row.name
        }
        // Built only while renaming: a text field per row is the costliest
        // part of a row, and rows are made as the list scrolls.
        Loader {
            Layout.fillWidth: true
            active: row.renaming
            visible: active
            sourceComponent: TextField {
                text: row.name
                font.pixelSize: 12
                selectByMouse: true
                maximumLength: 120
                background: Item {}
                Component.onCompleted: { forceActiveFocus(); selectAll() }
                onAccepted: row.renameAccepted(text)
                Keys.onEscapePressed: row.renameCancelled()
                onActiveFocusChanged: if (!activeFocus && row.renaming) row.renameAccepted(text)
            }
        }
        Label {
            visible: !row.renaming
            text: String(row.entryCount)
            font.family: "Ubuntu Nerd Font Propo"
            font.pixelSize: 11
            color: row.selected ? row.theme.highlightedText : row.theme.placeholderText
        }
    }
    HoverHandler { id: hover }
    MouseArea {
        id: pointer
        anchors.fill: parent
        enabled: !row.renaming
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        preventStealing: dragging
        property real pressX: 0
        property real pressY: 0
        property bool dragging: false
        // Keep the release after a drag from also selecting/opening the row.
        property bool dragged: false
        onPressed: mouse => {
            pressX = mouse.x; pressY = mouse.y
            dragging = false; dragged = false
            row.forceActiveFocus()
            if (mouse.button === Qt.RightButton) row.contextRequested()
        }
        onPositionChanged: mouse => {
            if (!(mouse.buttons & Qt.LeftButton)) return
            if (!dragging && (Math.abs(mouse.x - pressX) >= Application.styleHints.startDragDistance
                    || Math.abs(mouse.y - pressY) >= Application.styleHints.startDragDistance)) {
                dragging = true; dragged = true
                row.dragStarted()
            }
            if (dragging) row.dragMoved(mouse.x, mouse.y)
        }
        onClicked: mouse => {
            if (mouse.button === Qt.LeftButton && !dragged) row.selectedWithModifiers(mouse.modifiers)
        }
        onDoubleClicked: mouse => {
            if (mouse.button === Qt.LeftButton && !dragged) row.opened()
        }
        onReleased: mouse => {
            if (dragging) row.dragFinished(mouse.x, mouse.y)
            dragging = false
        }
        onCanceled: { dragging = false; dragged = false; row.dragCancelled() }
    }
    // Also built only when shown.
    Loader {
        anchors.right: parent.right
        // Clear of the list's 8px scroll bar strip.
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        width: 20; height: 20
        active: !row.renaming && (hover.hovered || row.selected || row.activeFocus)
        sourceComponent: ToolButton {
            id: appendButton
            objectName: "appendPlaylistButton"
            padding: 0
            enabled: row.canAppend && row.entryCount > 0
            text: "+"
            font.pixelSize: 15
            display: AbstractButton.TextOnly
            flat: true
            Accessible.name: qsTr("Append to “%1”").arg(row.destinationName)
            ToolTip.visible: hovered
            ToolTip.delay: 500
            ToolTip.text: row.entryCount === 0 ? qsTr("This playlist is empty")
                : (enabled ? Accessible.name : qsTr("“%1” cannot be edited").arg(row.destinationName))
            onClicked: row.appendRequested()
        }
    }
}
