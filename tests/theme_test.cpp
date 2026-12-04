#include "ThemeEngine.h"
#include <QGuiApplication>
#include <cstdio>
static int fails = 0;
static void check(const char *name, QRgb px, int lo, int hi, bool expectFound = true) {
    QImage im(120, 80, QImage::Format_RGB32); im.fill(px);
    QColor c; bool ok = ThemeEngine::dominantColor(im, &c);
    bool pass = (ok == expectFound) && (!expectFound || (c.hue() >= lo && c.hue() <= hi));
    std::printf("%-6s found=%d hue=%d -> %s\n", name, ok, ok ? c.hue() : -1, pass ? "PASS" : "FAIL");
    fails += !pass;
}
int main(int argc, char **argv) {
    QGuiApplication app(argc, argv);
    check("red",   qRgb(200, 30, 30), 0, 10);
    check("green", qRgb(30, 200, 60), 110, 150);
    check("blue",  qRgb(30, 90, 220), 210, 235);
    check("grey",  qRgb(128, 128, 128), 0, 0, false);
    return fails;
}
