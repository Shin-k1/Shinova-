
    FileDialog {
        id: files
        fileMode: FileDialog.OpenFiles
        nameFilters: ["Media (*.mp4 *.mkv *.mov *.avi *.webm *.mp3 *.wav)"]

        onAccepted: {
            for (var i = 0; i < selectedFiles.length; i++) {
                var u = selectedFiles[i]
                queue.append({
                    name: u.toString().split("/").pop(),
                    url: u.toString()
                })
            }
        }
    }

    FileDialog {
        id: wallDialog
        nameFilters: ["Images (*.png *.jpg *.jpeg *.webp *.bmp)"]

        onAccepted: {
            app.wallSrc = selectedFile
            app.custom = true
            Theme.useWallpaper(selectedFile)
            Theme.mode = "dynamic"
        }
    }
}
import QtQuick
import QtQuick.Layouts
import QtQuick.Effects
import QtQuick.Dialogs

Window {
    id: app
    width: 1180; height: 720; minimumWidth: 960; minimumHeight: 600
    visible: true; title: "SHINOVA Media Converter"; color: "#0a1224"

    property bool dark: Theme.mode !== "light"
    property color fg: dark ? "#f2f6ff" : "#14213d"
    property int page: 0
    property bool custom: false
    property url wallSrc
    property color g1: "#0b1f5c"; property color g2: "#1e6fff"
    readonly property var pages: ["Home", "Queue", "History", "Settings", "Appearance", "About"]
    readonly property var walls: [
        { n: "Electric", a: "#1e6fff", c1: "#0b1f5c", c2: "#1e6fff" },
        { n: "Crimson",  a: "#ff3b4e", c1: "#3a0a14", c2: "#d6283c" },
        { n: "Emerald",  a: "#20c27a", c1: "#06281c", c2: "#1faa6c" },
        { n: "Graphite", a: "#7aa2ff", c1: "#0e1118", c2: "#2b3447" } ]
    ListModel { id: queue }

    // wallpaper, blurred on the GPU (blur adjustable)
    Item {
        anchors.fill: parent
        layer.enabled: true
        layer.effect: MultiEffect { blurEnabled: true; blurMax: 64; blur: Theme.blur; autoPaddingEnabled: false }
        Rectangle { anchors.fill: parent; visible: !app.custom
            gradient: Gradient { GradientStop { position: 0; color: app.g1 } GradientStop { position: 1; color: app.g2 } } }
        Image { anchors.fill: parent; visible: app.custom; source: app.wallSrc; fillMode: Image.PreserveAspectCrop; asynchronous: true }
    }
    Rectangle { anchors.fill: parent; color: app.dark ? Qt.rgba(0, 0, 0, 0.38) : Qt.rgba(1, 1, 1, 0.35) } // readability scrim

    RowLayout {
        anchors.fill: parent; anchors.margins: 18; spacing: 16
        GlassPanel {   // sidebar
            Layout.preferredWidth: 220; Layout.fillHeight: true
            ColumnLayout {
                anchors.fill: parent; anchors.margins: 14; spacing: 6
                Text { text: "SHINOVA"; font { pixelSize: 26; bold: true; italic: true } color: app.fg; Layout.bottomMargin: 14 }
                Repeater {
                    model: app.pages
                    Rectangle {
                        Layout.fillWidth: true; height: 44; radius: 14
                        color: app.page === index ? Theme.accent : (ma.containsMouse ? Qt.rgba(1,1,1,0.10) : "transparent")
                        Behavior on color { ColorAnimation { duration: 150 } }
                        Text { anchors.verticalCenter: parent.verticalCenter; x: 16; text: modelData
                               color: app.page === index ? "white" : app.fg; font.pixelSize: 15 }
                        Text { visible: index === 1; anchors { right: parent.right; rightMargin: 14; verticalCenter: parent.verticalCenter }
                               text: queue.count; color: app.fg; font.pixelSize: 13 }
                        MouseArea { id: ma; anchors.fill: parent; hoverEnabled: true; onClicked: app.page = index }
                    }
                }
                Item { Layout.fillHeight: true }
                Text { text: "Convert. Create. Enjoy."; color: app.fg; opacity: 0.8; Layout.alignment: Qt.AlignHCenter }
            }
        }
        StackLayout {
            Layout.fillWidth: true; Layout.fillHeight: true
            currentIndex: app.page === 0 ? 0 : (app.page === 4 ? 1 : 2)

            RowLayout {   // HOME
                spacing: 16
                ColumnLayout {
                    Layout.fillWidth: true; spacing: 16
                    GlassPanel {
                        Layout.fillWidth: true; Layout.fillHeight: true
                        DropArea { id: drop; anchors.fill: parent
                          onDropped: (drop) => {
    for (var i = 0; i < drop.urls.length; i++) {
        var u = drop.urls[i]
        queue.append({
            name: u.toString().split("/").pop(),
            url: u.toString()
        })
    }
}
}
                        Rectangle { anchors.fill: parent; anchors.margins: 14; radius: 16; color: "transparent"
                            border.width: 2; border.color: drop.containsDrag ? Theme.accent : Qt.rgba(1,1,1,0.35) }
                        ColumnLayout { anchors.centerIn: parent; spacing: 10
Text {
    text: "Drop your media files here"
    color: app.fg
    font.pixelSize: 26
    font.bold: true
    Layout.alignment: Qt.AlignHCenter
}                         Text { text: "Video · Audio · Batch files"; color: app.fg; opacity: 0.8; Layout.alignment: Qt.AlignHCenter }
                            Rectangle { Layout.alignment: Qt.AlignHCenter; width: 190; height: 50; radius: 25; color: Theme.accent
                                Text { anchors.centerIn: parent; text: "+  Choose Files"; color: "white"; font { pixelSize: 16; bold: true } }
                                MouseArea { anchors.fill: parent; cursorShape: Qt.PointingHandCursor; onClicked: files.open() } }
                        }
                    }
                    GlassPanel {
                        Layout.fillWidth: true; Layout.preferredHeight: 170
                        Text { x: 18; y: 14; text: "Conversion Queue"; color: app.fg; font { pixelSize: 16; bold: true } }
                        Text { visible: queue.count === 0; anchors.centerIn: parent; text: "No files in queue — add files to get started"; color: app.fg; opacity: 0.75 }
                        ListView { anchors { fill: parent; topMargin: 46; margins: 16 } clip: true; model: queue
                            delegate: Text { text: name; color: app.fg; height: 26; elide: Text.ElideMiddle; width: ListView.view.width } }
                    }
                }
                ColumnLayout {
                    Layout.preferredWidth: 270; Layout.fillHeight: true; spacing: 16
                    Repeater { model: [["Output Format", "MP4"], ["Quality", "High Quality"], ["Advanced Options", "›"]]
                        GlassPanel { Layout.fillWidth: true; Layout.preferredHeight: 96
                            Text { x: 18; y: 14; text: modelData[0]; color: app.fg; font { pixelSize: 15; bold: true } }
                            Text { x: 18; y: 50; text: modelData[1]; color: app.fg; font.pixelSize: 18 } } }
                    Item { Layout.fillHeight: true }
                    Rectangle { Layout.fillWidth: true; height: 64; radius: 22; color: Theme.accent; opacity: queue.count ? 1 : 0.55
                        Text { anchors.centerIn: parent; text: "⚡  Convert"; color: "white"; font { pixelSize: 22; bold: true } } }
                }
            }

            GlassPanel {   // APPEARANCE
                ColumnLayout { anchors.fill: parent; anchors.margins: 24; spacing: 16
                    Text { text: "Appearance"; color: app.fg; font { pixelSize: 24; bold: true } }
                    RowLayout { spacing: 10
                        Repeater { model: ["dark", "light", "dynamic"]
                            Rectangle { width: 110; height: 38; radius: 19; color: Theme.mode === modelData ? Theme.accent : Qt.rgba(1,1,1,0.12)
                                Text { anchors.centerIn: parent; text: modelData.charAt(0).toUpperCase() + modelData.slice(1); color: Theme.mode === modelData ? "white" : app.fg }
                                MouseArea { anchors.fill: parent; onClicked: Theme.mode = modelData } } } }
                    Text { text: "Wallpapers"; color: app.fg; font { pixelSize: 16; bold: true } }
                    RowLayout { spacing: 12
                        Repeater { model: app.walls
                            Rectangle { width: 120; height: 76; radius: 14; border.width: 1; border.color: Qt.rgba(1,1,1,0.4)
                                gradient: Gradient { GradientStop { position: 0; color: modelData.c1 } GradientStop { position: 1; color: modelData.c2 } }
                                Text { anchors { bottom: parent.bottom; left: parent.left; margins: 8 } text: modelData.n; color: "white"; font.pixelSize: 12 }
                                MouseArea { anchors.fill: parent; onClicked: { app.custom = false; app.g1 = modelData.c1; app.g2 = modelData.c2; Theme.setWallpaperAccent(modelData.a) } } } }
                        Rectangle { width: 120; height: 76; radius: 14; color: Qt.rgba(1,1,1,0.12); border.width: 1; border.color: Qt.rgba(1,1,1,0.4)
                            Text { anchors.centerIn: parent; text: "+ Import"; color: app.fg }
                            MouseArea { anchors.fill: parent; onClicked: wallDialog.open() } }
                    }
                    Repeater { model: [["Blur", "blur", 0, 1], ["Transparency", "glass", 0.05, 0.6], ["Colour intensity", "intensity", 0.2, 1]]
                        RowLayout { Layout.fillWidth: true; spacing: 14
                            Text { text: modelData[0]; color: app.fg; Layout.preferredWidth: 130 }
                            Rectangle { Layout.fillWidth: true; height: 8; radius: 4; color: Qt.rgba(1,1,1,0.2)
                                property real v: (Theme[modelData[1]] - modelData[2]) / (modelData[3] - modelData[2])
                                Rectangle { width: parent.width * parent.v; height: 8; radius: 4; color: Theme.accent }
                                MouseArea { anchors.fill: parent; anchors.topMargin: -10; anchors.bottomMargin: -10
                                    onPositionChanged: (m) => { if (pressed) Theme[modelData[1]] = modelData[2] + Math.max(0, Math.min(1, m.x / width)) * (modelData[3] - modelData[2]) }
                                    onPressed: (m) => Theme[modelData[1]] = modelData[2] + Math.max(0, Math.min(1, m.x / width)) * (modelData[3] - modelData[2]) } } } }
                    Item { Layout.fillHeight: true }
                }
            }

            GlassPanel { Text { anchors.centerIn: parent; text: app.pages[app.page] + " — coming in a later stage"; color: app.fg; font.pixelSize: 18 } }
        }
    }
    FileDialog { id: files; fileMode: FileDialog.OpenFiles; nameFilters: ["Media (*.mp4 *.mkv *.mov *.avi *.webm *.mp3 *.wav)"]
     onAccepted: {
    for (var i = 0; i < selectedFiles.length; i++) {
        var u = selectedFiles[i]
        queue.append({
            name: u.toString().split("/").pop(),
            url: u.toString()
        })
    }
}
    FileDialog { id: wallDialog; nameFilters: ["Images (*.png *.jpg *.jpeg *.webp *.bmp)"]
        onAccepted: { app.wallSrc = selectedFile; app.custom = true; Theme.useWallpaper(selectedFile); Theme.mode = "dynamic" } }
}
