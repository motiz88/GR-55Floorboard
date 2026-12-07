/****************************************************************************
**
** Copyright (C) 2007~2024 Colin Willcocks.
** All rights reserved.
** This file is part of "GT_Pocket FxFloorBoard".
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

#include "bluetoothIO.h" 
#include "SysxIO.h"
#include "globalVariables.h"
#include "Preferences.h"
#include <QGuiApplication>
#include <QtBluetooth>
#include <qbluetoothaddress.h>
#include <qbluetoothdevicediscoveryagent.h>
#include <qbluetoothlocaldevice.h>
#include <qbluetoothserviceinfo.h>
#include <qbluetoothlocaldevice.h>
#include <qbluetoothservicediscoveryagent.h>
#include <QLowEnergyController>
#if defined (Q_OS_ANDROID) && QT_VERSION < 0x060000   // Qt 6 asks in androidMidi.cpp
#include <QtAndroidExtras>
const QVector<QString> permissions({"android.permission.BLUETOOTH",
                                    "android.permission.BLUETOOTH_ADMIN",
                                    "android.permission.ACCESS_FINE_LOCATION",
                                    "android.permission.WRITE_EXTERNAL_STORAGE",
                                    "android.permission.READ_EXTERNAL_STORAGE"});
#endif


QString serviceUuid(QStringLiteral("03b80e5a-ede8-4b33-a751-6ce34ec4c700")); // BLE Midi service Uuid
QString characteristicUuid(QStringLiteral("7772e5db-3868-4112-a1a9-f2669d106bf3")); // BLE Midi characteristic Uuid
//QString characteristicUuid2(QStringLiteral("49535343-aca3-481c-91ec-d85e28a60318"));
QLowEnergyController *controller = nullptr;
//QLowEnergyController *controller2 = nullptr;
QBluetoothDeviceDiscoveryAgent *discoveryAgent = nullptr;
QLowEnergyService *service = nullptr;
//QLowEnergyService *service2 = nullptr;
int bluetoothIO::wait = 10;
QString bluetoothIO::sysxBuffer;
QString bluetoothIO::msgType = "name";
bool bluetoothIO::instance;

bluetoothIO::bluetoothIO()
{
SysxIO *sysxIO = SysxIO::Instance();
#if defined (Q_OS_ANDROID) && QT_VERSION < 0x060000
    for (const QString &permission : permissions) {
        auto result = QtAndroid::checkPermission(permission);
        if (result == QtAndroid::PermissionResult::Denied) {
            auto resultHash = QtAndroid::requestPermissionsSync(QStringList({permission}));
            if (resultHash[permission] == QtAndroid::PermissionResult::Denied)
                qDebug() << "ANDROID PERMISSION ERROR @@@@@@@@@@";
        }
    }
#endif
    this->midi = false; // true if transmitting cc# or PC, false if sysx.
    isService = false;
    this->timer = new QTimer(this);
    Preferences *preferences = Preferences::Instance();
    //index2 = -1;
    //qDebug() << "operating system info=" << QSysInfo::prettyProductName();
    //qDebug() << "BT device =" << preferences->getPreferences("Midi", "Source", "device");

#if defined (Q_OS_WIN)
    bool ok;
    QString ver = QSysInfo::productVersion();
    int version = ver.toInt(&ok,10); // in case we go > windows 11
    if((ver=="10" || ver=="11" || version>=10) && !ver.contains("7") && preferences->getPreferences("Midi", "Source", "device") == "1")
    {
        beginBluetooth();
    }
    else if(preferences->getPreferences("Midi", "Source", "device") == "1")
    {
        printErrorMessage(QSysInfo::prettyProductName(), " Bluetooth Midi is not supported on this operating system");
    };

#else
    if(preferences->getPreferences("Midi", "Source", "device") == "1")
    {
        /*#if QT_VERSION >= 0x060000
        QBluetoothPermission permission{};
        permission.setCommunicationModes(QBluetoothPermission::Access);
        qApp->requestPermission(QBluetoothPermission{}, [](const QPermission &permission) {
            qDebug() << "permission status" << permission.status();
            if (permission.status()
                    ==
                Qt::PermissionStatus::Granted
                )
                qDebug() << "granted";
        });

#endif*/
        if(sysxIO->btDevices.isEmpty())
        beginBluetooth();
    };
