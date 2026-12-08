# Diagnostica

## `diag`: il controllo rapido

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` indica qualcosa che merita un'occhiata. Ogni riga:

| Riga | Cosa guardare |
|---|---|
| Wi-Fi | Segnale: meglio di −60 dBm è buono, sotto −72 dBm aspettati interruzioni dell'audio |
| DNS | Se il nome del master viene risolto. Un errore qui dipende da internet o dal DNS, non dalla rete |
| Network | Stato del login, passo ed età dell'ultimo rifiuto (vedi [Reti](networks.md#login-problems)) |
| Latency | Tempo di ping verso il master. Oltre 250 ms la rete è lontana o internet è congestionata |
| Audio | *Underruns*: il modem ha finito i frame voce a metà chiamata (audio a scatti). *Dropped*: la nostra coda è andata in overflow. *Overlapping*: un secondo flusso è arrivato mentre uno era in riproduzione ed è stato ignorato |
| Modem | La versione del firmware MMDVM_HS. "no answer" significa che l'hat non comunica con l'ESP32 |
| Memory | La RAM interna libera più bassa dall'avvio. Sotto i 20 KB iniziano i guasti |
| Security | I pacchetti da indirizzi diversi dal master sono stati ignorati |

## `stats`: i contatori

`stats` stampa un JSON con tutto ciò che è accaduto dall'avvio:

| Campo | Significato |
|---|---|
| `server`, `master_ip`, `connected_s` | Dove, con quale indirizzo, connesso da quanto tempo |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Storico dei login |
| `dns_failures` | Risoluzioni del nome del master non riuscite |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive e tempo di andata e ritorno |
| `rx_packets`, `tx_packets`, `tx_errors` | Pacchetti dal master e verso il master |
| `foreign_packets` | Pacchetti da altri indirizzi (ignorati) |
| `net_calls`, `net_frames` | Chiamate e frame voce ricevuti dalla rete |
| `net_queue_drops`, `net_contention` | Frame persi per coda piena, flussi sovrapposti ignorati |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Interruzioni audio in radio, risposte di stato del modem mai arrivate, dimensione della coda del modem |

## Log

- Console: `log on` per il log in tempo reale, `logs 100` per le ultime righe.
- Pagina web: *Serial Monitor*.
- MQTT: ogni chiamata ed evento viene pubblicato quando MQTT è configurato.

## Test del jitter di rete

!!! tip "Richiesto dagli utenti"
    La tua connessione internet basta per il DMR? L'hotspot fa un ping al master DMR una volta al
    secondo per 30 secondi e risponde con parole semplici.

Avvialo dalla pagina web (**Informazioni → Stato del sistema**, scheda **Diagnostica**, *Avvia test
del jitter*) oppure con `jitter` sulla console seriale: il risultato arriva dopo circa 30 secondi e
`jitter result` lo mostra di nuovo più tardi.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Esito | Quando |
|---|---|
| Buona per la voce | Meno del 2 % perso, media sotto 200 ms e jitter sotto 40 ms |
| Può suonare robotica | Fino al 10 % perso, media fino a 400 ms o jitter fino a 100 ms |
| Scarsa | Peggio di così, o nessuna risposta |

Il *jitter* è quanto cambia il tempo di andata e ritorno da un ping al successivo. L'hotspot tiene un
po' di audio in buffer, quindi un percorso stabile conta più di uno veloce. Esegui il test quando
nessuno parla. Serve una connessione a un master Homebrew (non su un relè ESP-NOW).

## File di supporto

!!! tip "Richiesto dagli utenti"
    Un solo file con tutto il necessario per aiutarti, sicuro da condividere.

**Informazioni → Stato del sistema → Diagnostica → Scarica file di supporto** scarica
`support-<nominativo>-<versione>-<data>.txt` con versione, scheda, tempo di accensione e motivo
dell'ultimo riavvio, l'output di `status`, `diag` e `stats`, l'ultimo test del jitter, lo stato APRS,
tutte le impostazioni e il log recente. Ogni password, chiave e token (Wi-Fi, web, DMR, MQTT,
Telegram, DAPNET, WireGuard, OTA) è sostituito da *(set, redacted)*: per schema del nome e per un
elenco fisso, così anche un'impostazione aggiunta in seguito è coperta. Il file contiene comunque il
tuo nominativo, l'ID DMR, i nomi delle reti Wi-Fi, la posizione e gli indirizzi IP: leggilo prima di
pubblicarlo e togli ciò che preferisci. `support` sulla console stampa lo stesso testo.

## Segnalare un problema

Allega l'output di `status`, `diag` e `stats`, e `logs 100` relativi al momento in cui è
accaduto, alla [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
Non contengono password. Rimuovi i tuoi indirizzi IP se preferisci.
Il modo più semplice: allega il [file di supporto](diagnostics.md) descritto sopra, contiene tutto questo.
