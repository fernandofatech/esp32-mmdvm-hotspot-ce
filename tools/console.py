#!/usr/bin/env python3
"""Send commands to the hotspot's serial console and print the answers.

  uv run --with pyserial tools/console.py [--port /dev/ttyACM0] [--wait 2] "status" "diag"

Lines starting with '@' are JSON (status, stats). With --json only those are printed, one per line.
"""
import argparse, glob, sys, time
import serial

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--port', default=None)
    ap.add_argument('--wait', type=float, default=2.0, help='seconds to collect output per command')
    ap.add_argument('--json', action='store_true')
    ap.add_argument('commands', nargs='+')
    a = ap.parse_args()
    port = a.port or (sorted(glob.glob('/dev/cu.usbmodem*') + glob.glob('/dev/ttyACM*')) or [None])[0]
    if not port:
        sys.exit('no serial port found')
    s = serial.Serial(port, 115200, timeout=0.1)
    s.reset_input_buffer()
    s.write(b'log off\n'); time.sleep(0.3); s.read(65536)
    for cmd in a.commands:
        s.write(cmd.encode() + b'\n')
        end = time.time() + a.wait
        buf = b''
        while time.time() < end:
            buf += s.read(4096)
        for line in buf.decode(errors='replace').splitlines():
            if a.json and not line.startswith('@'):
                continue
            print(line)
    s.write(b'log on\n')

if __name__ == '__main__':
    main()
