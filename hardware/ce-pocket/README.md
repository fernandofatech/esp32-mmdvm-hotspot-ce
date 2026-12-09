# CE Pocket v0.2

A pocket DMR / multimode hotspot on a single board: ESP32-S3, MMDVM_HS modem
(ADF7021 + STM32F103), 1.9" color screen, a knob that turns and pushes, two
buttons, ten status LEDs on the top edge, a speaker amplifier, a micro-SD slot, a
LiPo battery, USB-C charging and a Qwiic expansion port. No
Raspberry Pi, no T-Display module, no stacked boards.

**84 x 40 mm**: the screen takes most of the front, the knob sits on the right
and the antenna on the top left, like the commercial pocket hotspots. It stands on
its bottom edge on the desk with a short, straight antenna on top, and the USB-C
is on the top edge too, on the right, so it charges standing up.

![CE Pocket standing on the desk, in its 3D printed case](img/ce-pocket-hero.jpg)

| A full turn | How it goes together |
|---|---|
| ![a full turn](img/ce-pocket-giro.gif) | ![how it goes together](img/ce-pocket-montagem.gif) |

Videos in full size: [turn](img/ce-pocket-giro.mp4) · [assembly](img/ce-pocket-montagem.mp4)

| Front | Back |
|---|---|
| ![front](img/ce-pocket-frente.jpg) | ![back, vents underneath](img/ce-pocket-verso.jpg) |
| ![knob and the two round buttons](img/ce-pocket-knob.jpg) | ![antenna and USB-C on the top edge](img/ce-pocket-portas.jpg) |
| ![side](img/ce-pocket-lateral.jpg) | ![Qwiic expansion port at the back](img/ce-pocket-expansao.jpg) |

![exploded view: lid with knob cap, board, battery, base](img/ce-pocket-explodida.jpg)

**Field theme** (`caixa-campo/`): the same case styled after handheld field radios,
in one colour or multicolour (olive, black, sand):

| Field theme | Back | Controls |
|---|---|---|
| ![field theme](img/ce-pocket-campo-hero.jpg) | ![field theme, back](img/ce-pocket-campo-verso.jpg) | ![field theme, controls](img/ce-pocket-campo-knob.jpg) |