#endif

    // Connect signals
    QObject::connect(this, SIGNAL(setStatusSymbol(int)), sysxIO, SIGNAL(setStatusSymbol(int)));
    QObject::connect(this, SIGNAL(setStatusProgress(int)), sysxIO, SIGNAL(setStatusProgress(int)));
    QObject::connect(this, SIGNAL(setStatusMessage(QString)), sysxIO, SIGNAL(setStatusMessage(QString)));
    QObject::connect(this, SIGNAL(setStatusDebugMessage(QString)), sysxIO, SIGNAL(setStatusdBugMessage(QString)));
    QObject::connect(this, SIGNAL(errorSignal(QString, QString)), sysxIO, SLOT(errorSignal(QString, QString)));
    //QObject::connect(this, SIGNAL(connectSignal()), sysxIO, SIGNAL(connectSignal()));
    QObject::connect(this, SIGNAL(replyMsg(QString)),	sysxIO, SLOT(receiveSysx(QString)));
    QObject::connect(this, SIGNAL(midiFinished()), sysxIO, SLOT(finishedSending()));
    QObject::connect(this, SIGNAL(midiData(QString)), sysxIO, SLOT(receiveEvent(QString)));
    QObject::connect(this, SIGNAL(sendCC(QString)), sysxIO, SLOT(receiveEvent(QString)));
    QObject::connect(this->timer, SIGNAL(timeout()), this, SLOT(getData()));
    QObject::connect(this, SIGNAL(deviceList(QList<QString>)), sysxIO, SLOT(btDeviceList(QList<QString>)));

    if(preferences->getPreferences("Midi", "Source", "device") == "1")
    {
        QTimer *millisec = new QTimer;
        QObject::connect(millisec, SIGNAL(timeout()), this, SLOT(timeCode()));
        millisec->start(1); // timer increments BLE timestamp.
        QObject::connect(this->timer, SIGNAL(timeout()), this, SLOT(getData()));
    };
}

void bluetoothIO::beginBluetooth()
{
    nextController=0;
    if(!isService || !instance)
    {
        instance = true;

        QTimer *millisec = new QTimer;
        QObject::connect(millisec, SIGNAL(timeout()), this, SLOT(timeCode()));
        millisec->start(1); // timer increments BLE timestamp.
        QObject::connect(this->timer, SIGNAL(timeout()), this, SLOT(getData()));

        if(!QBluetoothLocalDevice::allDevices().empty())
        {
            localDevice.powerOn();  // Turn Bluetooth on
            //qDebug() << "Local Device:" << localDevice.name() << "(" << "Address:" << localDevice.address() << ")";

            localDevice.setHostMode(QBluetoothLocalDevice::HostDiscoverable); // Make it visible to others
            discoveryAgent = new QBluetoothDeviceDiscoveryAgent(this);

            QObject::connect(discoveryAgent, &QBluetoothDeviceDiscoveryAgent::finished, this, &bluetoothIO::deviceDiscoveryFinished);
#if QT_VERSION < 0x060000
            QObject::connect(discoveryAgent, QOverload<QBluetoothDeviceDiscoveryAgent::Error>::of(&QBluetoothDeviceDiscoveryAgent::error),
                             [=](QBluetoothDeviceDiscoveryAgent::Error)
                             {
                                 printErrorMessage(QString("Bluetooth discovery error"), QString(discoveryAgent->errorString()));
                             });
#endif
            emit setStatusDebugMessage("Begining Bluetooth LE Discovery");
            startDeviceDiscovery();
        };
    };
}

void bluetoothIO::printErrorMessage(QString error, QString errorString)
{
    isService = false;
    Preferences *preferences = Preferences::Instance();
    if(preferences->getPreferences("Midi", "Source", "device") != "0" /*&& !msgBox->isActiveWindow()*/)
    {
        this->msgBox = new QMessageBox();
        msgBox->isWindow();
        msgBox->setWindowTitle("   GT_Pocket FxFloorBoard Bluetooth     ");
        msgBox->setIcon(QMessageBox::Warning);
        msgBox->setTextFormat(Qt::RichText);
        QString msgText;
        msgText.append("waiting to find compatible device<br>");
        msgText.append("has a BLE Midi device been paired ?<br>");
        msgText.append("<font size='+2'><b>");
        msgText.append(error);
        msgText.append("<b></font><br>");
        msgText.append(errorString);
        msgBox->setText(msgText);
        msgBox->show();
        QTimer::singleShot(15000, msgBox, SLOT(deleteLater()));
        QTimer::singleShot(20000, this, SLOT(beginBluetooth()));
    };
}

bluetoothIO::~bluetoothIO()
{
    controller->disconnectFromDevice();
    delete controller;
    //controller2->disconnectFromDevice();
    //delete controller2;
    //qDebug() << "controllers disconnected and deleted";
}

void bluetoothIO::startDeviceDiscovery()
{
    if(!QBluetoothLocalDevice::allDevices().empty())
    {
        //serialDevices.clear();
        connect(discoveryAgent, SIGNAL(deviceDiscovered(QBluetoothDeviceInfo)),
                this, SLOT(deviceDiscovered(QBluetoothDeviceInfo)));
        discoveryAgent->setLowEnergyDiscoveryTimeout(3000);
        discoveryAgent->start(QBluetoothDeviceDiscoveryAgent::LowEnergyMethod);
    };
}

