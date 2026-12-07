#!/usr/bin/env python3
"""A stand-in Roland GR-55 for testing GR-55 FloorBoard's MIDI on any platform.

It answers the identity request and RQ1 data requests (patches, patch names,
system and MPT data) from the SysEx dumps that ship with the application, and
stores DT1 writes. Every message in each direction is logged as a JSON line
with a timestamp, so that the byte streams of two platforms can be compared.

Transports:
  --stdio        hex messages, one per line, on stdin; replies on stdout.
                 Used by the web test (through Playwright) and the Android
                 test (through a TCP bridge).
  --alsa         an ALSA virtual MIDI port called "GR-55" (needs python-rtmidi).
  --tcp PORT     the stdio protocol over a TCP connection (Android emulator).
"""
import argparse
import json
import os
import socket
import sys
import time

HERE = os.path.dirname(os.path.abspath(__file__))
ROOT = os.path.normpath(os.path.join(HERE, '..', '..'))

ROLAND, DEVICE, MODEL = 0x41, 0x10, (0x00, 0x00, 0x53)
RQ1, DT1 = 0x11, 0x12
IDENTITY_REPLY = bytes.fromhex('F07E100602415302000000000000F7')
PATCH_REQUEST_SIZE = 0x31 << 7 | 0x34   # "00003134", the whole-patch request


def split_sysex(data):
    out, cur = [], bytearray()
    for b in data:
        if b == 0xF0:
            cur = bytearray()
        cur.append(b)
        if b == 0xF7:
            out.append(bytes(cur))
    return out


def addr_int(b4):
    return b4[0] << 21 | b4[1] << 14 | b4[2] << 7 | b4[3]


def int_addr(n):
    return bytes([(n >> 21) & 0x7F, (n >> 14) & 0x7F, (n >> 7) & 0x7F, n & 0x7F])


def checksum(body):
    return (0x80 - sum(body) % 0x80) % 0x80


def dt1(address, data):
    body = bytes(address) + bytes(data)
    return bytes([0xF0, ROLAND, DEVICE, *MODEL, DT1]) + body + bytes([checksum(body), 0xF7])


def parse_dt1(msg):
    """(address int, data bytes) of a DT1 message, or None."""
    if len(msg) < 14 or msg[1] != ROLAND or msg[6] != DT1:
        return None
    return addr_int(msg[7:11]), msg[11:-2]


def merge_like_gr55(stream):
    """The GR-55 answers a whole-patch request with fewer, longer messages than
    a .syx patch file holds: 1268 bytes rather than 1333. GR-55 FloorBoard
    turns one into the other by cutting the same 13-byte seams that this cuts
    (midiIO::sendSysxMsg); this does it the other way round, recomputing each
    merged message's checksum."""
    hexs = stream.hex().upper()
    for offset in (139, 267, 486, 614, 954):
        hexs = hexs[:offset * 2] + hexs[(offset + 13) * 2:]
    out = []
    for msg in split_sysex(bytes.fromhex(hexs)):
        body = msg[7:-2]
        out.append(msg[:7] + body + bytes([checksum(body), 0xF7]))
    return out


