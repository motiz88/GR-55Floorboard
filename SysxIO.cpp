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

#include <QApplication>
#include <QMessageBox>
#include "SysxIO.h"
#include "SysxIODestroyer.h"
#include "Preferences.h"
#include "sysxWriter.h"
#include "MidiTable.h"
#include "globalVariables.h"
#include <QThread>
#include <QTimer>

// Platform-dependent sleep routines.
#ifdef Q_OS_WIN
#include <windows.h>
#define SLEEP( milliseconds ) Sleep( (DWORD) milliseconds )
#else // Unix variants & Mac
#include <unistd.h>
#define SLEEP( milliseconds ) usleep( (unsigned long) (milliseconds * 1000.0) )
#endif

SysxIO::SysxIO() 
{
    this->setConnected(false);
    this->setDevice(false);
    this->setDeviceReady(true);
    this->setSyncStatus(false);
    this->setNoError(true);
    this->setBank(0);
    this->setPatch(0);
    this->setLoadedBank(0);
    this->setLoadedPatch(0);
    this->changeCount = 0;
    this->readyTimer = new QTimer;
    QObject::connect(this->readyTimer, SIGNAL(timeout()), this, SLOT(setReady()));
    this->patchDelay = new QTimer;
    QObject::connect(this->patchDelay, SIGNAL(timeout()), this, SLOT(updateCurrentPatch()));
    this->historyTimer = new QTimer(this);
    this->historyTimer->setInterval(500);
    this->historyTimer->start();
    QObject::connect(historyTimer, SIGNAL(timeout()), this, SLOT(historyTimeOut()));
    undo = 0;
    redo = 0;
    historyHold = true;
    timerCount = 4;
}

SysxIO* SysxIO::_instance = 0;// initialize pointer
SysxIODestroyer SysxIO::_destroyer;

SysxIO* SysxIO::Instance() 
{
    /* Multi-threading safe */
    if (!_instance)  // is it the first call?
    {
        _instance = new SysxIO; // create sole instance
        _destroyer.SetSysxIO(_instance);
    };
    return _instance; // address of sole instance
}

void SysxIO::setFileSource(QString area, SysxData fileSource)
{ 
    if (area.contains("System"))
    {
        this->systemSource = fileSource;
    }
    else
    {
        this->fileSource = fileSource;
    };
}

void SysxIO::setFileSource(QString area, QByteArray data)
{
    if (area.contains("System"))
    {
        this->systemSource.address.clear();
        this->systemSource.hex.clear();
    }else
    {
        this->fileSource.address.clear();
        this->fileSource.hex.clear();
    };

    QString errorList;
    QList<QString> sysxBuffer;
    int dataSize = 0; int offset = 0;
    for(int i=0;i<data.size();i++)
    {
        unsigned char byte = (char)data[i];
        unsigned int n = (int)byte;
        QString hex = QString::number(n, 16).toUpper();
        if (hex.length() < 2) hex.prepend("0");
        sysxBuffer.append(hex);

        unsigned char nextbyte = (char)data[i+1];
        unsigned int nextn = (int)nextbyte;
        QString nexthex = QString::number(nextn, 16).toUpper();
        if (nexthex.length() < 2) nexthex.prepend("0");
        if(offset >= checksumOffset && nexthex != "F7")
        {
            dataSize += n;
        };
        if(nexthex == "F7")
        {
            QString checksum = hex;

            if(getCheckSum(dataSize) != checksum)
            {
                QString errorString;
                errorString.append(tr("Address") + ": ");
                errorString.append(sysxBuffer.at(sysxAddressOffset) + " ");
                errorString.append(sysxBuffer.at(sysxAddressOffset + 1) + " ");
                errorString.append(sysxBuffer.at(sysxAddressOffset + 2) + " ");
                errorString.append(sysxBuffer.at(sysxAddressOffset + 3) + " - ");
                errorString.append(tr("checksum") + " (" + checksum + ") ");
                errorString.append(tr("should have been") + " (" + getCheckSum(dataSize) + ")");
                errorString.append("\n");
                errorList.append(errorString);

                sysxBuffer = correctSysxMsg(sysxBuffer);
            };
        };
        offset++;

        if(hex == "F7")
        {
            if (area.contains("System"))
            {
                this->systemSource.address.append( sysxBuffer.at(sysxAddressOffset) + sysxBuffer.at(sysxAddressOffset + 2));
                this->systemSource.hex.append(sysxBuffer);
            }
            else
            {
                this->fileSource.address.append( sysxBuffer.at(sysxAddressOffset + 2) + sysxBuffer.at(sysxAddressOffset + 3) );
                this->fileSource.hex.append(sysxBuffer);
            };
            sysxBuffer.clear();
            dataSize = 0;
            offset = 0;
        };
    };
    /*  QString snork;
    snork.append("<font size='-1'>");
    snork.append(tr("{ size="));
    snork.append(QString::number(data.size(), 10));
    snork.append("}");
    snork.append(tr("<br> midi data received"));
    for(int i=0;i<data.size();++i)
    {
        unsigned char byte = (char)data[i];
        unsigned int n = (int)byte;
        QString hex = QString::number(n, 16).toUpper();
        if (hex.length() < 2) hex.prepend("0");
        snork.append(hex);
        snork.append(" ");
    };
    snork.replace("F7", "F7 } <br>");
    snork.replace("F0", "{ F0");


    QMessageBox *msgBox = new QMessageBox();
    msgBox->setWindowTitle(tr("dBug Result for re-formatted GR-55 patch data"));
    msgBox->setIcon(QMessageBox::Information);
    msgBox->setText(snork);
    msgBox->setStandardButtons(QMessageBox::Ok);
    msgBox->exec();
    msgBox->deleteLater();*/
    if(!errorList.isEmpty())
    {
        /*   QMessageBox *msgBox = new QMessageBox();
        //msgBox->setWindowTitle(tr("GR-55 FloorBoard - Checksum Error"));
        msgBox->setWindowTitle(tr("GR-55 FloorBoard"));
        msgBox->setIcon(QMessageBox::Warning);
        msgBox->setTextFormat(Qt::RichText);
        QString msgText;
        msgText.append("<font size='+1'><b>");
        msgText.append(tr("The file opened contains one or more incorrect checksums."));
        msgText.append("<b></font><br>");
        msgText.append(tr("The incorrect values have been corrected where possible.<br>"
                          "If correction was impossible then some settings might have been reset to default."));
        msgBox->setText(msgText);
        msgBox->setInformativeText(tr("Be aware of possible inconsistencies in this patch!"));
        msgBox->setDetailedText(errorList);
        msgBox->setStandardButtons(QMessageBox::Ok);
        msgBox->exec();
        msgBox->deleteLater();*/
    };
}

