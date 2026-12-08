# Troubleshooting

??? question "The radio hears nothing from the network"
    - `diag`: is *Network* OK? If not, see the login line and [login problems](networks.md#login-problems).
    - Frequency and color code on the radio exactly as on the hotspot, **time slot 2**.
    - Is a talkgroup linked? BrandMeister only sends what you subscribed to: `tg 91` to test.
    - `txtest`: your radio should show your callsign and TG 9. If not, it is the RF side
      (frequency, color code, or the radio's RX list).

??? question "The network does not hear me"
    - The log should show `RF→Net` when you key up. Nothing there: the hotspot does not decode
      your radio. Check frequency, color code, slot 2, and try another frequency.
    - `RS FAILED` in the log: the signal is weak or off frequency. Move closer, or adjust the
      modem's RX offset (*Modem Settings*).

??? question "Audio is choppy or robotic"
    - `diag` → *Audio underruns* and *Latency*. Underruns with high latency or a weak Wi-Fi
      signal: move closer to the access point or use the `performance` power profile.
    - Underruns with a good connection: please open an issue with `stats`.

??? question "Choppy audio from my radio, or a high BER"
    The modem is probably a little off frequency. Calibrate it: knob menu, *Calibrate*
    ([how](screens.md#calibrate)). Key up, turn the knob until the BER is lowest, push to save.
    Without the screen: `calib` shows the BER of the last call, and `set rxoffset <Hz>` /
    `set txoffset <Hz>` change the offsets at once; key up again and compare.

??? question "Login refused"
    See [login problems](networks.md#login-problems). The most common: BrandMeister or TGIF with
    the account password instead of the **hotspot** password, and two hotspots on the same ID
    without different ESSIDs.

??? question "It keeps opening MMDVM-Setup"
    None of the saved Wi-Fi networks answered. `wifi scan` shows what is in reach; `wifi list`
    what is saved. Phones' hotspots: turn on *Maximise compatibility* (iPhone), 2.4 GHz only.

??? question "The screen is dark after an update"
    The firmware for OLED boards was installed on a TFT board. Install the `tdisplay-s3` build
    from the [install page](install.md).

??? question "The screen went black while the hotspot kept working"
    Fixed in v2026.12.07.3: the hotspot now refreshes the panel every few seconds and after every
    call, and the first turn of the knob after a minute untouched restarts the panel. On an older
    version, [update](update.md).

    If it still happens: turn the knob once and wait a second. If the screen stays black, please
    [open an issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) with
    the version (footer of the web page, or `version` on the console) and what the hotspot was
    doing at the time.

??? question "The screen is upside down"
    `set flip 1` on the console, or *Rotate screen 180°* on the web dashboard.

??? question "I forgot the web password"
    Use the console: everything can be set there, without the web login. As a last resort,
    push the knob three times during the boot screen and confirm with three more presses:
    this **clears all settings** (back to admin / pi-star, no Wi-Fi).

??? question "Back to the factory firmware"
    If you installed with `tools/flash-app1.sh`: `tools/slot.py app0`. If you erased the device:
    write your backup (`esptool write_flash 0 backup-16MB.bin`). Without a backup, see the
    [factory firmware archive](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).

When you report a problem, quote the version: it is at the bottom of the menus, in
*Menu → Credits*, in the footer of the web page and in the answer to `version` on the console.
Add the output of `diag` too.
Or simply attach the [support file](diagnostics.md): it holds all of that, with every password removed.
