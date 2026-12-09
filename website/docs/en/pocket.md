---
description: "CE Pocket: a complete DMR hotspot on one 84 x 40 mm board. ESP32-S3, MMDVM_HS modem (ADF7021 + STM32), 1.9\" colour screen, knob, LEDs, speaker, micro-SD, battery and USB-C. Gerbers, BOM and 3D printed case included."
image: assets/og/pocket-en.jpg
---

# CE Pocket: build the board

The **CE Pocket** is an open hotspot board made by this community: ESP32-S3, MMDVM_HS modem, 1.9"
colour screen, a knob, LEDs, a speaker, micro-SD, battery and USB-C, all on **one board of 84 x 40 mm**. The
factory solders every part. You plug in the screen, close the 3D printed case and install the
firmware from this site.

![CE Pocket standing on the desk, in its 3D printed case](../assets/pocket/hero.jpg)

!!! warning "Prototype: no board has been built yet"
    The design passes every automatic check (DRC: 0 errors, 0 unconnected pads), but **nobody has
    built one yet**. The first boards are a test. Order the smallest batch (5 boards), build one,
    follow the [test checklist](#7-test-checklist) and report what you find in an
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues). Ordering many boards
    for a group is for **after** a prototype works.

**Download the whole guide as a PDF:**
[English](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-build-guide-en.pdf) ·
[Português](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-guia-de-montagem-pt.pdf)

## Video: the story and the design

About five minutes, narrated by PU2TQF: why the board exists, how it works inside and why every part is where it is.

<video controls preload="none" poster="../assets/video/pocket-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/pocket-en.mp4"></video>

## What you get

| Front | Back |
|---|---|
| ![front](../assets/pocket/frente.jpg) | ![back, with the vents underneath](../assets/pocket/verso.jpg) |
| ![knob and the two round buttons](../assets/pocket/knob.jpg) | ![antenna and USB-C on the top edge](../assets/pocket/portas.jpg) |
| ![side](../assets/pocket/lateral.jpg) | ![Qwiic expansion port at the back](../assets/pocket/expansao.jpg) |

