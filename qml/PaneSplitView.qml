import QtQuick
import QtQuick.Controls

SplitView {
    id: root
    // The interactive drag handle and 1px/2px accent divider are rendered as
    // dedicated overlay items in Main.qml so dragging works reliably without
    // a thick gutter stealing adjacent scrollbar presses.
    handle: Item {
        objectName: "paneDivider"
        implicitWidth: 0
        implicitHeight: 0
        visible: false
    }
}