void SysxIO::setFileSource(QString area, QString data)
{
    if (area.contains("System"))
    {
        this->systemSource.address.clear();
        this->systemSource.hex.clear();
    }
    else
    {
        this->fileSource.address.clear();
        this->fileSource.hex.clear();
    };

    QList<QString> sysxBuffer;
    for(int i=0;i<data.size();i++)
    {
        QString hex = data.mid(i, 2);
        sysxBuffer.append(hex);
        i++;

        if(hex == "F7")
        {
            if (area.contains("System"))
            {
                this->systemSource.address.append( sysxBuffer.at(sysxAddressOffset) + sysxBuffer.at(sysxAddressOffset + 2) );
                this->systemSource.hex.append(sysxBuffer);
            }
            else
            {
                this->fileSource.address.append( sysxBuffer.at(sysxAddressOffset + 2) + sysxBuffer.at(sysxAddressOffset + 3) );
                this->fileSource.hex.append(sysxBuffer);
            };
            sysxBuffer.clear();
        };
    };
}

void SysxIO::setFileSource(QString area, QString hex1, QString hex2, QString hex3, QString hex4)
{
    if (area != "System")  {area = "Structure";};
    MidiTable *midiTable = MidiTable::Instance();
    bool ok;
    QString sourceHex1 = hex1;
    QString sourceHex3 = hex3;

    int index = sourceHex3.toInt(&ok, 16) + sysxDataOffset;
    QString address;
    address.append(sourceHex1);
    address.append(hex2);
    QList<QString> sysxList;
    if(area.contains("System"))
    {
        sysxList = this->systemSource.hex.at(this->systemSource.address.indexOf(address));
    }
    else
    {
        sysxList = this->fileSource.hex.at(this->fileSource.address.indexOf(address));
    };
    sysxList.replace(index, hex4);

    int dataSize = 0;
    for(int i=sysxList.size() - 3; i>=checksumOffset;i--)
    {
        dataSize += sysxList.at(i).toInt(&ok, 16);
    };
    sysxList.replace(sysxList.size() - 2, getCheckSum(dataSize));

    if(area.contains("System"))
    {
        this->systemSource.hex.replace(this->systemSource.address.indexOf(address), sysxList);
    }
    else
    {
        this->fileSource.hex.replace(this->fileSource.address.indexOf(address), sysxList);
    };

    QString sysxMsg = midiTable->dataChange(area, hex1, hex2, hex3, hex4);

    if(sysxMsg != last_syx)
    {
        last_syx = sysxMsg;
        if(this->isConnected() && this->deviceReady() )
        {
            this->setDeviceReady(false);

            emit setStatusSymbol(2);
            emit setStatusMessage(tr("Sending"));

            QObject::connect(this, SIGNAL(sysxReply(QString)),
                             this, SLOT(resetDevice(QString)));

            this->sendSysx(sysxMsg);
        }
        else if(this->isConnected())
        {
            this->sendSpooler.append(sysxMsg);
        };
    };
}

void SysxIO::setFileSource(QString area, QString hex1, QString hex2, QString hex3, QString hex4, QString hex5)
{
    MidiTable *midiTable = MidiTable::Instance();
    bool ok;
    if (area != "System")  {area = "Structure";};
    QString sourceHex1 = hex1;
    QString sourceHex3 = hex3;

    QString address;
    address.append(sourceHex1);
    address.append(hex2);

    QList<QString> sysxList;
    if (area.contains("System"))
    {
        sysxList = this->systemSource.hex.at(this->systemSource.address.indexOf(address));
    }
    else
    {
        sysxList = this->fileSource.hex.at(this->fileSource.address.indexOf(address));
    };
    int index = sourceHex3.toInt(&ok, 16) + sysxDataOffset;
    sysxList.replace(index, hex4);
    sysxList.replace(index + 1, hex5);

    int dataSize = 0;
    for(int i=sysxList.size() - 3; i>=checksumOffset;i--)
    {
        dataSize += sysxList.at(i).toInt(&ok, 16);
    };
    sysxList.replace(sysxList.size() - 2, getCheckSum(dataSize));

    if (area.contains("System"))
    {
        this->systemSource.hex.replace(this->systemSource.address.indexOf(address), sysxList);
    }
    else
    {
        this->fileSource.hex.replace(this->fileSource.address.indexOf(address), sysxList);
    };

    QString sysxMsg = midiTable->dataChange(area, hex1, hex2, hex3, hex4, hex5);

    if(sysxMsg != last_syx)
    {
        last_syx = sysxMsg;
        if(this->isConnected() && this->deviceReady() )
        {
            this->setDeviceReady(false);

            emit setStatusSymbol(2);
            emit setStatusMessage(tr("Sending"));

            QObject::connect(this, SIGNAL(sysxReply(QString)),
                             this, SLOT(resetDevice(QString)));

            this->sendSysx(sysxMsg);
        }
        else if(this->isConnected())
        {
            this->sendSpooler.append(sysxMsg);
        };
    };
}

