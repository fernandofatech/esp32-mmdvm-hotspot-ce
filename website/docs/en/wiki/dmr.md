---
description: "DMR on the ESP32 MMDVM Hotspot CE: history of the mode, compatible radios and networks, what the hotspot supports, and step by step for the hotspot and for AnyTone, TYT, Retevis and OpenGD77 radios."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../assets/video/modos/dmr-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/modos/dmr-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Quick settings</p>
<div class="ce-quick__item"><span>Frequency</span><strong>434.000 MHz</strong><small>simplex, hotspot default</small></div>
<div class="ce-quick__item"><span>Radio access</span><strong>CC 1 · TS2</strong><small>colour code 1, time slot 2</small></div>
<div class="ce-quick__item"><span>Your identity</span><strong>DMR ID</strong><small>from RadioID</small></div>
<div class="ce-quick__item"><span>Talk on</span><strong>TG 91</strong><small>World-wide; Parrot 9990 to test</small></div>
</div>

## What it is { #what-it-is }

DMR (Digital Mobile Radio) is an open digital radio standard from ETSI, the European
Telecommunications Standards Institute. It splits a 12.5 kHz channel into **two time slots**, so one
repeater carries two calls at once, and it uses the **AMBE+2** voice codec from DVSI.

**History.** ETSI published the first DMR standard, TS 102 361, in April 2005, for professional and
business radio. Amateurs began to use it around 2010, led by the DMR-MARC network, on repeaters built
for the professional market. Low-cost handhelds followed, and in November 2015 **BrandMeister** started: a
worldwide network of masters made for radio amateurs. Hotspots like this one use the MMDVM protocol and
software of Jonathan Naylor G4KLX, which this firmware follows.

## Compatibility { #compatibility }

**Radios.** Almost every DMR radio works with a simplex hotspot: it only needs to transmit and receive
on the same frequency with a colour code and time slot 2.

