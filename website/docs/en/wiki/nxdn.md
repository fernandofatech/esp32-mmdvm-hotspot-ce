---
description: "NXDN on the ESP32 MMDVM Hotspot CE: history, Kenwood NEXEDGE and Icom IDAS radios, NXDN reflectors, RAN 1, what the hotspot supports, and step by step for the hotspot and the radio."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../assets/video/modos/nxdn-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/modos/nxdn-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Quick settings</p>
<div class="ce-quick__item"><span>Frequency</span><strong>434.000 MHz</strong><small>simplex, hotspot default</small></div>
<div class="ce-quick__item"><span>Radio access</span><strong>RAN 1</strong><small>NXDN 4800, 6.25 kHz</small></div>
<div class="ce-quick__item"><span>Your identity</span><strong>NXDN ID</strong><small>from RadioID</small></div>
<div class="ce-quick__item"><span>Talk on</span><strong>TG 65000</strong><small>reflector number = talkgroup</small></div>
</div>

## What it is { #what-it-is }

NXDN is a narrow-band digital radio protocol for professional two-way radio. It uses FDMA with 4-level
FSK in a **6.25 kHz** channel (4800 bit/s, "NXDN 4800") or a 12.5 kHz channel, and the **AMBE+2** voice
codec. Kenwood sells it as **NEXEDGE** and Icom as **IDAS**. The **RAN** (Radio Access Number) keeps
radios on the same frequency apart, like the DMR colour code.

**History.** Icom and Kenwood started to develop NXDN together in 2003, announced it in 2005 and
shipped the first products in 2006. In amateur radio it is a niche mode, used with professional radios.
Hams talk through **NXDN reflectors**, numbered like talkgroups, written by Jonathan Naylor G4KLX as part
of NXDNClients, whose gateway picks the reflector from the talkgroup the radio calls.

## Compatibility { #compatibility }

**Radios.** Kenwood NEXEDGE and Icom IDAS radios, and other NXDN radios, that can be programmed with a
**conventional NXDN 4800 (6.25 kHz)** channel on the hotspot frequency (70 cm). Check the frequency
range of the model and that you can get its programming software.

**Networks.** NXDN reflectors from the Pi-Star NXDN host list. The reflector number **is** the
talkgroup: TG 65000 is reflector 65000.

**What this hotspot does in NXDN**

| Feature | Supported |
|---|---|
| NXDN 4800 (6.25 kHz) voice to and from NXDN reflectors | Yes |
| Link from the radio: calling another talkgroup of the list links it | Yes (*Follow the talkgroup of the radio*, on by default) |
| Unlink from the radio | Yes, a group call to TG 9999 |
| RAN check | Yes: RAN 1 by default (0 to 63) |
| Caller callsign on the screen | Yes, from the RadioID NXDN database |
| NXDN 9600 (12.5 kHz), trunking, data calls | No |

!!! warning "Not tested on the air yet"
    Calls from the network to the radio were tested; calls from an NXDN radio have not been tested on
    the air yet. If you try it, please tell us how it went in [Help](../help.md).

## Using it on the hotspot { #using-it-on-the-hotspot }

**Choose the mode**

* Screen: push the knob → *Mode: ...* → *NXDN*.
* Web page: *Modes → NXDN Mode* → *Make NXDN the active mode*.
* Console: `mode nxdn`.

**Link a talkgroup**

* Screen: push the knob → *NXDN talkgroups*: *Favourites*, *All talkgroups*, *Type a talkgroup
  number*. *Add to favourites* keeps the linked one; *Unlink* drops it.
* Web page: *NXDN Mode → Talkgroup*.
* Console: `nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`, `nxdn fav`.
* Radio: call another talkgroup of the list to link it; TG 9999 unlinks.

The saved talkgroup is linked again at each start.

**Settings** (*NXDN Mode → NXDN Settings*): RAN (0 to 63), hang time, TX level (0 = the global one),
link at start, follow the radio. Console: `nxdn ran 1`, `nxdn follow off`.

## Setting up the radio { #setting-up-the-radio }

**Worked example** with the hotspot defaults:

| Field | Value |
|---|---|
| Channel type | Conventional, digital NXDN |
| Bandwidth / rate | 6.25 kHz, NXDN 4800 (not 9600) |
| RX and TX frequency | 434.000 MHz (simplex, no offset) |
| RAN | 1 (RX and TX) |
| Call | group call to talkgroup 65000 (or the reflector you want) |
| Unit ID | your NXDN ID from [RadioID](https://www.radioid.net/) |
| Power | the lowest level |
| Optional | a second group 9999 to unlink from the radio |

Kenwood and Icom programming software call these fields differently. The names vary; look for
*conventional channel*, *NXDN*, *6.25 kHz* or *narrow*, *RAN*, *talk group* and *unit ID*.

When you key up on 65000, the hotspot screen shows your callsign, *TG 65000* and RX. If nothing shows,
check the RAN: the log says *Ignored a frame with another RAN* when it does not match.

## Ready codeplug { #ready-codeplug }

There is no common file format for NXDN radios: use the table above. See
[Ready codeplugs](codeplugs.md#other-modes).

## Go deeper { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): the industry group behind NXDN, with the NXDN open
  standards for download.
* [NXDNClients](https://github.com/g4klx/NXDNClients) by G4KLX: NXDNGateway, the reference for this
  mode.
* [RadioID](https://www.radioid.net/): NXDN IDs.
* [DVSI](https://www.dvsinc.com/): the AMBE+2 codec.
* On this site: [Networks: NXDN](../networks.md#nxdn), [Voice modes](../voice-modes.md).