void SysxIO::setFileSource(QString area, QString hex1, QString hex2, QString hex3, QList<QString> hexData)
{
    QString sysxMsg;
    bool ok;
    QString address;
    address.append(hex1);
    address.append(hex2);
    int hex3Index = hex3.toInt(&ok, 16);

    if (area != "System")
    {
        QList<QString> sysxList = this->fileSource.hex.at(this->fileSource.address.indexOf(address));
        int x = 0;
        for(int i=0; i<hexData.size();++i)
        {
            if((i + sysxDataOffset + hex3Index) == (sysxDataOffset + 128))  // if data string crosses page boundry limit >127
            {
                hex3Index = 0;
                x=0;
                this->fileSource.hex.replace(this->fileSource.address.indexOf(address), sysxList);                         // save the data and start a sysxList with a new address
                address = QString::number(hex1.toInt(&ok, 16)+1, 16); if(address.size()<2){ address.prepend("0"); }; address.append(hex2);                                                // increment the address number to the next 128 byte block.
                sysxList = this->fileSource.hex.at(this->fileSource.address.indexOf(address));
            };

            sysxList.replace(x + (sysxDataOffset + hex3Index), hexData.at(i));
            x=x+1;
        };

        this->fileSource.hex.replace(this->fileSource.address.indexOf(address), sysxList);
        sysxMsg = "F04110000053121800";
        sysxMsg.append(hex1);
        sysxMsg.append(hex3);
    }
    else
    {
        QList<QString> sysxList = this->systemSource.hex.at(this->systemSource.address.indexOf(address));

        for(int i=0; i<hexData.size();++i)
        {
            sysxList.replace(i + (sysxDataOffset + hex3Index), hexData.at(i));

        };

        this->systemSource.hex.replace(this->systemSource.address.indexOf(address), sysxList);
        sysxMsg = "F0411000005312";
        sysxMsg.append(hex1);
        sysxMsg.append("00");
        sysxMsg.append(hex2);
        sysxMsg.append(hex3);
    };

    for(int i=0;i<hexData.size();++i)
    {
        sysxMsg.append(hexData.at(i));
    };

    int dataSize = 0;

    for(int i=checksumOffset; i<sysxMsg.size()-1;i++)
    {
        dataSize += sysxMsg.mid(i*2, 2).toInt(&ok, 16);
    };

    sysxMsg.append(getCheckSum(dataSize));
    sysxMsg.append("F7");

    if(sysxMsg != last_syx)
    {
        last_syx = sysxMsg;
        if(this->isConnected() && this->deviceReady())
        {
            this->setDeviceReady(false);
            emit setStatusSymbol(2);
            emit setStatusMessage(tr("Sending"));

            QObject::connect(this, SIGNAL(sysxReply(QString)),
                             this, SLOT(resetDevice(QString)));

            this->sendSysx(sysxMsg);
        }
        else if(this->isConnected())
        {
            this->sendSpooler.append(sysxMsg);
        };
    };
}

QList<QString> SysxIO::getSourceItems(QString area, QString hex1, QString hex2)
{
    QList<QString> items = this->getFileSource(area, hex1, hex2);
    return items;
}

int SysxIO::getSourceValue(QString area, QString hex1, QString hex2, QString hex3)
{
    MidiTable *midiTable = MidiTable::Instance();
    int value;
    bool ok;
    if(area == "MidiT")
    {
        //QList<QString> items = this->getSourceItems("System", hex1, hex2);
        /*int maxRange = QString("7F").toInt(&ok, 16) + 1;
        int listindex = sysxDataOffset + QString(hex3).toInt(&ok, 16);
        int valueData1 = items.at(listindex).toInt(&ok, 16);
        int valueData2 = items.at(listindex + 1).toInt(&ok, 16);*/
        value = 0;//(valueData1 * maxRange) + valueData2;
    }
    else
    {
        if(area != "System"){area = "Structure";};

        QList<QString> items = this->getSourceItems(area, hex1, hex2);
        if(midiTable->isData(area, hex1, hex2, hex3))
        {
            int maxRange = QString("7F").toInt(&ok, 16) + 1;
            int listindex = sysxDataOffset + QString(hex3).toInt(&ok, 16);
            int valueData1 = items.at(listindex).toInt(&ok, 16);
            int valueData2 = items.at(listindex + 1).toInt(&ok, 16);
            value = (valueData1 * maxRange) + valueData2;
        }
        else
        {
            value = items.at(sysxDataOffset + QString(hex3).toInt(&ok, 16)).toInt(&ok, 16);
        };
    };
    return value;
}

/************************ resetDevice() ******************************
* Reset the device after sending a sysexmesage.
* And starts to processes the spooler if the device is free.
**********************************************************************/
void SysxIO::resetDevice(QString replyMsg)
{
    Q_UNUSED(replyMsg);
    if(this->sendSpooler.size() == 0)
    {
        QObject::disconnect(this, SIGNAL(sysxReply(QString)),
                            this, SLOT(resetDevice(QString)));

        this->setDeviceReady(true);	// Free the device after finishing interaction.
    }
    else
    {
        processSpooler();
    };
}