| Radio family | Examples | Notes |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | Factory CPS or [qdmr](https://dm3mat.de/software/qdmr) |
| TYT and Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | Factory CPS or qdmr; the MD-UV380 family can also run OpenGD77 |
| Radioddity and Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | Factory CPS or qdmr |
| Open firmware | OpenGD77 and its versions for the RD-5R, DM-1801, MD-UV380 and DM-1701 | Free firmware with its own CPS ([OpenGD77](https://www.opengd77.com/)); qdmr programs them too |
| Commercial DMR radios | Motorola, Hytera and others | Need a channel with the hotspot frequency, colour code and TS2; programmed with the maker's software |

**Networks.** The hotspot speaks the Homebrew (MMDVM) protocol, so it logs in to BrandMeister, TGIF,
FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX and other Homebrew masters, and it can use an **XLX
reflector** as its DMR network. Servers, ports and passwords: [Networks](../networks.md).

**What this hotspot does in DMR**

| Feature | Supported |
|---|---|
| Group calls to talkgroups, both ways | Yes |
| Private calls (for example 9990 Parrot, 4000 unlink) | Yes |
| Linking talkgroups from the hotspot (knob, web, console), without radio programming | Yes ([Talkgroups](../talkgroups.md)) |
| Private call mode (calls from your radio go to one station) | Yes |
| XLX reflector as the network, modules A to Z | Yes ([below](#xlx)) |
| Static talkgroups on BrandMeister and TGIF (API key) | Yes ([BrandMeister Manager](../talkgroups.md#bm-manager)) |
| Remote commands by private call from your radio | Yes, off by default ([Remote commands](../talkgroups.md#remote-commands)) |
| Talker Alias shown on the screen | Yes, received from the network |
| Time slot | **TS2** on a simplex hotspot (the *Radio setup* page shows which slot to use) |
| DMR SMS, GPS / position and other data from the radio | **Yes**, both ways: BrandMeister SMS and GPS to APRS ([how](../talkgroups.md#sms-gps)) |
| Late entry (radio heard after the start of a call) | Shown on the screen, not sent to the network: a call is sent only after a clean voice header |

## Using it on the hotspot { #using-it-on-the-hotspot }

First setup (callsign, DMR ID, network, password, frequency, colour code) is in
[First setup](../setup.md). Then:

**Choose the mode**

* Screen: push the knob → *Mode: ...* → *DMR*.
* Web page: the *Active mode* selector on the dashboard.
* Console: `mode dmr`.

**See what the radio needs.** Push the knob → *Radio setup*. The page shows the frequency, the colour
code, the time slot (2), a talkgroup and your ID: program the radio with exactly these values.

**Choose the talkgroup**

* From the radio: key up on a talkgroup. The network links it (dynamic talkgroup).
* Screen: push the knob → *Talkgroups* → *Favourites*, *All BrandMeister talkgroups*, *Type a
  talkgroup* or *Private call*. Turn and push to link.
* Web page: *Modes → DMR Mode → Talkgroups*: *Link* next to a favourite, or type a number.
* Console: `tg 91`; `unlink` drops the dynamic talkgroups; `fav add 724 Brazil` keeps a favourite.

To drop everything: push the knob → *Disconnect TG (4000)*, the web button *Disconnect talkgroups
(4000)*, or a private call to 4000 from the radio.

### XLX reflector instead of a master { #xlx }

Web page: *DMR Mode → DMR Network → Server → XLX reflector*, pick the number and module, *Link now (no
restart)*. Screen: push the knob → *Talkgroups* → *XLX reflectors*, *Type an XLX number*, *Module*,
*Unlink*. Console: `xlx link 950 D`, `xlx module E`, `xlx off`. On the radio, talk on **TG 6**, TS2.
Details: [XLX reflectors](../networks.md#xlx).

## Setting up the radio { #setting-up-the-radio }

**Worked example** with the hotspot defaults (replace the frequency and colour code if you changed
them):

| Field | Value |
|---|---|
| Channel type | Digital (DMR) |
| RX frequency | 434.000 MHz |
| TX frequency | 434.000 MHz (simplex, no offset) |
| Colour code | 1 |
| Time slot | 2 |
| TX contact | TG 91, group call |
| RX group list | TG 9, TG 91, TG 724 (your country), TG 6 if you use XLX |
| Radio ID | your DMR ID from [RadioID](https://www.radioid.net/), with your callsign |
| Power | the lowest level |
| Extra contacts | 9990 private call (Parrot), 4000 private call (unlink) |

When you set an ESSID, the hotspot logs in as your DMR ID with two more digits (for example
`123456701`); the radio keeps your plain 7 digit ID.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

In the AnyTone CPS:

1. *Digital Contact List* (*Talk Groups*): add TG 91, 9, 724 as group calls; 9990 and 4000 as
   private calls.
2. *Receive Group List*: a list with TG 9, 91 and 724.
3. *Channel*: a new channel with *Channel Type* = D-Digital, *Receive Frequency* and *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = the
   list above, *Radio ID* = your ID, *Transmit Power* = Low.
4. *Zone*: put the channel in a zone, write the codeplug.

The menu and field names vary a little between CPS versions and models. qdmr can write the same
channel from our [ready codeplug](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 and Retevis RT3S

In the TYT CPS: add the contacts under *Digital Contacts*, a *Digital RX Group List*, then a channel
with *Channel Mode* = Digital, the same RX and TX frequency, *Color Code* = 1, *Repeater Slot* = 2,
*Contact Name* = TG 91 and the group list. The wording varies by CPS version; look for *slot*, *color
code* and *group list*. qdmr supports these radios too.

### Radioddity GD-77 (or any radio) with OpenGD77

Load the CSV files from [Ready codeplugs](codeplugs.md#opengd77) in the OpenGD77 CPS, or on the
radio: make a new channel on 434.000 MHz, set *Colour Code* 1, *Timeslot* 2 and the TG 91 contact. On
OpenGD77 you can also change the talkgroup from the radio's own menus; with this hotspot you can as well
leave the radio on one channel and link talkgroups from the knob.

### Test it

1. Select the channel and key up for two seconds on TG 91. The hotspot screen shows your callsign, *TG
   91* and RX; the network links TG 91.
2. Select *HS Parrot 9990* and say a few words: BrandMeister plays them back.
3. No answer? Check the colour code and time slot first, then *Calibrate* on the knob menu
   ([Screens](../screens.md#calibrate)) if the screen shows a high bit error rate.

## Ready codeplugs { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr, for AnyTone, TYT,
  Retevis, Radioddity, Baofeng DMR and OpenGD77 radios.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): OpenGD77 CPS
  CSV import.

What is in them and how to load them: [Ready codeplugs](codeplugs.md#dmr). Examples: check before
writing to your radio.

## Go deeper { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): the DMR air
  interface standard (free download).
* [BrandMeister](https://brandmeister.network/) and the [BrandMeister wiki](https://wiki.brandmeister.network/)
  (the wiki may show a bot check before it opens).
* [TGIF](https://tgif.network/) and [FreeDMR](https://www.freedmr.uk/): other DMR networks.
* [RadioID](https://www.radioid.net/): get your DMR ID.
* [qdmr](https://dm3mat.de/software/qdmr) and its [manual](https://static.dm3mat.de/qdmr/manual/).
* [OpenGD77](https://www.opengd77.com/): open firmware for many DMR radios.
* [DVSI](https://www.dvsinc.com/): the company behind the AMBE+2 codec.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) and [DMRGateway](https://github.com/g4klx/DMRGateway)
  by G4KLX, and [xlxd](https://github.com/LX3JL/xlxd), the XLX reflector.
* [Pi-Star](https://www.pistar.uk/) and the [WPSD manual](https://manual.wpsd.radio/): the hotspot
  software for Raspberry Pi that many guides refer to.
* On this site: [Talkgroups](../talkgroups.md), [Networks](../networks.md),
  [Voice modes](../voice-modes.md).