void bluetoothIO::deviceDiscovered(const QBluetoothDeviceInfo &device)
{
#ifdef Q_OS_DARWIN                                                            // Apple device dentity use device Uuid only, Windows uses device address only.
    QString devId = QString(device.name());
    qDebug() << "Found new device:" << device.name();
#else
    QString devId = QString(device.name()+ " " + device.address().toString());
    //qDebug() << "Found new device:" << device.name() << device.address().toString();
#endif
    
    Preferences *preferences = Preferences::Instance();
    if(devId.contains(preferences->getPreferences("Midi", "Bluetooth", "device")))
    {
        qDebug() << "last used Bt device match: " << devId;
        BtDevice = devId;
        emit setStatusDebugMessage("last used Bluetooth LE Device discovered");
    };

    /*if(devId.contains(preferences->getPreferences("Midi", "Bluetooth2", "device")))
    {
        //qDebug() << "Bt 2 device match: " << devId;
        Bt2Device = devId;
        emit setStatusDebugMessage("last used Bluetooth LE controller discovered");
    };*/
}

void bluetoothIO::deviceDiscoveryFinished()
{
    //serialDevices.clear();
    int idx = 0;
    QList<QBluetoothDeviceInfo> list = discoveryAgent->discoveredDevices();
    int len = list.length();

    if(list.isEmpty())
    {
        printErrorMessage("Bluetooth BLE Midi device not found.", " is BLE device paired ?");
    }
    else
    {
        for (int i = 0; i < len; i++)
        {
            QBluetoothDeviceInfo device = list.at(i);
#ifdef Q_OS_DARWIN

            QString name = device.name().toLatin1();
            if(name.isEmpty()) name.append("Unknown device");
            if(!this->serialDevices.contains(device.name().toLatin1()))
            {
                this->serialDevices.append(name);
            };
            qDebug() << "list device #" << i << " name:" << name;
            if(list.at(i).serviceUuids().count()>0)
            {
                for(int x=0; x<list.at(i).serviceUuids().count(); x++)
                {
                    if(list.at(i).serviceUuids().at(x).toString().contains(serviceUuid))
                    {
                        idx = i;
                        break;
                    };
                };
            };
#else
            this->serialDevices.append(device.name().toLatin1() + " " + device.address().toString());
            qDebug() << "device #" << i << " name:" << device.name() << " Address:" << device.address() << device.manufacturerData();
            if(nextController>=len)
            {
                nextController=0;
            };
            idx=nextController;
#endif
        };

        if(!BtDevice.isEmpty() && !BtDevice.contains("no BtLE"))
        {
            idx = this->serialDevices.indexOf(BtDevice);
        };
        // if the last saved device preference exists, and is currently present as a Bt device, and also has useful services, then selected this over the device selected in the list.
        //getBtDeviceList();
        emit deviceList(this->serialDevices);
        QBluetoothDeviceInfo device = list.at(idx);
        QBluetoothDeviceInfo::CoreConfigurations cfg = device.coreConfigurations();
        //qDebug() << "test flag" << cfg.testFlag(QBluetoothDeviceInfo::BaseRateAndLowEnergyCoreConfiguration) << cfg.testFlag(QBluetoothDeviceInfo::LowEnergyCoreConfiguration);
        if ((cfg.testFlag(QBluetoothDeviceInfo::BaseRateAndLowEnergyCoreConfiguration) || cfg.testFlag(QBluetoothDeviceInfo::LowEnergyCoreConfiguration)))
        {
            //qDebug() << "device supports BTLE.";
#if QT_VERSION < 0x060000
            controller = new QLowEnergyController(device);
#else
            controller = QLowEnergyController::createCentral(device, this);
#endif

#ifdef Q_OS_DARWIN
            qDebug() << "connecting to device #" << idx << " name:" << controller->QLowEnergyController::remoteName() << " Uuid:" << controller->QLowEnergyController::remoteDeviceUuid();
#else
            //qDebug() << "connecting to device #" << idx << " name:" << controller->QLowEnergyController::remoteName() << " address:" << controller->QLowEnergyController::remoteAddress();
#endif
            QObject::connect(controller, &QLowEnergyController::stateChanged, this, &bluetoothIO::controllerStateChanged);
            reconnect = 0;
            controller->connectToDevice();
        }
        else
        {
            qDebug() << "error: device does not support BTLE.";
        };

       /* if(!Bt2Device.isEmpty() && !Bt2Device.contains("no BtLE"))
        {
            index2 = this->serialDevices.indexOf(Bt2Device);

            QBluetoothDeviceInfo device2 = list.at(index2);
            QBluetoothDeviceInfo::CoreConfigurations cfg2 = device2.coreConfigurations();
            if (cfg2.testFlag(QBluetoothDeviceInfo::BaseRateAndLowEnergyCoreConfiguration) || cfg2.testFlag(QBluetoothDeviceInfo::LowEnergyCoreConfiguration))
            {
                //controller2 = new QLowEnergyController(device2);
#ifdef Q_OS_DARWIN
                //qDebug() << "connecting to device2 #" << index2 << " name:" << controller2->QLowEnergyController::remoteName() << " Uuid:" << controller2->QLowEnergyController::remoteDeviceUuid();
#else
                //qDebug() << "connecting to device2 #" << index2 << " name:" << controller2->QLowEnergyController::remoteName() << " address:" << controller2->QLowEnergyController::remoteAddress();
#endif
                if(!Bt2Device.isEmpty() && !Bt2Device.contains("no BtLE"))
                {
                    //  QObject::connect(controller2, &QLowEnergyController::stateChanged, this, &bluetoothIO::controller2StateChanged);
                    // if(!service2)controller2->connectToDevice();
                };
            }
        }
        else
        {
            qDebug() << "error: controller2 does not support BTLE.";
        };*/
    };
}

