# Schermate

L'hotspot tascabile ha un interruttore di accensione e una **manopola**: **ruotala** per spostarti tra le sei
pagine, **premila** per aprire il menu, **tienila premuta** per tornare indietro. I puntini in basso indicano quale delle sei pagine è sullo schermo. Tutte le immagini qui sotto sono state scattate da un dispositivo reale con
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

![Menu Talkgroups](../assets/screens/tft-tg-menu.png){ width="480" }

| Elenco | Scelta | Collegato |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Manopola → menu → *Talkgroups* apre un menu di scelta: *Preferiti*, *Tutti i talkgroup BrandMeister*
(l'elenco ufficiale completo, per regione), *Scrivi un talkgroup* e *Chiamata privata*. In un
elenco, ruota per spostarti e **premi** per collegare; il punto verde indica il talkgroup collegato.
Per scollegarli tutti: menu → *Disconnect TG (4000)*. Ogni opzione, con immagini:
[Talkgroup](talkgroups.md#sullo-schermo-il-menu-talkgroups).

## BrandMeister in diretta { #bm-live }

!!! tip "Su richiesta degli utenti"
    La sesta pagina, **BM LIVE**, mostra quali talkgroup di BrandMeister sono attivi in questo
    momento, come [Hoseline](https://hose.brandmeister.network): numero e nome del talkgroup, chi sta
    parlando (con la bandiera del paese del nominativo) e **ora** mentre la chiamata è in aria, oppure
    quanto tempo fa è finita l'ultima. Prima le chiamate in corso, poi le più recenti; sullo schermo
    stanno sei righe.

- **Filtro**: *Il mio paese* (predefinito) mostra i talkgroup del paese del tuo ID DMR, dalle prime
  tre cifre (724 Brasile: 724, 7240, 72411, ...). *Tutto BrandMeister* mostra tutto, anche i
  talkgroup mondiali come il 91. Se il tuo ID DMR non ha un prefisso di paese, la pagina mostra tutto.
- **Premi** la manopola per scegliere: la lista si ferma, **ruota** per spostarti e **premi** su una
  riga per collegare quel talkgroup (come dal menu Talkgroups). Premi sulla riga *Filtro* per
  passare da *Il mio paese* a *Tutto BrandMeister* (salvato). **Tieni premuto** per uscire senza
  collegare.
- La pagina resta sullo schermo fino a 10 minuti senza toccare la manopola. Una chiamata sul tuo
  hotspot occupa comunque lo schermo, e poi la pagina ritorna.
- L'hotspot si collega al flusso Last Heard di BrandMeister **solo mentre questa pagina è sullo
  schermo** (o la scheda della dashboard è su *Guarda*, o gira il comando di console `hose`) e si
  scollega pochi secondi dopo che la lasci, così non disturba mai l'audio DMR. Non si collega mentre
  lo schermo dorme.
- Sulle altre reti (TGIF, FreeDMR, ...) la pagina dice solo *Solo BrandMeister*. Se il flusso non
  risponde mostra *Dati assenti* e continua a riprovare.
- La dashboard web ha la stessa lista nella scheda **Talkgroup attivi (BrandMeister)**: premi
  **Guarda** (si collega solo mentre *Guarda* è attivo e la scheda del browser è visibile), scegli il
  filtro e **collega** un talkgroup.

## Menu della manopola

| Menu | Durante o dopo una chiamata |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Voce | Cosa fa |
|---|---|
| Modo: *DMR* | Il modo voce attivo: DMR, YSF, D-Star, P25, NXDN o Spento. Premine uno per cambiare subito, senza riavvio (vedi [Reti](networks.md#ysf-system-fusion)). Compaiono solo i modi supportati da questo firmware |
| Reflector YSF | Solo con YSF come modo attivo (compare per primo): preferiti, per paese, tutti per nome, digita un numero, aggiungi o togli dai preferiti quello collegato, scollega. Con YSF attivo le voci dei talkgroup sono nascoste |
| Reflector D-Star | Solo con D-Star come modo attivo (compare per primo): preferiti, XLX / DCS, XRF, digita un numero XLX, poi gira fino alla lettera del modulo e premi; aggiungi o togli dai preferiti quello collegato, scollega. Con D-Star attivo le voci dei talkgroup sono nascoste |
| Talkgroup P25 / Talkgroup NXDN | Solo con P25 o NXDN come modo attivo (compare per primo): preferiti, tutti i talkgroup, digita un numero, aggiungi o togli dai preferiti quello collegato, scollega. Il numero del reflector è il talkgroup (vedi [Reti](networks.md#p25)) |
| Link TG *n* (*callsign*) | Compare mentre una stazione parla (o ha appena parlato) su un talkgroup a cui non sei collegato: una pressione lo collega. Durante una chiamata il menu si apre su questa voce |
| Talkgroups | Preferiti, tutti i talkgroup BrandMeister per regione, scrivere un numero o una chiamata privata (vedi [Talkgroup](talkgroups.md)) |
| Annulla chiamata privata *nominativo* | Compare solo mentre la modalità chiamata privata è attiva: la termina |
| Disconnect TG (4000) | Scollega i talkgroup dinamici (mostra quello collegato, ad es. *Disconnect TG 724*) |
| Wi-Fi networks | Le tue reti salvate con il loro segnale; premi una rete per passare a quella, oppure cerca una rete nuova e scrivi la password con la manopola |
| Web page (QR code) | Mostra un codice QR: inquadralo con la fotocamera del telefono per aprire la dashboard |
| Today | Chiamate, tempo in aria e talkgroup più attivi da mezzanotte |
| Radio setup | Cosa programmare nella tua radio: frequenza, color code, time slot, ID |
| Profiles | I tuoi profili di rete e radio salvati, quello attivo con un punto verde: premine uno per caricarlo e riconnettere senza riavvio; l'ultima riga salva le impostazioni attuali come nuovo profilo. Se non ce ne sono, spiega come crearne uno (vedi [Reti](networks.md#profili)) |
| Calibrate | Regola la frequenza del modem in base al BER delle trasmissioni della tua radio (vedi [Calibrate](#calibrate)) |
| Brightness | alto, medio, basso (viene salvato) |
| Screen off | Spegne la retroilluminazione; ruota o premi la manopola per riaccenderla |
| Screen timeout | mai, 1, 5, 15 o 30 minuti senza uso (viene salvato) |
| Battery saver | A batteria, la luminosità *alta* diventa *media* (viene salvato, attivo di default) |
| Statistics | Attiva o spegne il ping anonimo di uso (predefinito: attivo). Spegnerlo cancella il record di questo hotspot sul server. Vedi [Telemetria e privacy](privacy.md) |
| Show on map | Solo con Statistics attivo: il tuo nominativo sulla [mappa della comunità](map.md), posizione arrotondata a circa 10 km (predefinito: spento) |
| Rotate screen | Ruota l'immagine di 180° (viene salvato) |
| Language | La lingua dello schermo: English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Ogni pressione passa alla successiva (viene salvato) |
| Send CW ID | Il tuo nominativo in Morse sulla frequenza dell'hotspot |
| Firmware update | Cerca una nuova release e la installa (vedi [Aggiornamento](update.md)). Mostra *Firmware update: vX ready* quando ce n'è una in attesa |
| Credits | La versione, chi ha fatto il firmware e l'omaggio a Gustavo, PU4BLA (vedi [Crediti](#crediti)) |
| Restart hotspot | Premi due volte per confermare |
| Back | Chiude il menu (o tieni premuta la manopola) |

Il menu scorre; la barra a destra mostra dove ti trovi. Si apre sull'ultima voce usata e
si chiude da solo dopo 15 secondi senza uso (le pagine qui sotto dopo 60 secondi).

## Lingua dello schermo

!!! tip "Su richiesta degli utenti"
    Lo schermo parla inglese, spagnolo, portoghese, italiano, francese, giapponese, olandese e cinese semplificato. Apri il menu, vai
    su **Language** e premi la manopola finché il menu appare nella lingua che vuoi; cambia subito e
    resta dopo un riavvio. La voce finisce sempre con *(Language)* in inglese, così la trovi anche su
    uno schermo che non sai leggere. Dalla console seriale: `set lang it` (`en`, `es`, `pt`, `it`,
    `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

Finché non scegli una lingua, lo schermo segue la lingua del browser usato per la prima configurazione (la pagina web la comunica all'hotspot una volta); dopo qualsiasi scelta con la manopola o la console, resta come l'hai impostata.

## Schermata di avvio personalizzata

!!! tip "Richiesto dagli utenti"
    Metti la tua immagine o il tuo nominativo nella schermata di avvio, direttamente dall'interfaccia
    web: **Impostazioni → Impostazioni hardware**, scheda **Schermata di avvio** (solo schede con schermo).

| Nella pagina web | Sull'hotspot |
|---|---|
| ![Scheda Schermata di avvio](../assets/screens/web/bootlogo.png) | ![Schermata di avvio personalizzata](../assets/screens/tft-bootlogo.png) |

- **Immagine**: scegli un file PNG, JPG, GIF o WebP. Viene adattata allo schermo su un colore di sfondo
  (preso dall'angolo in alto a sinistra dell'immagine, si può cambiare); *ritaglia per riempire* copre
  tutta l'area.
- **Testo**: un nominativo (fino a 16 caratteri) e una seconda riga facoltativa più piccola, con i
  colori del testo e dello sfondo. Il testo diventa grande quanto ci sta.

L'anteprima mostra esattamente ciò che mostrerà lo schermo, con la striscia in basso: la versione e i
crediti degli autori restano sempre lì. **Salva nell'hotspot** la memorizza e l'hotspot la mostra per
3 secondi subito, poi a ogni avvio. **Torna al predefinito** la rimuove (anche `bootlogo reset` nella
console seriale).

## Codice QR della pagina web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Nessun indirizzo IP da digitare: apri il menu, scegli *Web page (QR code)* e inquadra lo schermo con la
fotocamera del telefono. Se l'hotspot è nel proprio access point (prima configurazione), collegati prima al suo Wi-Fi.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

Le reti salvate nell'hotspot (fino a 6), quella in uso segnata in verde, e il segnale di ciascuna
rete nel raggio di ricezione (*not seen* quando non c'è). Ruota per scegliere, **premi** per passare:
l'hotspot si collega a quella rete e mostra il risultato. Se non risponde, l'hotspot torna a provare
tutte le reti salvate, come all'accensione.

### Collegarsi a una rete nuova con la manopola

!!! tip "Richiesto dagli utenti"
    Aggiunto nella v2026.12.07.1 su richiesta degli utenti: collegarsi a una nuova rete Wi-Fi solo con la
    manopola, senza telefono né computer.

L'ultima riga dell'elenco, *Search for networks...*, cerca le reti a portata.

| Reti a portata | Tastiera della password |
|---|---|
| ![Reti a portata](../assets/screens/tft-wifi-scan.png) | ![Tastiera della password](../assets/screens/tft-wifi-keyboard.png) |
| **Connessione** | **Password sbagliata** |
| ![Connessione](../assets/screens/tft-wifi-joining.png) | ![Password sbagliata](../assets/screens/tft-wifi-wrong.png) |

1. Premi *Search for networks...*. In pochi secondi l'elenco mostra le reti a portata, dalla più
   forte: quella in uso (*in use*), quelle già salvate (*saved*), quelle aperte (*open*), un lucchetto
   su quelle con password e il segnale in dBm. *Search again*, in fondo, cerca di nuovo.
2. Premi una rete. Una salvata si collega subito, una aperta si collega senza password e per le
   altre si apre una tastiera.
3. Sulla tastiera, **gira** per passare da un tasto all'altro (dopo l'ultimo ricomincia dal primo) e
   **premi** per scriverlo. Riga in basso: `ABC`/`abc` maiuscole o minuscole, `#+=` simboli,
   `space` spazio, `del` cancella l'ultimo carattere, `hide`/`show` nasconde la password, `OK`
   collega. Una password Wi-Fi ha almeno 8 caratteri.
4. Durante la connessione lo schermo mostra *Connecting to ...*. Se funziona, la rete viene
   **salvata** in uno slot libero (nello stesso se quel nome è già salvato; con tutti e 6 occupati,
   si sostituisce l'ultimo che non sia il predefinito né quello in uso) e l'hotspot continua con
   quella, rete DMR compresa. Se no, la tastiera torna con *Did not connect: check the password* e
   quello che hai scritto, pronto da correggere.

**Tenere premuto** torna indietro di un passo: tastiera, elenco delle reti, reti salvate, menu. Le
reti si possono ancora aggiungere anche dalla pagina web, dalla console o dall'[installer](web-installer.md).

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

Dalla mezzanotte locale: numero di chiamate (e quante arrivano dalla tua radio), tempo in aria, la
chiamata più lunga e i talkgroup più attivi. Gli stessi dati nella console: `today`.

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

Tutto ciò che serve al canale della tua radio, a caratteri grandi: frequenza, color code, time slot,
un talkgroup da cui partire e il tuo DMR ID. Comodo quando programmi una radio lontano da casa.

## Calibrate { #calibrate }

!!! tip "Su richiesta degli utenti"
    Come la calibrazione di Pi-Star (MMDVMCal), ma con la manopola e senza computer.

!!! warning "Non ancora provato in aria"
    La schermata Calibrate funziona, ma la calibrazione con il BER di una radio vera non è ancora stata
    provata in aria. Se la provi, raccontaci com'è andata in [Aiuto](help.md).

Un modem MMDVM_HS economico è spesso fuori frequenza di qualche centinaio di Hz. L'hotspot decodifica
ancora la tua radio, ma con errori: audio a scatti o robotico sulla rete, `RS FAILED` nel log.
**Premi la manopola** e scegli *Calibra*:

- il numero grande a sinistra è l'**offset RX** in Hz; a destra il **BER** (tasso di errore sui
  bit) della trasmissione della tua radio, dal vivo mentre parli e conservato dopo: verde sotto
  l'1 %, giallo sotto il 3 %, rosso sopra;
- **trasmetti con la radio** e parla per qualche secondo. Va bene qualsiasi talkgroup: con questa
  schermata aperta non viene inviato nulla alla rete;
- **ruota** la manopola per spostare l'offset di 25 Hz (una rotazione veloce sposta 100 Hz). Il
  modem riceve il nuovo valore appena rilasci il PTT, senza riavvio (nel frattempo compare
  *applicato a fine chiamata...*);
- trasmetti di nuovo e confronta. Ogni trasmissione aggiunge una voce alla cronologia in basso
  (offset e BER, la più recente per prima);
- **premere** salva l'offset con il BER più basso; **tenere premuto** esce e rimette i valori di
  prima.

L'offset TX si sposta della stessa quantità (*(segue RX)* sullo schermo), perché su questi modem RX
e TX usano lo stesso quarzo. Per calibrare solo l'RX: `set caltx 0` sulla console. Gli offset sono
anche sulla pagina web (*Modem Settings*, *RF Settings*, con il BER dell'ultima chiamata) e sulla
console: `calib`, `set rxoffset -150`.

Un buon risultato è un BER sotto l'1 %. Se non scende mai sotto il 3 %, controlla la distanza, il
color code e l'antenna prima di spingerti oltre circa 2 kHz in un senso o nell'altro.

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

Aprendo la pagina si cerca su GitHub l'ultima release. Se ce n'è una più recente, premi una volta
per armare e un'altra per installare; l'avanzamento compare sullo schermo e l'hotspot si riavvia da
solo. Vedi [Aggiornamento](update.md).

## Crediti

![Crediti](../assets/screens/tft-credits.png){ width="480" }

Menu → *Crediti*: la versione, il firmware originale di PD2EMC & PD8JO, il firmware del modem di
CA6JAU, la Community Edition di PU2TQF e l'omaggio a Gustavo, PU4BLA (Silent Key 2024). Vedi
[In memoria di PU4BLA](in-memory.md).

### Dove vedere la versione

La versione (per esempio *v2026.12.07.3*) compare in grande nella schermata di avvio, in basso a
sinistra nei menu e negli elenchi, in *Crediti*, nel piè di pagina della pagina web e con `version`
sulla console seriale. Indicala quando segnali un problema.

## Interfaccia web

![Dashboard](../assets/screens/web/dashboard.png)

*Dashboard*: lo schermo dell'hotspot dal vivo con gli stessi comandi della manopola, le ultime chiamate e lo stato di ogni modo e servizio.

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: rete, porta, password (non viene più mostrata una volta salvata), master di riserva, opzioni,
e la scheda **Talkgroups** con i preferiti, il catalogo BrandMeister, il pulsante di scollegamento e
"un talkgroup alla volta".

### Lingue

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

L'interfaccia web parla inglese, spagnolo, portoghese, italiano, francese, giapponese, olandese e cinese semplificato. Segue la
lingua del browser; il selettore in alto a destra (EN, ES, PT, IT, FR, JA, NL, ZH) la cambia e la scelta
resta salvata in quel browser.

### In diretta { #live }

!!! tip "Richiesto dagli utenti"
    Una pagina a schermo intero che mostra chi sta parlando su una mappa del mondo. Per un tablet o un
    telefono accanto alla radio, una TV a parete o una diretta (OBS).

![In diretta durante una chiamata](../assets/screens/web/live-call.png)

Apri `http://<hotspot>/live`, *Dal vivo* nel menu, oppure *⛶ Live* nella scheda *On Air* della
dashboard. Durante una chiamata:

- una linea parte dal paese di chi parla e arriva alla tua stazione lungo il percorso più breve sul
  globo, e la mappa si avvicina per mostrare i due estremi;
- la scheda mostra il nominativo con la bandiera, nome, città, stato e paese, talkgroup e nome, slot,
  durata, la distanza approssimativa fino a te (dal centro del paese di chi parla al tuo quadrato
  locator, scritta anche sull'arco) e il talker alias quando la radio lo invia;
- una chiamata dalla tua radio (*RF*) è verde, e la mappa si avvicina alla tua zona.

Quando nessuno parla, la mappa mostra il mondo centrato sulla tua stazione, un punto per ogni paese
delle ultime stazioni ascoltate e l'elenco a destra, con il tempo di trasmissione di ognuna (⏱). In alto: il tuo nominativo, il quadrato locator,
il modo, la rete e quante chiamate e minuti di audio ci sono stati oggi.

![In diretta a riposo](../assets/screens/web/live-idle.png)

**Privacy:** la pagina non mostra mai la tua posizione esatta, solo il quadrato locator di 4
caratteri (circa 100 × 200 km). Chi parla appare al centro del proprio paese. Per nascondere anche il
quadrato, aggiungi `?hideme`.

**Leggera:** mappa, script e stile restano nella cache del browser (circa 15 KB compressi, scaricati
una volta). Dopo, la pagina chiede solo un JSON sotto 1 KB: ogni 1,5 s durante una chiamata, ogni 3 s
a riposo, e niente con la scheda nascosta. L'hotspot costruisce quel JSON al massimo ogni 0,7 s, quindi
più schermi aperti costano come uno. Le animazioni usano solo ciò che il browser accelera e si fermano
se il sistema ha *riduci movimento* attivo.

| Indirizzo | A cosa serve |
|---|---|
| `/live` | Mappa, scheda ed elenco (TV, tablet) |
| `/live?view=map` | Senza l'elenco |
| `/live?view=card` | Solo la scheda di chi parla, a tutta finestra (sorgente browser in OBS) |
| `/live?view=card&bg=clear` | Lo stesso con sfondo trasparente, sopra la telecamera |
| `/live?hideme` | Senza la tua posizione sulla mappa |

Il pulsante ♫ suona due bip brevi quando inizia una chiamata (spento di default; la scelta resta nel
browser). ⛶ passa a schermo intero, e lo schermo resta acceso con la pagina aperta, dove il browser lo
consente. In verticale la mappa sta in una fascia in alto e l'elenco sotto. Usa lo stesso login delle
altre pagine.

<img src="../../assets/screens/web/live-phone.png" alt="In diretta sul telefono" width="260">

!!! tip "In una diretta con OBS"
    Aggiungi una *Sorgente browser* con `http://<hotspot>/live?view=card&bg=clear`, larghezza 1280 e
    altezza 320, e mettila in un angolo della scena. Il testo segue la dimensione della sorgente. Con
    il login dell'interfaccia attivo, accedi una volta dal pulsante *Interagisci* della sorgente.

![Scheda per OBS](../assets/screens/web/live-obs.png)

## Le tue schermate

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
