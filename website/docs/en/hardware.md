---
description: "Build your own ESP32 MMDVM hotspot: LilyGO T-Display-S3, an MMDVM_HS hat, antenna, battery and case, or the CE Pocket board."
---

# Build your own

!!! tip "Requested by users"
    This page was written at the request of users who wanted to build the hotspot themselves.

The hotspot is two boards talking over a serial line: an **ESP32-S3 with a colour screen** that runs
this firmware (Wi-Fi, network, screen, web page) and an **MMDVM_HS modem** that does the radio part
(the same modem used by Pi-Star hotspots). You can buy them separately and wire them with eight
wires, or buy the ready-made pocket hotspot that already has both inside.

## How it works

![How the hotspot works: radio, modem, ESP32-S3, Wi-Fi and the DMR network](../assets/diagrams/architecture.svg)

What each part does:

| Part | Job |
|---|---|
| **DMR radio** | Your handheld or mobile, programmed with the hotspot frequency, colour code, slot and talkgroup ([Setup](setup.md)). |
| **MMDVM_HS modem** | Receives and transmits DMR on UHF at very low power (a few milliwatts, for the same room or house). Its STM32 runs the open MMDVM_HS firmware by CA6JAU and turns RF into DMR frames and back. |
| **ESP32-S3** | Runs this firmware: talks to the modem over the serial line, logs in to the DMR network over Wi-Fi, routes the voice frames both ways, draws the screen and serves the web page. |
| **Screen and knob** | Show who is talking, the network state and the menu; the knob drives everything without a phone ([Screens](screens.md)). |
| **Battery** | Optional. The T-Display-S3 charges it from USB and measures its voltage ([Power](power.md)). |
| **DMR network** | The hotspot logs in like any Homebrew repeater ([Networks](networks.md)). |

A call, step by step: you press PTT on the radio → the modem receives the RF and hands DMR frames to
the ESP32 → the ESP32 sends them over the internet to the network → the network sends them to
everyone on the talkgroup. Calls from the network take the same path in the opposite direction and
come out of the modem into your radio.

## Option 1: the ready-made pocket hotspot

A pocket hotspot with a 1.9" colour screen, a knob and a battery is sold online, usually described as
"ESP32 MMDVM hotspot 1.9 inch LCD". Inside it is the same design as option 2: an ESP32-S3 module
with the LilyGO T-Display-S3 pinout (marked "JumboSPOT ESP32 V1.0") and an MMDVM_HS simplex modem.
This firmware runs on it: install it from the [Install](install.md) page.

!!! warning
    Those devices are sold by third parties with a modified copy of PD2EMC and PD8JO's firmware,
    without the authors' permission (see [Credits](credits.md)). This project does not sell
    anything and has no link to those sellers. If you can, build your own.


