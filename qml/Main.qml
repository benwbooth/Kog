pragma ComponentBehavior: Bound

import QtQuick
import QtQuick.Controls
import QtQuick.Controls.impl as ControlsImpl
import QtQuick.Layouts
import QtQuick.Templates as T
import QtQml.Models
import QtCore as QtCore
import Qt.labs.platform as Platform

import org.kog.player 1.0
import org.kog.native 1.0
import GlobalMenu

ApplicationWindow {
    palette: KogPalette {}
    id: root
    // Kog's own Breeze icons, Breeze Dark when the look is dark
    // (src/icon_theme.rs). Declared first so the theme is set before any
    // icon loads.
    IconTheme { dark: root.baseLuminance < 0.5 }

    width: 1120
    height: 540
    minimumWidth: 800
    minimumHeight: 380
    objectName: "kogMainWindow"
    visible: false // Native window-state restoration shows it after restoring geometry.
    property bool restoreMaximized: false
    // Started with --background (window_state leaves it hidden): shown after
    // all if there's no tray icon to open it from.
    property bool startedHidden: false
    Timer {
        interval: 3000
        running: root.startedHidden
        onTriggered: if (!root.visible && !(appController.show_tray_icon && trayIcon.available)) root.showFromTray()
    }
    flags: Qt.Window | Qt.FramelessWindowHint
    title: playbackTitle.windowTitle

    PlaybackTitle {
        id: playbackTitle
        playbackState: appController.playback_state
        trackTitle: appController.now_title
    }
    color: palette.window

    property alias sidebarVisible: mainWindowSettings.sidebarVisible
    property alias sidebarWidth: mainWindowSettings.sidebarWidth
    property alias treeSectionExpanded: mainWindowSettings.treeSectionExpanded
    property alias playlistsSectionExpanded: mainWindowSettings.playlistsSectionExpanded
    property alias playlistsHeight: mainWindowSettings.playlistsHeight
    MainWindowSettings { id: mainWindowSettings; app: appController }
    property bool sidebarAnimReady: false
    property bool sidebarDragging: false
    property real sidebarDragWidth: 0
    readonly property int effectiveSidebarWidth: {
        const raw = sidebarDragWidth > 0 ? sidebarDragWidth : sidebarWidth
        const maxW = Math.max(170, Math.min(520, Math.round(root.width * 0.48)))
        return Math.max(170, Math.min(maxW, Math.round(raw > 0 ? raw : 285)))
    }
    property real sidebarReveal: root.sidebarVisible ? 1.0 : 0.0
    Behavior on sidebarReveal {
        enabled: root.sidebarAnimReady && !root.sidebarDragging
        NumberAnimation { duration: 200; easing.type: Easing.OutCubic }
    }
    function toggleSidebar() {
        root.sidebarAnimReady = true
        root.sidebarVisible = !root.sidebarVisible
    }
    property string playlistHighlightQuery: ""
    // How songs show: "list" (the column table), "rows" (two-line rows with
    // album art, like a mail list) or "grid" (cover tiles). Kept per window.
    readonly property string playlistViewMode: mainWindowSettings.playlistViewMode
    function setPlaylistViewMode(mode) {
        mainWindowSettings.playlistViewMode = mode
    }
    // Opens an album's page with every song of it in the library (see
    // LibraryAlbumPage), from wherever a song shows its album.
    function openLibraryAlbum(album, albumArtist) {
        libraryAlbumPage.open(album, albumArtist)
    }
    // The cover grid and cover flow both show album tiles.
    readonly property bool playlistTileMode: playlistViewMode === "grid" || playlistViewMode === "flow"
    // Rows view rows are as tall as their wrapped text; this is only an
    // estimate where no row is laid out to measure.
    readonly property real playlistRowHeight: playlistViewMode === "rows" ? 76 : 24
    // The fields the rows view shows, as a flat list; each row lays them out
    // by role. Lines saved per line by an earlier picker become the fields
    // they named.
    readonly property var defaultPlaylistRowLines: ["title", "artist", "album", "format", "length", "path"]
    readonly property var playlistRowLines: {
        try {
            const saved = JSON.parse(mainWindowSettings.playlistRowLines)
            if (Array.isArray(saved)) {
                const fields = []
                for (const item of saved) {
                    for (const field of Array.isArray(item) ? item : [item]) {
                        if (typeof field === "string" && fields.indexOf(field) < 0)
                            fields.push(field)
                    }
                }
                if (fields.indexOf("title") < 0)
                    fields.unshift("title")
                return fields
            }
        } catch (_) {}
        return defaultPlaylistRowLines
    }
    function setPlaylistRowLines(fields) {
        mainWindowSettings.playlistRowLines = JSON.stringify(fields) === JSON.stringify(defaultPlaylistRowLines)
            ? "" : JSON.stringify(fields)
    }
    // A track can outlive the pane: clearing the playlist detaches what is
    // playing, so transport that acts on the loaded track must not be gated
    // on the list being populated.
    readonly property bool hasLoadedTrack: appController.playback_state !== "stopped"
    readonly property bool transportReady:
        appController.playlist_count > 0 || appController.radio_active || hasLoadedTrack
    readonly property int activeSourceIndex: appController.current_index
    // Keep the playing song in view as playback moves on (shuffle, radio).
    onActiveSourceIndexChanged: Qt.callLater(root.revealPlayingTrack)
    readonly property int playlistRowCount: appController.playlist_count
    onPlaylistRowCountChanged: {
        if (appController.radio_active)
            Qt.callLater(root.revealPlayingRadioTrack)
    }
    property int selectedRow: -1
    property int selectionAnchor: -1
    property var selectedRows: []
    readonly property var selectedRowSet: {
        const map = ({})
        const rows = selectedRows || []
        for (let i = 0; i < rows.length; ++i)
            map[rows[i]] = true
        return map
    }
    // Re-read only when the workspace itself changed: the JSON carries every
    // open tab's entries, so re-parsing it on each queue update stalls frames.
    readonly property var playlistWorkspace: {
        appController.workspace_revision
        const selCount = root.selectedRows ? root.selectedRows.length : 0
        try {
            const raw = appController.workspace_json_for_selection(selCount)
            if (typeof raw === "string" && raw.length > 0)
                return JSON.parse(raw)
        } catch (_) {}
        return { active: "queue", tabs: [], entries: [], selected: [] }
    }
    // Songs the transport controls can act on: the play queue's, or the
    // playlist tab's when it is playing (its songs stay out of the queue).
    readonly property int playableCount: Math.max(appController.playlist_count,
        playlistWorkspace.entry_count !== undefined ? playlistWorkspace.entry_count : (playlistWorkspace.entries || []).length,
        appController.playback_state !== "stopped" ? 1 : 0)
    property string previousWorkspaceTab: ""
    // The open tabs' keys, changed in place so each tab's editor survives.
    property string editorTabsSignature: ""
    property ListModel editorTabs: ListModel { Component.onCompleted: Qt.callLater(root.syncEditorTabs) }
    onPlaylistWorkspaceChanged: Qt.callLater(syncEditorTabs)
    function syncEditorTabs() {
        const keys = (playlistWorkspace.tabs || []).map(tab => tab.key).filter(key => key !== "home")
        const sig = keys.join("\n")
        if (sig === editorTabsSignature && editorTabs.count === keys.length)
            return
        editorTabsSignature = sig
        for (let i = editorTabs.count - 1; i >= 0; --i)
            if (keys.indexOf(editorTabs.get(i).key) < 0) editorTabs.remove(i)
        for (const key of keys) {
            let found = false
            for (let i = 0; i < editorTabs.count && !found; ++i)
                found = editorTabs.get(i).key === key
            if (!found) editorTabs.append({ key: key })
        }
    }
    readonly property string workspaceTabKey: playlistWorkspace.active
    onWorkspaceTabKeyChanged: {
        if (previousWorkspaceTab.length > 0 && workspaceTabKey === "queue")
            appController.filter_playlist(root.playlistHighlightQuery)
        previousWorkspaceTab = workspaceTabKey
    }
    property int playlistDropTarget: -1
    property var selectedPlaylistIds: []
    property int playlistSelectionAnchor: -1
    property int renamingPlaylistId: -2
    property int playlistInsertIndex: -1
    property int playlistMenuPid: -1
    property string playlistAppendTarget: ""
    readonly property var activePlaylistTab: (playlistWorkspace.tabs || []).find(tab => tab.key === playlistWorkspace.active) || ({name: qsTr("Play Queue")})
    readonly property bool canAppendToActiveTab: canAppendToTab(playlistWorkspace.active)
    readonly property string appendPlaylistLabel: qsTr("Append to “%1”").arg(activePlaylistTab.name)
    property int playlistRenamePid: -1
    property real volumeBeforeMute: 0.75
    property int mprisRaiseSerialSeen: 0
    property int notificationSerialSeen: 0
    property bool applicationQuitRequested: false
    property var treeSelectedPaths: []
    property int treeSelectionAnchorRow: -1
    property var pendingTreeExpanded: []
    property int treeExpandRestoreAttempts: 0
    property string pendingShowPath: ""
    property int showSelectAttempts: 0
    property string treeContextPath: ""
    readonly property string selectedQueueState: {
        appController.playlist_revision
        return selectedRows.length > 0
            ? appController.queue_selection_state(selectedRows.join(","))
            : "none"
    }
    readonly property string selectedStopAfterState: {
        appController.playlist_revision
        return selectedRows.length > 0
            ? appController.stop_after_selection_state(selectedRows.join(","))
            : "none"
    }
    readonly property bool compactToolbar: width < 980
    // Which build is running: the stamped revision plus, when it is known,
    // when the binary was linked. Shown small in the toolbar and in About.
    readonly property string buildRevision: appController.build_revision()
    readonly property string buildStamp: {
        const when = appController.build_timestamp()
        const time = when > 0
            ? Qt.formatDateTime(new Date(when), "yyyy-MM-dd HH:mm")
            : ""
        return [buildRevision, time].filter(part => part.length > 0).join(" · ")
    }
    readonly property bool useMacWindowControls: Qt.platform.os === "osx"
    readonly property bool playerShowing: (root.visible
        && root.visibility !== Window.Hidden
        && root.visibility !== Window.Minimized)
        || (miniPlayer.visible
            && miniPlayer.visibility !== Window.Hidden
            && miniPlayer.visibility !== Window.Minimized)
        || (classicPlayer.visible && classicPlayer.visibility !== Window.Minimized)
        || (!!modernLoader.item && modernLoader.item.visible && modernLoader.item.visibility !== Window.Minimized)
    readonly property real baseLuminance: 0.2126 * palette.base.r
        + 0.7152 * palette.base.g
        + 0.0722 * palette.base.b
    // Earshot's muted text: two thirds of the way from the background to the
    // text colour, for secondary lines and numbers.
    readonly property color mutedText: Qt.rgba(
        palette.base.r + (palette.text.r - palette.base.r) * 0.66,
        palette.base.g + (palette.text.g - palette.base.g) * 0.66,
        palette.base.b + (palette.text.b - palette.base.b) * 0.66, 1)
    // The colours handed to the playlist rows, header, tabs and sidebar rows,
    // as a fresh object whenever the palette changes. They hold it in a `var`
    // property, which does not see the palette's own colours change, so a
    // switch between light and dark left them drawing in the old colours.
    readonly property var themePalette: ({
        window: palette.window, windowText: palette.windowText,
        base: palette.base, alternateBase: palette.alternateBase,
        text: palette.text, button: palette.button, buttonText: palette.buttonText,
        highlight: palette.highlight, highlightedText: palette.highlightedText,
        placeholderText: palette.placeholderText, accent: palette.accent,
        mid: palette.mid, midlight: palette.midlight, light: palette.light,
        dark: palette.dark, shadow: palette.shadow, link: palette.link,
        brightText: palette.brightText,
        toolTipBase: palette.toolTipBase, toolTipText: palette.toolTipText
    })
    // Earshot's text-field fill: a little lighter than the striped rows in
    // dark mode, the plain base colour in light mode.
    readonly property color fieldColor: baseLuminance < 0.5 ? "#0e1016" : palette.base
    // The music folder with the home folder shortened to ~, as shells show it.
    function homeRelative(path) {
        const home = String(QtCore.StandardPaths.writableLocation(QtCore.StandardPaths.HomeLocation))
            .replace(/^file:\/\//, "")
        if (home.length > 1 && (path === home || path.startsWith(home + "/")))
            return "~" + path.slice(home.length)
        return path
    }
    readonly property color toolbarSurface: baseLuminance < 0.5
        ? Qt.lighter(palette.base, 1.35)
        : palette.window

    onClosing: close => {
        if (!applicationQuitRequested && appController.show_tray_icon
                && appController.close_to_tray && trayIcon.available) {
            close.accepted = false
            root.hide()
            return
        }
        applicationQuitRequested = true
        try {
            appController.flush_session_sync(root.collectTreeExpanded())
        } catch (error) {
        }
        appController.shutdown_synth_helpers()
        Qt.callLater(Qt.quit)
    }
    onVisibilityChanged: function(visibility) {
        if (visibility === Window.Minimized && appController.show_tray_icon
                && appController.minimize_to_tray && trayIcon.available) {
            Qt.callLater(function() {
                if (root.visibility === Window.Minimized)
                    root.hide()
            })
        }
    }
    component WindowButton: AbstractButton {
        id: windowControl
        required property color buttonColor
        property string symbol: ""

        implicitWidth: 14
        implicitHeight: 14
        Accessible.name: ToolTip.text
        ToolTip.visible: hovered
        ToolTip.delay: 700

        contentItem: Label {
            text: windowControl.symbol
            visible: windowControl.hovered
            horizontalAlignment: Text.AlignHCenter
            verticalAlignment: Text.AlignVCenter
            color: "#401b14"
            font.pixelSize: 9
            font.bold: true
        }
        background: Rectangle {
            radius: width / 2
            color: windowControl.enabled ? windowControl.buttonColor : root.palette.mid
            border.width: 1
            border.color: Qt.darker(color, 1.18)
            opacity: windowControl.pressed ? 0.72 : 1
        }
    }

    // Drag to move (a maximized window is restored first), double-click to
    // maximize, right-click for the window menu: the shared ChromeTitleArea
    // (hearth/shared/app-menus), as every app.
    component TitleDragArea: ChromeTitleArea { window: root }

    component DesktopWindowButton: ToolButton {
        id: desktopWindowControl

        required property string themedIconName
        required property string description

        Layout.preferredWidth: 32
        Layout.preferredHeight: 34
        icon.name: themedIconName
        readonly property bool closeButton: themedIconName === "window-close"
        readonly property bool closeLit: closeButton && (hovered || down)
        icon.color: closeLit ? "#ffffff" : root.palette.text
        icon.width: 16
        icon.height: 16
        display: AbstractButton.IconOnly
        hoverEnabled: true
        palette.window: root.toolbarSurface
        palette.button: root.toolbarSurface
        palette.windowText: root.palette.text
        palette.buttonText: root.palette.text
        // A circle lit under the pointer and when pressed, red for Close;
        // Basic's own background stays flat on hover.
        background: Item {
            Rectangle {
                readonly property real side: 26
                x: Math.round((parent.width - side) / 2)
                y: Math.round((parent.height - side) / 2)
                width: side
                height: side
                radius: side / 2
                color: desktopWindowControl.closeButton
                    ? (desktopWindowControl.down ? "#c42b1c"
                        : (desktopWindowControl.hovered ? "#e81123" : "transparent"))
                    : Qt.rgba(root.palette.text.r, root.palette.text.g, root.palette.text.b,
                        desktopWindowControl.down ? 0.18 : (desktopWindowControl.hovered ? 0.10 : 0))
                Behavior on color { ColorAnimation { duration: 120 } }
            }
        }
        Accessible.name: description
        ToolTip.visible: hovered
        ToolTip.delay: 700
        ToolTip.text: description
    }

    component ToolbarButton: CogButton {
        iconBackground: root.toolbarSurface
        forceLightIcon: root.baseLuminance < 0.5
        palette.window: root.toolbarSurface
        palette.button: root.toolbarSurface
        palette.windowText: root.palette.text
        palette.buttonText: root.palette.text
    }

    // Earshot's slider: a thin rounded track, filled with the accent up to a
    // white knob that grows a little under the pointer.
    // Text too long for its space scrolls: it rests, glides to its end,
    // rests, and glides back.
    component MarqueeLabel: Item {
        id: marquee
        property alias text: marqueeText.text
        property alias font: marqueeText.font
        property alias color: marqueeText.color
        property color fadeColor: root.toolbarSurface
        implicitHeight: marqueeText.implicitHeight
        clip: true
        readonly property real overflow: Math.max(0, marqueeText.implicitWidth - width)
        readonly property bool overflowing: overflow > 0.5

        onOverflowingChanged: {
            if (!overflowing) marqueeText.x = 0
        }
        onWidthChanged: {
            if (!overflowing) marqueeText.x = 0
            else if (marqueeText.x < -overflow) marqueeText.x = -overflow
        }

        Label {
            id: marqueeText
            anchors.verticalCenter: parent.verticalCenter
            wrapMode: Text.NoWrap
            elide: Text.ElideNone
            textFormat: Text.PlainText
            maximumLineCount: 1
            onTextChanged: {
                x = 0
                if (glide.running) glide.restart()
            }
        }

        SequentialAnimation {
            id: glide
            running: marquee.overflowing && marquee.visible
            loops: Animation.Infinite
            onRunningChanged: if (!running) marqueeText.x = 0
            PauseAnimation { duration: 1800 }
            NumberAnimation {
                target: marqueeText
                property: "x"
                to: -marquee.overflow
                duration: Math.max(1500, marquee.overflow * 30)
                easing.type: Easing.InOutSine
            }
            PauseAnimation { duration: 1800 }
            NumberAnimation {
                target: marqueeText
                property: "x"
                to: 0
                duration: Math.max(700, marquee.overflow * 12)
                easing.type: Easing.InOutSine
            }
        }

        Rectangle {
            z: 1
            anchors.left: parent.left
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 16
            visible: marqueeText.x < -1
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0.0; color: marquee.fadeColor }
                GradientStop { position: 1.0; color: Qt.alpha(marquee.fadeColor, 0) }
            }
        }

        Rectangle {
            z: 1
            anchors.right: parent.right
            anchors.top: parent.top
            anchors.bottom: parent.bottom
            width: 24
            visible: marquee.overflowing && marqueeText.x > -marquee.overflow + 1
            gradient: Gradient {
                orientation: Gradient.Horizontal
                GradientStop { position: 0.0; color: Qt.alpha(marquee.fadeColor, 0) }
                GradientStop { position: 1.0; color: marquee.fadeColor }
            }
        }

        HoverHandler { id: marqueeHover }
        ToolTip.visible: marqueeHover.hovered && marqueeText.text.length > 0 && marquee.overflowing
        ToolTip.delay: 500
        ToolTip.text: marqueeText.text
    }

    component KogSlider: T.Slider {
        id: kogSlider
        padding: 4
        implicitWidth: Math.max(implicitBackgroundWidth + leftInset + rightInset,
                                implicitHandleWidth + leftPadding + rightPadding)
        implicitHeight: Math.max(implicitBackgroundHeight + topInset + bottomInset,
                                 implicitHandleHeight + topPadding + bottomPadding)
        readonly property bool dark: root.baseLuminance < 0.5
        property color knobColor: dark ? "#ffffff" : root.palette.base
        property bool knobBorder: !dark
        background: Rectangle {
            x: kogSlider.leftPadding
            y: kogSlider.topPadding + kogSlider.availableHeight / 2 - height / 2
            implicitWidth: 120
            implicitHeight: 4
            width: kogSlider.availableWidth
            height: implicitHeight
            radius: 2
            color: Qt.rgba(root.palette.text.r, root.palette.text.g,
                root.palette.text.b, 0.14)

            Rectangle {
                width: kogSlider.visualPosition * parent.width
                height: parent.height
                radius: 2
                color: kogSlider.enabled ? root.palette.accent : root.palette.mid
            }
        }
        handle: Rectangle {
            x: kogSlider.leftPadding
                + kogSlider.visualPosition * (kogSlider.availableWidth - width)
            y: kogSlider.topPadding + kogSlider.availableHeight / 2 - height / 2
            implicitWidth: 14
            implicitHeight: 14
            radius: 7
            visible: kogSlider.enabled
            color: kogSlider.knobColor
            border.width: kogSlider.knobBorder ? 1 : 0
            border.color: root.palette.mid
            scale: kogSlider.pressed ? 1.15 : (kogSlider.hovered ? 1.08 : 1)
            Behavior on scale { NumberAnimation { duration: 120; easing.type: Easing.OutCubic } }
        }
    }

    component ResizeHandle: MouseArea {
        required property int edges
        visible: root.visibility === Window.Windowed
        acceptedButtons: Qt.LeftButton
        hoverEnabled: true
        onPressed: {
            root.startSystemResize(edges)
        }
    }

    // VSCode-style sidebar accordion header: expander glyph plus title,
    // with an optional trailing action for the playlists header (instant
    // playlist creation). The action uses a plain MouseArea like the
    // toggle itself, so it cannot depend on button styling to receive
    // clicks.
    component SidebarSectionHeader: Rectangle {
        id: sectionHeader
        required property string sectionTitle
        required property bool sectionExpanded
        property bool showAddButton: false
        property string addToolTip: ""
        signal toggled()
        signal addClicked()

        Layout.fillWidth: true
        Layout.preferredHeight: 30
        color: "transparent"

        MouseArea {
            anchors.fill: parent
            acceptedButtons: Qt.LeftButton
            hoverEnabled: true
            onClicked: sectionHeader.toggled()
        }

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 8
            anchors.rightMargin: 6
            spacing: 4

            Label {
                text: sectionHeader.sectionExpanded ? "▾" : "▸"
                font.pixelSize: 11
                color: root.palette.placeholderText
            }
            Label {
                Layout.fillWidth: true
                text: sectionHeader.sectionTitle.toUpperCase()
                // Earshot's section titles: small spaced capitals, quietly grey.
                font.family: "Ubuntu Nerd Font Propo"
                font.weight: Font.DemiBold
                font.pixelSize: 10
                font.capitalization: Font.AllUppercase
                font.letterSpacing: 1
                color: root.palette.placeholderText
                elide: Text.ElideRight
            }
            Rectangle {
                Layout.preferredWidth: 24
                Layout.preferredHeight: 24
                visible: sectionHeader.showAddButton
                radius: width / 2
                color: addMouse.containsMouse
                    ? root.palette.button : "transparent"
                border.color: "transparent"

                Label {
                    anchors.centerIn: parent
                    text: "+"
                    font.pixelSize: 16
                    font.bold: true
                    color: root.palette.text
                }
                ToolTip.visible: addMouse.containsMouse
                    && sectionHeader.addToolTip.length > 0
                ToolTip.delay: 450
                ToolTip.text: sectionHeader.addToolTip

                MouseArea {
                    id: addMouse
                    anchors.fill: parent
                    acceptedButtons: Qt.LeftButton
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    onClicked: mouse => {
                        mouse.accepted = true
                        sectionHeader.addClicked()
                    }
                }
            }
        }
    }

    function timeLabel(seconds) {
        const value = Math.max(0, Math.floor(seconds))
        const hours = Math.floor(value / 3600)
        const minutes = Math.floor((value % 3600) / 60)
        const remaining = value % 60
        return hours > 0
            ? hours + ":" + String(minutes).padStart(2, "0") + ":" + String(remaining).padStart(2, "0")
            : minutes + ":" + String(remaining).padStart(2, "0")
    }

    function chooseMusicFolder() {
        appController.choose_music_folder()
        fileTreeModel.set_root_path_text(appController.directory_path)
        clearTreeSelection()
        clearTreeExpandRestore()
    }

    function useTreeRoot(path) {
        if (!fileTreeModel.is_path_directory(path))
            return
        appController.choose_directory(fileTreeModel.path_url(path))
        fileTreeModel.set_root_path_text(appController.directory_path)
        clearTreeSelection()
        clearTreeExpandRestore()
    }

    // Files given on the command line or by a second launch (Open With in a
    // file manager): played the way the "When opening files" setting says.
    function openFiles(json) {
        appController.activate_local_paths_json(String(json))
    }

    function showFromTray() {
        if (modernLoader.item) modernLoader.item.hide()
        miniPlayer.hide()
        classicPlayer.hide()
        root.visible = true
        if (root.restoreMaximized)
            root.showMaximized()
        else
            root.showNormal()
        Qt.callLater(function() {
            root.raise()
            root.requestActivate()
        })
    }

    function toggleFromTray() {
        if (root.playerShowing) {
            root.hide()
            miniPlayer.hide()
            classicPlayer.hide()
            if (modernLoader.item) modernLoader.item.hide()
            return
        }
        root.showFromTray()
    }

    function showMiniPlayer() {
        if (modernLoader.item) modernLoader.item.hide()
        classicPlayer.hide()
        miniPlayer.show()
        miniPlayer.raise()
        miniPlayer.requestActivate()
        root.hide()
    }

    function showClassicPlayer() {
        const skin = JSON.parse(skinLibrary.active_json)
        if (skin.kind === "modern") {
            modernLoader.setSource("ModernPlayer.qml", { app: appController, mainWindow: root, skin: skin, libraryModel: modernLibraryModel })
            if (!modernLoader.item) return
            modernLoader.item.skin = skin
            modernLoader.item.show()
            modernLoader.item.raise()
            modernLoader.item.requestActivate()
            classicPlayer.hide()
            miniPlayer.hide()
            root.hide()
            return
        }
        classicPlayer.skin = skin
        if (!classicPlayer.skin.assets) return
        if (modernLoader.item) modernLoader.item.hide()
        miniPlayer.hide()
        classicPlayer.show()
        classicPlayer.raise()
        classicPlayer.requestActivate()
        root.hide()
    }

    function quitKog() {
        applicationQuitRequested = true
        Qt.quit()
    }

    function treePathAtRow(row) {
        if (row < 0 || row >= directoryTree.rows)
            return ""
        return fileTreeModel.path_for_index(directoryTree.index(row, 0))
    }

    // Folder expansion is tracked at the action that changes it. Session
    // flushing runs every 1.5 seconds, so it must never walk all tree rows
    // on the UI thread while the user is scrolling.
    property var treeExpandedPaths: []

    function collectTreeExpanded() {
        return JSON.stringify(treeExpandedPaths)
    }

    function noteTreeExpanded(row) {
        if (fileTreeModel.searchText.trim().length > 0)
            return
        const path = treePathAtRow(row)
        if (path.length > 0 && treeExpandedPaths.indexOf(path) === -1)
            treeExpandedPaths.push(path)
    }

    function noteTreeCollapsed(row, recursively) {
        if (fileTreeModel.searchText.trim().length > 0)
            return
        const path = treePathAtRow(row)
        if (path.length > 0)
            treeExpandedPaths = treeExpandedPaths.filter(
                saved => saved !== path
                    && (!recursively || !saved.startsWith(path + "/")))
    }

    // Re-expand the folders remembered by a previous run. The tree loads
    // children lazily, so this retries on a timer: each pass expands whatever
    // is visible and keeps the rest for the next one.
    function requestTreeExpandRestore() {
        try {
            const list = JSON.parse(appController.session_expanded_json)
            if (!Array.isArray(list)) {
                root.pendingTreeExpanded = []
                return
            }
            const paths = list.filter(path => typeof path === "string" && path.length > 0)
            paths.sort((left, right) => {
                const leftDepth = left.split("/").length
                const rightDepth = right.split("/").length
                return leftDepth - rightDepth || left.length - right.length
            })
            root.treeExpandedPaths = paths.slice()
            root.pendingTreeExpanded = paths
            root.treeExpandRestoreAttempts = 0
            if (paths.length > 0)
                treeExpandRestoreTimer.restart()
        } catch (error) {
            root.pendingTreeExpanded = []
        }
    }

    function clearTreeExpandRestore() {
        root.treeExpandedPaths = []
        root.pendingTreeExpanded = []
        root.treeExpandRestoreAttempts = 0
        treeExpandRestoreTimer.stop()
    }

    // Reveal a playlist song in the file tree: show the pane, expand the
    // folders on the path (the restore timer retries while children load),
    // then select the song's row and scroll it into view.
    function showInFileTree(rawPath) {
        let path = String(rawPath || "").trim()
        if (path.length === 0)
            return
        if (path.startsWith("http://") || path.startsWith("https://"))
            return
        if (path.startsWith("file://"))
            path = path.slice(7)
        const archiveSep = path.indexOf(" :: ")
        if (archiveSep > 0)
            path = path.slice(0, archiveSep)
        path = path.replace(/#\d+$/, "")
        if (path.length === 0)
            return
        if (!root.sidebarVisible)
            root.sidebarVisible = true
        if (!root.treeSectionExpanded)
            root.treeSectionExpanded = true
        if (treeSearchField.text.length > 0)
            treeSearchField.text = ""
        if (fileTreeModel.searchText.length > 0)
            fileTreeModel.searchText = ""
        const music = appController.directory_path.replace(/\/+$/, "")
        const cut = path.lastIndexOf("/")
        const folder = cut > 0 ? path.slice(0, cut) : "/"
        const insideMusic = music.length === 0
            ? path.startsWith("/")
            : (path === music || path.startsWith(music + "/"))
        if (!insideMusic) {
            // Outside the music folder the tree can only root at the folder.
            root.useTreeRoot(folder)
            root.pendingShowPath = path
            root.showSelectAttempts = 0
            root.trySelectPendingShow()
            if (root.pendingShowPath.length > 0)
                showSelectTimer.restart()
            return
        }
        const ancestors = []
        let cursor = folder
        while (cursor.length > music.length && cursor !== "/") {
            ancestors.push(cursor)
            const cut = cursor.lastIndexOf("/")
            cursor = cut > 0 ? cursor.slice(0, cut) : "/"
        }
        ancestors.reverse()
        root.pendingTreeExpanded = ancestors
        root.treeExpandRestoreAttempts = 0
        if (ancestors.length > 0) {
            root.expandPendingTreeFolders()
            if (root.pendingTreeExpanded.length > 0)
                treeExpandRestoreTimer.restart()
        }
        root.pendingShowPath = path
        root.showSelectAttempts = 0
        root.trySelectPendingShow()
        if (root.pendingShowPath.length > 0)
            showSelectTimer.restart()
    }

    function trySelectPendingShow() {
        const path = root.pendingShowPath
        if (path.length === 0) {
            showSelectTimer.stop()
            return
        }
        try {
            const index = fileTreeModel.loadedIndex(path)
            const candidate = directoryTree.rowAtIndex(index)
            if (candidate >= 0) {
                directoryTree.selectionModel.clear()
                directoryTree.selectionModel.select(index,
                    ItemSelectionModel.Select | ItemSelectionModel.Rows)
                root.treeSelectedPaths = [path]
                root.treeSelectionAnchorRow = candidate
                // Wait until directoryTree is laid out (e.g. if sidebar or
                // Files section was just shown) before finalizing the scroll.
                if (directoryTree.height <= 0) {
                    root.showSelectAttempts += 1
                    if (root.showSelectAttempts >= 40) {
                        showSelectTimer.stop()
                        root.pendingShowPath = ""
                    }
                    return
                }
                directoryTree.positionViewAtRow(candidate, TableView.AlignVCenter)
                root.pendingShowPath = ""
                showSelectTimer.stop()
                return
            }
        } catch (error) { /* the model may still be settling */ }
        root.showSelectAttempts += 1
        if (root.showSelectAttempts >= 40) {
            showSelectTimer.stop()
            root.pendingShowPath = ""
        }
    }

    function expandPendingTreeFolders() {
        if (root.pendingTreeExpanded.length === 0) {
            treeExpandRestoreTimer.stop()
            return
        }
        // Look up remembered paths through their ancestors instead of walking
        // every row in a possibly huge directory on the GUI thread.
        const completed = new Set()
        try {
            for (const path of root.pendingTreeExpanded) {
                const index = fileTreeModel.loadedIndex(path)
                const row = directoryTree.rowAtIndex(index)
                if (row < 0)
                    continue
                if (!directoryTree.isExpanded(row))
                    directoryTree.expand(row)
                if (directoryTree.isExpanded(row))
                    completed.add(path)
            }
        } catch (error) { /* the model may still be settling */ }
        root.pendingTreeExpanded = root.pendingTreeExpanded.filter(
            path => !completed.has(path))
        root.treeExpandRestoreAttempts += 1
        if (root.pendingTreeExpanded.length === 0
                || root.treeExpandRestoreAttempts >= 40)
            treeExpandRestoreTimer.stop()
    }

    function setTreeSelection(paths, currentRow, anchorRow) {
        const requested = Array.from(new Set(paths.filter(path => path.length > 0)))

        directoryTree.selectionModel.clear()
        const ordered = []
        const found = []
        for (const path of requested) {
            const index = fileTreeModel.loadedIndex(path)
            const row = directoryTree.rowAtIndex(index)
            if (row >= 0)
                found.push({ path, index, row })
        }
        found.sort((left, right) => left.row - right.row)
        for (const entry of found) {
            const index = entry.index
            directoryTree.selectionModel.select(index,
                ItemSelectionModel.Select | ItemSelectionModel.Rows)
            ordered.push(entry.path)
        }
        const included = new Set(ordered)
        for (const path of requested) {
            if (!included.has(path))
                ordered.push(path)
        }
        treeSelectedPaths = ordered
        treeSelectionAnchorRow = ordered.length > 0 ? anchorRow : -1
        if (currentRow >= 0 && currentRow < directoryTree.rows)
            directoryTree.selectionModel.setCurrentIndex(
                directoryTree.index(currentRow, 0),
                ItemSelectionModel.NoUpdate)
    }

    function clearTreeSelection() {
        treeSelectedPaths = []
        treeSelectionAnchorRow = -1
        if (directoryTree.selectionModel)
            directoryTree.selectionModel.clear()
    }

    function selectTreeRow(row, path, modifiers) {
        const extend = (modifiers & Qt.ShiftModifier) !== 0
        const toggle = (modifiers
            & (Qt.ControlModifier | Qt.MetaModifier)) !== 0
        if (extend && treeSelectionAnchorRow >= 0) {
            const paths = toggle ? treeSelectedPaths.slice() : []
            const included = new Set(paths)
            const first = Math.min(treeSelectionAnchorRow, row)
            const last = Math.max(treeSelectionAnchorRow, row)
            for (let candidate = first; candidate <= last; ++candidate) {
                const candidatePath = treePathAtRow(candidate)
                if (candidatePath.length > 0
                        && !included.has(candidatePath)) {
                    paths.push(candidatePath)
                    included.add(candidatePath)
                }
            }
            setTreeSelection(paths, row, treeSelectionAnchorRow)
            return false
        }
        if (toggle) {
            const paths = treeSelectedPaths.slice()
            const selectedIndex = paths.indexOf(path)
            if (selectedIndex === -1)
                paths.push(path)
            else
                paths.splice(selectedIndex, 1)
            setTreeSelection(paths, row, row)
            return false
        }
        if (treeSelectedPaths.length > 1
                && treeSelectedPaths.indexOf(path) !== -1)
            return true
        setTreeSelection([path], row, row)
        return false
    }

    function selectedTreePathsFor(path) {
        if (treeSelectedPaths.indexOf(path) === -1)
            return [path]
        return treeSelectedPaths.slice()
    }

    function addTreeSelection(path, activate) {
        const paths = selectedTreePathsFor(path)
        appController.add_tree_paths_json(JSON.stringify(paths),
            fileTreeModel.searchText, fileTreeModel.root_path, activate)
    }

    function isPlaylistRowSelected(row) {
        return !!selectedRowSet[row]
    }

    function syncQueueSelection() {
        const state = JSON.parse(appController.queue_selection)
        root.selectedRows = state.indices
        root.selectionAnchor = state.anchor === null ? -1 : state.anchor
        root.selectedRow = state.indices.indexOf(root.selectedRow) >= 0 ? root.selectedRow : (state.indices.length ? state.indices[0] : -1)
    }
    Connections {
        target: appController
        function onQueue_selectionChanged() { root.syncQueueSelection() }
    }

    function setPlaylistSelection(rows, current, anchor) {
        const state = JSON.parse(appController.selection_json("{}", JSON.stringify({op:"set", indices:rows, anchor:anchor >= 0 ? anchor : null}), appController.playlist_count))
        selectedRows = state.indices
        selectedRow = selectedRows.length > 0 ? (selectedRows.indexOf(current) >= 0 ? current : selectedRows[0]) : -1
        selectionAnchor = state.anchor === null ? -1 : state.anchor
    }

    function selectPlaylistRow(row, modifiers) {
        const range = !!(modifiers & Qt.ShiftModifier)
        const toggle = !!(modifiers & (Qt.ControlModifier | Qt.MetaModifier))
        const state = JSON.parse(appController.selection_json(JSON.stringify({indices:selectedRows, anchor:selectionAnchor >= 0 ? selectionAnchor : null}),
            JSON.stringify({op:"choose", index:row, gesture:range ? (toggle ? "add_range" : "range") : (toggle ? "toggle" : "replace")}), appController.playlist_count))
        setPlaylistSelection(state.indices, row, state.anchor === null ? -1 : state.anchor)
        if (playlistTileMode)
            queueCoverGrid.forceActiveFocus()
        else
            playlistView.forceActiveFocus()
    }

    function clearPlaylistSelection() {
        appController.selection_json("{}", JSON.stringify({op:"clear"}), appController.playlist_count)
        selectedRows = []
        selectedRow = -1
        selectionAnchor = -1
    }

    function isPlaylistSelected(pid) {
        return selectedPlaylistIds.indexOf(pid) !== -1
    }

    function setPlaylistSelectionById(ids) {
        const unique = []
        for (const pid of ids) {
            if (unique.indexOf(pid) === -1)
                unique.push(pid)
        }
        selectedPlaylistIds = unique
        if (renamingPlaylistId !== -2 && unique.indexOf(renamingPlaylistId) === -1)
            renamingPlaylistId = -2
    }

    function selectPlaylistById(pid, modifiers) {
        const items = playlistsModelItems()
        const row = items.findIndex(item => item.pid === pid)
        const extend = (modifiers & Qt.ShiftModifier) !== 0
        const toggle = (modifiers & (Qt.ControlModifier | Qt.MetaModifier)) !== 0
        if (extend && playlistSelectionAnchor >= 0) {
            const anchorRow = items.findIndex(item => item.pid === playlistSelectionAnchor)
            const first = Math.min(anchorRow < 0 ? row : anchorRow, row)
            const last = Math.max(anchorRow < 0 ? row : anchorRow, row)
            const ids = toggle ? selectedPlaylistIds.slice() : []
            for (let index = first; index <= last; ++index) {
                if (index >= 0 && index < items.length
                        && ids.indexOf(items[index].pid) === -1)
                    ids.push(items[index].pid)
            }
            setPlaylistSelectionById(ids)
            playlistSelectionAnchor = pid
        } else if (toggle) {
            const ids = selectedPlaylistIds.slice()
            const selectedIndex = ids.indexOf(pid)
            if (selectedIndex === -1)
                ids.push(pid)
            else
                ids.splice(selectedIndex, 1)
            setPlaylistSelectionById(ids)
            playlistSelectionAnchor = pid
        } else {
            setPlaylistSelectionById([pid])
            playlistSelectionAnchor = pid
        }
    }

    function clearPlaylistPickerSelection() {
        selectedPlaylistIds = []
        playlistSelectionAnchor = -1
        renamingPlaylistId = -2
    }

    function playlistsModelItems() {
        const items = []
        for (let index = 0; index < playlistsModel.count; ++index)
            items.push(playlistsModel.get(index))
        return items
    }

    function orderedSelectedPlaylistIds() {
        const order = {}
        playlistsModelItems().forEach((item, index) => {
            order[item.pid] = index
        })
        return selectedPlaylistIds.slice().sort((a, b) => order[a] - order[b])
    }

    function renamePlaylistById(pid, name) {
        try {
            const result = JSON.parse(appController.rename_playlist(pid, name))
            return result && result.ok !== false
        } catch (e) {
            return false
        }
    }

    // Header + button: prompt for a name, then save the selection when
    // rows are selected, otherwise the whole pane.
    function quickCreatePlaylist() {
        savePlaylistDialog.openFor(root.selectedRows.length > 0)
    }

    function canAppendToTab(key) {
        const tab = (playlistWorkspace.tabs || []).find(tab => tab.key === key)
        return !!tab && !tab.readonly && !tab.loading && !playlistWorkspace.pending_close
    }

    function appendPlaylists(ids, key) {
        if (ids.length && canAppendToTab(key))
            appController.append_playlists_to_tab(JSON.stringify(ids), key)
    }

    function openSelectedPlaylists() {
        for (const pid of orderedSelectedPlaylistIds()) {
            const row = playlistsModelItems().find(item => item.pid === pid)
            if (row) appController.open_playlist_tab(row.pid, row.name)
        }
    }

    function playlistDragTarget(from, x, y) {
        const key = playlistWorkspaceBar.tabAtPoint(from, x, y)
        if (key) return canAppendToTab(key) ? key : ""
        const point = from.mapToItem(playlistPane, x, y)
        if (point.x >= 0 && point.x < playlistPane.width
                && point.y >= playlistWorkspaceBar.height && point.y < playlistPane.height
                && canAppendToTab(playlistWorkspace.active))
            return playlistWorkspace.active
        return ""
    }

    function resetPlaylistDrag() {
        playlistsList.interactive = true
        playlistAppendTarget = ""
        playlistInsertIndex = -1
    }

    function commitPlaylistDrag(draggedPid, insertIndex) {
        // The pinned rows (Favorites, History: ids 0 and below) come
        // first: backend positions skip them, and drops before/after the
        // dragged row itself are no-ops.
        const items = playlistsModelItems()
        const pinned = items.filter(item => item.pid <= 0).length
        const from = items.findIndex(item => item.pid === draggedPid)
        const last = items.length
        if (from < pinned || insertIndex < pinned || insertIndex > last)
            return
        if (insertIndex === from || insertIndex === from + 1)
            return
        let toPosition
        if (insertIndex === last)
            toPosition = last // backend clamps to the end
        else if (from < insertIndex)
            toPosition = insertIndex - 1 - pinned
        else
            toPosition = insertIndex - pinned
        appController.move_playlist(draggedPid, toPosition)
    }

    function parsePlaylists() {
        try {
            const parsed = JSON.parse(appController.playlists_json())
            if (parsed && parsed.ok && Array.isArray(parsed.playlists))
                return parsed.playlists
        } catch (e) {}
        return []
    }

    function reloadPlaylists(parsed) {
        const items = parsed || parsePlaylists()
        const known = {}
        for (const item of items)
            known[item.id] = true
        // Updated in place: clearing the model would rebuild every row and
        // jolt a list being scrolled.
        for (let i = 0; i < items.length; ++i) {
            const item = items[i]
            if (i >= playlistsModel.count) {
                playlistsModel.append({ pid: item.id, name: item.name, entryCount: item.entryCount })
                continue
            }
            const row = playlistsModel.get(i)
            if (row.pid !== item.id) playlistsModel.setProperty(i, "pid", item.id)
            if (row.name !== item.name) playlistsModel.setProperty(i, "name", item.name)
            if (row.entryCount !== item.entryCount)
                playlistsModel.setProperty(i, "entryCount", item.entryCount)
        }
        if (playlistsModel.count > items.length)
            playlistsModel.remove(items.length, playlistsModel.count - items.length)
        setPlaylistSelectionById(selectedPlaylistIds.filter(pid => known[pid]))
        if (renamingPlaylistId !== -2 && !known[renamingPlaylistId])
            renamingPlaylistId = -2
        if (playlistInsertIndex >= playlistsModel.count)
            playlistInsertIndex = -1
    }

    function removeSelectedTracks() {
        if (selectedRows.length === 0)
            return
        const next = appController.remove_tracks(selectedRows.join(","))
        if (next >= 0)
            setPlaylistSelection([next], next, next)
        else
            clearPlaylistSelection()
    }

    function keyboardSelectPlaylistRow(delta, modifiers) {
        if (appController.playlist_count === 0)
            return
        const start = selectedRow >= 0
            ? selectedRow
            : (delta > 0 ? -1 : appController.playlist_count)
        const target = Math.max(0, Math.min(start + delta,
            appController.playlist_count - 1))
        selectPlaylistRow(target, modifiers)
        if (playlistTileMode)
            queueCoverGrid.positionViewAtIndex(target, GridView.Contain)
        else
            playlistView.positionViewAtIndex(target, ListView.Contain)
    }

    // The play queue's rows and tiles share these, whichever view shows.
    function queueRowPressed(row, modifiers, button) {
        if (button !== Qt.RightButton || !isPlaylistRowSelected(row))
            selectPlaylistRow(row, modifiers)
        if (playlistTileMode)
            queueCoverGrid.forceActiveFocus()
        else
            playlistView.forceActiveFocus()
        if (button === Qt.RightButton)
            playlistContextMenu.popup()
    }
    function queueRowActivated(row) {
        setPlaylistSelection([row], row, row)
        appController.activate_playlist_index(row)
    }
    function queueRowDragStarted(row) {
        if (!isPlaylistRowSelected(row))
            setPlaylistSelection([row], row, row)
    }
    function queueRowDragMoved(viewX, viewY) {
        playlistDropTarget = viewX >= 0 && viewX <= playlistView.width
                && viewY >= 0 && viewY <= playlistView.height
            ? playlistDropIndex(viewY)
            : -1
    }
    function queueRowDragFinished(viewX, viewY) {
        if (viewX >= 0 && viewX <= playlistView.width
                && viewY >= 0 && viewY <= playlistView.height) {
            const target = playlistDropTarget >= 0
                ? playlistDropTarget
                : playlistDropIndex(viewY)
            const moved = appController.move_tracks(selectedRows.join(","), target)
            applyMovedSelection(moved)
        }
        playlistDropTarget = -1
    }

    function revealPlayingRadioTrack() {
        if (appController.radio_active)
            revealPlayingTrack()
    }

    function revealPlayingTrack() {
        if (activeSourceIndex < 0 || (!playlistView.visible && !queueCoverGrid.visible))
            return
        // Radio appends a source track before changing current_index. Locate
        // the new track in visible order, which may be sorted.
        for (let row = appController.playlist_count - 1; row >= 0; --row) {
            if (Number(appController.track_number_at(row))
                    === activeSourceIndex + 1) {
                if (playlistTileMode)
                    queueCoverGrid.positionViewAtIndex(row, GridView.Contain)
                else
                    playlistView.revealRowFully(row)
                return
            }
        }
    }

    function playlistDropIndex(y) {
        // Tiles flow in rows of several: dropped songs go at the end.
        if (playlistTileMode)
            return appController.playlist_count
        const contentPosition = y + playlistView.contentY
        const row = playlistView.indexAt(1, contentPosition)
        if (row < 0)
            return contentPosition <= playlistView.originY ? 0 : appController.playlist_count
        const item = playlistView.itemAtIndex(row)
        return item && contentPosition >= item.y + item.height / 2 ? row + 1 : row
    }

    function applyMovedSelection(encodedRows) {
        if (encodedRows.length === 0) {
            clearPlaylistSelection()
            return
        }
        const rows = encodedRows.split(",").map(value => Number(value))
        setPlaylistSelection(rows, rows[0], rows[0])
    }

    AppController { id: appController }
    // Playlists saved elsewhere (the server, the terminal player, a script)
    // appear without a restart.
    Timer {
        interval: 2000
        running: true
        repeat: true
        onTriggered: appController.poll_library_changes()
    }
    FileTreeModel { id: fileTreeModel }
    FileTreeModel { id: modernLibraryModel }

    Platform.SystemTrayIcon {
        id: trayIcon

        visible: appController.show_tray_icon && available
        tooltip: appController.now_title === "Not Playing"
            ? qsTr("Kog — Not Playing")
            : appController.now_title
                + (appController.now_artist.length > 0
                    ? "\n" + appController.now_artist : "")
                + "\n" + (appController.playback_state === "playing"
                    ? qsTr("Playing")
                    : (appController.playback_state === "paused"
                        ? qsTr("Paused") : qsTr("Stopped")))
                + qsTr(" — right-click for playback controls")
        icon.source: {
            if (appController.playback_state === "playing")
                return Qt.resolvedUrl("icons/kog-symbolic-play.svg")
            if (appController.playback_state === "paused")
                return Qt.resolvedUrl("icons/kog-symbolic-pause.svg")
            return Qt.resolvedUrl("icons/kog-symbolic.svg")
        }
        icon.mask: false
        onActivated: function(reason) {
            if (reason === Platform.SystemTrayIcon.Trigger
                    || reason === Platform.SystemTrayIcon.Unknown)
                Qt.callLater(function() { root.toggleFromTray() })
            else if (reason === Platform.SystemTrayIcon.DoubleClick)
                Qt.callLater(function() { root.showFromTray() })
        }
        menu: Platform.Menu {
            Platform.MenuItem {
                text: root.playerShowing ? qsTr("Hide Kog") : qsTr("Show Kog")
                icon.source: Qt.resolvedUrl("icons/kog.svg")
                onTriggered: Qt.callLater(function() {
                    root.toggleFromTray()
                })
            }
            Platform.MenuSeparator {}
            Platform.MenuItem {
                text: qsTr("Show Now Playing Notification")
                icon.name: "dialog-information"
                enabled: root.hasLoadedTrack
                onTriggered: appController.show_now_playing_notification()
            }
            Platform.MenuSeparator {}
            Platform.MenuItem {
                text: appController.playback_state === "playing"
                    ? qsTr("Pause") : qsTr("Play")
                icon.name: appController.playback_state === "playing"
                    ? "media-playback-pause" : "media-playback-start"
                enabled: root.transportReady
                onTriggered: appController.play_pause()
            }
            Platform.MenuItem {
                text: qsTr("Stop")
                icon.name: "media-playback-stop"
                enabled: root.hasLoadedTrack
                onTriggered: appController.stop()
            }
            Platform.MenuItem {
                text: qsTr("Previous")
                icon.name: "media-skip-backward"
                enabled: root.playableCount > 0
                onTriggered: appController.previous()
            }
            Platform.MenuItem {
                text: qsTr("Next")
                icon.name: "media-skip-forward"
                enabled: root.playableCount > 0 || appController.radio_active
                onTriggered: appController.next()
            }
            Platform.MenuSeparator {}
            Platform.MenuItem {
                text: qsTr("About Kog…")
                icon.name: "help-about"
                onTriggered: aboutKog.open()
            }
            Platform.MenuItem {
                text: qsTr("Quit Kog")
                icon.name: "application-exit"
                onTriggered: root.quitKog()
            }
        }
    }

    Component.onCompleted: {
        root.syncQueueSelection()
        fileTreeModel.set_root_path_text(appController.directory_path)
        root.requestTreeExpandRestore()
        // Warm the selected synth backend in the background so the first
        // MIDI track starts immediately instead of booting an emulator.
        if (root.serviceCapabilities.nativeSynths) appController.prewarm_synths()
        // The server switch is persistent: if it is switched on, serve with the
        // app rather than waiting for someone to visit Preferences.
        try {
            const settings = JSON.parse(appController.server_settings_json())
            const running = !!(settings && settings.status && settings.status.running)
            if (settings && settings.enabled && !running)
                appController.start_api_server()
        } catch (error) {
        }
        Qt.callLater(() => { root.sidebarAnimReady = true })
    }

    Timer {
        interval: 200
        running: true
        repeat: true
        onTriggered: {
            appController.poll_workspace()
            appController.poll_playback()
            if (root.serviceCapabilities.coverArtPolling) appController.poll_cover_art()
            if (root.serviceCapabilities.desktopArtwork) appController.poll_desktop_art()
            if (root.serviceCapabilities.radioPolling) appController.poll_radio()
            if (root.notificationSerialSeen !== appController.notification_serial) {
                root.notificationSerialSeen = appController.notification_serial
                nowPlayingPopup.present()
            }
            if (root.mprisRaiseSerialSeen !== appController.mpris_raise_serial) {
                root.mprisRaiseSerialSeen = appController.mpris_raise_serial
                root.showFromTray()
            }
        }
    }

    Timer {
        interval: 33
        running: appController.playback_state === "playing"
        repeat: true
        onTriggered: appController.poll_audio_levels()
    }

    Timer {
        id: playlistSearchTimer

        interval: 90
        repeat: false
        onTriggered: {
            if (root.playlistWorkspace.active === "queue") {
                appController.filter_playlist(searchField.text)
                root.clearPlaylistSelection()
            }
            root.playlistHighlightQuery = searchField.text
        }
    }

    Timer {
        id: playlistRenameTimer

        interval: 450
        repeat: false
        onTriggered: {
            if (root.playlistRenamePid >= 0)
                root.renamingPlaylistId = root.playlistRenamePid
        }
    }

    Timer {
        id: treeDeleteTimer

        interval: 100
        running: appController.tree_delete_active
        repeat: true
        onTriggered: {
            appController.poll_tree_delete()
            if (!appController.tree_delete_active && treeDeleteDialog.opened) {
                treeDeleteDialog.close()
                root.clearTreeSelection()
                root.clearPlaylistSelection()
            }
        }
    }

    Timer {
        id: directoryScanTimer

        interval: 35
        running: appController.directory_scan_active
        repeat: true
        onTriggered: {
            appController.poll_directory_scan()
            if (!appController.directory_scan_active
                    && directoryScanDialog.opened)
                directoryScanDialog.close()
        }
    }

    Timer {
        interval: 2000
        running: appController.directory_scan_active
        repeat: false
        onTriggered: if (appController.directory_scan_active)
            directoryScanDialog.open()
    }

    Timer {
        id: sessionFlushTimer

        interval: 1500
        running: true
        repeat: true
        onTriggered: {
            if (playlistView.moving || playlistKineticWheel.activeScrolling || playlistHorizontalWheel.activeScrolling)
                return
            try {
                appController.flush_session(root.collectTreeExpanded())
            } catch (error) {
            }
        }
    }

    Timer {
        id: treeExpandRestoreTimer

        interval: 250
        running: false
        repeat: true
        onTriggered: root.expandPendingTreeFolders()
    }

    Timer {
        id: showSelectTimer

        interval: 300
        running: false
        repeat: true
        onTriggered: root.trySelectPendingShow()
    }

    InfoInspector { id: infoInspector; app: appController }
    TagEditor { id: tagEditor; app: appController }
    Equalizer { id: equalizerWindow; app: appController }
    Lyrics { id: lyricsWindow; app: appController }
    MiniPlayer {
        id: miniPlayer
        app: appController
        mainWindow: root
    }
    Preferences { id: preferences; app: appController }
    ExportDialog { id: exportDialog; app: appController }
    Timer {
        id: offlineTimer
        interval: 500
        repeat: true
        onTriggered: if (!appController.offline_poll()) stop()
    }
    AboutKog { id: aboutKog; buildStamp: root.buildStamp }
    RemoteBrowser {
        id: remoteBrowser
        app: appController
        onOpenPlayer: root.showFromTray()
    }
    Shortcut {
        sequence: "F1"
        context: Qt.ApplicationShortcut
        onActivated: aboutKog.open()
    }
    Shortcut {
        sequence: "F5"
        enabled: root.sidebarVisible
        onActivated: fileTreeModel.refresh_tree()
    }
    Shortcut {
        sequence: "Ctrl+Alt+S"
        context: Qt.ApplicationShortcut
        onActivated: root.toggleSidebar()
    }
    Shortcut {
        sequence: "Media Play"
        context: Qt.ApplicationShortcut
        onActivated: appController.play_pause()
    }
    Shortcut {
        sequence: "Toggle Media Play/Pause"
        context: Qt.ApplicationShortcut
        onActivated: appController.play_pause()
    }
    Shortcut {
        sequence: "Media Pause"
        context: Qt.ApplicationShortcut
        onActivated: appController.play_pause()
    }
    Shortcut {
        sequence: "Media Next"
        context: Qt.ApplicationShortcut
        onActivated: appController.next()
    }
    Shortcut {
        sequence: "Media Previous"
        context: Qt.ApplicationShortcut
        onActivated: appController.previous()
    }
    Shortcut {
        sequence: "Media Stop"
        context: Qt.ApplicationShortcut
        onActivated: appController.stop()
    }
    SkinLibrary { id: skinLibrary }
    Timer { interval: 100; running: skinLibrary.busy; repeat: true; onTriggered: skinLibrary.poll() }
    SkinBrowser { id: skinBrowser; library: skinLibrary; onOpenClassic: root.showClassicPlayer() }
    Loader { id: modernLoader }
    Connections {
        target: modernLoader.item
        function onOpenGallery() { skinBrowser.show() }
        function onOpenEqualizer() { equalizerWindow.show() }
        function onOpenVisualizer() { visualizerWindow.show() }
    }
    ClassicPlayer {
        id: classicPlayer
        app: appController
        mainWindow: root
        onOpenGallery: skinBrowser.show()
        onOpenEqualizer: equalizerWindow.show()
        onOpenVisualizer: visualizerWindow.show()
    }
    Visualizer { id: visualizerWindow; app: appController }
    ChannelInspector { id: channelInspector; app: appController }
    NowPlayingNotification {
        id: nowPlayingPopup
        app: appController
        screen: root.screen
        onOpenPlayer: root.showFromTray()
    }

    Dialog {
        id: directoryScanDialog

        anchors.centerIn: parent
        width: Math.min(520, root.width - 48)
        modal: true
        title: qsTr("Adding Music")
        closePolicy: Popup.NoAutoClose

        contentItem: ColumnLayout {
            spacing: 12

            RowLayout {
                Layout.fillWidth: true
                spacing: 10

                BusyIndicator {
                    Layout.preferredWidth: 32
                    Layout.preferredHeight: 32
                    running: appController.directory_scan_active
                }
                ColumnLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Label {
                        Layout.fillWidth: true
                        text: qsTr("Finding files and loading music in the background…")
                        font.bold: true
                        wrapMode: Text.Wrap
                    }
                    Label {
                        Layout.fillWidth: true
                        text: qsTr("%1 files scanned   •   %2 tracks added to queue")
                            .arg(appController.directory_scan_files_scanned)
                            .arg(appController.directory_scan_tracks_added)
                        color: root.palette.placeholderText
                    }
                }
            }

            Label {
                Layout.fillWidth: true
                text: appController.directory_scan_current_path
                color: root.palette.placeholderText
                // Paths clip at the edge rather than ending in "…".
                clip: true
                font.pixelSize: 11
            }

            Button {
                Layout.alignment: Qt.AlignRight
                text: qsTr("Cancel")
                icon.name: "dialog-cancel"
                enabled: appController.directory_scan_active
                onClicked: appController.cancel_directory_scan()
            }
        }
    }

    Dialog {
        id: treeDeleteConfirmDialog

        property var deletePaths: []

        function openFor(paths) {
            deletePaths = paths
            permanentCheckbox.checked = false
            open()
        }

        anchors.centerIn: parent
        width: Math.min(520, root.width - 48)
        modal: true
        title: qsTr("Delete Files")
        closePolicy: Popup.CloseOnEscape

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: permanentCheckbox.checked
                    ? qsTr("Permanently delete %n item(s)? This cannot be undone.", "", treeDeleteConfirmDialog.deletePaths.length)
                    : qsTr("Move %n item(s) to the system trash?", "", treeDeleteConfirmDialog.deletePaths.length)
                font.bold: true
                wrapMode: Text.WordWrap
            }
            ColumnLayout {
                Layout.fillWidth: true
                spacing: 2

                Repeater {
                    model: Math.min(6, treeDeleteConfirmDialog.deletePaths.length)

                    Label {
                        required property int index

                        Layout.fillWidth: true
                        text: treeDeleteConfirmDialog.deletePaths[index]
                        color: root.palette.placeholderText
                        font.pixelSize: 11
                        // Paths clip at the edge rather than ending in "…".
                        clip: true
                    }
                }
                Label {
                    Layout.fillWidth: true
                    visible: treeDeleteConfirmDialog.deletePaths.length > 6
                    text: qsTr("…and %1 more").arg(treeDeleteConfirmDialog.deletePaths.length - 6)
                    color: root.palette.placeholderText
                    font.pixelSize: 11
                }
            }
            CheckBox {
                id: permanentCheckbox

                text: qsTr("Delete permanently (cannot be undone)")
            }
            Label {
                Layout.fillWidth: true
                visible: !permanentCheckbox.checked
                text: qsTr("Trashed items can be restored from your file manager. Playlist entries for deleted files are removed as well.")
                color: root.palette.placeholderText
                font.pixelSize: 11
                wrapMode: Text.WordWrap
            }
        }

        footer: RowLayout {
            spacing: 8

            Item { Layout.fillWidth: true }
            Button {
                text: qsTr("Cancel")
                icon.name: "dialog-cancel"
                onClicked: treeDeleteConfirmDialog.reject()
            }
            Button {
                text: permanentCheckbox.checked ? qsTr("Delete Permanently") : qsTr("Move to Trash")
                icon.name: "edit-delete"
                onClicked: treeDeleteConfirmDialog.accept()
            }
        }

        onAccepted: {
            if (appController.start_tree_delete(
                    JSON.stringify(treeDeleteConfirmDialog.deletePaths),
                    permanentCheckbox.checked))
                treeDeleteDialog.open()
        }
    }

    Dialog {
        id: treeDeleteDialog

        anchors.centerIn: parent
        width: Math.min(520, root.width - 48)
        modal: true
        title: qsTr("Deleting Files")
        closePolicy: Popup.NoAutoClose

        contentItem: ColumnLayout {
            spacing: 10

            ProgressBar {
                Layout.fillWidth: true
                from: 0
                to: Math.max(1, appController.tree_delete_total)
                value: appController.tree_delete_done
                Accessible.name: qsTr("Delete progress")
            }
            Label {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                text: qsTr("%1 of %2").arg(appController.tree_delete_done).arg(appController.tree_delete_total)
                color: root.palette.placeholderText
            }
            Label {
                Layout.fillWidth: true
                text: appController.tree_delete_current_path
                color: root.palette.placeholderText
                // Paths clip at the edge rather than ending in "…".
                clip: true
                font.pixelSize: 11
            }
            Label {
                Layout.fillWidth: true
                visible: appController.tree_delete_error.length > 0
                text: appController.tree_delete_error
                wrapMode: Text.WordWrap
                font.pixelSize: 11
            }
            Button {
                Layout.alignment: Qt.AlignRight
                text: qsTr("Cancel")
                icon.name: "dialog-cancel"
                enabled: appController.tree_delete_active
                onClicked: appController.cancel_tree_delete()
            }
        }
    }
    // Every cover the sources offer for the playing song's album, rejected
    // ones included, to pick by hand: a game's box art on one tab, music
    // albums on the other, whatever the song's format.
    Dialog {
        id: coverChooser
        anchors.centerIn: parent
        width: Math.min(760, root.width - 48)
        height: Math.min(600, root.height - 48)
        modal: true
        title: qsTr("Choose a Cover")
        standardButtons: Dialog.Cancel
        // The tab the listener picked, -1 until they pick one.
        property int chosenTab: -1
        onOpened: {
            chosenTab = -1
            kindTabs.currentIndex = Qt.binding(() => coverChooser.tab)
            appController.find_cover_candidates()
        }
        readonly property var listing: {
            try { return JSON.parse(appController.cover_candidates_json) } catch (e) { return {} }
        }
        readonly property var all: listing.candidates || []
        // Opens on Game for game music's formats, Music otherwise, until
        // the listener picks a tab.
        readonly property int tab: chosenTab >= 0 ? chosenTab : (listing.game === false ? 1 : 0)
        readonly property var candidates: all.filter(candidate => candidate.kind === (tab === 0 ? "game" : "music"))

        header: Item {
            implicitHeight: titleLabel.implicitHeight + kindTabs.implicitHeight + 24
            Label {
                id: titleLabel
                x: 16; y: 12
                text: coverChooser.title
                font.bold: true
                font.pixelSize: 15
            }
            TabBar {
                id: kindTabs
                x: 12
                anchors.top: titleLabel.bottom
                anchors.topMargin: 8
                currentIndex: coverChooser.tab
                TabButton {
                    text: qsTr("Game")
                    width: implicitWidth
                    onClicked: coverChooser.chosenTab = 0
                }
                TabButton {
                    text: qsTr("Music")
                    width: implicitWidth
                    onClicked: coverChooser.chosenTab = 1
                }
            }
        }

        contentItem: Item {
            BusyIndicator {
                anchors.centerIn: parent
                running: appController.cover_candidates_loading
                visible: running
            }
            Label {
                anchors.centerIn: parent
                visible: !appController.cover_candidates_loading && coverChooser.candidates.length === 0
                text: qsTr("No covers found")
                color: root.mutedText
            }
            GridView {
                id: coverGrid
                anchors.fill: parent
                clip: true
                cellWidth: 150
                cellHeight: 182
                model: coverChooser.candidates
                ScrollBar.vertical: FadingScrollBar {}
                KineticWheelHandler {
                    view: coverGrid
                    orientation: Qt.Vertical
                }
                delegate: Item {
                    required property var modelData
                    width: coverGrid.cellWidth
                    height: coverGrid.cellHeight

                    Rectangle {
                        anchors.fill: parent
                        anchors.margins: 4
                        radius: 6
                        color: candidateHover.hovered ? root.palette.button : "transparent"

                        Image {
                            id: candidateImage
                            x: 6; y: 6
                            width: parent.width - 12
                            height: width
                            source: modelData.url
                            sourceSize.width: 260
                            sourceSize.height: 260
                            fillMode: Image.PreserveAspectFit
                            asynchronous: true
                            mipmap: true
                        }
                        BusyIndicator {
                            anchors.centerIn: candidateImage
                            width: 24; height: 24
                            running: candidateImage.status === Image.Loading
                            visible: running
                        }
                        Label {
                            anchors.left: parent.left
                            anchors.right: parent.right
                            anchors.top: candidateImage.bottom
                            anchors.margins: 6
                            text: modelData.source
                            font.pixelSize: 10
                            color: root.mutedText
                            elide: Text.ElideRight
                            horizontalAlignment: Text.AlignHCenter
                        }
                        HoverHandler { id: candidateHover }
                        ToolTip.visible: candidateHover.hovered && modelData.title.length > 0
                        ToolTip.delay: 500
                        ToolTip.text: modelData.title
                        MouseArea {
                            anchors.fill: parent
                            enabled: candidateImage.status === Image.Ready
                            cursorShape: Qt.PointingHandCursor
                            onClicked: {
                                appController.choose_cover(modelData.url)
                                coverChooser.close()
                            }
                        }
                    }
                }
            }
        }
    }


    Dialog {
        id: coverArtDialog

        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        height: Math.min(560, root.height - 48)
        modal: true
        title: playbackTitle.text.length > 0 ? playbackTitle.text : qsTr("Album cover")
        closePolicy: Popup.CloseOnEscape | Popup.CloseOnPressOutside

        contentItem: ColumnLayout {
            spacing: 10

            Image {
                Layout.fillWidth: true
                Layout.fillHeight: true
                source: appController.current_artwork_path.length > 0
                    ? "file://" + appController.current_artwork_path
                    : Qt.resolvedUrl("icons/kog.svg")
                fillMode: Image.PreserveAspectFit
                mipmap: true
                asynchronous: true
                cache: false
                Accessible.name: qsTr("Album cover enlarged")

                MouseArea {
                    anchors.fill: parent
                    onClicked: coverArtDialog.close()
                }
            }
            Label {
                Layout.fillWidth: true
                horizontalAlignment: Text.AlignHCenter
                visible: root.footer && root.footer.trackSubtitle && root.footer.trackSubtitle.length > 0
                text: root.footer && root.footer.trackSubtitle ? root.footer.trackSubtitle : ""
                color: root.palette.placeholderText
                font.pixelSize: 11
                elide: Text.ElideRight
            }
        }
    }

    Dialog {
        id: openUrlDialog

        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        modal: true
        title: qsTr("Add URL")
        standardButtons: Dialog.Ok | Dialog.Cancel
        closePolicy: Popup.CloseOnEscape
        function updateAcceptButton() {
            const button = standardButton(Dialog.Ok)
            if (button)
                button.enabled = urlField.acceptableInput
        }
        onOpened: {
            urlField.forceActiveFocus()
            urlField.selectAll()
            updateAcceptButton()
        }
        onAccepted: {
            appController.add_url(urlField.text.trim())
            urlField.text = ""
        }

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: qsTr("Enter an HTTP or HTTPS audio stream or HLS playlist URL.")
                wrapMode: Text.WordWrap
            }
            TextField {
                id: urlField

                Layout.fillWidth: true
                placeholderText: qsTr("https://example.com/music.m3u8")
                inputMethodHints: Qt.ImhUrlCharactersOnly | Qt.ImhNoPredictiveText
                validator: RegularExpressionValidator {
                    regularExpression: /^https?:\/\/\S+$/i
                }
                onTextChanged: openUrlDialog.updateAcceptButton()
                onAccepted: if (acceptableInput) openUrlDialog.accept()
            }
        }
    }

    Dialog {
        id: savePlaylistDialog

        // False saves the whole pane, true saves the current selection.
        property bool forSelection: false
        property string pendingText: ""

        function openFor(useSelection) {
            forSelection = useSelection
            pendingText = ""
            open()
        }
        function updateAcceptButton() {
            const button = standardButton(Dialog.Ok)
            if (button)
                button.enabled = nameField.text.trim().length > 0
        }

        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        modal: true
        title: forSelection ? qsTr("Save Selection as Playlist") : qsTr("Save Playlist")
        standardButtons: Dialog.Ok | Dialog.Cancel
        closePolicy: Popup.CloseOnEscape
        onOpened: {
            nameField.text = pendingText
            nameField.forceActiveFocus()
            nameField.selectAll()
            updateAcceptButton()
        }
        onAccepted: {
            if (savePlaylistDialog.forSelection)
                appController.save_selection_as_playlist(
                    root.selectedRows.join(","), nameField.text.trim())
            else
                appController.save_pane_as_playlist(nameField.text.trim())
            nameField.text = ""
        }

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: savePlaylistDialog.forSelection
                    ? qsTr("Name the new playlist. The selected rows are saved into it.")
                    : qsTr("Name the new playlist. It appears at the bottom of the playlists list.")
                wrapMode: Text.WordWrap
            }
            TextField {
                id: nameField

                Layout.fillWidth: true
                placeholderText: qsTr("Playlist name")
                maximumLength: 120
                selectByMouse: true
                onTextChanged: savePlaylistDialog.updateAcceptButton()
                onAccepted: if (text.trim().length > 0) savePlaylistDialog.accept()
            }
        }
    }

    Dialog {
        id: duplicatePlaylistDialog
        property int sourcePid: -1
        property string pendingText: ""

        function openFor(suggested) {
            sourcePid = root.playlistMenuPid
            pendingText = suggested
            open()
        }
        function updateAcceptButton() {
            const button = standardButton(Dialog.Ok)
            if (button)
                button.enabled = duplicateNameField.text.trim().length > 0
        }

        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        modal: true
        title: qsTr("Duplicate Playlist")
        standardButtons: Dialog.Ok | Dialog.Cancel
        closePolicy: Popup.CloseOnEscape
        onOpened: {
            duplicateNameField.text = pendingText
            duplicateNameField.forceActiveFocus()
            duplicateNameField.selectAll()
            updateAcceptButton()
        }
        onAccepted: {
            appController.duplicate_playlist(
                sourcePid, duplicateNameField.text.trim())
            duplicateNameField.text = ""
        }

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: qsTr("Name the duplicate. It appears at the bottom of the playlists list.")
                wrapMode: Text.WordWrap
            }
            TextField {
                id: duplicateNameField

                Layout.fillWidth: true
                placeholderText: qsTr("Playlist name")
                maximumLength: 120
                selectByMouse: true
                onTextChanged: duplicatePlaylistDialog.updateAcceptButton()
                onAccepted: if (text.trim().length > 0) duplicatePlaylistDialog.accept()
            }
        }
    }

    Dialog {
        id: clearHistoryConfirmDialog
        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        modal: true
        title: qsTr("Clear History")
        closePolicy: Popup.CloseOnEscape
        onAccepted: appController.clear_history()
        contentItem: Label {
            text: qsTr("Clear your listening history? The Home mixes learn what you like from it, so they start over.")
            wrapMode: Text.WordWrap
        }
        footer: RowLayout {
            spacing: 8
            Item { Layout.fillWidth: true }
            Button {
                text: qsTr("Cancel")
                icon.name: "dialog-cancel"
                onClicked: clearHistoryConfirmDialog.reject()
            }
            Button {
                text: qsTr("Clear")
                icon.name: "edit-clear-history"
                onClicked: clearHistoryConfirmDialog.accept()
            }
        }
    }

    Dialog {
        id: deletePlaylistConfirmDialog

        property var deleteIds: []

        function openFor(ids) {
            deleteIds = ids
            open()
        }

        anchors.centerIn: parent
        width: Math.min(480, root.width - 48)
        modal: true
        title: qsTr("Delete Playlists")
        closePolicy: Popup.CloseOnEscape
        onAccepted: {
            for (const pid of deleteIds)
                appController.delete_playlist(pid)
            deleteIds = []
        }

        contentItem: ColumnLayout {
            spacing: 10

            Label {
                Layout.fillWidth: true
                text: deletePlaylistConfirmDialog.deleteIds.length === 1
                    ? qsTr("Delete this playlist? Its songs stay in your library.")
                    : qsTr("Delete %n playlists? Their songs stay in your library.", "", deletePlaylistConfirmDialog.deleteIds.length)
                wrapMode: Text.WordWrap
            }
        }

        footer: RowLayout {
            spacing: 8

            Item { Layout.fillWidth: true }
            Button {
                text: qsTr("Cancel")
                icon.name: "dialog-cancel"
                onClicked: deletePlaylistConfirmDialog.reject()
            }
            Button {
                text: qsTr("Delete")
                icon.name: "edit-delete"
                onClicked: deletePlaylistConfirmDialog.accept()
            }
        }
    }


    Action {
        id: removeSelectedAction
        objectName: "editRemoveAction"
        text: qsTr("Remove Selected")
        icon.name: "edit-delete"
        shortcut: StandardKey.Delete
        enabled: root.playlistWorkspace.active === "queue" ? root.selectedRows.length > 0 : !!root.playlistWorkspace.actions.remove
        onTriggered: {
            if (root.playlistWorkspace.active === "queue") root.removeSelectedTracks()
            else appController.workspace_command(JSON.stringify({op:"remove"}))
        }
    }

    Action {
        id: selectAllAction
        objectName: "editSelectAllAction"
        text: qsTr("Select All")
        icon.name: "edit-select-all"
        shortcut: StandardKey.SelectAll
        enabled: root.playlistWorkspace.active === "queue" ? appController.playlist_count > 0 : !!root.playlistWorkspace.actions.select_all
        onTriggered: {
            if (root.playlistWorkspace.active !== "queue") { const editor = playlistEditors.active(); if (editor) editor.selectAll(); return }
            const rows = []
            for (let index = 0; index < appController.playlist_count; ++index)
                rows.push(index)
            root.setPlaylistSelection(rows, rows[0], rows[0])
        }
    }

    Action {
        id: savePlaylistAction
        text: qsTr("Save As…")
        icon.name: "document-save-as"
        shortcut: StandardKey.Save
        enabled: appController.playlist_count > 0 && root.playlistWorkspace.active === "queue"
        onTriggered: appController.save_playlist()
    }

    Action {
        id: saveSelectionAction
        text: qsTr("Save Selection As…")
        icon.name: "document-save-as"
        enabled: root.playlistWorkspace.active === "queue" && root.selectedRows.length > 0
        onTriggered: appController.save_playlist_selection(
            root.selectedRows.join(","))
    }

    Action {
        id: importPlaylistsAction
        text: qsTr("Import Playlists…")
        icon.name: "document-import"
        onTriggered: appController.import_playlists()
    }

    Action {
        id: editTagsAction
        text: qsTr("Edit Tags…")
        icon.name: "document-edit"
        shortcut: "Ctrl+Shift+E"
        enabled: root.playlistWorkspace.active === "queue" && root.selectedRows.length > 0
        onTriggered: tagEditor.openForRows(root.selectedRows)
    }

    Action {
        id: toggleQueueAction
        text: root.selectedQueueState === "all"
            ? qsTr("Remove from Queue")
            : (root.selectedQueueState === "mixed"
                ? qsTr("Toggle Queue")
                : qsTr("Add to Queue"))
        icon.name: root.selectedQueueState === "all"
            ? "list-remove"
            : "list-add"
        enabled: root.playlistWorkspace.active === "queue" && root.selectedRows.length > 0
        onTriggered: appController.toggle_queue(root.selectedRows.join(","))
    }

    Action {
        id: stopAfterSelectionAction
        text: root.selectedStopAfterState === "all"
            ? qsTr("Clear Stop After")
            : (root.selectedStopAfterState === "mixed"
                ? qsTr("Toggle Stop After")
                : qsTr("Stop After Selection"))
        icon.name: "media-playback-stop"
        enabled: root.playlistWorkspace.active === "queue" && root.selectedRows.length > 0
        onTriggered: appController.toggle_stop_after(root.selectedRows.join(","))
    }

    Action {
        id: clearQueueAction
        text: qsTr("Clear Queue")
        icon.name: "edit-clear-list"
        enabled: appController.queue_count > 0
        onTriggered: appController.clear_queue()
    }

    Action {
        id: clearPlaylistAction
        objectName: "editClearAction"
        text: root.playlistWorkspace.active === "queue" ? qsTr("Clear Play Queue") : qsTr("Clear Playlist")
        icon.name: "edit-clear-list"
        enabled: !!root.playlistWorkspace.actions.clear
        onTriggered: {
            appController.workspace_command(JSON.stringify({op: "clear"}))
        }
    }

    Action {
        id: undoQueueAppendAction
        objectName: "editUndoAction"
        text: qsTr("Undo")
        icon.name: "edit-undo"
        shortcut: StandardKey.Undo
        enabled: !!root.playlistWorkspace.actions.undo
        onTriggered: appController.workspace_command(JSON.stringify({op: "undo"}))
    }
    Shortcut {
        id: moveUpShortcut
        sequence: "Alt+Up"
        enabled: !!root.playlistWorkspace.actions.move_up
        onActivated: appController.workspace_command(JSON.stringify({op:"nudge", delta:-1}))
    }
    Shortcut {
        id: moveDownShortcut
        sequence: "Alt+Down"
        enabled: !!root.playlistWorkspace.actions.move_down
        onActivated: appController.workspace_command(JSON.stringify({op:"nudge", delta:1}))
    }
    Action {
        id: redoQueueAppendAction
        objectName: "editRedoAction"
        text: qsTr("Redo")
        icon.name: "edit-redo"
        shortcut: StandardKey.Redo
        enabled: !!root.playlistWorkspace.actions.redo
        onTriggered: appController.workspace_command(JSON.stringify({op: "redo"}))
    }

    KogMenu {
        id: playlistContextMenu
        KogMenuItem {
            text: qsTr("Play")
            icon.name: "media-playback-start"
            enabled: root.selectedRow >= 0
            onTriggered: appController.play_index(root.selectedRow)
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Show in File Tree")
            icon.name: "folder-open"
            enabled: root.selectedRow >= 0
            onTriggered: root.showInFileTree(
                String(appController.track_value_at(root.selectedRow, "path")))
        }
        KogMenuItem {
            action: toggleQueueAction
            text: toggleQueueAction.text
            icon.name: toggleQueueAction.icon.name
            enabled: toggleQueueAction.enabled
            onTriggered: toggleQueueAction.trigger()
        }
        KogMenuItem {
            action: stopAfterSelectionAction
            text: stopAfterSelectionAction.text
            icon.name: stopAfterSelectionAction.icon.name
            enabled: stopAfterSelectionAction.enabled
            onTriggered: stopAfterSelectionAction.trigger()
        }
        KogMenuItem {
            action: removeSelectedAction
            text: removeSelectedAction.text
            icon.name: "edit-delete"
            enabled: removeSelectedAction.enabled
            onTriggered: removeSelectedAction.trigger()
        }
        KogMenuItem {
            action: undoQueueAppendAction
            text: undoQueueAppendAction.text
            icon.name: undoQueueAppendAction.icon.name
            enabled: undoQueueAppendAction.enabled
            onTriggered: undoQueueAppendAction.trigger()
        }
        KogMenuItem {
            action: redoQueueAppendAction
            text: redoQueueAppendAction.text
            icon.name: redoQueueAppendAction.icon.name
            enabled: redoQueueAppendAction.enabled
            onTriggered: redoQueueAppendAction.trigger()
        }
        KogMenuSeparator {}
        KogMenuItem {
            action: saveSelectionAction
            text: saveSelectionAction.text
            icon.name: saveSelectionAction.icon.name
            enabled: saveSelectionAction.enabled
            onTriggered: saveSelectionAction.trigger()
        }
        KogMenuItem {
            action: importPlaylistsAction
            text: importPlaylistsAction.text
            icon.name: importPlaylistsAction.icon.name
            enabled: importPlaylistsAction.enabled
            onTriggered: importPlaylistsAction.trigger()
        }
        KogMenuItem {
            action: editTagsAction
            text: editTagsAction.text
            icon.name: editTagsAction.icon.name
            enabled: editTagsAction.enabled
            onTriggered: editTagsAction.trigger()
        }
        KogMenuItem {
            readonly property var offline: playlistContextMenu.visible && root.selectedRows.length > 0
                ? JSON.parse(appController.offline_rows(root.selectedRows.join(","))) : ({ remote: 0, saved: 0 })
            text: offline.saved > 0 && offline.saved === offline.remote ? qsTr("Remove Offline Copy") : qsTr("Download for Offline")
            icon.name: offline.saved > 0 && offline.saved === offline.remote ? "edit-delete" : "download"
            visible: offline.remote > 0
            height: visible ? implicitHeight : 0
            onTriggered: {
                if (offline.saved > 0 && offline.saved === offline.remote) {
                    appController.remove_offline(root.selectedRows.join(","))
                } else {
                    appController.download_offline(root.selectedRows.join(","))
                    offlineTimer.start()
                }
            }
        }
        KogMenuItem {
            text: qsTr("Export…")
            icon.name: "document-export"
            enabled: root.playlistWorkspace.active === "queue" && root.selectedRows.length > 0
            onTriggered: exportDialog.openFor(root.selectedRows)
        }
        KogMenuItem {
            text: qsTr("Blacklist Song")
            icon.name: "list-remove"
            enabled: root.selectedRows.length > 0
            onTriggered: appController.blacklist_pane_selection(
                root.selectedRows.join(","), false)
        }
        KogMenuItem {
            text: qsTr("Blacklist Folder")
            icon.name: "edit-delete"
            enabled: root.selectedRows.length > 0
            onTriggered: appController.blacklist_pane_selection(
                root.selectedRows.join(","), true)
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Select All")
            icon.name: "edit-select-all"
            enabled: appController.playlist_count > 0
            onTriggered: selectAllAction.trigger()
        }
        KogMenuItem {
            action: clearPlaylistAction
            text: clearPlaylistAction.text
            icon.name: clearPlaylistAction.icon.name
            enabled: clearPlaylistAction.enabled
            onTriggered: clearPlaylistAction.trigger()
        }
    }

    KogMenu {
        id: treeContextMenu

        KogMenuItem {
            text: qsTr("Use as Tree Root")
            icon.name: "folder-open"
            enabled: root.treeSelectedPaths.length <= 1
                && fileTreeModel.is_path_directory(root.treeContextPath)
            onTriggered: root.useTreeRoot(root.treeContextPath)
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Add to Playlist")
            icon.name: "list-add"
            onTriggered: root.addTreeSelection(root.treeContextPath, false)
        }
        KogMenuItem {
            text: qsTr("Blacklist Song")
            icon.name: "list-remove"
            enabled: !fileTreeModel.is_path_directory(root.treeContextPath)
            onTriggered: appController.blacklist_tree_paths(
                JSON.stringify(root.selectedTreePathsFor(root.treeContextPath)), false)
        }
        KogMenuItem {
            text: qsTr("Blacklist Folder")
            icon.name: "edit-delete"
            enabled: fileTreeModel.is_path_directory(root.treeContextPath)
            onTriggered: appController.blacklist_tree_paths(
                JSON.stringify(root.selectedTreePathsFor(root.treeContextPath)), true)
        }
        KogMenuItem {
            text: qsTr("Delete…")
            icon.name: "edit-delete"
            enabled: root.treeSelectedPaths.length > 0
            onTriggered: {
                const paths = root.selectedTreePathsFor(root.treeContextPath)
                    .filter(path => path.length > 0)
                if (paths.length > 0)
                    treeDeleteConfirmDialog.openFor(paths)
            }
        }
    }

    KogMenu {
        id: playlistMenu

        KogMenuItem {
            objectName: "openPlaylistTabMenuItem"
            text: qsTr("Open in Tab")
            icon.name: "tab-new"
            onTriggered: root.openSelectedPlaylists()
        }
        KogMenuItem {
            objectName: "appendPlaylistMenuItem"
            text: root.appendPlaylistLabel
            icon.name: "list-add"
            enabled: root.canAppendToTab(root.playlistWorkspace.active)
            onTriggered: root.appendPlaylists(root.orderedSelectedPlaylistIds(), root.playlistWorkspace.active)
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Play")
            icon.name: "media-playback-start"
            onTriggered: {
                const ids = root.orderedSelectedPlaylistIds()
                for (let index = 0; index < ids.length; ++index)
                    appController.enqueue_playlist(ids[index], index === ids.length - 1)
            }
        }
        KogMenuItem {
            text: qsTr("Replace Play Queue")
            icon.name: "document-open"
            onTriggered: appController.load_playlist_into_pane(root.playlistMenuPid)
        }
        KogMenuItem {
            text: qsTr("Clear History")
            icon.name: "edit-clear-history"
            visible: root.playlistMenuPid === -9000
            height: visible ? implicitHeight : 0
            onTriggered: clearHistoryConfirmDialog.open()
        }
        KogMenuItem {
            text: qsTr("Remove Missing Files")
            icon.name: "edit-clear"
            enabled: root.playlistMenuPid > 0
            onTriggered: appController.prune_missing_playlist_entries(root.playlistMenuPid)
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Rename")
            icon.name: "edit-rename"
            enabled: root.playlistMenuPid > 0
            onTriggered: root.renamingPlaylistId = root.playlistMenuPid
        }
        KogMenuItem {
            text: qsTr("Duplicate")
            icon.name: "edit-copy"
            enabled: root.playlistMenuPid > 0
            onTriggered: {
                const row = root.playlistsModelItems()
                    .find(item => item.pid === root.playlistMenuPid)
                duplicatePlaylistDialog.openFor(
                    row ? row.name + qsTr(" copy") : "")
            }
        }
        KogMenuItem {
            text: qsTr("Export as m3u…")
            icon.name: "document-save-as"
            onTriggered: appController.export_playlist(root.playlistMenuPid)
        }
        KogMenuItem {
            text: qsTr("Import Playlists…")
            icon.name: "document-open"
            onTriggered: appController.import_playlists()
        }
        KogMenuSeparator {}
        KogMenuItem {
            text: qsTr("Delete…")
            icon.name: "edit-delete"
            enabled: root.playlistMenuPid > 0
            onTriggered: {
                const ids = root.orderedSelectedPlaylistIds()
                    .filter(pid => pid > 0)
                if (ids.length > 0)
                    deletePlaylistConfirmDialog.openFor(ids)
                else if (root.playlistMenuPid > 0)
                    deletePlaylistConfirmDialog.openFor([root.playlistMenuPid])
            }
        }
    }

    // The app's menus: one model shown both in the desktop's global menu bar
    // (GlobalMenuBar, every top-level player window below) and in the
    // toolbar's ☰ button (AppMenu). Items with keys trigger these Actions,
    // whose shortcuts are the keys; the model only shows them.
    Action { id: addFilesAction; text: qsTr("Add Files…"); icon.name: "document-open"; shortcut: StandardKey.Open; onTriggered: appController.open_audio_files() }
    Action { id: addUrlAction; text: qsTr("Add URL…"); icon.name: "network-connect"; shortcut: "Ctrl+Shift+O"; onTriggered: openUrlDialog.open() }
    Action {
        id: editClearSelection
        objectName: "editClearSelection"
        text: qsTr("Clear Selection")
        icon.name: "edit-select-none"
        enabled: !!root.playlistWorkspace.actions.clear_selection
        onTriggered: appController.workspace_command(JSON.stringify({op:"selection", command:{op:"clear"}}))
    }
    Action {
        id: editMoveUp
        objectName: "editMoveUp"
        text: qsTr("Move Up")
        icon.name: "go-up"
        enabled: moveUpShortcut.enabled
        onTriggered: moveUpShortcut.activated()
    }
    Action {
        id: editMoveDown
        objectName: "editMoveDown"
        text: qsTr("Move Down")
        icon.name: "go-down"
        enabled: moveDownShortcut.enabled
        onTriggered: moveDownShortcut.activated()
    }
    Action {
        id: editSaveAction
        objectName: "editSaveAction"
        text: qsTr("Save Changes")
        icon.name: "document-save"
        shortcut: StandardKey.Save
        enabled: root.playlistWorkspace.active !== "queue" && !!root.playlistWorkspace.actions.save
        onTriggered: appController.workspace_command(JSON.stringify({op:"save"}))
    }
    Action {
        id: editReload
        objectName: "editReload"
        text: qsTr("Reload Saved Playlist")
        icon.name: "view-refresh"
        enabled: !!root.playlistWorkspace.actions.reload
        onTriggered: appController.workspace_command(JSON.stringify({op:"reload"}))
    }
    Action {
        id: showFileTreeAction
        text: qsTr("Show File Tree")
        icon.name: "sidebar-show-symbolic"
        shortcut: "Ctrl+D"
        checkable: true
        checked: root.sidebarVisible
        onTriggered: root.toggleSidebar()
    }
    Action { id: infoInspectorAction; text: qsTr("Show Info Inspector"); icon.name: "dialog-information"; shortcut: "Ctrl+I"; onTriggered: infoInspector.show() }
    Action { id: equalizerAction; text: qsTr("Show Equalizer"); icon.name: "view-media-equalizer"; shortcut: "Ctrl+E"; onTriggered: equalizerWindow.visible ? equalizerWindow.hide() : equalizerWindow.show() }
    Action { id: lyricsAction; text: qsTr("Show Lyrics"); icon.name: "view-media-lyrics"; shortcut: "Ctrl+Shift+L"; onTriggered: lyricsWindow.show() }
    Action { id: miniPlayerAction; text: qsTr("Show Mini Player"); icon.name: "view-restore"; shortcut: "Ctrl+Shift+M"; onTriggered: root.showMiniPlayer() }
    Action { id: visualizerAction; text: qsTr("Visualizer"); icon.name: "view-media-visualization"; shortcut: "Ctrl+Shift+V"; onTriggered: visualizerWindow.visible ? visualizerWindow.hide() : visualizerWindow.show() }
    Action { id: channelKeysTrackerAction; text: qsTr("Channel Keyboards + Tracker"); icon.name: "object-columns"; shortcut: "Ctrl+Shift+I"; onTriggered: channelInspector.visible && channelInspector.mode === 2 ? channelInspector.hide() : channelInspector.showMode(2) }
    Action { id: playPauseAction; text: qsTr("Play/Pause"); icon.name: "media-playback-start"; shortcut: "Space"; onTriggered: appController.play_pause() }
    Action { id: stopAction; text: qsTr("Stop"); icon.name: "media-playback-stop"; shortcut: "Ctrl+."; onTriggered: appController.stop() }
    Action { id: previousAction; text: qsTr("Previous"); icon.name: "media-skip-backward"; shortcut: "Ctrl+Left"; onTriggered: appController.previous() }
    Action { id: nextAction; text: qsTr("Next"); icon.name: "media-skip-forward"; shortcut: "Ctrl+Right"; onTriggered: appController.next() }
    Action { id: preferencesAction; text: qsTr("Preferences…"); icon.name: "configure"; shortcut: "Ctrl+,"; onTriggered: preferences.show() }
    Action { id: quitAction; text: qsTr("Quit Kog"); icon.name: "application-exit"; shortcut: StandardKey.Quit; onTriggered: root.quitKog() }

    // A menu item from an Action: its text, state and icon follow it.
    function menuItemFor(id, action, shortcut) {
        return { id: id, text: action.text, enabled: action.enabled, shortcut: shortcut || "",
                 icon: action.icon.name, checkable: action.checkable, checked: action.checked }
    }
    function menuChoice(id, text, icon, checked, enabled) {
        return { id: id, text: text, icon: icon, checkable: true, checked: checked, enabled: enabled !== false }
    }
    readonly property var menuActions: ({
        "file.addFiles": addFilesAction, "file.addUrl": addUrlAction,
        "file.saveAs": savePlaylistAction, "file.saveSelection": saveSelectionAction,
        "file.importPlaylists": importPlaylistsAction,
        "edit.undo": undoQueueAppendAction, "edit.redo": redoQueueAppendAction,
        "edit.selectAll": selectAllAction, "edit.clearSelection": editClearSelection,
        "edit.remove": removeSelectedAction, "edit.clear": clearPlaylistAction,
        "edit.moveUp": editMoveUp, "edit.moveDown": editMoveDown, "edit.tags": editTagsAction,
        "edit.save": editSaveAction, "edit.reload": editReload,
        "view.fileTree": showFileTreeAction, "view.info": infoInspectorAction,
        "view.equalizer": equalizerAction, "view.lyrics": lyricsAction,
        "view.miniPlayer": miniPlayerAction, "view.visualizer": visualizerAction,
        "view.channelKeysTracker": channelKeysTrackerAction,
        "play.playPause": playPauseAction, "play.stop": stopAction,
        "play.previous": previousAction, "play.next": nextAction,
        "play.toggleQueue": toggleQueueAction, "play.stopAfter": stopAfterSelectionAction,
        "play.clearQueue": clearQueueAction,
        "kog.preferences": preferencesAction, "kog.quit": quitAction
    })
    readonly property var menuModel: {
        const workspace = root.playlistWorkspace
        const actions = workspace.actions || {}
        const playing = appController.playback_state === "playing"
        const maximized = root.visibility === Window.Maximized
        const tabs = (workspace.tabs || []).map(tab => menuChoice("view.tab:" + tab.key,
            tab.key === "queue" ? qsTr("Play Queue") : tab.name,
            tab.key === "queue" ? "media-playlist-play" : "view-media-playlist", tab.key === workspace.active))
        return [
            // (In the ☰: File's items first, Edit/View/Playback, then these
            // at the bottom as the hamburger menu had them; no Window/Help.)
            { title: qsTr("Kog"), icon: "applications-multimedia", items: [
                { id: "kog.about", text: qsTr("About Kog…"), icon: "help-about", shortcut: "F1" },
                { separator: true, inWindow: false },
                menuItemFor("kog.preferences", preferencesAction, "Ctrl+,"),
                { separator: true, inWindow: false },
                menuItemFor("kog.quit", quitAction, "Ctrl+Q")
            ] },
            { title: qsTr("File"), icon: "folder-music", inline: true, items: [
                menuItemFor("file.addFiles", addFilesAction, "Ctrl+O"),
                menuItemFor("file.addUrl", addUrlAction, "Ctrl+Shift+O"),
                { id: "file.connect", text: qsTr("Connect to Server…"), icon: "network-server" },
                { id: "file.musicFolder", text: qsTr("Choose Music Folder…"), icon: "folder-open" },
                { separator: true },
                menuItemFor("file.saveAs", savePlaylistAction, "Ctrl+S"),
                menuItemFor("file.saveSelection", saveSelectionAction),
                menuItemFor("file.importPlaylists", importPlaylistsAction)
            ] },
            { title: qsTr("Edit"), icon: "document-edit", items: [
                menuItemFor("edit.undo", undoQueueAppendAction, "Ctrl+Z"),
                menuItemFor("edit.redo", redoQueueAppendAction, "Ctrl+Shift+Z"),
                { separator: true },
                { id: "edit.search", text: qsTr("Search Playlist"), icon: "edit-find" },
                menuItemFor("edit.selectAll", selectAllAction, "Ctrl+A"),
                menuItemFor("edit.clearSelection", editClearSelection),
                menuItemFor("edit.remove", removeSelectedAction, "Del"),
                menuItemFor("edit.clear", clearPlaylistAction),
                menuItemFor("edit.moveUp", editMoveUp, "Alt+Up"),
                menuItemFor("edit.moveDown", editMoveDown, "Alt+Down"),
                menuItemFor("edit.tags", editTagsAction, "Ctrl+Shift+E"),
                { separator: true },
                menuItemFor("edit.save", editSaveAction, "Ctrl+S"),
                menuItemFor("edit.reload", editReload),
                { id: "edit.addPlayQueue", text: qsTr("Add Play Queue"), icon: "media-playlist-append", enabled: !!actions.add_play_queue },
                { id: "edit.addQueueSelection", text: qsTr("Add Queue Selection"), icon: "list-add", enabled: !!actions.add_queue_selection }
            ] },
            { title: qsTr("View"), icon: "view-visible", items: tabs.concat([
                { separator: true },
                menuChoice("view.mode.list", qsTr("Show as List"), "view-list-details", root.playlistViewMode === "list"),
                menuChoice("view.mode.rows", qsTr("Show as Rows"), "object-rows", root.playlistViewMode === "rows"),
                menuChoice("view.mode.grid", qsTr("Show as Cover Grid"), "view-grid", root.playlistViewMode === "grid"),
                menuChoice("view.mode.flow", qsTr("Show as Cover Flow"), "view-media-album-cover", root.playlistViewMode === "flow"),
                { separator: true },
                menuItemFor("view.fileTree", showFileTreeAction, "Ctrl+D"),
                { id: "view.refreshTree", text: qsTr("Refresh File Tree"), icon: "view-refresh", shortcut: "F5", enabled: root.sidebarVisible },
                menuItemFor("view.info", infoInspectorAction, "Ctrl+I"),
                menuItemFor("view.equalizer", equalizerAction, "Ctrl+E"),
                menuItemFor("view.lyrics", lyricsAction, "Ctrl+Shift+L"),
                menuItemFor("view.miniPlayer", miniPlayerAction, "Ctrl+Shift+M"),
                { id: "view.skins", text: qsTr("Winamp Skins…"), icon: "preferences-desktop-theme" },
                // The same choice as Preferences > General > Appearance.
                { id: "view.colors", text: qsTr("Colors"), icon: "color-management", items: [
                    menuChoice("view.colors.system", qsTr("Follow the System"), "computer", KogAppearance.mode === "system"),
                    menuChoice("view.colors.light", qsTr("Light"), "brightness-high", KogAppearance.mode === "light"),
                    menuChoice("view.colors.dark", qsTr("Dark"), "brightness-low", KogAppearance.mode === "dark")
                ] },
                menuItemFor("view.visualizer", visualizerAction, "Ctrl+Shift+V"),
                { separator: true },
                // Each Channel Inspector view has its own entry.
                menuItemFor("view.channelKeysTracker", channelKeysTrackerAction, "Ctrl+Shift+I"),
                { id: "view.channelKeys", text: qsTr("Channel Keyboards"), icon: "input-keyboard" },
                { id: "view.channelTracker", text: qsTr("Channel Tracker"), icon: "view-list-text" },
                { id: "view.mml", text: qsTr("MML Score"), icon: "text-x-generic" },
                { id: "view.pianoRoll", text: qsTr("Piano Roll"), icon: "audio-midi" }
            ]) },
            { title: qsTr("Playback"), icon: "media-playback-start", items: [
                { id: "play.playPause", text: playing ? qsTr("Pause") : qsTr("Play"),
                  icon: playing ? "media-playback-pause" : "media-playback-start",
                  shortcut: "Space", enabled: root.transportReady },
                { id: "play.stop", text: qsTr("Stop"), icon: "media-playback-stop", shortcut: "Ctrl+.", enabled: root.hasLoadedTrack },
                { separator: true },
                { id: "play.previous", text: qsTr("Previous"), icon: "media-skip-backward", shortcut: "Ctrl+Left", enabled: root.playableCount > 0 },
                { id: "play.next", text: qsTr("Next"), icon: "media-skip-forward", shortcut: "Ctrl+Right", enabled: root.playableCount > 0 || appController.radio_active },
                { separator: true },
                { id: "play.shuffle", text: qsTr("Shuffle"), icon: "media-playlist-shuffle", items: [
                    menuChoice("play.shuffle.off", qsTr("Off"), "media-playlist-normal", appController.shuffle_mode === "off"),
                    menuChoice("play.shuffle.albums", qsTr("Albums"), "media-random-albums-amarok", appController.shuffle_mode === "albums"),
                    menuChoice("play.shuffle.all", qsTr("All Tracks"), "media-random-tracks-amarok", appController.shuffle_mode === "all"),
                    menuChoice("play.shuffle.spread", qsTr("All Tracks, Albums Spread Apart"), "distribute-horizontal", appController.shuffle_mode === "spread")
                ] },
                { id: "play.repeat", text: qsTr("Repeat"), icon: "media-playlist-repeat", items: [
                    menuChoice("play.repeat.off", qsTr("Off"), "media-repeat-none", appController.repeat_mode === "off"),
                    menuChoice("play.repeat.one", qsTr("One Track"), "media-repeat-single", appController.repeat_mode === "one"),
                    menuChoice("play.repeat.album", qsTr("Album"), "media-repeat-album-amarok", appController.repeat_mode === "album"),
                    menuChoice("play.repeat.all", qsTr("All Tracks"), "media-repeat-all", appController.repeat_mode === "all")
                ] },
                { id: "play.reshuffle", text: qsTr("Reshuffle Radio"), icon: "view-refresh", enabled: appController.radio_active },
                { separator: true },
                menuItemFor("play.toggleQueue", toggleQueueAction),
                menuItemFor("play.stopAfter", stopAfterSelectionAction),
                menuItemFor("play.clearQueue", clearQueueAction),
                { separator: true },
                { id: "play.notification", text: qsTr("Show Now Playing Notification"), icon: "notifications", enabled: root.hasLoadedTrack }
            ] },
            { title: qsTr("Window"), icon: "window", inWindow: false, items: [
                { id: "window.minimize", text: qsTr("Minimize"), icon: "window-minimize" },
                { id: "window.maximize", text: maximized ? qsTr("Restore") : qsTr("Maximize"),
                  icon: maximized ? "window-restore" : "window-maximize" },
                { separator: true },
                { id: "window.close", text: qsTr("Close Window"), icon: "window-close" }
            ] },
            { title: qsTr("Help"), icon: "help-about", inWindow: false, items: [
                { id: "help.mml", text: qsTr("MML Guide"), icon: "help-about" },
                { id: "help.about", text: qsTr("About Kog…"), icon: "help-about", shortcut: "F1" }
            ] }
        ]
    }
    // `target` is the window whose menu was used (Window menu items act on it).
    function menuAction(id, target) {
        const action = menuActions[id]
        if (action) {
            action.trigger()
            return
        }
        const win = target || root
        if (id.startsWith("view.tab:")) {
            appController.workspace_command(JSON.stringify({op: "focus", key: id.slice(9)}))
            return
        }
        if (id.startsWith("view.mode.")) {
            root.setPlaylistViewMode(id.slice(10))
            return
        }
        if (id.startsWith("view.colors.")) {
            KogAppearance.mode = id.slice(12)
            return
        }
        if (id.startsWith("play.shuffle.")) {
            appController.select_shuffle_mode(id.slice(13))
            return
        }
        if (id.startsWith("play.repeat.")) {
            appController.select_repeat_mode(id.slice(12))
            return
        }
        switch (id) {
        case "kog.about": case "help.about": aboutKog.open(); break
        case "file.connect":
            remoteBrowser.show()
            remoteBrowser.raise()
            remoteBrowser.requestActivate()
            break
        case "file.musicFolder": root.chooseMusicFolder(); break
        case "edit.search":
            if (!root.visible) root.showFromTray()
            searchField.forceActiveFocus()
            searchField.selectAll()
            break
        case "edit.addPlayQueue": appController.workspace_add_queue_selection("all"); break
        case "edit.addQueueSelection": appController.workspace_add_queue_selection(root.selectedRows.join(",")); break
        case "view.refreshTree": fileTreeModel.refresh_tree(); break
        case "view.skins": skinBrowser.show(); break
        case "view.channelKeys": channelInspector.showMode(0); break
        case "view.channelTracker": channelInspector.showMode(1); break
        case "view.mml": channelInspector.showMode(3); break
        case "view.pianoRoll": channelInspector.showMode(4); break
        case "play.reshuffle": appController.reshuffle_radio(); break
        case "play.notification": appController.show_now_playing_notification(); break
        case "window.minimize": win.showMinimized(); break
        case "window.maximize": win.visibility === Window.Maximized ? win.showNormal() : win.showMaximized(); break
        case "window.close": win.close(); break
        case "help.mml":
            channelInspector.guide.show()
            channelInspector.guide.raise()
            channelInspector.guide.requestActivate()
            break
        }
    }

    // The menus in the global menu bar of each top-level window (dialogs
    // keep the last one). A window's surface exists only while it is shown,
    // so the menu is announced again each time it appears.
    component WindowMenu: GlobalMenuBar {
        id: windowMenu
        model: root.menuModel
        onTriggered: id => root.menuAction(id, windowMenu.window)
        readonly property Connections shown: Connections {
            target: windowMenu.window
            function onVisibleChanged() {
                if (windowMenu.window && windowMenu.window.visible) Qt.callLater(windowMenu.attach)
            }
        }
    }
    WindowMenu { window: root }
    WindowMenu { window: miniPlayer }
    WindowMenu { window: classicPlayer }
    WindowMenu { window: modernLoader.item }
    WindowMenu { window: equalizerWindow }
    WindowMenu { window: lyricsWindow }
    WindowMenu { window: infoInspector }
    WindowMenu { window: visualizerWindow }
    WindowMenu { window: channelInspector }
    WindowMenu { window: skinBrowser }
    WindowMenu { window: remoteBrowser }

    // The same menus in the window, from the toolbar's ☰ button.
    AppMenu {
        id: appMenu
        objectName: "applicationMenu"
        model: root.menuModel
        onTriggered: id => root.menuAction(id, root)
        appMenuAtEnd: true
        // Grove's glass look in Kog's colours, drawn inside the window: a
        // separate popup window gets another scale from arbor at 4/3 (and
        // its submenus opened on top of the menu there).
        accent: root.palette.highlight
        dark: root.baseLuminance < 0.5
        popupType: Popup.Item
    }

    header: ToolBar {
        id: mainToolbar
        // A thousandth of a pixel right and down: at a 130% display scale,
        // text that starts exactly on a half device pixel has each glyph
        // rounded on its own, so round letters drop a pixel and digits jam
        // together (a 7 against its 9). build.rs checks this stays.
        transform: Translate { x: 0.001; y: 0.001 }

        implicitHeight: 48
        padding: 5
        // The window buttons sit right at the window's edge, as native
        // title bars place them.
        rightPadding: root.useMacWindowControls ? 5 : 0
        palette.window: root.toolbarSurface
        palette.button: root.toolbarSurface
        palette.windowText: root.palette.text
        palette.buttonText: root.palette.text

        background: Rectangle {
            color: root.toolbarSurface
            border.width: 0

            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.bottom: parent.bottom
                height: 1
                color: root.palette.mid
            }
        }

        RowLayout {
            anchors.fill: parent
            // macOS puts the first traffic light about 13 px from the edge.
            anchors.leftMargin: root.useMacWindowControls ? 3 : 12
            anchors.rightMargin: root.useMacWindowControls ? 12 : 0
            spacing: 2

            RowLayout {
                visible: root.useMacWindowControls
                Layout.leftMargin: 5
                Layout.rightMargin: 6
                spacing: 7

                WindowButton {
                    buttonColor: "#ff5f57"
                    symbol: "×"
                    ToolTip.text: qsTr("Close")
                    onClicked: root.close()
                }
                WindowButton {
                    buttonColor: "#febc2e"
                    symbol: "−"
                    ToolTip.text: qsTr("Minimize")
                    onClicked: root.showMinimized()
                }
                WindowButton {
                    buttonColor: "#28c840"
                    symbol: root.visibility === Window.Maximized ? "−" : "+"
                    ToolTip.text: root.visibility === Window.Maximized
                        ? qsTr("Restore")
                        : qsTr("Maximize")
                    onClicked: root.visibility === Window.Maximized
                        ? root.showNormal()
                        : root.showMaximized()
                }
            }

            Item {
                Layout.preferredWidth: 34
                Layout.preferredHeight: 34
                Layout.alignment: Qt.AlignVCenter
                Accessible.name: qsTr("Kog")
                Accessible.role: Accessible.Button

                Image {
                    anchors.centerIn: parent
                    width: 28
                    height: 28
                    source: Qt.resolvedUrl("icons/kog.svg")
                    sourceSize.width: 56
                    sourceSize.height: 56
                    fillMode: Image.PreserveAspectFit
                    mipmap: true
                }

                MouseArea {
                    anchors.fill: parent
                    hoverEnabled: true
                    cursorShape: Qt.PointingHandCursor
                    Accessible.name: qsTr("About Kog")
                    Accessible.role: Accessible.Button
                    ToolTip.visible: containsMouse
                    ToolTip.text: qsTr("About Kog")
                    onClicked: aboutKog.open()
                }
            }
            Label {
                Layout.alignment: Qt.AlignVCenter
                Layout.rightMargin: 6
                text: "Kog"
                font.pixelSize: 17
                font.weight: Font.DemiBold
                color: root.palette.text
                Accessible.ignored: true
            }
            MacMenuButton {
                id: hamburgerButton
                dark: root.baseLuminance < 0.5
                fg: root.palette.text
                menu: appMenu
                tip: qsTr("Kog menu")
            }
            ToolbarButton {
                id: sidebarToggleButton
                objectName: "sidebarToggleButton"
                Layout.preferredWidth: 34
                Layout.preferredHeight: 34
                iconName: "sidebar-show-symbolic"
                checkable: true
                checked: root.sidebarVisible
                toolTip: root.sidebarVisible ? qsTr("Hide Sidebar") : qsTr("Show Sidebar")
                onClicked: {
                    root.toggleSidebar()
                    checked = Qt.binding(() => root.sidebarVisible)
                }
            }
            Item {
                Layout.fillWidth: true
                Layout.fillHeight: true

                TitleDragArea { anchors.fill: parent }

                Rectangle {
                    anchors.centerIn: parent
                    width: Math.max(140, Math.min(parent.width - 24, root.compactToolbar ? 340 : 460))
                    height: 34
                    radius: 17
                    color: root.fieldColor
                    border.width: 1
                    border.color: searchField.activeFocus ? root.palette.highlight
                        : Qt.lighter(root.palette.mid, root.baseLuminance < 0.5 ? 1.7 : 0.9)

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 5
                        spacing: 6

                        Image {
                            Layout.preferredWidth: 14
                            Layout.preferredHeight: 14
                            Layout.alignment: Qt.AlignVCenter
                            source: Qt.resolvedUrl("icons/edit-find" + (root.baseLuminance < 0.5 ? "-light" : "") + ".svg")
                            sourceSize.width: 28
                            sourceSize.height: 28
                            fillMode: Image.PreserveAspectFit
                            mipmap: true
                        }
                        TextField {
                            id: searchField
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            verticalAlignment: TextInput.AlignVCenter
                            font.pixelSize: 13
                            placeholderText: qsTr("Search playlist")
                            selectByMouse: true
                            background: Item {}
                            onTextChanged: {
                                if (text.length === 0) {
                                    playlistSearchTimer.stop()
                                    if (root.playlistWorkspace.active === "queue") {
                                        appController.filter_playlist("")
                                        root.clearPlaylistSelection()
                                    }
                                    root.playlistHighlightQuery = ""
                                } else {
                                    playlistSearchTimer.restart()
                                }
                            }
                            Keys.onEscapePressed: text = ""
                        }
                        ToolbarButton {
                            Layout.preferredWidth: 26
                            Layout.preferredHeight: 26
                            visible: searchField.text.length > 0
                            iconName: "window-close-symbolic"
                            icon.width: 14
                            icon.height: 14
                            toolTip: qsTr("Clear playlist search")
                            onClicked: searchField.clear()
                        }
                    }
                }
            }

            // List, rows or cover grid, as a small segmented group.
            Rectangle {
                Layout.alignment: Qt.AlignVCenter
                Layout.leftMargin: 4
                Layout.rightMargin: root.useMacWindowControls ? 0 : 6
                implicitWidth: viewModeRow.implicitWidth + 4
                implicitHeight: 34
                radius: 9
                color: "transparent"
                border.width: 1
                border.color: Qt.lighter(root.palette.mid, root.baseLuminance < 0.5 ? 1.7 : 0.9)

                Row {
                    id: viewModeRow
                    anchors.centerIn: parent
                    spacing: 0

                    Repeater {
                        model: [
                            { mode: "list", icon: "view-list-details", tip: qsTr("Show as List") },
                            { mode: "rows", icon: "view-list-rows", tip: qsTr("Show as Rows") },
                            { mode: "grid", icon: "view-grid", tip: qsTr("Show as Cover Grid") },
                            { mode: "flow", icon: "view-coverflow", tip: qsTr("Show as Cover Flow") }
                        ]
                        ToolbarButton {
                            required property var modelData
                            width: 30
                            height: 30
                            icon.width: 20
                            icon.height: 20
                            iconName: modelData.icon
                            checkable: true
                            checked: root.playlistViewMode === modelData.mode
                            toolTip: modelData.tip
                            onClicked: {
                                root.setPlaylistViewMode(modelData.mode)
                                checked = Qt.binding(() => root.playlistViewMode === modelData.mode)
                            }
                        }
                    }
                }
            }

            // Minimize, maximize/restore, close: the shared ChromeButtons,
            // drawn as arbor draws Breeze's on its title bars.
            ChromeButtons {
                visible: Qt.platform.os !== "web" && !root.useMacWindowControls
                window: root
                Layout.leftMargin: 3
                Layout.alignment: Qt.AlignVCenter
            }
        }
    }

    footer: Rectangle {
        implicitHeight: 92
        // A thousandth of a pixel right and down: at a 130% display scale,
        // text that starts exactly on a half device pixel has each glyph
        // rounded on its own, so round letters drop a pixel and digits jam
        // together (a 7 against its 9). build.rs checks this stays.
        transform: Translate { x: 0.001; y: 0.001 }
        color: root.toolbarSurface
        border.width: 0

        Rectangle {
            anchors.left: parent.left
            anchors.right: parent.right
            anchors.top: parent.top
            height: 1
            color: root.palette.mid
        }

        readonly property string trackSubtitle: {
            const artist = appController.now_artist
            const album = appController.current_album
            if (artist.length > 0 && album.length > 0)
                return artist + "  •  " + album
            if (artist.length > 0)
                return artist
            if (album.length > 0)
                return album
            return qsTr("Ready to play")
        }
        readonly property bool transientStatus:
            appController.status.length > 0
            && appController.status !== "Drop audio files here or use the Kog menu to add files"

        RowLayout {
            anchors.fill: parent
            anchors.leftMargin: 28
            anchors.rightMargin: 12
            // The cover runs from the bar's top edge to its bottom; the
            // other sections center vertically.
            anchors.topMargin: 1
            anchors.bottomMargin: 0
            spacing: 12

            RowLayout {
                // Room for the waveform (60 + spacing) beside the title.
                Layout.preferredWidth: root.compactToolbar ? 230 : 310
                Layout.maximumWidth: 330
                Layout.fillHeight: true
                spacing: 10

                // The cover fills the bar's height, edge to edge.
                Rectangle {
                    Layout.fillHeight: true
                    Layout.preferredWidth: height
                    Layout.alignment: Qt.AlignVCenter
                    color: root.palette.alternateBase

                    Image {
                        anchors.fill: parent
                        anchors.margins: appController.current_artwork_path.length > 0 ? 0 : 14
                        // Room for the "Fetching art" caption below the logo.
                        anchors.bottomMargin: appController.current_artwork_path.length > 0 ? 0
                            : appController.cover_art_source.length > 0 ? 20 : 14
                        source: appController.current_artwork_path.length > 0
                            ? "file://" + appController.current_artwork_path
                            : Qt.resolvedUrl("icons/kog.svg")
                        sourceSize.width: 160
                        sourceSize.height: 160
                        // A chosen cover replaces the file at the same path.
                        cache: false
                        fillMode: Image.PreserveAspectFit
                        mipmap: true
                        asynchronous: true
                        Accessible.name: qsTr("Album cover")
                    }

                    // Right-click works with no cover too, so a cover can
                    // always be chosen by hand.
                    MouseArea {
                        anchors.fill: parent
                        enabled: appController.current_index >= 0
                        acceptedButtons: Qt.LeftButton | Qt.RightButton
                        cursorShape: Qt.PointingHandCursor
                        Accessible.name: qsTr("Show album cover enlarged")
                        Accessible.role: Accessible.Button
                        // A click opens the playing song's album; the menu
                        // still enlarges or chooses the cover.
                        onClicked: mouse => {
                            if (mouse.button === Qt.RightButton)
                                coverArtMenu.popup()
                            else if (appController.current_album.length > 0)
                                root.openLibraryAlbum(appController.current_album,
                                    appController.current_album_artist())
                            else if (appController.current_artwork_path.length > 0)
                                coverArtDialog.open()
                            else
                                coverChooser.open()
                        }
                    }

                    KogMenu {
                        id: coverArtMenu
                        KogMenuItem {
                            text: qsTr("Show Enlarged")
                            enabled: appController.current_artwork_path.length > 0
                            onTriggered: coverArtDialog.open()
                        }
                        KogMenuItem {
                            text: qsTr("Wrong Cover – Find Another")
                            enabled: appController.current_artwork_path.length > 0
                            onTriggered: appController.reject_current_cover()
                        }
                        KogMenuItem {
                            text: qsTr("Choose Cover…")
                            onTriggered: coverChooser.open()
                        }
                    }

                    // A cover download in progress: a faint caption with a
                    // tiny ring that fills as it works through the providers.
                    Row {
                        id: coverDownloadBadge
                        readonly property bool active: appController.cover_art_source.length > 0
                        anchors.horizontalCenter: parent.horizontalCenter
                        anchors.bottom: parent.bottom
                        anchors.bottomMargin: 4
                        spacing: 3
                        opacity: active ? 0.7 : 0
                        visible: opacity > 0
                        Behavior on opacity { NumberAnimation { duration: 250 } }

                        Canvas {
                            id: coverDownloadRing
                            anchors.verticalCenter: parent.verticalCenter
                            width: 9
                            height: 9
                            property real progress: appController.cover_art_progress
                            Behavior on progress { NumberAnimation { duration: 400; easing.type: Easing.OutCubic } }
                            onProgressChanged: requestPaint()
                            onPaint: {
                                const context = getContext("2d")
                                context.reset()
                                const middle = width / 2
                                context.lineWidth = 1.5
                                context.strokeStyle = Qt.rgba(root.mutedText.r, root.mutedText.g, root.mutedText.b, 0.35)
                                context.beginPath()
                                context.arc(middle, middle, middle - 1, 0, Math.PI * 2)
                                context.stroke()
                                context.strokeStyle = root.mutedText
                                context.beginPath()
                                context.arc(middle, middle, middle - 1, -Math.PI / 2,
                                    -Math.PI / 2 + Math.PI * 2 * Math.max(0.05, progress))
                                context.stroke()
                            }
                        }
                        Label {
                            anchors.verticalCenter: parent.verticalCenter
                            text: qsTr("Fetching art")
                            font.pixelSize: 9
                            color: root.mutedText
                        }
                    }

                    ToolTip.visible: coverArtHover.hovered
                        && (coverDownloadBadge.active || appController.current_artwork_path.length > 0)
                    ToolTip.delay: 500
                    ToolTip.text: coverDownloadBadge.active
                        ? qsTr("Looking for cover art on %1…").arg(appController.cover_art_source)
                        : qsTr("Show enlarged")

                    HoverHandler { id: coverArtHover }
                }

                // The playing song's waveform leads its title and subtitle,
                // as on the playing row: nearly the bar's full height, and
                // wide enough that the tall bars keep their proportions.
                WaveformMeter {
                    Layout.preferredWidth: 60
                    Layout.minimumWidth: 60
                    Layout.fillHeight: true
                    Layout.maximumHeight: 88
                    Layout.alignment: Qt.AlignVCenter
                    visible: appController.playback_state === "playing"
                    app: appController
                    dark: root.baseLuminance < 0.5
                }

                ColumnLayout {
                    Layout.fillWidth: true
                    Layout.alignment: Qt.AlignVCenter
                    spacing: 2

                    MarqueeLabel {
                        Layout.fillWidth: true
                        text: playbackTitle.text
                        font.pixelSize: 14
                        color: root.palette.text
                    }
                    MarqueeLabel {
                        Layout.fillWidth: true
                        visible: root.footer.trackSubtitle.length > 0
                        text: root.footer.trackSubtitle
                        font.pixelSize: 12
                        font.underline: subtitlePointer.containsMouse && appController.current_album.length > 0
                        color: root.mutedText
                        // Opens the playing song's album.
                        MouseArea {
                            id: subtitlePointer
                            anchors.fill: parent
                            hoverEnabled: true
                            enabled: appController.current_album.length > 0
                            cursorShape: Qt.PointingHandCursor
                            onClicked: root.openLibraryAlbum(appController.current_album,
                                appController.current_album_artist())
                        }
                    }
                }
            }

            ColumnLayout {
                Layout.fillWidth: true
                Layout.fillHeight: true
                Layout.minimumWidth: 220
                spacing: 4

                RowLayout {
                    Layout.alignment: Qt.AlignHCenter
                    spacing: 2

                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-playlist-shuffle"
                        modeActive: appController.shuffle_mode !== "off"
                        badgeText: appController.shuffle_mode === "albums" ? "A"
                            : (appController.shuffle_mode === "all" ? "•"
                                : (appController.shuffle_mode === "spread" ? "S" : ""))
                        toolTip: appController.shuffle_mode === "off"
                            ? qsTr("Shuffle Off — click for Albums")
                            : (appController.shuffle_mode === "albums"
                                ? qsTr("Shuffle Albums — click for All Tracks")
                                : (appController.shuffle_mode === "all"
                                    ? qsTr("Shuffle All Tracks — click to spread albums apart")
                                    : qsTr("Shuffle All Tracks, Albums Spread Apart — click to turn off")))
                        enabled: root.playableCount > 1
                        opacity: enabled ? (modeActive ? 1 : 0.62) : 0.38
                        onClicked: appController.cycle_shuffle_mode()
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-skip-backward"
                        objectName: "previousTrackButton"
                        toolTip: qsTr("Previous")
                        enabled: root.playableCount > 0
                        onClicked: appController.previous()
                    }
                    ToolbarButton {
                        id: transportPlayButton
                        Layout.preferredWidth: 40
                        Layout.preferredHeight: 40
                        iconName: appController.playback_state === "playing"
                            ? "media-playback-pause"
                            : "media-playback-start"
                        toolTip: qsTr("Play/Pause")
                        enabled: root.transportReady
                        onClicked: appController.play_pause()
                        // Earshot's play button: a disc in the text colour with
                        // the glyph in the background colour. The desktop style
                        // paints a button's icon as part of its background, so
                        // both are drawn here.
                        iconBackground: root.palette.text
                        forceLightIcon: false
                        background: Rectangle {
                            radius: width / 2
                            color: root.palette.text
                            opacity: transportPlayButton.enabled
                                ? (transportPlayButton.pressed ? 0.8 : 1) : 0.45
                            scale: transportPlayButton.hovered && transportPlayButton.enabled ? 1.06 : 1
                            Behavior on scale { NumberAnimation { duration: 120 } }
                        }
                        contentItem: Item {
                            Image {
                                anchors.centerIn: parent
                                // The play triangle's weight sits left of its box.
                                anchors.horizontalCenterOffset:
                                    appController.playback_state === "playing" ? 0 : 1
                                width: 20
                                height: 20
                                sourceSize: Qt.size(20, 20)
                                source: transportPlayButton.icon.source
                                opacity: transportPlayButton.enabled ? 1 : 0.7
                            }
                        }
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-playback-stop"
                        toolTip: qsTr("Stop")
                        enabled: root.hasLoadedTrack
                        onClicked: appController.stop()
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-skip-forward"
                        objectName: "nextTrackButton"
                        toolTip: qsTr("Next")
                        enabled: root.playableCount > 0 || appController.radio_active
                        onClicked: appController.next()
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-playlist-repeat"
                        modeActive: appController.repeat_mode !== "off"
                        badgeText: appController.repeat_mode === "one" ? "1"
                            : (appController.repeat_mode === "album" ? "A"
                                : (appController.repeat_mode === "all" ? "∞" : ""))
                        toolTip: appController.repeat_mode === "off"
                            ? qsTr("Repeat Off — click for One Track")
                            : (appController.repeat_mode === "one"
                                ? qsTr("Repeat One Track — click for Album")
                                : (appController.repeat_mode === "album"
                                    ? qsTr("Repeat Album — click for All Tracks")
                                    : qsTr("Repeat All Tracks — click to turn off")))
                        enabled: root.playableCount > 0
                        opacity: enabled ? (modeActive ? 1 : 0.62) : 0.38
                        onClicked: appController.cycle_repeat_mode()
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "media-playlist-random"
                        toolTip: qsTr("Random Radio")
                        checkable: true
                        checked: appController.radio_active
                        modeActive: appController.radio_active
                        opacity: appController.radio_active ? 1 : 0.62
                        onToggled: appController.set_radio_enabled(checked)
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 16
                    height: 16
                    spacing: 8

                    Label {
                        Layout.preferredWidth: 48
                        Layout.preferredHeight: 16
                        width: 48
                        height: 16
                        horizontalAlignment: Text.AlignRight
                        verticalAlignment: Text.AlignVCenter
                        text: root.timeLabel(appController.position_seconds)
                        color: root.palette.text
                        font.pixelSize: 11
                    }
                    KogSlider {
                        Layout.fillWidth: true
                        from: 0
                        to: Math.max(1, appController.duration_seconds)
                        value: appController.position_seconds
                        enabled: root.hasLoadedTrack
                        Accessible.name: qsTr("Playback position")
                        onMoved: appController.seek(value)
                    }
                    Label {
                        Layout.preferredWidth: 48
                        Layout.preferredHeight: 16
                        width: 48
                        height: 16
                        verticalAlignment: Text.AlignVCenter
                        text: root.timeLabel(appController.duration_seconds)
                        color: root.palette.text
                        font.pixelSize: 11
                    }
                }
            }

            ColumnLayout {
                Layout.preferredWidth: root.compactToolbar ? 160 : 240
                Layout.maximumWidth: 260
                Layout.fillHeight: true
                Layout.alignment: Qt.AlignVCenter
                spacing: 4

                // Which build is running, beside the songs in the play queue
                // or the playlist tab in front. On its own line it collided
                // with the status line below the volume.
                RowLayout {
                    Layout.fillWidth: true
                    spacing: 8
                    Label {
                        id: buildStampLabel
                        objectName: "buildStampFooter"
                        Layout.fillWidth: true
                        visible: !root.compactToolbar && root.buildStamp.length > 0
                        text: qsTr("v%1 · %2").arg(Qt.application.version).arg(root.buildStamp)
                        font.pixelSize: 10
                        color: Qt.darker(root.palette.placeholderText, 1.2)
                        elide: Text.ElideRight
                        Accessible.name: text
                        ToolTip.visible: buildStampCornerHover.hovered
                        ToolTip.text: qsTr("Version %1, build %2")
                            .arg(Qt.application.version).arg(root.buildStamp)

                        HoverHandler { id: buildStampCornerHover }
                    }
                    Label {
                        objectName: "songCountLabel"
                        Layout.fillWidth: !buildStampLabel.visible
                        horizontalAlignment: Text.AlignRight
                        text: {
                            const workspace = root.playlistWorkspace
                            const count = workspace.active === "queue"
                                ? appController.playlist_count
                                : (workspace.entry_count !== undefined ? workspace.entry_count : (workspace.entries || []).length)
                            appController.playlist_revision
                            appController.workspace_metadata_revision
                            const songs = count === 1 ? qsTr("1 song") : qsTr("%1 songs").arg(count.toLocaleString(Qt.locale(), "f", 0))
                            const total = appController.shown_total_time()
                            return total === "0:00" ? songs : songs + " · " + total
                        }
                        font.pixelSize: 10
                        color: root.palette.placeholderText
                        elide: Text.ElideRight
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    spacing: 2

                    Item { Layout.fillWidth: true }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "edit-clear-list"
                        toolTip: qsTr("Clear Playlist")
                        enabled: clearPlaylistAction.enabled
                        onClicked: clearPlaylistAction.trigger()
                    }
                    ToolbarButton {
                        Layout.preferredWidth: 34
                        Layout.preferredHeight: 34
                        iconName: "audio-volume-high"
                        toolTip: appController.volume <= 0 ? qsTr("Unmute") : qsTr("Mute")
                        onClicked: {
                            if (appController.volume <= 0)
                                appController.set_volume_level(
                                    root.volumeBeforeMute > 0 ? root.volumeBeforeMute : 0.75)
                            else {
                                root.volumeBeforeMute = appController.volume
                                appController.set_volume_level(0)
                            }
                        }
                    }
                    KogSlider {
                        id: volumeSlider
                        knobColor: root.palette.button
                        knobBorder: true
                        Layout.preferredWidth: root.compactToolbar ? 80 : 140
                        Layout.alignment: Qt.AlignVCenter
                        from: 0
                        to: 1
                        value: appController.volume
                        Accessible.name: qsTr("Volume")
                        onMoved: appController.set_volume_level(value)

                        // Percent readout while hovering or dragging.
                        HoverHandler { id: volumeHover }
                        ToolTip.visible: volumeHover.hovered || pressed
                        ToolTip.delay: 350
                        ToolTip.text: Math.round(value * 100) + qsTr("%")
                    }
                }

                RowLayout {
                    Layout.fillWidth: true
                    Layout.preferredHeight: 16
                    width: root.compactToolbar ? 160 : 240
                    height: 16
                    spacing: 5

                    Item { Layout.fillWidth: true }
                    // What Kog is doing in the background, on a click.
                    BackgroundActivity {
                        Layout.alignment: Qt.AlignVCenter
                        app: appController
                        colors: root.palette
                    }
                    Label {
                        id: footerStatusLabel
                        Layout.alignment: Qt.AlignVCenter
                        Layout.maximumWidth: Math.max(80, parent.width - 22)
                        Layout.preferredHeight: 16
                        verticalAlignment: Text.AlignVCenter
                        visible: root.footer.transientStatus && (appController.status || "").length > 0
                        text: root.footer.transientStatus ? appController.status : ""
                        font.pixelSize: 10
                        color: root.palette.placeholderText
                        elide: Text.ElideRight

                        HoverHandler { id: footerStatusHover }
                        ToolTip.visible: footerStatusHover.hovered && footerStatusLabel.truncated
                        ToolTip.delay: 400
                        ToolTip.text: footerStatusLabel.text
                    }
                }
            }
        }
    }

    PaneSplitView {
        id: mainSplit
        anchors.fill: parent
        // A thousandth of a pixel right and down: at a 130% display scale,
        // text that starts exactly on a half device pixel has each glyph
        // rounded on its own, so round letters drop a pixel and digits jam
        // together (a 7 against its 9). build.rs checks this stays.
        transform: Translate { x: 0.001; y: 0.001 }
        orientation: Qt.Horizontal

        Rectangle {
            id: sidebarPane
            objectName: "sidebarPane"
            SplitView.preferredWidth: Math.round(root.effectiveSidebarWidth * root.sidebarReveal)
            SplitView.minimumWidth: root.sidebarReveal > 0.99 ? 170 : 0
            SplitView.maximumWidth: Math.max(170, Math.min(520, Math.round(root.width * 0.48)))
            visible: root.sidebarReveal > 0.005
            clip: true
            color: root.palette.window

            ColumnLayout {
                id: sidebarContent
                x: Math.round(sidebarPane.width - root.effectiveSidebarWidth)
                y: 0
                width: root.effectiveSidebarWidth
                height: sidebarPane.height
                spacing: 0


                SidebarSectionHeader {
                    sectionTitle: qsTr("Files")
                    sectionExpanded: root.treeSectionExpanded
                    onToggled: root.treeSectionExpanded = !root.treeSectionExpanded
                }

                ColumnLayout {
                    id: treeSection
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: root.treeSectionExpanded ? 185 : 0
                    visible: root.treeSectionExpanded
                    spacing: 0

                    Rectangle {
                        Layout.fillWidth: true
                        Layout.preferredHeight: 40
                        color: root.palette.button

                        RowLayout {
                            anchors.fill: parent
                            anchors.leftMargin: 7
                            anchors.rightMargin: 7
                            spacing: 5

                            CogButton {
                                Layout.preferredWidth: 30
                                Layout.preferredHeight: 30
                                iconName: "folder-open"
                                toolTip: qsTr("Choose music folder")
                                onClicked: root.chooseMusicFolder()
                            }
                            CogButton {
                                Layout.preferredWidth: 30
                                Layout.preferredHeight: 30
                                iconName: "view-refresh"
                                toolTip: qsTr("Refresh file tree")
                                onClicked: fileTreeModel.refresh_tree()
                            }
                            // The root path is elided when the pane is narrow.
                            Label {
                                id: treeRootLabel
                                Layout.fillWidth: true
                                text: root.homeRelative(appController.directory_path)
                                font.family: "Ubuntu Nerd Font Propo"
                                font.bold: true
                                elide: Text.ElideRight
                                maximumLineCount: 1
                                Accessible.name: qsTr("Music folder: %1").arg(text)

                                MouseArea {
                                    id: treeRootHover
                                    anchors.fill: parent
                                    hoverEnabled: true
                                    acceptedButtons: Qt.NoButton
                                }
                                // The whole path, only when the label cuts it short.
                                ToolTip.visible: treeRootHover.containsMouse
                                    && text.length > 0 && truncated
                                ToolTip.delay: 600
                                ToolTip.text: appController.directory_path
                            }
                        }
                    }

                Rectangle {
                    Layout.fillWidth: true
                    Layout.leftMargin: 6
                    Layout.rightMargin: 6
                    Layout.topMargin: 6
                    Layout.bottomMargin: 6
                    Layout.preferredHeight: 34
                    radius: 17
                    color: root.fieldColor
                    border.width: 1
                    border.color: treeSearchField.activeFocus ? root.palette.highlight
                        : Qt.lighter(root.palette.mid, root.baseLuminance < 0.5 ? 1.7 : 0.9)

                    RowLayout {
                        anchors.fill: parent
                        anchors.leftMargin: 10
                        anchors.rightMargin: 5
                        spacing: 6

                        Image {
                            Layout.preferredWidth: 14
                            Layout.preferredHeight: 14
                            Layout.alignment: Qt.AlignVCenter
                            source: Qt.resolvedUrl("icons/edit-find" + (root.baseLuminance < 0.5 ? "-light" : "") + ".svg")
                            sourceSize.width: 28
                            sourceSize.height: 28
                            fillMode: Image.PreserveAspectFit
                            mipmap: true
                        }
                        TextField {
                            id: treeSearchField
                            objectName: "treeSearchField"
                            Layout.fillWidth: true
                            Layout.fillHeight: true
                            verticalAlignment: TextInput.AlignVCenter
                            font.pixelSize: 13
                            placeholderText: qsTr("Search files and folders…")
                            Accessible.name: qsTr("Search music folder, subfolders, and archive contents")
                            selectByMouse: true
                            maximumLength: 200
                            background: Item {}
                            onTextChanged: {
                                root.clearTreeSelection()
                                if (text.trim().length === 0) {
                                    treeSearchDebounce.stop()
                                    fileTreeModel.searchText = ""
                                } else {
                                    treeSearchDebounce.restart()
                                }
                            }
                            Keys.onEscapePressed: clear()
                        }
                        ToolbarButton {
                            Layout.preferredWidth: 26
                            Layout.preferredHeight: 26
                            // Stays while the spinner runs: a slow walk must
                            // never take away the way to abandon the query.
                            visible: treeSearchField.text.length > 0
                            iconName: "window-close-symbolic"
                            icon.width: 14
                            icon.height: 14
                            toolTip: qsTr("Clear folder search")
                            onClicked: treeSearchField.clear()
                        }
                        // A plain Item, not a BusyIndicator: BusyIndicator
                        // always draws its own built-in spinner while
                        // visible, which turned under the gear no matter
                        // what the gear's own animation did — the
                        // ghost-spin under the paused gear.
                        Item {
                            id: treeSearchSpinner
                            objectName: "treeSearchSpinner"
                            Layout.preferredWidth: 18
                            Layout.preferredHeight: 18
                            visible: fileTreeModel.searching || treeSearchLayout.busy
                            opacity: fileTreeModel.searchPaused ? 0.55 : 1.0
                            Accessible.name: fileTreeModel.searchPaused
                                ? qsTr("Search paused. Click to resume.")
                                : qsTr("Searching files and archives. Click to pause.")

                            // The gear icon itself turns; an Image rotates
                            // about its own center, so there is no wobble.
                            // Paused stands it still and shows the badge.
                            Image {
                                id: treeSearchGear
                                anchors.fill: parent
                                source: Qt.resolvedUrl("icons/gear"
                                    + (root.baseLuminance < 0.5 ? "-light" : "") + ".svg")
                                sourceSize.width: 36
                                sourceSize.height: 36
                                fillMode: Image.PreserveAspectFit
                                mipmap: true
                                asynchronous: true

                                RotationAnimation on rotation {
                                    from: 0
                                    to: 360
                                    duration: 1600
                                    loops: Animation.Infinite
                                    running: treeSearchSpinner.visible
                                    // Freeze mid-turn instead of stopping:
                                    // a stopped property-source animation
                                    // gets re-driven whenever the running
                                    // binding's dependencies re-emit (the
                                    // search signals fire constantly), which
                                    // showed as a second gear turning under
                                    // the paused one.
                                    paused: fileTreeModel.searchPaused
                                }
                            }

                            Rectangle {
                                visible: fileTreeModel.searchPaused
                                width: 10
                                height: 10
                                radius: 2
                                color: root.palette.window
                                border.color: root.palette.mid
                                border.width: 1
                                anchors.right: parent.right
                                anchors.bottom: parent.bottom

                                Row {
                                    spacing: 1
                                    anchors.centerIn: parent

                                    Rectangle {
                                        width: 1.5
                                        height: 4
                                        radius: 0.5
                                        color: root.palette.highlight
                                    }
                                    Rectangle {
                                        width: 1.5
                                        height: 4
                                        radius: 0.5
                                        color: root.palette.highlight
                                    }
                                }
                            }

                            // Clicking the spinner pauses the walk where it
                            // is and a second click resumes it.
                            MouseArea {
                                anchors.fill: parent
                                cursorShape: Qt.PointingHandCursor
                                onClicked:
                                    fileTreeModel.searchPaused =
                                        !fileTreeModel.searchPaused
                            }
                        }
                    }
                }
                Timer {
                    id: treeSearchDebounce
                    interval: 250
                    onTriggered: fileTreeModel.searchText = treeSearchField.text
                }
                Connections {
                    target: fileTreeModel
                    function onSearchResultsChanged() {
                        root.clearTreeSelection()
                    }
                }
                TreeSearchLayout {
                    id: treeSearchLayout
                    view: directoryTree
                    model: fileTreeModel
                }
                Label {
                    Layout.fillWidth: true
                    Layout.leftMargin: 8
                    Layout.rightMargin: 8
                    Layout.bottomMargin: visible ? 5 : 0
                    visible: fileTreeModel.searchStatus.length > 0
                    text: fileTreeModel.searchStatus
                    font.pixelSize: Math.round((root.font.pixelSize > 0 ? root.font.pixelSize : root.font.pointSize * 4 / 3) * 0.9)
                    wrapMode: Text.Wrap
                    opacity: 0.75
                }

                // Drawn like a tree row: a rounded hover pill, a small
                // up-pointing triangle where folders have theirs, and a folder.
                ItemDelegate {
                    id: parentDirectoryRow

                    Layout.fillWidth: true
                    Layout.preferredHeight: visible ? directoryTree.rowPitch : 0
                    visible: fileTreeModel.can_go_up
                    text: ".."
                    leftPadding: 4
                    rightPadding: 4
                    topPadding: 0
                    bottomPadding: 0
                    background: Rectangle {
                        anchors.fill: parent
                        anchors.leftMargin: 4
                        anchors.rightMargin: 4
                        radius: 6
                        color: parentDirectoryRow.down
                            ? root.palette.highlight
                            : (parentDirectoryRow.hovered ? root.palette.button : "transparent")
                    }
                    contentItem: RowLayout {
                        spacing: 2
                        Item {
                            Layout.preferredWidth: 14
                            Layout.preferredHeight: 14
                            Canvas {
                                anchors.centerIn: parent
                                width: 8
                                height: 8
                                readonly property color fill: root.palette.placeholderText
                                onFillChanged: requestPaint()
                                onPaint: {
                                    const context = getContext("2d")
                                    context.reset()
                                    context.fillStyle = fill
                                    context.beginPath()
                                    context.moveTo(0.5, 6.5)
                                    context.lineTo(4, 1)
                                    context.lineTo(7.5, 6.5)
                                    context.closePath()
                                    context.fill()
                                }
                            }
                        }
                        Image {
                            Layout.preferredWidth: 16
                            Layout.preferredHeight: 16
                            source: Qt.resolvedUrl("icons/folder"
                                + (root.baseLuminance < 0.5 ? "-light" : "") + ".svg")
                            sourceSize.width: 16
                            sourceSize.height: 16
                            fillMode: Image.PreserveAspectFit
                            mipmap: true
                        }
                        Label {
                            Layout.fillWidth: true
                            leftPadding: 2
                            text: parentDirectoryRow.text
                            font.family: "Ubuntu Nerd Font Propo"
                            font.pixelSize: 12
                            color: root.palette.text
                            elide: Text.ElideRight
                        }
                    }
                    Accessible.name: qsTr("Go to parent folder")
                    ToolTip.visible: hovered && fileTreeModel.parent_path.length > 0
                    ToolTip.delay: 700
                    ToolTip.text: fileTreeModel.display_name(fileTreeModel.parent_path)
                    onClicked: {
                        appController.parent_directory()
                        fileTreeModel.set_root_path_text(
                            appController.directory_path)
                        root.clearTreeSelection()
                        root.clearTreeExpandRestore()
                    }
                }

                TreeView {
                    id: directoryTree
                    property Item tooltipOwner: null
                    property Item tooltipAnchor: directoryTree
                    property string tooltipText: ""

                    function showRowTooltip(pointer, text) {
                        if (!text)
                            return
                        tooltipOwner = null
                        tooltipText = text
                        tooltipAnchor = pointer
                        tooltipOwner = pointer
                    }

                    function hideRowTooltip(pointer) {
                        if (tooltipOwner !== pointer)
                            return
                        tooltipOwner = null
                    }

                    onExpanded: row => root.noteTreeExpanded(row)
                    onCollapsed: (row, recursively) =>
                        root.noteTreeCollapsed(row, recursively)
                    opacity: treeSearchLayout.ready ? 1 : 0
                    enabled: opacity === 1
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    Layout.minimumHeight: 72
                    clip: true
                    model: fileTreeModel
                    rootIndex: fileTreeModel.viewRootIndex
                    alternatingRows: true
                    selectionBehavior: TableView.SelectRows
                    selectionMode: TableView.ExtendedSelection
                    // Delegate handlers own pointer selection, activation,
                    // and drag arbitration. Disabling TreeView's hidden tap
                    // handler avoids competing exclusive grabs on Wayland.
                    pointerNavigationEnabled: false
                    selectionModel: ItemSelectionModel {
                        model: fileTreeModel
                    }
                    // Reuse the fairly heavy rows while scrolling. The
                    // delegate's required file roles are updated by TreeView
                    // when a pooled row is assigned a new model index.
                    reuseItems: true
                    readonly property int rowPitch: 20
                    rowHeightProvider: function(row) { return rowPitch }
                    contentHeight: rows * rowPitch
                    boundsBehavior: Flickable.StopAtBounds
                    maximumFlickVelocity: 12000
                    flickDeceleration: 2200
                    readonly property real scrollGutter:
                        directoryScrollBar.visible
                            ? directoryScrollBar.implicitWidth + 4 : 0
                    columnWidthProvider: function(column) {
                        return Math.max(0, width - scrollGutter)
                    }

                    // Keep the local tooltip anchored to its last row while
                    // closing. Reparenting it to the view and clearing its
                    // text during the close can briefly draw an empty popup
                    // above the tree before Qt finishes hiding it.
                    ToolTip {
                        parent: directoryTree.tooltipAnchor
                        visible: directoryTree.tooltipOwner !== null
                            && directoryTree.tooltipOwner.containsMouse
                            && !directoryTree.moving
                            && directoryTree.tooltipText.length > 0
                        delay: 700
                        text: directoryTree.tooltipText
                    }

                    // The plain template, not the desktop style's delegate: the
                    // style draws its own branch lines and outline arrows, and
                    // Kog draws small filled triangles, as Earshot does.
                    delegate: T.TreeViewDelegate {
                        id: treeDelegate
                        required property int row
                        required property var model
                        readonly property real contentIndent: !isTreeNode ? 0
                            : depth * indentation + indicator.width + spacing
                        indentation: 14
                        leftMargin: 4
                        rightMargin: 4
                        spacing: 2
                        leftPadding: leftMargin + contentIndent
                        rightPadding: rightMargin + 6
                        implicitWidth: leftPadding + implicitContentWidth + rightPadding
                        indicator: Item {
                            x: treeDelegate.leftMargin + treeDelegate.depth * treeDelegate.indentation
                            y: (treeDelegate.height - height) / 2
                            implicitWidth: 14
                            implicitHeight: 14
                            visible: treeDelegate.isTreeNode && treeDelegate.hasChildren

                            Canvas {
                                id: twisty
                                anchors.centerIn: parent
                                width: 8
                                height: 8
                                rotation: treeDelegate.expanded ? 90 : 0
                                Behavior on rotation {
                                    NumberAnimation { duration: 120; easing.type: Easing.OutCubic }
                                }
                                readonly property color fill: treeDelegate.selected
                                    ? treeDelegate.palette.highlightedText
                                    : treeDelegate.palette.placeholderText
                                onFillChanged: requestPaint()
                                onPaint: {
                                    const context = getContext("2d")
                                    context.reset()
                                    context.fillStyle = fill
                                    context.beginPath()
                                    context.moveTo(1.5, 0.5)
                                    context.lineTo(7, 4)
                                    context.lineTo(1.5, 7.5)
                                    context.closePath()
                                    context.fill()
                                }
                            }
                        }
                        // Bind the QFileSystemModel role as a required delegate
                        // property. Accessing it through the transient `model`
                        // object leaves recycled TreeView delegates displaying
                        // and activating the preceding row after expansion.
                        required property string fileName
                        required property string filePath
                        required property string fileIcon
                        readonly property string dragPath: filePath
                        TableView.onPooled: treePointer.resetGesture()
                        TableView.onReused: treePointer.resetGesture()
                        // Show in File Tree: when this row is the reveal
                        // target, center it. Creation and selection both land
                        // here, so the row scrolls no matter which fires.
                        readonly property bool revealTarget:
                            root.pendingShowPath === filePath && filePath.length > 0
                        onFilePathChanged: maybeRevealScroll()
                        onSelectedChanged: maybeRevealScroll()
                        Component.onCompleted: maybeRevealScroll()
                        function maybeRevealScroll() {
                            if (!revealTarget || directoryTree.height <= 0)
                                return
                            const maxY = Math.max(0,
                                directoryTree.contentHeight - directoryTree.height)
                            const targetY = Math.max(0, Math.min(maxY,
                                row * directoryTree.rowPitch
                                    + directoryTree.rowPitch / 2
                                    - directoryTree.height / 2))
                            directoryTree.contentY = targetY
                            root.pendingShowPath = ""
                        }
                        width: Math.max(0,
                            directoryTree.width - directoryTree.scrollGutter)
                        // Compact rows: the tree is for scanning many names.
                        implicitHeight: directoryTree.rowPitch
                        topPadding: 0
                        bottomPadding: 0
                        // Rounded, striped rows with a rounded selection, as
                        // in the playlist.
                        background: Rectangle {
                            anchors.fill: parent
                            anchors.leftMargin: 4
                            anchors.rightMargin: 4
                            radius: 6
                            color: treeDelegate.selected
                                ? treeDelegate.palette.highlight
                                : (treePointer.containsMouse
                                    ? treeDelegate.palette.button
                                    : (treeDelegate.row % 2
                                        ? treeDelegate.palette.alternateBase : "transparent"))
                        }
                        // Use Kog's bundled SVG for folders and formats.
                        // Resolving a theme folder icon on each reused row
                        // stalls upward scrolling through nested folders.
                        readonly property bool customIcon:
                            fileIcon.startsWith("kog-format-")
                        readonly property bool svgIcon:
                            customIcon || fileIcon === "folder"
                        readonly property bool useLightIcon:
                            treeDelegate.selected || root.baseLuminance < 0.5
                        readonly property string iconExt: {
                            if (fileIcon !== "kog-format-paper")
                                return ""
                            const dot = filePath.lastIndexOf(".")
                            if (dot < 0)
                                return ""
                            return filePath.slice(dot + 1).toUpperCase().slice(0, 3)
                        }
                        // The contentItem renders exactly one icon. Feeding
                        // the same name to TreeViewDelegate's unused icon
                        // also makes Qt resolve it for every recycled row.
                        icon.name: ""
                        contentItem: RowLayout {
                            spacing: 4

                            ControlsImpl.IconImage {
                                Layout.preferredWidth: 16
                                Layout.preferredHeight: 16
                                visible: !treeDelegate.svgIcon
                                name: treeDelegate.svgIcon ? "" : fileIcon
                                sourceSize.width: 16
                                sourceSize.height: 16
                                fillMode: Image.PreserveAspectFit
                            }
                            Item {
                                Layout.preferredWidth: 16
                                Layout.preferredHeight: 16
                                visible: treeDelegate.svgIcon
                                clip: true

                                Image {
                                    anchors.fill: parent
                                    source: treeDelegate.svgIcon
                                        ? Qt.resolvedUrl("icons/" + treeDelegate.fileIcon
                                            + (treeDelegate.useLightIcon ? "-light" : "") + ".svg")
                                        : ""
                                    sourceSize.width: 16
                                    sourceSize.height: 16
                                    fillMode: Image.PreserveAspectFit
                                    asynchronous: true
                                    mipmap: true
                                }
                                // The paper fallback badges its extension.
                                Label {
                                    anchors.left: parent.left
                                    anchors.right: parent.right
                                    anchors.bottom: parent.bottom
                                    visible: treeDelegate.iconExt.length > 0
                                    text: treeDelegate.iconExt
                                    font.pixelSize: 7
                                    font.bold: true
                                    horizontalAlignment: Text.AlignHCenter
                                    color: treeDelegate.useLightIcon
                                        ? "#ffffff" : "#111111"
                                }
                            }
                            SearchHighlightLabel {
                                id: treeNameLabel
                                Layout.fillWidth: true
                                font.family: "Ubuntu Nerd Font Propo"
                                font.pixelSize: 12
                                sourceText: treeDelegate.fileName
                                clipText: false
                                query: fileTreeModel.searchText
                                searchModel: fileTreeModel
                                color: treeDelegate.selected
                                    ? treeDelegate.palette.highlightedText
                                    : treeDelegate.palette.text
                            }
                        }
                        // The MouseArea covers the delegate, so its hover
                        // events drive the tree's single local tooltip.
                        MouseArea {
                            id: treePointer
                            property real pressX: 0
                            property real pressY: 0
                            property bool manualDragging: false
                            property bool collapseSelectionOnClick: false

                            function resetGesture() {
                                directoryTree.hideRowTooltip(treePointer)
                                manualDragging = false
                                collapseSelectionOnClick = false
                                root.playlistDropTarget = -1
                            }

                            anchors.fill: parent
                            z: 2
                            acceptedButtons: Qt.LeftButton | Qt.RightButton
                            hoverEnabled: true
                            // Only a name the row cuts off needs a tooltip.
                            onEntered: if (treeNameLabel.elided)
                                directoryTree.showRowTooltip(
                                    treePointer, treeDelegate.fileName)
                            onExited: directoryTree.hideRowTooltip(treePointer)
                            preventStealing: true
                            scrollGestureEnabled: false

                            onPressed: mouse => {
                                pressX = mouse.x
                                pressY = mouse.y
                                manualDragging = false
                                if (mouse.button === Qt.RightButton) {
                                    root.treeContextPath = treeDelegate.dragPath
                                    if (root.treeSelectedPaths.indexOf(
                                            treeDelegate.dragPath) === -1)
                                        root.setTreeSelection(
                                            [treeDelegate.dragPath],
                                            treeDelegate.row, treeDelegate.row)
                                    treeContextMenu.popup()
                                    return
                                }
                                collapseSelectionOnClick = root.selectTreeRow(
                                    treeDelegate.row, treeDelegate.dragPath,
                                    mouse.modifiers)
                            }
                            onPositionChanged: mouse => {
                                if ((mouse.buttons & Qt.LeftButton) === 0)
                                    return
                                if (!manualDragging
                                        && (Math.abs(mouse.x - pressX)
                                            >= Application.styleHints.startDragDistance
                                            || Math.abs(mouse.y - pressY)
                                            >= Application.styleHints.startDragDistance))
                                    manualDragging = true
                                if (!manualDragging)
                                    return
                                const point = mapToItem(playlistView,
                                    mouse.x, mouse.y)
                                root.playlistDropTarget = point.x >= 0
                                        && point.x <= playlistView.width
                                        && point.y >= 0
                                        && point.y <= playlistView.height
                                    ? root.playlistDropIndex(point.y)
                                    : -1
                            }
                            onClicked: mouse => {
                                if (mouse.button !== Qt.LeftButton)
                                    return
                                if (collapseSelectionOnClick)
                                    root.setTreeSelection(
                                        [treeDelegate.dragPath],
                                        treeDelegate.row, treeDelegate.row)
                                collapseSelectionOnClick = false
                                if ((mouse.modifiers
                                        & (Qt.ControlModifier
                                            | Qt.MetaModifier
                                            | Qt.ShiftModifier)) === 0
                                        && fileTreeModel.is_directory(
                                            directoryTree.index(treeDelegate.row, 0)))
                                    directoryTree.toggleExpanded(treeDelegate.row)
                            }
                            onDoubleClicked: mouse => {
                                // A folder double click only queues it —
                                // activating (clearing the pane and playing)
                                // is for a double clicked file.
                                const folder = fileTreeModel.is_directory(
                                    directoryTree.index(treeDelegate.row, 0))
                                if (mouse.button === Qt.LeftButton)
                                    root.addTreeSelection(
                                        treeDelegate.dragPath, !folder)
                            }
                            onReleased: mouse => {
                                if (manualDragging) {
                                    const point = mapToItem(playlistView,
                                        mouse.x, mouse.y)
                                    if (point.x >= 0
                                            && point.x <= playlistView.width
                                            && point.y >= 0
                                            && point.y <= playlistView.height)
                                        root.addTreeSelection(
                                            treeDelegate.dragPath, false)
                                    mouse.accepted = true
                                }
                                manualDragging = false
                                collapseSelectionOnClick = false
                                root.playlistDropTarget = -1
                            }
                            onCanceled: {
                                manualDragging = false
                                collapseSelectionOnClick = false
                                root.playlistDropTarget = -1
                            }
                        }
                    }

                    KineticWheelHandler {
                        view: directoryTree
                        orientation: Qt.Vertical
                    }
                    ScrollBar.vertical: FadingScrollBar {
                        id: directoryScrollBar
                    }
                    onContentYChanged: directoryScrollBar.flash()
                }
                }

                // Drag to share the sidebar between Files and Playlists.
                Rectangle {
                    objectName: "playlistsResizeHandle"
                    Layout.fillWidth: true
                    Layout.preferredHeight: 5
                    visible: root.treeSectionExpanded && root.playlistsSectionExpanded
                    color: playlistsResize.containsMouse || playlistsResize.pressed
                        ? root.palette.highlight : "transparent"
                    // A hairline between Files and Playlists, as in Earshot.
                    Rectangle {
                        anchors.verticalCenter: parent.verticalCenter
                        width: parent.width
                        height: 1
                        color: root.palette.mid
                    }
                    MouseArea {
                        id: playlistsResize
                        anchors.fill: parent
                        anchors.topMargin: -3
                        anchors.bottomMargin: -3
                        hoverEnabled: true
                        cursorShape: Qt.SplitVCursor
                        property real startY: 0
                        property real startHeight: 0
                        onPressed: mouse => {
                            startY = mapToItem(null, 0, mouse.y).y
                            startHeight = playlistsSection.height
                        }
                        onPositionChanged: mouse => {
                            if (!pressed)
                                return
                            const y = mapToItem(null, 0, mouse.y).y
                            const available = Math.max(80, sidebarPane.height - 245)
                            root.playlistsHeight = Math.max(60, Math.min(available, startHeight + startY - y))
                        }
                    }
                }

                SidebarSectionHeader {
                    sectionTitle: qsTr("Playlists")
                    sectionExpanded: root.playlistsSectionExpanded
                    showAddButton: true
                    addToolTip: root.selectedRows.length > 0
                        ? qsTr("Create playlist from selection")
                        : qsTr("Create playlist from this pane")
                    onToggled: root.playlistsSectionExpanded = !root.playlistsSectionExpanded
                    onAddClicked: root.quickCreatePlaylist()
                }

                Item {
                    id: playlistsSection
                    readonly property real cappedPlaylistsHeight: Math.max(
                        80,
                        Math.min(root.playlistsHeight, Math.max(80, sidebarPane.height - 255)))
                    Layout.fillWidth: true
                    Layout.minimumHeight: root.playlistsSectionExpanded ? 80 : 0
                    Layout.preferredHeight: root.treeSectionExpanded ? cappedPlaylistsHeight : 10000
                    Layout.maximumHeight: root.treeSectionExpanded ? cappedPlaylistsHeight : 10000
                    Layout.fillHeight: !root.treeSectionExpanded
                    visible: root.playlistsSectionExpanded
                    clip: true

                    readonly property var playlistsData: {
                        appController.playlists_revision
                        return root.parsePlaylists()
                    }
                    onPlaylistsDataChanged: root.reloadPlaylists(playlistsData)

                    ListModel {
                        id: playlistsModel
                    }

                    ListView {
                        id: playlistsList
                        anchors.fill: parent
                        anchors.leftMargin: 4
                        anchors.rightMargin: 4
                        anchors.topMargin: 4
                        anchors.bottomMargin: 4
                        clip: true
                        model: playlistsModel
                        spacing: 1
                        // Rows made ahead of the scroll and recycled behind
                        // it, so scrolling rarely builds a row mid-frame.
                        reuseItems: true
                        cacheBuffer: 600
                        // Row height plus spacing, for drop positions.
                        readonly property int rowPitch: 22
                        ScrollBar.vertical: FadingScrollBar {
                            id: playlistsScrollBar
                        }
                        onContentYChanged: playlistsScrollBar.flash()

                        delegate: PlaylistSidebarRow {
                            id: playlistRow
                            required property int index
                            objectName: "sidebarPlaylist_" + pid
                            // Full width: the scroll bar floats over the
                            // rows' right end, where the + sits.
                            width: playlistsList.width
                            height: playlistsList.rowPitch - playlistsList.spacing
                            theme: root.themePalette
                            selected: root.isPlaylistSelected(pid)
                            renaming: root.renamingPlaylistId === pid
                            canAppend: root.canAppendToActiveTab
                            destinationName: root.activePlaylistTab.name
                            coverUrl: {
                                appController.desktop_art_revision
                                return String(appController.playlist_icon(pid))
                            }
                            onSelectedWithModifiers: modifiers => {
                                root.selectPlaylistById(pid, modifiers)
                                playlistRenameTimer.stop()
                            }
                            onOpened: {
                                playlistRenameTimer.stop()
                                root.renamingPlaylistId = -2
                                appController.open_playlist_tab(pid, name)
                            }
                            onAppendRequested: root.appendPlaylists([pid], root.playlistWorkspace.active)
                            onContextRequested: {
                                if (!selected) {
                                    root.setPlaylistSelectionById([pid])
                                    root.playlistSelectionAnchor = pid
                                }
                                root.playlistMenuPid = pid
                                playlistMenu.popup()
                            }
                            onRenameAccepted: value => {
                                if (root.renamePlaylistById(pid, value)) root.renamingPlaylistId = -2
                            }
                            onRenameCancelled: root.renamingPlaylistId = -2
                            onNavigationRequested: (delta, modifiers) => {
                                const next = Math.max(0, Math.min(playlistsModel.count - 1, index + delta))
                                root.selectPlaylistById(playlistsModel.get(next).pid, modifiers)
                                playlistsList.positionViewAtIndex(next, ListView.Contain)
                                const row = playlistsList.itemAtIndex(next)
                                if (row) row.forceActiveFocus()
                            }
                            onDragStarted: {
                                playlistRenameTimer.stop()
                                playlistsList.interactive = false
                                if (!selected) {
                                    root.setPlaylistSelectionById([pid])
                                    root.playlistSelectionAnchor = pid
                                }
                            }
                            onDragMoved: (x, y) => {
                                root.playlistAppendTarget = root.playlistDragTarget(playlistRow, x, y)
                                const point = playlistRow.mapToItem(playlistsList, x, y)
                                root.playlistInsertIndex = !favorite && !root.playlistAppendTarget
                                        && point.x >= 0 && point.x < playlistsList.width
                                        && point.y >= 0 && point.y < playlistsList.height
                                    ? Math.max(1, Math.min(Math.floor((point.y + playlistsList.contentY) / playlistsList.rowPitch), playlistsModel.count))
                                    : -1
                            }
                            onDragFinished: (x, y) => {
                                const key = root.playlistDragTarget(playlistRow, x, y)
                                if (key) root.appendPlaylists(root.orderedSelectedPlaylistIds(), key)
                                else if (root.playlistInsertIndex >= 0 && !favorite)
                                    root.commitPlaylistDrag(pid, root.playlistInsertIndex)
                                root.resetPlaylistDrag()
                            }
                            onDragCancelled: root.resetPlaylistDrag()
                        }

                        Rectangle {
                            id: playlistInsertIndicator
                            width: parent.width - 8
                            x: 4
                            height: 2
                            radius: 1
                            color: root.palette.highlight
                            visible: root.playlistInsertIndex >= 0
                            y: root.playlistInsertIndex * playlistsList.rowPitch - playlistsList.contentY
                        }

                        maximumFlickVelocity: 12000
                        flickDeceleration: 2200
                        KineticWheelHandler {
                            view: playlistsList
                            orientation: Qt.Vertical
                        }
                    }
                }
                Item {
                    Layout.fillWidth: true
                    Layout.fillHeight: !root.treeSectionExpanded
                        && !root.playlistsSectionExpanded
                }

            }
        }

        Rectangle {
            id: playlistPane
            objectName: "playlistPane"
            SplitView.fillWidth: true
            SplitView.minimumWidth: 320
            color: root.palette.base
            Rectangle {
                anchors.left: parent.left
                anchors.right: parent.right
                anchors.top: parent.top
                // From the very top, behind the playlist tabs, as in the demo.
                height: 340 + playlistWorkspaceBar.height
                gradient: Gradient {
                    GradientStop {
                        position: 0
                        color: Qt.rgba(0x4d / 255, 0x78 / 255, 1,
                            root.baseLuminance < 0.5 ? 0.18 : 0.09)
                    }
                    // Eased: the blue holds near the top, then melts away.
                    GradientStop {
                        position: 0.45
                        color: Qt.rgba(0x4d / 255, 0x78 / 255, 1,
                            root.baseLuminance < 0.5 ? 0.06 : 0.03)
                    }
                    GradientStop { position: 1; color: "transparent" }
                }
            }
            // An album from the whole library, opened from an album's name or
            // cover anywhere a song shows it; over the playlists until closed.
            LibraryAlbumPage {
                id: libraryAlbumPage
                z: 30
                anchors.fill: parent
                app: appController
                theme: root.themePalette
                searchModel: fileTreeModel
                rowLines: root.playlistRowLines
            }
            Rectangle {
                z: 10
                anchors.fill: parent
                anchors.topMargin: playlistWorkspaceBar.height
                color: "transparent"
                border.color: root.palette.highlight
                border.width: 2
                visible: root.playlistAppendTarget === root.playlistWorkspace.active
            }

            ColumnLayout {
                anchors.fill: parent
                spacing: 0

                PlaylistWorkspaceBar {
                    id: playlistWorkspaceBar
                    appendTarget: root.playlistAppendTarget
                    Layout.fillWidth: true
                    Layout.preferredHeight: playlistWorkspaceBar.implicitHeight
                    app: appController
                    workspaceState: root.playlistWorkspace
                    palette: root.palette
                }
                // One editor per open tab, kept alive while hidden, so going
                // back to a tab shows it exactly as it was left.
                Item {
                    id: playlistEditors
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    visible: root.playlistWorkspace.active !== "queue"
                        && root.playlistWorkspace.active !== "home"
                    function active() {
                        for (let i = 0; i < editorRepeater.count; ++i) {
                            const editor = editorRepeater.itemAt(i)
                            if (editor && editor.live) return editor
                        }
                        return null
                    }
                    Repeater {
                        id: editorRepeater
                        model: root.editorTabs
                        PlaylistEditor {
                            required property string key
                            anchors.fill: parent
                            tabKey: key
                            visible: live
                            app: appController
                            workspaceState: root.playlistWorkspace
                            theme: root.themePalette
                            queueSelection: root.selectedRows
                            searchModel: fileTreeModel
                            searchQuery: root.playlistHighlightQuery
                            viewMode: root.playlistViewMode
                            rowLines: root.playlistRowLines
                            defaultRowLines: root.defaultPlaylistRowLines
                            onRowLinesRequested: lines => root.setPlaylistRowLines(lines)
                            onOpenVisualizer: visualizerWindow.openWaveform()
                        }
                    }
                }

                // The pinned Home tab: mixes made for you.
                HomeView {
                    id: homeView
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    visible: root.playlistWorkspace.active === "home"
                    app: appController
                    theme: root.themePalette
                }

                PlaylistSortBar {
                    visible: root.playlistWorkspace.active === "queue"
                        && root.playlistViewMode !== "list"
                    Layout.fillWidth: true
                    Layout.preferredHeight: implicitHeight
                    theme: root.themePalette
                    showLines: root.playlistViewMode === "rows" || root.playlistViewMode === "flow"
                    rowLines: root.playlistRowLines
                    defaultRowLines: root.defaultPlaylistRowLines
                    onRowLinesRequested: lines => root.setPlaylistRowLines(lines)
                    sortColumn: appController.playlist_sort_column
                    sortAscending: appController.playlist_sort_ascending
                    onSortRequested: column => {
                        const selected = appController.sort_playlist(
                            column, root.selectedRows.join(","))
                        root.applyMovedSelection(selected)
                    }
                }

                Item {
                    id: playlistHeaderViewport
                    visible: root.playlistWorkspace.active === "queue"
                        && root.playlistViewMode === "list"
                    Layout.fillWidth: true
                    // Runs over the scroll bar's gutter too, so the header
                    // island is not cut short of the pane's edge there.
                    Layout.preferredHeight: playlistHeader.implicitHeight
                    clip: true

                    PlaylistHeader {
                        id: playlistHeader
                        x: -playlistView.contentX
                        width: Math.max(playlistHeaderViewport.width, totalWidth)
                        height: implicitHeight
                        availableWidth: playlistHeaderViewport.width
                            - playlistView.verticalScrollGutter
                        theme: root.themePalette
                        app: appController
                        savedLayout: appController.playlist_column_layout
                        sortColumn: appController.playlist_sort_column
                        sortAscending: appController.playlist_sort_ascending
                        onSortRequested: column => {
                            const selected = appController.sort_playlist(
                                column, root.selectedRows.join(","))
                            root.applyMovedSelection(selected)
                        }
                        onColumnLayoutChanged: layout =>
                            appController.save_playlist_column_layout(layout)
                    }
                }

                CountPreservingListView {
                    id: playlistView
                    objectName: "queuePlaylistView"
                    visible: root.playlistWorkspace.active === "queue"
                        && !root.playlistTileMode
                    onVisibleChanged: if (!visible) root.playlistDropTarget = -1
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    clip: true
                    rowCount: appController.playlist_count
                    reuseItems: true
                    // Rows built ahead stay in the scene and cost every frame
                    // to draw (two view heights halved the frame rate), so
                    // keep only a short buffer.
                    cacheBuffer: Math.min(height * 1.5, 1200)
                    boundsBehavior: Flickable.StopAtBounds
                    readonly property real verticalScrollGutter:
                        playlistVerticalScrollBar.visible
                            ? playlistVerticalScrollBar.implicitWidth + 4 : 0
                    readonly property real horizontalScrollGutter:
                        playlistHorizontalScrollBar.visible
                            ? playlistHorizontalScrollBar.implicitHeight + 4 : 0
                    // Rows fit the pane; only the column table scrolls sideways.
                    contentWidth: root.playlistViewMode === "rows" ? width
                        : Math.max(width, playlistHeader.totalWidth + verticalScrollGutter)
                    flickableDirection: Flickable.AutoFlickDirection
                    currentIndex: root.selectedRow
                    keyNavigationEnabled: true
                    focus: true
                    highlightMoveDuration: 0
                    maximumFlickVelocity: 12000
                    flickDeceleration: 2200
                    onDraggingChanged: if (dragging) {
                        playlistKineticWheel.stop()
                        playlistHorizontalWheel.stop()
                    }

                    Keys.onReturnPressed: if (root.selectedRow >= 0)
                        appController.play_index(root.selectedRow)
                    Keys.onEnterPressed: if (root.selectedRow >= 0)
                        appController.play_index(root.selectedRow)
                    Keys.onDeletePressed: removeSelectedAction.trigger()
                    Keys.onUpPressed: event => {
                        root.keyboardSelectPlaylistRow(-1, event.modifiers)
                        event.accepted = true
                    }
                    Keys.onDownPressed: event => {
                        root.keyboardSelectPlaylistRow(1, event.modifiers)
                        event.accepted = true
                    }

                    TextMetrics {
                        id: playlistTableAlbumMetrics
                        font.family: "Ubuntu Nerd Font Propo"
                        font.pixelSize: 12
                    }
                    TextMetrics {
                        id: playlistCardAlbumMetrics
                        font.family: "Ubuntu Nerd Font Propo"
                        font.pixelSize: 11
                    }

                    delegate: root.playlistViewMode === "rows" ? queueCardRow : queueTableRow
                    Component {
                        id: queueTableRow
                        PlaylistRow {
                            required property int index
                            width: Math.max(0, playlistView.contentWidth
                                - playlistView.verticalScrollGutter)
                            app: appController
                            columns: playlistHeader
                            albumMetrics: playlistTableAlbumMetrics
                            searchModel: fileTreeModel
                            searchQuery: root.playlistHighlightQuery
                            theme: root.themePalette
                            rowIndex: index
                            selected: root.isPlaylistRowSelected(index)
                            onOpenVisualizer: visualizerWindow.openWaveform()
                            onPressed: (row, modifiers, button) =>
                                root.queueRowPressed(row, modifiers, button)
                            onActivated: row => root.queueRowActivated(row)
                            onDragStarted: row => root.queueRowDragStarted(row)
                            onDragMoved: (viewX, viewY) => root.queueRowDragMoved(viewX, viewY)
                            onDragFinished: (viewX, viewY) =>
                                root.queueRowDragFinished(viewX, viewY)
                            onDragCanceled: root.playlistDropTarget = -1
                        }
                    }
                    Component {
                        id: queueCardRow
                        PlaylistCardRow {
                            required property int index
                            width: Math.max(0, playlistView.width
                                - playlistView.verticalScrollGutter)
                            app: appController
                            albumMetrics: playlistCardAlbumMetrics
                            searchModel: fileTreeModel
                            searchQuery: root.playlistHighlightQuery
                            theme: root.themePalette
                            lines: root.playlistRowLines
                            rowIndex: index
                            selected: root.isPlaylistRowSelected(index)
                            onOpenVisualizer: visualizerWindow.openWaveform()
                            onPressed: (row, modifiers, button) =>
                                root.queueRowPressed(row, modifiers, button)
                            onActivated: row => root.queueRowActivated(row)
                            onDragStarted: row => root.queueRowDragStarted(row)
                            onDragMoved: (viewX, viewY) => root.queueRowDragMoved(viewX, viewY)
                            onDragFinished: (viewX, viewY) =>
                                root.queueRowDragFinished(viewX, viewY)
                            onDragCanceled: root.playlistDropTarget = -1
                        }
                    }
                    ScrollBar.vertical: FadingScrollBar {
                        id: playlistVerticalScrollBar
                        // Away from the window's right edge, so the pointer
                        // grabs the pill rather than the resize border.
                        edgeInset: 10
                        onPressedChanged: if (pressed) {
                            playlistKineticWheel.stop()
                            playlistHorizontalWheel.stop()
                        }
                    }
                    ScrollBar.horizontal: FadingScrollBar {
                        id: playlistHorizontalScrollBar
                        orientation: Qt.Horizontal
                        onPressedChanged: if (pressed)
                            playlistHorizontalWheel.stop()
                    }
                    onContentYChanged: playlistVerticalScrollBar.flash()
                    onContentXChanged: playlistHorizontalScrollBar.flash()

                    footer: Item {
                        width: 1
                        height: playlistView.horizontalScrollGutter
                    }

                    // Physical mouse wheels use Kog's per-frame kinetic
                    // motion on both axes. Touchpad gestures keep their
                    // native pixel precision per axis the same way.
                    KineticWheelHandler {
                        id: playlistKineticWheel
                        view: playlistView
                        orientation: Qt.Vertical
                    }
                    KineticWheelHandler {
                        id: playlistHorizontalWheel
                        view: playlistView
                        orientation: Qt.Horizontal
                    }

                    Item {
                        anchors.fill: parent
                        visible: appController.playlist_count === 0
                        z: -1

                        Repeater {
                            model: Math.ceil(parent.height / 24)

                            Rectangle {
                                required property int index
                                x: 6
                                y: index * 24 + 3
                                width: Math.max(0, parent.width - 12
                                    - playlistView.verticalScrollGutter)
                                height: 18
                                radius: 4
                                visible: index % 2 === 1
                                color: root.palette.alternateBase
                            }
                        }
                    }
                }

                PlaylistCoverGrid {
                    id: queueCoverGrid
                    objectName: "queueCoverGrid"
                    visible: root.playlistWorkspace.active === "queue"
                        && root.playlistTileMode
                    Layout.fillWidth: true
                    Layout.fillHeight: true
                    rowCount: visible ? appController.playlist_count : 0
                    app: appController
                    theme: root.themePalette
                    searchModel: fileTreeModel
                    searchQuery: root.playlistHighlightQuery
                    selectionTest: row => root.isPlaylistRowSelected(row)
                    groupSource: () => appController.album_groups()
                    flow: root.playlistViewMode === "flow"
                    rowLines: root.playlistRowLines
                    onPressed: (row, modifiers, button) =>
                        root.queueRowPressed(row, modifiers, button)
                    onActivated: row => root.queueRowActivated(row)
                    onOpenVisualizer: visualizerWindow.openWaveform()
                    Keys.onReturnPressed: if (root.selectedRow >= 0)
                        appController.play_index(root.selectedRow)
                    Keys.onEnterPressed: if (root.selectedRow >= 0)
                        appController.play_index(root.selectedRow)
                    Keys.onDeletePressed: removeSelectedAction.trigger()
                    // Opening the grid shows where the list was.
                    onVisibleChanged: if (visible && root.selectedRow >= 0)
                        Qt.callLater(() => queueCoverGrid.positionViewAtIndex(
                            root.selectedRow, GridView.Contain))
                }
            }

            PlaylistDropIndicator {
                objectName: "queueDropIndicator"
                rowHeight: root.playlistRowHeight
                view: playlistView
                target: root.playlistDropTarget
                color: root.palette.highlight
                rightInset: playlistView.verticalScrollGutter
                bottomInset: playlistView.horizontalScrollGutter
            }

            DropArea {
                enabled: root.playlistWorkspace.active === "queue"
                x: 0
                y: root.playlistTileMode ? queueCoverGrid.y : playlistView.y
                width: parent.width
                height: root.playlistTileMode ? queueCoverGrid.height
                    : playlistView.height
                onEntered: drag => {
                    if (drag.hasUrls
                            || drag.formats.indexOf("text/uri-list") !== -1)
                        root.playlistDropTarget = root.playlistDropIndex(drag.y)
                }
                onPositionChanged: drag => {
                    if (drag.hasUrls
                            || drag.formats.indexOf("text/uri-list") !== -1)
                        root.playlistDropTarget = root.playlistDropIndex(drag.y)
                }
                onExited: root.playlistDropTarget = -1
                onDropped: drop => {
                    const urls = []
                    if (!drop.hasUrls) {
                        if (drop.formats.indexOf("text/uri-list") === -1)
                            return
                        const uriList = drop.getDataAsString("text/uri-list")
                            .split(/\r?\n/).filter(value => value.length > 0)
                        for (const url of uriList)
                            urls.push(url)
                    } else {
                        for (const url of drop.urls)
                            urls.push(url.toString())
                    }
                    appController.enqueue_urls_json(JSON.stringify(urls))
                    drop.acceptProposedAction()
                    root.playlistDropTarget = -1
                }
            }
        }
    }

    // Crisp 1px sidebar divider (widens to 2px accent tint on hover or active drag)
    Rectangle {
        id: sidebarDivider
        objectName: "sidebarDivider"
        visible: root.sidebarReveal > 0.005
        x: Math.max(0, sidebarPane.width - 1)
        anchors.top: mainSplit.top
        anchors.bottom: mainSplit.bottom
        width: (sidebarResizeHandle.dragging || sidebarResizeHandle.containsMouse) ? 2 : 1
        color: sidebarResizeHandle.dragging ? root.palette.accent
             : sidebarResizeHandle.containsMouse ? Qt.rgba(root.palette.accent.r, root.palette.accent.g, root.palette.accent.b, 0.55)
             : root.palette.mid
        z: 999
        Behavior on color { ColorAnimation { duration: 100 } }
    }

    // Drag-to-resize handle along the right edge of the sidebar (double-click resets to 285px)
    MouseArea {
        id: sidebarResizeHandle
        objectName: "sidebarResizeHandle"
        visible: root.sidebarVisible && root.sidebarReveal > 0.95
        x: sidebarPane.width - 4
        anchors.top: mainSplit.top
        anchors.bottom: mainSplit.bottom
        width: 9
        z: 1000
        hoverEnabled: true
        preventStealing: true
        acceptedButtons: Qt.LeftButton
        cursorShape: Qt.SplitHCursor

        property bool dragging: false
        property bool justReset: false
        property real startX: 0
        property real startWidth: 285

        onPressed: mouse => {
            if (mouse.button !== Qt.LeftButton) return
            const p = mapToItem(null, mouse.x, mouse.y)
            if (p.x < 0 || p.y < 0) return
            justReset = false
            dragging = true
            root.sidebarDragging = true
            startX = p.x
            startWidth = root.effectiveSidebarWidth
            root.sidebarDragWidth = startWidth
        }
        onPositionChanged: mouse => {
            if (!dragging || justReset) return
            if (!(mouse.buttons & Qt.LeftButton)) {
                const finalW = root.sidebarDragWidth
                dragging = false
                root.sidebarDragging = false
                if (finalW >= 170) root.sidebarWidth = finalW
                root.sidebarDragWidth = 0
                mainWindowSettings.saveChanges()
                return
            }
            const p = mapToItem(null, mouse.x, mouse.y)
            if (p.x < 0 || p.y < 0) return
            const maxW = Math.max(170, Math.min(520, Math.round(root.width * 0.48)))
            root.sidebarDragWidth = Math.max(170, Math.min(maxW, Math.round(startWidth + (p.x - startX))))
        }
        onReleased: mouse => {
            if (justReset) {
                justReset = false
                return
            }
            if (!dragging) return
            const finalW = root.sidebarDragWidth
            dragging = false
            root.sidebarDragging = false
            if (finalW >= 170) root.sidebarWidth = finalW
            root.sidebarDragWidth = 0
            mainWindowSettings.saveChanges()
        }
        onCanceled: {
            dragging = false
            justReset = false
            root.sidebarDragging = false
            root.sidebarDragWidth = 0
        }
        onPressedChanged: {
            if (!pressed && dragging) {
                const finalW = root.sidebarDragWidth
                dragging = false
                root.sidebarDragging = false
                if (!justReset && finalW >= 170) root.sidebarWidth = finalW
                root.sidebarDragWidth = 0
                mainWindowSettings.saveChanges()
            }
        }
        onDoubleClicked: mouse => {
            if (mouse.button !== Qt.LeftButton) return
            justReset = true
            dragging = false
            root.sidebarDragging = false
            root.sidebarDragWidth = 0
            root.sidebarWidth = 285
            mainWindowSettings.saveChanges()
        }

        ToolTip.visible: containsMouse && !dragging
        ToolTip.delay: 450
        ToolTip.text: qsTr("Drag to resize · double-click to reset")
    }

    Rectangle {
        parent: root.contentItem.parent
        anchors.fill: parent
        z: 9000
        color: "transparent"
        border.width: 1
        border.color: root.palette.mid
    }

    // ApplicationWindow places the toolbar and playback bar outside contentItem.
    // Each handle must belong to the section under its actual window edge.
    ResizeHandle {
        z: 10000
        edges: Qt.LeftEdge
        width: 8
        anchors { left: parent.left; top: parent.top; topMargin: root.header && root.header.visible ? root.header.height : 0; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.RightEdge
        width: 8
        anchors { right: parent.right; top: parent.top; topMargin: root.header && root.header.visible ? root.header.height : 0; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.LeftEdge
        parent: root.header
        width: 4
        anchors { left: parent.left; top: parent.top; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.RightEdge
        parent: root.header
        width: 4
        anchors { right: parent.right; top: parent.top; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.LeftEdge
        parent: root.footer
        width: 8
        anchors { left: parent.left; top: parent.top; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.RightEdge
        parent: root.footer
        width: 8
        anchors { right: parent.right; top: parent.top; bottom: parent.bottom }
        cursorShape: Qt.SizeHorCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.TopEdge
        parent: root.header
        height: 5
        anchors { left: parent.left; top: parent.top; right: parent.right }
        cursorShape: Qt.SizeVerCursor
    }
    ResizeHandle {
        z: 10000
        edges: Qt.BottomEdge
        parent: root.footer
        height: 8
        anchors { left: parent.left; right: parent.right; bottom: parent.bottom }
        cursorShape: Qt.SizeVerCursor
    }
    ResizeHandle {
        z: 10001
        edges: Qt.TopEdge | Qt.LeftEdge
        parent: root.header
        width: 6
        height: 6
        anchors { left: parent.left; top: parent.top }
        cursorShape: Qt.SizeFDiagCursor
    }
    ResizeHandle {
        id: topRightResizeHandle
        z: 10001
        edges: Qt.TopEdge | Qt.RightEdge
        parent: root.header
        width: 6
        height: 6
        anchors { right: parent.right; top: parent.top }
        cursorShape: Qt.SizeBDiagCursor
    }
    ResizeHandle {
        z: 10001
        edges: Qt.BottomEdge | Qt.LeftEdge
        parent: root.footer
        width: 24
        height: 24
        anchors { left: parent.left; bottom: parent.bottom }
        cursorShape: Qt.SizeBDiagCursor
    }
    ResizeHandle {
        z: 10001
        edges: Qt.BottomEdge | Qt.RightEdge
        parent: root.footer
        width: 24
        height: 24
        anchors { right: parent.right; bottom: parent.bottom }
        cursorShape: Qt.SizeFDiagCursor
    }

    // Native background workers are platform services, separate from the
    // shared views. Browser adapters advertise only services they implement.
    readonly property var serviceCapabilities: JSON.parse(appController.service_capabilities || "{}")
}
