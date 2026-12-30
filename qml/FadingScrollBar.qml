import QtQuick
import QtQuick.Controls

// A scroll bar that keeps its space whenever the content overflows, so rows
// never shift, but shows only while the pointer is over it, while it is
// dragged, or for a moment after the view scrolls (call flash() when its
// view moves; Kog's wheel handling scrolls content directly, which the bar
// does not see as activity).
ScrollBar {
    id: bar
    property bool scrolling: false
    // Space kept between the pill and the bar's outer edge, for a bar at
    // the window's edge, where the window's resize border takes the pointer.
    property real edgeInset: 0
    readonly property bool isVert: orientation !== Qt.Horizontal
    readonly property bool shown: size < 0.999 && (active || scrolling || hovered || pressed)

    policy: size < 0.999 ? ScrollBar.AlwaysOn : ScrollBar.AlwaysOff
    minimumSize: 0.04
    padding: 0
    hoverEnabled: true
    z: 20

    // Pin to the Flickable's viewport edge (BenUI's Flickable does not auto-anchor
    // ScrollBar.vertical/horizontal children).
    readonly property real stripWidth: (hovered || pressed ? 11 : 8) + edgeInset
    readonly property real stripHeight: hovered || pressed ? 11 : 8
    x: isVert ? (parent ? Math.max(0, parent.width - width - (edgeInset > 0 ? 0 : 2)) : 0) : 2
    y: isVert ? 2 : (parent ? Math.max(0, parent.height - height - 2) : 0)
    width: isVert ? stripWidth : (parent ? Math.max(0, parent.width - 4) : 100)
    height: isVert ? (parent ? Math.max(0, parent.height - 4) : 100) : stripHeight
    implicitWidth: isVert ? 8 + edgeInset : 0
    implicitHeight: isVert ? 0 : 8
    visible: size < 0.999

    function flash() {
        if (size < 0.999) {
            scrolling = true
            idle.restart()
        }
    }
    Timer {
        id: idle
        interval: 900
        onTriggered: bar.scrolling = false
    }
    onPositionChanged: if (!pressed) flash()
    onActiveChanged: if (active) flash()
    onPressedChanged: flash()

    background: Item {}
    // Thin, as on macOS: a 5px pill that widens to 7px under the pointer,
    // positioned proportionally by bar.size and bar.position along the track.
    contentItem: Item {
        anchors.fill: parent
        Rectangle {
            readonly property real thickness: bar.hovered || bar.pressed ? 7 : 5
            readonly property real travel: Math.max(0.0001, 1.0 - bar.size)
            readonly property real frac: Math.max(0, Math.min(1, bar.position / travel))
            width: bar.isVert ? thickness : Math.max(28, Math.round(bar.size * parent.width))
            height: bar.isVert ? Math.max(28, Math.round(bar.size * parent.height)) : thickness
            x: bar.isVert ? Math.max(0, parent.width - width - bar.edgeInset - 1)
                          : Math.round(frac * Math.max(0, parent.width - width))
            y: bar.isVert ? Math.round(frac * Math.max(0, parent.height - height))
                          : Math.max(0, parent.height - height - 1)
            radius: thickness / 2
            color: bar.palette.text
            opacity: bar.pressed ? 0.72 : (bar.hovered ? 0.62 : 0.48)
            Behavior on width { enabled: bar.isVert; NumberAnimation { duration: 120 } }
            Behavior on height { enabled: !bar.isVert; NumberAnimation { duration: 120 } }
        }
    }
    opacity: shown ? 1 : 0
    // Quick to appear, smooth to fade away.
    Behavior on opacity {
        NumberAnimation {
            duration: bar.shown ? 80 : 320
            easing.type: Easing.OutCubic
        }
    }
}