class FakeGr55:
    def __init__(self, log):
        self.log = log
        self.t0 = time.monotonic()
        self.patch = split_sysex(open(os.path.join(ROOT, 'default_gr55.syx'), 'rb').read())
        # Memory as the device would return it: (start address, data) per message.
        self.blocks = []
        for name in ('system.syx', 'system_MPT_only.syx'):
            for msg in split_sysex(open(os.path.join(ROOT, name), 'rb').read()):
                parsed = parse_dt1(msg)
                if parsed:
                    self.blocks.append(parsed)

    def record(self, direction, msg):
        self.log.write(json.dumps({'t': round(time.monotonic() - self.t0, 6),
                                   'dir': direction, 'hex': msg.hex().upper()}) + '\n')
        self.log.flush()

    def patch_messages(self, a0, a1, name):
        """The template patch at user/temporary address (a0, a1), with a name
        that says which patch it is."""
        out = []
        for i, msg in enumerate(self.patch):
            address, data = parse_dt1(msg)
            data = bytearray(data)
            if i == 0:
                data[0:16] = name.ljust(16)[:16].encode('ascii')
            out.append(dt1(bytes([a0, a1]) + int_addr(address)[2:], data))
        return out

    @staticmethod
    def patch_name(a0, a1):
        if a0 == 0x18:
            return 'Temporary'
        n = (a0 - 0x20) * 128 + a1
        return 'Fake U%02d:%d' % (n // 3 + 1, n % 3 + 1)

    def handle(self, msg):
        self.record('in', msg)
        replies = self.replies(msg)
        for r in replies:
            self.record('out', r)
        return replies

    def replies(self, msg):
        if len(msg) == 6 and msg[1] == 0x7E and msg[3:5] == b'\x06\x01':
            return [IDENTITY_REPLY]
        if len(msg) < 9 or msg[1] != ROLAND or tuple(msg[3:6]) != MODEL:
            return []
        if msg[6] == DT1:
            address, data = parse_dt1(msg)
            self.blocks = [b for b in self.blocks if b[0] != address] + [(address, data)]
            return []
        if msg[6] != RQ1 or len(msg) != 17:
            return []
        a, size = addr_int(msg[7:11]), addr_int(msg[11:15])
        a0, a1, a2, a3 = msg[7:11]
        if a0 >= 0x20 or a0 == 0x18:          # a user patch or the temporary patch
            name = self.patch_name(a0, a1)
            if size == PATCH_REQUEST_SIZE:
                stream = b''.join(self.patch_messages(a0, a1, name))
                return merge_like_gr55(stream)
            if (a2, a3) == (0, 1) and size == 0x10:  # name request
                return [dt1(msg[7:11], name.ljust(16)[:16].encode('ascii'))]
            return []
        inside = [b for b in self.blocks if a <= b[0] < a + size]
        if inside:
            return [dt1(int_addr(start), data) for start, data in sorted(inside)]
        for start, data in self.blocks:
            if start <= a < start + len(data):
                off = a - start
                return [dt1(int_addr(a), data[off:off + size])]
        return []


def run_stdio(dev, rfile, wfile):
    for line in rfile:
        line = line.strip()
        if not line:
            continue
        for msg in split_sysex(bytes.fromhex(line)) or [bytes.fromhex(line)]:
            for r in dev.handle(msg):
                wfile.write(r.hex().upper() + '\n')
            wfile.flush()


def run_alsa(dev):
    import rtmidi
    out = rtmidi.MidiOut()
    inp = rtmidi.MidiIn()
    inp.ignore_types(sysex=False)
    out.open_virtual_port('GR-55')
    inp.open_virtual_port('GR-55')

    def on_message(event, _):
        message, _delta = event
        for r in dev.handle(bytes(message)):
            out.send_message(list(r))

    inp.set_callback(on_message)
    print('fake GR-55 ready', file=sys.stderr, flush=True)
    try:
        while True:
            time.sleep(1)
    except KeyboardInterrupt:
        pass


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    mode = ap.add_mutually_exclusive_group(required=True)
    mode.add_argument('--stdio', action='store_true')
    mode.add_argument('--alsa', action='store_true')
    mode.add_argument('--tcp', type=int, metavar='PORT')
    ap.add_argument('--log', default='fake_gr55.jsonl')
    args = ap.parse_args()
    dev = FakeGr55(open(args.log, 'w'))
    if args.stdio:
        print('fake GR-55 ready', file=sys.stderr, flush=True)
        run_stdio(dev, sys.stdin, sys.stdout)
    elif args.alsa:
        run_alsa(dev)
    else:
        srv = socket.create_server(('127.0.0.1', args.tcp))
        print('fake GR-55 listening on', args.tcp, file=sys.stderr, flush=True)
        while True:
            conn, _ = srv.accept()
            with conn:
                run_stdio(dev, conn.makefile('r'), conn.makefile('w'))


if __name__ == '__main__':
    main()
