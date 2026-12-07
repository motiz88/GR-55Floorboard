package com.gumtown.fakegr55;

import android.media.midi.MidiDeviceService;
import android.media.midi.MidiReceiver;
import android.util.Log;

import java.io.BufferedReader;
import java.io.File;
import java.io.FileWriter;
import java.io.IOException;
import java.io.InputStreamReader;
import java.io.OutputStreamWriter;
import java.io.PrintWriter;
import java.io.Writer;
import java.net.Socket;
import java.nio.charset.StandardCharsets;
import java.util.concurrent.LinkedBlockingQueue;

/**
 * The "GR-55" MIDI device. Messages from the app go to fake_gr55.py on the
 * test host (127.0.0.1:50555 on the device, forwarded with adb reverse) as hex
 * lines; its replies come back the same way and are sent to the app. Each
 * message is logged with the device's clock to files/android_midi.jsonl.
 */
public class FakeGr55Service extends MidiDeviceService {
    private static final String TAG = "FakeGr55";
    private static final int PORT = 50555;

    private final LinkedBlockingQueue<String> toHost = new LinkedBlockingQueue<>();
    private final StringBuilder pending = new StringBuilder();
    private int expected;   // bytes still to come in a short message
    private Writer log;
    private long t0;

    @Override
    public void onCreate() {
        super.onCreate();
        t0 = System.nanoTime();
        try {
            log = new FileWriter(new File(getFilesDir(), "android_midi.jsonl"), false);
        } catch (IOException e) {
            Log.e(TAG, "No log file", e);
        }
        new Thread(this::bridge, "fake-gr55-bridge").start();
    }

    @Override
    public MidiReceiver[] onGetInputPortReceivers() {
        return new MidiReceiver[] { new MidiReceiver() {
            @Override
            public void onSend(byte[] data, int offset, int count, long timestamp) {
                for (int i = offset; i < offset + count; i++)
                    take(data[i] & 0xFF);
            }
        } };
    }

    /** Frames the byte stream from the app into whole messages. */
    private synchronized void take(int b) {
        if (b >= 0xF8)
            return;                                  // real-time bytes: not used
        if (b >= 0x80 && b != 0xF7) {
            pending.setLength(0);
            expected = b == 0xF0 ? -1 : ((b & 0xF0) == 0xC0 || (b & 0xF0) == 0xD0 ? 1 : 2);
        } else if (pending.length() == 0) {
            return;                                  // stray data byte
        } else if (expected > 0) {
            expected--;
        }
        pending.append(String.format("%02X", b));
        if ((expected == -1 && b == 0xF7) || expected == 0) {
            String hex = pending.toString();
            pending.setLength(0);
            record("out", hex);                      // sent by the app
            toHost.add(hex);
        }
    }

    private void record(String direction, String hex) {
        if (log == null)
            return;
        double ms = (System.nanoTime() - t0) / 1e6;
        synchronized (this) {
            try {
                log.write(String.format("{\"t\": %.3f, \"dir\": \"%s\", \"hex\": \"%s\"}\n", ms, direction, hex));
                log.flush();
            } catch (IOException e) {
                Log.e(TAG, "Log write failed", e);
            }
        }
    }

    private void bridge() {
        while (true) {
            try (Socket socket = new Socket("127.0.0.1", PORT)) {
                socket.setTcpNoDelay(true);
                PrintWriter out = new PrintWriter(new OutputStreamWriter(socket.getOutputStream(), StandardCharsets.US_ASCII), true);
                BufferedReader in = new BufferedReader(new InputStreamReader(socket.getInputStream(), StandardCharsets.US_ASCII));
                Thread reader = new Thread(() -> {
                    try {
                        String line;
                        while ((line = in.readLine()) != null) {
                            line = line.trim();
                            if (line.isEmpty())
                                continue;
                            byte[] bytes = new byte[line.length() / 2];
                            for (int i = 0; i < bytes.length; i++)
                                bytes[i] = (byte) Integer.parseInt(line.substring(2 * i, 2 * i + 2), 16);
                            record("in", line);      // received by the app
                            getOutputPortReceivers()[0].send(bytes, 0, bytes.length);
                        }
                    } catch (IOException e) {
                        Log.w(TAG, "Bridge read ended", e);
                    }
                }, "fake-gr55-reader");
                reader.start();
                Log.i(TAG, "Connected to the fake GR-55 on the host");
                while (!socket.isClosed()) {
                    out.println(toHost.take());
                    if (out.checkError())
                        break;
                }
            } catch (IOException e) {
                Log.w(TAG, "No fake GR-55 on the host yet; retrying", e);
                try { Thread.sleep(1000); } catch (InterruptedException ignored) { return; }
            } catch (InterruptedException e) {
                return;
            }
        }
    }
}
