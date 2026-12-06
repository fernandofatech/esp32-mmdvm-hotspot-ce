# Schermate

L'hotspot tascabile ha un interruttore di accensione e una **manopola**: **ruotala** per spostarti tra le cinque
pagine, **premila** per aprire il menu, **tienila premuta** per tornare indietro. I puntini in basso indicano quale delle cinque pagine è sullo schermo. Tutte le immagini qui sotto sono state scattate da un dispositivo reale con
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

Manopola → menu → *Talkgroups*: ruota per spostarti, **premi** per collegare. Il punto verde indica il talkgroup
collegato. Per scollegarli tutti: menu → *Disconnect TG (4000)*. Vedi [Talkgroup](talkgroups.md).

## Menu della manopola

![Menu](../assets/screens/tft-menu.png){ width="480" }

| Voce | Cosa fa |
|---|---|
| Talkgroups | Sceglie un preferito e lo collega |
| Disconnect TG (4000) | Scollega i talkgroup dinamici (mostra quello collegato, ad es. *Disconnect TG 724*) |
| Web page (QR code) | Mostra un codice QR: inquadralo con la fotocamera del telefono per aprire la dashboard |
| Brightness | alto, medio, basso (premi di nuovo per cambiare) |
| Screen off | Spegne la retroilluminazione; ruota o premi la manopola per riaccenderla |
| Screen timeout | mai, 1, 5, 15 o 30 minuti senza uso (viene salvato) |
| Rotate screen | Ruota l'immagine di 180° (viene salvato) |
| Send CW ID | Il tuo nominativo in Morse sulla frequenza dell'hotspot |
| Restart hotspot | Premi due volte per confermare |
| Back | Chiude il menu (o tieni premuta la manopola) |

Il menu scorre; la barra a destra mostra dove ti trovi. Si apre sull'ultima voce usata e
si chiude da solo dopo 15 secondi senza uso.

## Codice QR della pagina web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Nessun indirizzo IP da digitare: apri il menu, scegli *Web page (QR code)* e inquadra lo schermo con la
fotocamera del telefono. Se l'hotspot è nel proprio access point (prima configurazione), collegati prima al suo Wi-Fi.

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
