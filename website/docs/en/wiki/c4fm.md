---
description: "Yaesu System Fusion (C4FM) on the ESP32 MMDVM Hotspot CE: history, compatible Yaesu radios, YSF reflectors and FCS rooms, what is not supported (Wires-X), and step by step for the hotspot and for FT5D, FT-70D and FTM radios."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../assets/video/modos/c4fm-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/modos/c4fm-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Quick settings</p>
<div class="ce-quick__item"><span>Frequency</span><strong>434.000 MHz</strong><small>simplex, hotspot default</small></div>
<div class="ce-quick__item"><span>Radio access</span><strong>DG-ID 00</strong><small>mode DN (VW also works on YSF)</small></div>
<div class="ce-quick__item"><span>Your identity</span><strong>Callsign</strong><small>set in the radio</small></div>
<div class="ce-quick__item"><span>Talk on</span><strong>YSF · FCS</strong><small>reflectors and rooms</small></div>
</div>

## What it is { #what-it-is }

System Fusion is Yaesu's digital mode. It uses **C4FM** modulation in a 12.5 kHz channel and has
several transmission modes: **V/D** (shown as **DN** on the radio: voice with the AMBE+2 codec in half
the channel, data in the other half), **Voice FR** (shown as **VW**: the whole channel for voice, IMBE
codec), **Data FR** (high-speed data) and plain analog FM. On a hotspot "YSF" is the name of the network
protocol and of the reflectors.

**History.** Yaesu launched System Fusion in September 2013 with the FT1D handheld, the FTM-400D mobile
and the DR-1 repeater. Yaesu's own internet linking is **WIRES-X**, which runs through Yaesu's node
equipment. Hotspots use another path: **YSF reflectors**, first written by Jonathan Naylor G4KLX in 2016
as part of the MMDVM software, and **FCS** rooms, a second reflector network (servers at
`xreflector.net`). Yaesu's own FAQ notes that hotspots connect to YSF or FCS reflectors, which are not
part of the WIRES-X network.

## Compatibility { #compatibility }

**Radios.** Any Yaesu System Fusion radio:

| Radio family | Examples | Notes |
|---|---|---|
| Handhelds | FT5D, FT-70D; earlier FT1D, FT3D | DN and VW both work on YSF reflectors; only DN on C4FM > DMR |
| Mobiles | FTM-310D series, FTM-510D; earlier FTM-400D, FTM-300D | Same |
| Repeaters | DR-1, DR-2X, DR-3X | Not used with a hotspot |

**Networks.** YSF reflectors (the Pi-Star YSF host list, by number, name or country) and FCS rooms
(`FCSsss-rr`). A C4FM radio can also talk on a **DMR talkgroup** through the
[C4FM > DMR cross-mode](cross-modes.md).

**What this hotspot does in C4FM**

| Feature | Supported |
|---|---|
| Voice to and from YSF reflectors and FCS rooms | Yes, DN and VW pass through unchanged |
| Callsign and name of the caller on the screen | Yes (name from RadioID by callsign) |
| Choosing the reflector or room on the screen, the web page or the console | Yes |
| **Wires-X** commands from the radio (the Wires-X key, room search, changing room from the radio) | **No**: choose the reflector on the hotspot |
| DG-ID routing (DGIdGateway: different DG-IDs to different reflectors) | No: one reflector at a time |
| C4FM radio on a DMR talkgroup | Yes, [C4FM > DMR](cross-modes.md), DN only |

!!! warning "Not tested on the air yet"
    The network side was tested (reflector list, link, calls from the reflector to the radio), but
    calls from a C4FM radio have not been tested on the air yet. FCS linking was tested on live rooms;
    audio is still to be confirmed. If you try it, please tell us how it went in [Help](../help.md).

## Using it on the hotspot { #using-it-on-the-hotspot }

The C4FM identity is your **callsign**.

**Choose the mode**

* Screen: push the knob → *Mode: ...* → *YSF*.
* Web page: *Modes → YSF Mode* → *Make YSF the active mode*, or the *Active mode* selector.
* Console: `mode ysf`.

**Link a YSF reflector**

* Screen: push the knob → *YSF reflectors*: *Favourites*, *By country*, *All reflectors (by name)*,
  *Type a reflector number*. *Add to favourites* keeps the linked one; *Unlink* drops it.
* Web page: *YSF Mode → Reflector*: search by name, description or number, filter by country, push
  *Link*. A reflector that is not in the list can be typed as host and port.
* Console: `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

**Or an FCS room**

* Screen: push the knob → *YSF reflectors* → *FCS rooms*: favourite rooms, type a room number
  (`00450` is FCS004-50), or a server and then a room.
* Web page: *YSF Mode → FCS rooms*.
* Console: `ysf fcs 00450` (also `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <text>`.

Linking a room unlinks the YSF reflector and the other way round. The saved one is linked again at each
start. Details: [Networks: YSF](../networks.md#ysf-system-fusion) and
[FCS rooms](../networks.md#fcs-rooms).

**Settings** (*YSF Mode → YSF Settings*): callsign suffix (leave it empty unless the reflector asks for
one), hang time, TX level (0 = the global one), low deviation, *Link the saved reflector at start*.

## Setting up the radio { #setting-up-the-radio }

**Worked example** with the hotspot defaults:

| Setting | Value |
|---|---|
| Frequency | 434.000 MHz |
| Shift | none (simplex) |
| Mode | **DN** (VW also works on YSF reflectors; DN is required for C4FM > DMR) |
| DG-ID | **00** for TX and RX (or DG-ID off) |
| Power | the lowest level |
| Callsign | your callsign, set in the radio |

### Yaesu FT5D, FT3D, FT-70D (handhelds)

1. Tune the VFO (or a memory) to **434.000 MHz**, simplex: check that the radio does not add a
   repeater shift on this frequency.
2. Press the **D/X** key (MODE on some models) until the display shows **DN**.
3. Set the **DG-ID** to 00 for transmit and receive. The menu name varies by model; look for
   *DG-ID*.
4. Set the power to the lowest level and save the frequency as a memory.
5. Key up: the hotspot screen shows your callsign and the reflector.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (mobiles)

The same steps on the band you use: frequency 434.000 MHz without shift, **D/X** to **DN**, DG-ID 00,
low power.

### About Wires-X

The **Wires-X** key of the radio talks to Yaesu's WIRES-X nodes. The hotspot does not answer it, so the
radio's room list and room search do nothing here. Change reflector or room on the hotspot instead:
knob, web page or console.

## Ready codeplug { #ready-codeplug }

Yaesu radios are set up on the radio itself; the table above is all the radio needs. See
[Ready codeplugs](codeplugs.md#other-modes).

## Go deeper { #go-deeper }

* [Yaesu](https://www.yaesu.com/): System Fusion radios and manuals.
* [Yaesu FT-70DR page](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  whose FAQ explains DG-ID and the difference between WIRES-X and YSF / FCS reflectors.
* [YSFClients](https://github.com/g4klx/YSFClients) by G4KLX: YSFGateway, the reference for this mode.
* [xreflector.net](http://xreflector.net/): FCS servers (plain http).
* [Pi-Star](https://www.pistar.uk/): the source of the YSF and FCS lists used by the hotspot.
* On this site: [Networks: YSF](../networks.md#ysf-system-fusion), [Cross-modes](cross-modes.md),
  [Voice modes](../voice-modes.md).
