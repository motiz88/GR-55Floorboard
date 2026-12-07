#!/bin/bash
# Runs the Android build on a connected device or emulator with the fake GR-55
# app (android-fake-gr55) as its MIDI device, for SECONDS.
#   android_run.sh APP_APK FAKE_GR55_APK OUT_DIR [SECONDS]
set -eu
APP=$1; FAKE_APK=$2; OUT=$(mkdir -p "$3" && cd "$3" && pwd); SECS=${4:-60}
HERE=$(cd "$(dirname "$0")" && pwd)
python3 "$HERE/fake_gr55.py" --tcp 50555 --log "$OUT/fake_gr55.jsonl" 2>"$OUT/fake.err" & FAKE=$!
trap 'kill $FAKE 2>/dev/null' EXIT
adb reverse tcp:50555 tcp:50555
adb install -r -g "$FAKE_APK"
adb install -r -g "$APP"
adb shell wm density 160          # one device pixel per Qt pixel, as on the desktop
adb logcat -c
adb shell am start -W -n com.gumtown.gr55floorboard/org.qtproject.qt.android.bindings.QtActivity
sleep "$SECS"
adb exec-out screencap -p > "$OUT/final.png"
adb shell run-as com.gumtown.fakegr55 cat files/android_midi.jsonl > "$OUT/android_midi.jsonl" || true
adb logcat -d > "$OUT/logcat.txt"
echo "$(wc -l < "$OUT/android_midi.jsonl") messages; logs in $OUT"
