---
description: "CE Max: the desk DMR hotspot with a 4\" touch screen. Ready-made modules only (YD-ESP32-S3, 4\" SPI touch screen and MMDVM_HS modem), wired with jumpers, in a 3D printed case. No board to have made."
image: assets/og/max-en.jpg
---

# CE Max: big screen, no board to have made

The **CE Max** is this community's desk hotspot: a **4" touch screen**, easier to read from across the
room and easy to use with a finger. You build it at home from **ready-made modules** only, joined with
plug-in wires (jumpers). There is no board to order and nothing to solder onto a board: only the
module headers, which sometimes come loose in the bag.

![CE Max standing on the desk, with the 4 inch screen and the antenna pointing up](../assets/max/hero.jpg)

!!! warning "Design only: nobody has built one yet"
    The firmware builds (`ce-max`) and the case was drawn around the module dimensions, but
    **no CE Max has been built yet**: the 4" screen and the touch have never run on hardware.
    If you build one, report back in an
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## What you get

| Front | Side |
|---|---|
| ![front, with the touch bar at the bottom](../assets/max/frente.jpg) | ![side, leaning back 15 degrees in the stand](../assets/max/lado.jpg) |
| ![back: vents and the cover screws](../assets/max/tras.jpg) | ![cover off: modem, ESP32 and the wires](../assets/max/dentro.jpg) |

![all the parts laid out](../assets/max/explodida.jpg)

- **4.0" touch screen**, 480 x 320, the common red module (ST7796S with XPT2046 resistive
  touch). The hotspot interface fills the top part, scaled up, and at the bottom there is a **touch
  bar** with four buttons: `<`, `OK`, `>` and `MENU`.
- **YD-ESP32-S3 N16R8**: the hotspot itself, with Wi-Fi, networks and the web dashboard.
- **MMDVM_HS simplex modem** in Raspberry Pi Zero size, the same one used in commercial hotspots.
- **Antenna on top**, on a panel SMA connector linked to the modem by a short cable.
- Runs from **USB**, on the right side: no battery.
- **122 x 86 x 40 mm** case in three printed parts, standing in a stand tilted 15°.

## What it costs

About **US$ 40 to 60**, almost all of it the modem and the screen, plus about US$ 5 for plastic and
screws. Prices change every week: check before you buy.

| Part | Qty | Approx. (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 MB flash, 8 MB PSRAM) | 1 | 6 to 9 |
| 4.0" SPI 480x320 screen, **ST7796S with XPT2046 touch** (the red one, with an SD reader) | 1 | 10 to 15 |
| MMDVM_HS simplex modem, Pi Zero size | 1 | 15 to 30 |
| U.FL to panel SMA female cable, about 10 cm | 1 | 1 to 2 |
| UHF antenna with SMA male | 1 | 2 to 4 |
| 20 cm female-female jumpers (a strip of 40) | 1 | 1.50 |
| Screws: 4 M3 x 8 (screen), 4 M3 x 10 (cover), 4 M2.5 x 6 (modem) | | 1 |
| About 110 g of PETG | | 2.50 |

## Connections

All with female-female jumpers. Follow the table and check twice before plugging in the USB.

| Signal | ESP32 GPIO | Goes to |
|---|---|---|
| Screen SCK / SDI (MOSI) | 12 / 11 | screen |
| Screen CS / DC / RESET / LED | 10 / 9 / 8 / 14 | screen |
| Touch T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | screen (`T_` pins) |
| ESP32 UART TX / RX | 17 / 18 | modem pins 8 / 10 |
| Modem BOOT0 / RESET | 21 / 47 | modem pins 38 / 40 |
| 5V | 5V | modem pin 2, and screen VCC |
| 3V3 | 3V3 | modem pin 1 |
| GND | GND | modem pin 6, and screen GND |

The touch has its own wires, separate from the screen ones. The screen's SD reader is not used.

## 1. Print the case

Three parts, **no supports**, in
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa):

| File | Part | Print |
|---|---|---|
| `frente.stl` | bezel and walls: screen window, posts, antenna hole, USB window | face down |
| `traseira.stl` | back cover: ESP32 rails, modem standoffs, vents | outside down |
| `pe.stl` | stand tilted 15° | base down |

PETG or ASA, 0.2 mm layers, 3 walls, 20% infill.

!!! tip "Measure your modules first"
    The case follows the most common dimensions: 105.4 x 68 mm screen with M3 holes 3.2 mm from the
    edges, 64 x 28 mm YD-ESP32-S3, 65 x 30 mm modem. If your module is different, the dimensions are
    at the top of `caixa_max.py`: change them and make the STLs again with Blender.

## 2. Put it together

1. Fix the **screen** to the four front posts with M3 x 8 screws, the glass facing the window and
   the pins on the left side.
2. Push the **panel SMA connector** through the hole on top, from inside out, and tighten the nut.
3. Fix the **modem** to the cover standoffs with M2.5 x 6 screws, chips facing in, and plug in the
   U.FL of the antenna cable.
4. Slide the **ESP32** upside down between the cover rails, with the USB toward the window.
5. Connect the **jumpers** following the table above.
6. Close the cover with four M3 x 10 screws and set the case in the stand. Screw the antenna on: never
   transmit without it.

## 3. Install the firmware

1. Open the [web installer](web-installer.md) in Chrome or Edge, choose **Community Edition** and the
   **CE Max (4" touch)** board, and click **Connect and install**.
2. The hotspot starts its own Wi-Fi network. Join it and finish the [first setup](setup.md).
3. Flash the modem firmware from the web page, under **System > Firmware > MMDVM Modem Firmware**, if
   your modem came without it or with an old version.

## 4. Calibrate the touch

Every touch screen leaves the factory a little different. If a touch lands on the wrong button,
calibrate it from the [serial console](console.md), with the USB cable plugged into the computer:

1. Type `touch`. For 5 seconds the hotspot shows the raw value of each touch and where it lands on
   the screen.
2. Touch near the four corners and write down the x and y values at the edges.
3. Save with `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. The default is
   `300 3800 300 3800 1 0 0`. Use `swap` 1 if moving your finger sideways changes y, and `invx`/`invy`
   1 if an axis is reversed.
4. `get touchcal` shows what is saved and `set touchcal default` goes back to the default.

A touch on the top part of the screen only wakes the screen: the controls live in the bottom bar, so
a stray touch doesn't pick anything in the menu. Holding `OK` for almost a second does the same as
holding the knob on the other versions.

!!! tip "If the picture looks wrong"
    - **White background or negative colours:** change `CE_MAX_TFT_INVERT` to `true` in
      `src/boards/board_ce_max.h` and build again.
    - **Picture upside down:** `set flip 1` in the console (the touch flips with it).
    - **Picture glitching or with streaks:** shorten the screen wires. That's 40 MHz going through jumpers.

## Test list

Report it in an issue, with photos:

- [ ] The installer flashes and the 4" screen shows the picture, with the right colours and the right
      way up.
- [ ] The touch bar responds: `<` and `>` change the screen, `OK` confirms, `MENU` opens the menu.
- [ ] The modem is detected and the radio talks to the hotspot.
- [ ] The modules fit in the case and the cover closes without pinching the wires.
- [ ] The USB cable goes in through the side window with the case in the stand.

## License

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) for the case. Made by the amateur radio
community, in memory of Gustavo, PU4BLA. The files and the scripts that make them are in
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
