/****************************************************************************
**
** Copyright (C) 2007~2023 Colin Willcocks. 
** All rights reserved.
**
** This file is part of "GR-55 FloorBoard".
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

#ifndef BULKEDITDIALOG_H
#define BULKEDITDIALOG_H

#include <QDialog>
#include <QLabel>
#include <QProgressBar>
#include <QSpinBox>
#include <QCheckBox>
#include <QRadioButton>
#include <QPushButton>
#include <QComboBox>
//#include "SysxIO.h"


class bulkEditDialog : public QWidget
{
    Q_OBJECT

public:
    bulkEditDialog(QList<int> partStart, QList<int> partLength, QList<QString> partHex1, QList<QString> partHex3);
    ~bulkEditDialog();
    QString msg;

signals:
    void setStatusMessage(QString message);
    void setStatusProgress(int value);
    void setStatusSymbol(int value);
    void setdeBugStatusMessage(QString message);

public slots:
    void sendData();
    void prepareData();
    void bulkStatusProgress(int value);
    void sendSequence(QString value);
    void sendPatch(QString data);

private slots:
    void comboValueChanged(int value);
    void pageClose();

private: 
    QComboBox* startPatchCombo;
    QComboBox* finishPatchCombo;
    QLineEdit* finishRange;
    QProgressBar* progressBar;
    QLabel* progressLabel;
    QLabel* bytesLabel;
    QPushButton* startButton;
    QPushButton* cancelButton;
    QPushButton* completedButton;
    int start;
    int finish;
    int patchRange;
    int progress;
    QList<int> partialStart;
    QList<int> partialLength;
    int range;
    int patch;
    int bank;
    int steps;
    int dataSent;
    QString patchName;
    QString partialData;
    QString bulk;
    QList<QString> patchList;
    bool failed;
    QList<QString> hex1;
    QList<QString> hex3;
    QString addrMSB;
    QTimer* timer;
};

#endif // bulkEditDialog_H
