#include "ConverterBackend.h"
#include <QCoreApplication>
#include <QDesktopServices>
#include <QDir>
#include <QFile>
#include <QFileInfo>
#include <QSettings>
#include <QStandardPaths>
#include <algorithm>

static QString exeName(const QString &n) {
#ifdef Q_OS_WIN
    return n + ".exe";
#else
    return n;
#endif
}

QString ConverterBackend::findTool(const QString &name) const {
    QStringList dirs;
    QString custom = QSettings().value("ffmpegPath").toString();
    if (!custom.isEmpty()) dirs << QFileInfo(custom).absolutePath();
    QString env = qEnvironmentVariable("SHINOVA_FFMPEG_DIR");
    if (!env.isEmpty()) dirs << env;
    QString app = QCoreApplication::applicationDirPath();
    dirs << app + "/ffmpeg" << app;
    for (const QString &d : dirs) {
        QFileInfo fi(d + "/" + exeName(name));
        if (fi.isFile()) return fi.absoluteFilePath();
    }
    return QStandardPaths::findExecutable(name);
}

double ConverterBackend::duration(const QString &file) const {
    QString probe = findTool("ffprobe");
    if (probe.isEmpty()) return 0;
    QProcess p;
    p.start(probe, {"-v", "error", "-show_entries", "format=duration", "-of", "default=nw=1:nk=1", file});
    if (!p.waitForFinished(15000)) return 0;
    return QString::fromUtf8(p.readAllStandardOutput()).trimmed().toDouble();
}

QStringList ConverterBackend::buildArgs(const QString &f, const QString &q, bool copy) {
    const int qi = q == "high" ? 0 : (q == "balanced" ? 1 : 2);
    const bool audioOnly = (f == "mp3" || f == "wav");
    QStringList a;
    if (audioOnly) a << "-vn"; else a << "-map" << "0:v?" << "-map" << "0:a?";
    if (copy) return a << "-c" << "copy";
    const char *crf[] = {"18", "23", "28"}, *preset[] = {"medium", "fast", "veryfast"};
    const char *ab[] = {"256k", "192k", "128k"};
    if (f == "mp4" || f == "mov" || f == "mkv") {
        a << "-c:v" << "libx264" << "-preset" << preset[qi] << "-crf" << crf[qi] << "-pix_fmt" << "yuv420p"
          << "-c:a" << "aac" << "-b:a" << ab[qi];
        if (f == "mp4" || f == "mov") a << "-movflags" << "+faststart";
    } else if (f == "webm") {
        const char *v[] = {"24", "31", "36"}, *cpu[] = {"2", "4", "5"};
        a << "-c:v" << "libvpx-vp9" << "-b:v" << "0" << "-crf" << v[qi] << "-deadline" << "good"
          << "-cpu-used" << cpu[qi] << "-row-mt" << "1" << "-c:a" << "libopus" << "-b:a" << ab[qi];
    } else if (f == "avi") {
        const char *v[] = {"2", "5", "9"}, *aq[] = {"2", "4", "6"};
        a << "-c:v" << "mpeg4" << "-q:v" << v[qi] << "-c:a" << "libmp3lame" << "-q:a" << aq[qi];
    } else if (f == "mp3") {
        const char *aq[] = {"0", "2", "5"};
        a << "-c:a" << "libmp3lame" << "-q:a" << aq[qi];
    } else if (f == "wav") {
        a << "-c:a" << "pcm_s16le";
    }
    return a;
}

QString ConverterBackend::uniqueOutput(const QString &dir, const QString &base, const QString &ext) {
    QString p = dir + "/" + base + "." + ext;
    for (int n = 1; QFile::exists(p); ++n) p = dir + "/" + base + " (" + QString::number(n) + ")." + ext;
    return QDir::cleanPath(p);
}

