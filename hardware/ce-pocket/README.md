# CE Pocket v0.2

A pocket DMR / multimode hotspot on a single board: ESP32-S3, MMDVM_HS modem
(ADF7021 + STM32F103), 1.9" color screen, a knob that turns and pushes, two
buttons, three LEDs, a micro-SD slot, a LiPo battery and USB-C charging. No
Raspberry Pi, no T-Display module, no stacked boards.

**84 x 40 mm**: the screen takes most of the front, the knob sits on the right
and the antenna on the top left, like the commercial pocket hotspots.

![CE Pocket in a clear case](img/ce-pocket-render-hero.png)

| Front | Back |
|---|---|
| ![front](img/ce-pocket-render-frente.png) | ![back](img/ce-pocket-render-verso.png) |

![exploded view: lid, board, battery, base](img/ce-pocket-render-explodida.png)

*Renders made from the real board file (KiCad 3D export) in Blender
(`cena_pocket.py`: `blender -b --python cena_pocket.py -- pocket.glb screen.png out/ 128`). The
case is a suggestion: two clear acrylic halves, M2 standoffs, silicone feet, a
short (stubby) antenna. The screen shows the firmware's call page.*

Bare board, as the factory sees it:

![front](img/ce-pocket-top.png)
![back](img/ce-pocket-bottom.png)

> **Status: design only.** DRC is clean (0 errors, 0 unconnected), but no
> board has been built yet. Order a small prototype batch first and report what
> you find in an issue.

## What changed from v0.1

| | v0.1 | **v0.2** |
|---|---|---|
| Size | 90 x 48 mm | **84 x 40 mm** (about 22% less area) |
| Front | screen in the middle, knob, LEDs and buttons around it | **screen fills the front**, knob, LEDs and buttons in one column on the right |
| Storage | none | **micro-SD** (push-push) on the ESP32-S3's own SPI pins |
| Battery plug | JST-PH 2.0 | **Molex PicoBlade 1.25 mm**, the same plug as the LilyGO T-Display-S3 |
| Power switch | top edge | **right edge**, next to the knob |
| SWD pads | back | **front**, right of the knob |
| Credits | none | the callsigns of the people who made the project, **under the screen** |

The v0.1 files are in the git history.

## How it works

The hotspot is two computers talking over one serial line, the same split as
every MMDVM hotspot:

1. **The modem** (STM32F103 + ADF7021) is the radio. The ADF7021 receives and
   transmits 4FSK on UHF through the SMA connector; the STM32 runs the
   MMDVM_HS firmware by CA6JAU, which turns RF bursts into frames (DMR, YSF,
   D-Star, P25, NXDN, POCSAG) and frames back into RF. It keys the TX LED and
   lights the RX LED by itself.
2. **The ESP32-S3** is the hotspot. It talks to the modem over UART at
   115200 baud, connects to the network over Wi-Fi (BrandMeister, TGIF,
   FreeDMR, XLX, YSF and FCS reflectors and others), and runs the screen,
   the knob, the web dashboard and the serial console. This is the job a
   Raspberry Pi with Pi-Star or WPSD does in a classic hotspot.
3. **Power** comes from USB-C or the LiPo. The charger fills the battery while
   USB is plugged in, and a power path feeds the board from USB when it is
   there, from the battery when it is not. The slide switch on the right edge
   cuts the battery, so the hotspot can stay in a bag without draining it.
4. **The micro-SD card** is for files: talkgroup and reflector lists, logs,
   backups of the settings, and later the user database. It is on the
   ESP32-S3's own SPI pins, so it is fast and needs no extra parts.

From the user's side: power it on, pick a talkgroup with the knob, key up the
radio. The screen shows who is talking, the talkgroup and the network.

## Board architecture

