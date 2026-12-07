# Screens

The pocket hotspot has a power switch and one **knob**: **turn** it to move between the five
pages, **push** it to open the menu, **hold** it to go back. The dots at the bottom show which of the
five pages is on screen. All pictures below were taken from a real device with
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

## Knob menu

| Menu | During or after a call |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | What it does |
|---|---|
| Link TG *n* (*callsign*) | Appears while a station is talking (or just talked) on a talkgroup you are not linked to: one push links it. The menu opens on this item during a call |
| Talkgroups | Favourites, every BrandMeister talkgroup by region, type a number, or a private call (see [Talkgroups](talkgroups.md)) |
| Cancel private call *callsign* | Appears only while private call mode is on: ends it |
| Disconnect TG (4000) | Drop the dynamic talkgroups (shows the linked one, e.g. *Disconnect TG 724*) |
| Wi-Fi networks | Your saved networks with their signal; push one to switch to it, or search for a new network and type its password with the knob |
| Web page (QR code) | Shows a QR code: point the phone camera at it to open the dashboard |
| Today | Calls, airtime and busiest talkgroups since midnight |
| Radio setup | What to program in your radio: frequency, color code, time slot, ID |
| Brightness | high, medium, low (saved) |
| Screen off | Backlight off; turn or push the knob to wake it |
| Screen timeout | never, 1, 5, 15 or 30 minutes without use (saved) |
| Battery saver | On battery, *high* brightness becomes *medium* (saved, default on) |
| Rotate screen | Turn the picture 180° (saved) |
| Language | The screen language: English, Español, Português, Italiano, Français, 日本語. Each push moves to the next one (saved) |
| Send CW ID | Your callsign in Morse on the hotspot frequency |
| Firmware update | Checks for a new release and installs it (see [Updating](update.md)). Reads *Firmware update: vX ready* when one is waiting |
| Credits | The version, who made the firmware, and the tribute to Gustavo, PU4BLA (see [Credits](#credits)) |
| Restart hotspot | Push twice to confirm |
| Back | Close the menu (or hold the knob) |

The menu scrolls; the bar on the right shows where you are. It opens on the item you used last and
closes by itself after 15 seconds without use (the pages below after 60 seconds).

## Screen language

!!! tip "Requested by users"
    The screen speaks English, Spanish, Portuguese, Italian, French and Japanese. Open the menu, go to
    **Language** and push the knob until the menu shows the language you want; it changes at once and
    is kept after a restart. The item always ends with *(Language)* in English, so you can find it
    even on a screen you cannot read. From the serial console: `set lang pt` (`en`, `es`, `pt`, `it`,
    `fr`, `ja`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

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
one in reach (*not seen* when it is not). Turn to choose, **push** to switch: the hotspot connects
to that network and shows the result. If it does not answer, the hotspot goes back to trying all
saved networks, as at power-up.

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
2. Push a network. A saved one connects at once, an open one connects without a password, and for
   the others a keyboard opens.
3. On the keyboard, **turn** to move from key to key (after the last key it starts again at the
   first) and **push** to type it. Bottom row: `ABC`/`abc` upper or lower case, `#+=` symbols,
   `space`, `del` erases the last character, `hide`/`show` hides the password, `OK` connects. A
   Wi-Fi password has at least 8 characters.
4. While it connects the screen shows *Connecting to ...*. When it works, the network is **saved**
   in a free slot (the same slot if that name is already saved; with all 6 slots in use, the last
   one that is neither the default nor in use is replaced) and the hotspot carries on with it,
   DMR network included. When it does not, the keyboard comes back with *Did not connect: check the
   password* and what you typed, ready to fix.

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

The web interface speaks English, Spanish, Portuguese, Italian, French and Japanese. It follows the
browser language; the selector at the top right (EN, ES, PT, IT, FR, JA) changes it, and the choice
is kept in that browser.

## Your own screenshots

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
