# Console seriale

Collega l'hotspot via USB e apri un qualsiasi terminale seriale a **115200 baud**. Digita `help`. La console
non richiede password: l'accesso fisico alla porta USB è l'autorizzazione. I dati segreti non vengono mai stampati.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Comandi

| Comando | Cosa fa |
|---|---|
| `help` | Elenco dei comandi |
| `version` | La versione Community Edition di questo firmware (indicala quando segnali un bug) |
| `status` | Una riga di JSON: firmware, memoria, Wi-Fi, rete, frequenze, batteria |
| `stats` | Contatori di rete e audio in JSON (vedi [Diagnostica](diagnostics.md)) |
| `telemetry` · `telemetry send` | Mostra esattamente cosa invia il ping anonimo e l'ultimo risultato; `send` lo invia subito. `set telemetry 0` lo spegne, `set map 1` mostra il nominativo sulla mappa ([Telemetria e privacy](privacy.md)) |
| `diag` | Controllo leggibile: Wi-Fi, DNS, master, latenza, audio, modem, memoria |
| `jitter` · `jitter result` | Test di ping di 30 s verso il master DMR: latenza, jitter, ping persi e un esito ([Diagnostica](diagnostics.md)) |
| `support` | Il file di supporto per le segnalazioni di bug, senza alcun segreto ([Diagnostica](diagnostics.md)) |
| `aprs` · `aprs now` | Rapporto di posizione APRS-IS: stato e ultimo esito, o inviane uno ora ([Reti](networks.md)) |
| `log on` / `log off` | Mostra o nasconde il log in tempo reale su questa porta |
| `logs [n]` | Le ultime *n* righe di log (40 di default) |
| `wifi list` | Reti salvate (senza password); `*` indica quella in uso |
| `wifi use <slot>` | Si collega subito alla rete salvata in quello slot |
| `wifi scan` | Reti nel raggio di ricezione, con segnale e canale |
| `wifi add <ssid> [password]` | Salva una rete nel primo slot libero. Usa le virgolette per i nomi con spazi |
| `wifi del <slot>` | Svuota lo slot 0–5 |
| `get <key>` / `set <key> <value>` | Legge o modifica un'impostazione (salvata subito) |
| `reconnect` | Effettua di nuovo il login alla rete DMR |
| `tg <number>` | Collega un talkgroup |
| `private <call>` · `private <id>` · `private off` | Modalità chiamata privata: le chiamate della radio vanno a quella stazione ([Talkgroup](talkgroups.md)) |
| `bm static` | Talkgroup statici (e dinamici) dell'hotspot su BrandMeister o TGIF ([gestione BrandMeister](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Aggiunge o rimuove un talkgroup statico (slot 2 se non indicato) |
| `bm drop` | Scollega i talkgroup dinamici tramite l'API di BrandMeister |
| `unlink` | Scollega i talkgroup dinamici (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroup preferiti |
| `profile [list]` | Profili salvati (rete, server, frequenze, talkgroup); `*` indica quello attivo. Password solo come *set* / *not set* ([Reti](networks.md#profili)) |
| `profile save <n> [nome]` | Salva le impostazioni attuali di rete e radio come profilo 1–5 |
| `profile load <n>` | Applica il profilo *n*, lo salva come impostazioni attuali e riconnette (senza riavvio) |
| `profile rename <n> <nome>` · `profile del <n>` | Rinomina o elimina un profilo |
| `hose [all\|country]` | Talkgroup di BrandMeister attivi adesso (la pagina BM LIVE), prima le chiamate in corso; `all` / `country` cambiano il filtro. Si collega al flusso per circa 15 s ([Schermate](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Profilo di alimentazione |
| `today` | Chiamate, tempo in aria e talkgroup più attivi di oggi, in JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|off]` | Mostra o cambia il modo voce attivo (senza riavvio), con i contatori del modem |
| `ysf [link <n\|nome\|host:porta>\|unlink\|find <testo>\|fav [<n>]]` | YSF: reflector, stato del collegamento, ultimi chiamanti e pacchetti in/out; collega, scollega, cerca nell'elenco, preferiti ([Reti](networks.md#ysf-system-fusion)) |
| `dstar [link <refl> <modulo>\|unlink\|find <testo>\|fav [<refl> <modulo>]\|module <A-Z>]` | D-Star: reflector, stato del collegamento, contatori e ultimi chiamanti; collega (`dstar link XLX123 B`), scollega, cerca nell'elenco, preferiti, modulo di questo hotspot ([Reti](networks.md#d-star)) |
| `m17 [link <refl> <modulo>\|host <refl> <host> [porta] <modulo>\|unlink\|parrot\|find <testo>\|suffix <lettera>\|txl <n>]` | M17: reflector, stato del collegamento, contatori e ultimi chiamanti; collega (`m17 link M17-XOR C`), collega un reflector che non è nell'elenco, scollega, test pappagallo, cerca nell'elenco, suffisso dell'hotspot, livello TX ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [host:porta]\|unlink\|find <testo>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: talkgroup, stato del collegamento, ultimi chiamanti e pacchetti in/out; collega, scollega, cerca nell'elenco, preferiti, segui la radio. `p25 nac <hex>` e `nxdn ran <n>` impostano il codice di accesso della tua radio ([Reti](networks.md#p25)) |
| `update [check\|install]` | Aggiornamento online: stato, interroga GitHub, installa l'ultima release ([Aggiornamento](update.md)) |
| `txtest` | Trasmissione di prova di 2 s (il tuo ID verso TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Scorre le pagine dello schermo come la manopola: ruota a destra, ruota a sinistra, premi, tieni premuto |
| `screenshot` | Lo schermo come RGB565 in base64 (`tools/screenshot.py` crea un PNG) |
| `demo [0-3]` | Mostra una chiamata di esempio sullo schermo (stazioni fittizie), per le foto |
| `bootlogo reset` | Rimuove la tua schermata di avvio e torna a quella predefinita ([Schermate](screens.md#schermata-di-avvio-personalizzata)) |
| `calib` | Offset RX e TX e il BER dell'ultima chiamata della tua radio ([Calibrate](screens.md#calibrate)) |
| `reboot` | Riavvia |
| `about` | Progetto, autori e licenza |

### Chiavi per `get` e `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potenza RF 0–255), `server`, `server2`, `port`,
`password` (solo scrittura), `options`, `single` (0/1), `flip` (0/1), `batcal` ([calibrazione della batteria](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url` e `privacy` (0/1: lo schermo mostra un nominativo, un nome Wi-Fi e degli
indirizzi di esempio, e solo le chiamate di `demo`, fino al prossimo riavvio). Usa le virgolette per i valori con spazi:
`set location "My Town"`.

`bmkey` e `tgifkey` sono le chiavi API della [gestione BrandMeister e TGIF](talkgroups.md#bm-manager):
`set bmkey <chiave>` risponde solo *saved*, `get bmkey` dice *set* o *not set* e `set bmkey -` la elimina.

Le impostazioni radio (`rx`, `tx`, `cc`, `power`) si applicano dopo `reboot`; quelle di rete dopo `reconnect`.

`rxoffset` e `txoffset` (correzione di frequenza in Hz, da -100000 a 100000) vanno subito al
modem, tra una trasmissione e l'altra, senza riavvio. `caltx` (0/1, predefinito 1): nella
schermata *Calibra* l'offset TX segue quello RX. `rfcmd` (0/1, predefinito 0): [comandi remoti
dalla tua radio](talkgroups.md#remote-commands). `tot` (secondi, da 0 a 3600, predefinito 180, 0 = spento): [limite di tempo di
trasmissione](talkgroups.md#tot) per le chiamate della tua radio, in tutti i modi, applicato subito.

## Righe leggibili dalle macchine

Le righe che iniziano con `@` sono JSON (`@status {...}`, `@stats {...}`), facili da analizzare da script.
`tools/console.py --json stats` stampa solo quelle.

## Schermate

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
