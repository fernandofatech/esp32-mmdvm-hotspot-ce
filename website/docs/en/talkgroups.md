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

## One talkgroup at a time

Turn it on with the switch on the web page or `set single 1`. When your radio calls a different
talkgroup, the call goes through as usual; when you release PTT, the hotspot drops the others (4000)
and links the new one again. You always end up on just the talkgroup you last called.

FreeDMR has the same idea built in: `SINGLE=1` in the [options](networks.md#options-rpto).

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

## XLX reflectors

On an XLX reflector, a private call to **4001–4026** selects module A–Z and 4000 disconnects;
then talk on TG 9, time slot 2. `tg 4001` links module A from the hotspot.