```mermaid
flowchart LR
  subgraph PWR[Power]
    USB[USB-C] --> CHG[TP4054 charger]
    CHG --> BAT[LiPo 603450<br/>PicoBlade 1.25]
    USB --> PP[power path<br/>AO3401A + B5819W]
    BAT --> SW[slide switch] --> PP
    PP --> LDO[ME6217 3.3 V]
    PP --> LDOM[TLV70233 3.3 V<br/>modem only]
  end
  subgraph ESP[ESP32-S3-WROOM-1 N16R8]
    CPU[firmware:<br/>network, screen, web, console]
  end
  subgraph MODEM[MMDVM_HS modem core]
    STM[STM32F103<br/>MMDVM_HS fw] <-->|SPI + control| ADF[ADF7021<br/>UHF 4FSK]
    TCXO[14.7456 MHz TCXO] --> ADF
  end
  LDO --> ESP
  LDOM --> MODEM
  USB <-->|native USB: flash + console| ESP
  ESP <-->|UART 115200<br/>BOOT0 / NRST| STM
  ADF <--> SMA[SMA antenna]
  ESP --> LCD[1.9in ST7789<br/>8-bit parallel]
  KNOB[EC11 knob + push] --> ESP
  BTN[SCREEN / RESET] --> ESP
  STM --> LEDS[TX / RX LEDs]
  CHG --> LCHG[CHG LED]
  BAT -.->|1:2 divider| ESP
  ESP <-->|SPI, GPIO 10-13| SD[micro-SD]
  WIFI((Wi-Fi)) <--> ESP
```

Layer stack (4 layers, 1.6 mm): top for parts and signals, inner 1 for power
(+3V3 for the ESP32 side, a separate island fed by the modem's own TLV70233
under the modem core, so the radio stays away from the ESP32 and Wi-Fi noise),
inner 2 a solid ground plane, bottom for the modem, the ESP32, the power
section, the micro-SD and the battery. Top and bottom are filled with ground too, stitched with vias. The modem core keeps the
copper of the MMDVM_HS_Hat r2.0 around the ADF7021, the TCXO and the RF
matching unchanged: that part is proven, so it was not redrawn. The ESP32
antenna overhangs the right edge with a keepout on every layer.

## Compared with the usual hotspots

| | Raspberry Pi + MMDVM_HS_Hat | ESP32 hotspot (T-Display-S3 + modem) | **CE Pocket** |
|---|---|---|---|
| Boards | 2 stacked (Pi + hat) | 2 (display module + modem board) | **1** |
| Host | Linux on SD card (Pi-Star, WPSD) | ESP32-S3 | ESP32-S3, same firmware |
| Boot time | about a minute | seconds | seconds |
| Screen | optional OLED or Nextion | 1.9" color | 1.9" color, on the board |
| Controls | none or touch | two buttons | **knob with push**, SCREEN, RESET |
| Status LEDs | on the hat | depends on the build | CHG, TX, RX on the front |
| Battery | external power bank | small LiPo on the module | **603450 LiPo inside**, power switch on the side |
| Charging | none | on the module | USB-C, 500 mA, power path |
| Storage | SD card (the system) | none | **micro-SD** for files |
| Modem debug | needs wires | needs wires | **SWD pads** on the front |
| Assembly | buy and stack | buy, wire, fit in a case | **factory-assembled both sides**, plug in the screen |

What the Pocket adds is integration: one board, one case, a real knob and a
battery switch, and nothing to wire by hand. What it keeps is the part that
works: the same modem core, the same ESP32 pin map as the T-Display-S3, so
the Community Edition firmware runs on it unchanged.

## What is on the board

| Block | Part | Notes |
|---|---|---|
| MCU | ESP32-S3-WROOM-1-N16R8 | 16 MB flash, 8 MB PSRAM, antenna at the bottom right edge |
| Modem | ADF7021 + STM32F103C8T6 + 14.7456 MHz TCXO | core taken unchanged from MMDVM_HS_Hat r2.0, UHF |
| Screen | 1.9" 170x320 ST7789, 8-bit parallel, 30-pin 0.5 mm FPC | same panel as the LilyGO T-Display-S3 |
| Input | EC11E encoder with push, SCREEN button, RESET button | knob push = GPIO0 (also boot) |
| LEDs | CHG (red), TX (red), RX (green) | TX/RX driven by the modem firmware |
| Power | USB-C, TP4054 charger (500 mA), power path, ME6217 3.3 V | slide switch on the right edge |
| Battery | LiPo 3.7 V 603450 (50x34x6 mm, about 1000 mAh), Molex PicoBlade 1.25 mm | sits on the back, on 3.5 mm foam |
| Storage | micro-SD, Molex 104031-0811 push-push | bottom edge, card goes in from below |
| RF | SMA edge connector, top left | |
| Debug | SWD pads for the STM32 on the front, right of the knob | 1=3V3, SWDIO, SWCLK, NRST, GND |

