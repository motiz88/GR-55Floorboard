// SPDX-License-Identifier: GPL-2.0-or-later
// This file is part of "GR-55 FloorBoard".

#ifndef PLATFORMFILEDIALOG_H
#define PLATFORMFILEDIALOG_H

#include <QString>

class QWidget;

// QFileDialog::getOpenFileName() and getSaveFileName(), returning a path that
// QFile can open and whose name and extension are the file's own.
//
// On the desktop these are QFileDialog's. Android's file picker returns
// content:// addresses and a browser gives the page no paths at all, so there
// the picked file is copied to a private folder under its own name, and
// whatever the application then writes there goes back: to the picked
// document on Android, and to the browser's downloads on the web.
namespace PlatformFileDialog {
QString getOpenFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter);
QString getSaveFileName(QWidget *parent, const QString &caption, const QString &dir, const QString &filter);
}

#endif // PLATFORMFILEDIALOG_H
