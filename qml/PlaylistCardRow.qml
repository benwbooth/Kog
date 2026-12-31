pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl as ControlsImpl

// A song laid out like a message in a mail list: the album cover on the
// left, then up to four lines of chosen fields: by default the title in
// bold, the artist, a quieter line with the album, format and length, and
// the full path in small text. Takes the same data, selection and drag signals
// as PlaylistRow, so a list can swap one for the other.
Item {
    id: root

    required property var app
    required property int rowIndex
    required property var theme
    required property var searchModel
    property string searchQuery: ""
    property bool selected: false
    property bool hovered: false
    property int revision: app.playlist_revision

    // The playing song: by its place when the list knows it, else by what
    // it is (a playlist tab that is not the one playing, or reopened), so
    // a reopened album page still marks it.
    readonly property bool isCurrentTrack: {
        revision
        if (app.current_index >= 0)
            return Number(app.track_number_at(rowIndex)) === app.current_index + 1
        const playing = String(app.current_file || "")
        return playing.length > 0 && app.playback_state !== "stopped"
            && value("source") === playing
    }
    readonly property bool isPlaying: isCurrentTrack
        && app.playback_state === "playing"
    readonly property bool isActiveTrack: isCurrentTrack
        && app.playback_state !== "stopped"
    readonly property bool isMissing: {
        revision
        return app.track_missing_at(rowIndex)
    }
    readonly property bool darkRows: 0.2126 * theme.base.r + 0.7152 * theme.base.g
        + 0.0722 * theme.base.b < 0.5
    readonly property color mutedText: Qt.rgba(
        theme.base.r + (theme.text.r - theme.base.r) * 0.66,
        theme.base.g + (theme.text.g - theme.base.g) * 0.66,
        theme.base.b + (theme.text.b - theme.base.b) * 0.66, 1)
    readonly property color textColor: selected ? theme.highlightedText
        : (isMissing ? theme.placeholderText : theme.text)
    readonly property color quietColor: selected
        ? Qt.rgba(theme.highlightedText.r, theme.highlightedText.g,
            theme.highlightedText.b, 0.78)
        : mutedText

    function value(column) {
        revision
        return String(app.track_value_at(rowIndex, column))
    }
    readonly property string trackPath: value("path")
    // The fields to show, as a flat list; the row places each by its role:
    // the title (always) in bold, then the artist (falling back to the
    // album artist, and the album artist beside it when it is shown and
    // differs), then a quiet line of album, year, track number, genre,
    // format, length and play count, then the path (or the filename) in
    // small text. A line with nothing to show is left out, and every line
    // wraps rather than cutting its text off.
    property var lines: ["title", "artist", "album", "format", "length", "path"]
    function shows(field) {
        return field === "title" || (Array.isArray(lines) && lines.indexOf(field) >= 0)
    }
    readonly property string formatText: {
        const codec = value("codec")
        if (codec.length > 0)
            return codec
        const name = trackPath.slice(trackPath.lastIndexOf("/") + 1)
        const dot = name.lastIndexOf(".")
        return dot > 0 ? name.slice(dot + 1).toUpperCase() : ""
    }
    readonly property var lineTexts: {
        revision
        const artist = value("artist")
        const albumArtist = value("albumartist")
        const people = []
        if (shows("artist"))
            people.push(artist.length > 0 ? artist : albumArtist)
        if (shows("albumartist") && albumArtist.length > 0 && people.indexOf(albumArtist) < 0)
            people.push(albumArtist)
        const track = value("track")
        const details = [
            shows("album") ? value("album") : "",
            shows("date") ? value("date") : "",
            shows("track") && track.length > 0 ? "#" + track : "",
            shows("genre") ? value("genre") : "",
            shows("format") ? formatText : "",
            shows("length") ? value("length") : "",
            shows("playcount") ? value("playcount") : ""
        ]
        // The path holds the filename: it shows alone when both are on.
        const file = shows("path") ? trackPath : (shows("filename") ? value("filename") : "")
        return [
            value("title"),
            people.filter(part => part.length > 0).join("  ·  "),
            details.filter(part => part.length > 0).join("  ·  "),
            file
        ]
    }
    readonly property bool starred: value("star").length > 0

    signal pressed(int rowIndex, int modifiers, int button)
    signal activated(int rowIndex)
    signal openVisualizer()
    signal dragStarted(int rowIndex)
    signal dragMoved(real viewX, real viewY)
    signal dragFinished(real viewX, real viewY)
    signal dragCanceled()

    // As tall as the wrapped lines, and no shorter than the cover with the
    // playing strip under it.
    implicitHeight: Math.max(76, Math.ceil(copy.implicitHeight) + 14)
    height: implicitHeight

    ListView.onPooled: {
        root.hovered = false
        pointer.manualDragging = false
        pointer.suppressNextClick = false
        pointer.hoverX = -1
        pointer.hoverY = -1
        coverWanted = false
        coverSettle.stop()
    }
    ListView.onReused: {
        coverWanted = false
        coverKnown = false
        resolvedCoverUrl = ""
        resolvedCoverPath = ""
        refreshCover(false)
        if (trackPath.length > 0 && !coverKnown)
            coverSettle.restart()
        else
            coverSettle.stop()
    }

    Rectangle {
        anchors.fill: parent
        anchors.leftMargin: 6
        anchors.rightMargin: 6
        anchors.topMargin: 2
        anchors.bottomMargin: 2
        radius: 6
        color: root.selected
            ? root.theme.highlight
            : (root.hovered
                ? root.theme.button
                : (root.rowIndex % 2 ? root.theme.alternateBase : "transparent"))
    }

    // The format icon until the cover has loaded, and for songs without
    // one. A row asks for its cover only once it has stayed on screen a
    // moment, so a fast scroll passes rows by; the lookup runs off the UI
    // thread and the answer arrives through desktop_art_revision.
    readonly property string formatIcon: {
        if (trackPath.length === 0)
            return "kog-format-audio"
        const name = String(searchModel.icon_name(trackPath))
        return name.startsWith("kog-format-") ? name : "kog-format-audio"
    }
    property bool coverWanted: false
    property string resolvedCoverPath: ""
    property string resolvedCoverUrl: ""
    property bool coverKnown: false

    function refreshCover(allowLookup) {
        const path = trackPath
        if (path.length === 0) {
            resolvedCoverPath = ""
            resolvedCoverUrl = ""
            coverKnown = true
            return
        }
        const known = app.track_known_image_at ? String(app.track_known_image_at(rowIndex, false)) : "?"
        if (known !== "?") {
            resolvedCoverPath = path
            resolvedCoverUrl = known
            coverKnown = true
            return
        }
        if (allowLookup) {
            const url = String(app.track_cover_at(rowIndex))
            if (url.length > 0) {
                resolvedCoverPath = path
                resolvedCoverUrl = url
                coverKnown = true
                return
            }
        }
        resolvedCoverPath = path
        resolvedCoverUrl = ""
        coverKnown = false
    }

    onTrackPathChanged: {
        coverWanted = false
        coverKnown = false
        resolvedCoverUrl = ""
        resolvedCoverPath = ""
        refreshCover(false)
        if (trackPath.length > 0 && !coverKnown)
            coverSettle.restart()
        else
            coverSettle.stop()
    }
    onRevisionChanged: {
        if (trackPath.length > 0) {
            coverKnown = false
            refreshCover(coverWanted)
            if (!coverKnown && !coverWanted)
                coverSettle.restart()
        }
    }
    Component.onCompleted: {
        refreshCover(false)
        if (trackPath.length > 0 && !coverKnown)
            coverSettle.restart()
    }
    Timer {
        id: coverSettle
        interval: 150
        onTriggered: {
            root.coverWanted = true
            if (!root.coverKnown || root.resolvedCoverPath !== root.trackPath)
                root.refreshCover(true)
        }
    }
    Connections {
        target: root.app
        enabled: !root.coverKnown && root.trackPath.length > 0
        function onDesktop_art_revisionChanged() {
            if (root.resolvedCoverPath === root.trackPath && root.coverKnown && root.resolvedCoverUrl.length > 0)
                return
            root.refreshCover(root.coverWanted)
        }
    }
    // A cover already known shows on the row's first frame, with no wait;
    // only unknown ones wait to be looked up. An album's page hands its
    // rows the album's cover to show meanwhile.
    property string fallbackCover: ""
    readonly property string coverUrl: resolvedCoverPath === trackPath && resolvedCoverUrl.length > 0
        ? resolvedCoverUrl : fallbackCover

    Item {
        id: art
        x: 14
        // Raised to leave the playing strip room below it.
        anchors.verticalCenter: parent.verticalCenter
        anchors.verticalCenterOffset: -10
        width: 42
        height: 42

        Rectangle {
            anchors.fill: parent
            radius: 6
            visible: !cover.visible
            color: root.selected
                ? Qt.rgba(root.theme.highlightedText.r, root.theme.highlightedText.g,
                    root.theme.highlightedText.b, 0.14)
                : Qt.rgba(root.theme.text.r, root.theme.text.g, root.theme.text.b,
                    root.darkRows ? 0.07 : 0.06)

            Image {
                anchors.centerIn: parent
                width: 22
                height: 22
                source: Qt.resolvedUrl("icons/" + root.formatIcon
                    + (root.selected || root.darkRows ? "-light" : "") + ".svg")
                sourceSize.width: 44
                sourceSize.height: 44
                fillMode: Image.PreserveAspectFit
                opacity: 0.8
            }
        }
        // The small cover already has its corners rounded.
        Image {
            id: cover
            anchors.fill: parent
            source: root.coverUrl
            sourceSize.width: 84
            sourceSize.height: 84
            visible: status === Image.Ready
            asynchronous: true
            cache: true
            smooth: true
            mipmap: true
            fillMode: Image.PreserveAspectFit
        }
    }

    // Under the cover, the playing song's icon and meter side by side. Its
    // room is kept on every row, so nothing moves when a song starts or
    // stops; clicking the meter opens the visualizer.
    Item {
        id: playingMark
        anchors.horizontalCenter: art.horizontalCenter
        anchors.top: art.bottom
        anchors.topMargin: 3
        width: 36
        height: 16
        visible: root.isActiveTrack

        ControlsImpl.IconImage {
            anchors.left: parent.left
            anchors.verticalCenter: parent.verticalCenter
            width: 10
            height: 10
            sourceSize.width: 10
            sourceSize.height: 10
            name: root.isPlaying ? "media-playback-start" : "media-playback-pause"
            color: root.selected ? root.theme.highlightedText : root.theme.accent
        }
        Loader {
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            width: 22
            height: 16
            active: root.isPlaying
            sourceComponent: WaveformMeter {
                app: root.app
                highlighted: root.selected
                highlightColor: root.theme.highlightedText
                dark: root.darkRows
            }
        }
    }

    Item {
        id: trailing
        anchors.right: parent.right
        anchors.rightMargin: 14
        anchors.verticalCenter: parent.verticalCenter
        width: 22
        height: 24

        Image {
            id: star
            anchors.right: parent.right
            anchors.verticalCenter: parent.verticalCenter
            width: 16
            height: 16
            source: Qt.resolvedUrl(root.starred
                ? "icons/star-filled.svg" : "icons/star-outline.svg")
            // Empty stars wait out of sight until the row is pointed at.
            opacity: root.starred ? 1 : (pointer.overStar ? 0.9 : (root.hovered ? 0.45 : 0))
            fillMode: Image.PreserveAspectFit
            mipmap: true
            Accessible.name: root.starred ? qsTr("Unstar") : qsTr("Star")
            Accessible.role: Accessible.Button
        }
    }

    Column {
        id: copy
        anchors.left: art.right
        anchors.leftMargin: 12
        anchors.right: trailing.left
        anchors.rightMargin: 10
        anchors.verticalCenter: parent.verticalCenter
        spacing: 1

        SearchHighlightLabel {
            id: titleLabel
            visible: root.lineTexts[0].length > 0
            width: copy.width
            sourceText: root.lineTexts[0]
            wrap: true
            query: root.searchQuery
            searchModel: root.searchModel
            wholeQuery: true
            font.pixelSize: 13
            font.bold: true
            // The playing song's title takes the accent, as in Earshot.
            color: root.isActiveTrack && !root.selected ? root.theme.accent : root.textColor
        }
        SearchHighlightLabel {
            id: artistLabel
            visible: root.lineTexts[1].length > 0
            width: copy.width
            sourceText: root.lineTexts[1]
            wrap: true
            query: root.searchQuery
            searchModel: root.searchModel
            wholeQuery: true
            font.pixelSize: 12
            color: root.textColor
        }
        SearchHighlightLabel {
            id: detailLabel
            visible: root.lineTexts[2].length > 0
            width: copy.width
            sourceText: root.lineTexts[2]
            wrap: true
            query: root.searchQuery
            searchModel: root.searchModel
            wholeQuery: true
            font.pixelSize: 11
            color: root.quietColor
        }
        // The path (or the filename), small and quiet.
        SearchHighlightLabel {
            id: pathLabel
            visible: root.lineTexts[3].length > 0
            width: copy.width
            sourceText: root.lineTexts[3]
            wrap: true
            query: root.searchQuery
            searchModel: root.searchModel
            wholeQuery: true
            font.pixelSize: 10
            color: root.quietColor
            opacity: root.selected ? 1 : 0.85
        }
    }

    // Shared TextMetrics hoisted onto the parent view so rows don't each own one.
    property var albumMetrics: null

    // The full text of a line, only when the line cuts it off (lines wrap,
    // so only while a search highlight is laid out).
    function lineTip(x, y) {
        if (x < 0)
            return ""
        for (const line of [titleLabel, artistLabel, detailLabel, pathLabel]) {
            if (!line.visible)
                continue
            const point = line.mapFromItem(root, x, y)
            if (point.x >= 0 && point.x < line.width && point.y >= 0
                    && point.y < line.height)
                return line.elided ? line.sourceText : ""
        }
        return ""
    }
    readonly property string hoverTip: {
        revision
        return lineTip(pointer.hoverX, pointer.hoverY)
    }

    MouseArea {
        id: pointer
        property real pressX: 0
        property real pressY: 0
        property bool manualDragging: false
        property bool suppressNextClick: false
        property real hoverX: -1
        property real hoverY: -1
        // The album's name at the start of the details line opens the album
        // (every song of it in the library).
        function albumHit(x, y) {
            const album = root.shows("album") ? root.value("album") : ""
            const m = root.albumMetrics
            if (album.length === 0 || !m || !detailLabel.visible || !ApplicationWindow.window
                    || !ApplicationWindow.window.openLibraryAlbum)
                return false
            const point = detailLabel.mapFromItem(root, x, y)
            if (point.x < 0 || point.y < 0 || point.x >= detailLabel.width || point.y >= detailLabel.height)
                return false
            // The album leads the line: within its width on the first line,
            // or the whole first line when it wraps.
            m.text = album
            const lineHeight = m.height
            if (m.advanceWidth >= detailLabel.width)
                return point.y < lineHeight * Math.ceil(m.advanceWidth / detailLabel.width)
            return point.y < lineHeight && point.x < m.advanceWidth
        }
        readonly property bool overAlbum: hoverX >= 0 && albumHit(hoverX, hoverY)
        readonly property bool overStar: hoverX >= 0
            && hoverX >= trailing.x + star.x - 6
            && hoverX <= trailing.x + star.x + star.width + 6

        function starHit(x) {
            return x >= trailing.x + star.x - 6
                && x <= trailing.x + star.x + star.width + 6
        }
        // The playing song's mark before its title opens the visualizer.
        function meterHit(x, y) {
            if (!root.isPlaying)
                return false
            const point = playingMark.mapFromItem(root, x, y)
            return point.x >= -4 && point.x < playingMark.width + 4
                && point.y >= -4 && point.y < playingMark.height + 4
        }

        anchors.fill: parent
        acceptedButtons: Qt.LeftButton | Qt.RightButton
        hoverEnabled: true
        preventStealing: true
        scrollGestureEnabled: false
        cursorShape: overStar || overAlbum ? Qt.PointingHandCursor : Qt.ArrowCursor
        onEntered: root.hovered = true
        onExited: {
            root.hovered = false
            hoverX = -1
            hoverY = -1
        }
        onPressed: mouse => {
            pressX = mouse.x
            pressY = mouse.y
            manualDragging = false
            suppressNextClick = false
        }
        onPositionChanged: mouse => {
            hoverX = mouse.x
            hoverY = mouse.y
            if ((mouse.buttons & Qt.LeftButton) === 0)
                return
            if (!manualDragging
                    && (Math.abs(mouse.x - pressX)
                        >= Application.styleHints.startDragDistance
                        || Math.abs(mouse.y - pressY)
                        >= Application.styleHints.startDragDistance)) {
                manualDragging = true
                root.dragStarted(root.rowIndex)
            }
            if (!manualDragging)
                return
            const point = root.mapToItem(root.ListView.view, mouse.x, mouse.y)
            root.dragMoved(point.x, point.y)
        }
        onClicked: mouse => {
            if (suppressNextClick) {
                suppressNextClick = false
                return
            }
            if (mouse.button === Qt.LeftButton && meterHit(mouse.x, mouse.y)) {
                root.openVisualizer()
                return
            }
            if (mouse.button === Qt.LeftButton && starHit(mouse.x)) {
                root.app.toggle_stars(String(root.rowIndex))
                return
            }
            if (mouse.button === Qt.LeftButton && mouse.modifiers === Qt.NoModifier
                    && albumHit(mouse.x, mouse.y)) {
                ApplicationWindow.window.openLibraryAlbum(root.value("album"), root.value("albumartist"))
                return
            }
            root.pressed(root.rowIndex, mouse.modifiers, mouse.button)
        }
        onDoubleClicked: mouse => {
            if (meterHit(mouse.x, mouse.y)) {
                root.openVisualizer()
                return
            }
            if (starHit(mouse.x))
                return
            root.activated(root.rowIndex)
        }
        onReleased: mouse => {
            if (manualDragging) {
                const point = root.mapToItem(root.ListView.view, mouse.x, mouse.y)
                root.dragFinished(point.x, point.y)
                suppressNextClick = true
                mouse.accepted = true
            }
            manualDragging = false
        }
        onCanceled: {
            manualDragging = false
            suppressNextClick = false
            root.dragCanceled()
        }
    }

    ToolTip {
        id: lineToolTip
        x: Math.round(Math.max(0, Math.min(pointer.hoverX - width / 2, root.width - width)))
        y: Math.round(pointer.hoverY - height - 10)
        delay: 650
        visible: root.hovered && !pointer.manualDragging && root.hoverTip.length > 0
        text: root.hoverTip
    }
}
