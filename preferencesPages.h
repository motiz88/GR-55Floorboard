/****************************************************************************
**
** Copyright (C) 2007~2023 Colin Willcocks.
** Copyright (C) 2005~2007 Uco Mesdag. 
** All rights reserved.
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

#ifndef PREFERENCESPAGES_H
#define PREFERENCESPAGES_H

#include <QWidget>
#include <QtWidgets>
#include <QSpinBox>
#include <QRadioButton>
#include "midiIO.h"
#include "bluetoothIO.h"

class GeneralPage : public QWidget
{
    Q_OBJECT

public:
    GeneralPage(QWidget *parent = 0);
    QLineEdit* dirEdit;

public slots:
    void browseDir();
};

class MidiPage : public QWidget
{
        Q_OBJECT
public:
    MidiPage(QWidget *parent = 0);
    midiIO* midi;
    bluetoothIO *bluetooth;
    QComboBox* midiInCombo;
    QComboBox* midiOutCombo;
    QComboBox* btCombo;
    QCheckBox* autoCheckBox;
    QComboBox* sourceCombo;
    QCheckBox* dBugCheckBox;
    QSpinBox* midiTxChSpinBox;
    QTimer* timerM;
    QTimer* timerB;
    int midiInDeviceID;
    int midiOutDeviceID;
    QString midiInDeviceName;
    QString midiOutDeviceName;
    QString btDeviceName;
    int devSrc;
    QLabel* midiInLabel;
    QLabel* midiOutLabel;
    QLabel* btLabel;

public slots:
    void updateDevice();
    void updateBtDevice();
    void midiInDeviceChanged(int value);
    void midiOutDeviceChanged(int value);
    void btDeviceChanged(int value);
    void sourceChanged(int value);
};

class WindowPage : public QWidget
{
public:
    WindowPage(QWidget *parent = 0);
    QCheckBox* windowCheckBox;
    QCheckBox* sidepanelCheckBox;
    QCheckBox* singleWindowCheckBox;
    QCheckBox* autoRatioCheckBox;
    QCheckBox* splashCheckBox;
    QDoubleSpinBox* ratioSpinBox;
    QDoubleSpinBox* fontRatioSpinBox;
};

class LanguagePage : public QWidget
{
public:
    LanguagePage(QWidget *parent = 0);
    QRadioButton* englishButton;
    QRadioButton* frenchButton;
    QRadioButton* germanButton;
    QRadioButton* portugueseButton;
    QRadioButton* spanishButton;
    QRadioButton* japaneseButton;
    QRadioButton* chineseButton;
};

class StylePage : public QWidget
{
public:
    StylePage(QWidget *parent = 0);
    QRadioButton* standardButton;
    QRadioButton* plastiqueButton;
    QRadioButton* cdeButton;
    QRadioButton* motifButton;
    QRadioButton* blueButton;
    QRadioButton* blackButton;
    QRadioButton* aquaButton;
    QRadioButton* greenButton;
    QRadioButton* whiteButton;
};

#endif // PREFERENCESPAGES_H
