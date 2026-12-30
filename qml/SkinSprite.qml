import QtQuick

Image {
    property int sheetX: 0
    property int sheetY: 0
    property rect sourceClipRect: Qt.rect(sheetX, sheetY, width, height)
    smooth: false
}
