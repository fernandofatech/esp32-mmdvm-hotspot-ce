#!/usr/bin/env bash
# Build (PlatformIO env tdisplay-s3) and write the firmware to app1 (0x310000), then boot from it.
# The seller's factory firmware stays untouched in app0: `tools/slot.py app0` goes back to it.
#   tools/flash-app1.sh [--port /dev/ttyACM0]
set -euo pipefail
cd "$(dirname "$0")/.."
PIO=${PIO:-pio}
command -v "${PIO%% *}" >/dev/null || PIO="uvx --python 3.13 --from platformio pio"
$PIO run -e tdisplay-s3 > .pio-build.log 2>&1 || { tail -30 .pio-build.log; echo "build failed: nothing written"; exit 1; }
BIN=.pio/build/tdisplay-s3/firmware.bin
SIZE=$(stat -f%z "$BIN" 2>/dev/null || stat -c%s "$BIN")
[ "$SIZE" -le $((0x300000)) ] || { echo "firmware is larger than the 3 MB slot"; exit 1; }
PORT=${PORT:-}
[ "${1:-}" = "--port" ] && PORT=$2
if [ -z "$PORT" ]; then
  for p in /dev/cu.usbmodem* /dev/ttyACM* /dev/ttyUSB*; do [ -e "$p" ] && { PORT=$p; break; }; done
fi
[ -n "$PORT" ] || { echo "no ESP32 found on USB (use --port)"; exit 1; }
if [ -z "${ESPTOOL:-}" ]; then
  if command -v esptool >/dev/null; then ESPTOOL=esptool
  elif command -v esptool.py >/dev/null; then ESPTOOL=esptool.py
  elif command -v uvx >/dev/null; then ESPTOOL="uvx esptool"
  else echo "esptool not found: pip install esptool"; exit 1; fi
fi
export ESPTOOL
$ESPTOOL --port "$PORT" --baud 921600 write_flash 0x310000 "$BIN"
python3 tools/slot.py app1 --port "$PORT"