There is also the **Field theme**, inspired by handheld field radios: ribbed grips on the sides,
corner bumpers, a name plate and a speaker grille at the back. It comes in one colour or
multicolour (olive, black and sand), see [Field theme](#field-theme):

| Field theme | Field theme, back |
|---|---|
| ![field theme](../assets/pocket/campo-hero.jpg) | ![field theme, back](../assets/pocket/campo-verso.jpg) |

Printed in clear PETG it shows the board, like the acrylic cases of the commercial hotspots:

| Clear PETG | Clear PETG, back |
|---|---|
| ![clear case](../assets/pocket/clara-hero.jpg) | ![clear case, back](../assets/pocket/clara-verso.jpg) |

- **ESP32-S3-WROOM-1 N16R8** (16 MB flash, 8 MB PSRAM): runs this firmware.
- **MMDVM_HS modem**: ADF7021 + STM32F103 + 14.7456 MHz TCXO. The RF part is the proven
  MMDVM_HS_Hat r2.0 copper, not redrawn. UHF, simplex.
- **1.9" 170 x 320 colour screen**, the same panel as the LilyGO T-Display-S3.
- **Knob** that turns and pushes, **SCREEN** and **RESET** buttons.
- **10 LEDs on the top edge**, shining upwards, away from the screen: **TX** and **RX** (from the
  modem), **NET** (connected to the network, BrandMeister or another), **WIFI**, **AUX**, a 4-dot
  **LEVEL** bar (signal, BER or battery) and **CHG** (charging), next to the USB-C.
- **Speaker** behind the grille, with a 2.5 W amplifier: beeps, voice prompts and, later, listening
  to the network like a radio (see [Sound](#sound)).
- **USB-C** on the top edge, opposite the antenna: it charges standing on the desk. Also used for
  firmware and the serial console.
- **LiPo battery** inside (603450, about 1000 mAh), charged at 300 mA, with an **on/off switch**.
- **micro-SD** inside the case, for logs, lists and the user database.
- **Qwiic/STEMMA QT expansion port** (I2C) at the back, plus GPIO pads, so the community can grow
  the board. See [Expansion](#expansion-qwiic-and-gpio).
- The same pin map as the T-Display-S3, so **the Community Edition firmware runs on it unchanged**.

![exploded view: lid, knob cap, board, battery, base](../assets/pocket/explodida.jpg)

## Where everything is

![front of the board](../assets/pocket/mapa-frente.svg)

![back of the board](../assets/pocket/mapa-verso.svg)


## Look inside

Everything that does the work is on the back of the board. Each block is numbered:

![architecture of the back of the board](../assets/pocket/arquitetura-verso-en.jpg)

![architecture of the front of the board](../assets/pocket/arquitetura-frente-en.jpg)

| | |
|---|---|
| ![UHF radio and modem: ADF7021, STM32, TCXO](../assets/pocket/zoom-radio.jpg) | ![ESP32-S3 module](../assets/pocket/zoom-esp32.jpg) |
| ![USB-C, charger, 3.3 V and micro-SD](../assets/pocket/zoom-energia.jpg) | ![front: knob, LEDs, buttons](../assets/pocket/zoom-frente.jpg) |
| ![the whole board, front](../assets/pocket/placa-frente.jpg) | ![the whole board, back](../assets/pocket/placa-verso.jpg) |

## Expansion: Qwiic and GPIO

The board is made to grow. At the back, under the knob, there is a **Qwiic / STEMMA QT** connector
(JST SH 1 mm, 4 pins, I2C at 3.3 V), the SparkFun and Adafruit standard, with a window in the case.
**Grove** and **M5Stack** (Port A) modules plug in with a Qwiic-to-Grove cable. Next to it, two
solder pads for those who want to go further.

| Where | Signal | ESP32-S3 GPIO |
|---|---|---|
| Qwiic, pin 1 | GND | |
| Qwiic, pin 2 | 3.3 V (up to about 200 mA) | |
| Qwiic, pin 3 | SDA (4.7k pull-up on the board) | GPIO 16 |
| Qwiic, pin 4 | SCL (4.7k pull-up on the board) | GPIO 21 |
| pad **G3** | free input/output (also ADC) | GPIO 3 |
| pad **VSYS** | battery or USB, 3.5 to 5 V, before the switch | |

![Qwiic expansion port at the back of the case](../assets/pocket/expansao.jpg)

The same I2C bus also carries the board's LED expander, at address **0x24**: avoid modules at that
address. The firmware does not use the port yet: it is there for the community. **Ideas** for what to plug in:

- **Temperature and humidity sensor** (SHT31, BME280): weather on the screen, and a warning if the
  hotspot gets hot in a car.
- **GPS** (Qwiic u-blox modules): correct time without internet, and a position to send over DMR/APRS.
- **RTC clock** (DS3231): keeps the time while the hotspot is off.
- **Second OLED screen** (SSD1306 Qwiic): last heard on an extra little screen, or a signal panel.
- **Current meter** (INA219): real battery draw and a true time-remaining figure.
- **Accelerometer** (LIS3DH, MPU6050): turns the screen by itself depending on how the unit sits.
- **Port expander** (PCF8574, MCP23017): more buttons, LEDs or a relay.
- **I2C keyboard** (the M5Stack CardKB): type callsigns and talkgroups without a phone.
- **Buzzer or LED on G3**: a beep when someone calls, or a bright "on air" light.
- **Extra button on G3**: a shortcut to your favourite talkgroup.

Got something working? Send a [pull request](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls)
or tell us in an [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues): the idea
is to make it a firmware option for everyone.

## The LEDs

| LED | Colour | What it shows |
|---|---|---|
| TX | red | the hotspot transmitting to your radio |
| RX | green | the hotspot receiving your radio |
| NET | green | connected to the network server (BrandMeister, TGIF, XLX...) |
| WIFI | blue | connected to Wi-Fi |
| AUX | yellow | free for the firmware (private call, mode, alert) |
| LEVEL 1 to 4 | green, green, yellow, red | level bar: radio signal, BER or battery |
| CHG | red | battery charging |

TX, RX and CHG work on their own (they are wired to the modem and the charger). NET, WIFI, AUX and
LEVEL go through an I2C expander (TCA9534, address 0x24) and need firmware support: that is planned
for the next release. They all shine upwards through small windows in the top edge of the case, so
you see them from across the room without them blinking in front of the screen.

## Sound

Behind the grille at the back there is room for a **20 x 15 mm rectangular speaker** (up to 4 mm
tall, 8 Ω), driven by a **PAM8302A** 2.5 W amplifier. The ESP32 sends the audio on GPIO 15, and the
expander turns the amplifier on only when there is sound, to save battery.

- **Doable in firmware right away:** a beep when someone calls, a warning when the network drops,
  and recorded voice prompts ("connected", "talkgroup 724").
- **Listening to the network like a radio**, for example your group's talkgroup without turning on
  the handheld: the ESP32 then has to decode the digital voice. **M17** uses Codec2, which is open,
  and is the simplest path. **DMR, YSF, D-Star and NXDN** use the AMBE vocoder, which is
  proprietary: decoding it in software runs into licensing and patent questions, and everyone has to
  weigh that for their own country. The hardware is ready for whoever wants to experiment.

How the parts come together, and a full turn:

<video src="../assets/pocket/montagem.mp4" controls muted loop playsinline width="100%"></video>

<video src="../assets/pocket/giro.mp4" controls muted loop playsinline width="100%"></video>

## What you need

### From the factory (one order)

The bare board with every part soldered on both sides. The files are in the repository:

| File | What it is for |
|---|---|
| [`ce-pocket-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-gerbers.zip) | the board itself (upload this first) |
| [`bom-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-jlcpcb.csv) + [`posicao-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-jlcpcb.csv) | parts list and positions for **JLCPCB** |
| [`bom-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-pcbway.csv) + [`posicao-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-pcbway.csv) | parts list (with manufacturer part numbers) and positions for **PCBWay** |
| [`ce-pocket-montagem-frente.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-frente.pdf), [`-verso.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-verso.pdf) | assembly drawings, to check part orientation |

Or download everything at once:
[`ce-pocket-v0.2-kit.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-v0.2-kit.zip)
(factory files, case STL files and this guide in PDF).

### Parts you buy separately

| Qty | Part | What to look for |
|---|---|---|
| 1 | **1.9" TFT screen** | 170 x 320, ST7789, **8-bit parallel**, **30-pin 0.5 mm flat cable**: the T-Display-S3 panel. PCBWay can source it for you (it is the last line of their BOM). Search: "1.9 inch TFT ST7789 170x320 30 pin". |
| 1 | **LiPo battery** | 3.7 V, **603450** (50 x 34 x 6 mm) or smaller, **with protection circuit**, plug **Molex PicoBlade 1.25 mm, 2 pins** (the T-Display-S3 battery plug). Search: "603450 lipo 1.25mm". |
| 1 | **UHF antenna** | SMA **male**, 430-440 MHz, **straight, 4 to 5 cm, no hinge** (a "stubby" for pocket hotspots and handhelds). It stands straight up when the hotspot stands on the desk. |
| 1 | **micro-SD card** | Optional. Up to 32 GB, formatted FAT32. It stays inside the case. |
| 1 | **Speaker** | Optional. Rectangular 20 x 15 mm, up to 4 mm tall, 8 Ω, 0.5 to 1 W, with wires. |
| 1 | **Qwiic cable** | Optional, only for the expansion port. Qwiic-to-Qwiic, or Qwiic-to-Grove for Grove/M5Stack modules. |
| 2 | **M2 x 12 self-tapping screws** | They close the case. |
| 1 | **Foam pad, 3.5 mm** | Under the battery. Double-sided foam tape works. |
| 1 | **Thin double-sided tape** | To fix the screen on the board. |
| 4 | **Silicone feet, 5 mm** | Optional. |
| about 30 g | **PETG or ASA filament** | For the case. Not PLA: it softens in a hot car. |

Tools: a multimeter (to check the battery polarity), a small Phillips screwdriver, a 3D printer
(or a friend with one, or a printing service), a computer with Chrome or Edge and a **USB-C data
cable**.

## Buying everything, step by step

Everything below costs much less in one go. The links are searches, so you pick the seller with
good reviews and shipping to your country. Check the details in [What you need](#what-you-need)
before paying.

1. **The board, assembled** (one order, about 2 to 4 weeks with shipping):
   [JLCPCB quote](https://cart.jlcpcb.com/quote) or
   [PCBWay assembly](https://www.pcbway.com/pcb-assembly.html). Step by step in
   [1. Order the board](#1-order-the-board).
2. **The screen**, if the factory does not send it:
   [1.9" TFT ST7789 170x320, 30 pins](https://www.aliexpress.com/w/wholesale-1.9-inch-tft-st7789-170x320-30pin.html).
   It must be the 8-bit parallel one with the 30-pin flat cable, not the SPI one with 8 pins.
3. **The battery**: [603450 LiPo with a 1.25 mm plug](https://www.aliexpress.com/w/wholesale-603450-lipo-battery-1.25mm.html).
   With protection circuit. Smaller ones (502540, 503035) fit too.
4. **The antenna**: [straight SMA male UHF stubby](https://www.aliexpress.com/w/wholesale-sma-male-433mhz-stubby-antenna.html).
   SMA **male** (pin in the middle), 433 MHz, 4 to 5 cm, no hinge.
5. **Screws and feet**: [M2 x 12 self-tapping screws](https://www.aliexpress.com/w/wholesale-m2x12-self-tapping-screw.html),
   [5 mm silicone feet](https://www.aliexpress.com/w/wholesale-silicone-bumper-feet-5mm.html).
6. **Tapes**: [3 mm double-sided foam tape](https://www.aliexpress.com/w/wholesale-double-sided-foam-tape-3mm.html) for the battery
   and [thin double-sided tape](https://www.aliexpress.com/w/wholesale-double-sided-tape-thin-strong.html) for the screen.
7. **micro-SD** (optional): any [micro-SD card](https://www.aliexpress.com/w/wholesale-micro-sd-card-32gb.html) up to 32 GB.
8. **The case**: print it yourself in [PETG](https://www.aliexpress.com/w/wholesale-petg-filament-1.75mm.html) (dark grey or clear; for the
   Field theme, olive green, black and sand), or order the STL files from a printing service, for example
   [JLC3DP](https://jlcpcb.com/3d-printing) in nylon (MJF), in the same cart as the board.
9. **Speaker** (optional): [2015 8 ohm speaker](https://www.aliexpress.com/w/wholesale-speaker-2015-8ohm.html)
   (20 x 15 mm, up to 4 mm tall, with wires).
10. **Expansion** (optional): a [Qwiic cable](https://www.aliexpress.com/w/wholesale-qwiic-cable.html) or a
   [Qwiic-to-Grove cable](https://www.aliexpress.com/w/wholesale-qwiic-to-grove-cable.html), and the module you want.
11. **Tools you may not have**: a [USB-C data cable](https://www.aliexpress.com/w/wholesale-usb-c-data-cable.html), a cheap
   [multimeter](https://www.aliexpress.com/w/wholesale-digital-multimeter.html) for the battery polarity, and, only if the modem does
   not flash from the web page, an [ST-Link V2](https://www.aliexpress.com/w/wholesale-st-link-v2.html).

## 1. Order the board

You order online, upload the files above and pay at the end. Both factories need an account.

### JLCPCB

1. On [jlcpcb.com](https://jlcpcb.com), **Order now** and upload `ce-pocket-gerbers.zip`.
2. Board options:
    - **Layers: 4**, thickness **1.6 mm**.
    - Surface finish: **ENIG** (the QFN radio chip and the 0.5 mm screen connector solder much
      better on it).
    - Quantity: **5** for the first prototype.
    - Leave the other options at their defaults.
3. Turn on **PCB Assembly**:
    - Type: **Standard**.
    - Side: **Both sides** (the knob, buttons and LEDs are on the front, everything else on the
      back). Accept the through-hole soldering step for the knob.
    - Quantity to assemble: 2 is enough for a first test.
4. Upload `bom-jlcpcb.csv` and `posicao-jlcpcb.csv`.
5. On the parts screen, check every line. The LCSC numbers are common parts, but stock changes.
   **Lines without an LCSC number need a manual match**: the small RF capacitors and inductors of the
   modem, the screen connector, the battery connector and the micro-SD socket. Use the value and
   package of the line, and the manufacturer part number from `bom-pcbway.csv`.
6. On the placement preview, check the rotation of **U1** (ADF7021), **U2** (STM32), **U10**
   (ESP32), **J11**, **J12** and the three LEDs against the [assembly drawings](#from-the-factory-one-order).
   Bottom-side rotations and LED polarity are the usual mistakes.

### PCBWay

1. On [pcbway.com](https://www.pcbway.com), **PCB Instant Quote** → **PCB Assembly**, upload
   `ce-pocket-gerbers.zip`: 4 layers, 1.6 mm, ENIG.
2. Send `bom-pcbway.csv` and `posicao-pcbway.csv`. This BOM has a manufacturer part number on
   every line.
3. In the notes, write: *"Assemble both sides. LCD1 (last BOM line) is not soldered: please source
   it and ship it loose with the boards."*
4. PCBWay reviews the files and sends you a quote before you pay.

## 2. Print the case

Four parts (print the button twice), **no supports**, files in
[`hardware/ce-pocket/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa):

![the parts on the print bed](../assets/pocket/mesa.jpg)

| File | Part | Lay it |
|---|---|---|
| `tampa.stl` | lid: screen window, button holes, LED windows on the top edge, LED names | face down |
| `fundo.stl` | base: battery and speaker cradles, screw posts, vent grille and the Qwiic window | floor on the bed |
| `capa-knob.stl` | knob cap | upside down |
| `botao.stl` | SCREEN/RESET button, **print 2** | flange on the bed, top up |

- **PETG or ASA**, 0.2 mm layers, 3 to 4 walls, 20% infill, 0.4 mm nozzle.
- The buttons are small: print both together, or with another part, so each layer has time to cool.
- If an opening is tight, open it with a drill bit. Never force the board in.

Closed, the case measures **88 x 44 x 17 mm** (21 mm at the knob). The only openings are the ones in
use: SMA, USB-C and the LED windows on top, the switch on the right side, the knob and buttons on the front, and the
vents and the Qwiic port at the back. The micro-SD stays inside: open the case to swap the card.

### Field theme

The same case looking like a handheld field radio, in
[`hardware/ce-pocket/caixa-campo/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa-campo).
Same parts, same assembly.

| Field theme | Back | Controls |
|---|---|---|
| ![field theme](../assets/pocket/campo-hero.jpg) | ![grille and corner bumpers](../assets/pocket/campo-verso.jpg) | ![black control panel](../assets/pocket/campo-knob.jpg) |

- **One colour:** print `tampa.stl`, `fundo.stl`, `capa-knob.stl` and `botao.stl` from that folder,
  just like the plain case. Olive green looks good.
- **Multicolour** (AMS, MMU or filament change): open `ce-pocket-campo-multicor.3mf`. When the slicer
  asks whether to load the parts as one object, say **yes**, then pick the filament per part:
  **corpo** (body) in olive green, **preto** (black) for the bumpers, grips, control panel, screen
  bezel and back grille, **areia** (sand) for the name plate. Knob cap and buttons in black.
- The coloured parts of the lid are inlaid in the face (0.6 mm): with the lid face down, the colour
  changes only happen in the first layers. The parts also come as separate STL files
  (`tampa-corpo`, `tampa-preto`, `tampa-areia`, `fundo-corpo`, `fundo-preto`).

## 3. Put it together

| Battery in the base | Board on top | Lid closed |
|---|---|---|
| ![battery on its foam in the base](../assets/pocket/passo1.jpg) | ![board on top, battery plugged in](../assets/pocket/passo2.jpg) | ![lid closed, knob on](../assets/pocket/passo3.jpg) |

1. **Screen.** Pass the screen's flat cable through the slot on the left edge of the board. On the
   back, lift the latch of **J11**, slide the cable in with the **contacts facing the board**, and
   press the latch down. Fix the panel on the front with thin double-sided tape, inside the marked
   outline. Under it are printed the callsigns of the people who made the project.
2. **Battery polarity. Do not skip this.** With a multimeter, check the battery plug: **pin 1, marked
   `+` next to J13, must be positive.** Many cheap batteries come with the wires the other way
   round, and a reversed battery destroys the charger. If yours is reversed, swap the two crimp
   pins in the plug (lift the small plastic tabs with a needle).
3. **Battery in the base.** Stick the foam pad in the cradle of the base and lay the battery on it,
   wires towards the plug. Slide the switch on the right edge to **OFF**.
4. **Speaker** (optional): solder its wires to the **SPK+** and **SPK-** pads on the back of the
   board, near the micro-SD, and set the speaker in its cradle in the base, cloth side towards the
   grille. Run the wires along the bottom edge, next to the battery.
5. **Board on top**, screen up, and plug the battery into **J13**.
6. **Buttons.** Drop the two buttons into the lid holes from the inside, flange down. Hold them
   with a finger while you turn the lid over.
7. **Lid.** Press it on: it locks into the step of the base. Put the two **M2 x 12** screws in from
   below, through the board, into the lid. Snug, not tight.
8. **Knob.** Put the knob cap over the encoder, fix it with the encoder's own M7 nut and washer, and
   push the knob on.
9. Screw on the **antenna**. Never transmit without one.

## 4. Install the firmware

1. Plug in **USB-C** (the switch can stay OFF: USB powers the board and charges the battery). The
   **CHG** LED lights while the battery charges.
2. Open the [web installer](web-installer.md) in Chrome or Edge, choose **Community Edition** and
   **TFT pocket hotspot (T-Display-S3)**, and click **Connect and install**. The board shows up as a
   USB serial port.
3. The hotspot starts its own Wi-Fi network. Connect to it and finish the [first setup](setup.md):
   callsign, DMR ID, network, frequency, and your home Wi-Fi.
4. In the setup, as **board**, choose **1.9" TFT hotspot (commercial board)**: it uses the same knob
   pins as the Pocket (A = GPIO 2, B = GPIO 1).
5. If the picture is upside down, type `set flip 1` (or `set flip 0`) in the
   [serial console](console.md). It turns at once and is saved.

## 5. Install the modem firmware

The STM32 of the modem comes blank from the factory. The hotspot can program it by itself, through
the BOOT0 and NRST lines wired to the ESP32. No programmer needed.

1. On the hotspot's web page, open **System > Firmware**.
2. In **MMDVM Modem Firmware**, choose **Single MMDVM Modem v1.6.1** (this is
   `mmdvm_hs_hat_fw.bin` by CA6JAU, built for the MMDVM_HS_Hat with the 14.7456 MHz TCXO, which is
   what the Pocket has).
3. Click **Download & Flash**, wait for 100%, then reboot.
4. **System > Modem** should now show the modem version.

If the web flashing fails on a blank chip, use an ST-Link on the **SWD pads** on the front, right of
the knob (1 = 3V3, SWDIO, SWCLK, NRST, GND), and write the same `mmdvm_hs_hat_fw.bin` at address
`0x08000000`. Then report it in an issue: it means the automatic path needs a fix.

## 6. Final settings

- **micro-SD:** it is **off by default**. Turn it on in **System > Hardware > SD Card** and save.
  The socket is on the back of the board, at the bottom edge: put the card in before closing the case
  (push until it clicks, and again to release it).
- **Frequency offset:** calibrate as on any MMDVM_HS hotspot. Watch the BER on the
  [diagnostics page](diagnostics.md) while you talk with the radio close by, and move the RX offset
  until it is as low as possible.
- **Battery:** charging takes about 4 hours. Do not charge it in the sun or in a closed car. On USB
  all day, leave the battery out.

## 7. Test checklist

Please check these on the first boards and post the results in an issue, with photos:

- [ ] Before the first power-up, no short between **3V3** and **GND** (multimeter, continuity).
- [ ] With USB: 3.3 V on the SWD pad 1, CHG LED lit with a battery, off or flickering without.
- [ ] The board shows up on USB and the web installer flashes it.
- [ ] The screen shows the picture, the right way round (or after `set flip`).
- [ ] Knob: turning changes the screen, push opens the menu. SCREEN and RESET work.
- [ ] Wi-Fi connects and the web page opens.
- [ ] The modem firmware flashes from the web page and the modem version shows up.
- [ ] TX and RX LEDs light; your radio hears the hotspot and the hotspot hears your radio.
- [ ] The LED light shows through the small windows on the top edge.
- [ ] BER below 1% after calibration.
- [ ] Battery: it runs on battery with USB out, the switch turns it off, and it charges.
- [ ] micro-SD mounts after turning it on.
- [ ] The loose buttons spring back and do not stick.
- [ ] Qwiic: 3.3 V between pins 2 and 1 of the connector, with the board on.
- [ ] After 30 minutes on the air, nothing is too hot to touch.

## Troubleshooting

| What you see | Check |
|---|---|
| Nothing lights, no USB | USB-C cable for charging only (use a data cable); solder bridges on USB-C (J12) or the ESP32 (U10). |
| Screen white or black | Flat cable not fully in J11, latch open, or contacts facing the wrong way. |
| Picture upside down | `set flip 1` in the serial console. |
| Knob does nothing | Board in the setup must be **1.9" TFT hotspot (commercial board)**. |
| "Modem not detected" | Flash the modem firmware (step 5). Then check U2 and the 14.7456 MHz TCXO (X1). |
| Radio does not hear it | Antenna on? Frequency and colour code the same on both? Then the RX/TX offset. |
| CHG LED off with battery | Battery polarity, protection circuit tripped (charge it once on USB), switch position does not matter for charging. |

Anything else: [open an issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)
with photos of both sides of the board.

## Licence

The modem part comes from the MMDVM_HS_Hat r2.0 by Mathis Schmieder and contributors, under
[CC BY-NC-SA 3.0](https://creativecommons.org/licenses/by-nc-sa/3.0/). The CE Pocket is a derived
work under the **same licence**: build it for yourself and your friends, share it and change it,
but **do not sell it for profit**.

The design files, the scripts that make them and the full technical notes are in
[`hardware/ce-pocket`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket).
