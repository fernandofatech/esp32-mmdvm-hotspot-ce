#!/usr/bin/env python3
"""Save the hotspot's TFT screen as a PNG over the serial console (no web password needed).

  uv run --with pyserial tools/screenshot.py out.png              # current screen
  uv run --with pyserial tools/screenshot.py --all docs/img/tft   # every screen (button 2 steps)
"""
import argparse, base64, glob, json, os, struct, sys, time, zlib
import serial


def png(path, w, h, rgb565):
    rows = bytearray()
    for y in range(h):
        rows.append(0)
        for x in range(w):
            p = rgb565[(y * w + x) * 2] | rgb565[(y * w + x) * 2 + 1] << 8
            rows += bytes((((p >> 11) & 31) * 255 // 31, ((p >> 5) & 63) * 255 // 63, (p & 31) * 255 // 31))

    def chunk(t, d):
        return struct.pack('>I', len(d)) + t + d + struct.pack('>I', zlib.crc32(t + d) & 0xFFFFFFFF)

    with open(path, 'wb') as f:
        f.write(b'\x89PNG\r\n\x1a\n' + chunk(b'IHDR', struct.pack('>IIBBBBB', w, h, 8, 2, 0, 0, 0)) +
                chunk(b'IDAT', zlib.compress(bytes(rows), 9)) + chunk(b'IEND', b''))


def cmd(s, line, wait=0.4):
    s.write(line.encode() + b'\n')
    time.sleep(wait)


def grab(s):
    for attempt in range(3):
        try:
            return grab_once(s)
        except IOError as e:
            err = e
            cmd(s, 'screen prev', 0.3)   # an input wakes a dark screen (screen timeout)
            cmd(s, 'screen next', 1.2)
    raise err


def grab_once(s):
    s.reset_input_buffer()
    s.write(b'screenshot\n')
    hdr, data, end = None, [], time.time() + 15
    buf = b''
    while time.time() < end:
        buf += s.read(8192)
        while b'\n' in buf:
            line, buf = buf.split(b'\n', 1)
            line = line.strip()
            if line.startswith(b'@screenshot '):
                hdr = json.loads(line[12:])
                if 'error' in hdr:
                    raise IOError(hdr['error'])
            elif line == b'@end' and hdr:
                raw = base64.b64decode(b''.join(data))
                if len(raw) != hdr['w'] * hdr['h'] * 2:
                    raise IOError(f'short read: {len(raw)} bytes')
                return hdr['w'], hdr['h'], raw
            elif hdr and line and not line.startswith(b'['):
                data.append(line)
    raise IOError('timeout')


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('out')
    ap.add_argument('--port')
    ap.add_argument('--all', action='store_true', help='step through every screen, out is a directory')
    ap.add_argument('--screens', type=int, default=5)
    a = ap.parse_args()
    port = a.port or (sorted(glob.glob('/dev/cu.usbmodem*') + glob.glob('/dev/ttyACM*')) or [None])[0]
    s = serial.Serial(port, 115200, timeout=0.2)
    cmd(s, 'log off')
    try:
        if not a.all:
            png(a.out, *grab(s))
            print(a.out)
            return
        os.makedirs(a.out, exist_ok=True)
        for i in range(a.screens):
            w, h, raw = grab(s)
            path = os.path.join(a.out, f'screen-{i + 1}.png')
            png(path, w, h, raw)
            print(path)
            cmd(s, 'screen next', 1.5)
    finally:
        cmd(s, 'log on', 0.1)


if __name__ == '__main__':
    main()
