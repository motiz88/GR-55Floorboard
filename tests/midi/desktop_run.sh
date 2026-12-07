#!/bin/bash
# Runs a desktop (Linux) build under Xvfb with fake_gr55.py as an ALSA MIDI
# port called "GR-55", for SECONDS, from a fresh working directory.
#   desktop_run.sh APP_BINARY OUT_DIR [SECONDS]
set -u
APP=$(readlink -f "$1"); OUT=$(mkdir -p "$2" && cd "$2" && pwd); SECS=${3:-45}
HERE=$(cd "$(dirname "$0")" && pwd)
if ! python3 -c 'import rtmidi' 2>/dev/null || [ ! -e /dev/snd/seq ]; then
    echo "warning: no ALSA sequencer or python3-rtmidi here; desktop MIDI run skipped" >&2
    exit 0
fi
Xvfb :91 -screen 0 1920x1080x24 >/dev/null 2>&1 & XVFB=$!
python3 "$HERE/fake_gr55.py" --alsa --log "$OUT/fake_gr55.jsonl" 2>"$OUT/fake.err" & FAKE=$!
sleep 2
WORK=$(mktemp -d); cd "$WORK"
DISPLAY=:91 "$APP" > "$OUT/app.log" 2>&1 & APPPID=$!
sleep "$SECS"
DISPLAY=:91 import -window root "$OUT/final.png" 2>/dev/null || true
kill $APPPID $FAKE $XVFB 2>/dev/null
wait 2>/dev/null
echo "$(wc -l < "$OUT/fake_gr55.jsonl") messages; logs in $OUT"
