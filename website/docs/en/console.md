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
| `telemetry` · `telemetry send` | What the anonymous ping sends, exactly, and the last result; `send` pings now. `set telemetry 0` turns it off, `set map 1` shows your callsign on the map ([Telemetry and privacy](privacy.md)) |
| `diag` | Readable check: Wi-Fi, DNS, master, latency, audio, modem, memory |
| `jitter` · `jitter result` | 30 s ping test to the DMR master: latency, jitter, lost pings and a verdict ([Diagnostics](diagnostics.md)) |
| `support` | The support file for bug reports, every secret removed ([Diagnostics](diagnostics.md)) |
| `aprs` · `aprs now` | APRS-IS position report: state and last result, or send one now ([Networks](networks.md)) |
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
| `xlx` | XLX reflector as the DMR network: reflector, module and link state ([Networks](networks.md#xlx)) |
| `xlx list [text]` | XLX reflectors (number, address, startup module, country), searched by `text` |
| `xlx link <nnn> [module]` | Use XLX reflector `nnn` as the DMR network, module A-Z (`xlx link 950 D`); no restart |
| `xlx module <A-Z>` | Another module on the same reflector |
| `xlx off` | Back to the DMR master (BrandMeister, TGIF, ...) |
| `private <call>` · `private <id>` · `private off` | Private call mode: calls from your radio go to that station ([Talkgroups](talkgroups.md)) |
| `bm static` | Static (and dynamic) talkgroups of the hotspot on BrandMeister or TGIF ([BrandMeister Manager](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Add or remove a static talkgroup (slot 2 when not given) |
| `bm drop` | Drop the dynamic talkgroups through the BrandMeister API |
| `unlink` | Drop the dynamic talkgroups (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Favourite talkgroups |
| `profile [list]` | Saved profiles (network, server, frequencies, talkgroup); `*` marks the active one. Passwords only as *set* / *not set* ([Networks](networks.md#profiles)) |
| `profile save <n> [name]` | Save the current network/radio settings as profile 1–5 |
| `profile load <n>` | Apply profile *n*, save it as the current settings and reconnect (no restart) |
| `profile rename <n> <name>` · `profile del <n>` | Rename or delete a profile |
| `hose [all\|country]` | BrandMeister talkgroups active right now (the BM LIVE page), live calls first; `all` / `country` change the filter. Connects to the feed for about 15 s ([Screens](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Power profile |
| `today` | Today's calls, airtime and busiest talkgroups, as JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|ysf2dmr\|off]` | Show or switch the active voice mode (no restart), with the modem counters. `ysf2dmr` is the C4FM > DMR cross mode |
| `xmode [tg <n>\|on]` | C4FM > DMR cross mode: talkgroup, DMR network state and counters; `xmode tg 91` chooses the talkgroup (saved, linked at once when the mode is active); `xmode on` switches to the mode ([C4FM radio on DMR talkgroups](crossmode.md)) |
| `ysf [link <n\|name\|host:port>\|unlink\|find <text>\|fav [<n>]]` | YSF: reflector, link state, last callers and packets in/out; link, unlink, search the reflector list, favourites ([Networks](networks.md#ysf-system-fusion)) |
| `ysf fcs <room>\|list [server]\|find <text>\|fav [<room>]` | FCS rooms: link a room (`00450`, `FCS00450` or `FCS004-50`), list the servers or the named rooms of one, search, favourite rooms. `ysf status` shows the linked room ([Networks](networks.md#fcs-rooms)) |
| `dstar [link <refl> <module>\|unlink\|find <text>\|fav [<refl> <module>]\|module <A-Z>]` | D-Star: reflector, link state, counters and last callers; link (`dstar link XLX123 B`), unlink, search the reflector list, favourites, this hotspot's module ([Networks](networks.md#d-star)) |
| `m17 [link <refl> <module>\|host <refl> <host> [port] <module>\|unlink\|parrot\|find <text>\|suffix <letter>\|txl <n>]` | M17: reflector, link state, counters and last callers; link (`m17 link M17-XOR C`), link a reflector that is not in the list, unlink, parrot test, search the reflector list, the hotspot suffix, TX level ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [host:port]\|unlink\|find <text>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: talkgroup, link state, last callers and packets in/out; link, unlink, search the reflector list, favourites, follow the radio. `p25 nac <hex>` and `nxdn ran <n>` set the access code of your radio ([Networks](networks.md#p25)) |
| `update [check\|install]` | Online update: state, ask GitHub, install the latest release ([Updating](update.md)) |
| `txtest` | 2 s test transmission (your ID to TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Same as the knob: turn right, turn left, push, hold |
| `screenshot` | The screen as base64 RGB565 (`tools/screenshot.py` makes a PNG) |
| `demo [0-3]` | Show a sample call on the screen (fictitious stations), for photos |
| `bootlogo reset` | Remove your own boot screen and go back to the default ([Screens](screens.md#custom-boot-screen)) |
| `calib` | RX and TX offsets and the BER of the last call from your radio ([Calibrate](screens.md#calibrate)) |
| `reboot` | Restart |
| `about` | Project, authors and license |

### Keys for `get` and `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (RF power 0–255), `server`, `server2`, `port`,
`password` (write only), `options`, `single` (0/1), `flip` (0/1), `batcal` ([battery calibration](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url`, and `privacy` (0/1: the screen shows a sample callsign, Wi-Fi name and
addresses, and only `demo` calls, until the next reboot). Quote values with spaces:
`set location "My Town"`.

`bmkey` and `tgifkey` are the API keys of the [BrandMeister and TGIF Manager](talkgroups.md#bm-manager):
`set bmkey <key>` answers only *saved*, `get bmkey` says *set* or *not set*, `set bmkey -` removes it.

Radio settings (`rx`, `tx`, `cc`, `power`) apply after `reboot`; network settings after `reconnect`.

`rxoffset` and `txoffset` (frequency correction in Hz, -100000 to 100000) are sent to the modem
at once, between transmissions, without a reboot. `caltx` (0/1, default 1): on the *Calibrate*
screen the TX offset follows the RX offset. `rfcmd` (0/1, default 0): [remote commands from your
radio](talkgroups.md#remote-commands). `tot` (seconds, 0 to 3600, default 180, 0 = off): [transmit time
limit](talkgroups.md#tot) for calls from your radio, every mode, applied at once.

## Machine-readable lines

Lines that start with `@` are JSON (`@status {...}`, `@stats {...}`), easy to parse from scripts.
`tools/console.py --json stats` prints only those.

## Screenshots

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
