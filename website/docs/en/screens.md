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

![Menu](../assets/screens/tft-menu.png){ width="480" }

| Item | What it does |
|---|---|
| Talkgroups | Choose a favourite and link it |
| Disconnect TG (4000) | Drop the dynamic talkgroups (shows the linked one, e.g. *Disconnect TG 724*) |
| Web page (QR code) | Shows a QR code: point the phone camera at it to open the dashboard |
| Brightness | high, medium, low (push again to change) |
| Screen off | Backlight off; turn or push the knob to wake it |
| Screen timeout | never, 1, 5, 15 or 30 minutes without use (saved) |
| Rotate screen | Turn the picture 180° (saved) |
| Send CW ID | Your callsign in Morse on the hotspot frequency |
| Restart hotspot | Push twice to confirm |
| Back | Close the menu (or hold the knob) |

The menu scrolls; the bar on the right shows where you are. It opens on the item you used last and
closes by itself after 15 seconds without use.

## Web page QR code

![QR code](../assets/screens/tft-qr.png){ width="480" }

No IP address to type: open the menu, choose *Web page (QR code)* and point the phone camera at the
screen. When the hotspot is in its own access point (first setup), join its Wi-Fi first.

## Web interface

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: network, port, password (never shown again once saved), fallback master, options,
and the **Talkgroups** card with favourites, the BrandMeister catalogue, the disconnect button and
"one talkgroup at a time".

## Your own screenshots

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
