---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

A DMR hotspot that fits in a pocket: an ESP32 with an MMDVM_HS hat (ADF7021), Wi-Fi, a battery and a
1.9" screen. This **community edition** builds on the
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) by **PD2EMC & PD8JO** and adds
support for every Homebrew DMR network, talkgroup control from the hotspot itself, better network
audio and much deeper diagnostics.

!!! note "In memory of PU4BLA"
    This edition is dedicated to Gustavo, PU4BLA (Silent Key, 2024), whose YouTube videos taught a generation of Brazilian hams to build MMDVM hotspots and use DMR. [Read the tribute](in-memory.md).

!!! info "Not the official version"
    This edition is maintained by the community (main contributor: PU2TQF). All credit for the
    original software goes to PD2EMC & PD8JO. Report problems with this edition in
    [our issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), not to the original authors.

!!! tip "New in v2026.12.07.3, the first official release, requested by users"
    Every BrandMeister talkgroup on the screen, type a talkgroup with the knob, and private call mode (not tested on air yet): see [Talkgroups](talkgroups.md). Your own boot screen from the web page: see [Screens](screens.md#custom-boot-screen).

[Online installer](web-installer.md){ .md-button .md-button--primary }
[Install](install.md){ .md-button }
[First setup](setup.md){ .md-button }


## Video tutorial

<video controls preload="none" poster="assets/video/tutorial-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="assets/video/tutorial-en.mp4"></video>

Narrated in English, with captions. Also in Spanish, Portuguese, Italian, French and Japanese.

The new features, and one short video per feature: [Videos](videos.md).

## What you get

<div class="grid cards" markdown>

-   :material-access-point-network: **Every Homebrew network**

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX and XLX, with the right port,
    password and options for each one, and a fallback master.

-   :material-swap-horizontal: **Talkgroups without the radio**

    Link and drop talkgroups from the hotspot: favourites and the whole BrandMeister list on the
    screen, type a talkgroup with the knob, private call mode, the list by country on the web page,
    and "one talkgroup at a time".

-   :material-waveform: **Clean network audio**

    Voice frames go to the radio at the modem's own pace, and only one network stream at a time:
    no more choppy, robotic speech.

-   :material-stethoscope: **Diagnostics**

    Ping time to the master, the reason for every refused login, audio underruns, Wi-Fi quality,
    memory: on the serial console with `diag` and `stats`.

-   :material-console: **Serial console**

    Set up Wi-Fi, callsign, frequencies and network over USB, without the web interface.

-   :material-battery-charging: **Battery friendly**

    The CPU slows down and Wi-Fi sleeps while nothing happens.

-   :material-knob: **Everything from the knob**

    Talkgroups, link the station you hear, Wi-Fi networks, Today, Radio setup, QR code of the web page, brightness and more.

-   :material-image-edit: **Your own boot screen**

    Your callsign or a picture when the hotspot starts, set from the web page (requested by users).

-   :material-cloud-download: **Online update**

    The hotspot installs the latest release by itself, from the knob or the web page, and keeps your settings.

-   :material-translate: **Six languages**

    Web interface and docs in English, Spanish, Portuguese, Italian, French and Japanese.

</div>

## Supported hardware

| Board | Display | Build |
|---|---|---|
| Commercial pocket hotspot (LilyGO **T-Display-S3** inside, MMDVM_HS_Hat, battery) | 1.9" ST7789 TFT 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | 0.96" SSD1306 OLED | `eth-elite` |

## License

Free for licensed radio amateurs, for non-commercial use. **No commercial use** (selling devices
with this firmware, charging for installation or support) without the written consent of PD2EMC
and PD8JO. See [Credits and license](credits.md).
