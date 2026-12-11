---
description: "Cross-modes on the ESP32 MMDVM Hotspot CE: a Yaesu C4FM radio in DN on a DMR talkgroup (C4FM > DMR), how it works, what it cannot do, and step by step."
---

# Cross-modes

<!-- video-modo -->
<video controls preload="none" poster="../../assets/video/modos/xmode-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/modos/xmode-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Quick settings</p>
<div class="ce-quick__item"><span>Frequency</span><strong>434.000 MHz</strong><small>simplex, hotspot default</small></div>
<div class="ce-quick__item"><span>Radio access</span><strong>DN · DG-ID 00</strong><small>mode DN only, not VW</small></div>
<div class="ce-quick__item"><span>Your identity</span><strong>DMR ID</strong><small>the hotspot's, from DMR Mode</small></div>
<div class="ce-quick__item"><span>Talk on</span><strong>DMR TG</strong><small>one DMR talkgroup, e.g. TG 91</small></div>
</div>

A cross-mode lets a radio of one mode talk on the network of another. This hotspot has one:
**C4FM > DMR**, a Yaesu System Fusion radio on a DMR talkgroup. The full guide, with troubleshooting
and counters, is [C4FM radio on DMR talkgroups](../crossmode.md); this page is the overview.

## What it is { #what-it-is }

On a Pi-Star the same job is done by YSF2DMR, a program by Jonathan Naylor G4KLX and Andy Uribe CA6JAU
(the MMDVM_CM collection). It works because C4FM in **DN** mode (V/D mode 2) and DMR carry the same
voice codec, AMBE+2, with different error correction and framing. The hotspot moves the voice bits from
one format to the other: the audio is never decoded, so there is no loss of quality and no vocoder chip
is needed. The code in this firmware is new; MMDVM_CM was used to check the bit layout and to make the
test vectors.

Modes with different codecs cannot be joined this way. C4FM **VW** (full rate, IMBE) would need a
vocoder chip to become DMR, so the hotspot does not convert it, and neither are D-STAR (AMBE), P25
(IMBE) or M17 (Codec 2) joined to DMR.

| Cross-mode | On this hotspot | Notes |
|---|---|---|
| C4FM (DN) > DMR talkgroup | **Yes** | One talkgroup at a time, TS2, group calls, the hotspot's DMR login |
| C4FM (VW) > DMR | No | Different codec: the screen asks you to set the radio to DN |
| DMR radio > YSF reflector (DMR2YSF) | No | Not in this firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 and others | No | Not in this firmware |
| D-STAR or DMR on an XLX reflector | Not a cross-mode | Each radio uses its own mode. Some XLX reflectors join D-STAR, DMR and YSF users on their side; that is the reflector's work, not the hotspot's |

## Compatibility { #compatibility }

* **Radios:** any Yaesu System Fusion radio that can transmit in **DN**. See the radio list on the
  [C4FM page](c4fm.md#compatibility).
* **Networks:** the DMR network the hotspot already logs in to: BrandMeister, TGIF, FreeDMR, ADN,
  SystemX, DMR+ (see [Networks](../networks.md)). Not supported: the *ESP-NOW relay* (a second hotspot
  without its own login).
* **What reaches the radio:** calls on the chosen talkgroup. Calls on other talkgroups and private calls
  are not passed to the radio. The radio shows the DMR station's callsign (from the RadioID lookup), or
  its DMR ID while the name is not known yet.
* **Identity:** your calls go out with the hotspot's DMR ID (the one in *DMR Mode*).

!!! warning "Half tested on the air"
    DMR to C4FM was tested on the air (BrandMeister TG 91 to a C4FM radio). C4FM to DMR from a real
    Yaesu radio has not been tested on the air yet. If you try it, please tell us in [Help](../help.md).

## Using it on the hotspot { #using-it-on-the-hotspot }

First make DMR work: the cross-mode uses the DMR ID, network, password and colour code of *DMR Mode*.
The screen must say *CONNECTED* in DMR before you go on.

**On the screen**

1. Push the knob → *Mode: ...* → *C4FM > DMR*.
2. Push the knob → *C4FM > DMR talkgroup*: pick one of your DMR favourites or *Type a talkgroup
   number*. The page then reads *Talkgroup 91 - radio in DN* (with your number), and the hotspot links
   the talkgroup right away.

**On the web page**

1. *Modes → C4FM to DMR* → *Make C4FM to DMR the active mode*.
2. *DMR talkgroup*: type the number and push *Use this talkgroup*, or *Use* next to a favourite.
3. The *Cross mode status* card shows the talkgroup, the DMR network and the counters.

**On the serial console**

```text
xmode tg 91        talkgroup 91 (saved, linked at once when the mode is active)
mode ysf2dmr       switch to C4FM > DMR (or: xmode on)
xmode              talkgroup, DMR network state and counters
mode dmr           back to DMR, the DMR login stays up
```

TX level, hang time and low deviation come from *YSF Mode → YSF Settings*, because the modem runs C4FM
in this mode.

## Setting up the radio { #setting-up-the-radio }

Any Yaesu C4FM radio, with this worked example for the hotspot defaults:

| Setting | Value |
|---|---|
| Frequency | 434.000 MHz, simplex (no shift) |
| Mode | **DN** (press the D/X or MODE key until the display shows DN; not VW, not FM) |
| DG-ID | 00 for TX and RX (or DG-ID off) |
| Power | the lowest level |
| Wires-X | not used |

Then key up: the screen shows your callsign, *TG 91* and RX. When you release PTT the DMR call ends at
the same moment. Detailed radio steps for FT5D, FT3D and FTM-300D are on the
[C4FM page](c4fm.md#setting-up-the-radio).

## Go deeper { #go-deeper }

* [C4FM radio on DMR talkgroups](../crossmode.md): the full guide, troubleshooting and counters.
* [MMDVM_CM (YSF2DMR and the other cross-mode programs)](https://github.com/juribeparada/MMDVM_CM) by
  CA6JAU and G4KLX.
* [Voice modes](../voice-modes.md) and [Networks](../networks.md) on this site.