Board: 84 x 40 mm, 4 layers, 1.6 mm, 105 parts placed by the factory.

## Pin map

The ESP32 pins are the same as the LilyGO T-Display-S3, so the firmware runs
without changes.

| Function | GPIO |
|---|---|
| LCD D0..D7 | 39, 40, 41, 42, 45, 46, 47, 48 |
| LCD WR / RD / DC / CS / RST | 8 / 9 / 7 / 6 / 5 |
| Backlight | 38 |
| Battery voltage (1:2 divider) | 4 |
| Knob push (button 1) | 0 |
| SCREEN button (button 2) | 14 |
| Knob A / B | 2 / 1 |
| Modem UART TX / RX | 43 / 44 |
| Modem BOOT0 / NRST | 17 / 18 |
| USB D- / D+ | 19 / 20 |
| micro-SD CS / MOSI / CLK / MISO | 10 / 11 / 12 / 13 |

RESET pulls the ESP32 EN pin low. GPIO 3, 15, 16 and 21 are free.

## Ordering

The fabrication package is in [`fab/`](fab/). It is generated by
`fabricar.sh` from `ce-pocket.kicad_pcb`.

### JLCPCB

1. Upload `fab/ce-pocket-gerbers.zip`. Choose 4 layers, 1.6 mm, ENIG (the QFN
   and the 0.5 mm FPC connector solder much better on ENIG). Leave the other
   options at their defaults.
2. Turn on PCB Assembly, **Standard** type, and choose **Both sides**. The
   factory then places everything: the modem, ESP32 and power parts on the
   back, and the knob, buttons and LEDs on the front (the knob is through hole,
   so also accept the through-hole soldering step). Economic assembly does one
   side only; if you prefer it, build the package with `--so-verso` and solder
   the front yourself (see below).
3. Upload `fab/bom-jlcpcb.csv` and `fab/posicao-jlcpcb.csv`.
4. On the part matching screen, check every line. The LCSC numbers in the BOM
   are common parts, but stock changes. Lines without an LCSC number (the RF
   capacitors and inductors of the modem, the FPC connector, the battery
   connector, the battery connector and the micro-SD socket) need a manual match. Use the value and package from the BOM,
   and the manufacturer part numbers in `bom-pcbway.csv`.
5. In the placement preview, check the rotation of U1 (ADF7021), U2 (STM32),
   U10 (ESP32), J11, J12 and the three LEDs. Bottom-side rotations and LED
   polarity are the most common mistakes.

### PCBWay

Upload the same gerber zip. For assembly, send `fab/bom-pcbway.csv` and
`fab/posicao-pcbway.csv`. The BOM has manufacturer part numbers for every line.
Its last line is the screen: PCBWay can source it and plug it in for you (it
is not soldered), or ship it loose. Ask for that in the order notes.

## The screen

The screen is the only part that is not soldered. Pass its flat cable
through the slot on the left edge, insert it into J11 on the back (contacts
facing the board) and close the latch. Then fix the panel to the front with
thin double-sided tape inside the marked outline. It takes a minute.

Under the panel, printed on the board, are the callsigns of the people who made
this hotspot possible (PU2TQF, PD2EMC, PD8JO, CA6JAU, G4KLX, M0FXB) and a thank
you to every radio amateur who tested, translated, reported and helped. You see
it before the screen goes on, and in every photo of the bare board. The list is
`COLABORADORES` at the top of `gerar_pocket.py`: add a callsign there and
regenerate.

## Hand assembly of the front (only with `--so-verso`)

1. LEDs D41 (red, CHG), D42 (red, TX), D43 (green, RX), 0805. The cathode goes
   to the pad marked on the assembly drawing (`fab/ce-pocket-montagem-frente.pdf`).
2. R55, R56, R57: 1 k, 0805.
3. SW12 (SCREEN) and SW13 (RESET): TS-1187A 5.1 x 5.1 mm tactile switches.
4. SW10: EC11E encoder with push switch, through hole.