void bluetoothIO::controllerStateChanged()
{
    QLowEnergyController::ControllerState state = controller->state();
    //qDebug() << "controller state changed:" << state;
    if (state != QLowEnergyController::ConnectedState)
    {
        reconnect++;
        return;
    };
    // enumerate services
    if(reconnect<1000)
    {
        connect(controller, SIGNAL(discoveryFinished()), this, SLOT(serviceConnect()));
        controller->discoverServices();
    };
}

/*void bluetoothIO::controller2StateChanged()
{
       QLowEnergyController::ControllerState state2 = controller2->state();
   qDebug() << "controller2 state changed:" << state2;
    if (state2 != QLowEnergyController::ConnectedState)
    {
        reconnect++;
        qDebug() << "reconnect=" << reconnect;
        return;
    };
    // enumerate services
    if(reconnect<100)
    {
        connect(controller2, SIGNAL(discoveryFinished()), this, SLOT(service2Connect()));
        controller2->discoverServices();
    };
}*/

void bluetoothIO::serviceConnect()
{

    qDebug() << "***************** service1 connect *********************";
    int idx = -1;
    QList<QBluetoothUuid> list = controller->services();
    if(list.isEmpty())
    {
        qDebug() << "WARNING: service list is empty !!!!";
    };
    QBluetoothUuid uuid;
    int len = list.length();
    for (int i=0; i < len; i++)
    {
        uuid = QBluetoothUuid(list.at(i).toString());

        qDebug() << "idx service #:" << i << "  uuid:" << uuid.toString().toUpper();
        if(QString(uuid.toString()).contains(serviceUuid))
        {
            idx = i;
            qDebug() << "serviceConnect() idx service match !!"  << serviceUuid.toUpper();
            break;
        };
    };
    uuid = QBluetoothUuid(list.at(idx).toString());
    if(!QString(uuid.toString()).contains(serviceUuid))
    {
        qDebug() << "serviceDisconnect() idx BLE Midi service match not found !!";
        QObject::disconnect(controller, &QLowEnergyController::stateChanged, this, &bluetoothIO::controllerStateChanged);
        controller->disconnectFromDevice();
    }
    else if(controller)
    {
        //qDebug() << "done enumerating services. idx = " << QString::number(idx) << "\n";
        service = controller->createServiceObject(list.at(idx));

        if (!service)
        {
            qWarning() << "error: cannot create service object!";
            isService = false;
            return;
        };

        QObject::connect(service, &QLowEnergyService::stateChanged, this, &bluetoothIO::serviceStateChanged);
        QObject::connect(service, &QLowEnergyService::characteristicChanged, this, &bluetoothIO::charChanged);
        //QObject::connect(service, &QLowEnergyService::errorOccurred, this, &bluetoothIO::serviceError);
        //QObject::connect(service, &QLowEnergyService::error, this, &bluetoothIO::errorSignal);

        emit setStatusDebugMessage("Bluetooth LE Device discovering services");
        service->discoverDetails();
    };
}

void bluetoothIO::serviceError(QLowEnergyService::ServiceError error)
{
    qDebug() << "service error" << error;
    emit setStatusDebugMessage("Bluetooth LE Device services ERROR !!");
}