void ConverterBackend::start(int id, const QString &input, const QString &outDir,
                             const QString &format, const QString &quality, bool copy) {
    if (m_proc) return;
    QString ff = findTool("ffmpeg");
    if (ff.isEmpty()) { emit finished(id, false, "FFmpeg not found. Open Settings to locate it.", ""); return; }
    if (!QFileInfo::exists(input)) { emit finished(id, false, "Input file not found.", ""); return; }
    QDir().mkpath(outDir);
    m_out = uniqueOutput(outDir, QFileInfo(input).completeBaseName(), extFor(format));
    m_id = id; m_dur = duration(input); m_cancel = false; m_copy = copy;
    m_err.clear(); m_buf.clear(); m_us = 0; m_speed = 0;
    QStringList a{"-hide_banner", "-nostdin", "-y", "-i", input};
    a << buildArgs(format, quality, copy) << "-progress" << "pipe:1" << "-nostats" << m_out;
    m_proc = new QProcess(this);
    connect(m_proc, &QProcess::readyReadStandardOutput, this, [this] {
        m_buf += QString::fromUtf8(m_proc->readAllStandardOutput());
        int nl;
        while ((nl = m_buf.indexOf('\n')) >= 0) { parseLine(m_buf.left(nl).trimmed()); m_buf.remove(0, nl + 1); }
    });
    connect(m_proc, &QProcess::readyReadStandardError, this, [this] {
        m_err += QString::fromUtf8(m_proc->readAllStandardError());
        if (m_err.size() > 6000) m_err = m_err.right(4000);
    });
    connect(m_proc, &QProcess::finished, this, [this](int code, QProcess::ExitStatus) {
        m_proc->deleteLater(); m_proc = nullptr; emit busyChanged();
        if (m_cancel) { QFile::remove(m_out); emit finished(m_id, false, "Cancelled", ""); return; }
        if (code == 0 && QFileInfo::exists(m_out)) { emit progress(m_id, 100, ""); emit finished(m_id, true, "Done", m_out); return; }
        QFile::remove(m_out);
        QStringList lines = m_err.split('\n', Qt::SkipEmptyParts);
        QString msg = lines.mid(std::max<qsizetype>(0, lines.size() - 2)).join(" ").trimmed();
        if (m_copy) msg = "Stream copy is not possible for this file/format. Turn it off to re-encode. (" + msg + ")";
        emit finished(m_id, false, msg.isEmpty() ? "Conversion failed." : msg, "");
    });
    m_proc->start(ff, a);
    emit busyChanged();
}

void ConverterBackend::parseLine(const QString &l) {
    if (l.startsWith("out_time_us=") || l.startsWith("out_time_ms=")) m_us = l.mid(12).toLongLong();
    else if (l.startsWith("speed=")) m_speed = l.mid(6).remove('x').trimmed().toDouble();
    else if (l.startsWith("progress=")) {
        double t = m_us / 1e6;
        int pct = m_dur > 0 ? std::min(99, int(t / m_dur * 100)) : -1;
        QString info = m_speed > 0 ? QString::number(m_speed, 'f', 1) + "x" : "";
        if (m_speed > 0 && m_dur > 0) {
            int rem = int(std::max(0.0, (m_dur - t) / m_speed));
            info += QString(" · %1:%2 left").arg(rem / 60).arg(rem % 60, 2, 10, QChar('0'));
        }
        emit progress(m_id, pct, info);
    }
}

void ConverterBackend::cancel() { if (m_proc) { m_cancel = true; m_proc->kill(); } }

void ConverterBackend::setFfmpegPath(const QUrl &f) {
    QSettings().setValue("ffmpegPath", f.toLocalFile()); emit ffmpegChanged();
}
QString ConverterBackend::defaultOutDir() const {
    QString d = QStandardPaths::writableLocation(QStandardPaths::MoviesLocation);
    return (d.isEmpty() ? QDir::homePath() : d) + "/SHINOVA";
}
QString ConverterBackend::getSetting(const QString &k, const QString &d) const { return QSettings().value(k, d).toString(); }
void ConverterBackend::setSetting(const QString &k, const QString &v) { QSettings().setValue(k, v); }
void ConverterBackend::openFolder(const QString &p) const { QDesktopServices::openUrl(QUrl::fromLocalFile(p)); }
