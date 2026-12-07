# Updating

The hotspot updates itself from the [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
of this project: no computer and no file to download. It needs internet on its Wi-Fi.

## From the knob

Menu → **Firmware update**. The page shows the version on the hotspot and the latest release:

- *Up to date*: nothing to do.
- *Update available*: push once (*push again to install*), then push again. The download takes
  about a minute; the progress shows on the screen and the hotspot restarts with the new version.

When a release is waiting, the menu item itself says *Firmware update: vX ready*.

![Firmware update](../assets/screens/tft-update.png){ width="480" }

## From the web page

*Menu → System → Firmware*. The **ESP32 firmware** card shows *Community Edition* with its version
and the latest release (*Check now* asks again). **Install** downloads and writes it; the page
follows the progress.

![Firmware page](../assets/screens/web/firmware.png)

*Other update options* keeps the older paths: upload a `.bin` file, install the original
PD2EMC & PD8JO firmware, or (ETH-Elite) the factory image.

## From the console

```text
update            # state: current, latest, progress
update check      # ask GitHub now
update install    # download and install the latest release
```

## Which version do I have?

The version (for example *v2026.12.07.3*) shows in large type every time the hotspot starts, at the
bottom left of the knob menus, in *Menu → Credits*, in the footer of every web page, and with
`version` on the serial console. Quote it when you report a problem.

## What happens, and what is safe

- The firmware is written to the **other** application slot; the running one is untouched until
  the new one is complete and checked. A failed or interrupted download changes nothing: try again.
- A file built for another board is refused before anything is written (*Wrong firmware*).
- Settings (Wi-Fi, callsign, network, favourites) stay.
- Builds made from your own source say `dev` and see every release as newer.

!!! warning "Dual boot with the factory firmware"
    If you keep the seller's firmware in the first slot and run this one from the second
    ([Install → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), an update writes
    into the first slot and **replaces the factory firmware**. Keep your full backup
    (`read_flash 0 ALL`): with it you can always write the factory firmware back, or restore it
    from the [online installer](web-installer.md).

## Other ways

- **Browser installer:** press the install button again and choose *not* to erase: settings stay.
- **Release files:** `esptool write_flash 0x10000 <board>-app.bin`.
