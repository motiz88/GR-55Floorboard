// SPDX-License-Identifier: GPL-2.0-or-later
// This file is part of "GR-55 FloorBoard".

#ifndef ANDROIDMIDI_H
#define ANDROIDMIDI_H

// Android only. Asks for the runtime permissions the desktop builds never need
// to ask for (Bluetooth, and on Android 10 storage), and when the MIDI source
// is the system's MIDI ports, connects Bluetooth MIDI devices to Android's MIDI
// service so that they are among them (see BluetoothMidi.java).
void androidSetUpMidi();

#endif // ANDROIDMIDI_H
