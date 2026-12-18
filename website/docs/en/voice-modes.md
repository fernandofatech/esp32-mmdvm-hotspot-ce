# Voice modes

The hotspot speaks **DMR, C4FM (YSF and FCS), D-Star, M17, P25 and NXDN**, and it can put a C4FM radio on a DMR
talkgroup. One mode is active at a time; switching takes a second and needs no restart. This page is
the short version for each mode: what to program on the radio and how to choose where to talk. The
details are in [Networks](networks.md).

!!! info "Modes wiki"
    For the history of each mode, the radios that speak it, a worked radio setup and ready codeplugs,
    see the [Modes wiki](wiki/index.md).

| Your radio | Mode on the hotspot | Where you talk | You need |
|---|---|---|---|
| DMR | DMR | BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX talkgroups | DMR ID |
| DMR | DMR with an XLX reflector | an XLX module (A to Z) | DMR ID |
| Yaesu C4FM | YSF | YSF reflectors or FCS rooms | callsign |
| Yaesu C4FM (DN) | C4FM > DMR | one DMR talkgroup | DMR ID |
| D-Star | D-STAR | XLX, DCS and XRF reflectors | callsign |
| M17 | M17 | M17 reflectors (mrefd), modules A to Z | callsign |
| P25 | P25 | P25 reflectors (the number is the talkgroup) | DMR ID |
| NXDN | NXDN | NXDN reflectors (the number is the talkgroup) | NXDN ID |

In every mode the radio uses the **hotspot frequency** for both RX and TX (simplex).

## Changing the mode

* **Screen:** push the knob → *Mode*, turn to the mode and push.
* **Web page:** the *Active mode* selector on the dashboard.
* **Console:** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

The mode is kept after a restart. *Off (no voice mode)* keeps Wi-Fi and the web page on with the modem
quiet.

