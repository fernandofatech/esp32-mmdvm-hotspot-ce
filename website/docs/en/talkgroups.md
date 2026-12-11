# Talkgroups

With a single-channel radio, changing talkgroups used to mean dialling 4000 to drop the old one and
then keying up on the new one. This edition lets the **hotspot** do it.

## Link a talkgroup

| Where | How |
|---|---|
| Screen | **Push the knob** → *Talkgroups* → *Favourites* (or another option, [below](#on-the-screen-the-talkgroups-menu)), turn to the one you want, **push** to link |
| Web page | *DMR Mode → Talkgroups*: press **Link** on a favourite, type a number, or browse the list |
| Console | `tg 91` |

The hotspot sends a short call (about one second, no audio) to the talkgroup, exactly like keying
up on it from the radio, and the network adds it as a dynamic talkgroup. Others on that talkgroup
may see your callsign for a moment.

## On the screen: the Talkgroups menu

*Requested by users.* **Push the knob** → *Talkgroups* opens a small chooser:

| Option | What it does |
|---|---|
| *Favourites* | Your favourites, as before: turn, **push** to link |
| *All BrandMeister talkgroups* | The whole BrandMeister list by region: your own country first (the first three digits of your DMR ID), then *Worldwide* (numbers below 1000), then every other country. Open one, turn to a talkgroup, **push** to link it |
| *Type a talkgroup* | A number keyboard (up to 7 digits). The name shows when the number is in the BrandMeister list; **OK** links it |
| *Private call* | Type a callsign or a DMR ID: see [private call mode](#private-call-mode-new) below |
| *Static talkgroups (BM)* | Only when an API key is saved: the static talkgroups of the hotspot on BrandMeister or TGIF, see the [BrandMeister Manager](#bm-manager) |

**Hold** the knob to go back one step. Turning quickly through a long list moves five rows at a time.

The hotspot downloads the BrandMeister list (about 45 KB) the first time you open it, keeps it in
memory and saves a copy in its flash, so it is there after a restart; after seven days it is
downloaded again. Without internet the screen says so: **push** to try again.

| Talkgroups menu | All BrandMeister talkgroups | A region's list |
|---|---|---|
| ![Talkgroups menu](../assets/screens/tft-tg-menu.png) | ![BrandMeister regions](../assets/screens/tft-tg-bm-regions.png) | ![BrandMeister list](../assets/screens/tft-tg-bm-list.png) |

On the screen the chooser reads *Favourites (3)* (the number is how many favourites you saved),
*All BrandMeister talkgroups*, *Type a talkgroup* and *Private call*. The regions show how many
talkgroups each one has; inside a region the bottom line reads *push: link   hold: back*.

![Type a talkgroup](../assets/screens/tft-tg-type.png){ width="480" }

*Type a talkgroup*: turn to a digit and **push** to type it, *del* erases, **OK** links. The name
shows above the number as soon as it matches the BrandMeister list (here 724, *Brazil Nacional*).

## Private call mode (new)

!!! warning "Not tested on air yet"
    *Requested by users.* Private call mode is new in v2026.12.07.3 and has not been tested on the air
    yet. If you try it, please tell us how it went in [Help](help.md).

Call one station privately from a radio that only has talkgroup channels. **Push the knob** →
*Talkgroups* → *Private call*, type the callsign (or the DMR ID) and choose **OK**: the hotspot looks
it up on radioid.net and shows the name, the city and the ID. **Push** to start, **hold** to cancel.

| Callsign or DMR ID | PRIV on the screen | Cancel private call |
|---|---|---|
| ![Private call keyboard](../assets/screens/tft-tg-private.png) | ![PRIV marker](../assets/screens/tft-tg-priv-marker.png) | ![Cancel private call](../assets/screens/tft-tg-menu-priv.png) |

The keyboard says *Callsign or DMR ID, OK looks it up*: turn to a key, **push** to type it, *del*
erases, **OK** looks the station up.

While it is on:

- every call from your radio goes to the network as a **private call to that station**, whatever
  talkgroup the radio is set to. Calls to 4000 (disconnect) and 9990 (parrot) are not changed;
- the screen shows **PRIV** and the callsign at the top;
- it ends by itself after **10 minutes** without a call from your radio, or with
  *Cancel private call …* in the knob menu.

Console: `private PU2XYZ`, `private 7241234`, `private off`, and `private` to see the state.

!!! note
    Your radio still shows the talkgroup it called: the hotspot changes the destination on the way
    to the network. The answer comes back as a private call to your own DMR ID.

## Drop all talkgroups (4000)

| Where | How |
|---|---|
| Screen | **Push the knob** → *Disconnect TG (4000)* → **push** |
| Web page | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF and XLX receive a private call to 4000; FreeDMR, ADN and SystemX a group call to
TG 4000, which is what each of them expects. Static talkgroups (set in BrandMeister SelfCare or with
RPTO options) are not affected.

## BrandMeister Manager and TGIF Manager { #bm-manager }

!!! tip "Requested by users"
    Like the BM Manager of Pi-Star and WPSD: see, add and remove the **static** talkgroups of your
    hotspot on BrandMeister or TGIF, and drop the dynamic ones, from the hotspot itself.

!!! warning "Not tested on air yet"
    BrandMeister Manager and TGIF Manager are new and have not been tested on the air yet (they need
    your own API key). If you try them, please tell us how it went in [Help](help.md).

Static talkgroups stay linked on the network all the time, also after a reboot, until you remove
them. Dynamic ones (linked by keying up) drop after a while or with 4000.

The manager appears when the DMR master is BrandMeister (`*.brandmeister.network`) or TGIF
(`tgif.network`). It uses the ID your hotspot logs in with: the DMR ID, or the DMR ID followed by the
two ESSID digits (`724123401`). The card on the web page shows it.

### The API key

Changes need a personal key. The hotspot keeps it in its settings and never shows it again: the web
page and the console only say whether one is saved, and it is left out of the configuration export.

**BrandMeister**

1. Log in to [BrandMeister SelfCare](https://brandmeister.network/).
2. Open *Profile settings* (your callsign, top right) → *API keys* → *Add*.
3. Give it a name, create it and **copy the whole key** right away: it is long, and BrandMeister
   shows it only once.
4. Paste it on the hotspot: *DMR Mode → BrandMeister Manager → API key* → **Save key**, or
   `set bmkey <key>` on the [console](console.md).

Reading the list works without a key; adding, removing and dropping need it. The key must belong to
the account that owns the hotspot's DMR ID.

**TGIF**

1. Log in to [TGIF Self Care](https://tgif.network/).
2. Open *Static Talkgroups & API Tokens*, type the hotspot's exact ID (with the ESSID, as the card
   shows it), add a label if you like and create the token.
3. Copy it right away: TGIF shows it only once, and it works only for that ID. It is not the hotspot
   password.
4. Paste it on the hotspot: *DMR Mode → TGIF Manager → API key*, or `set tgifkey <token>`.

TGIF asks clients not to poll: the hotspot reads the list once when you open the page and after each
change; **Refresh** reads it again. TGIF has no API for dynamic talkgroups: use **Disconnect
talkgroups (4000)** for those. The timeslots offered follow what TGIF reports (simplex hotspots: TS2),
and so does the limit per timeslot.

### On the web page

*DMR Mode*, below *Talkgroups*: the static talkgroups with **✕** to remove one, a number and a
timeslot with **Add static** (TS2 by default), the dynamic talkgroups with **Drop dynamic
talkgroups** (BrandMeister only) and **Refresh**. Problems are explained on the card: no key, key
rejected (401), key not allowed for this ID (403), the network does not know the hotspot yet, no
internet.

!!! note "Which timeslot?"
    A simplex hotspot works on TS2, so TS2 is the default. Older BrandMeister setups used TS0 for
    simplex hotspots: if a static talkgroup does not come through on TS2, try TS0. **Drop dynamic
    talkgroups** clears TS0, TS1 and TS2.

### On the screen

With a key saved for the current network, **Push the knob** → *Talkgroups* has one more option,
*Static talkgroups (BM)* (or *(TGIF)*). It reads the list from the network:

- the first row, *+ Make TG 91 static*, makes the talkgroup you are linked to static (TS2). It only
  shows when that talkgroup is not static yet;
- turn to a static talkgroup and **push**: *Remove it from the static list?* **Push** removes it,
  **hold** cancels.

The line under the list shows *Asking the network...*, *Done* or what went wrong. The key itself is
set on the web page or the console.

### On the console

| Command | What it does |
|---|---|
| `bm static` | The static (and, on BrandMeister, dynamic) talkgroups of the hotspot |
| `bm add <tg> [slot]` | Add a static talkgroup (slot 2 when not given) |
| `bm del <tg> [slot]` | Remove a static talkgroup |
| `bm drop` | Drop the dynamic talkgroups (BrandMeister) |
| `set bmkey <key>` · `set tgifkey <token>` | Save the key; the answer is only *saved*. `set bmkey -` removes it |
| `get bmkey` · `get tgifkey` | *set* or *not set* (the key is never printed) |


## One talkgroup at a time

Turn it on with the switch on the web page or `set single 1`. When your radio calls a different
talkgroup, the call goes through as usual; when you release PTT, the hotspot drops the others (4000)
and links the new one again. You always end up on just the talkgroup you last called.

FreeDMR has the same idea built in: `SINGLE=1` in the [options](networks.md#options-rpto).

## Remote commands from your radio { #remote-commands }

!!! tip "Requested by users"
    Like Pi-Star's RemoteCommand: control the hotspot from the radio, handy when the screen and the
    web page are out of reach.

!!! warning "Not tested on air yet"
    Remote commands from the radio have not been tested on the air yet. If you try them, please tell us
    how it went in [Help](help.md).

Turn it on with the switch **Remote commands from my radio** on the DMR page of the web interface,
or `set rfcmd 1` on the console (off by default). Then a **private call** from your radio to one
of these IDs runs a command:

| Private call to | What happens |
|---|---|
| 999001 | Restart the hotspot (3 seconds later) |
| 999002 | Load the next saved profile (the screen says *No profiles* when none is saved) |
| 999003 | Log in to the DMR network again |
| 999004 | Send your callsign and the hotspot's IP address in CW on the hotspot frequency: listen on the radio when there is no screen |
| 999005 | Turn "one talkgroup at a time" on or off |

Program one private call contact per command in the radio. The rules:

- only calls from **your own DMR ID** (the one in the hotspot settings) count. Other radios in
  range calling the same number are ignored, and so is anything that comes from the network;
- the call is **not sent to the network**, and it does not link or drop any talkgroup;
- the screen shows *REMOTE COMMAND* with what was done, and the log a `[RFCMD]` line.

## SMS and GPS from your radio (BrandMeister) { #sms-gps }

Text messages and GPS positions from a DMR radio now pass through the hotspot in both directions,
like on a Pi-Star hotspot: the data preambles, the data header and its data blocks go to the network,
and messages from the network (an SMS for you) are played on the radio. The hotspot does not read the
text; the screen shows *SMS / data* with the source and the destination, and the log a
`[DMR] SMS/data` line. `stats` and `diag` count the data calls in both directions.

**Send a test SMS.** On BrandMeister, the SMS service **262993** answers messages. On the radio,
write a text message with the word `help`, send it as a **private** message to ID 262993 on the
hotspot's channel (TS2), and wait a few seconds: the answer, with the list of commands, comes back as
an SMS on the radio. The SMS format of the radio must match the **Brand** set in BrandMeister
SelfCare; if no answer comes, try the radio's other SMS format (on AnyTone: *Motorola*, *Hytera* or
*DMR standard*). On BrandMeister's own dashboard (*Last Heard*) the message shows as a data call from
your ID to 262993.

**GPS to APRS.** Radios with GPS send their position as a private data call to the BrandMeister APRS
gateway, ID **MCC + 999**: the first three digits are the country code of your BrandMeister master
(310999 in the USA, 262999 in Germany, 724999 in Brazil). In the radio, make a private contact to
that ID, choose it as the GPS destination and set an interval. In BrandMeister SelfCare, set your
APRS callsign, SSID, icon and **Brand**. A few minutes later the radio appears on
[aprs.fi](https://aprs.fi) under that callsign.

!!! note "BrandMeister services"
    262993 and the APRS gateway are BrandMeister services. On other networks the data calls pass
    through the hotspot the same way, but they are only answered where that network offers the service.

## Transmit time limit { #tot }

A transmission from your radio longer than the limit (**180 seconds** by default) stops going to the
network until you release PTT. It is the `Timeout` of MMDVMHost: a radio with a stuck PTT, or one left
on with the key pressed, does not block a talkgroup or a reflector for everyone. It works in every
mode (DMR, YSF, D-Star, P25, NXDN, M17 and C4FM > DMR). When it happens the screen shows *TX time
limit* and the log says so; the next transmission starts again from zero.

Set it on the web page (**Settings → Modem Settings**, card *RF Settings*, field *TX time limit*) or on the console with
`set tot 300`. `set tot 0` turns it off. `status` shows it (`tot_s`) and how many transmissions were
cut since the start (`tot_hits`).

## Favourites

Up to 16 talkgroups with a name, shown on the TALKGROUPS screen.

- Web page: **★ Add** next to a number or a catalogue entry, **✕** to remove.
- Console: `fav`, `fav add 91 World-wide`, `fav del 91`.

## The BrandMeister catalogue

On the web page, open **Browse BrandMeister talkgroups**: the official list (around 1,850
talkgroups in 155 countries) is loaded by your browser straight from
`api.brandmeister.network` (the screen keeps its own copy, see above). Choose a country, or search by
name or number, then **Link** or **★**.

!!! note
    Some regional talkgroups are not in BrandMeister's public list. Type their number instead.
    Other networks have no public list: use numbers and favourites.

To see which talkgroups are busy right now before you link one, turn the knob to the **BM LIVE**
page ([Screens](screens.md#bm-live)) or press **Watch** on the dashboard card *Active talkgroups
(BrandMeister)*: push on a row (or **Link**) to link it.

## XLX reflectors

On an XLX reflector, a private call to **4001–4026** selects module A–Z and 4000 disconnects;
then talk on TG 9, time slot 2. `tg 4001` links module A from the hotspot.
