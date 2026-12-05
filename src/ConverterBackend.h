#pragma once
#include <QObject>
#include <QProcess>
#include <QStringList>
#include <QUrl>

// Runs FFmpeg as a separate process (never loads media into RAM), parses progress.
class ConverterBackend : public QObject {
    Q_OBJECT
    Q_PROPERTY(QString ffmpegPath READ ffmpegPath NOTIFY ffmpegChanged)
    Q_PROPERTY(bool ffmpegFound READ ffmpegFound NOTIFY ffmpegChanged)
    Q_PROPERTY(bool busy READ busy NOTIFY busyChanged)
public:
    explicit ConverterBackend(QObject *parent = nullptr) : QObject(parent) {}
    QString ffmpegPath() const { return findTool("ffmpeg"); }
    bool ffmpegFound() const { return !findTool("ffmpeg").isEmpty(); }
    bool busy() const { return m_proc != nullptr; }

    static QStringList buildArgs(const QString &format, const QString &quality, bool streamCopy);
    static QString extFor(const QString &format) { return format.toLower(); }
    static QString uniqueOutput(const QString &dir, const QString &base, const QString &ext);

    Q_INVOKABLE void start(int id, const QString &input, const QString &outDir,
                           const QString &format, const QString &quality, bool streamCopy);
    Q_INVOKABLE void cancel();
    Q_INVOKABLE void setFfmpegPath(const QUrl &file);
    Q_INVOKABLE QString urlToPath(const QUrl &u) const { return u.toLocalFile(); }
    Q_INVOKABLE QString defaultOutDir() const;
    Q_INVOKABLE QString getSetting(const QString &key, const QString &def) const;
    Q_INVOKABLE void setSetting(const QString &key, const QString &value);
    Q_INVOKABLE void openFolder(const QString &path) const;
signals:
    void progress(int id, int percent, const QString &info);
    void finished(int id, bool ok, const QString &message, const QString &outPath);
    void ffmpegChanged();
    void busyChanged();
private:
    QString findTool(const QString &name) const;
    double duration(const QString &file) const;
    void parseLine(const QString &line);
    QProcess *m_proc = nullptr;
    int m_id = 0; double m_dur = 0, m_speed = 0; qint64 m_us = 0;
    bool m_cancel = false, m_copy = false;
    QString m_out, m_err, m_buf;
};
