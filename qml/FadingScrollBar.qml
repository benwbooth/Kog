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
    readonly property real thickness: hovered || pressed ? 7 : 5
    readonly property real stripWidth: (hovered || pressed ? 11 : 8) + edgeInset
    readonly property real stripHeight: hovered || pressed ? 11 : 8
    x: isVert ? (parent ? Math.max(0, parent.width - width - (edgeInset > 0 ? 0 : 2)) : 0) : 2
    y: isVert ? 2 : (parent ? Math.max(0, parent.height - height - 2) : 0)
    width: isVert ? stripWidth : (parent ? Math.max(0, parent.width - 4) : 100)
    height: isVert ? (parent ? Math.max(0, parent.height - 4) : 100) : stripHeight
    implicitWidth: isVert ? 8 + edgeInset : 0
    implicitHeight: isVert ? 0 : 8
    leftPadding: isVert ? Math.max(0, stripWidth - rightPadding - thickness) : 0
    rightPadding: isVert ? edgeInset + 1 : 0
    topPadding: isVert ? 0 : Math.max(0, stripHeight - bottomPadding - thickness)
    bottomPadding: isVert ? 0 : 1
    visible: size < 0.999

    property double lastFlashMs: 0
    function flash() {
        if (size < 0.999) {
            const now = Date.now()
            if (scrolling && (now - lastFlashMs) < 150)
                return
            scrolling = true
            lastFlashMs = now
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
    // Thin, as on macOS: a 5px pill that widens to 7px under the pointer.
    // Direct thumb Rectangle matches Qt Quick ScrollBar.contentItem and
    // BenUI's layout_scrollbar (avoiding size^2 * track nesting).
    contentItem: Rectangle {
        implicitWidth: bar.isVert ? bar.thickness : 28
        implicitHeight: bar.isVert ? 28 : bar.thickness
        radius: bar.thickness / 2
        color: bar.palette.text
        opacity: bar.pressed ? 0.72 : (bar.hovered ? 0.62 : 0.48)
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
