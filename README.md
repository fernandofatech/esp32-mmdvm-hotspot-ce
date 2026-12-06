# ESP32 MMDVM Hotspot: Community Edition

A community edition of the **[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot)**
by **PD2EMC & PD8JO**: a DMR hotspot on an ESP32 with an MMDVM_HS hat (ADF7021).

> **Not the official version.** This edition is maintained by the community, mainly for the
> commercial pocket hotspot with a 1.9" TFT (LilyGO T-Display-S3 inside). It is based on, and keeps
> following, the original project. All credit for the original software goes to PD2EMC & PD8JO.
> Please report problems with this edition **here**, not to the original authors.
> Main contributor: PU2TQF.

**[Website and docs](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/)** ·
**[Online installer](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/web-installer/)** (install, configure, or restore the original or factory firmware from the browser) ·
**[Video tutorial](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/#video-tutorial)** · **[Videos: what's new](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/videos/)** ·
**[FAQ](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/help/)** ·
**[Questions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a)**

Docs in English, Español, Português, Italiano, Français and 日本語.

## What this edition adds

| Area | What you get |
|---|---|
| Networks | BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX: host list, port and public password per network, RPTO options, fallback master |
| Talkgroups | Link and drop talkgroups **from the hotspot** (web, TFT screen, serial console), favourites, BrandMeister catalogue by country, "one talkgroup at a time" |
| Audio | Network audio paced by the modem's own queue (no more choppy, robotic speech) and one network stream at a time |
| Diagnostics | Ping time to the master, refusal reasons per login stage, audio underruns, `diag` and `stats` on the serial console |
| Setup | Serial console (`help`): Wi-Fi, callsign, frequencies, network, without the web interface |
| Battery | Power profiles: the CPU slows down and Wi-Fi sleeps when idle |
| Size | SQLite user database only on boards with an SD card (390 KB less flash on the TFT board) |
| Tools | Keep the seller's factory firmware: flash this one to the second slot and switch at any time |

## Quick start (commercial TFT hotspot)

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool        # or: uv tool install platformio
tools/flash-app1.sh                   # builds and writes to app1; the factory firmware stays in app0
```

Back to the factory firmware at any time: `tools/slot.py app0`.

Then open the serial console (115200 baud, any terminal) and type `help`:

```
wifi add "My WiFi" mypassword
set callsign N0CALL
set id 1234567
set server 7242.master.brandmeister.network
set password <your BrandMeister hotspot password>
reboot
```

Full documentation, the web installer and translations are coming to the project site.

## Contributing

Issues and pull requests are welcome: bugs, new networks, translations, other boards. Fixes that
also apply to the original project are sent upstream first.

## License

Same license as the original: [Amateur Radio Non-Commercial License](LICENSE). Free for licensed
radio amateurs, **no commercial use** without the written consent of PD2EMC and PD8JO. Third-party
components: [THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The original project's README, including the authors' note on commercial use, is kept in
[README.upstream.md](README.upstream.md).