/*void bluetoothIO::service2Connect()
{
     qDebug() << "***************** service2 connect *********************";
    int idx = -1;
    QList<QBluetoothUuid> list = controller2->services();
    
    if(list.isEmpty())
    {
        qDebug() << "WARNING: service2 list is empty !!!!";
    };
    
    QBluetoothUuid uuid;
    const int len = list.length();
    for (int i=0; i < len; i++)
    {
        uuid = QBluetoothUuid(list.at(i).toString());
        qDebug() << "-------------------------------";
        qDebug() << "idx service2 #:" << i << "  uuid2:" << uuid;
        if(QString(uuid.toString()).contains(serviceUuid))
        {
            idx = i;
            qDebug() << "service2Connect() idx2=" << idx << " service2 match !!" << serviceUuid;
            //break;
        }
    };
    uuid = QBluetoothUuid(list.at(idx).toString());
    if(!QString(uuid.toString()).contains(serviceUuid))
    {

    }
    else if(controller2)
    {
        qDebug() << "done enumerating controller 2 services. idx = " << QString::number(idx);
        service2 = controller2->createServiceObject(list.at(idx));

        if (!service2)
        {
            qWarning() << "error: cannot create service 2 object!";
            return;
        };

        QObject::connect(service2, &QLowEnergyService::stateChanged, this, &bluetoothIO::service2StateChanged);
        QObject::connect(service2, &QLowEnergyService::characteristicChanged, this, &bluetoothIO::char2Changed);

        qDebug() << "discovering service2 details...";
        emit setStatusDebugMessage("Bluetooth LE controller discovering services");
        service2->discoverDetails();
    };
}*/

void bluetoothIO::serviceStateChanged(QLowEnergyService::ServiceState newState)
{
#if QT_VERSION >= 0x060000
    if(newState != service->RemoteServiceDiscovered && isService)
#else
    //if(newState != service->ServiceDiscovered && isService)
#endif
    {
        isService = false;
        emit setStatusDebugMessage("Bluetooth LE Device lost connection");
        qDebug() << "Bluetooth LE Device lost connection";
        // QObject::disconnect(controller, &QLowEnergyController::stateChanged, this, &bluetoothIO::controllerStateChanged);
    };

#if QT_VERSION >= 0x060000
    if(newState == service->RemoteServiceDiscovered)
#else
    if(newState != service->ServiceDiscovered)
#endif
    {
        isService = true;
        emit setStatusDebugMessage("Bluetooth LE Device connected");
        QList<QLowEnergyCharacteristic>	allChars = service->characteristics();
        for(int h=0; h<allChars.count(); h++)
        {           
            int lenDesc = allChars.at(h).descriptors().count();
            for (int j = 0; j < lenDesc; j++)
            {
                descriptor = allChars.at(h).descriptors().at(j);
                qDebug() << "descriptor:" << "name:" << descriptor.name() << "uuid:" << descriptor.uuid().toString().toUpper();
            };
        };
        qDebug() << "completed service scan";
        this->timer->start(20);
        Preferences *preferences = Preferences::Instance();
        if(preferences->getPreferences("Midi", "Source", "device") == "1")  // if source is bluetooth.
        {
            qDebug() << "connectedSignal emitted";
            QTimer::singleShot(500, this, SIGNAL(connectSignal()));
        };
    }
    else
    {
        qDebug() << "service discovered failed";
        this->timer->stop();
        isService = false;
    };
}

/*void bluetoothIO::service2StateChanged(QLowEnergyService::ServiceState newState)
{
      qDebug() << "service2StateChanged:" << newState;

#if QT_VERSION >= 0x060000
    if(newState != service2->RemoteServiceDiscovered)
#else
    if(newState != service2->ServiceDiscovered && isService)
#endif
    {
        emit setStatusDebugMessage("Bluetooth LE controller2 lost connection");
        qDebug() << "Bluetooth LE controller2 lost connection";
        // QObject::disconnect(controller2, &QLowEnergyController::stateChanged, this, &bluetoothIO::controller2StateChanged);
    };
#if QT_VERSION >= 0x060000
    if(newState != service2->RemoteServiceDiscovered)
#else
    if(newState != service2->ServiceDiscovered && isService)
#endif
    {
        emit setStatusDebugMessage("Bluetooth LE controller connected");
        QList<QLowEnergyCharacteristic>	allChars = service2->characteristics();
        QVector<QLowEnergyDescriptor> allDesc;
        for(int h=0; h<allChars.size(); h++)
        {
            qDebug() << "listing characteristics for service UUID:" << service2->serviceUuid();
            qDebug() << "-------------------------------";
            qDebug() << "\tcharacteristic #" << h;
            qDebug() << "\tname:" << allChars[h].name();
            qDebug() << "\tuuid:" << allChars[h].uuid();
            qDebug() << "descriptors:";

            int lenDesc = service2->characteristic(service2->serviceUuid()).descriptors().length();

            //int m = 0;
            for (int j = 0; j < lenDesc+1; j++)
            {
                descriptor2 = allChars[h].descriptors()[j];
                allDesc.append(allChars[h].descriptors()[j]);
                //qDebug() << "\tdescriptor #" << m << "\tname:" << descriptor.name() << "\tuuid:" << descriptor.uuid();
                //m++;
            };
        };
        service2->writeDescriptor(descriptor2, QByteArray::fromHex("0100"));
        // int interval = 5;
        // this->timer->start(interval);
        //qDebug() << "bt timer started with timing interval of" << interval << "ms";
    };
}*/

