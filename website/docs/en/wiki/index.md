---
description: "Which digital voice mode goes with which radio, and what the ESP32 MMDVM Hotspot CE does in each: DMR, C4FM (YSF and FCS), D-Star, P25, NXDN, M17 and C4FM > DMR."
---

# Which mode, which radio

This wiki has one page per voice mode of the hotspot. Each page tells the story of the mode in a few
lines, lists the radios and networks that speak it, says exactly what the hotspot does and does not do
in that mode, and walks you through the hotspot and the radio step by step. The short version of every
mode is in [Voice modes](../voice-modes.md); the server details are in [Networks](../networks.md).

## Start from your radio

The mode is decided by the radio you have. Find it in the first column:

| Your radio | Mode on the hotspot | Page |
|---|---|---|
| A DMR radio: AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| A Yaesu System Fusion radio (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (reflectors and FCS rooms) | [C4FM / YSF](c4fm.md) |
| The same Yaesu radio, but you want DMR talkgroups | C4FM > DMR | [Cross-modes](cross-modes.md) |
| An Icom D-STAR radio (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| A P25 radio (often a used public-safety radio) | P25 | [P25](p25.md) |
| An NXDN radio (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| An M17 radio (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Some radios speak more than one mode. Pick the mode you will use most: the hotspot runs **one mode at a
time** and does not scan between them. Switching takes about a second and needs no restart.

## The modes side by side

| Mode | Voice codec | Channel | Radio access code | Your identity on the network | Where you talk |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12.5 kHz, 2 time slots | Colour code (hotspot default 1), time slot 2 | DMR ID | Talkgroups (BrandMeister, TGIF, FreeDMR...) or an XLX module |
| C4FM | AMBE+2 (DN) or IMBE (VW) | 12.5 kHz | DG-ID 00 | Callsign | YSF reflectors, FCS rooms |
| D-STAR | AMBE | about 6 kHz (GMSK) | none (RPT1 / RPT2 fields) | Callsign | XLX, DCS, XRF reflectors |
| P25 phase 1 | IMBE | 12.5 kHz | NAC (hotspot default 293) | DMR ID | P25 reflectors (number = talkgroup) |
| NXDN | AMBE+2 | 6.25 kHz (NXDN 4800) | RAN (hotspot default 1) | NXDN ID | NXDN reflectors (number = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Callsign | M17 reflectors, modules A to Z |

The codec matters for one reason: two modes can be joined without a vocoder chip only when they use the
same codec. That is why a C4FM radio in **DN** can talk on DMR through the hotspot, and why VW cannot.
See [Cross-modes](cross-modes.md).

## What every mode has in common on this hotspot

* **Simplex, one frequency.** The radio receives and transmits on the hotspot frequency. The factory
  default is **434.000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` in `include/config.h`); change it in the
  first setup to a hotspot frequency that is allowed in your country and away from repeater inputs and
  satellites. All modes use that same frequency.
* **One place to choose the mode.** Push the knob → *Mode: ...*, the *Active mode* selector of the web
  dashboard, or `mode <name>` on the [serial console](../console.md).
* **The choice is kept** after a restart, and so is the reflector or talkgroup of each mode.
* **Low power is enough.** The radio sits next to the hotspot: use its lowest power level.

## Ready-made radio files

[Ready codeplugs](codeplugs.md) has files you can load into programming software (qdmr for many DMR
radios, the OpenGD77 CPS), and settings tables for the modes whose radios do not import a file.
