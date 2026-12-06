"""Talk Improv Wi-Fi (serial) to the hotspot like the online installer does, to test it.

  uv run --with pyserial tools/improv_test.py               # device info, state, scan
  uv run --with pyserial tools/improv_test.py --wifi SSID PASS   # provision a network
"""
import argparse, glob, sys, time
import serial

HDR = b'IMPROV'

def packet(ptype, data):
    p = HDR + bytes([1, ptype, len(data)]) + bytes(data)
    return p + bytes([sum(p) & 0xFF]) + b'\n'

def rpc(cmd, payload=b''):
    return packet(3, bytes([cmd, len(payload)]) + payload)

def read_packets(s, seconds):
    buf, out, end = b'', [], time.time() + seconds
    while time.time() < end:
        buf += s.read(4096)
        while True:
            i = buf.find(HDR)
            if i < 0 or len(buf) < i + 9:
                break
            n = buf[i + 8]
            if len(buf) < i + 10 + n:
                break
            pkt = buf[i:i + 10 + n]
            buf = buf[i + 10 + n:]
            ok = sum(pkt[:-1]) & 0xFF == pkt[-1]
            out.append((pkt[7], pkt[9:9 + n], ok))
    return out

def strings(data):
    res, k = [], 2
    while k < len(data):
        l = data[k]; res.append(data[k + 1:k + 1 + l].decode(errors='replace')); k += 1 + l
    return res

NAMES = {1: 'state', 2: 'error', 4: 'result'}
STATES = {2: 'ready', 3: 'provisioning', 4: 'provisioned'}

def show(pkts, hide_ssids=False):
    for t, d, ok in pkts:
        if t == 1: print('  state', STATES.get(d[0], d[0]), '' if ok else '(BAD CHECKSUM)')
        elif t == 2: print('  error', d[0], '' if ok else '(BAD CHECKSUM)')
        elif t == 4:
            st = strings(d)
            if hide_ssids and d[0] == 4 and st: st = ['<ssid>'] + st[1:]
            print('  result cmd', d[0], st, '' if ok else '(BAD CHECKSUM)')

def main():
    a = argparse.ArgumentParser()
    a.add_argument('--port', default=(glob.glob('/dev/cu.usbmodem*') + glob.glob('/dev/ttyACM*') + [''])[0])
    a.add_argument('--wifi', nargs=2, metavar=('SSID', 'PASS'))
    a.add_argument('--boot-wait', type=float, default=35)
    a = a.parse_args()
    s = serial.Serial(a.port, 115200, timeout=0.2)
    time.sleep(a.boot_wait)
    s.reset_input_buffer()
    print('device info:'); s.write(rpc(3)); show(read_packets(s, 2))
    print('current state:'); s.write(rpc(2)); show(read_packets(s, 2))
    print('scan:'); s.write(rpc(4)); show(read_packets(s, 8), hide_ssids=True)
    print('bad checksum:'); s.write(rpc(2)[:-2] + b'\x00\n'); show(read_packets(s, 2))
    print('console still works:'); s.write(b'get privacy\n'); time.sleep(1); print(' ', s.read(500).decode(errors='replace').strip().splitlines()[-1:])
    if a.wifi:
        ssid, pw = a.wifi[0].encode(), a.wifi[1].encode()
        print('send wifi', a.wifi[0] + ':')
        s.write(rpc(1, bytes([len(ssid)]) + ssid + bytes([len(pw)]) + pw)); show(read_packets(s, 50))

main()
