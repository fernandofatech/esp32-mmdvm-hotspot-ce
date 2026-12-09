---
description: "CE Lite: the lowest cost DMR hotspot of the community. Three ready-made modules (ESP32-S3 DevKit, MMDVM_HS modem and 1.9\" SPI screen) on a simple 98 x 74 mm through hole board, and a 3D printed case that stands on the desk. About US$ 24 to 45."
image: assets/og/lite-en.jpg
---

# CE Lite: the lowest cost hotspot

The **CE Lite** is the lowest cost build of this community's hotspot. Instead of one board the factory
solders completely, like the [CE Pocket](pocket.md), it brings **three ready-made modules** together on
a simple board with through hole parts only, which you solder with a basic iron. It stands on the desk
in a 3D printed case, with the screen and the knob facing you and the antenna pointing up.

![CE Lite in its case, standing on the desk, antenna up](../assets/lite/hero.jpg)

!!! warning "Design only: no board has been made yet"
    The board passes the automatic checks (DRC and ERC with no errors) and the firmware builds
    (`ce-lite`), but **nobody has built one yet**, and the SPI screen has not run on hardware.
    Order a small batch, build one and report back in an
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Video

About two minutes, narrated by PU2TQF: what's on the board, what it costs and how to build it.

<video controls preload="none" poster="../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/lite-en.mp4"></video>

## What you get

| In the case | From the side |
|---|---|
| ![front](../assets/lite/caixa-frente.jpg) | ![side, leaning back 15 degrees](../assets/lite/caixa-lado.jpg) |
| ![back: vents and cable channel](../assets/lite/caixa-tras.jpg) | ![open case: front, board and stand](../assets/lite/caixa-explodida.jpg) |

