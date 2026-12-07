# Serial console

Connect the hotspot by USB and open any serial terminal at **115200 baud**. Type `help`. The console
needs no password: physical access to the USB port is the authorisation. Secrets are never printed.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Commands

| Command | What it does |
|---|---|
| `help` | List of commands |
| `version` | The Community Edition version of this firmware (quote it in bug reports) |
| `status` | One line of JSON: firmware, memory, Wi-Fi, network, frequencies, battery |
| `stats` | Network and audio counters as JSON (see [Diagnostics](diagnostics.md)) |
| `diag` | Readable check: Wi-Fi, DNS, master, latency, audio, modem, memory |
| `log on` / `log off` | Show or hide the live log on this port |
| `logs [n]` | The last *n* log lines (default 40) |
| `wifi list` | Saved networks (no passwords); `*` marks the one in use |
| `wifi use <slot>` | Connect to the network saved in that slot now |
| `wifi scan` | Networks in reach, with signal and channel |
| `wifi add <ssid> [password]` | Save a network in the first free slot. Quote names with spaces |
| `wifi del <slot>` | Clear slot 0–5 |
| `get <key>` / `set <key> <value>` | Read or change a setting (saved at once) |
| `reconnect` | Log in to the DMR network again |
| `tg <number>` | Link a talkgroup |
| `private <call>` · `private <id>` · `private off` | Private call mode: calls from your radio go to that station ([Talkgroups](talkgroups.md)) |
| `unlink` | Drop the dynamic talkgroups (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Favourite talkgroups |
| `power [performance\|balanced\|saver]` | Power profile |
| `today` | Today's calls, airtime and busiest talkgroups, as JSON |
| `update [check\|install]` | Online update: state, ask GitHub, install the latest release ([Updating](update.md)) |
| `txtest` | 2 s test transmission (your ID to TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Same as the knob: turn right, turn left, push, hold |
| `screenshot` | The screen as base64 RGB565 (`tools/screenshot.py` makes a PNG) |
| `demo [0-3]` | Show a sample call on the screen (fictitious stations), for photos |
| `bootlogo reset` | Remove your own boot screen and go back to the default ([Screens](screens.md#custom-boot-screen)) |
| `reboot` | Restart |
| `about` | Project, authors and license |

### Keys for `get` and `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (RF power 0–255), `server`, `server2`, `port`,
`password` (write only), `options`, `single` (0/1), `flip` (0/1), `lang` (en, es, pt, it, fr, ja), `lat`, `lon`, `location`,
`description`, `url`, and `privacy` (0/1: the screen shows a sample callsign, Wi-Fi name and
addresses, and only `demo` calls, until the next reboot). Quote values with spaces:
`set location "My Town"`.

Radio settings (`rx`, `tx`, `cc`, `power`) apply after `reboot`; network settings after `reconnect`.

## Machine-readable lines

Lines that start with `@` are JSON (`@status {...}`, `@stats {...}`), easy to parse from scripts.
`tools/console.py --json stats` prints only those.

## Screenshots

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
