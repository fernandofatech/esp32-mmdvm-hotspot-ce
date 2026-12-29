# Screens

The pocket hotspot has a power switch and one **knob**: **turn** it to move between the six
pages, **push** it to open the menu, **hold** it to go back. The dots at the bottom show which of the
six pages is on screen. All pictures below were taken from a real device with
`tools/screenshot.py`, using sample stations (`set privacy 1` and `demo`).

## During a call

![Call](../assets/screens/tft-call.png){ width="480" }

Who is talking (callsign, name, city, country and flag), the talkgroup and time slot, how long the
call has lasted, and a line on the world map from your hotspot to the station. **TX** at the top
means the hotspot is transmitting to your radio.

## Idle

![Idle](../assets/screens/tft-idle.png){ width="480" }

The last station heard stays on the screen with the time it was heard.

## Recent calls

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Network

![Network](../assets/screens/tft-network.png){ width="480" }

Connection state and master, the modes that are on, Wi-Fi network, signal and address.

## System

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

![Talkgroups menu](../assets/screens/tft-tg-menu.png){ width="480" }

| List | Choosing | Linked |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Knob menu → *Talkgroups* opens a chooser: *Favourites*, *All BrandMeister talkgroups* (the whole
official list, by region), *Type a talkgroup* and *Private call*. In a list, turn to move and
**push** to link; the green dot marks the linked talkgroup. To drop them all: menu →
*Disconnect TG (4000)*. Every option, with pictures: [Talkgroups](talkgroups.md#on-the-screen-the-talkgroups-menu).

## BrandMeister live { #bm-live }

!!! tip "Requested by users"
    The sixth page, **BM LIVE**, shows which BrandMeister talkgroups are busy right now, like
    [Hoseline](https://hose.brandmeister.network): talkgroup number and name, who is talking (with
    the flag of the callsign's country) and **now** while the call is on the air, or how long ago the
    last call ended. Live calls come first, then the most recent ones; six rows fit on the screen.

- **Filter**: *My country* (the default) shows the talkgroups of the country in your DMR ID, from
  its first three digits (724 Brazil: 724, 7240, 72411, ...). *All of BrandMeister* shows everything,
  including worldwide talkgroups such as 91. If your DMR ID has no country code, the page shows all.
- **Push** the knob to choose: the list stops moving, **turn** to move, **push** on a row to link
  that talkgroup (the same as linking it from the Talkgroups menu). Push on the *Filter* line to
  switch between *My country* and *All of BrandMeister* (saved). **Hold** to leave without linking.
- The page stays on the screen for up to 10 minutes without touching the knob. A call on your
  hotspot still takes over the screen, and the page comes back after it.
- The hotspot connects to the BrandMeister Last Heard feed **only while this page is on the screen**
  (or the dashboard card is watching, or the `hose` console command runs) and disconnects a few
  seconds after you leave it, so it never competes with your DMR audio. It does not connect while
  the screen sleeps.
- On other networks (TGIF, FreeDMR, ...) the page only says *BrandMeister only*. If the feed does not
  answer it shows *Feed unavailable* and keeps retrying.
- The web dashboard has the same list in the **Active talkgroups (BrandMeister)** card: press
  **Watch** (it only connects while Watch is on and the tab is visible), choose the filter, and
  **Link** a talkgroup.

## Knob menu

| Menu | During or after a call |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | What it does |
|---|---|
| Mode: *DMR* | The active voice mode: DMR, YSF, D-Star, P25, NXDN or Off. Push one to switch at once, no restart (see [Networks](networks.md#ysf-system-fusion)). Only the modes this firmware supports are listed |
| YSF reflectors | Only while YSF is the active mode (it then comes first): favourites, by country, all by name, type a number, add or remove the linked one from favourites, unlink. While YSF is active the talkgroup items are hidden |
| D-Star reflectors | Only while D-Star is the active mode (it then comes first): favourites, XLX / DCS, XRF, type an XLX number, then turn to the module letter and push; add or remove the linked one from favourites, unlink. While D-Star is active the talkgroup items are hidden |
| P25 talkgroups / NXDN talkgroups | Only while P25 or NXDN is the active mode (it then comes first): favourites, all talkgroups, type a talkgroup number, add or remove the linked one from favourites, unlink. The reflector number is the talkgroup (see [Networks](networks.md#p25)) |
| Link TG *n* (*callsign*) | Appears while a station is talking (or just talked) on a talkgroup you are not linked to: one push links it. The menu opens on this item during a call |
| Talkgroups | Favourites, every BrandMeister talkgroup by region, type a number, or a private call (see [Talkgroups](talkgroups.md)) |
| Cancel private call *callsign* | Appears only while private call mode is on: ends it |
| Disconnect TG (4000) | Drop the dynamic talkgroups (shows the linked one, e.g. *Disconnect TG 724*) |
| Wi-Fi networks | Your saved networks with their signal; push one to switch to it, or search for a new network and type its password with the knob |
| Web page (QR code) | Shows a QR code: point the phone camera at it to open the dashboard |
| Today | Calls, airtime and busiest talkgroups since midnight |
| Radio setup | What to program in your radio: frequency, color code, time slot, ID |
| Profiles | Your saved network/radio profiles, the active one with a green dot: push one to load it and reconnect without a restart; the last row saves the current settings as a new profile. With none saved it says how to make one (see [Networks](networks.md#profiles)) |
| Calibrate | Fine-tune the modem frequency by the BER of your radio's transmissions (see [Calibrate](#calibrate)) |
| Brightness | high, medium, low (saved) |
| Screen off | Backlight off; turn or push the knob to wake it |
| Screen timeout | never, 1, 5, 15 or 30 minutes without use (saved) |
| Battery saver | On battery, *high* brightness becomes *medium* (saved, default on) |
| Statistics | Anonymous usage ping on or off (default on). Off deletes this hotspot's record on the server. See [Telemetry and privacy](privacy.md) |
| Show on map | Only with Statistics on: your callsign on the [community map](map.md), location rounded to about 10 km (default off) |
| Rotate screen | Turn the picture 180° (saved) |
| Language | The screen language: English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Each push moves to the next one (saved) |
| Send CW ID | Your callsign in Morse on the hotspot frequency |
| Firmware update | Checks for a new release and installs it (see [Updating](update.md)). Reads *Firmware update: vX ready* when one is waiting |
| Credits | The version, who made the firmware, and the tribute to Gustavo, PU4BLA (see [Credits](#credits)) |
| Restart hotspot | Push twice to confirm |
| Back | Close the menu (or hold the knob) |

The menu scrolls; the bar on the right shows where you are. It opens on the item you used last and
closes by itself after 15 seconds without use (the pages below after 60 seconds).

## Screen language

!!! tip "Requested by users"
    The screen speaks English, Spanish, Portuguese, Italian, French, Japanese, Dutch and Simplified Chinese. Open the menu, go to
    **Language** and push the knob until the menu shows the language you want; it changes at once and
    is kept after a restart. The item always ends with *(Language)* in English, so you can find it
    even on a screen you cannot read. From the serial console: `set lang pt` (`en`, `es`, `pt`, `it`,
    `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

Until you choose a language, the screen follows the language of the browser used for the first setup (the web page tells the hotspot once); after any choice on the knob or the console, it stays as you set it.

## Custom boot screen

!!! tip "Requested by users"
    Put your own picture or callsign on the boot screen, straight from the web interface: **Settings →
    Hardware Settings**, card **Boot screen** (boards with a screen only).

| On the web page | On the hotspot |
|---|---|
| ![Boot screen card](../assets/screens/web/bootlogo.png) | ![Custom boot screen](../assets/screens/tft-bootlogo.png) |

- **Image**: choose a PNG, JPG, GIF or WebP file. It is fitted into the screen with a background
  colour (taken from the top-left corner of the picture, you can change it); *crop to fill* covers the
  whole area instead.
- **Text**: a callsign (up to 16 characters) and an optional smaller second line, with text and
  background colours. The text is made as large as it fits.

The preview shows exactly what the screen will show, with the strip at the bottom: the version and
the credits of the authors always stay there. **Save to hotspot** stores it and the hotspot shows it
for 3 seconds at once, then at every start. **Back to the default** removes it (also `bootlogo reset`
on the serial console).

## Web page QR code

![QR code](../assets/screens/tft-qr.png){ width="480" }

No IP address to type: open the menu, choose *Web page (QR code)* and point the phone camera at the
screen. When the hotspot is in its own access point (first setup), join its Wi-Fi first.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

The networks saved on the hotspot (up to 6), the one in use marked green, and the signal of each
one in reach (*not seen* when it is not). Turn to choose and **push** to open the network's options:

- **Connect**: the hotspot connects to that network and shows the result. If it does not answer, it
  goes back to trying all saved networks, as at power-up.
- **Forget this network**: erases the name and password from the hotspot. Push once, the row turns
  red with *Push again to forget*, and push again to confirm. If it is the network in use, the
  hotspot leaves it and looks for another saved network.
- **Back**, or holding the knob, returns to the list.

### Join a new network from the knob

!!! tip "Requested by users"
    Added in v2026.12.07.1 at the request of users: join a new Wi-Fi network with nothing but the knob, no
    phone or computer needed.

The last line of the list, *Search for networks...*, looks for the networks in reach.

| Networks in reach | Password keyboard |
|---|---|
| ![Networks in reach](../assets/screens/tft-wifi-scan.png) | ![Password keyboard](../assets/screens/tft-wifi-keyboard.png) |
| **Connecting** | **Wrong password** |
| ![Connecting](../assets/screens/tft-wifi-joining.png) | ![Wrong password](../assets/screens/tft-wifi-wrong.png) |

1. Push *Search for networks...*. After a few seconds the list shows the networks in reach,
   strongest first: the one in use (*in use*), the ones already saved (*saved*), open ones (*open*),
   a lock on those with a password and the signal in dBm. *Search again*, at the end, looks again.
2. Push a network. A saved one connects at once, and for one with a password a keyboard opens. An
   open network (no password) takes **two pushes**: the first only marks it with *again?*, so one
   push too many does not take you onto somebody's open network.
3. On the keyboard, **turn** to move from key to key (after the last key it starts again at the
   first) and **push** to type it. Bottom row: `ABC`/`abc` upper or lower case, `#+=` symbols,
   `space`, `del` erases the last character, `hide`/`show` hides the password, `OK` connects. A
   Wi-Fi password has at least 8 characters.
4. While it connects the screen shows *Connecting to ...*. When it works, the network is **saved**
   in a free slot (the same slot if that name is already saved; with all 6 slots in use, the last
   one that is neither the default nor in use is replaced) and the hotspot carries on with it,
   DMR network included. When it does not, the keyboard comes back with what you typed, ready to fix,
   and the reason: *check the password* (password refused), *network not found* (out of reach or
   5 GHz only), *got no IP* (joined, but the network handed out no address) or *no answer* (the
   network did not answer). The hotspot waits up to 30 s, and up to 45 s once it has joined and only
   the address is missing: a phone hotspot, an iPhone above all, is slow to wake up. On an iPhone,
   turn on *Maximize Compatibility* and keep the Personal Hotspot screen open while it connects.

**Hold** goes back one step: keyboard, list of networks, saved networks, menu. Networks can still be
added on the web page, the console or the [installer](web-installer.md) as well.

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

Since local midnight: number of calls (and how many came from your radio), airtime, the longest
call, and the busiest talkgroups. The same data on the console: `today`.

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

Everything your radio's channel needs, in large type: frequency, color code, time slot, a
talkgroup to start with, and your DMR ID. Handy when programming a radio away from home.

## Calibrate { #calibrate }

!!! tip "Requested by users"
    Like the calibration in Pi-Star (MMDVMCal), but on the knob, with no computer.

!!! warning "Not tested on air yet"
    The Calibrate screen works, but calibrating by the BER of a real radio has not been tested on the
    air yet. If you try it, please tell us how it went in [Help](help.md).

A cheap MMDVM_HS modem is often a few hundred Hz off frequency. The hotspot still decodes your
radio, but with errors: choppy or robotic audio on the network, `RS FAILED` in the log.
**Push the knob** and choose *Calibrate*:

- the big number on the left is the **RX offset** in Hz; on the right, the **BER** (bit error
  rate) of your radio's transmission, live while you talk and kept afterwards: green below 1 %,
  yellow below 3 %, red above;
- **key up on your radio** and talk for a few seconds. Any talkgroup will do: while this screen
  is open, nothing is sent to the network;
- **turn** the knob to move the offset by 25 Hz (a quick spin moves 100 Hz). The modem gets the
  new value as soon as you release PTT, without a restart (*applying after this call...* is shown
  meanwhile);
- key up again and compare. Each transmission adds an entry to the history below (offset and BER,
  newest first);
- **push** saves the offset with the lowest BER; **hold** leaves and puts the old values back.

The TX offset moves by the same amount (*(follows RX)* on the screen), because RX and TX share the
same crystal on these modems. To calibrate RX only: `set caltx 0` on the console. The offsets are
also on the web page (*Modem Settings*, *RF Settings*, with the BER of the last call) and on the
console: `calib`, `set rxoffset -150`.

A good result is a BER below 1 %. If it never goes under 3 %, check the distance, the color code
and the antenna before going further than about 2 kHz either way.

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

Opening the page checks GitHub for the latest release. When there is a newer one, push once to arm
and once more to install; the progress shows on the screen and the hotspot restarts by itself. See
[Updating](update.md).

## Credits

![Credits](../assets/screens/tft-credits.png){ width="480" }

Menu → *Credits*: the version, the original firmware by PD2EMC & PD8JO, the modem firmware by
CA6JAU, the Community Edition by PU2TQF, and the tribute to Gustavo, PU4BLA (Silent Key 2024). See
[In memory of PU4BLA](in-memory.md).

### Where to see the version

The version (for example *v2026.12.07.3*) is in large type on the boot screen, at the bottom left
of the menus and lists, in *Credits*, in the footer of the web page, and with `version` on the
serial console. Please quote it when you report a problem.

## Web interface

![Dashboard](../assets/screens/web/dashboard.png)

*Dashboard*: the live screen of the hotspot with the same controls as the knob, the last calls, and the state of every mode and service.

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: network, port, password (never shown again once saved), fallback master, options,
and the **Talkgroups** card with favourites, the BrandMeister catalogue, the disconnect button and
"one talkgroup at a time".

### Languages

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

The web interface speaks English, Spanish, Portuguese, Italian, French, Japanese, Dutch and Simplified Chinese. It follows the
browser language; the selector at the top right (EN, ES, PT, IT, FR, JA, NL, ZH) changes it, and the choice
is kept in that browser.

### Live { #live }

!!! tip "Requested by users"
    A full-screen page that shows who is talking on a world map. Use it on a tablet or phone next to
    the radio, a TV on the wall, or a live stream (OBS).

![Live during a call](../assets/screens/web/live-call.png)

Open `http://<hotspot>/live`, *Live* in the menu, or *⛶ Live* on the *On Air* card of the dashboard.
During a call:

- a line leaves the caller's country and reaches your station along the shortest path over the
  globe, and the map zooms in to show both ends;
- the card shows the callsign with its flag, name, city, state and country, talkgroup and its name,
  slot, duration, the approximate distance to you (from the centre of the caller's country to
  your locator square, also written over the arc), and the talker alias when the radio sends one;
- a call from your own radio (*RF*) is green, and the map zooms in on your area.

When nobody talks, the map shows the world centred on your station, a dot for each country of the
last stations heard, and the list on the right with each station's transmission time (⏱). The top bar shows your callsign, locator square,
mode, network and how many calls and minutes of audio there were today.

![Live while idle](../assets/screens/web/live-idle.png)

**Privacy:** the page never shows your exact position, only the 4-character locator square (about
100 × 200 km). Callers appear at the centre of their country. To hide even the square, add `?hideme`.

**Light:** the map, script and style stay in the browser cache (about 15 KB compressed, downloaded
once). After that the page only fetches a JSON under 1 KB: every 1.5 s during a call, every 3 s when
idle, and nothing while the tab is hidden. The hotspot builds that JSON at most every 0.7 s, so
several open screens cost the same as one. Animations use only what the browser accelerates, and
stop when the system has *reduce motion* on.

| Address | What for |
|---|---|
| `/live` | Map, card and list (TV, tablet) |
| `/live?view=map` | Without the list |
| `/live?view=card` | Only the caller card, filling the window (browser source in OBS) |
| `/live?view=card&bg=clear` | The same with a transparent background, over the camera |
| `/live?hideme` | Without your position on the map |

The ♫ button plays two short beeps when a call starts (off by default; the choice is kept in the
browser). ⛶ switches to full screen, and the screen stays on while the page is open, where the
browser allows it. In portrait the map sits in a band at the top and the list below. It uses the
same login as the other pages.

<img src="../assets/screens/web/live-phone.png" alt="Live on a phone" width="260">

!!! tip "In a live stream with OBS"
    Add a *Browser Source* with `http://<hotspot>/live?view=card&bg=clear`, width 1280 and height
    320, and put it in a corner of the scene. The text follows the size of the source. With the web
    login on, sign in once through the source's *Interact* button.

![Card for OBS](../assets/screens/web/live-obs.png)

## Your own screenshots

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