| Assembled board | The modules |
|---|---|
| ![board with the three modules](../assets/lite/placa-hero.jpg) | ![modules out of their sockets](../assets/lite/explodida.jpg) |
| ![top view](../assets/lite/frente.jpg) | ![back of the board](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (or a clone with the same 2 x 22 pinout): the hotspot itself, with
  Wi-Fi, networks and the web dashboard. USB at the bottom.
- **MMDVM_HS simplex modem** in Raspberry Pi Zero size, the same one used in commercial hotspots, with
  the antenna on top.
- **1.9" IPS screen, 170 x 320**, 8-pin SPI module. Same glass as the T-Display-S3, so every screen of
  the firmware looks the same.
- EC11 **knob** that turns and pushes, a **NEXT** button and a status **LED**.
- Runs from **USB**: no battery.
- **98 x 74 mm** board, two layers, under 10 x 10 cm (the cheapest size at board makers), with
  **through hole parts only**: no factory assembly.

## What it costs

About **US$ 24 to 45 per hotspot**, almost all of it the modem and the DevKit, plus about US$ 5 for
the case. The modules come from shops whose prices change every week: check before you buy. The full
table, with LCSC codes for the small parts, is in the
[board README](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Part | Qty | Approx. (US$) |
|---|---|---|
| 98 x 74 mm board, 2 layers (batch of 5) | 1 | 0.40 + shipping |
| ESP32-S3-DevKitC-1 N16R8 or clone | 1 | 4.50 to 13 |
| MMDVM_HS simplex modem, Pi Zero size | 1 | 15 to 25 |
| 1.9" IPS ST7789 170x320 SPI screen, 8 pins | 1 | 3 to 5 |
| Headers: 2 female 1x22, 1 male 2x20, 1 female 1x8 | | 0.60 |
| EC11 encoder with push, 20 mm shaft, and a knob cap | 1 | 0.50 to 2.30 |
| 6 x 6 mm tactile (5 mm tall), 3 mm LED, 1k resistor, 100 µF, 100 nF | | 0.15 |
| **Case:** SMA right-angle adapter, male to female | 1 | 1 |
| **Case:** USB-C cable with an L (90°) plug | 1 | 2 |
| **Case:** 3 self-tapping M3 x 16 screws and about 70 g of PETG | | 1.60 |

## Connections

| Signal | DevKit GPIO | Goes to |
|---|---|---|
| ESP32 UART TX / RX | 17 / 18 | modem pins 8 / 10 |
| Modem BOOT0 / RESET | 16 / 15 | modem pins 38 / 40 |
| Screen SCL / SDA | 12 / 11 | screen |
| Screen CS / DC / RES / BLK | 10 / 9 / 14 / 13 | screen |
| Knob A / B | 4 / 5 | EC11 |
| Knob push | 0 (BOOT) | EC11 |
| NEXT button | 6 | SW2 |
| Status LED | 7 | D1, through R1 |

!!! tip "Check the screen pin order before soldering"
    Most 1.9" SPI modules use `GND VCC SCL SDA RES DC CS BLK`, but some sellers swap pins. If yours
    is different, wire it with short jumpers.

## 1. Order the board

Upload [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
to [JLCPCB](https://jlcpcb.com) or [PCBWay](https://www.pcbway.com): **2 layers, 1.6 mm**, any colour,
HASL finish, 5 boards. **No assembly**: there are no SMD parts. The schematic and the assembly drawings
are in [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Solder

![the board, front](../assets/lite/placa-top.png)

1. Lowest parts first: R1, C2, the NEXT button.
2. The two 1x22 female headers for the DevKit, the 2x20 male header for the modem, the 1x8 female
   header for the screen, C1 (the long leg goes to `+`) and the knob.
3. The **LED**: if you will use the case, keep the **legs long**, with the top of the LED about 15 mm
   above the board, so it shows through the small hole in the front.
4. Plug in the DevKit with the USB at the bottom edge, the modem with the SMA on top and the screen
   face up.

## 3. Print the case

Four parts, **no supports**, in
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa):

| File | Part | Print |
|---|---|---|
| `frente.stl` | front: screen window, knob, NEXT, LED and antenna opening | face down |
| `fundo.stl` | back: board rests, screw holes, vents | back down |
| `pe.stl` | stand: cradle tilted 15°, cable channel | base down |
| `botao.stl` | NEXT button plunger | head down |

PETG or ASA, 0.2 mm layers, 3 walls, 20% infill. Closed, the case is 105 x 82.5 x 25 mm.

## 4. Put it together

1. Lay the board, with the modules, on the rests of the back.
2. Drop the NEXT plunger into its hole in the front, from inside, and close the front over the board.
   Three **M3 x 16** screws go in from the back, through the board, into the front posts. Pads on the
   front hold the modem on its header.
3. Fit the knob cap on the encoder shaft.
4. Screw the **SMA right-angle adapter** onto the modem SMA, through the opening in the top corner,
   turn it to point up and screw the antenna on. Never transmit without an antenna.
5. Plug a USB-C cable with an **L plug** into the DevKit port marked **USB** (at the bottom), set the
   case in the stand and run the cable back through the channel.

## 5. Install the firmware

1. Open the [web installer](web-installer.md) in Chrome or Edge, choose **Community Edition** and the
   **CE Lite (DevKit + SPI TFT)** board, and click **Connect and install**.
2. The hotspot starts its own Wi-Fi network. Join it and finish the [first setup](setup.md).
3. Flash the modem firmware from the web page, under **System > Firmware > MMDVM Modem Firmware**, if
   your modem came without it or with an old version.
4. If the picture is upside down, type `set flip 1` in the [serial console](console.md).

## Test list

Report it in an issue, with photos:

- [ ] Before powering up, no short between **3V3** and **GND**.
- [ ] The web installer flashes and the screen shows the picture (the SPI screen is the new part).
- [ ] Knob: turning changes the screen, pushing opens the menu. NEXT and the LED work.
- [ ] The modem is detected and the radio talks to the hotspot.
- [ ] In the case: the whole screen shows through the window, the knob and NEXT don't rub, the LED
      shows.
- [ ] The antenna on the right-angle adapter is firm and the USB cable fits the stand channel.

## License

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Made by the amateur radio community, in memory
of Gustavo, PU4BLA. The files, the scripts that make them and the full notes are in
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
