# Install

There are three ways to install. The first is the easiest; the third keeps the factory firmware
that came with a commercial hotspot.

## 1. From the browser (recommended)

The [online installer](web-installer.md) does this and also sets up callsign, network and Wi-Fi,
or puts back the original or the factory firmware. The quick buttons:

Use **Chrome or Edge** on a computer (Web Serial is not available in Firefox or Safari, nor on
phones). Connect the hotspot with a USB **data** cable and press the button for your board:

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Board | |
|---|---|
| Commercial TFT pocket hotspot (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

These buttons install the newest **stable** version. For the **beta** or an **older** version, use the [online installer](web-installer.md) and pick it under *Version*. See [Updating](update.md#channels-stable-and-beta).

1. Pick the serial port (on macOS `usbmodem…`, on Windows `COM…`).
2. Choose **Erase device** on a first install. This removes everything on the hotspot, including
   the factory firmware and its settings.
3. Wait about one minute. The hotspot restarts with this firmware.
4. Continue with the [first setup](setup.md).

!!! tip "The port does not show up"
    Use a cable that carries data (many charging cables do not). If it still does not appear,
    hold the **BOOT** button while plugging in the cable. Windows 10 may need the
    [CP210x/CH34x driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) on
    some boards; the T-Display-S3 uses the ESP32-S3 native USB and needs no driver.

## 2. From the command line

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

The `*-factory.bin` files are on the [releases page](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
They contain the bootloader, partition table and firmware: write them at address `0x0`.
To update and **keep your settings**, write only the application: `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. Keep the factory firmware (dual boot)

The commercial TFT hotspot has two 3 MB application slots. The seller's firmware lives in **app0**.
You can put this firmware in **app1** and switch between the two at any time:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Both firmwares read the same settings area (NVS), so Wi-Fi and callsign carry over.

!!! warning "Make a backup first"
    Before writing anything to a commercial device, save the whole flash once:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. With that file you can always go
    back to exactly what you bought.

## Updating

Once installed, the hotspot updates itself: knob menu → *Firmware update*, the web *Firmware* page
or `update install` on the console. See [Updating](update.md).
