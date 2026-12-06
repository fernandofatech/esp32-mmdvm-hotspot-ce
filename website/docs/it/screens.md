# Schermate

L'hotspot tascabile con TFT ha cinque pagine. Il **pulsante 2** (o girare la manopola) passa alla successiva,
il **pulsante 1** cambia la luminosità. Tutte le immagini qui sotto sono state scattate da un dispositivo reale con
`tools/screenshot.py`, usando stazioni di esempio (`set privacy 1` e `demo`).

## Durante una chiamata

![Call](../assets/screens/tft-call.png){ width="480" }

Chi sta parlando (nominativo, nome, città, paese e bandiera), il talkgroup e il time slot, da quanto dura la
chiamata e una linea sulla mappa del mondo dal tuo hotspot alla stazione. **TX** in alto
significa che l'hotspot sta trasmettendo verso il tuo ricetrasmettitore.

## A riposo

![Idle](../assets/screens/tft-idle.png){ width="480" }

L'ultima stazione ascoltata resta sullo schermo con l'ora in cui è stata ascoltata.

## Chiamate recenti

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Rete

![Network](../assets/screens/tft-network.png){ width="480" }

Stato della connessione e master, i modi attivi, rete Wi-Fi, segnale e indirizzo.

## Sistema

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroup

| Elenco | Scelta | Collegato |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

**Premi** per scegliere, ruota per spostarti, **premi** per collegare. Il punto verde indica il talkgroup collegato.
**Tieni premuto il pulsante 2** in qualsiasi schermata per scollegare (4000). Vedi [Talkgroup](talkgroups.md).

## Interfaccia web

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: rete, porta, password (non viene più mostrata una volta salvata), master di riserva, opzioni,
e la scheda **Talkgroups** con i preferiti, il catalogo BrandMeister, il pulsante di scollegamento e
"un talkgroup alla volta".

## Le tue schermate

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
