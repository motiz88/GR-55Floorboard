/****************************************************************************
**
** Copyright (C) 2007~2024 Colin Willcocks. 
** All rights reserved.
** This file is part of "Gear Grinder".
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

#ifndef BLUETOOTHIO_H 
#define BLUETOOTHIO_H
#include <QCoreApplication> 
#include <QApplication>
#include <QDebug>
#include <QLoggingCategory>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QLowEnergyController>
#include <QLowEnergyService>
#include <QtWidgets>
#include <QWidget>
#include <QThread>
#include <QString>
#include <QStringList>
#include <QList>
#include <QTimer>
#include <qbluetoothlocaldevice.h>
#include <QtBluetooth/qbluetoothaddress.h>
#include <QtBluetooth/qbluetoothserviceinfo.h>
#include <qbluetoothserver.h>
#include <qbluetoothserviceinfo.h>
#include <qbluetoothlocaldevice.h>
#include <qbluetoothservicediscoveryagent.h>
#include <QtBluetooth>
#if QT_VERSION >= 0x060000
#include <QPermissions>
#endif




class bluetoothIO: public QThread 
{
    Q_OBJECT

public:
    bluetoothIO();
    ~bluetoothIO();
    void getBtDeviceList();
    static QString sysxBuffer;

protected :

signals:
    void errorSignal(QString windowTitle, QString errorMsg);
    void replyMsg(QString sysxBuffer);
    void midiFinished();
    void setStatusSymbol(int value);
    void setStatusProgress(int value);
    void setStatusMessage(QString message);
    void setStatusDebugMessage(QString dBug);
    void midiData(QString data);
    void messageReceived(const QString &sender, const QString &message);
    void deviceList(QList<QString> serialDevices);
    void connectSignal();
    void sendCC(QString);
    void bluetoothPermissionStatus(int bluetoothPermissionStatus);

public slots:
    void beginBluetooth();
    void startDeviceDiscovery();
    void sendSysxMsg(QString sysxOutMsg);
    void sendMidi(QString midiMsg);

private slots:
    void getData();
    void deviceDiscoveryFinished();
    void serviceConnect();
    //void service2Connect();
    void deviceDiscovered(const QBluetoothDeviceInfo &device);    
    void timeCode();
    
private:
    void controllerStateChanged();
    //void controller2StateChanged();
    void serviceStateChanged(QLowEnergyService::ServiceState newState);
    //void service2StateChanged(QLowEnergyService::ServiceState newState);
    void charChanged(const QLowEnergyCharacteristic &c, const QByteArray &value);
    //void char2Changed(const QLowEnergyCharacteristic &c, const QByteArray &value);
    void serviceError(QLowEnergyService::ServiceError error);
    QString BtDevice;
    //QString Bt2Device;
    void querySerialDevices();
    void sendSerial();
    void run();
    static QString msgType;
    static bool dataReceive;
    bool rxMode;
    static int bytesTotal;
    static int bytesReceived;
    static int wait;
    QString sysxOutMsg;
    QString midiMsg;
    int dataSize;
    int h;
    QString reBuild;
    QString hex;
    bool midi;
    int count;
    QString lastMsg;
    QString device;
    QString lastDevice;
    bool flag;
    QString rxData;
    QBluetoothServiceInfo serviceInfo;
    QBluetoothLocalDevice localDevice;
    QLowEnergyDescriptor descriptor;
    //QLowEnergyDescriptor descriptor2;
    bool isService;
    QString previous;
    int stampMSB =128;
    int stampLSB = 128;
    static bool instance;
    void printErrorMessage(QString error, QString errorString);
    QString sentMsg;
    QString sentMsg2;
    QList<QString> serialDevices;
    int incr;
    int loopCount;    
    QTimer *millisec;
    QString previousFlag;
    int blockSize;
    int nextController;
    QTimer* timer;
    QMessageBox* msgBox;
    int reconnect;
    QString next;
    //int index2;
    QString last_byte;
    int last_count;
};

#endif // BLUETOOTHIO_H