/************************ processSpooler() ******************************
* Send message that are in the spooler due to that the device was busy.
* And eliminates multiple messages where only the value changes.
**********************************************************************/
void SysxIO::processSpooler()
{
    QObject::disconnect(this, SIGNAL(sysxReply(QString)),
                        this, SLOT(resetDevice(QString)));
    QString sysxMsg;

    if(sendSpooler.size()>0)
    {
        sysxMsg = sendSpooler.at(0);
        sendSpooler.removeFirst();
    }

    if(sysxMsg.size()>0)
    {
        QObject::connect(this, SIGNAL(sysxReply(QString)),
                            this, SLOT(resetDevice(QString)));

        this->sendSysx(sysxMsg);
        this->sendSpooler.clear();
    };
}

void SysxIO::setFileName(QString fileName)
{
    this->fileName = fileName;
}

QString SysxIO::getFileName()
{
    return this->fileName;
}

SysxData SysxIO::getFileSource()
{
    return this->fileSource;
}

SysxData SysxIO::getSystemSource()
{
    return this->systemSource;
}

QList<QString> SysxIO::getFileSource(QString area, QString hex1, QString hex2)
{
    QString address;
    address.append(hex1);
    address.append(hex2);
    QList<QString> sysxMsg;
    if (area.contains("System"))
    {
        if(this->systemSource.address.indexOf(address) == -1)
        {
            sysxWriter file;
            file.setFile(":system.syx");  // Read the default sysex file so whe don't start empty handed.
            if(file.readFile())
            {
                setFileSource(area, file.getSystemSource());
            };
        };
        sysxMsg = this->systemSource.hex.at( this->systemSource.address.indexOf(address) );

    }
    else
    {
        area = "Structure";
        if(this->fileSource.address.indexOf(address) == -1)
        {
            sysxWriter file;
            file.setFile(":default.syx");  // Read the default sysex file so whe don't start empty handed.
            if(file.readFile())
            {
                setFileSource(area, file.getFileSource());
            };
        };
        sysxMsg = this->fileSource.hex.at( this->fileSource.address.indexOf(address) );
    };
    return sysxMsg;
}

QString SysxIO::getCheckSum(int dataSize)
{
    MidiTable *midiTable = MidiTable::Instance();
    return midiTable->getCheckSum(dataSize);
}

QList<QString> SysxIO::correctSysxMsg(QList<QString> sysxMsg)
{
    // QString address1 = sysxMsg.at(sysxAddressOffset + 2);
    // QString address2 = sysxMsg.at(sysxAddressOffset + 3);

    bool ok;
    int dataSize = 0;
    for(int i=sysxMsg.size() - 1; i>=checksumOffset;i--)
    {
        dataSize += sysxMsg.at(i).toInt(&ok, 16);
    };
    sysxMsg.replace(sysxMsg.size() - 1, getCheckSum(dataSize));

    return sysxMsg;
}

/***************************** isConnected() ******************************
* Connection status that's globaly accesible.
****************************************************************************/
bool SysxIO::isConnected()
{
    return this->connected;
}

void SysxIO::setConnected(bool connected)
{
    this->connected = connected;
    emit setStatusMessage(tr("Ready"));
}

/***************************** deviceReady() ******************************
* Midi busy or READY status that's globaly accesible. 
* To prevent multiple messages sent at once.
****************************************************************************/
bool SysxIO::deviceReady()
{
    return this->status;
}

void SysxIO::setDeviceReady(bool status)
{
    this->status = status;
}

/***************************** isDevice() **********************************
* Flag that hold if the current sysex data we are editing is from file or DEVICE.
****************************************************************************/
bool SysxIO::isDevice()
{
    return this->isdevice;
}

void SysxIO::setDevice(bool isdevice)
{
    this->isdevice = isdevice;
}

/***************************** getSyncStatus() **********************************
* Flag that hold if the sysex data we are editing is synchronized with what's 
* on the device.
****************************************************************************/
bool SysxIO::getSyncStatus()
{
    return this->syncStatus;
}

void SysxIO::setSyncStatus(bool syncStatus)
{
    this->syncStatus = syncStatus;
}

void SysxIO::setBank(int bank)
{
    this->bank = bank;
}

void SysxIO::setPatch(int patch)
{
    this->patch = patch;
}

int SysxIO::getBank(){
    return this->bank;
}

int SysxIO::getPatch(){
    return this->patch;
}

void SysxIO::setLoadedBank(int bank)
{
    this->loadedBank = bank;
}

void SysxIO::setLoadedPatch(int patch)
{
    this->loadedPatch = patch;
}

int SysxIO::getLoadedBank(){
    return this->loadedBank;
}

int SysxIO::getLoadedPatch(){
    return this->loadedPatch;
}

/*********************** getRequestName() ***********************************
* Set the name for check of the patch that we are going to load.
***************************************************************************/
void SysxIO::setRequestName(QString requestName)
{
    this->requestName = requestName;
}

/*********************** returnRequestName() ***********************************
* Return the name for check of the patch that should have been loaded.
***************************************************************************/
QString SysxIO::getRequestName()
{
    return this->requestName;
}

/*********************** getPatchChangeMsg() *****************************
* Formats the midi message for bank changing (temp buffer) and returns it.
*************************************************************************/
QString SysxIO::getPatchChangeMsg(int bank, int patch)
{
    if(bank>99)
    {
        bank +=584; patch-=1;
    };
    int offset = ((bank - 1) * patchPerBank) + (patch - 1);
    int bnk = offset/128;
    int pch = offset - (bnk*128);
    QString msb= QString::number(bnk,16);
    if(msb.size()<2) msb.prepend("0");
    QString lsb= QString::number(pch,16);
    if(lsb.size()<2) lsb.prepend("0");
    QString midiMsg = msb + lsb;
    return midiMsg;
}

