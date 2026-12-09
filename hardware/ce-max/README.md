# CE Max

The desk build of the Community Edition, with a **4" touch screen**. It needs no
custom board at all: three ready-made modules are wired together with jumper
wires and go into a 3D printed case that stands on the desk.

![CE Max](img/ce-max-hero.jpg)

> **Status: design only.** The firmware builds (`pio run -e ce-max`) and the
> case follows the usual module sizes, but nobody has built one yet. The 4"
> panel and the touch driver have never run on hardware. If you build one,
> please open an issue with photos and what worked or did not.

## Modules

* **YD-ESP32-S3 N16R8** (16 MB flash, 8 MB octal PSRAM)
* the common red **4.0" SPI TFT 480x320 module, ST7796S with XPT2046 resistive
  touch** and an SD slot (the SD slot is not used)
* an **MMDVM_HS simplex modem** in Raspberry Pi Zero size
* a U.FL to SMA female bulkhead cable (about 10 cm) and a UHF antenna

The firmware keeps the 320x170 interface of the other builds and scales it
1.5x to the top 480x255 of the panel. The bottom 480x65 strip is a touch bar
with four buttons: `<`, `OK`, `>` and `MENU` (it becomes `Back` inside menus).
A tap on the upper area only wakes the screen, so a stray touch never picks a
menu item.

## Parts and cost

Rough prices in US dollars, checked on 9 December 2026. Marketplace prices
change every week, so check before you order.

| Part | Qty | Approx. (USD) |
|---|---|---|
| YD-ESP32-S3 N16R8 | 1 | 6 to 9 |
| 4.0" SPI 480x320 ST7796S + XPT2046 touch module | 1 | 10 to 15 |
| MMDVM_HS simplex hat, Pi Zero size | 1 | 15 to 30 |
| U.FL to SMA female bulkhead cable, ~10 cm | 1 | 1 to 2 |
| UHF antenna, SMA male | 1 | 2 to 4 |
| Female to female jumper wires, 20 cm (a strip of 40) | 1 | 1.50 |
| Screws: 4 x M3 x 8 (screen), 4 x M3 x 10 (back cover), 4 x M2.5 x 6 (modem) | | 1 |
| PETG, about 110 g | | 2.50 |
| **Total** | | **about 40 to 65** |

## Wiring

| Signal | ESP32 GPIO | Goes to |
|---|---|---|
| TFT SCK / SDI (MOSI) | 12 / 11 | screen |
| TFT CS / DC / RESET / LED | 10 / 9 / 8 / 14 | screen |
| Touch T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | screen (`T_` pins) |
| ESP32 UART TX / RX | 17 / 18 | modem pins 8 / 10 |
| Modem BOOT0 / RESET | 21 / 47 | modem pins 38 / 40 |
| 5V | 5V | modem pin 2, screen VCC |
| 3V3 | 3V3 | modem pin 1 |
| GND | GND | modem pin 6, screen GND |

Touch has its own wires and a bit-banged driver, so it never shares the
screen's SPI bus.

## Case

Three parts, no supports, in [`caixa/`](caixa/):

| File | Part | Print with |
|---|---|---|
| `frente.stl` | front frame and walls: screen window, screen posts, antenna hole on top, USB window on the right | face down |
| `traseira.stl` | back cover: ESP32 rails, modem standoffs, vents | outside face down |
| `pe.stl` | stand, tilted 15 degrees | base down |

PETG or ASA, 0.2 mm layers, 3 walls, 20% infill. Closed, the case is
122 x 86 x 40 mm.

Assembly:

1. Screw the screen to the four front posts (M3 x 8), glass to the window,
   header on the left.
2. Push the SMA bulkhead through the hole on top, from the inside, and tighten
   the nut.
3. Screw the modem to the back cover standoffs (M2.5 x 6), chips facing in,
   and plug the U.FL of the antenna cable.
4. Slide the ESP32 upside down between the rails, USB towards the side window.
5. Wire everything with the table above.
6. Close the back cover with four M3 x 10 screws, set the case in the stand and
   screw the antenna on. Never transmit without it.

The module sizes are at the top of `caixa_max.py`. If yours differ, change
them and regenerate the STLs with Blender:

```
blender -b --python caixa_max.py -- caixa
```

## Firmware

Pick **CE Max (4" touch)** in the web installer. On the serial console:

* `touch` prints raw touch readings for 5 s
* `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]` saves the
  calibration (`set touchcal default` resets it), `get touchcal` shows it
* `set flip 1` turns the picture (and the touch) upside down

If the background comes out white or the colours look like a negative, set
`CE_MAX_TFT_INVERT = true` in `src/boards/board_ce_max.h`. If the picture
shows noise, shorten the screen wires: the SPI bus runs at 40 MHz.

## Sources

| File | What it does |
|---|---|
| `caixa_max.py` | Blender script that generates the case STLs |
| `cena_max.py` | Blender scene for the renders on the website |

## License

The case is CERN-OHL-S-2.0. Made by the amateur radio community, in memory of
Gustavo, PU4BLA.
