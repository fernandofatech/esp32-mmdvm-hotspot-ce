---
description: "D-STAR on the ESP32 MMDVM Hotspot CE: history, compatible Icom and Kenwood radios, XLX, DCS and XRF reflectors, UR commands, and step by step for the hotspot and for Icom radios in DR mode."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../assets/video/modos/dstar-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/modos/dstar-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Quick settings</p>
<div class="ce-quick__item"><span>Frequency</span><strong>434.000 MHz</strong><small>simplex, hotspot default</small></div>
<div class="ce-quick__item"><span>Radio access</span><strong>RPT1 · RPT2</strong><small>your call + B, your call + G</small></div>
<div class="ce-quick__item"><span>Your identity</span><strong>Callsign</strong><small>the one in Hotspot Config</small></div>
<div class="ce-quick__item"><span>Talk on</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ to talk</small></div>
</div>

## What it is { #what-it-is }

D-STAR (Digital Smart Technologies for Amateur Radio) is a digital voice and data standard made for
amateur radio. Voice is digital (DV mode, GMSK at 4800 bit/s) with the **AMBE** codec from DVSI.

**History.** The Japan Amateur Radio League (JARL) began the research in 1998, with funding from
Japan's Ministry of Posts and Telecommunications, and published the standard in 2001. It is an open
protocol: anyone may build radios for it. Icom shipped the first D-STAR radio, the IC-2200H, in 2004
and still makes most of them. Repeaters were linked to each other through reflectors (REF, with the
DPlus protocol), later joined by DCS, XRF (DExtra) and **XLX**, the reflector by LX3JL and LX1IQ that
also carries DMR, YSF and other modes. Kenwood also makes D-STAR handhelds: the TH-D74 and the TH-D75.

## Compatibility { #compatibility }

**Radios.**

| Radio family | Examples | Notes |
|---|---|---|
| Icom handhelds | ID-52A / ID-52A PLUS, ID-50A | DR mode with the repeater list, or manual call sign fields |
| Icom mobiles and base stations | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | Same DR mode as the handhelds |
| Kenwood | TH-D75 (and the older TH-D74) | D-STAR handhelds with DR mode; the menus differ from Icom's |
| Others | older Icom models | Anything that sends D-STAR DV voice on 70 cm works |

**Networks.**

| Reflector type | Protocol | On this hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Yes, for example `XLX123 B` |
| DCS | DCS (UDP 30051) | Yes, for example `DCS001 C` |
| XRF | DExtra (UDP 30001) | Yes, for example `XRF012 A` |
| REF | DPlus | **No**: REF accepts only gateways registered on the D-STAR network. Many REF reflectors are also reachable through an XLX or DCS reflector |

**What this hotspot does in D-STAR**

| Feature | Supported |
|---|---|
| Voice to and from XLX, DCS, XRF reflectors, modules A to Z | Yes |
| Link and unlink from the radio with UR commands | Yes (below) |
| Echo test and "which reflector?" from the radio | Yes (`       E`, `       I`) |
| Short reply on the radio after a command | Yes (can be turned off) |
| Slow data text from the radio shown on the screen | Yes |
| REF (DPlus) reflectors | No |
| Callsign routing through ircDDB (UR = a callsign) | No |
| GPS / DPRS and fast data | No |

!!! warning "Not tested on the air yet"
    The network side was tested (DCS and XRF links, calls from the reflector). Calls from a D-STAR
    radio, the UR commands and the echo test have not been tested on the air yet. If you try them,
    please tell us how it went in [Help](../help.md).

## Using it on the hotspot { #using-it-on-the-hotspot }

The D-STAR identity is your **callsign** (no ID number). It is the one in *Hotspot Config*.

**Choose the mode**

* Screen: push the knob → *Mode: ...* → *D-STAR*.
* Web page: *Modes → D-Star Mode* → *Make D-Star the active mode*, or the *Active mode* selector.
* Console: `mode dstar`.

**Link a reflector**

* Screen: push the knob → *D-Star reflectors*: *Favourites*, *XLX / DCS*, *XRF* or *Type an XLX
  number*, then turn to the module letter and push. *Add to favourites* keeps it; *Unlink* drops it.
