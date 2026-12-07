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
| `diag` | Controllo leggibile: Wi-Fi, DNS, master, latenza, audio, modem, memoria |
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
| `unlink` | Scollega i talkgroup dinamici (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroup preferiti |
| `power [performance\|balanced\|saver]` | Profilo di alimentazione |
| `today` | Chiamate, tempo in aria e talkgroup più attivi di oggi, in JSON |
| `update [check\|install]` | Aggiornamento online: stato, interroga GitHub, installa l'ultima release ([Aggiornamento](update.md)) |
| `txtest` | Trasmissione di prova di 2 s (il tuo ID verso TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Scorre le pagine dello schermo come la manopola: ruota a destra, ruota a sinistra, premi, tieni premuto |
| `screenshot` | Lo schermo come RGB565 in base64 (`tools/screenshot.py` crea un PNG) |
| `demo [0-3]` | Mostra una chiamata di esempio sullo schermo (stazioni fittizie), per le foto |
| `bootlogo reset` | Rimuove la tua schermata di avvio e torna a quella predefinita ([Schermate](screens.md#schermata-di-avvio-personalizzata)) |
| `reboot` | Riavvia |
| `about` | Progetto, autori e licenza |

### Chiavi per `get` e `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potenza RF 0–255), `server`, `server2`, `port`,
`password` (solo scrittura), `options`, `single` (0/1), `flip` (0/1), `lang` (en, es, pt, it, fr, ja), `lat`, `lon`, `location`,
`description`, `url` e `privacy` (0/1: lo schermo mostra un nominativo, un nome Wi-Fi e degli
indirizzi di esempio, e solo le chiamate di `demo`, fino al prossimo riavvio). Usa le virgolette per i valori con spazi:
`set location "My Town"`.

Le impostazioni radio (`rx`, `tx`, `cc`, `power`) si applicano dopo `reboot`; quelle di rete dopo `reconnect`.

## Righe leggibili dalle macchine

Le righe che iniziano con `@` sono JSON (`@status {...}`, `@stats {...}`), facili da analizzare da script.
`tools/console.py --json stats` stampa solo quelle.

## Schermate

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