## Battery

* Use a 3.7 V LiPo with a protection circuit, 603450 size or smaller, with a
  Molex PicoBlade 1.25 mm plug (the same plug as the LilyGO T-Display-S3, so its
  batteries fit).
* **Check the polarity with a meter before plugging it in.** On this board pin 1
  is positive (marked `+` on the back, next to the plug). Many cheap batteries ship with
  the wires the other way round. Reversed polarity destroys the charger.
* Charging is 500 mA (R48 = 2 k). The CHG LED is on while charging.
* The battery sits on the back on a 3.5 mm foam pad, which clears the USB-C,
  the micro-SD socket and the plug.
* The slide switch on the right edge disconnects the system. The charger still
  works with the switch off.

## First power-up

1. Without the battery, plug in USB-C. The board should show up as a USB serial
   port (ESP32-S3 native USB).
2. Flash the hotspot firmware with the web flasher or PlatformIO, using the
   T-Display-S3 target.
3. The STM32 needs the MMDVM_HS firmware built for MMDVM_HS_Hat with the
   14.7456 MHz TCXO. Flash it through the SWD pads with an ST-Link, or through
   its UART bootloader (BOOT0 and NRST are wired to the ESP32).
4. Calibrate the frequency offset as you would on any MMDVM_HS hotspot.

## micro-SD card

Use a micro-SD card formatted as FAT32 (up to 32 GB). It goes in from the
bottom edge and clicks in (push to lock, push to release).

The firmware already knows the pins (GPIO 10 to 13, in the T-Display-S3
profile), but the card is **off by default**, because the bare LilyGO and the CE
Base have no slot. Turn it on in **System > Hardware > SD Card** and save; the
hotspot restarts and mounts the card. Do not turn it on for a CE Base: there
GPIO 10 is the knob push.

## UHF antenna

The SMA connector takes any 70 cm antenna. For a pocket hotspot a short one is
enough: a 3 to 5 cm "stubby" or a helical antenna with an SMA plug stays almost
inside the case and the radio is next to it anyway. A longer rubber antenna
gives more range when you need it.

Why not a chip antenna soldered on the board, like some duplex boards? A 433 MHz
chip antenna is about 25 x 5 mm, needs that much bare board edge with no copper
under it, and a matching network tuned with an antenna analyser on every board.
Even tuned, it radiates 7 to 9 dB less than a plain rubber antenna (for
example the Johanson 0433AT62A0020 is rated -6.8 dBi peak). It also does not
save battery: the ESP32 and Wi-Fi use far more current than the modem
transmitter. To save battery, lower the TX power in the firmware.

## ESP32 antenna clearance

The ESP32 antenna is at the bottom right edge of the back. Keep metal, the
battery and the case screws away from it. The board has a copper-free area
under it on every layer.

## Sources

| File | What it does |
|---|---|
| `extrair_nucleo.py` | takes the modem core out of MMDVM_HS_Hat r2.0 |
| `gerar_pocket.py` | places everything, draws the outline, zones and silkscreen |
| `rotear.py` | routes with Freerouting (Specctra DSN/SES) |
| `costura.py` | ties floating ground pads to the planes and removes stray vias |
| `fab_pocket.py`, `fabricar.sh` | build the fabrication package |

They need KiCad 10, Freerouting 2.x and a clone of
[MMDVM_HS_Hat](https://github.com/mathisschmieder/MMDVM_HS_Hat) in `ref/`.

## License and credits

The modem section is the MMDVM_HS_Hat r2.0 design by Mathis Schmieder and
contributors, released under
[CC BY-NC-SA 3.0](https://creativecommons.org/licenses/by-nc-sa/3.0/). As a
derived work, **the CE Pocket is released under the same license**: build it
for yourself and your friends, share it, change it, but do not sell it for
profit. The MMDVM_HS firmware is by Andy Uribe (CA6JAU), based on MMDVM by
Jonathan Naylor (G4KLX).

Made by the open source amateur radio community (PU2TQF, PD2EMC, PD8JO, CA6JAU,
G4KLX, M0FXB and everyone who helped). In memory of Gustavo, PU4BLA.
