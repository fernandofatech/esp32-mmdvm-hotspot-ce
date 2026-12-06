# Build from source

## With PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

The results are in `.pio/build/<env>/`: `firmware.bin` (application, for updates at `0x10000`)
and `firmware.factory.bin` (complete image, at `0x0`).

Write to the device: `pio run -e tdisplay-s3 -t upload` (replaces app0), or
`tools/flash-app1.sh` to keep the factory firmware (see [Install](install.md#3-keep-the-factory-firmware-dual-boot)).

## In the browser (GitHub Codespaces)

Open the repository on GitHub → **Code → Codespaces → Create codespace**, then
`pip install platformio && pio run -e tdisplay-s3`. Download
`.pio/build/tdisplay-s3/firmware.factory.bin` and write it with the
[ESP Web Tools](https://web.esphome.io) page or `esptool`.

## Your own defaults

Every default (callsign, Wi-Fi, frequencies, network, favourites) is a `#define` in
`include/config.h` guarded by `#ifndef`, so you can set them without editing the file:

```ini
; platformio_override.ini (not committed)
[env:tdisplay-s3]
build_flags =
    ${env.build_flags}
    -DBOARD_TDISPLAY_S3
    -DDMR_CALLSIGN=\"N0CALL\"
    -DDMR_ID=1234567
    -DDMR_FAVORITES=\"91=World-wide;3100=USA\"
```

Handy switches in `include/config.h`: `DMR_TX_FLOW_CONTROL` (modem-paced audio, default on),
`HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Tests

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions builds both boards, runs the tests and publishes this site with the firmware on
every change. Tags `v*` become releases.

## Layout

| Path | What |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup, settings (NVS), main loop |
| `src/mmdvm/` | Modem, DMR (network, RF, talkgroups), POCSAG and other modes |
| `src/system/` | Wi-Fi, console, power, logger, web server, OTA |
| `src/display/` | TFT and OLED screens |
| `src/web/` | Web pages and API handlers |
| `src/boards/` | Board profiles (pins, display) |
| `tools/` | Console, screenshots, flashing, boot slots |
| `test/` | Host tests |
| `website/` | This site (MkDocs) |
