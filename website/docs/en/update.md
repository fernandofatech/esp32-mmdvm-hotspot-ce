# Updating

The hotspot updates itself from the [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
of this project: no computer and no file to download. It needs internet on its Wi-Fi.

## Channels: stable and beta {#channels-stable-and-beta}

| Channel | What you get | Version looks like |
|---|---|---|
| **Stable** (default) | Versions that were tested on the air by more people. Recommended for everyone. | `v2026.12.08.2` |
| **Beta** | Test versions with the newest changes, published before they become stable. Stable versions that are newer show up here too. | `v2026.12.09.1-beta` |

The channel only decides which version the hotspot offers as *the update*. You can always install
any listed version by hand, from either channel.

Change the channel on the knob (top row of the update page), on the web page (*Update channel*) or
on the console (`update channel beta`). A beta build starts on the beta channel by itself.

!!! tip "Found a problem in a beta?"
    Open an [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) with the
    version (for example *v2026.12.09.1-beta*) and what happened. Going back to the stable version
    takes one minute (see below).

## From the knob

Menu → **Firmware update**. The page shows:

- the version on the hotspot and the state (*Up to date*, *Update available: vX*, ...);
- **Channel: Stable / Beta**, the first row: push to change it;
- the versions GitHub has for this board, newest first, each with *stable* or *beta* and
  *installed*, *newest* or its date.

Turn to a version and push: the hint changes to *PUSH AGAIN TO INSTALL vX*. Push again. The hotspot
restarts, downloads the version right after starting (about a minute, *do not power off*) and
restarts again with it.

When an update is waiting, the menu item itself says *Firmware update: vX ready*.

## Go back to an earlier version (rollback) {#rollback}

Pick an older version in the same list (knob, web page or `update install <version>`). It is
installed exactly like an update. Settings stay.

!!! note "Versions before v2026.12.08.2"
    They do not have channels nor the version list. If you go back to one of them, its own update
    brings you to the newest **stable** version; for a beta or another version use the
    [online installer](web-installer.md) without erasing.

## From the web page

*Menu → System → Firmware*. The **ESP32 firmware** card shows the version, the **Update channel**
selector and the newest version of the channel (*Check now* asks GitHub again). *Install the update
and restart* installs it. **Choose a version (rollback)** lists every version with an *Install*
button. The page follows the progress and reloads when the hotspot is back.

*Other update options* keeps the older paths: upload a `.bin` file, install the original
PD2EMC & PD8JO firmware, or (ETH-Elite) the factory image.

## From the console

```text
update                    # state: this build, channel, newest of the channel
update check              # ask GitHub now
update list               # every version for this board, stable and beta
update channel stable     # or: update channel beta
update install            # the newest version of the channel
update install v2026.12.07.4   # exactly this version (newer or older)
```

## From the browser

The [online installer](web-installer.md) has a **Version** selector: newest stable (recommended),
newest beta, older versions and the development build. Do not erase if you want to keep your
settings.

## Which version do I have?

The version (for example *v2026.12.08.2*) shows in large type every time the hotspot starts, at the
bottom left of the knob menus, in *Menu → Credits*, in the footer of every web page, and with
`version` on the serial console. Quote it when you report a problem.

## What happens, and what is safe

- **It restarts first.** HTTPS needs internal memory that a hotspot running for hours no longer
  has in one piece (this was the *Download failed (HTTP -5)* error). So the hotspot saves the
  request, restarts and downloads right after starting, before the DMR network and the modem take
  that memory. Then it restarts into the new version.
- The firmware is written to the **other** application slot; the running one is untouched until
  the new one is complete and checked. A failed or interrupted download changes nothing: the
  hotspot starts normally with the version it had and shows why. Try again.
- A file built for another board is refused before anything is written (*Wrong firmware*).
- Settings (Wi-Fi, callsign, network, favourites) stay.
- Builds made from your own source say `dev` and see every release as newer.

!!! warning "Dual boot with the factory firmware"
    If you keep the seller's firmware in the first slot and run this one from the second
    ([Install → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), an update writes
    into the first slot and **replaces the factory firmware**. Keep your full backup
    (`read_flash 0 ALL`): with it you can always write the factory firmware back, or restore it
    from the [online installer](web-installer.md).

## Version numbers

`vYEAR.MONTH.DAY.N`: the date of the release and its number on that day. A beta adds `-beta`
(`-beta.2` for a second one). The same number without `-beta` is newer than the beta: the beta
became stable. Releases are made by pushing a tag; the CI builds both boards, publishes betas as
pre-releases and refreshes the installer's version list.

## Other ways

- **Browser installer:** install again and choose *not* to erase: settings stay.
- **Release files:** `esptool write_flash 0x10000 <board>-app.bin`.