void bluetoothIO::charChanged(const QLowEnergyCharacteristic &c, const QByteArray &value)
{
    Q_UNUSED(c);
    QString msg = value.toHex().toUpper();
    if(msg.mid(4,2)=="F0" && msg.mid(msg.size()-2,2)=="F7"){msg.remove(msg.size()-4,2); msg.remove(0,4);}      // if a full sys message remove 3 bytes of time stamp (first 2 and 2nd to last).
    else if(msg.mid(4,2)=="F0" && msg.mid(msg.size()-2,2)!="F7"){msg.remove(0,4);}                             // if only the first part of a message, remove only the front 2 byte time stamp.
    else if(msg.mid(4,2)!="F0" && msg.mid(msg.size()-2,2)=="F7"){msg.remove(msg.size()-4,2); msg.remove(0,2);} // if only last part of message, remove first byte and 2nd to last byte time stamp.
    else if(msg.mid(4,2)!="F0" && msg.mid(msg.size()-2,2)!="F7" && msg.size()>10){msg.remove(0,2);}            // if the middle part of a message, remove the first byte time stamp, could still have finish and start of next message.
    else if(msg.size()==10){msg.remove(0,4);};

    if(msg.size()==6 && msg.mid(0,1)=="B")
    {
        emit sendCC(msg);
    }
    else
    {
        QString current;
        for (int i=0; i<msg.size(); i++)  // remove hex numbers above 7F except F0 and F7
        {
            bool ok;
            QString hex = msg.mid(i, 2).toUpper();
            if(hex.toInt(&ok, 16)<128 || hex.contains("F0") || hex.contains("F7") ) current.append(hex);
            i=i+1;
        };

        rxData.append(current);
    };

    msg.clear();
}

/*void bluetoothIO::char2Changed(const QLowEnergyCharacteristic &c, const QByteArray &value)
{
    Q_UNUSED(c);
    QString msg = value.toHex().toUpper();
    if(msg.mid(4,2)=="F0" && msg.mid(msg.size()-2,2)=="F7"){msg.remove(msg.size()-4,2); msg.remove(0,4);}      // if a full sys message remove 3 bytes of time stamp (first 2 and 2nd to last).
    else if(msg.mid(4,2)=="F0" && msg.mid(msg.size()-2,2)!="F7"){msg.remove(0,4);}                             // if only the first part of a message, remove only the front 2 byte time stamp.
    else if(msg.mid(4,2)!="F0" && msg.mid(msg.size()-2,2)=="F7"){msg.remove(msg.size()-4,2); msg.remove(0,2);} // if only last part of message, remove first byte and 2nd to last byte time stamp.
    else if(msg.mid(4,2)!="F0" && msg.mid(msg.size()-2,2)!="F7" && msg.size()>10){msg.remove(0,2);}            // if the middle part of a message, remove the first byte time stamp, could still have finish and start of next message.
    else if(msg.size()==10){msg.remove(0,4);};

    if(msg.size()==6 && msg.mid(0,1)=="B")
    {
        emit sendCC(msg);
    }
    else
    {
        QString current;
        for (int i=0; i<msg.size(); i++)  // remove hex numbers above 7F except F0 and F7
        {
            bool ok;
            QString hex = msg.mid(i, 2).toUpper();
            if(hex.toInt(&ok, 16)<128 || hex.contains("F0") || hex.contains("F7") ) current.append(hex);
            i=i+1;
        };

        rxData.append(current);
    };

    msg.clear();
}*/

/**************************** run() **************************************
 *************************************************************************/
