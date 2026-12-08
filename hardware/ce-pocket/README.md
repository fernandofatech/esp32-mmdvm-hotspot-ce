# CE Pocket v0.1

A pocket DMR / multimode hotspot on a single board: ESP32-S3, MMDVM_HS modem
(ADF7021 + STM32F103), 1.9" color screen, a knob that turns and pushes, two
buttons, three LEDs, a LiPo battery and USB-C charging. No Raspberry Pi, no
T-Display module, no stacked boards.

![CE Pocket in a clear case](img/ce-pocket-render-hero.png)

| Front | Back |
|---|---|
| ![front](img/ce-pocket-render-frente.png) | ![back](img/ce-pocket-render-verso.png) |

![exploded view: lid, board, battery, base](img/ce-pocket-render-explodida.png)

*Renders made from the real board file (KiCad 3D export) in Blender
(`cena_pocket.py`: `blender -b --python cena_pocket.py -- pocket.glb screen.png out/ 128`). The
case is a suggestion: two clear acrylic halves, four M2 standoffs, silicone
feet. The screen shows the firmware's call page.*

Bare board, as the factory sees it:

![front](img/ce-pocket-top.png)
![back](img/ce-pocket-bottom.png)

> **Status: design only.** DRC is clean (0 errors, 0 unconnected), but no
> board has been built yet. Order a small prototype batch first and report what
> you find in an issue.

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
   there, from the battery when it is not. The slide switch on the top cuts
   the battery, so the hotspot can stay in a bag without draining it.

From the user's side: power it on, pick a talkgroup with the knob, key up the
radio. The screen shows who is talking, the talkgroup and the network.

## Board architecture

```mermaid
flowchart LR
  subgraph PWR[Power]
    USB[USB-C] --> CHG[TP4054 charger]
    CHG --> BAT[LiPo 603450]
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
  WIFI((Wi-Fi)) <--> ESP
```

Layer stack (4 layers, 1.6 mm): top for parts and signals, inner 1 for power
(+3V3 for the ESP32 side, a separate island fed by the modem's own TLV70233
under the modem core, so the radio stays away from the ESP32 and Wi-Fi noise),
inner 2 a solid ground plane, bottom for the power section, the battery and
the SWD pads. Top and bottom are filled with ground too, stitched with vias. The modem core keeps the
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
| Battery | external power bank | small LiPo on the module | **603450 LiPo inside**, power switch on top |
| Charging | none | on the module | USB-C, 500 mA, power path |
| Modem debug | needs wires | needs wires | **SWD pads** on the back |
| Assembly | buy and stack | buy, wire, fit in a case | **factory-assembled both sides**, plug in the screen |

What the Pocket adds is integration: one board, one case, a real knob and a
battery switch, and nothing to wire by hand. What it keeps is the part that
works: the same modem core, the same ESP32 pin map as the T-Display-S3, so
the Community Edition firmware runs on it unchanged.

## What is on the board

| Block | Part | Notes |
|---|---|---|
| MCU | ESP32-S3-WROOM-1-N16R8 | 16 MB flash, 8 MB PSRAM, antenna at the right edge |
| Modem | ADF7021 + STM32F103C8T6 + 14.7456 MHz TCXO | core taken unchanged from MMDVM_HS_Hat r2.0, UHF |
| Screen | 1.9" 170x320 ST7789, 8-bit parallel, 30-pin 0.5 mm FPC | same panel as the LilyGO T-Display-S3 |
| Input | EC11E encoder with push, SCREEN button, RESET button | knob push = GPIO0 (also boot) |
| LEDs | CHG (red), TX (red), RX (green) | TX/RX driven by the modem firmware |
| Power | USB-C, TP4054 charger (500 mA), power path, ME6217 3.3 V | slide switch on the top edge |
| Battery | LiPo 3.7 V 603450 (50x34x6 mm, about 1000 mAh), JST-PH 2.0 | sits on the back, foam tape |
| RF | SMA edge connector, top left | |
| Debug | SWD pads for the STM32 on the back | 1=3V3, SWDIO, SWCLK, NRST, GND |

Board: 90 x 48 mm, 4 layers, 1.6 mm.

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

RESET pulls the ESP32 EN pin low.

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
   connector) need a manual match. Use the value and package from the BOM,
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

## Hand assembly of the front (only with `--so-verso`)

1. LEDs D41 (red, CHG), D42 (red, TX), D43 (green, RX), 0805. The cathode goes
   to the pad marked on the assembly drawing (`fab/ce-pocket-montagem-frente.pdf`).
2. R55, R56, R57: 1 k, 0805.
3. SW12 (SCREEN) and SW13 (RESET): TS-1187A 5.1 x 5.1 mm tactile switches.
4. SW10: EC11E encoder with push switch, through hole.

## Battery

* Use a 3.7 V LiPo with a protection circuit, 603450 size or smaller, with a
  JST-PH 2.0 plug.
* **Check the polarity with a meter before plugging it in.** On this board pin 1
  is positive (marked `pin 1 = +` on the back). Many cheap batteries ship with
  the wires the other way round. Reversed polarity destroys the charger.
* Charging is 500 mA (R48 = 2 k). The CHG LED is on while charging.
* The slide switch on the top edge disconnects the system. The charger still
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

## Antenna clearance

The ESP32 antenna is at the right edge of the back. Keep metal, the battery and
the case screws away from it. The board has a copper-free area under it on
every layer.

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

Made by the open source amateur radio community. In memory of Gustavo, PU4BLA.
