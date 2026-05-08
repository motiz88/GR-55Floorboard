/****************************************************************************
**
** Copyright (C) 2007~2021 Colin Willcocks. 
** All rights reserved.
**
** This file is part of "VG-99 FloorBoard".
**
** This program is free software; you can redistribute it and/or modify
** it under the terms of the GNU General Public License as published by
** the Free Software Foundation; either version 2 of the License, or
** (at your option) any later version.
**
** This program is distributed in the hope that it will be useful,
** but WITHOUT ANY WARRANTY; without even the implied warranty of
** MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
** GNU General Public License for more details.
**
** You should have received a copy of the GNU General Public License along
** with this program; if not, write to the Free Software Foundation, Inc.,
** 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA. 
**
****************************************************************************/

#ifndef PATCHWRITEDIALOG_H
#define PATCHWRITEDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QPushButton>
#include <QComboBox>
#include "sysxWriter.h"


class patchWriteDialog : public QWidget
{
    Q_OBJECT

public:
    patchWriteDialog();
    ~patchWriteDialog();
    QString msg;

signals:
    void setStatusMessage(QString message);
    void setStatusProgress(int value);
    void setStatusSymbol(int value);
    void setdeBugStatusMessage(QString message);
    void updateNameSignal(QString, int, int);
    void fileUpdateSignal();

public slots:
    void writeToMemory();
    void saveToFile();
    void getTempPatch();
    void updatePatchNumber();

private slots:
    void comboValueChanged(int value);
    void write_finished();
    void close();
    void setPatchChange();

private: 
    QComboBox *patchListCombo;
    QPushButton *writeButton;
    QPushButton *cancelButton;
    QPushButton *save2FileButton;
    int patch;
    int bank;
    QString patchName;
    QList<QString> patchList;
    bool failed;
    QString hex1;
    QString hex3;
    QString addrMSB;
    sysxWriter file;
    int midiBank;
    int midiPatch;
};

#endif // patchWriteDialog_H
