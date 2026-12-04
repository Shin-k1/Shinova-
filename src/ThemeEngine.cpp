#include "ThemeEngine.h"
#include <algorithm>
#include <cmath>

bool ThemeEngine::dominantColor(const QImage &src, QColor *out) {
    if (src.isNull()) return false;
    QImage img = src.scaled(64, 64, Qt::KeepAspectRatio, Qt::SmoothTransformation)
                     .convertToFormat(QImage::Format_RGB32);
    constexpr int BINS = 36;
    double w[BINS] = {}, r[BINS] = {}, g[BINS] = {}, b[BINS] = {};
    for (int y = 0; y < img.height(); ++y)
        for (int x = 0; x < img.width(); ++x) {
            QColor c = img.pixelColor(x, y);
            double h = c.hsvHueF();
            if (h < 0) continue;                         // grey: no hue
            double wt = c.hsvSaturationF() * c.valueF(); // vivid + bright pixels count more
            int k = std::min(int(h * 360.0 / 10.0), BINS - 1);
            w[k] += wt; r[k] += wt * c.redF(); g[k] += wt * c.greenF(); b[k] += wt * c.blueF();
        }
    int best = int(std::max_element(w, w + BINS) - w);
    if (w[best] < 40.0) return false;                    // wallpaper is basically grey
    QColor avg = QColor::fromRgbF(r[best] / w[best], g[best] / w[best], b[best] / w[best]);
    // Keep the accent vivid and readable regardless of wallpaper
    *out = QColor::fromHsvF(avg.hsvHueF(),
                            std::clamp<double>(avg.hsvSaturationF(), 0.55, 1.0),
                            std::clamp<double>(avg.valueF(), 0.72, 1.0));
    return true;
}

QColor ThemeEngine::accent() const {
    QColor base = (m_mode == "dynamic") ? m_wall : m_default;
    QColor neutral(0x6b, 0x7c, 0x99);   // lower intensity blends toward neutral
    auto mix = [&](int a, int n) { return int(n + (a - n) * m_intensity); };
    return QColor(mix(base.red(), neutral.red()), mix(base.green(), neutral.green()),
                  mix(base.blue(), neutral.blue()));
}

void ThemeEngine::useWallpaper(const QUrl &url) {
    QImage img(url.isLocalFile() ? url.toLocalFile() : url.toString());
    QColor c;
    m_wall = dominantColor(img, &c) ? c : m_default;
    emit changed();
}

void ThemeEngine::setWallpaperAccent(const QColor &c) { m_wall = c; emit changed(); }