/***************************** sendMidi() ***********************************
* Sends a midi message over the midiOut device sellected in the preferences.
****************************************************************************/
void SysxIO::sendMidi(QString midiMsg)
{
    if(isConnected())
    {
        Preferences *preferences = Preferences::Instance();
        if(preferences->getPreferences("Midi", "Source", "device") == "0")
        {
            emit rtSendMidi(midiMsg);}else{emit btSendMidi(midiMsg);
        };
    };
}

/***************************** finishedSending() *************************************
* Signals that we are finished sending a midi message, so we can go one with our life.
*************************************************************************************/
void SysxIO::finishedSending()
{
    emit isFinished();
    emit setStatusSymbol(1);
    emit setStatusProgress(0);
    this->readyTimer->start(1000);
}

void SysxIO::setReady()
{
    emit setStatusMessage(tr("Ready"));
}

/***************************** requestPatchChange() *************************
* Send a patch change request. Result will be checked with checkPatchChange.
****************************************************************************/
void SysxIO::requestPatchChange(int bank, int patch)
{
    this->bankChange = bank;
    this->patchChange = patch;
    QString midiMsg = getPatchChangeMsg(bank, patch).toUpper();
    emit setStatusMessage(tr("Patch change"));
    setFileSource("System", "01", "00", "00", midiMsg.mid(0,2), midiMsg.mid(2,2));
}

/***************************** namePatchChange() *************************
* Get the name of the patch we are switching to and check it with the 
* one requested.
****************************************************************************/
void SysxIO::namePatchChange()
{
    QObject::disconnect(this, SIGNAL(isFinished()),
                        this, SLOT(namePatchChange()));
    QObject::disconnect(SIGNAL(patchName(QString)));

    QObject::connect(this, SIGNAL(patchName(QString)),
                     this, SLOT(checkPatchChange(QString)));
}

/***************************** checkPatchChange() *************************namePatchChange()
* Emits a signal if the patch change was confirmed else it will retry until
* the maximum retry's has been reached.
****************************************************************************/
void SysxIO::checkPatchChange(QString name)
{
    Q_UNUSED(name);
    QObject::disconnect(this, SIGNAL(patchName(QString)),
                        this, SLOT(checkPatchChange(QString)));

    emit isChanged();
    this->changeCount = 0;
}

/***************************** sendSysx() ***********************************
* Sends a sysex message over the midiOut device sellected in the preferences.
*****************************************************************************/
void SysxIO::sendSysx(QString sysxMsg)
{
    Preferences *preferences = Preferences::Instance();
    if(preferences->getPreferences("Midi", "Source", "device") == "0")
    {
        emit rtSendSysx(sysxMsg);
    }
    else
    {
        emit btSendSysx(sysxMsg);
    };
}

/***************************** receiveSysx() *******************************
* Receives possible replied sysex message on sendSysex.
****************************************************************************/
void SysxIO::receiveSysx(QString sysxMsg)
{
    emit sysxReply(sysxMsg);
    //emit setStatusdBugMessage(sysxMsg);
}

/***************************** requestPatchName() ***************************
* Send a patch name request. Result will be send with the returnPatchName 
* function. 
****************************************************************************/
void SysxIO::requestPatchName(int bank, int patch)
{
    QObject::disconnect(this, SIGNAL(sysxReply(QString)),
                        this, SLOT(returnPatchName(QString)));

    QObject::connect(this, SIGNAL(sysxReply(QString)),	// Connect the result of the request
                     this, SLOT(returnPatchName(QString)));			// to returnPatchName function.

    /* Patch name request. */
    MidiTable *midiTable = MidiTable::Instance();
    QString sysxMsg = midiTable->nameRequest(bank, patch);
    sendSysx(sysxMsg);
}

/***************************** returnPatchName() ***************************
* Emits a signal with the retrieved patch name.
****************************************************************************/
void SysxIO::returnPatchName(QString sysxMsg)
{
    QObject::disconnect(this, SIGNAL(sysxReply(QString)),
                        this, SLOT(returnPatchName(QString)));

    QString name;
    if(sysxMsg.size()/2 == 29)
    {
        for(int i=sysxDataOffset*2; i<(sysxDataOffset*2)+(nameLength*2);++i)   //read the length of name string.
        {
            QString hexStr = sysxMsg.mid(i, 2);
            if(hexStr == "7E")
            {
                name.append((QChar)(0x2192));
            }
            else if (hexStr == "7F")
            {
                name.append((QChar)(0x2190));
            }
            else
            {
                bool ok;
                name.append( (char)(hexStr.toInt(&ok, 16)) );
            };

            i=i+1;
        };
    }
    else if (sysxMsg.size()/2 > 0 && sysxMsg.size()/2 != 29)
    {name = "bad data";}
    else {name = "no reply"; };
    emit patchName(name);
}

/***************************** requestPatch() ******************************
* Send a patch request. Result will be send directly with receiveSysx signal
****************************************************************************/
void SysxIO::requestPatch(int bank, int patch)
{
    Preferences *preferences = Preferences::Instance();
    if(preferences->getPreferences("Midi", "Source", "device") == "0") // if using USB, request large patch block
    {
        MidiTable *midiTable = MidiTable::Instance();
        QString sysxMsg = midiTable->patchRequest(bank, patch, 0);
        sendSysx(sysxMsg);
    }
    else
    {
        MidiTable *midiTable = MidiTable::Instance();
        QString sysxMsg = midiTable->patchRequest(bank, patch, patchRequestLoop);
        patchRequestLoop++;
        sendSysx(sysxMsg);
    };
}