![Knob menu](../assets/screens/tft-mode-menu.png){ width="320" }
![Mode](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**Radio:** colour code of the hotspot (1), **time slot 2**, a group call contact to the talkgroup (for
example TG 91), the talkgroups in the receive group list. Private call 4000 disconnects; private call
9990 is the Parrot on BrandMeister.

**Choosing the talkgroup:** key up on it from the radio, or push the knob → *Talkgroups* and link it
from the hotspot (no radio programming needed). See [Talkgroups](talkgroups.md).

## DMR on an XLX reflector { #xlx }

!!! tip "New, requested by users"
    The XLX reflector list is in the hotspot: pick the number and the module, no address to look up.

**Radio:** the DMR channel above, with contact **TG 6** (group call) on time slot 2. Optional: private
calls 4001 to 4026 change the module (A to Z), 4000 unlinks.

**Choosing the reflector:** on the web page, *DMR Mode → DMR Network → Server → XLX reflector*. Then on
the screen, push the knob → *Talkgroups*: *XLX reflectors* (the list, about 900), *Type an XLX number*,
*Module* and *Unlink*. Console: `xlx link 950 D`, `xlx module E`, `xlx off` to go back to your master.

![XLX home](../assets/screens/tft-xlx-home.png){ width="320" }
![XLX menu](../assets/screens/tft-xlx-chooser.png){ width="320" }
![XLX list](../assets/screens/tft-xlx-list.png){ width="320" }
![XLX module](../assets/screens/tft-xlx-module.png){ width="320" }

Details: [XLX reflectors](networks.md#xlx).

## C4FM: YSF reflectors

**Radio (Yaesu):** a channel on the hotspot frequency, digital mode **DN** or **VW**, DG-ID **00** (or
off). Wires-X is not used.

**Choosing the reflector:** push the knob → *YSF reflectors*: favourites, by country, all by name, or
type the number. Console: `ysf link 21080`, `ysf unlink`.

![YSF home](../assets/screens/tft-ysf-home.png){ width="320" }
![YSF reflectors](../assets/screens/tft-ysf-chooser.png){ width="320" }
![By country](../assets/screens/tft-ysf-groups.png){ width="320" }
![Reflector list](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM: FCS rooms { #fcs }

!!! tip "New, requested by users"
    FCS is the other C4FM network. In YSF mode the hotspot links a YSF reflector **or** an FCS room.

**Radio:** the same C4FM channel as YSF.

**Choosing the room:** push the knob → *YSF reflectors* → *FCS rooms*: favourite rooms, *Type a room
number* (for example `00450` for FCS004-50), or a server and then a room. Console: `ysf fcs 00450`,
`ysf fcs list 4`.

![FCS rooms item](../assets/screens/tft-ysf-fcs.png){ width="320" }
![FCS servers](../assets/screens/tft-fcs-servers.png){ width="320" }
![FCS rooms](../assets/screens/tft-fcs-rooms.png){ width="320" }

Details: [FCS rooms](networks.md#fcs-rooms).

## C4FM radio on a DMR talkgroup { #c4fm-dmr }

!!! tip "New, requested by users"
    Like YSF2DMR on a Pi-Star: your Yaesu talks on a DMR talkgroup through the DMR login you already
    have.

**Radio:** the C4FM channel, but **DN only** (VW cannot be converted; the screen tells you).

**Choosing the talkgroup:** set up DMR first (it uses the same login). Then push the knob → *Mode* →
*C4FM > DMR*, and in the menu *C4FM > DMR talkgroup*: one of your DMR favourites or type a number.
Console: `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR during a call](../assets/screens/tft-x2d-home.png){ width="320" }
![Menu](../assets/screens/tft-x2d-menu.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg.png){ width="320" }

Details: [C4FM radio on DMR talkgroups](crossmode.md).

## D-Star

**Radio:** a DR mode channel on the hotspot frequency:

| Field | Set to |
|---|---|
| MY | your callsign |
| RPT1 | hotspot callsign, module letter in the 8th place (`PA1ABC B`) |
| RPT2 | hotspot callsign, `G` in the 8th place (`PA1ABC G`) |
| UR | `CQCQCQ` |

**Choosing the reflector:** push the knob → *D-Star reflectors*: favourites, XLX / DCS, XRF or type an
XLX number, then the module. From the radio: UR `XLX123BL` links, `       U` unlinks. Console:
`dstar link XLX123 B`. REF (DPlus) reflectors are not supported.

![D-Star home](../assets/screens/tft-ds-home.png){ width="320" }
![D-Star reflectors](../assets/screens/tft-ds-chooser.png){ width="320" }
![Reflector list](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**Radio:** an M17 channel on the hotspot frequency, source = your callsign, CAN 0. The destination
can be anything: calls go to the linked reflector.

**Choosing the reflector:** push the knob → *M17 reflectors* → *Reflector list*, then the module. From
the radio: destination `M17-XOR C` links, `UNLINK` unlinks, `ECHO` is the echo test. Console:
`m17 link M17-XOR C`.

Details: [M17](m17.md).

## P25

**Radio:** a conventional P25 channel on the hotspot frequency, **NAC 293**, the talkgroup of the
reflector (for example 10200). Your radio ID is your DMR ID.

**Choosing the talkgroup:** push the knob → *P25 talkgroups*, or call another talkgroup of the list
from the radio (TG 9999 unlinks). Console: `p25 link 10200`.

![P25 home](../assets/screens/tft-p25-home.png){ width="320" }
![P25 talkgroups](../assets/screens/tft-p25-chooser.png){ width="320" }
![P25 list](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**Radio:** a conventional NXDN channel on the hotspot frequency, **NXDN 4800 (6.25 kHz)**, **RAN 1**, a
group call to the talkgroup of the reflector (for example 65000).

**Choosing the talkgroup:** push the knob → *NXDN talkgroups*, or call it from the radio (TG 9999
unlinks). Console: `nxdn link 65000`.

![NXDN home](../assets/screens/tft-nxdn-home.png){ width="320" }
![NXDN talkgroups](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## Listening in the browser { #player }

The 🔊 button in the top bar of the web page opens the **player**: a small window that plays the call
going through the hotspot, in the browser, about half a second behind. It plays all seven voice modes:
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** and **YSF** in both wide (VW) and normal (DN) mode, from the
reflector and from your radio. Encrypted calls stay silent. For a BrandMeister talkgroup the Live page also
has a **Listen on Hoseline** link.

The first time, the browser loads the voice decoder (about 200 KB) from GitHub and hands a copy to the
hotspot, which keeps it in LittleFS for the next time. The player and its decoders are the work of
PD2EMC in the original firmware; the decoders are Codec 2 and RadioFoundry's IMBE and D-Star decoders
and VA3BPF's dmr-vocoder for AMBE+2, used with his permission for amateur radio (credits on the License page).

### Talking from the player (M17) { #talk }

In **M17** mode, linked to a reflector, the player also shows a **Hold to talk** button. Hold it (or the
space bar) and speak; let go to stop. With **Tap to start, tap to stop** ticked, one tap starts and the
next one stops, and the play/pause button of a headset or earbuds does the same while the player plays.
The browser records the microphone and encodes Codec 2 itself; the hotspot sends it to the reflector as a
call from your callsign, on the network only (it does not transmit it on RF). While a call is on air the
button answers "busy", and a call stops after 3 minutes.

- **The microphone needs HTTPS.** Browsers open the microphone only on secure pages, and the hotspot
  serves plain HTTP. Put it behind a reverse proxy with HTTPS on your network (Traefik, Caddy, nginx), or,
  in Chrome or Edge (Android too), add the hotspot's address under
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. On an iPhone or iPad only HTTPS works.
- **Bluetooth headset:** pair it with the phone or computer. The ESP32-S3 has Bluetooth LE only, without
  the Classic profiles a headset uses (A2DP, HFP), so the hotspot cannot pair one itself.
- Only M17 for now. The other modes need a voice encoder in the browser; DMR waits for the author's
  permission to use his encoder.

## What has been tested on the air

The network side of every mode was tested on live reflectors and talkgroups. Calls from a real radio
were tested on DMR. For the other modes the radio side follows the reference software (MMDVMHost and
the gateways of G4KLX) and the test vectors, but has not been tried with a real radio yet. If you use
one of them, please tell us how it went in [Help](help.md): it helps everyone.
