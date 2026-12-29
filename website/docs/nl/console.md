# Seriële console

Sluit de hotspot via USB aan en open een willekeurige seriële terminal op **115200 baud**. Typ `help`.
De console vraagt geen wachtwoord: fysieke toegang tot de USB-poort is de autorisatie. Geheimen worden
nooit getoond.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Commando's

| Commando | Wat het doet |
|---|---|
| `help` | Lijst met commando's |
| `version` | De Community Edition-versie van deze firmware (vermeld die in bugmeldingen) |
| `status` | Eén regel JSON: firmware, geheugen, wifi, netwerk, frequenties, accu |
| `stats` | Netwerk- en audiotellers als JSON (zie [Diagnose](diagnostics.md)) |
| `telemetry` · `telemetry send` | Wat de anonieme ping precies verstuurt, en het laatste resultaat; `send` pingt nu. `set telemetry 0` zet hem uit, `set map 1` toont je roepnaam op de kaart ([Telemetrie en privacy](privacy.md)) |
| `diag` | Leesbare controle: wifi, DNS, master, latency, audio, modem, geheugen |
| `jitter` · `jitter result` | Pingtest van 30 s naar de DMR-master: latency, jitter, verloren pings en een oordeel ([Diagnose](diagnostics.md)) |
| `support` | Het supportbestand voor bugmeldingen, met alle geheimen verwijderd ([Diagnose](diagnostics.md)) |
| `aprs` · `aprs now` | APRS-IS-positierapport: status en laatste resultaat, of stuur er nu een ([Netwerken](networks.md)) |
| `log on` / `log off` | Het live log op deze poort tonen of verbergen |
| `logs [n]` | De laatste *n* logregels (standaard 40) |
| `wifi list` | Opgeslagen netwerken (zonder wachtwoorden); `*` markeert het netwerk dat in gebruik is |
| `wifi use <slot>` | Nu verbinden met het netwerk dat in die slot is opgeslagen |
| `wifi scan` | Netwerken binnen bereik, met signaal en kanaal |
| `wifi add <ssid> [password]` | Een netwerk opslaan in de eerste vrije slot. Zet namen met spaties tussen aanhalingstekens |
| `wifi del <slot>` | Slot 0–5 wissen |
| `get <key>` / `set <key> <value>` | Een instelling lezen of wijzigen (meteen opgeslagen) |
| `reconnect` | Opnieuw inloggen op het DMR-netwerk |
| `tg <number>` | Een talkgroup koppelen |
| `xlx` | XLX-reflector als DMR-netwerk: reflector, module en koppelstatus ([Netwerken](networks.md#xlx)) |
| `xlx list [text]` | XLX-reflectors (nummer, adres, startmodule, land), gezocht op `text` |
| `xlx link <nnn> [module]` | XLX-reflector `nnn` als DMR-netwerk gebruiken, module A-Z (`xlx link 950 D`); geen herstart |
| `xlx module <A-Z>` | Een andere module op dezelfde reflector |
| `xlx off` | Terug naar de DMR-master (BrandMeister, TGIF, ...) |
| `private <call>` · `private <id>` · `private off` | Privé-oproepmodus: oproepen van je portofoon gaan naar dat station ([Talkgroups](talkgroups.md)) |
| `bm static` | Statische (en dynamische) talkgroups van de hotspot op BrandMeister of TGIF ([BrandMeister Manager](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Een statische talkgroup toevoegen of verwijderen (slot 2 als er geen is opgegeven) |
| `bm drop` | De dynamische talkgroups loskoppelen via de BrandMeister API |
| `unlink` | De dynamische talkgroups loskoppelen (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Favoriete talkgroups |
| `profile [list]` | Opgeslagen profielen (netwerk, server, frequenties, talkgroup); `*` markeert het actieve. Wachtwoorden alleen als *set* / *not set* ([Netwerken](networks.md#profiles)) |
| `profile save <n> [name]` | De huidige netwerk-/radio-instellingen opslaan als profiel 1–5 |
| `profile load <n>` | Profiel *n* toepassen, opslaan als huidige instellingen en opnieuw verbinden (geen herstart) |
| `profile rename <n> <name>` · `profile del <n>` | Een profiel hernoemen of verwijderen |
| `hose [all\|country]` | BrandMeister-talkgroups die nu actief zijn (de pagina BM LIVE), lopende oproepen eerst; `all` / `country` wijzigen het filter. Verbindt ongeveer 15 s met de feed ([Schermen](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Energieprofiel |
| `today` | De oproepen van vandaag, zendtijd en drukste talkgroups, als JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|ysf2dmr\|off]` | De actieve spraakmodus tonen of wisselen (geen herstart), met de modemtellers. `ysf2dmr` is de crossmode C4FM > DMR |
| `xmode [tg <n>\|on]` | Crossmode C4FM > DMR: talkgroup, status van het DMR-netwerk en tellers; `xmode tg 91` kiest de talkgroup (opgeslagen, meteen gekoppeld als de modus actief is); `xmode on` schakelt naar de modus ([C4FM-portofoon op DMR-talkgroups](crossmode.md)) |
| `ysf [link <n\|name\|host:port>\|unlink\|find <text>\|fav [<n>]]` | YSF: reflector, koppelstatus, laatste stations en pakketten in/uit; koppelen, ontkoppelen, de reflectorlijst doorzoeken, favorieten ([Netwerken](networks.md#ysf-system-fusion)) |
| `ysf fcs <room>\|list [server]\|find <text>\|fav [<room>]` | FCS-rooms: een room koppelen (`00450`, `FCS00450` of `FCS004-50`), de servers of de rooms met naam van één server tonen, zoeken, favoriete rooms. `ysf status` toont de gekoppelde room ([Netwerken](networks.md#fcs-rooms)) |
| `dstar [link <refl> <module>\|unlink\|find <text>\|fav [<refl> <module>]\|module <A-Z>]` | D-Star: reflector, koppelstatus, tellers en laatste stations; koppelen (`dstar link XLX123 B`), ontkoppelen, de reflectorlijst doorzoeken, favorieten, de module van deze hotspot ([Netwerken](networks.md#d-star)) |
| `m17 [link <refl> <module>\|host <refl> <host> [port] <module>\|unlink\|parrot\|find <text>\|suffix <letter>\|txl <n>]` | M17: reflector, koppelstatus, tellers en laatste stations; koppelen (`m17 link M17-XOR C`), een reflector koppelen die niet in de lijst staat, ontkoppelen, papegaaitest, de reflectorlijst doorzoeken, het achtervoegsel van de hotspot, TX-niveau ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [host:port]\|unlink\|find <text>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: talkgroup, koppelstatus, laatste stations en pakketten in/uit; koppelen, ontkoppelen, de reflectorlijst doorzoeken, favorieten, de portofoon volgen. `p25 nac <hex>` en `nxdn ran <n>` stellen de toegangscode van je portofoon in ([Netwerken](networks.md#p25)) |
| `update [check\|install]` | Online update: status, GitHub raadplegen, de nieuwste release installeren ([Bijwerken](update.md)) |
| `txtest` | Testuitzending van 2 s (je ID naar TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Hetzelfde als de draaiknop: rechtsom, linksom, indrukken, vasthouden |
| `screenshot` | Het scherm als base64 RGB565 (`tools/screenshot.py` maakt er een PNG van) |
| `demo [0-3]` | Een voorbeeldoproep op het scherm tonen (fictieve stations), voor foto's |
| `bootlogo reset` | Je eigen opstartscherm verwijderen en terug naar de standaard ([Schermen](screens.md#custom-boot-screen)) |
| `calib` | RX- en TX-offsets en de BER van de laatste oproep van je portofoon ([Kalibreren](screens.md#calibrate)) |
| `reboot` | Herstarten |
| `about` | Project, auteurs en licentie |

### Sleutels voor `get` en `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (zendvermogen 0–255), `server`, `server2`, `port`,
`password` (alleen schrijven), `options`, `single` (0/1), `flip` (0/1), `batcal` ([accukalibratie](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url`, en `privacy` (0/1: het scherm toont een voorbeeldroepnaam, wifinaam en
adressen, en alleen `demo`-oproepen, tot de volgende herstart). Zet waarden met spaties tussen
aanhalingstekens: `set location "Mijn Stad"`.

`bmkey` en `tgifkey` zijn de API-sleutels van de [BrandMeister en TGIF Manager](talkgroups.md#bm-manager):
`set bmkey <key>` antwoordt alleen *saved*, `get bmkey` zegt *set* of *not set*, `set bmkey -`
verwijdert hem.

Radio-instellingen (`rx`, `tx`, `cc`, `power`) gelden na `reboot`; netwerkinstellingen na `reconnect`.

`rxoffset` en `txoffset` (frequentiecorrectie in Hz, -100000 tot 100000) gaan meteen naar de modem,
tussen uitzendingen door, zonder herstart. `caltx` (0/1, standaard 1): op het scherm *Calibrate*
volgt de TX-offset de RX-offset. `rfcmd` (0/1, standaard 0): [commando's op afstand vanaf je
portofoon](talkgroups.md#remote-commands). `tot` (seconden, 0 tot 3600, standaard 180, 0 = uit): [zendtijdlimiet](talkgroups.md#tot)
voor oproepen van je portofoon, in elke modus, meteen toegepast.

## Machineleesbare regels

Regels die met `@` beginnen zijn JSON (`@status {...}`, `@stats {...}`), makkelijk te verwerken in
scripts. `tools/console.py --json stats` toont alleen die regels.

## Schermafbeeldingen

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