/***************************** errorSignal() ******************************
* Displays all midi related error messages.
****************************************************************************/
void SysxIO::errorSignal(QString errorType, QString errorMsg)
{
    setNoError(false);
    emit setStatusdBugMessage(errorType + "  " + errorMsg);
    this->errorType = "";
    this->errorMsg = "";
}

void SysxIO::errorReturn(QString errorType, QString errorMsg)
{
    setNoError(false);
    emit setStatusdBugMessage(errorType + "  " + errorMsg);
    this->errorType = "";
    this->errorMsg = "";
}

/***************************** noError() ******************************
* Error flag set on midi error to prevent (double) connexion faillure 
* messages and a midi messages.
************************************************************************/
bool SysxIO::noError()
{
    return this->noerror;
}

void SysxIO::setNoError(bool status)
{
    this->noerror = status;
}

/***************************** CurrentPatchName() ******************************
* This is to make it possible to verify the patch name that we are trying to receive 
* corresponds in case we had a name change that was not yet written permanantly
* to the device. (See floorBoardDisplay.cpp for more info)
************************************************************************/
void SysxIO::setCurrentPatchName(QString patchName)
{
    this->currentName = patchName;
}

QString SysxIO::getCurrentPatchName()
{
    return this->currentName;
}

/***************************** emit() *********************************
* Added to make status update possible from static methods and classes 
* like the CALLBACK in midiIO.
************************************************************************/
void SysxIO::emitStatusSymbol(int value)
{
    emit setStatusSymbol(value);
}

void SysxIO::emitStatusProgress(int value)
{
    emit setStatusProgress(value);
}

void SysxIO::emitStatusMessage(QString message)
{
    emit setStatusMessage(message);
}
void SysxIO::emitStatusdBugMessage(QString dBug)
{
    emit setStatusdBugMessage(dBug);
}

void SysxIO::systemWrite()
{
    setDeviceReady(false);			// Reserve the device for interaction.

    QString sysxMsg;
    QList< QList<QString> > systemData = getSystemSource().hex; // Get the loaded system data.
    for(int i=0;i<systemData.size();++i)
    {
        QList<QString> data = systemData.at(i);
        for(int x=0;x<data.size();++x)
        {
            QString hex;
            hex = data.at(x);
            if (hex.length() < 2) hex.prepend("0");
            sysxMsg.append(hex);
        };
    };
    sendSysx(sysxMsg);	// Send the data.
    setDeviceReady(true);
}

void SysxIO::systemDataRequest()
{
    emit setStatusProgress(100);
    if (isConnected() && deviceReady())
    {
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Request System data"));
        setDeviceReady(false); // Reserve the device for interaction.
        QObject::disconnect(this, SIGNAL(sysxReply(QString)));
        QObject::connect(this, SIGNAL(sysxReply(QString)), this, SLOT(systemReply(QString)));
        sendSysx(systemRequest); // GR-55 System area data Request.
        emit setStatusProgress(0);
    }
    else
    {
        QString snork = tr("Ensure connection is active and retry<br>default data used");
        QMessageBox *msgBox = new QMessageBox();
        msgBox->setWindowTitle(deviceType + tr(" not connected !!"));
        msgBox->setIcon(QMessageBox::Information);
        msgBox->setText(snork);
        msgBox->show();
        QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
    };
}

void SysxIO::systemReply(QString replyMsg)
{
    QObject::disconnect(this, SIGNAL(sysxReply(QString)), this, SLOT(systemReply(QString)));
    setDeviceReady(true); // Free the device after finishing interaction.
    if(noError())
    {
        if(replyMsg.size()/2 == 1173)  // data format from the GR-55
        {
            /* TRANSLATE SYSX MESSAGE FORMAT to 128 byte data blocks */
            QString part1 = replyMsg.mid(0, 412); //from 0, copy system data upto 02000200 byte 128
            part1.append("7FF7");
            QString part2 = replyMsg.mid(412, 1934);
            part2.prepend("F041100000531202000300");
            replyMsg.clear();
            replyMsg.append(part1).append(part2);
            QString reBuild;       // Add correct checksum to patch strings
            QString sysxEOF;
            QString hex;
            int msgLength = replyMsg.length()/2;
            for(int i=0;i<msgLength*2;++i)
            {
                hex.append(replyMsg.mid(i*2, 2));
                sysxEOF = (replyMsg.mid((i*2)+4, 2));
                if (sysxEOF == "F7")
                {
                    int dataSize = 0; bool ok;
                    for(int h=checksumOffset;h<hex.size()-1;++h)
                    { dataSize += hex.mid(h*2, 2).toInt(&ok, 16); };
                    QString base = "80";                       // checksum calculate.
                    uint sum = dataSize % base.toInt(&ok, 16);
                    if(sum!=0) { sum = base.toInt(&ok, 16) - sum; };
                    QString checksum = QString::number(sum, 16).toUpper();
                    if(checksum.length()<2) {checksum.prepend("0");};
                    hex.append(checksum);
                    hex.append("F7");
                    reBuild.append(hex);
                    hex.clear();
                    sysxEOF.clear();
                    i=i+2;
                };
            };
            replyMsg = reBuild.toUpper();
            QString area = "System";
            setFileSource(area, replyMsg);		// Set the source to the data received.
            setFileName(tr("System Data from ") + deviceType);	// Set the file name to GR-55B system for the display.
            setDevice(true);				// Patch received from the device so this is set to true.
            setSyncStatus(true);			// We can't be more in sync than right now! :)
            emit updateTreePatch();
        }
        else
        {
            QMessageBox *msgBox = new QMessageBox();
            msgBox->setWindowTitle(deviceType + tr(" FloorBoard connection Error !!"));
            msgBox->setIcon(QMessageBox::Warning);
            msgBox->setTextFormat(Qt::RichText);
            QString msgText;
            msgText.append("<font size='+1'><b>");
            msgText.append(tr("The ROLAND ") + deviceType + tr(" Guitar Synthesizer was not found."));
            msgText.append("<b></font><br>");
            msgText.append(tr("any saved system data will be as shown on screen<br>"));
            msgText.append(tr("and the GR-55 system data might not be in sync<br>"));
            msgBox->setText(msgText);
            msgBox->show();
            QTimer::singleShot(3000, msgBox, SLOT(deleteLater()));
        };
    };
    //emit setStatusMessage(tr("Ready"));
    this->readyTimer->start(1000);
}

