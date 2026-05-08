/****************************************************************************
**
** Copyright (C) 2007~2023 Colin Willcocks. 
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

#include <QtWidgets>
#include "preferencesPages.h"
#include "Preferences.h"
#include "SysxIO.h"
#include "midiIO.h"
#include "bluetoothIO.h"

#include <iostream>
#include <cstdlib>

GeneralPage::GeneralPage(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    QString dir = preferences->getPreferences("General", "Files", "dir");

    QGroupBox *patchGroup = new QGroupBox(QObject::tr("Patch folder"));

    QLabel *descriptionLabel = new QLabel(QObject::tr("Select the default folder for storing patches."));
    QLabel *dirLabel = new QLabel(QObject::tr("Default patch folder:"));
    QLineEdit *dirEdit = new QLineEdit(dir);
    QPushButton *browseButton = new QPushButton(QObject::tr("Browse"));

    connect(browseButton, SIGNAL(clicked()), this, SLOT(browseDir()));

    this->dirEdit = dirEdit;

    QHBoxLayout *dirEditLayout = new QHBoxLayout;
    dirEditLayout->addWidget(dirEdit);
    dirEditLayout->addWidget(browseButton);

    QVBoxLayout *dirLayout = new QVBoxLayout;
    dirLayout->addWidget(descriptionLabel);
    dirLayout->addSpacing(12);
    dirLayout->addWidget(dirLabel);
    dirLayout->addLayout(dirEditLayout);

    QVBoxLayout *patchLayout = new QVBoxLayout;
    patchLayout->addLayout(dirLayout);
    patchGroup->setLayout(patchLayout);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(patchGroup);
    mainLayout->addStretch(1);
    setLayout(mainLayout);
}

MidiPage::MidiPage(QWidget *parent)
    : QWidget(parent)
{
    midi = new midiIO();
    bluetooth = new bluetoothIO();
    bool ok; //int id;
    Preferences *preferences = Preferences::Instance();
    midiInDeviceID = preferences->getPreferences("Midi", "MidiIn", "device").toInt(&ok, 10);
    midiOutDeviceID = preferences->getPreferences("Midi", "MidiOut", "device").toInt(&ok, 10);
    btDeviceName = preferences->getPreferences("Midi", "Bluetooth", "device");
    midiInDeviceName = preferences->getPreferences("Midi", "MidiIn", "name");
    midiOutDeviceName = preferences->getPreferences("Midi", "MidiOut", "name");
    QString dBugScreen = preferences->getPreferences("Midi", "DBug", "bool");
    QString device = preferences->getPreferences("Midi", "Device", "bool");
    devSrc = preferences->getPreferences("Midi", "Source", "device").toInt(&ok, 10);
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QGroupBox *midiGroup = new QGroupBox(QObject::tr("Midi settings"));

    QLabel *mididescriptionLabel = new QLabel(QObject::tr("Select your midi in and out device."));
    midiInLabel = new QLabel(QObject::tr("Midi in:"));
    midiOutLabel = new QLabel(QObject::tr("Midi out:"));
    btLabel = new QLabel(QObject::tr("Bluetooth LE:"));
    QLabel *sourceLabel = new QLabel(QObject::tr("Control Source:"));

    midiInCombo = new QComboBox(this);
    //midiInCombo->setStyleSheet("background-color: black;" "selection-background-color: blue;" "color: white;");
    midiOutCombo = new QComboBox;
    //midiOutCombo->setStyleSheet("background-color: black;" "selection-background-color: blue;" "color: white;");
    btCombo = new QComboBox;
    //btCombo->setStyleSheet("background-color: black;" "selection-background-color: blue;" "color: white;");
    sourceCombo = new QComboBox;
    //sourceCombo->setStyleSheet("background-color: black;" "selection-background-color: blue;" "color: white;");
    sourceCombo->addItem("MIDI/USB");
    sourceCombo->addItem("BLUETOOTH");
    sourceCombo->setCurrentIndex(devSrc);
    QObject::connect(sourceCombo, SIGNAL(activated(int)), this, SLOT(sourceChanged(int)));

    timerM = new QTimer(this);
    QObject::connect(timerM, SIGNAL(timeout()), this, SLOT(updateDevice()) );
    QObject::connect(this->midiInCombo, SIGNAL(activated(int)), this, SLOT(midiInDeviceChanged(int)));
    QObject::connect(this->midiOutCombo, SIGNAL(activated(int)), this, SLOT(midiOutDeviceChanged(int)));

    timerB = new QTimer(this);
    QObject::connect(timerB, SIGNAL(timeout()), this, SLOT(updateBtDevice()) );
    QObject::connect(this->btCombo, SIGNAL(activated(int)), this, SLOT(btDeviceChanged(int)));

    autoCheckBox = new QCheckBox(QObject::tr("Auto select GR-55 USB"));
    if(device=="true"){autoCheckBox->setChecked(true);};

    updateDevice();
    updateBtDevice();
    sourceChanged(devSrc);

    QVBoxLayout *midiLabelLayout = new QVBoxLayout;
    midiLabelLayout->addWidget(sourceLabel);
    midiLabelLayout->addWidget(midiInLabel);
    midiLabelLayout->addWidget(midiOutLabel);
    midiLabelLayout->addSpacing(25*ratio);
    midiLabelLayout->addWidget(btLabel);

    QVBoxLayout *midiComboLayout = new QVBoxLayout;
    midiComboLayout->addWidget(sourceCombo);
    midiComboLayout->addWidget(midiInCombo);
    midiComboLayout->addWidget(midiOutCombo);
    midiComboLayout->addWidget(autoCheckBox);
    midiComboLayout->addWidget(btCombo);

    QHBoxLayout *midiSelectLayout = new QHBoxLayout;
    midiSelectLayout->addLayout(midiLabelLayout);
    midiSelectLayout->addLayout(midiComboLayout);

    QVBoxLayout *midiDevLayout = new QVBoxLayout;
    midiDevLayout->addWidget(mididescriptionLabel);
    midiDevLayout->addSpacing(12*ratio);
    midiDevLayout->addLayout(midiSelectLayout);

    QVBoxLayout *midiLayout = new QVBoxLayout;
    midiLayout->addLayout(midiDevLayout);
    midiGroup->setLayout(midiLayout);

    QGroupBox *advancedSettingsGroup = new QGroupBox(QObject::tr("Advanced settings"));
    QCheckBox *dBugCheckBox = new QCheckBox(QObject::tr("deBug Mode (not for normal use)"));
    this->dBugCheckBox = dBugCheckBox;
    if(dBugScreen=="true")
    {
        dBugCheckBox->setChecked(true);
    };

    QVBoxLayout *advancedBoxLayout = new QVBoxLayout;
    advancedBoxLayout->addSpacing(20*ratio);
    advancedBoxLayout->addWidget(dBugCheckBox);

    QHBoxLayout *advancedLayout = new QHBoxLayout;
    advancedLayout->addLayout(advancedBoxLayout);

    advancedSettingsGroup->setLayout(advancedLayout);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(midiGroup);
    mainLayout->addWidget(advancedSettingsGroup);
    mainLayout->addStretch(1);
    setLayout(mainLayout);
}

void MidiPage::sourceChanged(int value)
{
    sourceCombo->setCurrentIndex(value);
    if(value<1)
    {
        timerB->stop();
        timerM->start(1000);
        midiInCombo->setDisabled(false);
        midiOutCombo->setDisabled(false);
        midiInLabel->setDisabled(false);
        midiOutLabel->setDisabled(false);
        autoCheckBox->setDisabled(false);
        btCombo->setDisabled(true);
        btLabel->setDisabled(true);
    }
    else
    {
        timerM->stop();
        timerB->start(1000);
        midiInCombo->setDisabled(true);
        midiOutCombo->setDisabled(true);
        midiInLabel->setDisabled(true);
        midiOutLabel->setDisabled(true);
        autoCheckBox->setDisabled(true);
        btCombo->setDisabled(false);
        btLabel->setDisabled(false);
    };
    //qDebug() << "device mode changed: " << QString::number(value);
    Preferences *preferences = Preferences::Instance();
    preferences->setPreferences("Midi", "Source", "device", QString::number(value, 10));
}

void MidiPage::updateDevice()
{
    bool device = autoCheckBox->checkState();
    QList<QString> midiInDevices = midi->getMidiInDevices();
    QList<QString> midiOutDevices = midi->getMidiOutDevices();

    midiInCombo->clear();

    for (QList<QString>::iterator dev = midiInDevices.begin(); dev != midiInDevices.end(); ++dev)
    {
        QString str(*dev);
        str.toLatin1().data();
        if(str.isEmpty() && device){midiInCombo->addItem("GR-55 USB not found");};
        midiInCombo->addItem(str);
    };

     if(midiInDevices.contains(midiInDeviceName) && midiInDeviceName.size()>0){midiInCombo->setCurrentIndex(midiInDevices.indexOf(midiInDeviceName));};

    if ( midiInDevices.contains("GR-55")  && device){midiInCombo->setCurrentIndex(midiInDevices.indexOf("GR-55")); midiInDeviceName="GR-55";};

    midiOutCombo->clear();

    for (QList<QString>::iterator dev = midiOutDevices.begin(); dev != midiOutDevices.end(); ++dev)
    {
        QString str(*dev);
        midiOutCombo->addItem(str.toLatin1().data());
    };

    if(midiOutDevices.contains(midiOutDeviceName) && midiOutDeviceName.size()>0){midiOutCombo->setCurrentIndex(midiOutDevices.indexOf(midiOutDeviceName));};

    if ( midiOutDevices.contains("GR-55") && device ){midiOutCombo->setCurrentIndex(midiOutDevices.indexOf("GR-55")); midiOutDeviceName="GR-55";};
}

void MidiPage::midiInDeviceChanged(int value)
{
    QList<QString> midiInDevices = midi->getMidiInDevices();

    this->midiInCombo->setCurrentIndex(value);
    midiInDeviceID = value;
    midiInDeviceName = midiInDevices.at(value);
    Preferences *preferences = Preferences::Instance();
    preferences->setPreferences("Midi", "MidiIn", "device", QString::number(value, 10));
    preferences->setPreferences("Midi", "MidiIn", "name", midiInDeviceName);
}

void MidiPage::midiOutDeviceChanged(int value)
{
    QList<QString> midiOutDevices = midi->getMidiOutDevices();

    this->midiOutCombo->setCurrentIndex(value);
    midiOutDeviceID = value;
    midiOutDeviceName = midiOutDevices.at(value);
    Preferences *preferences = Preferences::Instance();
    preferences->setPreferences("Midi", "MidiOut", "device", QString::number(value, 10));
    preferences->setPreferences("Midi", "MidiOut", "name", midiOutDeviceName);
}

void MidiPage::updateBtDevice()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QList<QString> btDevices = sysxIO->btDevices;    
    int item = btCombo->currentIndex();
    if(btDevices.count() != btCombo->count()){
    btCombo->clear();
    btCombo->addItems(btDevices);
    if(btDevices.isEmpty()){btCombo->addItem("no BLE device found");};
    btCombo->setCurrentIndex(item);
    btCombo->setMinimumWidth(QFontMetrics(this->font()).horizontalAdvance(btCombo->currentText()));
    if(btDevices.contains(btDeviceName) && btDeviceName.size()>0){btCombo->setCurrentIndex(btDevices.indexOf(btDeviceName));};
    };
    //qDebug() << "btDevice changed: " << btCombo->currentText();
}

void MidiPage::btDeviceChanged(int value)
{
    Q_UNUSED(value);
    btDeviceName = btCombo->currentText();
    Preferences *preferences = Preferences::Instance();
    preferences->setPreferences("Midi", "Bluetooth", "device", btDeviceName);
}

WindowPage::WindowPage(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    QString windowRestore = preferences->getPreferences("Window", "Restore", "window");
    QString sidepanelRestore = preferences->getPreferences("Window", "Restore", "sidepanel");
    QString splashScreen = preferences->getPreferences("Window", "Splash", "bool");
    QString SingleWindow = preferences->getPreferences("Window", "Single", "bool");
    QString WidgetsUse = preferences->getPreferences("Window", "AutoScale", "bool");

    QGroupBox *windowGroup = new QGroupBox(QObject::tr("Window settings"));

    QLabel *restoreDescriptionLabel = new QLabel(QObject::tr("Select if you want the window position to be saved on exit."));
    QCheckBox *windowCheckBox = new QCheckBox(QObject::tr("Restore window"));
    QCheckBox *sidepanelCheckBox = new QCheckBox(QObject::tr("Restore sidepanel"));
    QCheckBox *singleWindowCheckBox = new QCheckBox(QObject::tr("Single Window Layout"));
    QCheckBox *autoRatioCheckBox = new QCheckBox(QObject::tr("Auto Window Scaling"));
    this->windowCheckBox = windowCheckBox;
    this->sidepanelCheckBox = sidepanelCheckBox;
    this->singleWindowCheckBox = singleWindowCheckBox;
    this->autoRatioCheckBox = autoRatioCheckBox;

    if(windowRestore=="true") { windowCheckBox->setChecked(true); };
    if(sidepanelRestore=="true") { sidepanelCheckBox->setChecked(true); };
    if(SingleWindow=="true") { singleWindowCheckBox->setChecked(true); };
    if(WidgetsUse=="true") { autoRatioCheckBox->setChecked(true); };

    QDoubleSpinBox *ratioSpinBox = new QDoubleSpinBox;
    bool ok;
    this->ratioSpinBox = ratioSpinBox;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    ratioSpinBox->setDecimals(2);
    ratioSpinBox->setValue(ratio);
    ratioSpinBox->setRange(0.5, 10.0);
    ratioSpinBox->setSingleStep(0.01);
    ratioSpinBox->setPrefix("Window Resizing Scale = ");
    ratioSpinBox->setSuffix(QObject::tr(" :1"));

    QDoubleSpinBox *fontRatioSpinBox = new QDoubleSpinBox;
    this->fontRatioSpinBox = fontRatioSpinBox;
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);
    fontRatioSpinBox->setDecimals(2);
    fontRatioSpinBox->setValue(fratio);
    fontRatioSpinBox->setRange(0.5, 10.0);
    fontRatioSpinBox->setSingleStep(0.01);
    fontRatioSpinBox->setPrefix("Text Font Scale = ");
    fontRatioSpinBox->setSuffix(QObject::tr(" :1"));


    QVBoxLayout *restoreLayout = new QVBoxLayout;
    restoreLayout->addWidget(restoreDescriptionLabel);
    restoreLayout->addSpacing(12*ratio);
    restoreLayout->addWidget(windowCheckBox);
    restoreLayout->addWidget(sidepanelCheckBox);
    restoreLayout->addWidget(singleWindowCheckBox);
    restoreLayout->addWidget(autoRatioCheckBox);
    restoreLayout->addWidget(ratioSpinBox);
    restoreLayout->addWidget(fontRatioSpinBox);

    QVBoxLayout *windowLayout = new QVBoxLayout;
    windowLayout->addLayout(restoreLayout);
    windowGroup->setLayout(windowLayout);

    QGroupBox *splashScreenGroup = new QGroupBox(QObject::tr("Show splash screen"));

    QLabel *splashDescriptionLabel = new QLabel(QObject::tr("Disable or enable the splash screen."));
    QCheckBox *splashCheckBox = new QCheckBox(QObject::tr("Splash screen"));
    this->splashCheckBox = splashCheckBox;

    if(splashScreen=="true") { splashCheckBox->setChecked(true); };

    QVBoxLayout *splashLayout = new QVBoxLayout;
    splashLayout->addWidget(splashDescriptionLabel);
    splashLayout->addSpacing(12*ratio);
    splashLayout->addWidget(splashCheckBox);

    QVBoxLayout *splashScreenLayout = new QVBoxLayout;
    splashScreenLayout->addLayout(splashLayout);
    splashScreenGroup->setLayout(splashScreenLayout);

    QLabel *note = new QLabel(QObject::tr("<b>***Changes take effect on next startup***</b>" ));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(windowGroup);
    mainLayout->addWidget(splashScreenGroup);
    mainLayout->addWidget(note);

    mainLayout->addStretch(1);
    setLayout(mainLayout);
}

LanguagePage::LanguagePage(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    QString lang = preferences->getPreferences("Language", "Locale", "select");
    bool ok;
    int choice = lang.toInt(&ok, 16);
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QGroupBox *languageGroup = new QGroupBox(QObject::tr("Language Selection"));

    QRadioButton *englishButton = new QRadioButton(QObject::tr("English"));
    //this->englishButton = englishButton;
    this->frenchButton = new QRadioButton(QObject::tr("French"));
    this->germanButton = new QRadioButton(QObject::tr("German"));
    this->portugueseButton = new QRadioButton(QObject::tr("Portuguese"));
    this->spanishButton = new QRadioButton(QObject::tr("Spanish"));
    this->japaneseButton = new QRadioButton(QObject::tr("Japanese"));
    this->chineseButton = new QRadioButton(QObject::tr("Chinese (simplified)"));
    if (choice == 6)      {chineseButton->setChecked(true); }
    else if (choice == 5) {japaneseButton->setChecked(true); }
    else if (choice == 4) {spanishButton->setChecked(true); }
    else if (choice == 3) {portugueseButton->setChecked(true); }
    else if (choice == 2) {germanButton->setChecked(true); }
    else if (choice == 1) {frenchButton->setChecked(true); }
    else {englishButton->setChecked(true); };

    QVBoxLayout *languageLayout = new QVBoxLayout;
    languageLayout->addWidget(englishButton);
    languageLayout->addWidget(frenchButton);
    languageLayout->addWidget(germanButton);
    languageLayout->addWidget(portugueseButton);
    languageLayout->addWidget(spanishButton);
    languageLayout->addWidget(japaneseButton);
    languageLayout->addWidget(chineseButton);

    languageGroup->setLayout(languageLayout);

    QLabel *note = new QLabel(QObject::tr("<b>***Changes take effect on next startup***</b>" ));

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(languageGroup);
    languageLayout->addSpacing(12*ratio);
    mainLayout->addStretch(1);
    mainLayout->addWidget(note);
    setLayout(mainLayout);
}

StylePage::StylePage(QWidget *parent)
    : QWidget(parent)
{
    Preferences *preferences = Preferences::Instance();
    QString setting = preferences->getPreferences("Scheme", "Style", "select");
    bool ok;
    int choice = setting.toInt(&ok, 16);
    double ratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);

    QGroupBox *styleGroup = new QGroupBox(QObject::tr("Window Theme Selection"));

    QRadioButton *standardButton = new QRadioButton(QObject::tr("Light"));
    this->standardButton = standardButton;
    this->plastiqueButton = new QRadioButton(QObject::tr("Dark"));
    this->cdeButton = new QRadioButton(QObject::tr("Cleanlooks"));
    this->motifButton = new QRadioButton(QObject::tr("Motif"));
    if (choice == 3) {motifButton->setChecked(true); }
    else if (choice == 2) {cdeButton->setChecked(true); }
    else if (choice == 1) {plastiqueButton->setChecked(true); }
    else {standardButton->setChecked(true); };

    QVBoxLayout *styleLayout = new QVBoxLayout;
    styleLayout->addWidget(standardButton);
    styleLayout->addWidget(plastiqueButton);
   // styleLayout->addWidget(cdeButton);
   // styleLayout->addWidget(motifButton);

    styleGroup->setLayout(styleLayout);


    setting = preferences->getPreferences("Scheme", "Colour", "select");
    choice = setting.toInt(&ok, 16);
    QGroupBox *colourGroup = new QGroupBox(QObject::tr("Colour Scheme Selection"));


    QRadioButton *blueButton = new QRadioButton(QObject::tr("GR Blue"));
    this->blueButton = blueButton;
    this->blackButton = new QRadioButton(QObject::tr("GR Black"));
    this->aquaButton = new QRadioButton(QObject::tr("Aqua"));
    this->greenButton = new QRadioButton(QObject::tr("Gumtown Green"));
    this->whiteButton = new QRadioButton(QObject::tr("White"));
    if (choice == 4) {whiteButton->setChecked(true); }
    else if (choice == 3) {greenButton->setChecked(true); }
    else if (choice == 2) {aquaButton->setChecked(true); }
    else if (choice == 1) {blackButton->setChecked(true); }
    else {blueButton->setChecked(true); };

    QVBoxLayout *colourLayout = new QVBoxLayout;
    colourLayout->addWidget(blueButton);
    colourLayout->addWidget(blackButton);
    colourLayout->addWidget(aquaButton);
    colourLayout->addWidget(greenButton);
    colourLayout->addWidget(whiteButton);

    colourGroup->setLayout(colourLayout);

    QLabel *note = new QLabel(QObject::tr("<b>***Changes take effect on next startup***</b>" ));

    QVBoxLayout *mainLayout = new QVBoxLayout;
#ifndef Q_OS_MAC
    mainLayout->addWidget(styleGroup);
#endif
    mainLayout->addWidget(colourGroup);
    styleLayout->addSpacing(12*ratio);
    mainLayout->addStretch(1);
    mainLayout->addWidget(note);
    setLayout(mainLayout);
}

void GeneralPage::browseDir()
{
    QString dirName = QFileDialog::getExistingDirectory(this, QObject::tr("Select the default folder for storing patches."),
                                                        this->dirEdit->text(),
                                                        QFileDialog::ShowDirsOnly);
    if(!dirName.isEmpty())
    {
        this->dirEdit->setText(dirName);
    };
}
