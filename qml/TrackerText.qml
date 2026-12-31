import QtQuick

// Tracker text in a fixed-width monospace font, drawn at its native size with
// no smoothing so every glyph stays sharp and aligns cleanly to trackerChar.
Text {
    font.family: "monospace"
    font.pixelSize: 12
    font.hintingPreference: Font.PreferNoHinting
    renderType: Text.NativeRendering
    antialiasing: false
    textFormat: Text.PlainText
    elide: Text.ElideRight
    clip: true
    verticalAlignment: Text.AlignVCenter
    color: "#d7e6ed"
}
