import QtQuick

// Kog's colours for a window's controls: the application palette, which is
// Earshot's light or dark palette (native/kog_desktop_integration.cpp) or the
// desktop's with KOG_COLORS=system. The Basic style colours its controls
// from its own palette, not the application's, and windows don't inherit a
// palette from the window that opened them, so every window sets
//     palette: KogPalette {}
// and may override single roles inside the braces.
Palette {
    readonly property SystemPalette sys: SystemPalette { colorGroup: SystemPalette.Active }
    readonly property SystemPalette disabledColors: SystemPalette { colorGroup: SystemPalette.Disabled }

    window: KogAppearance.mode === "system" ? sys.window : KogAppearance.colors.window
    windowText: KogAppearance.mode === "system" ? sys.windowText : KogAppearance.colors.windowText
    base: KogAppearance.mode === "system" ? sys.base : KogAppearance.colors.base
    alternateBase: KogAppearance.mode === "system" ? sys.alternateBase : KogAppearance.colors.alternateBase
    text: KogAppearance.mode === "system" ? sys.text : KogAppearance.colors.text
    button: KogAppearance.mode === "system" ? sys.button : KogAppearance.colors.button
    buttonText: KogAppearance.mode === "system" ? sys.buttonText : KogAppearance.colors.buttonText
    brightText: "#ffffff"
    light: KogAppearance.mode === "system" ? sys.light : KogAppearance.colors.light
    midlight: KogAppearance.mode === "system" ? sys.midlight : KogAppearance.colors.midlight
    mid: KogAppearance.mode === "system" ? sys.mid : KogAppearance.colors.mid
    dark: KogAppearance.mode === "system" ? sys.dark : KogAppearance.colors.dark
    shadow: KogAppearance.mode === "system" ? sys.shadow : KogAppearance.colors.shadow
    highlight: KogAppearance.mode === "system" ? sys.highlight : KogAppearance.colors.highlight
    highlightedText: KogAppearance.mode === "system" ? sys.highlightedText : KogAppearance.colors.highlightedText
    accent: KogAppearance.mode === "system" ? sys.accent : KogAppearance.colors.accent
    link: KogAppearance.mode === "system" ? sys.accent : KogAppearance.colors.accent
    toolTipBase: KogAppearance.mode === "system" ? sys.button : KogAppearance.colors.button
    toolTipText: KogAppearance.mode === "system" ? sys.text : KogAppearance.colors.text
    placeholderText: KogAppearance.mode === "system" ? sys.placeholderText : KogAppearance.colors.placeholderText

    disabled.windowText: (KogAppearance.mode === "system" ? disabledColors.windowText : (KogAppearance.dark ? "#636a80" : "#8a90a3"))
    disabled.text: (KogAppearance.mode === "system" ? disabledColors.text : (KogAppearance.dark ? "#636a80" : "#8a90a3"))
    disabled.buttonText: (KogAppearance.mode === "system" ? disabledColors.buttonText : (KogAppearance.dark ? "#636a80" : "#8a90a3"))
    disabled.highlight: (KogAppearance.mode === "system" ? disabledColors.highlight : (KogAppearance.dark ? "#1e2230" : "#d6d8e4"))
}
