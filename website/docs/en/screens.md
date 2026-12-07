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

| List | Choosing | Linked |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Knob menu → *Talkgroups*: turn to move, **push** to link. The green dot marks the linked
talkgroup. To drop them all: menu → *Disconnect TG (4000)*. See [Talkgroups](talkgroups.md).

## Knob menu

| Menu | During or after a call |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Item | What it does |
|---|---|
| Link TG *n* (*callsign*) | Appears while a station is talking (or just talked) on a talkgroup you are not linked to: one push links it. The menu opens on this item during a call |
| Talkgroups | Choose a favourite and link it |
| Disconnect TG (4000) | Drop the dynamic talkgroups (shows the linked one, e.g. *Disconnect TG 724*) |
| Wi-Fi networks | Your saved networks with their signal; push one to switch to it |
| Web page (QR code) | Shows a QR code: point the phone camera at it to open the dashboard |
| Today | Calls, airtime and busiest talkgroups since midnight |
| Radio setup | What to program in your radio: frequency, color code, time slot, ID |
| Brightness | high, medium, low (saved) |
| Screen off | Backlight off; turn or push the knob to wake it |
| Screen timeout | never, 1, 5, 15 or 30 minutes without use (saved) |
| Battery saver | On battery, *high* brightness becomes *medium* (saved, default on) |
| Rotate screen | Turn the picture 180° (saved) |
| Send CW ID | Your callsign in Morse on the hotspot frequency |
| Firmware update | Checks for a new release and installs it (see [Updating](update.md)). Reads *Firmware update: vX ready* when one is waiting |
| Restart hotspot | Push twice to confirm |
| Back | Close the menu (or hold the knob) |

The menu scrolls; the bar on the right shows where you are. It opens on the item you used last and
closes by itself after 15 seconds without use (the pages below after 60 seconds).

## Web page QR code

![QR code](../assets/screens/tft-qr.png){ width="480" }

No IP address to type: open the menu, choose *Web page (QR code)* and point the phone camera at the
screen. When the hotspot is in its own access point (first setup), join its Wi-Fi first.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

The networks saved on the hotspot (up to 6), the one in use marked green, and the signal of each
one in reach (*not seen* when it is not). Turn to choose, **push** to switch: the hotspot connects
to that network and shows the result. If it does not answer, the hotspot goes back to trying all
saved networks, as at power-up. New networks are added on the web page, the console or the
[installer](web-installer.md).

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