* Web page: *D-Star Mode → Reflector*: choose the module at the top, search, push *Link*.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

The reflector lists (DCS and XRF, from Pi-Star) are downloaded the first time and kept for a week. The
saved reflector is linked again at each start.

**Settings** (*D-Star Mode → D-Star Settings*): the hotspot module (B by default), the suffix of the
replies (`INFO` by default), replies on or off, TX level (0 = the global one), *Link the saved reflector
at start*. Console: `dstar module C`.

## Setting up the radio { #setting-up-the-radio }

**Worked example.** Callsign `PA1ABC` (yours goes here), hotspot module B (the default), hotspot
frequency 434.000 MHz:

| Field | Value |
|---|---|
| Frequency | 434.000 MHz |
| Duplex | Off (simplex) |
| Mode | DV |
| MY | `PA1ABC` (your callsign) |
| RPT1 | `PA1ABC B` (the hotspot callsign, the module letter in the 8th place) |
| RPT2 | `PA1ABC G` (`G` in the 8th place: the gateway) |
| UR | `CQCQCQ` to talk on the linked reflector |
| Power | the lowest level |

The callsign is padded with spaces to 7 characters so the module letter lands in the 8th place
(`PA1ABC B` has one space, `PU2ABC B` too, `K1AB   B` three). The hotspot accepts any RPT1 and RPT2, but
with these values the radio behaves as it does with a Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (DR mode)

Icom radios use **DR mode** with a **repeater list**: DR only works for entries in the list.

1. Add the hotspot to the repeater list. On the radio the list is under *MENU → MEMORY → Repeater
   List* on the ID-52; in Icom's CS software it is the *Repeater List* page. The menu name varies;
   look for *Repeater List*.
2. Fill the entry: a name (for example *Hotspot*), the **call sign** `PA1ABC B` (your call, module in
   the 8th place), the **gateway call sign** `PA1ABC G`, the frequency **434.000 MHz**, duplex **OFF**.
   Some radios ask for the type first: choose the DV repeater type, so the gateway field is shown.
3. Press **DR**. Set **FROM** (the access repeater) to *Hotspot*.
4. Set **TO** to the local CQ / *Use Reflector* entry (UR = `CQCQCQ`) to talk on the reflector the
   hotspot has linked.
5. Key up. The hotspot screen shows your callsign, the reflector and RX.

On the Kenwood TH-D74 / TH-D75 the idea is the same (repeater list, FROM, TO); the names are Kenwood's.

### Without DR mode

Most D-STAR radios also let you type the four call sign fields (MY, UR, RPT1, RPT2) for a DV channel.
Use the table above. The menu name varies; look for *Call Sign*.

### Commands from the radio (UR field)

Put the command in UR, key up for a second and release. The hotspot runs it, never sends it to the
reflector, and answers with a short transmission whose text shows the result:

| UR | Does |
|---|---|
| `XLX123BL` | link XLX123 module B (reflector, module, `L`); also `DCS001CL`, `XRF012AL` |
| `       U` | unlink (7 spaces, then `U`) |
| `       I` | tell which reflector is linked |
| `       E` | echo test: what you say is played back when you release |

Set UR back to `CQCQCQ` to talk. On Icom radios the TO list can hold these as *Reflector* commands
(*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater Information*); the menu name varies.

## Ready codeplug { #ready-codeplug }

Icom radios import repeater lists as CSV, but the columns change between models and we could not
confirm one layout, so there is no file here yet. Add the one hotspot entry by hand with the table
above (see also [Ready codeplugs](codeplugs.md#other-modes)).

## Go deeper { #go-deeper }

* [JARL D-STAR standard](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (PDF, English).
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): radios and how D-STAR works.
* [xlxd](https://github.com/LX3JL/xlxd): the XLX reflector.
* [DStarGateway](https://github.com/g4klx/DStarGateway) and [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  by G4KLX, the reference this firmware follows.
* [Pi-Star](https://www.pistar.uk/): the source of the DCS and XRF reflector lists used by the hotspot.
* On this site: [Networks: D-Star](../networks.md#d-star), [Voice modes](../voice-modes.md).
