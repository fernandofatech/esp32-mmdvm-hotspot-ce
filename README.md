<div align="center">

<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/"><img src="website/docs/assets/logo.png" width="150" alt="ESP32 MMDVM Hotspot logo"></a>

# ESP32 MMDVM Hotspot · Community Edition

**A pocket DMR, YSF, D-Star, P25 and NXDN hotspot that does everything from one knob.**<br>
Every Homebrew network · BM LIVE · talkgroups from the hotspot · profiles · online updates · web interface in eight languages

<p>
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases/latest"><img alt="Latest release" src="https://img.shields.io/github/v/release/fernandofatech/esp32-mmdvm-hotspot-ce?label=release&color=2ea44f&style=flat-square"></a>
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/actions/workflows/build.yml"><img alt="Build" src="https://img.shields.io/github/actions/workflow/status/fernandofatech/esp32-mmdvm-hotspot-ce/build.yml?branch=main&label=build&style=flat-square"></a>
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/"><img alt="docs: 6 languages" src="https://img.shields.io/badge/docs-6%20languages-2ea44f?style=flat-square&logo=materialformkdocs&logoColor=white"></a>
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases"><img alt="Downloads" src="https://img.shields.io/github/downloads/fernandofatech/esp32-mmdvm-hotspot-ce/total?color=blue&style=flat-square"></a>
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/commits/main"><img alt="Last commit" src="https://img.shields.io/github/last-commit/fernandofatech/esp32-mmdvm-hotspot-ce/main?style=flat-square"></a>
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/stargazers"><img alt="Stars" src="https://img.shields.io/github/stars/fernandofatech/esp32-mmdvm-hotspot-ce?style=flat-square&color=yellow"></a>
</p>
<p>
<img alt="ESP32-S3: LilyGO T-Display-S3" src="https://img.shields.io/badge/ESP32--S3-LilyGO%20T--Display--S3-E7352C?style=flat-square&logo=espressif&logoColor=white">
<img alt="modem: MMDVM_HS · ADF7021" src="https://img.shields.io/badge/modem-MMDVM__HS%20·%20ADF7021-555555?style=flat-square">
<a href="https://platformio.org/"><img alt="PlatformIO: Arduino" src="https://img.shields.io/badge/PlatformIO-Arduino-F5822A?style=flat-square&logo=platformio&logoColor=white"></a>
<a href="LICENSE"><img alt="license: amateur radio · non-commercial" src="https://img.shields.io/badge/license-amateur%20radio%20·%20non--commercial-blue?style=flat-square"></a>
</p>
<p>
<img alt="BrandMeister: ✓" src="https://img.shields.io/badge/BrandMeister-✓-1f6feb?style=flat-square">
<img alt="TGIF: ✓" src="https://img.shields.io/badge/TGIF-✓-1f6feb?style=flat-square">
<img alt="FreeDMR: ✓" src="https://img.shields.io/badge/FreeDMR-✓-1f6feb?style=flat-square">
<img alt="ADN Systems: ✓" src="https://img.shields.io/badge/ADN%20Systems-✓-1f6feb?style=flat-square">
<img alt="DMR+: ✓" src="https://img.shields.io/badge/DMR%2B-✓-1f6feb?style=flat-square">
<img alt="SystemX: ✓" src="https://img.shields.io/badge/SystemX-✓-1f6feb?style=flat-square">
<img alt="XLX: ✓" src="https://img.shields.io/badge/XLX-✓-1f6feb?style=flat-square">
</p>
<p>
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/">🇬🇧 English</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/es/">🇪🇸 Español</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/pt/">🇧🇷 Português</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/it/">🇮🇹 Italiano</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/fr/">🇫🇷 Français</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/ja/">🇯🇵 日本語</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/nl/">🇳🇱 Nederlands</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/zh/">🇨🇳 简体中文</a>
</p>

<h3>
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/web-installer/">⚡ Install from the browser</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/videos/">▶️ Videos</a> ·
<a href="https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/">📖 Docs</a> ·
<a href="https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases/latest">📦 Download</a>
</h3>

<img src="website/docs/assets/screens/tft-call.png" width="32%" alt="Call on the TFT screen">
<img src="website/docs/assets/screens/tft-menu.png" width="32%" alt="Knob menu">
<img src="website/docs/assets/screens/tft-today.png" width="32%" alt="Today page">

