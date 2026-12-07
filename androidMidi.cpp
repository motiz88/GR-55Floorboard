// SPDX-License-Identifier: GPL-2.0-or-later
// This file is part of "GR-55 FloorBoard".

#include "androidMidi.h"
#include "Preferences.h"

#include <QCoreApplication>
#include <QGuiApplication>
#include <QJniObject>
#include <QPermissions>
#include <QtCore/private/qandroidextras_p.h>

namespace {

const char *bluetoothMidiClass = "com/gumtown/gr55floorboard/BluetoothMidi";

void startBluetoothMidi()
{
    QJniObject::callStaticMethod<void>(bluetoothMidiClass, "start", "(Landroid/content/Context;)V",
                                       QNativeInterface::QAndroidApplication::context().object());
}

void stopBluetoothMidi()
{
    QJniObject::callStaticMethod<void>(bluetoothMidiClass, "stop", "()V");
}

void onBluetoothPermission(const QPermission &permission)
{
    if (permission.status() != Qt::PermissionStatus::Granted)
        return;
    // Source "0" is the system's MIDI ports (RtMidi); "1" is the app's own
    // Bluetooth LE connection (bluetoothIO), which needs no help here.
    if (Preferences::Instance()->getPreferences("Midi", "Source", "device") != "0")
        return;
    startBluetoothMidi();
    QObject::connect(qApp, &QGuiApplication::applicationStateChanged, qApp, [](Qt::ApplicationState state) {
        if (state == Qt::ApplicationActive)
            startBluetoothMidi();
        else
            stopBluetoothMidi();
    });
}

void requestBluetoothPermission()
{
    QBluetoothPermission permission;
    permission.setCommunicationModes(QBluetoothPermission::Access);
    qApp->requestPermission(permission, qApp, &onBluetoothPermission);
}

} // namespace

void androidSetUpMidi()
{
    // One permission request at a time: storage first where it is needed.
    if (QNativeInterface::QAndroidApplication::sdkVersion() <= 29) {
        QtAndroidPrivate::requestPermission(QStringLiteral("android.permission.WRITE_EXTERNAL_STORAGE"))
            .then(qApp, [](QtAndroidPrivate::PermissionResult) { requestBluetoothPermission(); });
    } else {
        requestBluetoothPermission();
    }
}
