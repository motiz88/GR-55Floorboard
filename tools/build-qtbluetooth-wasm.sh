#!/bin/bash
# Builds Qt Bluetooth for Qt for WebAssembly and installs it into that Qt.
#
#   tools/build-qtbluetooth-wasm.sh QT_WASM_DIR QT_HOST_DIR
#   e.g. tools/build-qtbluetooth-wasm.sh ~/Qt/6.10.3/wasm_multithread ~/Qt/6.10.3/gcc_64
#
# Qt does not ship Qt Bluetooth for WebAssembly, but it builds there with its
# no-hardware backend, so bluetoothIO compiles unchanged and finds no devices
# (browsers reach Bluetooth MIDI devices through Web MIDI instead). Needs
# Emscripten on the PATH (emsdk_env.sh), CMake and Ninja; about a minute.
set -euo pipefail
QT_WASM_DIR=$(cd "$1" && pwd)
QT_HOST_DIR=$(cd "$2" && pwd)
VERSION=$(sed -n 's/^QT_VERSION = //p' "$QT_WASM_DIR/mkspecs/qconfig.pri" 2>/dev/null || true)
[ -n "$VERSION" ] || VERSION=$(basename "$(dirname "$QT_WASM_DIR")")
SERIES=${VERSION%.*}
WORK=$(mktemp -d)
trap 'rm -rf "$WORK"' EXIT
curl -fsSL "https://download.qt.io/official_releases/qt/$SERIES/$VERSION/submodules/qtconnectivity-everywhere-src-$VERSION.tar.xz" \
    | tar -xJ -C "$WORK"
mkdir "$WORK/build"
cd "$WORK/build"
"$QT_WASM_DIR/bin/qt-configure-module" "$WORK/qtconnectivity-everywhere-src-$VERSION" -no-feature-nfc -- \
    -DQT_HOST_PATH="$QT_HOST_DIR" > configure.log 2>&1 || { tail -30 configure.log; exit 1; }
cmake --build . --parallel
cmake --install . > /dev/null
echo "Qt Bluetooth $VERSION installed into $QT_WASM_DIR"
