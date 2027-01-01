pragma Singleton
import QtQuick
import QtCore

QtObject {
    id: appearance
    property Settings preferences: Settings {
        id: settings
        category: "Appearance"
        property string mode: "dark"
    }
    property alias mode: settings.mode
    readonly property bool dark: mode === "system"
        ? Qt.styleHints.colorScheme === Qt.ColorScheme.Dark : mode !== "light"
    readonly property var colors: dark ? {
        "window": "#000000",
        "windowText": "#f2f3f7",
        "base": "#000000",
        "alternateBase": "#0a0b0f",
        "text": "#f2f3f7",
        "button": "#14161d",
        "buttonText": "#f2f3f7",
        "brightText": "#ffffff",
        "highlight": "#2f7de1",
        "highlightedText": "#ffffff",
        "light": "#23283a",
        "midlight": "#171921",
        "dark": "#000000",
        "mid": "#1e2230",
        "shadow": "#000000",
        "placeholderText": "#636a80",
        "accent": "#4d9fff",
        "toolTipBase": "#14161d",
        "toolTipText": "#f2f3f7",
        "link": "#6db1ff"
    } : {
        "window": "#f1f1f7",
        "windowText": "#161822",
        "base": "#fbfbfe",
        "alternateBase": "#f2f2f8",
        "text": "#161822",
        "button": "#e8e8f1",
        "buttonText": "#161822",
        "brightText": "#ffffff",
        "highlight": "#2a73d9",
        "highlightedText": "#ffffff",
        "light": "#ffffff",
        "midlight": "#f2f2f8",
        "dark": "#b4b8c8",
        "mid": "#d6d8e4",
        "shadow": "#000000",
        "placeholderText": "#8a90a3",
        "accent": "#2f7de1",
        "toolTipBase": "#ffffff",
        "toolTipText": "#161822",
        "link": "#1f66c8"
    }
}
