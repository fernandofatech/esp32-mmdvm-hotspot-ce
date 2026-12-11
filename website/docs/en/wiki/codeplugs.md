---
description: "Example codeplugs and settings for using a DMR, C4FM, D-Star, P25, NXDN or M17 radio with the ESP32 MMDVM Hotspot CE: qdmr YAML, OpenGD77 CPS CSV and settings tables."
---

# Ready codeplugs

!!! warning "Examples: check before writing to your radio"
    These files are starting points, not finished codeplugs. Open them in the programming software,
    check every value (frequency, colour code, your ID) and only then write them to the radio. Keep a
    backup of the codeplug that is in your radio now.

Every file uses the hotspot's **factory defaults**: **434.000 MHz** simplex, **colour code 1**, **time
slot 2**. If you changed the frequency or the colour code in the hotspot setup, change them in the file
too (knob menu → *Radio setup* shows the values the radio needs). Replace the placeholders
**1234567** (DMR ID) and **N0CALL** (callsign) with your own.

## DMR { #dmr }

All DMR files contain the same channels, all on the hotspot frequency, TS2, colour code 1:

| Channel | Transmit contact | What it is for |
|---|---|---|
| HS TG91 World | TG 91, group call | BrandMeister worldwide |
| HS TG724 Brazil | TG 724, group call | BrandMeister Brazil (replace it with your country's TG) |
| HS TG9 Local | TG 9, group call | Local: stays on the hotspot |
| HS XLX TG6 | TG 6, group call | An [XLX reflector](dmr.md#xlx) as the DMR network |
| HS Parrot 9990 | 9990, private call | BrandMeister Parrot: plays back what you say |
| HS Unlink 4000 | 4000, private call | Drops the dynamic talkgroups |

The receive group list *Hotspot RX* holds TG 9, 91, 724 and 6, so you hear all of them on any of the
channels. All channels use the lowest power level: the radio is next to the hotspot.

You do not need a channel per talkgroup: the hotspot can link any talkgroup for you from the knob menu
(see [Talkgroups](../talkgroups.md)), and you talk on the one channel.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 and more) { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) is a free programming program for Linux, Windows and macOS that
writes one codeplug format to many radios: AnyTone AT-D878UV, AT-D868UVE, AT-D578UV, AT-D168UV, TYT
MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity GD-77, GD-73, Baofeng RD-5R
and DM-32UV, BTECH DMR-6x2 and radios with the OpenGD77 or OpenUV380 firmware (the full list is in the
qdmr README).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Open qdmr, *File → Open*, choose the file.
2. In *Radio IDs*, change `1234567` / `N0CALL` to your DMR ID and callsign.
3. Check the frequency and colour code of the six channels.
4. *Device → Write codeplug*: qdmr detects the radio and adds the radio specific settings that are
   not in the file.

The file was checked against the qdmr manual (codeplug format, version 0.14.0 of the format) and its
example files. Radios with limits (channel name length, number of zones) are handled by qdmr when it
writes.

### OpenGD77 CPS (CSV) { #opengd77 }

The OpenGD77 CPS imports and exports a codeplug as four CSV files. These files follow the columns the
CPS reads (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`):

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(the four files in one zip), or one by one:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Read the codeplug from the radio in the OpenGD77 CPS and save it (your backup).
2. Unzip the four files into one empty folder.
3. Use the CPS CSV menu. **Import** replaces all channels, contacts, TG lists and zones with the ones
   in the folder; **Append** adds them to what you have. The menu wording varies between CPS versions:
   look for *CSV*.
4. Your DMR ID and callsign are in the CPS general settings, not in the CSV files.
5. Write the codeplug to the radio.

### AnyTone CPS and TYT CPS

The CSV layouts of the AnyTone and TYT programming software change between CPS versions and radio
models, and we could not confirm one layout that imports everywhere, so there is no CSV for them here.
Use qdmr (it writes AnyTone and TYT radios directly), or type the six channels by hand from the table
above: it takes a few minutes. The step by step for each radio is on the [DMR page](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN and M17 { #other-modes }

These radios are usually set up on the radio itself, or their programming software has no import
format we could check. Program one channel with these values:

| Mode | Frequency | Mode on the radio | Access code | Other fields |
|---|---|---|---|---|
| C4FM | 434.000 MHz simplex | DN (digital narrow) | DG-ID 00 (TX and RX) | none; Wires-X not used. See [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434.000 MHz simplex (duplex off) | DV, DR mode | none | MY = your call, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. See [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434.000 MHz simplex | P25 conventional (phase 1) | NAC 293 | Talkgroup = the P25 reflector number, unit ID = your DMR ID. See [P25](p25.md#setting-up-the-radio) |
| NXDN | 434.000 MHz simplex | NXDN 4800 (6.25 kHz) conventional | RAN 1 | Group call to the NXDN reflector number, your NXDN ID. See [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434.000 MHz simplex | M17 | CAN 0 | Source = your callsign, destination `ALL`. See [M17](m17.md#setting-up-the-radio) |

`CALL` stands for the hotspot callsign, padded with spaces so the module letter is the 8th character.

## Found a mistake?

If a file did not import into your software, or a radio needed something else, tell us in
[Help](../help.md) with the radio model and the software version. Corrections are welcome.
