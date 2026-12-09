---
description: "Every Homebrew DMR network on the ESP32 hotspot: BrandMeister, TGIF, FreeDMR, XLX, ADN, SystemX and more, with server, port and options for each."
---

# Networks

Every network below speaks the same **Homebrew (MMDVM)** protocol, so the hotspot connects to all
of them the same way: only the host, port, password and options change. On the web page
(*DMR Mode → DMR Network*) pick a master from the list and the port and public password are filled
in for you.

| Network | Port | Password | Options (RPTO) | Notes |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personal: *SelfCare → Hotspot Security* | Not used: set static talkgroups in SelfCare | Pick the master of your country (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personal: *tgif.network → User Security* | Not used | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italy: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Options are supported in full. |
| **ADN Systems** | 62031 | `passw0rd` | Same syntax as FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Masters are given as IP addresses. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **XLX reflectors** | **62030** | Any (`passw0rd`) | Not used | Pick *XLX reflector* in the list, then the reflector and module: see [XLX reflectors](#xlx). |

Static talkgroups on BrandMeister and TGIF can also be managed from the hotspot, with an API key:
see the [BrandMeister Manager](talkgroups.md#bm-manager).

Sources: the [Pi-Star DMR host list](https://www.pistar.uk/downloads/DMR_Hosts.txt), the network
web sites and the [DMRGateway](https://github.com/g4klx/DMRGateway) source. Hosts change: if a
master stops answering, check the network's own page.

## XLX reflectors { #xlx }

!!! tip "Requested by users"
    An XLX reflector can be the DMR network of the hotspot: pick the reflector from the XLX list and a
    module (A to Z), no address to look up. Your BrandMeister (or other) master, password and options
    stay saved and come back when you choose a master again.

!!! warning "Partly tested on air"
    Built from the XLX reflector source (xlxd) and the way DMRGateway (Pi-Star, WPSD) talks to it.
    The login, the module link and going back to BrandMeister were tested on a real reflector
    (XLX062, module D). Audio both ways has not been checked yet: reports are welcome.

How it works:

* The hotspot logs in to the reflector on UDP **62030** with your **DMR ID** (XLX reflectors only
  accept IDs they know, so the ESSID suffix is left out). The password is not checked, `passw0rd`
  is sent.
* After every login (also after a reconnect) it links the module with a short **private call** on
  TS2: 4001 for module A, 4002 for B, up to 4026 for Z. Changing module sends 4000 first, then the
  new one.
* The reflector audio reaches your radio as a **group call to TG 6 on TS2** (the reflector sends
  TG 9; the hotspot gives it to the radio as TG 6, like Pi-Star). Anything you transmit as a group
  call on TS2 goes to the linked module.
* The screen shows the reflector and module (`XLX950 D`) instead of the talkgroup.

Step by step:

1. Program a channel on your radio: hotspot frequency, the hotspot's colour code, **TS2**, contact
   **TG 6** (group call), and TG 6 in the receive group list. Optional: private call contacts
   4001 to 4026 to change module from the radio, and 4000 to unlink.
2. Web: **DMR Mode → DMR Network → Server**, choose **XLX reflector (choose below)** at the end of
   the list.
3. Type the reflector number in *XLX reflector* (for example `950`) or pick it from the suggestions:
   the name or country and the reflector's startup module are shown below. Choose the **module**.
4. **Link now (no restart)** connects at once. **Save** keeps it for the next start (and restarts).
5. Key up on TG 6. The log shows `Connected to XLX950` and `linking module D`.

On the hotspot screen: push the knob → **Talkgroups**. With XLX as the network this menu offers
*XLX reflectors* (the list), *Type an XLX number*, *Module* (turn to pick A to Z, push to link) and
*Unlink*.

Console: `xlx` (state), `xlx list [text]`, `xlx link 950 D`, `xlx module E`, `xlx off` (back to the
master).

From the radio: a private call to 4001 to 4026 links that module when none is linked (send 4000
first to change), a private call to 4000 unlinks.

The reflector list (about 900 reflectors) is downloaded when needed from
[pistar.uk XLXHosts.txt](https://www.pistar.uk/downloads/XLXHosts.txt) (number, address, startup
module), with the [XLX registry](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) as fallback, and the
names and countries from the registry's reflector list. It is kept for 7 days. The address of the
chosen reflector is also saved, so the hotspot connects at start-up without the list.

Profiles keep the XLX choice too: a profile saved while on XLX loads the same reflector and module.

| Problem | Usual cause |
|---|---|
| *Waiting for the XLX list* | No internet yet, or the list servers did not answer: the hotspot keeps trying |
| No answer to the login | The reflector is down or has no DMR, or your DMR ID is not in its database yet (new IDs take a day) |
| Connected, but nothing heard | The module is quiet, or the radio is not on TG 6 / TS2 (check the receive group list) |

## Fallback master

*Fallback server* takes a second master **of the same network**. After the login retries on the
first one fail, the hotspot moves to the second one and logs it. Leave it empty to stay on one.

## Options (RPTO)

The *Options* field is sent after login, exactly as typed (at most 255 characters). It is how
FreeDMR, ADN, DMR+ and SystemX set static talkgroups, the default reflector, the language of
voice announcements and more. BrandMeister and TGIF ignore it.

Example for FreeDMR, static TG 91 on slot 2, only one talkgroup at a time, 10 minute timer:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Login problems

When the master refuses the hotspot it answers *NAK*; the console (`diag`) and the log say at which
step, and what it usually means:

| Refused at | Usual cause |
|---|---|
| Login | The DMR ID (or ID + ESSID) is not known or not allowed on this network |
| Password | Wrong hotspot password. BrandMeister and TGIF use the personal one from their self-care page, not your account password |
| Configuration | This ID is already connected from another hotspot: give each hotspot its own ESSID |
| Running | The master dropped the session: often the same ID logged in elsewhere |
| No answer | The host is wrong, down, or blocked by your internet: not a password problem |

## Profiles

!!! tip "Requested by users"
    A pocket hotspot moves between places: home, the club, a trip. **Profiles** keep the network and
    radio settings of each place and switch all of them at once, like the profile manager of WPSD.

A profile holds exactly the network and radio settings: the DMR source (network or ESP-NOW relay),
master and fallback master, port, password, options (RPTO), the hotspot ID suffix (ESSID), RX and TX
frequency, color code, RF power, the favourite talkgroups, *one talkgroup at a time* and the talkgroup
linked from the hotspot when you saved it. Wi-Fi networks, the web login, the screen, the language and
the services (Telegram, MQTT, DAPNET...) are **not** part of a profile: they stay as they are.

Up to **5 profiles**, each with a name of up to 16 characters.

- **Web page**: *DMR Mode*, card **Profiles**. Pick a number, type a name and save the current
  settings; each saved profile shows its network, server, frequency, color code and talkgroup, with
  *Load*, *Rename* and *Delete*. The password is never shown: the page only knows that one is saved.
- **On the hotspot**: push the knob, **Profiles**. The active profile has a green dot; push one to load
  it. The last row, *Save current as new profile*, saves the settings in use as *Profile N*.
- **Console**: `profile list`, `profile save 2 Club`, `profile load 2`, `profile rename 2 Club`,
  `profile del 2` (see [Console](console.md)).

Loading a profile applies its settings, saves them as the current ones and logs in to its network
again **without a restart**: the hotspot closes the session with the old master, logs in to the new
one, sends the new frequency and color code to the modem and, after the login, links the profile's
talkgroup. Only a profile that switches between a network and the ESP-NOW relay restarts the hotspot.

The profiles live in the internal flash (`/profiles/<n>.json`, without the password) and their
passwords in the settings memory (NVS), like the main settings. They are **not** part of *Export
configuration* or the configuration snapshots: after *Reset all settings* the files stay, but their
passwords are gone, and loading one keeps the password in use (save it again with the right one).
## APRS position report

!!! tip "Requested by users"
    Like Pi-Star, the hotspot can put itself on the APRS map (aprs.fi and others).

In the web interface: **Messaging → APRS Position**. Off by default.

| Setting | Default | Notes |
|---|---|---|
| Enable | Off | |
| SSID | 10 | Sent as `CALL-10`; 0 means no SSID |
| Interval | 30 min | 10 min minimum |
| Symbol | `/r` | Table and code, two characters |
| Comment | `ESP32 MMDVM Hotspot <frequency> MHz CC<colour code>` | Up to 60 characters |
| Latitude, longitude | The location in Hotspot Config | Decimal degrees. *Use this phone's location* fills them in from the browser |

The hotspot connects to `rotate.aprs2.net:14580`, logs in with your callsign and the standard
APRS-IS passcode (computed from the callsign, nothing to type), sends one position report and
disconnects. The first report goes out a minute after start-up, or at once when you turn the option
on, then once per interval. It runs in its own background task, so a slow server never touches the
DMR audio. Every report is in the log (`[APRS]`). Console: `aprs` shows the state and the last
result, `aprs now` sends one right away.

!!! note "Internet only"
    This only reports the position to the APRS-IS internet network. The hotspot does not transmit
    APRS on RF, and nothing is sent over DMR.

*Use this phone's location* needs a browser that gives the location to the page. Most browsers do
that only on secure (https) pages and the hotspot page is plain http, so you may have to type the
coordinates yourself (any map app shows them).
## YSF (System Fusion)

!!! tip "Requested by users"
    The hotspot also speaks **Yaesu System Fusion (C4FM)** through YSF reflectors. One mode is active
    at a time: DMR or YSF. Switching takes a second and needs no restart.

!!! warning "Not tested on air yet"
    The network side was tested (reflector list, link, calls from the reflector to the radio), but calls
    from a YSF radio have not been tested on the air yet. If you try it, please tell us how it went in
    [Help](help.md).

**Choosing the mode.** On the screen: push the knob → *Mode* → *YSF*. On the web page: the
*Active mode* selector on the dashboard, or *YSF Mode → Make YSF the active mode*. On the console:
`mode ysf` (and `mode dmr` to go back). The choice is kept after a restart. The hotspot does not scan
the modes by itself: the active mode is the one that works.

**Choosing the reflector.** The list of YSF reflectors (the
[Pi-Star YSF host list](https://www.pistar.uk/downloads/YSF_Hosts.txt)) is downloaded when you first
open it and kept for a week.

* Screen: push the knob → *YSF reflectors*: favourites, by country, all of them by name, or type the
  reflector number. *Add to favourites* keeps the linked one in your list.
* Web page: *YSF Mode → Reflector*: search by name, description or number, filter by country, star your
  favourites, or type a host and port that is not on the list.
* Console: `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

The saved reflector is linked again at each start (setting *Link the saved reflector at start*).

**The radio.** Program a C4FM channel on the hotspot frequency, digital mode *DN* or *VW*, no DG-ID
(or 00). The screen shows who is talking, the reflector and whether the call comes from your radio
(RF) or the reflector (NET); the name comes from RadioID by callsign, when the station has one.

**Settings** (*YSF Mode → YSF Settings*): callsign suffix (sent as *CALL-SUFFIX*, leave empty unless
the reflector asks for it), hang time, TX level (0 = the global one) and low deviation.

Not supported: Wires-X commands from the radio (the reflector is chosen on the hotspot). To use a C4FM
radio on DMR talkgroups, see [C4FM radio on DMR talkgroups](crossmode.md).

### FCS rooms { #fcs-rooms }

!!! tip "Requested by users"
    FCS is the other System Fusion reflector network, next to YSF. In YSF mode the hotspot links
    **either** a YSF reflector **or** an FCS room, one at a time. Linking one unlinks the other.

A room is written *FCSsss-rr*: server *sss* and room *rr*, for example *FCS004-50* (number `00450`).
Each server answers at `fcssss.xreflector.net`, UDP port 62500. The protocol follows G4KLX
YSFGateway: the hotspot sends a *PING* with the first six characters of your callsign every 0.8 s,
sends your frequencies, locator (from the latitude and longitude of the hotspot) and DMR ID when the
room answers, and *CLOSE* when you unlink. The callsign suffix of the YSF settings is not used on FCS.

The room names come from the
[Pi-Star FCS host list](https://www.pistar.uk/downloads/FCS_Hosts.txt) (the xreflector.net list),
downloaded the first time you open the FCS rooms and kept for a week. Rooms without a name (*nn*) are
not listed but can still be linked by number. When the list cannot be downloaded the built-in list of
servers is used: every room can still be typed.

* Screen: push the knob → *YSF reflectors* → *FCS rooms*: favourite rooms, *Type a room number*
  (`00450`), or a server and then one of its rooms. *Add to favourites* on the YSF page keeps the
  linked room in your favourite rooms.
* Web page: *YSF Mode → FCS rooms*: type a room number, or search by name or number, filter by server,
  star your favourites.
* Console: `ysf fcs 00450` (also `FCS00450` or `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <text>`, `ysf fcs fav [<room>]`; `ysf unlink` leaves the room.

!!! warning "Partly tested on air"
    FCS linking follows the YSFGateway source. The room list (about 1400 rooms) and linking were tested
    on live rooms (FCS001-00, -01 and -06 answered every poll). No voice came through during the test,
    so audio is still to be confirmed: if you try it, please tell us how it went in [Help](help.md).

## D-Star { #d-star }

!!! tip "Requested by users"
    The hotspot also speaks **D-Star** through DCS, XLX and XRF reflectors. One mode is active at a
    time: DMR, YSF or D-Star. Switching takes a second and needs no restart.

!!! warning "Not tested on air yet"
    The network side was tested (DCS and XRF links, calls from the reflector), but calls from a D-Star
    radio, the UR commands and the echo test have not been tested on the air yet. If you try them,
    please tell us how it went in [Help](help.md).

**Choosing the mode.** On the screen: push the knob → *Mode* → *D-STAR*. On the web page: the
*Active mode* selector on the dashboard, or *D-Star Mode → Make D-Star the active mode*. On the
console: `mode dstar`. The choice is kept after a restart.

**Supported reflectors.**

| Type | Protocol | Example |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | not supported |

REF reflectors (DPlus) only accept gateways registered on the D-Star network, so the hotspot cannot
link them. Most of them are also reachable through an XLX or DCS reflector: use that one. The lists
of reflectors ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) and
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), from Pi-Star) are downloaded when you first
open them and kept for a week.

* Screen: push the knob → *D-Star reflectors*: favourites, XLX / DCS, XRF, or type an XLX number;
  then turn to the module letter and push to link. *Add to favourites* keeps the linked reflector and
  module in your list.
* Web page: *D-Star Mode → Reflector*: search by name or host, filter by type, star your favourites,
  or type a name. The *Link* buttons use the module chosen at the top.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

The saved reflector is linked again at each start (setting *Link the saved reflector at start*).

**The radio.** Program a D-Star channel (DR mode) on the hotspot frequency:

| Field | Set to |
|---|---|
| MY | your callsign |
| RPT1 | the hotspot callsign with the module letter in the 8th place, for example `PA1ABC B` |
| RPT2 | the hotspot callsign with `G` in the 8th place, for example `PA1ABC G` |
| UR | `CQCQCQ` to talk on the reflector |

The module letter is the one in *D-Star Settings* (B by default). The hotspot accepts any RPT1 and
RPT2, but with these values the radio behaves as it does with Pi-Star.

**Commands from the radio (UR field).** Put the command in UR, key up for a second and release. The
hotspot carries it out, never sends it to the reflector, and answers with a short transmission whose
text shows the result on the radio:

| UR | Does |
|---|---|
| `XLX123BL` | link XLX123 module B (reflector, module, `L`); also `DCS001CL`, `XRF012AL` |
| `       U` | unlink (7 spaces, then `U`) |
| `       I` | tell which reflector is linked |
| `       E` | echo test: what you say is played back when you release |

Set UR back to `CQCQCQ` to talk. The replies can be turned off in *D-Star Settings*.

**The screen** shows who is talking, the name (from RadioID by callsign, when the station has one),
the reflector and module, whether the call comes from your radio (RF) or the reflector (NET), and the
text the radio sends (slow data).

**Settings** (*D-Star Mode → D-Star Settings*): hotspot module, suffix of the hotspot replies, reply
on the radio after UR commands, TX level (0 = the global one) and *Link the saved reflector at start*.

Not supported: REF (DPlus) reflectors, callsign routing through ircDDB (UR = a callsign), GPS / DPRS
and fast data.

## P25

!!! tip "Requested by users"
    The hotspot also speaks **APCO P25 (phase 1)** through P25 reflectors. It is one more active mode,
    like YSF: switching takes a second and needs no restart.

!!! warning "Not tested on air yet"
    Calls from the network to the radio were tested, but calls from a P25 radio have not been tested on
    the air yet. If you try it, please tell us how it went in [Help](help.md).

**Choosing the mode.** On the screen: push the knob → *Mode* → *P25*. On the web page: *P25 Mode →
Make P25 the active mode*. On the console: `mode p25` (and `mode dmr` to go back).

**Choosing the talkgroup.** On P25 the number of the reflector is the talkgroup (for example 10200).
The list of reflectors (the [Pi-Star P25 host list](https://www.pistar.uk/downloads/P25_Hosts.txt)) is
downloaded when the mode starts and kept for a week.

* Screen: push the knob → *P25 talkgroups*: favourites, all of them, or type the number. *Add to
  favourites* keeps the linked one in your list.
* Web page: *P25 Mode → Talkgroup*: search by number or host, star your favourites, or type a number,
  host and port that is not on the list.
* Console: `p25 link 10200`, `p25 link 12345 host:port`, `p25 unlink`, `p25 find <text>`, `p25 fav`.
* Radio: with *Follow the talkgroup of the radio* on (the default), a call to another talkgroup of the
  list links that one, as P25Gateway does. TG 9999 unlinks.

Calls from your radio always go to the linked talkgroup. The saved talkgroup is linked again at each
start (setting *Link the saved talkgroup at start*).

**The radio.** Program a conventional P25 channel on the hotspot frequency with NAC 293 and the
talkgroup of the reflector. Your radio ID is your DMR ID: the screen shows the caller with the name
from RadioID.

**Settings** (*P25 Mode → P25 Settings*): NAC (3 hex digits; F7E accepts any NAC), hang time, TX level
(0 = the global one), link at start and follow the radio. Console: `p25 nac 293`, `p25 follow off`.

Not supported: phase 2 (TDMA), trunking and data (TSDU, PDU).

## NXDN

!!! tip "Requested by users"
    The hotspot also speaks **NXDN** (Kenwood NXDN, Icom IDAS) through NXDN reflectors. It is one
    more active mode, like YSF: switching takes a second and needs no restart.

!!! warning "Not tested on air yet"
    Calls from the network to the radio were tested, but calls from an NXDN radio have not been tested
    on the air yet. If you try it, please tell us how it went in [Help](help.md).

**Choosing the mode.** On the screen: push the knob → *Mode* → *NXDN*. On the web page: *NXDN Mode →
Make NXDN the active mode*. On the console: `mode nxdn`.

**Choosing the talkgroup.** As on P25, the number of the reflector is the talkgroup (for example
65000). The list (the [Pi-Star NXDN host list](https://www.pistar.uk/downloads/NXDN_Hosts.txt)) is
downloaded when the mode starts and kept for a week. Screen (*NXDN talkgroups*), web page (*NXDN Mode
→ Talkgroup*) and console (`nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`, `nxdn fav`) work as
for P25, and so does *Follow the talkgroup of the radio* (TG 9999 unlinks).

**The radio.** Program a conventional NXDN channel on the hotspot frequency: NXDN 4800 (6.25 kHz),
RAN 1, a group call to the talkgroup of the reflector. Your NXDN ID comes from RadioID: the screen
shows the caller with the callsign from the RadioID NXDN database.

**Settings** (*NXDN Mode → NXDN Settings*): RAN (0 to 63), hang time, TX level, link at start and
follow the radio. Console: `nxdn ran 1`.

Not supported: NXDN 9600 (12.5 kHz), trunking and data calls.
