#!/bin/bash
# Runs the Android build on a connected device or emulator with the fake GR-55
# app (android-fake-gr55) as its MIDI device.
#   android_run.sh APP_APK FAKE_GR55_APK OUT_DIR [MESSAGES] [MAX_SECONDS]
# Waits until MESSAGES have crossed the port (default: as many as in the
# desktop reference) or MAX_SECONDS have passed. An emulator without a GPU
# redraws slowly, so this can take minutes; the bytes are what it checks.
set -eu
APP=$1; FAKE_APK=$2; OUT=$(mkdir -p "$3" && cd "$3" && pwd)
HERE=$(cd "$(dirname "$0")" && pwd)
WANT=${4:-$(wc -l < "$HERE/reference/desktop-linux-startup.jsonl")}; MAX=${5:-600}
python3 "$HERE/fake_gr55.py" --tcp 50555 --log "$OUT/fake_gr55.jsonl" 2>"$OUT/fake.err" & FAKE=$!
trap 'kill $FAKE 2>/dev/null' EXIT
until grep -q listening "$OUT/fake.err"; do sleep 0.2; done
adb reverse tcp:50555 tcp:50555
adb shell wm density 160          # one device pixel per Qt pixel, as on the desktop
adb install -r -g "$FAKE_APK"
adb install -r -g "$APP"
adb logcat -c
adb shell am start -W -n com.gumtown.gr55floorboard/org.qtproject.qt.android.bindings.QtActivity
for _ in $(seq "$((MAX / 10))"); do
    sleep 10
    n=$(adb shell run-as com.gumtown.fakegr55 cat files/android_midi.jsonl 2>/dev/null | wc -l)
    echo "$n of $WANT messages"
    [ "$n" -ge "$WANT" ] && break
done
sleep 5
adb exec-out screencap -p > "$OUT/final.png"
adb shell run-as com.gumtown.fakegr55 cat files/android_midi.jsonl > "$OUT/android_midi.jsonl" || true
adb logcat -d > "$OUT/logcat.txt"
echo "$(wc -l < "$OUT/android_midi.jsonl") messages; logs in $OUT"
