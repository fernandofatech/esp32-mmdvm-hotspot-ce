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

??? question "The screen is upside down"
    `set flip 1` on the console, or *Rotate screen 180°* on the web dashboard.

??? question "I forgot the web password"
    Use the console: everything can be set there, without the web login. As a last resort,
    press button 1 three times during the boot screen and confirm with three more presses:
    this **clears all settings** (back to admin / pi-star, no Wi-Fi).

??? question "Back to the factory firmware"
    If you installed with `tools/flash-app1.sh`: `tools/slot.py app0`. If you erased the device:
    write your backup (`esptool write_flash 0 backup-16MB.bin`). Without a backup, see the
    [factory firmware archive](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).
