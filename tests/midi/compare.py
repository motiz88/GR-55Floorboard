#!/usr/bin/env python3
"""Compares the MIDI GR-55 FloorBoard exchanged with fake_gr55.py on two runs.

    compare.py REFERENCE.jsonl OTHER.jsonl

Each file is a fake_gr55.py log (dir "in" = sent by the application) or a
web_run.mjs app_midi.jsonl (dir "out" = sent by the application; times in
milliseconds). Reports whether the bytes the application sent are identical,
message by message, and how the gaps between consecutive sends compare.
"""
import json
import statistics
import sys


def load(path):
    rows = [json.loads(line) for line in open(path) if line.strip()]
    app_side = 'app_midi' in path or 'android_midi' in path
    sent_dir = 'out' if app_side else 'in'
    scale = 1.0 if app_side else 1000.0      # to milliseconds
    sent = [(r['t'] * scale, r['hex']) for r in rows if r['dir'] == sent_dir]
    received = [r['hex'] for r in rows if r['dir'] != sent_dir]
    return sent, received


IDENTITY_REQUEST = 'F07E100601F7'


def drop_identity_retries(sent):
    """The editor repeats its identity request when the reply takes more than
    about 250 ms. In a browser that happens at start-up, when the page's main
    thread, which delivers Web MIDI input, is still busy; it is the editor's
    ordinary retry, so repeats before the first other request are dropped."""
    first_other = next((i for i, (_, h) in enumerate(sent) if h != IDENTITY_REQUEST), len(sent))
    leading = sent[:first_other]
    kept = leading[-1:] + sent[first_other:]
    return kept, len(leading) - len(leading[-1:])


def gaps(sent):
    return [b[0] - a[0] for a, b in zip(sent, sent[1:])]


def main():
    ref_path, other_path = sys.argv[1:3]
    ref, ref_rx = load(ref_path)
    other, other_rx = load(other_path)
    ref, ref_retries = drop_identity_retries(ref)
    other, other_retries = drop_identity_retries(other)
    print(f'identity request retries at start-up (left out): {ref_retries} (reference), {other_retries} (other)')
    print(f'sent by the application: {len(ref)} (reference), {len(other)} (other)')
    print(f'received by the application: {len(ref_rx)} (reference), {len(other_rx)} (other)')
    first_diff = next((i for i, (a, b) in enumerate(zip(ref, other)) if a[1] != b[1]), None)
    same = first_diff is None and len(ref) == len(other)
    if same:
        print('bytes sent: identical, message for message')
    else:
        i = first_diff if first_diff is not None else min(len(ref), len(other))
        print(f'bytes sent: differ from message {i}')
        for label, seq in (('reference', ref), ('other', other)):
            print(f'  {label}: ' + ' | '.join(h for _, h in seq[i:i + 3]))
    g_ref, g_other = gaps(ref), gaps(other)
    n = min(len(g_ref), len(g_other))
    if n:
        d = [abs(a - b) for a, b in zip(g_ref[:n], g_other[:n])]
        print(f'gap between sends, ms (reference / other): median {statistics.median(g_ref):.2f} / '
              f'{statistics.median(g_other):.2f}, min {min(g_ref):.2f} / {min(g_other):.2f}')
        print(f'per-gap difference, ms: median {statistics.median(d):.2f}, '
              f'95th percentile {sorted(d)[int(0.95 * (n - 1))]:.2f}, max {max(d):.2f}')
    return 0 if same else 1


if __name__ == '__main__':
    sys.exit(main())
