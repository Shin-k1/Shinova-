import QtQuick
// Frosted panel: tinted translucent fill, soft border, rounded corners.
Rectangle {
    property bool dark: Theme.mode !== "light"
    radius: 20
    color: dark ? Qt.rgba(Theme.accent.r * 0.18, Theme.accent.g * 0.18, Theme.accent.b * 0.25 + 0.04, Theme.glass + 0.12)
                : Qt.rgba(1, 1, 1, Theme.glass + 0.25)
    border.width: 1
    border.color: dark ? Qt.rgba(1, 1, 1, 0.16) : Qt.rgba(1, 1, 1, 0.6)
}
