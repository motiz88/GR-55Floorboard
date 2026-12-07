# Building for Android and the web

The same `GR-55FloorBoard.pro` builds the desktop versions, an Android app
and a WebAssembly version that runs in a browser. The interface and MIDI code
are shared: nothing below changes how the desktop builds behave.

## What you need

- Qt 6.10 with the **Qt Bluetooth** module (Qt Connectivity), for each platform:
  - Android: one of `android_arm64_v8a`, `android_armv7`, `android_x86_64`,
    plus the Android SDK, NDK 27.2 and JDK 17 (Qt Creator's Android set-up
    installs these).
  - Web: `wasm_multithread` and Emscripten 4.0.7. Qt does not ship Qt
    Bluetooth for WebAssembly; build it once with
    `tools/build-qtbluetooth-wasm.sh <Qt>/6.10.3/wasm_multithread <Qt>/6.10.3/gcc_64`
    (about a minute).

## Building

In Qt Creator, open `GR-55FloorBoard.pro` and choose the Android or
WebAssembly kit. From a shell:

```sh
# Android: produces android-build/GR-55FloorBoard.apk
mkdir build-android && cd build-android
~/Qt/6.10.3/android_arm64_v8a/bin/qmake ../GR-55FloorBoard.pro
make -j8 && make apk

# Web: produces packager/GR-55FloorBoard.html and its files
source ~/emsdk/emsdk_env.sh
mkdir build-web && cd build-web
~/Qt/6.10.3/wasm_multithread/bin/qmake ../GR-55FloorBoard.pro
make -j8
```

`.github/workflows/build.yml` does all of this on every push and keeps the
results as artifacts.

## How each platform reaches the GR-55

| | MIDI | Bluetooth MIDI |
|---|---|---|
| Windows, macOS, Linux | RtMidi: WinMM, CoreMIDI, ALSA | the app's own Bluetooth LE connection ("Bluetooth" MIDI source), or the system's ports once paired |
| Android 10 and later | RtMidi: Android MIDI (AMidi) | Bluetooth MIDI devices advertising nearby are connected to Android's MIDI service while the app is open, so they appear among the system ports; the app's own Bluetooth LE connection also works |
| Web (Chrome, Edge, Opera, Firefox) | RtMidi: Web MIDI | devices paired with the computer appear as Web MIDI ports |

RtMidi is upstream 6.1.0 with one change: its Web MIDI input queues messages
for applications that poll (as this one does) and honours `ignoreTypes()`, as
its other backends do.

## Serving the web version

CI publishes the web build to <https://motiz88.github.io/GR-55Floorboard/>.

The page needs cross-origin isolation for its MIDI thread. A server that sends
`Cross-Origin-Opener-Policy: same-origin` and
`Cross-Origin-Embedder-Policy: require-corp` needs nothing else. On hosts that
cannot send headers (GitHub Pages), the bundled `coi-serviceworker.js` adds
them and reloads the page once. Preferences and saved files live in the
browser's storage for the site.

## Differences you may notice

- **Text** is drawn with Liberation Sans on Android and the web, which have no
  Arial. It has Arial's metrics, so everything lines up as on the desktop;
  the letter shapes differ slightly.
- **Style**: Android and the web use Qt's Fusion style, as Windows already does.
- **Opening and saving files** uses each platform's own picker: Android's,
  and the browser's on the web. On the web, saving shows the browser's Save
  dialog in Chrome and Edge; other browsers save to their downloads folder
  under the name you give. Files you open and save again go back where they
  came from on Android, and download again on the web.
- **Android's working folder** is Download, as in earlier Android builds of
  the editor.
- **Timing on the web**: each request to the GR-55 takes about 5 ms longer
  than on the desktop, because the browser hands work between the MIDI thread
  and the interface more slowly. The bytes, and the pauses the editor puts
  between messages, are the same.

## Tests

`tests/midi` holds a stand-in GR-55 (`fake_gr55.py`) that answers from the
SysEx files in this repository, and runners that connect it to each platform:
ALSA for Linux, a fake Web MIDI port in headless Chromium for the web, and a
small MIDI device app on an emulator for Android. `compare.py` checks that
each sends exactly the bytes the desktop build sent
(`tests/midi/reference/desktop-linux-startup.jsonl`) and reports the timing.
