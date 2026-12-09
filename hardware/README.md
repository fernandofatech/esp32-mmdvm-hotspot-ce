# Hardware

Open boards for the ESP32 MMDVM Hotspot Community Edition. Each folder has the
KiCad files, the scripts that generate them, a fabrication package ready for
JLCPCB or PCBWay, and a README with ordering and assembly steps.

| Board | What it is | Layers | Size | License |
|---|---|---|---|---|
| [CE Base](ce-base/) | carrier for a LilyGO T-Display-S3 + MMDVM_HS modem, with knob and battery switch | 2 | 84 x 68 mm | CERN-OHL-S-2.0 |
| [CE Lite](ce-lite/) | the cheapest build: ESP32-S3 DevKit + 1.9" SPI screen + MMDVM_HS modem, through hole only | 2 | 98 x 74 mm | CERN-OHL-S-2.0 |
| [CE Max](ce-max/) | desk build with a 4" touch screen: YD-ESP32-S3 + 4" SPI touch module + MMDVM_HS modem, wired with jumpers, no custom board | none | case 122 x 86 x 40 mm | CERN-OHL-S-2.0 (case) |
| [CE Pocket](ce-pocket/) | everything on one board: ESP32-S3, modem, 1.9" screen, knob, buttons, LEDs, micro-SD, LiPo charger | 4 | 84 x 40 mm | CC BY-NC-SA 3.0 |

CE Base and CE Pocket run the T-Display-S3 firmware because they keep its pin
map. CE Lite and CE Max have their own firmware builds (`ce-lite`, `ce-max`), picked
in the web installer.

All four are **designs that have not been built yet**. If you order one,
please open an issue with photos and what worked or did not. Corrections are
welcome as pull requests: change the generator script, not the `.kicad_pcb`
by hand, so the next version keeps your fix.

The boards are made by the open source amateur radio community. They carry a
tribute to Gustavo, PU4BLA, whose videos taught a generation of hams to build
hotspots. Under the screen of the CE Pocket are the callsigns of the people who
made the project, and a thank you to every radio amateur who helped.