void bluetoothIO::run()
{
    if(midi && midiMsg.size() > 1)	// Check if we are going to send sysx or midi data & have an actual midi message to send.
    {
        if(isService)
        {
            QString stMSB = QString::number(stampMSB, 16);
            QString stLSB = QString::number(stampLSB, 16);
            QString charValue;
            if (midiMsg.size() <= 6)		// if the midi message is <= 3 words
            {
                charValue = stMSB + stLSB + midiMsg;
            }
            else
            {
                charValue = stMSB + stLSB + midiMsg.mid(0,6) + stLSB + midiMsg.mid(6,6) + stLSB + midiMsg.mid(12,4);
            };

            QList<QLowEnergyCharacteristic>	allChars = service->characteristics();
            int index = 0;
            for(index=0; index<allChars.size(); index++)
            {
                if(allChars[index].uuid().toString().contains(characteristicUuid))  // midi controller characteristic.
                {
                    break;
                    qDebug() << "allChars.at(index) =" << allChars.at(index).uuid().toString() << " #" << index;
                };
            };
            QByteArray message = QByteArray::fromHex(charValue.toLatin1().data());
            service->writeCharacteristic(allChars.at(index), message, QLowEnergyService::WriteWithoutResponse);
            //qDebug() << "writing midi" << message.toHex().toUpper() << "to char #" << index;
        };

        emit setStatusSymbol(2);
        emit setStatusProgress(33); // time wasting sinusidal statusbar progress animation
        msleep(20);
        emit setStatusProgress(66);
        msleep(20);
        emit setStatusProgress(100);
        msleep(20);
        emit setStatusProgress(75);
        msleep(20);
        emit setStatusProgress(42);
        msleep(20);
        emit setStatusProgress(0);
        emit midiFinished(); // We are finished so we send a signal to free the device.
    }
    else       // if not a midi message, then it must be a sysx message
    {
        sendSerial(); // send via bt port
        if(!flag)
        {
            emit replyMsg("");
        };
    };
    emit midiFinished(); // We are finished so we send a signal to free the device.
    emit setStatusSymbol(1);
    emit setStatusProgress(0);
}

/*********************** queryBluetoothDevices() *****************************
 * Retrieves all bluetooth devices installed on your system and stores them
 * as a QList of QStrings and device id's.
 *************************************************************************/
void bluetoothIO::querySerialDevices()
{
    SysxIO *sysxIO = SysxIO::Instance();
    if(sysxIO->btDevices.isEmpty())
    {
        //QBluetoothDeviceDiscoveryAgent *discoveryAgent = new QBluetoothDeviceDiscoveryAgent(this);
        //connect(discoveryAgent, SIGNAL(deviceDiscovered(QBluetoothDeviceInfo)),
                //this, SLOT(deviceDiscovered(QBluetoothDeviceInfo)));
        startDeviceDiscovery();
    };
}

void bluetoothIO::getBtDeviceList()
{
    emit deviceList(this->serialDevices);
}

/*********************** sendSerial() **********************************
 * Prepares the sysx message before sending on the SERIAL PORT device. It
 * converts the message from a QString to a std::vector and opens, sends
 * to the SERIAL device.
 *************************************************************************/
void bluetoothIO::sendSerial()
{
    if(isService)
    {
        service->writeDescriptor(descriptor, QByteArray::fromHex("0000"));
        previousFlag = "off"; // disable notification
        QString newMsg;
        bool repeat = false;
        for(int i=0; i<sysxOutMsg.size(); i++)
        {
            QString stMSB = QString::number(stampMSB, 16).toUpper();
            QString stLSB = QString::number(stampLSB, 16).toUpper();

            QString hex = sysxOutMsg.mid(i, 2);
            if(hex=="F0")
            {
                newMsg.append(stMSB).append(stLSB);
            };
            if(hex=="F7")
            {
                newMsg.append(stLSB);
            };
            newMsg.append(hex.toUpper());
            i=i+1;

            if(hex=="F7")
            {
                QByteArray message = QByteArray::fromHex(newMsg.toLatin1().data());
                QList<QLowEnergyCharacteristic>	allChars = service->characteristics();
                int index = 0;
                for(index=0; index<allChars.size(); index++)
                {
                    if(allChars.at(index).uuid().toString().contains(characteristicUuid))
                    {
                        break;
                    };
                };
                //qDebug() << "---> char send: " << message.toHex().toUpper();//.remove(message.size()-4, 2).remove(0, 4);
                service->writeCharacteristic(allChars.at(0), message, QLowEnergyService::WriteWithoutResponse);
                sentMsg2 = sentMsg;
                sentMsg = newMsg;
                newMsg.clear();
                if(repeat)
                {
                    msleep(20);
                };
                repeat = true;
            };            
        };

        service->writeDescriptor(descriptor, QByteArray::fromHex("0100"));
        previousFlag = "on"; // enable notification

        if(service->error())
        {
            qDebug() << "error=" << service->error();
            emit setStatusDebugMessage("Bluetooth device write error, unpair/remove device and restart/pair device again, and restart this program");
        };
    };
}