</div>

A DMR, YSF, D-Star, P25 and NXDN hotspot that fits in a pocket: an ESP32-S3 with an MMDVM_HS hat
(ADF7021), Wi-Fi, a battery and a 1.9" screen driven by a single knob. This **community edition**
builds on the **[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot)** by
**PD2EMC & PD8JO** and adds every Homebrew DMR network, YSF, D-Star, P25 and NXDN reflectors (one
mode at a time), talkgroup control from the hotspot itself, BrandMeister live and static talkgroups,
profiles, online updates, clean network audio, deep diagnostics and a web interface in eight languages.

> **Not the official version.** This edition is maintained by the community, mainly for the
> commercial pocket hotspot with a 1.9" TFT (LilyGO T-Display-S3 inside). It is based on, and keeps
> following, the original project. All credit for the original software goes to PD2EMC & PD8JO.
> Please report problems with this edition **here**, not to the original authors.
> Main contributor: PU2TQF.

**[FAQ](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/help/)** · **[Changelog](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/changelog/)** ·
**[Questions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a)** ·
**[Report a bug](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose)** ·
**[Contributing](CONTRIBUTING.md)**

> **New in v2026.12.07.4, at the request of users:** YSF (System Fusion), D-Star, P25 and NXDN
> next to DMR, one mode at a time, switched with no restart (see [Networks](#networks)); the *BM LIVE*
> page with the BrandMeister talkgroups active right now; BrandMeister and TGIF Manager for static
> talkgroups; configuration profiles; calibration by BER on the knob; remote commands from your radio;
> network jitter test; support file; the Live Caller page; APRS-IS position. Not tested on air yet:
> calls from a YSF, D-Star, P25 or NXDN radio, the D-Star UR commands, BER calibration, the remote
> commands and the BM / TGIF Manager; reports are welcome in the
> [issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
> Earlier: every BrandMeister talkgroup on the screen, private call mode and your own boot screen
> (v2026.12.07.3), see [Talkgroups](#talkgroups).

## In memory of PU4BLA

<table><tr><td align="center">

**PU4BLA** · Gustavo · Silent Key, 2024

</td></tr><tr><td>

This edition is dedicated to **Gustavo, PU4BLA** (first licensed in 1974 as PY1WBY and PX1-1998). From 2021 on, his
YouTube channel **[PU4BLA - MMDVM - HOTSPOT - DMR - HAM RADIO](https://www.youtube.com/@pu4bla-mmdvm-hotspot-dmr-h949)** taught a generation of
Brazilian hams, step by step and with patience, how to build, flash and set up an MMDVM hotspot and
use DMR: more than 600,000 views. Three years ago his videos are what got PU2TQF on DMR, building a
first hotspot and getting a license. Without him this project would not exist.

On the hotspot, the tribute is at the end of the knob menu, under **Credits**.
**[Read the tribute](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/in-memory/)**. 73, friend.

</td></tr></table>

## Contents

- [In memory of PU4BLA](#in-memory-of-pu4bla)

- [Videos](#videos)
- [Features](#features)
- [Supported hardware](#supported-hardware)
- [Build your own](#build-your-own)
- [Install](#install)
- [First setup](#first-setup)
- [Using the knob](#using-the-knob)
- [Web interface](#web-interface)
- [Networks](#networks)
- [Talkgroups](#talkgroups)
- [Updating](#updating)
- [Battery and power](#battery-and-power)
- [Serial console](#serial-console)
- [Diagnostics and troubleshooting](#diagnostics-and-troubleshooting)
- [Building from source](#building-from-source)
- [Project layout](#project-layout)
- [Contributing](#contributing)
- [Credits and license](#credits-and-license)

## Videos

[![What's new: watch the video](website/docs/assets/video/novidades-poster-en.jpg)](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/videos/)

Narrated by PU2TQF, with captions, in six languages: every new feature of the knob menu, the online
update, the web interface languages, the battery and Wi-Fi setup in the installer. Each page also
has eight short clips, one per feature.

| English | Español | Português | Italiano | Français | 日本語 |
|---|---|---|---|---|---|
| [Watch](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/videos/) | [Ver](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/es/videos/) | [Assistir](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/pt/videos/) | [Guarda](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/it/videos/) | [Regarder](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/fr/videos/) | [見る](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/ja/videos/) |

The complete tutorial (install, setup, networks, talkgroups, screens and diagnostics) is on the
same page.

## Features

| Area | What you get |
|---|---|
| Networks | BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX and XLX: master list, port and public password per network, RPTO options, fallback master |
| Voice modes | DMR, YSF (System Fusion), D-Star (DCS, XLX, XRF), P25 (phase 1) and NXDN, one at a time, switched from the knob, the web page or the console with no restart; reflector lists with favourites (requested by users; calls from a YSF, D-Star, P25 or NXDN radio not tested on air yet) |
| BM LIVE | The BrandMeister talkgroups active right now, live calls first, on the screen, the dashboard and the console; push to link (requested by users) |
| BM / TGIF Manager | See, add and remove the hotspot's static talkgroups on BrandMeister and TGIF and drop the dynamic ones, with your own API key, from the web page, the knob or the console (requested by users; not tested on air yet) |
| Profiles | Up to 5 named profiles (network, server, password, ESSID, frequencies, colour code, RF power, favourites, linked talkgroup), loaded from the knob, the web page or the console without a restart (requested by users) |
| Calibration | *Calibrate* on the knob tunes the modem frequency offset by the BER of your radio, live, with a history per step; RF settings applied without a reboot (requested by users; BER calibration not tested on air yet) |
| Remote commands | Private calls from your own radio restart the hotspot, load the next profile, reconnect, send the IP address in CW or toggle one talkgroup at a time (requested by users, off by default; not tested on air yet) |
| Live Caller | `/live`: the current call in full screen and the last 10 stations heard, for a tablet or a phone (requested by users) |
| APRS-IS | Your position on the APRS map over the internet, never on RF (requested by users, off by default) |
| Talkgroups | Link and drop talkgroups **from the hotspot** (knob, web, serial console). Link the talkgroup of the station you are hearing with two pushes. On the screen: favourites, the whole BrandMeister list by region (1,851 talkgroups, downloaded by the hotspot), type a talkgroup with the knob, and private call mode to one station by callsign or DMR ID (requested by users; private call not tested on air yet). On the web page: the BrandMeister catalogue by country, "one talkgroup at a time" |
| Knob menu | Everything from the single knob: voice mode and reflectors, talkgroups, BM LIVE, profiles, calibrate, disconnect, Wi-Fi networks, QR code of the web page, Today, Radio setup, brightness, screen off and timeout, battery saver, rotate, language, CW ID, firmware update, credits, restart |
| Boot screen | Your own picture or callsign on the boot screen, with a live preview, from the web page (*Settings → Hardware Settings*); the version and the credits stay at the bottom (requested by users) |
| Version | Shown in large type at boot, at the bottom of the menus, in *Menu → Credits*, in the footer of the web page and with `version` on the console: quote it in bug reports |
| Online update | The hotspot downloads the latest release from GitHub, checks it is for its board, writes it to the other slot and restarts: no computer, settings kept |
| Wi-Fi | Up to 6 saved networks tried in order, switch from the knob with automatic fall back, search for a new network and type its password with the knob (requested by users), a setup network when none answers, Improv Wi-Fi in the online installer |
| Screen language | The screen in English, Spanish, Portuguese, Italian, French, Japanese, Dutch or Simplified Chinese, picked in the knob menu (requested by users) |
| Web interface | English, Spanish, Portuguese, Italian, French, Japanese, Dutch and Simplified Chinese, following the browser or picked at the top |
| Today | Calls, calls from your radio, airtime, the longest call and the busiest talkgroups since midnight |
| Battery | Time left estimate, warnings at 15 % and 5 %, battery saver that dims the screen when unplugged, power profiles, brightness saved |
| Audio | Network audio paced by the modem's own queue (no more choppy, robotic speech) and one network stream at a time |
| Diagnostics | Ping time to the master, the refusal reason for every login stage, audio underruns, Wi-Fi quality, memory: `diag` and `stats`. Network jitter test with a plain verdict, and a support file with every password, key and token removed (requested by users) |
| Setup | Serial console over USB (`help`): Wi-Fi, callsign, frequencies, network, without the web interface |
| Dual boot | Keep the seller's factory firmware in one slot and this one in the other, and switch at any time |
| Size | SQLite user database only on boards with an SD card (390 KB less flash on the TFT board) |
| Quality | Host unit tests for the DMR code and the update logic, both boards built on every push, translations checked in CI |

## Supported hardware

| Board | Display | Build environment | Release files |
|---|---|---|---|
| Commercial pocket hotspot (LilyGO **T-Display-S3** inside, MMDVM_HS_Hat simplex, battery, knob) | 1.9" ST7789 TFT 320×170 | `tdisplay-s3` | `tdisplay-s3-app.bin`, `tdisplay-s3-factory.bin` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | 0.96" SSD1306 OLED | `eth-elite` | `eth-elite-app.bin`, `eth-elite-factory.bin` |
| [CE Pocket](hardware/ce-pocket/) (open board made by this community, **prototype**) | 1.9" ST7789 TFT 320×170 | `tdisplay-s3` | `tdisplay-s3-app.bin`, `tdisplay-s3-factory.bin` |

Pin maps and board notes: [HARDWARE.md](HARDWARE.md).

## Build your own

> Added at the request of users who wanted to build the hotspot themselves.

The hotspot is two boards on a serial line: a **LilyGO T-Display-S3** (ESP32-S3 with the 1.9" screen) that runs
this firmware, and an **MMDVM_HS simplex modem** (the Pi-Star hotspot modem) that does the radio part. Add a
rotary encoder and a battery if you like, and wire them with nine wires.

![How the hotspot works](website/docs/assets/diagrams/architecture.svg)

![Wiring](website/docs/assets/diagrams/wiring.svg)

Shopping list with example links, step-by-step assembly and tests: the
[Build your own](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/hardware/) page of the documentation.

## Install

### From the browser (recommended)

Open the **[online installer](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/web-installer/)**
in Chrome or Edge on a computer, plug the hotspot in over USB and click *Install*. Right after
flashing, the installer asks for your Wi-Fi (Improv) and the hotspot joins it at once. The same
page installs the original PD2EMC & PD8JO firmware or restores the factory image.

### Keep the factory firmware (dual boot)

The commercial hotspot has two firmware slots. Write this edition to the second slot and keep the
seller's firmware in the first:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool        # or: uv tool install platformio
tools/flash-app1.sh                   # builds and writes to app1; the factory firmware stays in app0
tools/slot.py app0                    # back to the factory firmware at any time
tools/slot.py app1                    # and back to this edition
```

Details: [Install](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/install/).

## First setup

The hotspot needs a Wi-Fi network, your callsign and DMR ID, a frequency and a DMR network with its
password. Three ways to give it that:

- **Online installer:** Wi-Fi right after flashing, then the web page for the rest.
- **Phone:** with no known Wi-Fi in reach the hotspot opens `MMDVM-Setup` (password `mmdvm1234`).
  Join it and the setup page opens (`http://192.168.4.1`). Log in with `admin` / `pi-star` and
  change that password at once.
- **USB serial console** (115200 baud, any terminal, or `tools/console.py`):

```text
wifi add "Home WiFi" homepassword
wifi add "My Phone" phonepassword
set callsign N0CALL
set id 1234567
set essid 1
set rx 433050000
set tx 433050000
set cc 1
set server 2001.master.brandmeister.network
set password your-hotspot-password
reboot
```

On your radio: the same frequency (simplex), the same color code, **time slot 2**, a talkgroup
contact (for example TG 91) and, if you like, a private-call contact 4000 to drop talkgroups.
Use a hotspot frequency allowed in your country, away from repeater inputs and satellites.
Step by step: [First setup](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/setup/).

## Using the knob

**Turn** to change screens, **push** for the menu, **hold** to go back.

| Push during a call: Link TG | Menu | Wi-Fi networks |
|---|---|---|
| ![Link TG of the station heard](website/docs/assets/screens/tft-menu-heard.png) | ![Menu](website/docs/assets/screens/tft-menu.png) | ![Wi-Fi networks](website/docs/assets/screens/tft-wifi.png) |
| **Today** | **Radio setup** | **Firmware update** |
| ![Today](website/docs/assets/screens/tft-today.png) | ![Radio setup](website/docs/assets/screens/tft-radio.png) | ![Firmware update](website/docs/assets/screens/tft-update.png) |
| **Network** | **Talkgroups** | **Web page QR code** |
| ![Network](website/docs/assets/screens/tft-network.png) | ![Talkgroups](website/docs/assets/screens/tft-tg-list.png) | ![QR code](website/docs/assets/screens/tft-qr.png) |
| **Recent calls** | **System** | **Idle** |
| ![Recent calls](website/docs/assets/screens/tft-recent.png) | ![System](website/docs/assets/screens/tft-system.png) | ![Idle](website/docs/assets/screens/tft-idle.png) |
| **Talkgroups menu** | **All BrandMeister talkgroups** | **Type a talkgroup** |
| ![Talkgroups menu](website/docs/assets/screens/tft-tg-menu.png) | ![BrandMeister regions](website/docs/assets/screens/tft-tg-bm-regions.png) | ![Type a talkgroup](website/docs/assets/screens/tft-tg-type.png) |
| **Private call** | **Credits** | **Your own boot screen** |
| ![Private call](website/docs/assets/screens/tft-tg-private.png) | ![Credits](website/docs/assets/screens/tft-credits.png) | ![Custom boot screen](website/docs/assets/screens/tft-bootlogo.png) |

Menu items: Mode, the reflectors of the active mode (YSF, D-Star, P25 or NXDN), Link TG (while a station is heard), Talkgroups, Cancel private call (while private call
mode is on), Disconnect TG (4000), Wi-Fi networks, Web page (QR code), Today, Radio setup,
Profiles, Calibrate, Brightness, Screen off, Screen timeout, Battery saver, Rotate screen, Language, Send CW ID, Firmware
update, Credits, Restart, Back. Every screen explained:
[Screens](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/screens/).

### Join a new Wi-Fi network from the knob

Added in v2026.12.07.1 at the request of users: no phone or computer needed. In *Wi-Fi networks*,
push *Search for networks...*, pick a network, type the password (turn to move between keys, push
to type, `OK` to connect). When it connects the network is saved in a free slot; a wrong password
brings the keyboard back with what you typed. **Hold** goes back one step.

| Networks in reach | Password keyboard | Wrong password |
|---|---|---|
| ![Networks in reach](website/docs/assets/screens/tft-wifi-scan.png) | ![Password keyboard](website/docs/assets/screens/tft-wifi-keyboard.png) | ![Wrong password](website/docs/assets/screens/tft-wifi-wrong.png) |

## Web interface

Open `http://esp32-mmdvm.local`, the IP address shown on the screen, or scan the QR code from the
menu.

| Dashboard | DMR mode and talkgroups |
|---|---|
| ![Dashboard](website/docs/assets/screens/web/dashboard.png) | ![DMR page](website/docs/assets/screens/web/dmr.png) |
| **System status** | **Firmware and online update** |
| ![System status](website/docs/assets/screens/web/status.png) | ![Firmware page](website/docs/assets/screens/web/firmware.png) |
| **Hotspot configuration** | **The firmware page in Japanese** |
| ![Hotspot configuration](website/docs/assets/screens/web/hotspot.png) | ![Firmware page in Japanese](website/docs/assets/screens/web/firmware-ja.png) |

The interface follows the browser language; the selector at the top (EN, ES, PT, IT, FR, JA, NL, ZH)
changes it and remembers the choice. The dashboard mirrors the TFT screen live and has the same
controls as the knob.

## Networks

| Network | Port | Password | Options (RPTO) |
|---|---|---|---|
| BrandMeister | 62031 | Personal, from SelfCare → Hotspot Security | Not used: static talkgroups in SelfCare |
| TGIF | 62031 | Personal, from tgif.network → User Security | Not used |
| FreeDMR | 62031 | Public, filled in for you | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` |
| ADN Systems | 62031 | Public | Same syntax as FreeDMR |
| DMR+ (IPSC2) | 55555 | Public | `StartRef=4013;RelinkTime=15;TS1_1=262;…` |
| SystemX (FreeSTAR) | 62031 | Public | `TS2=23426,2350;PASS=…` |
| XLX reflectors | 62030 | Public | Not used |

Pick a master from the list on the web page and the port and public password are filled in. A
*fallback server* of the same network takes over when the first one stops answering. Details:
[Networks](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/networks/). On the air this edition
has been tested with BrandMeister so far; reports from the other networks are welcome.

**Other voice modes** (requested by users): YSF (System Fusion), D-Star (DCS, XLX and XRF reflectors),
P25 and NXDN. One mode is active at a time; switch it from the knob (*Menu → Mode*), the dashboard or
the console (`mode ysf`) with no restart, then pick a reflector or talkgroup from the lists. REF
(DPlus) D-Star reflectors are not supported. The network side was tested; calls from a YSF, D-Star,
P25 or NXDN radio have not been tested on the air yet. Details:
[Networks](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/networks/#ysf-system-fusion).

**Profiles** (requested by users): up to 5 named sets of network and radio settings for home, the
club or a trip, loaded from the knob, the DMR web page or `profile load <n>` without a restart.

## Talkgroups

- **From the hotspot** (requested by users): push during a call to link the talkgroup you hear.
  *Talkgroups* opens a chooser: *Favourites*, *All BrandMeister talkgroups* (the official list of
  1,851 talkgroups, grouped by region, your country first; the hotspot downloads it and keeps a
  copy), *Type a talkgroup* (digit keyboard, the name shows while you type) and *Private call*.
  *Disconnect TG* sends the 4000 call for you.
- **Private call mode** (requested by users, not tested on air yet): type a callsign or DMR ID, the
  hotspot looks it up on radioid.net, and what you say on the radio goes to that station as a
  private call. **PRIV** shows on the screen; it ends with *Cancel private call* in the menu or
  after 10 minutes without a call. Console: `private <call>`, `private off`.
- **From the web page:** link any number, browse the BrandMeister catalogue by country, keep
  favourites, and turn on *one talkgroup at a time* (the hotspot drops the old one before linking
  the new one).
- **From the console:** `tg 91`, `unlink`, `fav add 3100 USA`, `private PU2XYZ`, `private off`.
- **BM LIVE** (requested by users): a screen page and a dashboard card with the BrandMeister
  talkgroups active right now, live calls first; push a row to link it. Console: `hose`.
- **BrandMeister and TGIF Manager** (requested by users, not tested on air yet): see, add and remove
  static talkgroups and drop the dynamic ones from the DMR page, the knob or `bm static|add|del|drop`,
  with your own API key, which stays on the hotspot.
- **Remote commands from your radio** (requested by users, off by default, not tested on air yet):
  a private call from your own DMR ID to 999001 to 999005 restarts, loads the next profile,
  reconnects, sends the IP address in CW or toggles one talkgroup at a time.

Details: [Talkgroups](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/talkgroups/).

## Updating

Menu → **Firmware update**, *System → Firmware* on the web page, or `update install` on the console.
The hotspot checks the latest release here on GitHub; push twice to install. It downloads to the
other firmware slot, checks the image is for its board and restarts on the new version. Settings
stay, and if anything fails the running firmware is untouched. Details:
[Updating](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/update/).

## Battery and power

- Battery charge on the status bar; after about 10 minutes on battery the *System* page shows an
  estimate of the time left.
- Warnings on the screen at 15 % and 5 %.
- **Battery saver** (knob menu, on by default): *high* brightness becomes *medium* while unplugged.
- Power profiles: `performance`, `balanced` (default) and `saver`, where Wi-Fi sleeps while idle.
- Brightness, screen timeout and rotation are saved.

Details: [Power](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/power/).

## Serial console

Any terminal at 115200 baud, or `tools/console.py <command>` from this repository. Nothing secret is
ever printed back.

| Command | What it does |
|---|---|
| `help` | List of commands |
| `version` | The firmware version (quote it in bug reports) |
| `status`, `diag`, `stats` | Status as JSON, readable health check, network and audio counters |
| `wifi list`, `wifi use <slot>`, `wifi scan`, `wifi add <ssid> [password]`, `wifi del <slot>` | Wi-Fi networks |
| `get <key>`, `set <key> <value>` | Read or change a setting (saved at once) |
| `tg <number>`, `unlink`, `fav ...` | Talkgroups |
| `private <call>`, `private <id>`, `private off` | Private call mode |
| `mode [dmr\|ysf\|dstar\|p25\|nxdn]` | Show or switch the active voice mode |
| `ysf ...`, `dstar ...`, `p25 ...`, `nxdn ...` | Reflectors of each mode: link, unlink, find, favourites |
| `hose [all\|country]` | BrandMeister talkgroups active right now (BM LIVE) |
| `bm static\|add\|del\|drop` | BrandMeister / TGIF static talkgroups |
| `profile list\|save\|load\|rename\|del` | Configuration profiles |
| `calib`, `set rxoffset`, `set txoffset`, `caltx` | Modem frequency offsets and the BER of the last call |
| `rfcmd` | Remote commands from your radio |
| `jitter`, `support` | Network jitter test, support file for bug reports |
| `aprs`, `aprs now` | APRS-IS position report |
| `bootlogo reset` | Back to the default boot screen |
| `today` | Today's calls, airtime and busiest talkgroups |
| `update [check\|install]` | Online update |
| `power [performance\|balanced\|saver]` | Power profile |
| `txtest` | 2 s test transmission to TG 9 |
| `screen next\|prev\|push\|hold`, `screenshot` | Drive the screen like the knob, capture it (`tools/screenshot.py`) |
| `logs [n]`, `log on\|off`, `reboot`, `about` | Log, restart, credits |

Full list and every `set` key: [Serial console](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/console/).

## Diagnostics and troubleshooting

`diag` checks Wi-Fi, DNS, the master, latency, audio, the modem and memory in one go and says what
is wrong in plain words. The web page shows the same, with the reason for every refused login.
The *Diagnostics* card on *System Status* runs a network jitter test with a plain verdict and
downloads a support file with every password removed (also `jitter` and `support` on the console):
attach it to bug reports.

- [Diagnostics](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/diagnostics/)
- [Troubleshooting](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/troubleshooting/)
- [FAQ](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/help/)

## Building from source

```bash
pip install platformio                      # Python 3.10 to 3.14
pio run -e tdisplay-s3                      # pocket TFT hotspot
pio run -e eth-elite                        # ETH-Elite with OLED
make -C test                                # host unit tests (DMR code, update logic)
python3 tools/i18n_extract.py               # collect new web texts into i18n/web/en.json
python3 tools/i18n_build.py --check         # translations compiled and up to date
```

In CI the firmware version comes from `git describe`. GitHub Actions builds both boards on every
push, runs the tests, checks the translations, publishes the site and attaches the binaries to a
release for every `v*` tag. More: [Building](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/build/).

## Project layout

| Path | What is there |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup and main loop |
| `src/mmdvm/` | Modem protocol, DMR, network audio |
| `src/display/` | TFT screens and knob menu, OLED |
| `src/system/` | Wi-Fi, web server, console, logger, power, online update |
| `src/web/` | Web pages; `src/web/include/i18n_js.h` is the generated translation bundle |
| `i18n/web/` | Web translations, one JSON per language |
| `website/` | MkDocs site in eight languages, screenshots and videos |
| `test/` | Host unit tests |
| `tools/` | Flashing, slot switch, console, screenshots, translation tools |

## Contributing

Issues and pull requests are welcome: bugs, new networks, translations, other boards, ideas. Read
[CONTRIBUTING.md](CONTRIBUTING.md) first. Fixes that also apply to the original project are sent
upstream first. Please follow the [Code of Conduct](CODE_OF_CONDUCT.md) and report security
problems as described in [SECURITY.md](SECURITY.md).

- [Open issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)
- [Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions)
- [How to contribute](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/contributing/)

## Credits and license

Original software: **PD2EMC & PD8JO**,
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot). MMDVM_HS modem firmware:
CA6JAU. Community edition main contributor: PU2TQF. Dedicated to the memory of
Gustavo, [PU4BLA](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/in-memory/) (Silent Key, 2024). See
[Credits](https://fernandofatech.github.io/esp32-mmdvm-hotspot-ce/credits/).
The web player (with its sound presets and waterfall), `tools/hotspot-listen` for VLC, the setup's radio step and
the cross modes are Einstein PD2EMC's work, brought over from the original firmware with thanks. UniversalMesh is
by PD8JO.

Same license as the original: [Amateur Radio Non-Commercial License](LICENSE). Free for licensed
radio amateurs, **no commercial use** (selling devices with this firmware, charging for installation
or support) without the written consent of PD2EMC and PD8JO. Third-party components:
[THIRD_PARTY_NOTICES.md](THIRD_PARTY_NOTICES.md).

The original project's README, including the authors' note on commercial use, is kept in
[README.upstream.md](README.upstream.md).
