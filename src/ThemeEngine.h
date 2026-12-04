#pragma once
#include <QObject>
#include <QColor>
#include <QImage>
#include <QUrl>
#include <QString>

// Holds theme state for QML and detects the dominant colour of a wallpaper.
class ThemeEngine : public QObject {
    Q_OBJECT
    Q_PROPERTY(QColor accent READ accent NOTIFY changed)
    Q_PROPERTY(QString mode MEMBER m_mode NOTIFY changed)      // dark | light | dynamic
    Q_PROPERTY(qreal blur MEMBER m_blur NOTIFY changed)        // 0..1
    Q_PROPERTY(qreal glass MEMBER m_glass NOTIFY changed)      // panel opacity 0.05..0.6
    Q_PROPERTY(qreal intensity MEMBER m_intensity NOTIFY changed) // 0..1
public:
    explicit ThemeEngine(QObject *parent = nullptr) : QObject(parent) {}
    QColor accent() const;
    // Returns true and sets *out if the image has a clear dominant hue.
    static bool dominantColor(const QImage &img, QColor *out);
    Q_INVOKABLE void useWallpaper(const QUrl &url);      // imported image -> detect colour
    Q_INVOKABLE void setWallpaperAccent(const QColor &c); // built-in wallpapers
signals:
    void changed();
private:
    QString m_mode = "dark";
    qreal m_blur = 0.6, m_glass = 0.22, m_intensity = 0.8;
    QColor m_default{0x1e, 0x6f, 0xff}, m_wall{0x1e, 0x6f, 0xff};
};