The case is in `caixa/`, ready to print (see [3D printed case](#3d-printed-case)). In
clear PETG it shows the board:

| Clear PETG | Clear PETG, back |
|---|---|
| ![clear case](img/ce-pocket-clara-hero.jpg) | ![clear case, back](img/ce-pocket-clara-verso.jpg) |

Inside, every circuit block numbered (front and back of the bare board):

![architecture, back](img/ce-pocket-arquitetura-verso-en.jpg)
![architecture, front](img/ce-pocket-arquitetura-frente-en.jpg)

| | |
|---|---|
| ![UHF radio and modem](img/ce-pocket-zoom-radio.jpg) | ![ESP32-S3](img/ce-pocket-zoom-esp32.jpg) |
| ![USB-C, charger, 3.3 V, micro-SD](img/ce-pocket-zoom-energia.jpg) | ![knob, LEDs, buttons](img/ce-pocket-zoom-frente.jpg) |

*Renders made from the real board file (KiCad 3D export) and the real case files in
Blender. The screen shows the firmware's call page. See [Sources](#sources) to make
them again.*

**Step-by-step build guide** (ordering, parts, printing, assembly, firmware, tests):
[on the site](https://hotspot.moretes.com/pocket/) ·
[PDF in English](guia/ce-pocket-build-guide-en.pdf) ·
[PDF em português](guia/ce-pocket-guia-de-montagem-pt.pdf) ·
[everything in one zip](guia/ce-pocket-v0.2-kit.zip)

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
| Charging | none | on the module | USB-C, 300 mA, power path |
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
| LEDs | 10 right-angle LEDs on the top edge, shining up: TX, RX, NET, WIFI, AUX, LEVEL 1-4, CHG | TX/RX from the modem, CHG from the charger, the rest through a TCA9534 I2C expander (0x24) |
| Sound | PAM8302A class-D amplifier (2.5 W), pads for a 20 x 15 mm 8 Ω speaker | audio from GPIO 15 (PWM/PDM, RC filter); the expander's P7 enables the amp |
| Power | USB-C on the top edge, TP4054 charger (300 mA), power path, ME6217 3.3 V | slide switch on the right edge |
| Battery | LiPo 3.7 V 603450 (50x34x6 mm, about 1000 mAh), Molex PicoBlade 1.25 mm | sits on the back, on 3.5 mm foam |
| Storage | micro-SD, Molex 104031-0811 push-push | bottom edge, inside the case |
| Expansion | Qwiic / STEMMA QT (JST SH 4P, vertical), I2C 3.3 V with 4.7k pull-ups; pads G3 and VSYS | on the back under the knob, window in the back of the case |
| RF | SMA edge connector, top left | |
| Debug | SWD pads for the STM32 on the front, right of the knob | 1=3V3, SWDIO, SWCLK, NRST, GND |

Board: 84 x 40 mm, 4 layers, 1.6 mm, 104 parts placed by the factory.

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
| Qwiic SDA / SCL (also the LED expander, 0x24) | 16 / 21 |
| Audio out (to the amplifier) | 15 |
| Expansion pad G3 | 3 |

RESET pulls the ESP32 EN pin low. GPIO 15 is the audio output. The T-Display-S3
profile drives it high (it powers the screen on that board): on the Pocket that is
harmless, the coupling capacitor blocks DC and the amplifier stays off.

**LED expander (TCA9534 at 0x24, push-pull outputs, high = LED on):** P0 NET, P1 WIFI, P2 AUX,
P3 to P6 LEVEL 1 to 4, P7 speaker amplifier enable (high = on, 100k pull-down).

## Expansion: Qwiic and GPIO

A **Qwiic / STEMMA QT** connector (JST SH 1 mm, 4 pins: GND, 3.3 V, SDA, SCL) sits
on the back under the knob and comes out through a window in the back of the case.
Grove and M5Stack Port A modules work with a Qwiic-to-Grove cable. Two solder pads
next to it give **G3** (GPIO 3, also an ADC input) and **VSYS** (battery or USB,
3.5 to 5 V, before the switch).

The firmware does not use the port yet. Ideas: temperature/humidity sensor
(SHT31, BME280), GPS for time and position, RTC (DS3231), a second OLED with
last heard, current meter (INA219), accelerometer for automatic screen rotation,
port expander for more buttons or a relay, the M5Stack CardKB keyboard, a buzzer
or an "on air" LED on G3. Pull requests welcome.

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
* Charging is 300 mA (R48 = 3.3 k; see [Heat](#heat)). The CHG LED is on while charging.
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

Use a micro-SD card formatted as FAT32 (up to 32 GB). The socket is on the back
of the board at the bottom edge, inside the case: put the card in before closing
it (push to lock, push again to release).

The firmware already knows the pins (GPIO 10 to 13, in the T-Display-S3
profile), but the card is **off by default**, because the bare LilyGO and the CE
Base have no slot. Turn it on in **System > Hardware > SD Card** and save; the
hotspot restarts and mounts the card. Do not turn it on for a CE Base: there
GPIO 10 is the knob push.

## UHF antenna

The SMA connector takes any 70 cm antenna. For a pocket hotspot a short one is
enough: a **straight 4 to 5 cm "stubby" with an SMA male plug**, no hinge, the kind
sold for pocket hotspots and handhelds. It stands straight up when the hotspot
stands on the desk, and the radio is next to it anyway. A longer rubber antenna
gives more range when you need it.

Why not a chip antenna soldered on the board, like some duplex boards? A 433 MHz
chip antenna is about 25 x 5 mm, needs that much bare board edge with no copper
under it, and a matching network tuned with an antenna analyser on every board.
Even tuned, it radiates 7 to 9 dB less than a plain rubber antenna (for
example the Johanson 0433AT62A0020 is rated -6.8 dBi peak). It also does not
save battery: the ESP32 and Wi-Fi use far more current than the modem
transmitter. To save battery, lower the TX power in the firmware.

## 3D printed case

Four parts (print the button twice), all printed **without supports**, files in `caixa/`:

| File | Part | Print it |
|---|---|---|
| `tampa.stl` | lid: screen window, LED and button holes, labels | face down |
| `fundo.stl` | base: battery cradle, screw posts, SMA, USB-C and switch openings, vents and Qwiic window at the back | standing, floor on the bed |
| `capa-knob.stl` | knob cap, covers the encoder body | upside down |
| `botao.stl` | loose round SCREEN/RESET button (domed top, flange under the lid), print 2 | flange on the bed |

![the three parts on the print bed](img/ce-pocket-mesa.jpg)

Closed it measures **88 x 44 x 17 mm** (21 mm at the knob cap, the knob on top).
The sides are closed except for the ports, all with round corners: SMA and USB-C
on top, the switch on the right. At the back, the vents (under the ESP32) and the
Qwiic window. The micro-SD stays inside.

**Field theme** (`caixa-campo/`, `TEMA=campo` when generating): ribbed grips on the
sides, corner bumpers, a name plate, a black control panel and a speaker-style
grille at the back. The single-colour STL files print like the plain case.
`ce-pocket-campo-multicor.3mf` has one object per part and one volume per colour
(`corpo` olive, `preto` black, `areia` sand); the lid colours are 0.6 mm inlays in
the face, so the colour changes happen only in the first layers. The volumes are
also there as separate STL files.

* **Material: PETG or ASA.** PLA softens at about 55 °C, and a hotspot left in a
  car in the sun gets hotter than that. Dark colors hide the layer lines.
* 0.2 mm layers, 3 to 4 walls (the side walls are 1.8 mm), 20% infill. The
  buttons are tiny: print both at once, or with another part, so the layers cool.
* The LED holes and the openings are sized for a 0.4 mm nozzle; if a part is
  tight, open it with a drill bit, do not force the board.

| Battery in the base | Board on top | Lid closed |
|---|---|---|
| ![battery in the base](img/ce-pocket-passo1.jpg) | ![board on top](img/ce-pocket-passo2.jpg) | ![lid closed](img/ce-pocket-passo3.jpg) |

**Assembly.** Put the battery in the cradle of the base (on its 3.5 mm foam), the
board on top (screen up), drop the two buttons into the lid holes from the inside
(flange down), and press the lid on: it locks into the step of the
base. Two **M2 x 12 self-tapping screws** go in from below, through the board's
holes, into the lid. Put the knob cap over the encoder and fix it with the
encoder's own M7 nut and washer, then push the knob on. Four 5 mm silicone feet
on the bottom are optional.

The case was checked against the 3D board file, plus the parts the KiCad export
does not include (the encoder body and bushing, the screen, the buttons): nothing
touches except where the board rests on its supports.

`caixa_pocket.py` makes the files (`blender -b --python caixa_pocket.py -- caixa`):
every size is a constant at the top, so it is easy to change the wall, the
clearance or the height.

## Heat

The hotspot uses about 1 W. The case sheds that with a temperature rise of about
6 °C on its surface (10 °C while charging), so the outside stays cool. What gets
warm are the small parts inside, and the board is laid out for that:

| Part | Heat (estimate) | What the board does |
|---|---|---|
| ESP32-S3 + Wi-Fi | about 0.4 W | metal shield over two full ground planes; vents under it, in the base |
| 3.3 V regulator (U13) | 0.2 W on USB, under 0.1 W on battery | ground pin tied solid to the plane (no thermal relief) |
| Charger (U12) | 0.3 to 0.4 W while charging | charge current set to **300 mA** (500 mA would double the heat right under the battery); ground pin tied solid; the chip lowers the current by itself if it gets too hot |
| Modem (ADF7021 + STM32) | about 0.2 W | low power by design, 10 to 20 mW RF out |

These are estimates from the datasheets, not measurements. Charging 1000 mAh
at 300 mA takes about 4 hours.

* Do not charge it in the sun or in a closed car: a LiPo should not charge above
  45 °C.
* On USB all day (a fixed hotspot), the battery is better left out: the board
  runs from USB alone and nothing is charging inside (without a battery the CHG
  LED may flicker: that is the charger looking for one, and it is harmless).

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
| `termico.py` | ties the charger and regulator ground pins solid to the plane and adds ground vias around them where DRC allows |
| `fab_pocket.py`, `fabricar.sh` | build the fabrication package |
| `caixa_pocket.py` | the 3D printed case (STL) |
| `modelos3d.py` | copy of the board with absolute 3D model paths, for the render export |
| `cena_pocket.py`, `mesa_pocket.py` | the renders and the animations |
| `arquitetura_img.py` | the architecture maps (numbered blocks on the top-down renders; needs Pillow) |
| `mapa_pecas.py` | the part maps (SVG) from the factory position file |

**Two traces on the 3.3 V plane.** After the main routing pass, two connections had no room left
on the outer layers: VBAT from the battery connector (J13) and the screen line LCD_D3 (J11 to the
ESP32). They run on In1, the 3.3 V plane, which opens a gap around them. To redo it, run
`rotear.py` once more on the routed board with In1 temporarily set to `signal` in the layer list,
then set it back to `power`: Freerouting keeps what is routed and only adds the missing traces.
In2, the ground plane right under them, stays whole.

They need KiCad 10, Freerouting 2.x, Blender 5 and a clone of
[MMDVM_HS_Hat](https://github.com/mathisschmieder/MMDVM_HS_Hat) in `ref/`.

Renders, from this folder:

```sh
python3 modelos3d.py /path/to/KiCad/3dmodels          # writes ce-pocket-3d.kicad_pcb
kicad-cli pcb export glb -o pocket.glb --include-tracks --include-pads --include-zones \
  --include-silkscreen --include-soldermask --user-origin 142x120mm ce-pocket-3d.kicad_pcb
blender -b --python caixa_pocket.py -- caixa
TEMA=campo blender -b --python caixa_pocket.py -- caixa-campo
CAIXA=$PWD/caixa blender -b --python cena_pocket.py -- pocket.glb screen.png out 128 \
  hero frente lateral verso deitado explodida knob portas \
  placa-frente placa-verso zoom-radio zoom-esp32 zoom-energia zoom-frente planta-verso planta-frente
COR=clara CAIXA=$PWD/caixa blender -b --python cena_pocket.py -- pocket.glb screen.png out 128 hero frente verso
RES=50 ANIM=giro QUADROS=150 CAIXA=$PWD/caixa blender -b --python cena_pocket.py -- pocket.glb screen.png out 32
RES=50 ANIM=montagem QUADROS=150 CAIXA=$PWD/caixa blender -b --python cena_pocket.py -- pocket.glb screen.png out 32
blender -b --python mesa_pocket.py -- caixa out/ce-pocket-impressa-mesa.png 128
python3 arquitetura_img.py out out
```

`--user-origin` puts the board center at the origin; without it the board ends up
out of the picture. The animations come out as numbered PNG frames in
`out/anim-giro/` and `out/anim-montagem/`; `ffmpeg` turns them into MP4 and GIF.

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
