package com.gumtown.gr55floorboard;

import android.bluetooth.BluetoothAdapter;
import android.bluetooth.BluetoothDevice;
import android.bluetooth.BluetoothManager;
import android.bluetooth.le.BluetoothLeScanner;
import android.bluetooth.le.ScanCallback;
import android.bluetooth.le.ScanFilter;
import android.bluetooth.le.ScanResult;
import android.bluetooth.le.ScanSettings;
import android.content.Context;
import android.media.midi.MidiDevice;
import android.media.midi.MidiDeviceInfo;
import android.media.midi.MidiManager;
import android.os.Handler;
import android.os.Looper;
import android.os.ParcelUuid;
import android.util.Log;

import java.io.IOException;
import java.util.Collections;
import java.util.HashMap;
import java.util.HashSet;
import java.util.Map;
import java.util.Set;

/**
 * Connects Bluetooth LE MIDI devices to Android's MIDI service, so that their
 * ports are system MIDI ports, listed and opened through RtMidi (AMidi) exactly
 * like USB MIDI devices.
 *
 * Desktop systems pair a Bluetooth MIDI device once in their own settings and
 * then show it as an ordinary MIDI port. Android has no such setting: an app
 * finds the device itself and opens it with MidiManager.openBluetoothDevice(),
 * and the device's ports exist for as long as the app holds it open. So while
 * the app is in the foreground this scans for devices advertising the
 * Bluetooth LE MIDI service and opens each one it sees; it keeps them open
 * until the device goes away or the process ends.
 */
public final class BluetoothMidi {
    private static final String TAG = "GR55BluetoothMidi";
    private static final ParcelUuid MIDI_SERVICE =
            ParcelUuid.fromString("03B80E5A-EDE8-4B33-A751-6CE34EC4C700");

    private static final Handler handler = new Handler(Looper.getMainLooper());
    private static final Map<String, MidiDevice> open = new HashMap<>();
    private static final Set<String> opening = new HashSet<>();
    private static MidiManager midiManager;
    private static BluetoothLeScanner scanner;
    private static boolean scanning;

    private BluetoothMidi() {}

    /** Starts scanning, or carries on. Needs BLUETOOTH_SCAN and BLUETOOTH_CONNECT
     * (Android 12 and later) or location access (earlier), already granted. */
    public static void start(final Context context) {
        handler.post(() -> startOnMainThread(context.getApplicationContext()));
    }

    /** Stops scanning. Devices already open stay open. */
    public static void stop() {
        handler.post(BluetoothMidi::stopOnMainThread);
    }

    private static void startOnMainThread(Context context) {
        if (scanning)
            return;
        if (midiManager == null) {
            midiManager = (MidiManager) context.getSystemService(Context.MIDI_SERVICE);
            if (midiManager == null)
                return;
            midiManager.registerDeviceCallback(new MidiManager.DeviceCallback() {
                @Override
                public void onDeviceRemoved(MidiDeviceInfo info) {
                    BluetoothDevice device = info.getProperties()
                            .getParcelable(MidiDeviceInfo.PROPERTY_BLUETOOTH_DEVICE);
                    if (device != null)
                        close(device.getAddress());
                }
            }, handler);
        }
        BluetoothManager bluetoothManager =
                (BluetoothManager) context.getSystemService(Context.BLUETOOTH_SERVICE);
        BluetoothAdapter adapter = bluetoothManager == null ? null : bluetoothManager.getAdapter();
        if (adapter == null || !adapter.isEnabled())
            return;
        scanner = adapter.getBluetoothLeScanner();
        if (scanner == null)
            return;
        ScanFilter filter = new ScanFilter.Builder().setServiceUuid(MIDI_SERVICE).build();
        ScanSettings settings = new ScanSettings.Builder()
                .setScanMode(ScanSettings.SCAN_MODE_LOW_POWER).build();
        try {
            scanner.startScan(Collections.singletonList(filter), settings, scanCallback);
            scanning = true;
        } catch (SecurityException e) {
            Log.w(TAG, "No permission to scan for Bluetooth MIDI devices", e);
        }
    }

    private static void stopOnMainThread() {
        if (!scanning)
            return;
        scanning = false;
        try {
            scanner.stopScan(scanCallback);
        } catch (SecurityException | IllegalStateException e) {
            Log.w(TAG, "Could not stop the Bluetooth scan", e);
        }
    }

    private static final ScanCallback scanCallback = new ScanCallback() {
        @Override
        public void onScanResult(int callbackType, ScanResult result) {
            connect(result.getDevice());
        }

        @Override
        public void onScanFailed(int errorCode) {
            Log.w(TAG, "Bluetooth MIDI scan failed: " + errorCode);
            scanning = false;
        }
    };

    private static void connect(final BluetoothDevice device) {
        final String address = device.getAddress();
        if (open.containsKey(address) || opening.contains(address))
            return;
        opening.add(address);
        midiManager.openBluetoothDevice(device, midiDevice -> {
            opening.remove(address);
            if (midiDevice == null) {
                Log.w(TAG, "Could not open Bluetooth MIDI device " + address);
                return;
            }
            open.put(address, midiDevice);
            Log.i(TAG, "Bluetooth MIDI device connected: " + address);
        }, handler);
    }

    private static void close(String address) {
        MidiDevice device = open.remove(address);
        if (device == null)
            return;
        try {
            device.close();
        } catch (IOException e) {
            Log.w(TAG, "Closing Bluetooth MIDI device " + address, e);
        }
    }
}
