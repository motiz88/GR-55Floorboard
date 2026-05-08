/****************************************************************************
**
** Copyright (C) 2007~2021 Colin Willcocks. 
** All rights reserved.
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

#include <QtWidgets>
#include <QFile>
#include <QDataStream>
#include <QByteArray>
#include "patchWriteDialog.h"
#include "Preferences.h"
#include "globalVariables.h"
#include "SysxIO.h"
#include <QTimer>

#include <iostream>
#include <cstdlib>

patchWriteDialog::patchWriteDialog()
{
    this->midiBank = 1;
    this->midiPatch = 1;
    Preferences *preferences = Preferences::Instance();
    bool ok;
    double ratio = preferences->getPreferences("Window", "Scale", "ratio").toDouble(&ok);
    double fratio = preferences->getPreferences("Window", "Font", "ratio").toDouble(&ok);
    QFont Sfont( "Arial", 12*fratio, QFont::Normal);
    this->setFont(Sfont);

    SysxIO *sysxIO = SysxIO::Instance();
    failed = true;
    QLabel *patchListLabel = new QLabel(tr("Patch Write destination"));
    this->patchListCombo = new QComboBox(this);

    QVBoxLayout *comboBoxLayout = new QVBoxLayout;
    comboBoxLayout->addWidget(patchListLabel);
    comboBoxLayout->addWidget(patchListCombo);
    comboBoxLayout->addStretch(1);
    comboBoxLayout->addSpacing(12*ratio);

    QString patchName = sysxIO->getCurrentPatchName();
    QGroupBox *patchListGroup = new QGroupBox("Patch name: "+ patchName);
    patchListGroup->setLayout(comboBoxLayout);

    this->writeButton = new QPushButton(this);
    this->writeButton->setText(tr("WRITE TO GR-55"));
    connect(writeButton, SIGNAL(clicked()), this, SLOT(writeToMemory()));

    this->save2FileButton = new QPushButton(this);
    this->save2FileButton->setText(tr("QUICK SAVE TO FILE"));
    connect(save2FileButton, SIGNAL(clicked()), this, SLOT(saveToFile()));

    this->cancelButton = new QPushButton(this);
    this->cancelButton->setText(tr("CANCEL/CLOSE"));
    connect(cancelButton, SIGNAL(clicked()), this, SLOT(close()));

    QLabel* progressLabel = new QLabel(this);
    progressLabel->setText(tr("WARNING!!: Existing Patch data will be over-written"));
    QLabel* bytesLabel = new QLabel(this);
    bytesLabel->setText("");

    QHBoxLayout *buttonsLayout = new QHBoxLayout;
    buttonsLayout->addSpacing(40*ratio);
    buttonsLayout->addWidget(writeButton);
    buttonsLayout->addStretch(1);
    buttonsLayout->addSpacing(20*ratio);
    buttonsLayout->addWidget(cancelButton);
    buttonsLayout->addSpacing(40*ratio);

    QVBoxLayout *mainLayout = new QVBoxLayout;
    mainLayout->addWidget(patchListGroup, Qt::AlignCenter);
    mainLayout->addStretch(1);
    mainLayout->addSpacing(12*ratio);
    mainLayout->addLayout(buttonsLayout, Qt::AlignCenter);
    mainLayout->addStretch(1);
    mainLayout->addSpacing(12*ratio);
    mainLayout->addWidget(progressLabel, Qt::AlignCenter);

    mainLayout->addWidget(bytesLabel, Qt::AlignCenter);
    mainLayout->addStretch(1);
    mainLayout->addSpacing(12*ratio);
    mainLayout->addWidget(save2FileButton);
    mainLayout->addStretch(1);
    mainLayout->addSpacing(12*ratio);
    setLayout(mainLayout);

    setWindowTitle(tr("GR-55 CURRENT PATCH WRITE/SAVE"));

    QObject::connect(this, SIGNAL(setStatusSymbol(int)), sysxIO, SIGNAL(setStatusSymbol(int)));
    QObject::connect(this, SIGNAL(setStatusProgress(int)), sysxIO, SIGNAL(setStatusProgress(int)));
    QObject::connect(this, SIGNAL(setStatusMessage(QString)), sysxIO, SIGNAL(setStatusMessage(QString)));
    QObject::connect(this, SIGNAL(setdeBugStatusMessage(QString)), sysxIO, SIGNAL(setStatusdBugMessage(QString)));

    for(int z=0; z<sysxIO->namesList.count(); z++)
    {
        int bnum = (z/3)+1;
        QString pnum = QString::number(z-((bnum-1)*3)+1, 10);
        QString bank = QString::number(bnum, 10);
        if(bank.size()<2){bank.prepend("0");};

        QString text;
        text.append("[U " + bank + ":" + pnum + "] ");
        text.append(sysxIO->namesList[z]);       // Set the patch name of the item in the list.
        this->patchListCombo->addItem(text);
    };
    this->bank = sysxIO->getBank();
    this->patch = sysxIO->getPatch();
    patchListCombo->view()->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    int pnum = ((this->bank-1)*3)+(patch-1);
    if (pnum > 297)
    {
        patchListCombo->setCurrentIndex(0);
    }
    else
    {
        patchListCombo->setCurrentIndex(((this->bank-1)*3)+(this->patch-1));
    };
    QObject::connect(patchListCombo, SIGNAL(activated(int)), this, SLOT(comboValueChanged(int)));
    QObject::connect(this, SIGNAL(updateNameSignal(QString, int, int)), sysxIO, SIGNAL(updateNameSignal(QString, int, int)));

    if(patchListCombo->count()<2)
    {
        patchListGroup->hide();
        writeButton->hide();
    };
}

patchWriteDialog::~patchWriteDialog()
{
    this->deleteLater();
}

void patchWriteDialog::comboValueChanged(int value)
{
    this->patchListCombo->setCurrentIndex(value);
    this->bank = (value/3)+1;
    this->patch = (value-((value/3)*3))+1;
}

void patchWriteDialog::getTempPatch()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(isChanged()),
                        this, SLOT(requestPatch()));

    QObject::connect(sysxIO, SIGNAL(sysxReply(QString)),	// Connect the result of the request
                     this, SLOT(updatePatch(QString)));					// to updatePatch function.

    emit setStatusSymbol(3);
    emit setStatusMessage(tr("Receiving Patch"));
    sysxIO->requestPatch(0, 0);
}

void patchWriteDialog::saveToFile()
{ 
    SysxIO *sysxIO = SysxIO::Instance();
    QString fileName = sysxIO->getCurrentPatchName();
    if (!fileName.isEmpty())
    {
        if(!fileName.contains(".g5l"))
        {
            fileName.append(".g5l");
        };
        file.writeG5L("./saved_patches/quick_saved/"+fileName);

        file.setFile(fileName);
        if(file.readFile())
        {
            // DO SOMETHING AFTER READING THE FILE (UPDATE THE GUI)
            SysxIO *sysxIO = SysxIO::Instance();
            sysxIO->setFileSource("Structure", file.getFileSource());
            sysxIO->relayUpdateSignal();
        };
    };
    emit fileUpdateSignal();
    close();    
}

void patchWriteDialog::writeToMemory()
{
    int pnum = ((this->bank-1)*3)+(patch-1);
    if (pnum < 298)
    {
        SysxIO *sysxIO = SysxIO::Instance();
        int system_mode = sysxIO->getSourceValue("System", "02", "00", "1A");     //check for system mode
        int patch_mode = sysxIO->getSourceValue("Structue", "00", "00", "00");    //check for patch mode
        QString mode = QString::number(system_mode, 16);
        if(mode.size()<2) mode.prepend("0");

        QString sysxMsg;
        QList< QList<QString> > patchData = sysxIO->getFileSource().hex; // Get the loaded patch data.
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Writing to Patch"));
        QString addr1;
        QString addr2;
        this->midiBank = (pnum/128);
        this->midiPatch = pnum-((pnum/128)*128);
        addr1 = QString::number((32+midiBank), 16).toUpper();
        addr2 = QString::number(midiPatch, 16).toUpper();
        if (addr1.length() < 2) addr1.prepend("0");
        if (addr2.length() < 2) addr2.prepend("0");

        for(int i=0;i<patchData.size();++i)
        {
            QList<QString> data = patchData.at(i);
            for(int x=0;x<data.size();++x)
            {
                QString hex;
                if(x == sysxAddressOffset)
                {
                    hex = addr1;
                }
                else if(x == sysxAddressOffset + 1)
                {
                    hex = addr2;
                }
                else
                {
                    hex = data.at(x);
                };
                if (hex.length() < 2) hex.prepend("0");
                sysxMsg.append(hex);
            };
        };

        if(patch_mode != system_mode)
        {
            sysxMsg.replace(22, 2, mode);  // change the patch mode data to match current system mode.
        };
        sysxIO->setSyncStatus(true);		// Still in sync

        QObject::connect(sysxIO, SIGNAL(sysxReply(QString)), this, SLOT(write_finished()));
        sysxIO->setBank(this->bank);
        sysxIO->setPatch(this->patch);

        int bnum = (patchListCombo->currentIndex()/3)+1;
        QString pnum = QString::number(patchListCombo->currentIndex()-((bnum-1)*3)+1, 10);
        QString bank = QString::number(bnum, 10);
        if(bank.size()<2){bank.prepend("0");};
        QString text;
        text.append("[U " + bank + ":" + pnum + "] ");
        text.append(sysxIO->getCurrentPatchName());       // Set the patch name of the item in the list.
        this->patchListCombo->setCurrentText(text);
        sysxIO->namesList.replace(patchListCombo->currentIndex(), sysxIO->getCurrentPatchName());
        emit updateNameSignal(sysxIO->getCurrentPatchName(), this->bank, this->patch);
        sysxMsg.append("F04110000053120F000001016FF7");   // key code to write data to GR-55 memory
        sysxIO->sendSysx(sysxMsg);
    }
    else
    {
        patchListCombo->setCurrentIndex(0);
    };
}

void patchWriteDialog::setPatchChange()
{
    SysxIO *sysxIO = SysxIO::Instance();
    qDebug() <<   "setpatch" << bank << patch;
    sysxIO->requestPatchChange(bank, patch);
    emit sysxIO->updateTreePatch();
    this->deleteLater();
}

void patchWriteDialog::updatePatchNumber()
{
    setPatchChange();
}

void patchWriteDialog::write_finished()
{
    SysxIO *sysxIO = SysxIO::Instance();
    QObject::disconnect(sysxIO, SIGNAL(sysxReply(QString)), this, SLOT(close()));
    sysxIO->setDeviceReady(true); // Free the device after finishing interaction.
    QTimer::singleShot(1000, this, SLOT(updatePatchNumber()));
}

void patchWriteDialog::close()
{
    this->deleteLater();
}




