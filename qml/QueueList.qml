import QtQuick
ListView {
    id: lv
    property color fg: Theme.mode !== "light" ? "#f2f6ff" : "#14213d"
    clip: true; spacing: 8
    delegate: Rectangle {
        width: lv.width; height: 64; radius: 14; color: Qt.rgba(1, 1, 1, 0.08)
        Text { x: 14; y: 8; width: parent.width - 130; text: name; elide: Text.ElideMiddle; color: lv.fg; font.pixelSize: 14 }
        Text { anchors { right: parent.right; rightMargin: 14; top: parent.top; topMargin: 8 }
            text: status; font.pixelSize: 13
            color: status === "done" ? "#3ddc84" : (status === "failed" ? "#ff6b6b" : lv.fg) }
        Rectangle { x: 14; y: 36; width: parent.width - 28; height: 6; radius: 3; color: Qt.rgba(1, 1, 1, 0.15)
            Rectangle { width: parent.width * Math.max(0, pct) / 100; height: 6; radius: 3; color: Theme.accent } }
        Text { x: 14; y: 45; width: parent.width - 28; text: info; elide: Text.ElideRight; color: lv.fg; opacity: 0.7; font.pixelSize: 11 }
    }
}
