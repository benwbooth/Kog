import QtQuick
import QtQuick.Controls
import QtQuick.Layouts

Window {
    palette: KogPalette {}
    id: root

    required property var app
    signal openPlayer()
    property int displayDuration: 8000
    property var layerPlacement: null
    property alias settingsFile: placement.fileName
    property real rightMargin: placement.rightMargin
    property real bottomMargin: placement.bottomMargin
    readonly property bool dragging: false
    readonly property bool pointerInside: hover.hovered
    // Move controls (corner jumps, edge nudges, close) stay out of the
    // way until the pointer is over the notification.
    readonly property bool controlsVisible: hover.hovered
    readonly property bool playing: app.playback_state === "playing"
    readonly property string detail: [app.now_artist, app.current_album]
        .filter(value => value.length > 0).join("  ·  ")
    readonly property real progress: app.duration_seconds > 0
        ? Math.max(0, Math.min(1, app.position_seconds / app.duration_seconds)) : 0

    objectName: "kogNowPlayingNotification"
    title: qsTr("Kog — Now Playing")
    width: 420
    height: 186
    color: "transparent"
    flags: Qt.Tool | Qt.FramelessWindowHint | Qt.WindowStaysOnTopHint
        | Qt.WindowDoesNotAcceptFocus
    // A notification must also work while the main player is hidden to tray.
    transientParent: null

    SqliteSettings {
        app: root.app
        id: placement
        category: "NowPlayingNotification"
        property real rightMargin: 16
        property real bottomMargin: 16
        values: ({rightMargin: placement.rightMargin, bottomMargin: placement.bottomMargin})
    }

    Component.onCompleted: {
        if (Qt.platform.pluginName === "wayland" || Qt.platform.pluginName === "wayland-egl") {
            const component = Qt.createComponent(Qt.resolvedUrl("NotificationLayerShell.qml"))
            if (component.status === Component.Ready)
                layerPlacement = component.createObject(root, { target: root })
        }
    }

    function applyPosition() {
        if (layerPlacement)
            return // Layer-shell anchors and margins place the surface on Wayland.
        x = screen.virtualX + screen.desktopAvailableWidth - width - rightMargin
        y = screen.virtualY + screen.desktopAvailableHeight - height - bottomMargin
    }

    function resetPosition() {
        moveToCorner("bottomRight")
    }

    // Corner presets expressed in the same bottom-right margins the
    // drag uses, so every placement shares one code path: a top-left
    // corner is just large right/bottom margins. Exact, no tracking.
    function moveToCorner(corner) {
        // Available geometry, not full output: a panel would otherwise
        // cover the window's own controls. The reserved-area inset is
        // subtracted again for the top corners because some compositors
        // apply layer-shell margins against the full output while still
        // excluding panels, which clipped the window's top edge.
        const availW = root.screen.desktopAvailableWidth
        const availH = root.screen.desktopAvailableHeight
        const panelInset = Math.max(0, root.screen.height - availH)
        const maxRight = Math.max(0, availW - root.width)
        const maxBottom = Math.max(0, availH - root.height)
        const edge = 16
        const topClearance = Math.max(0, maxBottom - edge - panelInset - edge)
        if (corner === "topLeft") {
            rightMargin = Math.max(0, maxRight - edge)
            bottomMargin = topClearance
        } else if (corner === "topRight") {
            rightMargin = edge
            bottomMargin = topClearance
        } else if (corner === "bottomLeft") {
            rightMargin = Math.max(0, maxRight - edge)
            bottomMargin = edge
        } else {
            rightMargin = edge
            bottomMargin = edge
        }
        savePosition()
        if (!root.layerPlacement)
            root.applyPosition()
    }

    // Shift the notification by a screen-space delta (right/down
    // positive), clamped to the available desktop.
    function nudge(dx, dy) {
        const availW = root.screen.desktopAvailableWidth
        const availH = root.screen.desktopAvailableHeight
        rightMargin = Math.max(0, Math.min(rightMargin - dx, availW - width))
        bottomMargin = Math.max(0, Math.min(bottomMargin - dy, availH - height))
        savePosition()
        if (!root.layerPlacement)
            root.applyPosition()
    }

    function savePosition() {
        placement.rightMargin = rightMargin
        placement.bottomMargin = bottomMargin
        // Commit both changed margins before returning from the drag.
        placement.setValue("rightMargin", rightMargin)
        placement.setValue("bottomMargin", bottomMargin)
    }

    function timeLabel(seconds) {
        const total = Math.max(0, Math.floor(seconds))
        const minutes = Math.floor(total / 60)
        return minutes + ":" + String(total % 60).padStart(2, "0")
    }

    function present() {
        // A track can outlive the pane (clearing the playlist detaches it),
        // so the guard is "nothing loaded", not "no current row".
        if (app.current_index < 0 && app.playback_state === "stopped")
            return
        rightMargin = Math.max(0, Math.min(rightMargin,
            root.screen.desktopAvailableWidth - width))
        bottomMargin = Math.max(0, Math.min(bottomMargin,
            root.screen.desktopAvailableHeight - height))
        applyPosition()
        show()
        if (!pointerInside && !dragging)
            dismissTimer.restart()
    }

    function dismiss() {
        dismissTimer.stop()
        hide()
    }

    onClosing: event => {
        event.accepted = false
        dismiss()
    }
    onVisibleChanged: {
        if (visible)
            entrance.restart()
        else
            dismissTimer.stop()
    }

    Timer {
        id: dismissTimer
        interval: root.displayDuration
        onTriggered: root.dismiss()
    }

    HoverHandler {
        id: hover
        parent: root.contentItem
        onHoveredChanged: {
            if (hovered || root.dragging)
                dismissTimer.stop()
            else if (root.visible)
                dismissTimer.restart()
        }
    }

    component TransportButton: CogButton {
        id: button
        property bool primary: false
        focusPolicy: Qt.NoFocus
        implicitWidth: primary ? 38 : 32
        implicitHeight: primary ? 38 : 32
        iconBackground: primary ? palette.highlight : root.palette.window

        // Render the bundled SVG directly: some desktop ToolButton styles
        // discard their icon content when given a custom background.
        contentItem: Image {
            objectName: "notificationButtonIcon"
            source: button.icon.source
            sourceSize: Qt.size(button.icon.width, button.icon.height)
            fillMode: Image.Pad
            opacity: button.enabled ? 1 : 0.4
        }

        background: Rectangle {
            radius: button.primary ? height / 2 : 6
            color: button.primary ? button.palette.highlight
                : (button.down ? button.palette.mid
                    : (button.hovered ? button.palette.alternateBase : "transparent"))
            opacity: button.enabled ? 1 : 0.4
        }
    }

    Rectangle {
        id: card
        anchors.fill: parent
        anchors.margins: 4
        radius: 12
        color: root.palette.window
        border.color: root.palette.mid
        border.width: 1

        NumberAnimation {
            id: entrance
            target: card
            property: "opacity"
            from: 0
            to: 1
            duration: 140
            easing.type: Easing.OutCubic
        }

        ColumnLayout {
            anchors.fill: parent
            anchors.margins: 14
            spacing: 10

            RowLayout {
                id: header
                objectName: "notificationHeader"
                Layout.fillWidth: true
                // Side insets clear the corner move buttons.
                Layout.leftMargin: 22
                Layout.rightMargin: 22
                spacing: 7
                TapHandler {
                    acceptedButtons: Qt.RightButton
                    onTapped: positionMenu.popup()
                }
                KogMenu {
                    id: positionMenu
                    KogMenuItem {
                        text: qsTr("Reset position above tray")
                        onTriggered: root.resetPosition()
                    }
                    KogMenuSeparator {}
                    KogMenuItem {
                        text: qsTr("Move to top left")
                        onTriggered: root.moveToCorner("topLeft")
                    }
                    KogMenuItem {
                        text: qsTr("Move to top right")
                        onTriggered: root.moveToCorner("topRight")
                    }
                    KogMenuItem {
                        text: qsTr("Move to bottom left")
                        onTriggered: root.moveToCorner("bottomLeft")
                    }
                    KogMenuItem {
                        text: qsTr("Move to bottom right")
                        onTriggered: root.moveToCorner("bottomRight")
                    }
                }
                Image {
                    source: Qt.resolvedUrl("icons/kog.svg")
                    sourceSize: Qt.size(20, 20)
                    Layout.preferredWidth: 18
                    Layout.preferredHeight: 18
                }
                Label {
                    text: qsTr("Kog")
                    font.bold: true
                    font.pixelSize: 11
                }
                Label {
                    text: root.playing ? qsTr("Now playing")
                        : (root.app.playback_state === "paused" ? qsTr("Paused") : qsTr("Stopped"))
                    color: root.palette.placeholderText
                    font.pixelSize: 11
                }
                Item { Layout.fillWidth: true }
                TransportButton {
                    objectName: "dismissNotification"
                    iconName: "window-close"
                    toolTip: qsTr("Dismiss")
                    implicitWidth: 24
                    implicitHeight: 24
                    icon.width: 14
                    icon.height: 14
                    // Hover-only like the move controls, but kept in the
                    // layout so the header does not reflow when it appears.
                    opacity: root.controlsVisible ? 1 : 0
                    enabled: root.controlsVisible
                    onClicked: root.dismiss()
                }
            }

            // The playing song's cover, the same file the transport bar
            // shows; it binds to the path, so a cover that arrives after
            // the popup appears fills in. No cover keeps the text-only look.
            RowLayout {
                Layout.fillWidth: true
                spacing: 12

                Image {
                    id: coverArt
                    objectName: "notificationCover"
                    readonly property bool hasCover: root.app.current_artwork_path.length > 0
                    visible: hasCover && status !== Image.Error
                    Layout.preferredWidth: 88
                    Layout.preferredHeight: 88
                    Layout.alignment: Qt.AlignVCenter
                    source: hasCover ? "file://" + root.app.current_artwork_path : ""
                    sourceSize.width: 176
                    sourceSize.height: 176
                    // A chosen cover replaces the file at the same path.
                    cache: false
                    fillMode: Image.PreserveAspectFit
                    mipmap: true
                    asynchronous: true
                    Accessible.name: qsTr("Album cover")
                    TapHandler { onTapped: { root.openPlayer(); root.dismiss() } }
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 10

                    ColumnLayout {
                        Layout.fillWidth: true
                        spacing: 3
                        Label {
                            objectName: "notificationTitle"
                            Layout.fillWidth: true
                            text: root.app.now_title
                            textFormat: Text.PlainText
                            font.pixelSize: 15
                            font.weight: Font.DemiBold
                            elide: Text.ElideRight
                            ToolTip.visible: titleHover.hovered && truncated
                            ToolTip.text: text
                            ToolTip.delay: 550
                            HoverHandler { id: titleHover }
                            TapHandler { onTapped: { root.openPlayer(); root.dismiss() } }
                        }
                        Label {
                            Layout.fillWidth: true
                            text: root.detail.length > 0 ? root.detail : qsTr("Local music · Kog")
                            textFormat: Text.PlainText
                            color: root.palette.placeholderText
                            font.pixelSize: 12
                            elide: Text.ElideRight
                        }
                    }

                    RowLayout {
                        Layout.fillWidth: true
                        Layout.leftMargin: coverArt.visible ? 0 : 22
                        Layout.rightMargin: 22
                        spacing: 4
                        Label {
                            text: root.timeLabel(root.app.position_seconds)
                                + " / " + root.timeLabel(root.app.duration_seconds)
                            color: root.palette.placeholderText
                            font.pixelSize: 11
                            Layout.fillWidth: true
                            Layout.preferredHeight: 16
                            width: 110
                            height: 16
                            verticalAlignment: Text.AlignVCenter
                        }
                        TransportButton {
                            objectName: "notificationPrevious"
                            iconName: "media-skip-backward"
                            toolTip: qsTr("Previous")
                            enabled: root.app.playlist_count > 0 || root.app.playback_state !== "stopped"
                            onClicked: root.app.previous()
                        }
                        TransportButton {
                            objectName: "notificationPlayPause"
                            primary: true
                            iconName: root.playing ? "media-playback-pause" : "media-playback-start"
                            toolTip: root.playing ? qsTr("Pause") : qsTr("Play")
                            enabled: root.app.playlist_count > 0 || root.app.playback_state !== "stopped"
                            onClicked: root.app.play_pause()
                        }
                        TransportButton {
                            objectName: "notificationStop"
                            iconName: "media-playback-stop"
                            toolTip: qsTr("Stop")
                            enabled: root.app.playback_state !== "stopped"
                            onClicked: root.app.stop()
                        }
                        TransportButton {
                            objectName: "notificationNext"
                            iconName: "media-skip-forward"
                            toolTip: qsTr("Next")
                            enabled: root.app.playlist_count > 0 || root.app.playback_state !== "stopped"
                            onClicked: root.app.next()
                        }
                    }
                }
            }

            Rectangle {
                Layout.fillWidth: true
                Layout.leftMargin: 22
                Layout.rightMargin: 22
                Layout.preferredHeight: 3
                radius: 1.5
                color: root.palette.alternateBase
                Rectangle {
                    width: parent.width * root.progress
                    height: parent.height
                    radius: parent.radius
                    color: root.palette.highlight
                }
            }
        }

        component CornerMoveButton: CogButton {
            implicitWidth: 18
            implicitHeight: 18
            font.pixelSize: 10
            visible: root.controlsVisible
            opacity: hovered ? 1 : 0.55
        }

        // Edge nudges: one straight arrow per side, shifting the window
        // by a small step so it can be positioned finely.
        component NudgeMoveButton: CornerMoveButton {
            readonly property int step: 24
        }

        CornerMoveButton {
            objectName: "cornerTopLeft"
            anchors.top: card.top
            anchors.left: card.left
            anchors.margins: 3
            glyph: "↖"
            toolTip: qsTr("Move to top left")
            Accessible.name: toolTip
            onClicked: root.moveToCorner("topLeft")
        }
        CornerMoveButton {
            objectName: "cornerTopRight"
            anchors.top: card.top
            anchors.right: card.right
            anchors.margins: 3
            glyph: "↗"
            toolTip: qsTr("Move to top right")
            Accessible.name: toolTip
            onClicked: root.moveToCorner("topRight")
        }
        CornerMoveButton {
            objectName: "cornerBottomLeft"
            anchors.bottom: card.bottom
            anchors.left: card.left
            anchors.margins: 3
            glyph: "↙"
            toolTip: qsTr("Move to bottom left")
            Accessible.name: toolTip
            onClicked: root.moveToCorner("bottomLeft")
        }
        CornerMoveButton {
            objectName: "cornerBottomRight"
            anchors.bottom: card.bottom
            anchors.right: card.right
            anchors.margins: 3
            glyph: "↘"
            toolTip: qsTr("Move to bottom right")
            Accessible.name: toolTip
            onClicked: root.moveToCorner("bottomRight")
        }

        NudgeMoveButton {
            objectName: "nudgeUp"
            anchors.top: card.top
            anchors.horizontalCenter: card.horizontalCenter
            anchors.topMargin: 2
            glyph: "↑"
            toolTip: qsTr("Nudge up")
            Accessible.name: toolTip
            onClicked: root.nudge(0, -step)
        }
        NudgeMoveButton {
            objectName: "nudgeDown"
            anchors.bottom: card.bottom
            anchors.horizontalCenter: card.horizontalCenter
            anchors.bottomMargin: 2
            glyph: "↓"
            toolTip: qsTr("Nudge down")
            Accessible.name: toolTip
            onClicked: root.nudge(0, step)
        }
        NudgeMoveButton {
            objectName: "nudgeLeft"
            anchors.left: card.left
            anchors.verticalCenter: card.verticalCenter
            anchors.leftMargin: 2
            glyph: "←"
            toolTip: qsTr("Nudge left")
            Accessible.name: toolTip
            onClicked: root.nudge(-step, 0)
        }
        NudgeMoveButton {
            objectName: "nudgeRight"
            anchors.right: card.right
            anchors.verticalCenter: card.verticalCenter
            anchors.rightMargin: 2
            glyph: "→"
            toolTip: qsTr("Nudge right")
            Accessible.name: toolTip
            onClicked: root.nudge(step, 0)
        }
    }
}
