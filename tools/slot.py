#!/usr/bin/env python3
"""Choose which app slot the ESP32 boots from, by rewriting only the otadata partition (8 KiB).

The otadata address is read from the partition table on the device: 0xE000 on the T-Display-S3 and
ETH-Elite, 0x1E000 on the CE Lite and CE Max (a fixed 0xE000 there would land inside the settings).

Commercial T-Display-S3 hotspots ship with the seller's firmware in app0. Put this firmware in app1
(tools/flash-app1.sh) and switch between the two at any time, without losing either:

  tools/slot.py app0    boot the factory firmware again
  tools/slot.py app1    boot this firmware
  tools/slot.py show    which slot is active

Port: --port, or $PORT, or the first USB serial port found. Needs esptool ('pip install esptool',
or uv installed: 'uvx esptool' is used). Override with $ESPTOOL.

esp_ota_select_entry_t: ota_seq (u32), seq_label[20], ota_state (u32), crc32(ota_seq). The
bootloader picks the highest valid seq; the slot is (seq - 1) % 2.
"""
import glob, os, shlex, shutil, struct, subprocess, sys, tempfile, zlib


def find_port():
    for i, a in enumerate(sys.argv):
        if a == '--port' and i + 1 < len(sys.argv):
            return sys.argv[i + 1]
    ports = sorted(glob.glob('/dev/cu.usbmodem*') + glob.glob('/dev/ttyACM*') + glob.glob('/dev/ttyUSB*'))
    return os.environ.get('PORT') or (ports[0] if ports else None)


def esptool_cmd():
    if os.environ.get('ESPTOOL'):
        return shlex.split(os.environ['ESPTOOL'])
    for name in ('esptool', 'esptool.py'):
        if shutil.which(name):
            return [name]
    if shutil.which('uvx'):
        return ['uvx', 'esptool']
    sys.exit('esptool not found: pip install esptool')


def esptool(port, *args):
    r = subprocess.run([*esptool_cmd(), '--port', port, '--baud', '921600', *args], capture_output=True, text=True)
    if r.returncode:
        sys.exit(r.stdout[-600:] + r.stderr[-600:])


def otadata_offset(port, d):
    """Offset of the otadata partition (type 1, subtype 0) in the table at 0x8000."""
    f = os.path.join(d, 'pt.bin')
    esptool(port, 'read_flash', '0x8000', '0xc00', f)
    b = open(f, 'rb').read()
    for i in range(0, len(b) - 31, 32):
        magic, ptype, sub, off = struct.unpack_from('<HBBI', b, i)
        if magic != 0x50AA:
            break
        if ptype == 1 and sub == 0:
            return off
    sys.exit('no otadata partition in the table at 0x8000')


def entry(seq):
    e = struct.pack('<I', seq) + b'\xff' * 20 + struct.pack('<I', 0xFFFFFFFF)
    return e + struct.pack('<I', zlib.crc32(struct.pack('<I', seq), 0xFFFFFFFF))


def main():
    args = [a for a in sys.argv[1:] if not a.startswith('--') and a != find_port()]
    target = args[0] if args else 'show'
    port = find_port()
    if not port:
        sys.exit('no ESP32 found on USB (use --port)')
    with tempfile.TemporaryDirectory() as d:
        f = os.path.join(d, 'ota.bin')
        if target not in ('show', 'app0', 'app1'):
            sys.exit(__doc__)
        ota = hex(otadata_offset(port, d))
        if target == 'show':
            esptool(port, 'read_flash', ota, '0x2000', f)
            b = open(f, 'rb').read()
            seqs = []
            for off in (0, 0x1000):
                seq, = struct.unpack_from('<I', b, off)
                crc, = struct.unpack_from('<I', b, off + 28)
                if seq != 0xFFFFFFFF and crc == zlib.crc32(struct.pack('<I', seq), 0xFFFFFFFF):
                    seqs.append(seq)
            print('booting', f'app{(max(seqs) - 1) % 2}' if seqs else 'app0 (empty otadata)')
            return
        seq = {'app0': 1, 'app1': 2}[target]
        open(f, 'wb').write(entry(seq) + b'\xff' * (0x1000 - 32) + b'\xff' * 0x1000)
        esptool(port, 'write_flash', ota, f)
        print(f'now booting {target}; the device restarts')


if __name__ == '__main__':
    main()
