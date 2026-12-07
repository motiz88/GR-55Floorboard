// SPDX-License-Identifier: GPL-2.0-or-later
// This file is part of "GR-55 FloorBoard".

#include "platformFileDialog.h"

#include <QFileDialog>

#if defined(Q_OS_ANDROID) || defined(Q_OS_WASM)

#include <QCoreApplication>
#include <QCryptographicHash>
#include <QDir>
#include <QDirIterator>
#include <QFile>
#include <QFileInfo>
#include <QHash>
#include <QStandardPaths>
#include <QTimer>
#if defined(Q_OS_WASM)
#include <QEventLoop>
#include <QInputDialog>
#include <QRegularExpression>
#include <emscripten.h>
#endif

namespace {

// One folder per dialog: whatever the application writes in it belongs to
// that dialog's file, even if it adds an extension to the name it was given.
struct Slot {
    QString origin;                      // Android: the picked document
    QHash<QString, QByteArray> written;  // file name -> hash of the contents passed on
};

QString root()
{
#if defined(Q_OS_ANDROID)
    return QStandardPaths::writableLocation(QStandardPaths::CacheLocation) + "/picked";
#else
    return QStringLiteral("/tmp/picked");
#endif
}

QHash<QString, Slot> &pickedSlots()
{
    static QHash<QString, Slot> s;
    return s;
}

QByteArray hash(const QByteArray &data)
{
    return QCryptographicHash::hash(data, QCryptographicHash::Sha1);
}

void passOn(Slot &slot, const QString &fileName, const QByteArray &data)
{
#if defined(Q_OS_ANDROID)
    QFile target(slot.origin);
    if (target.open(QIODevice::WriteOnly | QIODevice::Truncate))
        target.write(data);
#else
    QFileDialog::saveFileContent(data, fileName);
#endif
    slot.written[fileName] = hash(data);
}

// Passes on what the application has written since the last look. It writes
// a file in one go from the event loop, so a timer never sees half of it.
void check()
{
    for (auto it = pickedSlots().begin(); it != pickedSlots().end(); ++it) {
        QDirIterator files(it.key(), QDir::Files);
        while (files.hasNext()) {
            const QFileInfo info(files.next());
            QFile file(info.filePath());
            if (!file.open(QIODevice::ReadOnly))
                continue;
            const QByteArray data = file.readAll();
            if (it->written.value(info.fileName()) != hash(data))
                passOn(*it, info.fileName(), data);
        }
    }
}

QString newSlot(const QString &origin, const QString &fileName, const QByteArray *content)
{
    static int count = 0;
    static QTimer *timer = nullptr;
    if (!timer) {
        QDir(root()).removeRecursively();   // copies left by an earlier run
        timer = new QTimer(qApp);
        QObject::connect(timer, &QTimer::timeout, &check);
        timer->start(500);
    }
    const QString dir = root() + "/" + QString::number(++count);
    QDir().mkpath(dir);
    Slot slot;
    slot.origin = origin;
    const QString path = dir + "/" + fileName;
    if (content) {
        QFile file(path);
        if (file.open(QIODevice::WriteOnly))
            file.write(*content);
        file.close();
        slot.written[fileName] = hash(*content);
    }
    pickedSlots().insert(dir, slot);
    return path;
}

QString safeName(QString name)
{
    name.replace('/', '_');
    return name.isEmpty() ? QStringLiteral("file") : name;
}

} // namespace

#if defined(Q_OS_ANDROID)

QString PlatformFileDialog::getOpenFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    const QString uri = QFileDialog::getOpenFileName(parent, caption, dir, filter);
    if (uri.isEmpty() || !uri.startsWith("content:"))
        return uri;
    QFile file(uri);
    if (!file.open(QIODevice::ReadOnly))
        return QString();
    const QByteArray content = file.readAll();
    return newSlot(uri, safeName(QFileInfo(uri).fileName()), &content);
}

QString PlatformFileDialog::getSaveFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    const QString uri = QFileDialog::getSaveFileName(parent, caption, dir, filter);
    if (uri.isEmpty() || !uri.startsWith("content:"))
        return uri;
    return newSlot(uri, safeName(QFileInfo(uri).fileName()), nullptr);
}

#else // Q_OS_WASM

QString PlatformFileDialog::getOpenFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    Q_UNUSED(caption);
    Q_UNUSED(dir);
    QString name;
    QByteArray content;
    QEventLoop loop;
    // The browser's file chooser. It calls back with no name if cancelled.
    QFileDialog::getOpenFileContent(filter, [&](const QString &fileName, const QByteArray &data) {
        name = fileName;
        content = data;
        loop.quit();
    }, parent);
    loop.exec();
    if (name.isEmpty())
        return QString();
    return newSlot(QString(), safeName(QFileInfo(name).fileName()), &content);
}

QString PlatformFileDialog::getSaveFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    Q_UNUSED(dir);
    const QString suggested = "untitled" + QRegularExpression("\\*(\\.[A-Za-z0-9_]+)").match(filter).captured(1);
    // Where the browser has the File System Access API (Chrome, Edge),
    // QFileDialog::saveFileContent() shows the browser's own Save dialog; Qt
    // tests for it by showOpenFilePicker. Elsewhere the file goes to the
    // downloads folder, so ask for the name here.
    if (EM_ASM_INT({ return typeof window.showOpenFilePicker === 'function'; }))
        return newSlot(QString(), suggested, nullptr);
    bool ok = false;
    const QString name = QInputDialog::getText(parent, caption, QObject::tr("File name:"), QLineEdit::Normal,
                                               suggested, &ok);
    if (!ok || name.trimmed().isEmpty())
        return QString();
    return newSlot(QString(), safeName(name.trimmed()), nullptr);
}

#endif

#else // the desktop

QString PlatformFileDialog::getOpenFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    return QFileDialog::getOpenFileName(parent, caption, dir, filter);
}

QString PlatformFileDialog::getSaveFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter)
{
    return QFileDialog::getSaveFileName(parent, caption, dir, filter);
}

#endif