void SysxIO::writeToBuffer()
{
    setDeviceReady(false);			// Reserve the device for interaction.
    QObject::disconnect(this, SIGNAL(isChanged()),
                        this, SLOT(writeToBuffer()));

    QString sysxMsg;
    QList< QList<QString> > patchData = getFileSource().hex; // Get the loaded patch data.
    emit setStatusSymbol(2);
    emit setStatusMessage(tr("Sync to ")+deviceType);
    QString addr1 = tempDataWrite;
    QString addr2 = "00";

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
    setSyncStatus(true);		// In advance of the actual data transfer we set it already to sync.

    QObject::connect(this, SIGNAL(sysxReply(QString)),	// Connect the result signal
                     this, SLOT(resetDevice(QString)));					// to a slot that will reset the device after sending.
    sendSysx(sysxMsg);	// Send the data.
    setDeviceReady(true);
    emit setStatusProgress(33); // time wasting sinusidal statusbar progress
    SLEEP(50);
    emit setStatusProgress(66);
    SLEEP(150);
    emit setStatusProgress(100);
    SLEEP(150);
    emit setStatusProgress(75);
    SLEEP(150);
    emit setStatusProgress(42);
    SLEEP(50);
    //emit setStatusMessage(tr("Ready"));
    this->readyTimer->start(1000);
}

void SysxIO::relayUpdateSignal()
{
    emit updateSignal();
}

void SysxIO::errorEvent()
{
    this->setConnected(false);
    this->setSyncStatus(false);
    this->setDeviceReady(true);	// Free the device after finishing interaction.

    emit setStatusSymbol(0);
    emit setStatusProgress(0);
    emit setStatusMessage(tr("Not connected"));
}

void SysxIO::receiveEvent(QString rxData)
{
    if(rxData.mid(0,1)==QString("B") && rxData.mid(2,2)=="00") {bchange = true;};
    if(rxData.mid(0,1)==QString("B") && rxData.mid(2,2)=="20") {cchange = true;};
    if(rxData.mid(0,1)==QString("C") && bchange && cchange)
    {
        bchange = false;
        cchange = false;
        patchDelay->start(500);   // delay timer restarts if patch change jog wheel is still spinning, and only request patch if stationary for > 500ms.
    };

    for(int x=rxData.size()-1; x>2; x--)
    {
        x=x-1;
        rxData.insert(x, " ");
    };
    //qDebug() << "receiveEvent:" << rxData;
    emitStatusdBugMessage("receive event:" + rxData);
}

void SysxIO::updateCurrentPatch()
{
    patchDelay->stop();
    if(!bchange && !cchange)
    {
        emit updateCurrent();
    };

}

/*QList<QString> SysxIO::getMPTitems(QString hex1, QString hex2, QString hex3)
{
    QList<QString> items;
    for(int x=0; x<382; ++x)
    {
        QString num = QString::number(x, 16).toUpper();
                if(num.length()<2) {num.prepend("0");};  // work in progress
                    items.append(num);
    };
    this->MPTDataRequest(hex1, hex2, hex3);
    return items;
}

void SysxIO::MPTDataRequest(QString hex1, QString hex2, QString hex3)
{
    emit setStatusProgress(100);
    //QString replyMsg;
    if (isConnected())
    {
        emit setStatusSymbol(2);
        emit setStatusMessage(tr("Request MPT data"));
        setDeviceReady(false); // Reserve the device for interaction.
        QObject::disconnect(this, SIGNAL(sysxReply(QString)));
        QObject::connect(this, SIGNAL(sysxReply(QString)), this, SLOT(MPTReply(QString)));
        QString MPTrequest = "F0411000005311"+hex1;
        MPTrequest.append(hex2+hex3+"000000030000F7");
        sendSysx(systemRequest); // GR-55 System MPT bank data Request.
        emit setStatusProgress(0);
    };
}

void SysxIO::MPTReply(QString replyMsg)
{
    QList <QString> items;
    QObject::disconnect(this, SIGNAL(sysxReply(QString)), this, SLOT(MPTReply(QString)));
    setDeviceReady(true); // Free the device after finishing interaction.
    if(noError())
    {
        if(replyMsg.size()/2 == 397)  // data format from the GR-55 MPT
        {
            replyMsg = replyMsg.mid(22, 764).simplified().toUpper();; //copy data bits only
            for (int x=0; x<397; ++x)
            {
                items.append(replyMsg.mid(2, x*2));
            };
        };
    };
    //return items;
}
*/

