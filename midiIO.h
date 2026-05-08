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

#ifndef MIDIIO_H
#define MIDIIO_H
#include <QThread>
#include <QString>
#include <QStringList>
#include <QList>
#include <QDebug>
#include <QTimer>

//class midiIODestroyer;

class midiIO: public QThread
{
    Q_OBJECT

public:
    midiIO();
    ~midiIO();
    //static midiIO* Instance();
    void sendSysx(QString sysxOutMsg);
    void sendMidiMsg(QString sysxOutMsg);
    QList<QString> getMidiOutDevices();
    QList<QString> getMidiInDevices();
    static QString sysxBuffer;

protected :
    //friend class midiIODestroyer;
    //virtual ~midiIO() { }

signals:
    void errorSignal(QString windowTitle, QString errorMsg);
    void replyMsg(QString sysxInMsg);
    void midiFinished();
    void setStatusSymbol(int value);
    void setStatusProgress(int value);
    void setStatusMessage(QString message);
    void setStatusdBugMessage(QString dBug);
    void errorEvent();
    void midiData(QString message);
    void timerSignal(bool tmr);

public slots:
    void sendSysxMsg(QString sysxOutMsg);
    void sendMidi(QString midiMsg);
    void getData();
    void timerOp(bool tmr);
    void closePorts();
    void timerOn();

private:
    void getMsg();
    void queryMidiInDevices();
    void queryMidiOutDevices();
    QList<QString> midiOutDevices;
    QList<QString> midiInDevices;
    void run();
    void receiveMsg();
    static QString msgType;
    static bool dataReceive;
    static int bytesTotal;
    static int bytesReceived;
    int midiOutPort;
    int midiInPort;
    QString sysxOutMsg;
    QString sysxInMsg;
    QString midiMsg;
    int dataSize;
    int h;
    QString reBuild;
    QString hex;
    bool midi;
    int count;
    void setPorts();
    QTimer* timer;
    QTimer* delay;
};

#endif // MIDIIO_H