void bluetoothIO::getData()  //  collects any (un)expected real time data.
{
    if(previousFlag != "on")
    {
        service->writeDescriptor(descriptor, QByteArray::fromHex("0100"));
        previousFlag = "on"; // enable notification
    };

    if(rxData.size()>0)
    {
        emit setStatusSymbol(3);
        emit setStatusProgress(rxData.size());
        int st=0;
        int sf=0;
        for(int n=0; n<rxData.size(); n++)
        {
            if(rxData.mid(n, 2 )=="F0")
            {
                st=n;
            };
            if(rxData.mid(n, 2)=="F7")
            {
                sf=n+2;
                if(rxData.mid(st, sf-st).size()>27)
                {
                    QString msg = rxData.mid(st, sf-st);
                    for(int x=0; x<msg.size(); x++)
                    {
                        if(msg.mid(x, 2)=="F0" && x>0)
                        {
                            msg.remove(0, x);
                        };
                        x=x+1;
                    };
                    emit midiData(msg);
                };
                rxData.remove(st, sf-st);
                //qDebug() <<  "bluetoothIO::rxData()=" << rxData.mid(st, sf-st);
            };
            n+=1;
        };

        //******** if the rxData buffer becomes jammed or starts filling with unallocated data, erase the buffer if it overflows past 256 bytes.
        if(last_count == 0)
        {
            last_byte = rxData.mid(0, 2);
        };
        if(last_count > 100 && last_byte==rxData.mid(0, 2) && rxData.size()>512)
        {
            rxData.clear();//remove(0, 2);
            last_count = 0;
        };
        last_count++;
    }
    else
    {
        last_count = 0;
    };
}

/*********************** sendSysxMsg() ***********************************
 * Starts a new thread that handles the send and receive of messages. //
 * this is where it starts from, sending a formatted data package
 * 0 relySize for send only.
 *************************************************************************/
void bluetoothIO::sendSysxMsg(QString sysxOutMsg)
{
    flag = false; // no reply required
    QString reBuild;
    QString sysxEOF;
    QString hex;
    int msgLength = sysxOutMsg.length()/2;
    for(int i=0;i<msgLength*2;++i)
    {
        hex.append(sysxOutMsg.mid(i*2, 2));
        sysxEOF = sysxOutMsg.mid((i*2)+4, 2);
        if (sysxEOF == "F7")
        {
            int dataSize = 0; bool ok;
            for(int h=checksumOffset; h<hex.size()-1; ++h)
            {
                dataSize += hex.mid(h*2, 2).toInt(&ok, 16);
            };
            // checksum calculate.
            uint sum = dataSize % 128;
            if(sum!=0)
            {
                sum = 128 - sum;
            };
            QString checksum = QString::number(sum, 16).toUpper();
            if(checksum.length()<2)
            {
                checksum.prepend("0");
            };
            hex.append(checksum);
            hex.append("F7");
            reBuild.append(hex);
            hex.clear();
            sysxEOF.clear();
            i=i+2;
        };
    };
    this->sysxOutMsg = reBuild.toUpper();
    msgType.clear();

    if (sysxOutMsg.contains(idRequestString))
    { msgType = "identity";  emit setStatusDebugMessage(tr("identity request")); flag = true; this->sysxOutMsg = idRequestString;};  // identity request not require checksum

    if((this->sysxOutMsg.mid(22, 8) == patchRequestDataSize) && (this->sysxOutMsg.mid(12, 2) == "11") )
    { msgType = "patch"; emit setStatusDebugMessage(tr("patch request")); flag = true;};

    if((this->sysxOutMsg.mid(22, 8) == "00000010") && (this->sysxOutMsg.mid(12, 2) == "11"))
    { msgType = "name";  emit setStatusDebugMessage(tr("name request")); flag = true;};

    if(this->sysxOutMsg.contains(systemRequest))
    { msgType = "system"; emit setStatusDebugMessage(tr("system request")); flag = true;};

    if(this->sysxOutMsg.mid(12, 2) == "11" && msgType.isEmpty())
    { msgType = "block"; emit setStatusDebugMessage(tr("block request")); flag = true;};

    if(this->sysxOutMsg.mid(12, 2) == "12")
    { msgType = "send only"; emit setStatusDebugMessage(tr("send only")); flag = false;};

    this->midi = false;
    if(isService)
    {
        //qDebug() << "sendSysxMsg: " << this->sysxOutMsg << "  MsgType=" << msgType;
        start();
    }
    else
    {
        emit midiFinished();
    };
}

/*********************** sendMidi() **********************************
 * Starts a new thread that handles the sending of the midi messages.
 * PC = 2 byte, cc# = 3 byte.
 **********************************************************************/
void bluetoothIO::sendMidi(QString midiMsg)
{
    this->midiMsg = midiMsg;
    this->midi = true;
    if(isService)
    {
        start();
    }
    else
    {
        emit midiFinished();
    };
}

/************************* timeCode *******************************
     1 millisecond  time counter for BLE time stamps
 **********************************************************************/
void bluetoothIO::timeCode()
{
    stampLSB++;
    if(stampLSB>191)
    {
        stampLSB=128;
        stampMSB++;
    };
    if(stampMSB>256)
    {
        stampMSB=128;
    };
}