void SysxIO::btDeviceList(QList<QString> list)
{
    btDevices = list;
}

void SysxIO::history(QString type)
{
    QString sysxMsg;
    if(type.contains("add"))
    {
        QList< QList<QString>> patchData = this->getFileSource().hex; // Get the loaded patch data.
        for(int i=0;i<patchData.size();++i)
        {
            QList<QString> data = patchData.at(i);
            for(int x=0;x<data.size();++x)
            {
                QString hex = data.at(x);
                if (hex.length() < 2) hex.prepend("0");
                sysxMsg.append(hex);
            };
        };
        if( sysxMsg.size()/2 == patchSize)
        {
            undo++;
            patchHistory.append(sysxMsg);
            if(patchHistory.count()>100)
            {
                patchHistory.removeAt(1);
                undo--;
            };
            if(patchHistory.count()>100)
            {
                patchHistory.removeAt(1);
                undo--;
            };
        };
        emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
        emit redo_Display_Signal(QString::number(patchHistory.count()-undo+1, 10)+" steps");
    };
    if(type.contains("revert"))
    {
        sysxMsg.append(patchHistory.at(0));
        setFileSource("patch", sysxMsg);
        patchHistory.clear();
        patchHistory.append(sysxMsg);
        undo = 1;
        redo = 1;
        if(isConnected() && !type.contains("noSend"))
        {
            writeToBuffer();
        };
        emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
        emit redo_Display_Signal(QString::number(redo-1, 10)+" steps");
        relayUpdateSignal();
    };
    if(type.contains("clear"))
    {
        patchHistory.clear();
        undo = 1;
        redo = 1;
        emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
        emit redo_Display_Signal(QString::number(redo-1, 10)+" steps");

        relayUpdateSignal();
    };
    if(type.contains("undo"))
    {
        if(patchHistory.count()>1)
        {
            historyHold = true;
            timerCount = 2;
            undo--;
            if(undo<1)
            {
                undo = 1;
            };
            sysxMsg.append(patchHistory.at(undo-1));
            setFileSource("patch", sysxMsg);
            emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
            emit redo_Display_Signal(QString::number(patchHistory.count()-undo, 10)+" steps");
            if(isConnected())
            {
                writeToBuffer();
            };
            relayUpdateSignal();
        };
    };
    if(type.contains("redo"))
    {
        if(patchHistory.count()>1 && undo<patchHistory.count())
        {
            historyHold = true;
            timerCount = 2;
            undo++;
            sysxMsg.append(patchHistory.at(undo-1));
            setFileSource("patch", sysxMsg);
            emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
            emit redo_Display_Signal(QString::number(patchHistory.count()-undo, 10)+" steps");
            if(isConnected())
            {
                writeToBuffer();
            };
            relayUpdateSignal();
        };
    };
    if(type.contains("initialise"))
    {
        undo = 1;
        redo = 1;
        emit undo_Display_Signal(QString::number(undo-1, 10)+" steps");
        emit redo_Display_Signal(QString::number(redo-1, 10)+" steps");
        sysxWriter file;
        file.setFile(":default.syx");  // Read the default sysex file so whe don't start empty handed.
        if(file.readFile())
        {
            setFileSource("Structure", file.getFileSource());
        };
        if(isConnected())
        {
            writeToBuffer();
        };
        relayUpdateSignal();
        patchHistory.clear();
        historyTimeOut();
    };
}

void SysxIO::historyTimeOut() // after each timer period, this function is called to check if the current data matches the previous copy snapshot,
{                             // and add to the undo history list.
    if(historyHold != previous_historyHold)
    {
        //qDebug() << "historyHold==" << historyHold;
        previous_historyHold = historyHold;
    };

    if(!historyHold)
    {
        QString sysxMsg;
        QList<QList<QString>> patchData = this->getFileSource().hex; // Get the loaded patch data, a string for each 128 byte address range.
        for(int i=0;i<patchData.size();++i)
        {
            QList<QString> data = patchData.at(i); // convert string lists to a single string.
            for(int x=0;x<data.size();++x)
            {
                QString hex = data.at(x);
                if (hex.length() < 2) hex.prepend("0");
                sysxMsg.append(hex);
            };
        };

        uint match=0;
        for(int f=0; f<patchHistory.count(); f++)
        {
            if(sysxMsg == patchHistory.at(f))
            {
                //qDebug() << " history match at" << f << " patchHistory.count()=" << patchHistory.count() << " undo=" << undo;
                match = f;
            };
        };

        if( sysxMsg.size()/2 == patchSize)  // continue if the patch data is the correct size.
        {
            if(patchHistory.isEmpty()) // if the first copy, will be the "revert" data, add to the list and clear the steps displays.
            {
                history("add");
                history("revert_noSend");
            }
            else if(sysxMsg != patchHistory.at(match))//patchHistory.last())  // if current patch data does not equal the previous history capture.
            {
                if(undo>patchHistory.count()-1)  // while we are not in an undo step.
                {
                    history("add");
                }
                else
                {
                    for(int x=undo-1; x<patchHistory.count(); x++ )
                    {
                        if(!patchHistory.isEmpty()) // don't remove any more if list is empty.
                        {
                            //qDebug() << "undo=" << undo << " x=" << x << " patchHistory.count()=" << patchHistory.count();
                            patchHistory.removeLast();
                        };
                    };
                    redo = 1;
                    history("add");
                };
            };
        };
    }
    else
    {
        if(timerCount>0)
        {
            timerCount--;
        };

        if(timerCount<1)
        {
            historyHold = false;
        };
    };
}