!!! info "Sold out (December 2026)"
    The usual AliExpress listing of this model is sold out, so the links you may find no longer work. Many units are already in use with this firmware, and the community has asked the seller to bring it back. Meanwhile, build your own (option 2) or use the open boards of this project ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    It was sold by [Selected Tool Store on AliExpress](https://a.aliexpress.com/_Evji2mA). It is a very good device: if you would like one, contact the store and ask them to list it again. The firmware is free and installs from the browser in a few minutes. This is a community project: we are after the love of amateur radio, not profit.

## Option 2: build it from parts

### Shopping list

| Qty | Part | What to look for | Example |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | The **plain 1.9" LCD** version (not AMOLED, not Touch, not Long). ESP32-S3 with 16 MB flash and 8 MB PSRAM. Order it **with pins soldered** if you do not solder. | [LILYGO store on AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **MMDVM_HS modem, simplex** | "MMDVM jumbospot simplex", "MMDVM_HS_Hat" for Raspberry Pi, **UHF** (430–440 MHz). One ADF7021 chip. The board alone or the kit with antenna; you do not need the Raspberry Pi, the OLED or the case. Duplex boards (two chips) are not supported yet. | [Board](https://www.aliexpress.com/item/4000970674794.html), [kit with antenna](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **UHF antenna** | Small SMA antenna for 430–440 MHz. Usually comes with the modem. | |
| 1 | **Rotary encoder with push button** | EC11, 5 pins (A, B, C and two for the switch). Optional but recommended: without it you use the two buttons of the T-Display-S3. | [Bare EC11](https://www.aliexpress.us/item/3256805559743740.html), [EC11 module](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Li-ion/LiPo battery** | Optional. 3.7 V single cell with a **JST 1.25 mm** 2-pin plug (the T-Display-S3 connector); 500 to 1500 mAh is plenty. **Check the polarity** against the board before plugging in: cheap batteries come with it swapped. | [Search on AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Jumper wires** | Female-female Dupont wires, or thin wire if you solder. | |

Links are examples, not recommendations of a seller: listings change often, so check the
description and photos before you buy. Prices are usually around 25 USD for the T-Display-S3 and
10 to 15 USD for the modem.

### Wiring

The modem has a 40-pin Raspberry Pi header. Only six of its pins are used. Pin 1 is the one with the
square pad (or marked "1"); odd pins are on one row, even pins on the other.

![Wiring of the T-Display-S3 to the MMDVM_HS modem and the rotary encoder](../assets/diagrams/wiring.svg)

| T-Display-S3 | Goes to | Notes |
|---|---|---|
| GPIO 43 | modem pin 8 | ESP32 transmits, modem receives (115200 baud) |
| GPIO 44 | modem pin 10 | Modem transmits, ESP32 receives |
| GPIO 17 | modem pin 38 | Modem BOOT0: only used to update the modem's firmware from the web page |
| GPIO 18 | modem pin 40 | Modem RESET: the hotspot resets the modem at every start |
| 3V3 | modem pin 1 | Powers the modem (it draws well under 100 mA) |
| GND | modem pin 6 | Common ground |
| GPIO 2 | encoder A | The firmware enables the internal pull-ups, no resistors needed |
| GPIO 1 | encoder B | If the knob turns the wrong way, swap A and B |
| GPIO 0 | encoder switch | The other switch pin goes to GND. Same pin as the BOOT button |
| GND | encoder C | Common pin, the middle one of the three |

!!! note
    GPIO 0 is also the BOOT button. If the knob is pressed while the board powers up, the ESP32
    starts in download mode instead of the hotspot; just release it and press RESET.

These are the defaults of the firmware and the same pins as the ready-made hotspot. If you wire
differently, change them on the web page under **Settings → Hardware Settings**.

### Put it together

1. **Wire and test before closing anything.** Connect the T-Display-S3 to the computer by USB-C.
2. **Install the firmware** from the [web installer](web-installer.md) (choose the 1.9" TFT / LilyGO build).
3. **Connect it to Wi-Fi** and set your callsign and DMR ID ([Setup](setup.md)).
4. **Check the modem.** The status screen must not say **NO MODEM**; on the web page, the modem
   firmware shows as `MMDVM_HS_Hat-v1.x.x`. If it says NO MODEM, check pins 8 and 10 first (TX and RX
   are crossed: ESP32 TX goes to modem RX).
5. **Screw on the antenna before any transmission.** Transmitting without an antenna can damage the
   modem.
6. **Program your radio** with the frequency, colour code and slot shown on the hotspot's
   **Radio setup** screen, and make a test call on TG 91 or a parrot (echo) talkgroup.
7. **Close it up.** A small project box or a 3D-printed case works; keep the antenna outside any
   metal box.

!!! warning "Licence and frequencies"
    This is amateur radio equipment: you need an amateur radio licence to transmit, and the
    frequency must be inside your country's amateur band and band plan for digital voice hotspots.
    The firmware is free for licensed radio amateurs, non-commercial use only (see [Credits](credits.md)).

## Option 3: the CE Pocket board

An open board made by this community, with everything above on one 84 x 40 mm board, assembled by
the factory: see [CE Pocket: build the board](pocket.md). It is still a prototype.

## The CE Lite board (the cheapest)

A simple 98 x 74 mm board with through-hole parts only (a basic soldering iron is enough) that takes
three ready-made modules: an ESP32-S3-DevKitC-1 N16R8, the same MMDVM_HS modem and an 8-pin 1.9" SPI
screen with the same glass as the T-Display-S3. It costs about US$ 24 to 45 per hotspot, mostly the
modem and the DevKit, and has no battery (USB powered). In the installer, pick **CE Lite**. Files, parts
list and assembly: [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). Still a design: no board has been made yet. Full page, with pictures, case and video: [CE Lite](ce-lite.md).

## The CE Max (4" touch screen)

A desk build with no board to order at all: YD-ESP32-S3 N16R8, a 4" SPI screen (480 x 320) with touch and the
MMDVM_HS modem, wired with jumpers in a 3D printed case. About US$ 40 to 60. In the installer, pick
**CE Max (4" touch)**. Still a design: nobody has built one yet. Full page: [CE Max](ce-max.md).

## Other boards

The firmware also runs on the ETH-Elite ESP32-S3 board with an OLED and an optional Ethernet port
(build `eth-elite`). All the GPIOs of both boards are in
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
Built it on another board? Open an issue with the details so it can be added
([Contributing](contributing.md)).
