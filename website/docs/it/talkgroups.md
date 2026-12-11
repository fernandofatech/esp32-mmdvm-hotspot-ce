# Talkgroup

Con un ricetrasmettitore a canale singolo, cambiare talkgroup significava comporre il 4000 per scollegare il vecchio e
poi trasmettere sul nuovo. Questa edizione lo fa fare all'**hotspot**.

## Collegare un talkgroup

| Dove | Come |
|---|---|
| Schermo | **Premi la manopola** → *Talkgroups* → *Preferiti* (o un'altra opzione, [più sotto](#sullo-schermo-il-menu-talkgroups)), ruota fino a quello che vuoi, **premi** per collegare |
| Pagina web | *DMR Mode → Talkgroups*: premi **Link** su un preferito, digita un numero oppure sfoglia l'elenco |
| Console | `tg 91` |

L'hotspot invia una breve chiamata (circa un secondo, senza audio) al talkgroup, esattamente come trasmettere
su di esso dal ricetrasmettitore, e la rete lo aggiunge come talkgroup dinamico. Gli altri su quel talkgroup
possono vedere per un momento il tuo nominativo.

## Sullo schermo: il menu Talkgroups

*Richiesto dagli utenti.* **Premi la manopola** → *Talkgroups* apre un piccolo menu di scelta:

| Opzione | Cosa fa |
|---|---|
| *Preferiti* | I tuoi preferiti, come prima: ruota e **premi** per collegare |
| *Tutti i talkgroup BrandMeister* | L'elenco completo di BrandMeister per regione: prima il tuo paese (le prime tre cifre del tuo DMR ID), poi *Mondiale* (numeri sotto 1000), poi tutti gli altri paesi. Aprine uno, ruota fino al talkgroup e **premi** per collegarlo |
| *Scrivi un talkgroup* | Una tastiera numerica (fino a 7 cifre). Il nome compare quando il numero è nell'elenco BrandMeister; **OK** lo collega |
| *Chiamata privata* | Scrivi un nominativo o un DMR ID: vedi la [modalità chiamata privata](#modalita-chiamata-privata-nuova) più sotto |
| *Talkgroup statici (BM)* | Solo con una chiave API salvata: i talkgroup statici dell'hotspot su BrandMeister o TGIF, vedi la [gestione BrandMeister](#bm-manager) |

**Tieni premuta** la manopola per tornare indietro di un passo. Ruotando velocemente in un elenco lungo, la selezione si sposta di cinque righe alla volta.

L'hotspot scarica l'elenco BrandMeister (circa 45 KB) la prima volta che lo apri, lo tiene in
memoria e ne salva una copia nella flash, così resta anche dopo un riavvio; dopo sette giorni viene
scaricato di nuovo. Senza internet lo schermo lo dice: **premi** per riprovare.

| Menu Talkgroups | Tutti i talkgroup BrandMeister | Elenco di una regione |
|---|---|---|
| ![Menu Talkgroups](../assets/screens/tft-tg-menu.png) | ![Regioni BrandMeister](../assets/screens/tft-tg-bm-regions.png) | ![Elenco BrandMeister](../assets/screens/tft-tg-bm-list.png) |

Sullo schermo il menu riporta *Preferiti (3)* (il numero indica quanti preferiti hai salvato),
*Tutti i talkgroup BrandMeister*, *Scrivi un talkgroup* e *Chiamata privata*. Le regioni mostrano
quanti talkgroup ha ciascuna; dentro una regione la riga in basso dice
*premi: collega   tieni: indietro*.

![Scrivi un talkgroup](../assets/screens/tft-tg-type.png){ width="480" }

*Scrivi un talkgroup*: ruota fino a una cifra e **premi** per scriverla, *del* cancella, **OK**
collega. Il nome compare sopra il numero appena corrisponde all'elenco BrandMeister (qui 724,
*Brazil Nacional*).

## Modalità chiamata privata (nuova)

!!! warning "Non ancora provata in aria"
    *Richiesto dagli utenti.* La modalità chiamata privata è nuova nella v2026.12.07.3 e non è ancora
    stata provata in aria. Se la usi, raccontaci com'è andata in [Aiuto](help.md).

Chiama una stazione in privato da una radio che ha solo canali di talkgroup. **Premi la manopola** →
*Talkgroups* → *Chiamata privata*, scrivi il nominativo (o il DMR ID) e scegli **OK**: l'hotspot lo
cerca su radioid.net e mostra nome, città e ID. **Premi** per attivarla, **tieni premuto** per annullare.

| Nominativo o DMR ID | PRIV sullo schermo | Annulla chiamata privata |
|---|---|---|
| ![Tastiera chiamata privata](../assets/screens/tft-tg-private.png) | ![Indicatore PRIV](../assets/screens/tft-tg-priv-marker.png) | ![Annulla chiamata privata](../assets/screens/tft-tg-menu-priv.png) |

La tastiera dice *Nominativo o DMR ID, OK lo cerca*: ruota fino a un tasto, **premi** per scriverlo,
*del* cancella, **OK** cerca la stazione.

Finché è attiva:

- ogni chiamata della tua radio va in rete come **chiamata privata a quella stazione**, qualunque sia
  il talkgroup della radio. Le chiamate a 4000 (scollega) e 9990 (pappagallo) non cambiano;
- lo schermo mostra **PRIV** e il nominativo in alto;
- finisce da sola dopo **10 minuti** senza chiamate dalla tua radio, oppure con
  *Annulla chiamata privata …* nel menu della manopola.

Console: `private PU2XYZ`, `private 7241234`, `private off`, e `private` per vedere lo stato.

!!! note
    La radio continua a mostrare il talkgroup chiamato: l'hotspot cambia la destinazione lungo la
    strada verso la rete. La risposta torna come chiamata privata al tuo DMR ID.

## Scollegare tutti i talkgroup (4000)

| Dove | Come |
|---|---|
| Schermo | **Premi la manopola** → *Disconnect TG (4000)* → **premi** |
| Pagina web | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF e XLX ricevono una chiamata privata al 4000; FreeDMR, ADN e SystemX una chiamata di gruppo al
TG 4000, che è ciò che ciascuno di essi si aspetta. I talkgroup statici (impostati in BrandMeister SelfCare o con
le opzioni RPTO) non sono interessati.

## Gestione BrandMeister e TGIF { #bm-manager }

!!! tip "Richiesto dagli utenti"
    Come il BM Manager di Pi-Star e WPSD: vedere, aggiungere e rimuovere i talkgroup **statici** del tuo
    hotspot su BrandMeister o TGIF, e scollegare quelli dinamici, dall'hotspot stesso.

!!! warning "Non ancora provato in aria"
    La gestione BrandMeister e TGIF è nuova e non è ancora stata provata in aria (serve la tua chiave
    API). Se la provi, raccontaci com'è andata in [Aiuto](help.md).

I talkgroup statici restano collegati in rete sempre, anche dopo un riavvio, finché non li rimuovi.
Quelli dinamici (collegati trasmettendo) cadono dopo un po' o con il 4000.

La gestione compare quando il master DMR è BrandMeister (`*.brandmeister.network`) o TGIF
(`tgif.network`). Usa l'ID con cui l'hotspot entra in rete: il DMR ID, oppure il DMR ID seguito dalle
due cifre dell'ESSID (`724123401`). La scheda della pagina web lo mostra.

### La chiave API

Per le modifiche serve una chiave personale. L'hotspot la tiene nelle impostazioni e non la mostra
più: la pagina web e la console dicono solo se ce n'è una salvata, e resta fuori dall'esportazione
della configurazione.

**BrandMeister**

1. Entra in [BrandMeister SelfCare](https://brandmeister.network/).
2. Apri *Profile settings* (il tuo nominativo, in alto a destra) → *API keys* → *Add*.
3. Dagli un nome, creala e **copia subito tutta la chiave**: è lunga e BrandMeister la mostra una sola
   volta.
4. Incollala sull'hotspot: *DMR Mode → Gestione BrandMeister → Chiave API* → **Salva chiave**, oppure
   `set bmkey <chiave>` dalla [console](console.md).

Leggere l'elenco funziona senza chiave; aggiungere, rimuovere e scollegare la richiedono. La chiave
deve appartenere all'account titolare del DMR ID dell'hotspot.

**TGIF**

1. Entra in [TGIF Self Care](https://tgif.network/).
2. Apri *Static Talkgroups & API Tokens*, scrivi l'ID esatto dell'hotspot (con l'ESSID, come lo mostra
   la scheda), un'etichetta se vuoi, e crea il token.
3. Copialo subito: TGIF lo mostra una sola volta e vale solo per quell'ID. Non è la password
   dell'hotspot.
4. Incollalo sull'hotspot: *DMR Mode → Gestione TGIF → Chiave API*, oppure `set tgifkey <token>`.

TGIF chiede ai client di non interrogarlo di continuo: l'hotspot legge l'elenco una volta quando apri
la pagina e dopo ogni modifica; **Refresh** lo rilegge. TGIF non ha un'API per i talkgroup dinamici:
per quelli usa **Disconnect talkgroups (4000)**. I timeslot proposti seguono quanto riporta TGIF
(hotspot simplex: TS2), e così il limite per timeslot.

### Nella pagina web

*DMR Mode*, sotto *Talkgroups*: i talkgroup statici con **✕** per rimuoverne uno, un numero e un
timeslot con **Aggiungi statico** (TS2 di default), i talkgroup dinamici con **Scollega i talkgroup
dinamici** (solo BrandMeister) e **Refresh**. I problemi sono spiegati nella scheda: nessuna chiave,
chiave rifiutata (401), chiave non valida per questo ID (403), la rete non conosce ancora l'hotspot,
niente internet.

!!! note "Quale timeslot?"
    Un hotspot simplex lavora su TS2, quindi TS2 è il default. Vecchie configurazioni BrandMeister
    usavano TS0 per gli hotspot simplex: se un talkgroup statico non arriva su TS2, prova TS0.
    **Scollega i talkgroup dinamici** pulisce TS0, TS1 e TS2.

### Sullo schermo

Con una chiave salvata per la rete attuale, **Premi la manopola** → *Talkgroups* ha un'opzione in più,
*Talkgroup statici (BM)* (o *(TGIF)*). Legge l'elenco dalla rete:

- la prima riga, *+ Rendi statico il TG 91*, rende statico il talkgroup a cui sei collegato (TS2).
  Compare solo quando quel talkgroup non è ancora statico;
- gira fino a un talkgroup statico e **premi**: *Rimuoverlo dagli statici?* **Premi** per rimuoverlo,
  **tieni premuto** per annullare.

La riga sotto l'elenco mostra *Interrogo la rete...*, *Fatto* o cosa è andato storto. La chiave si
imposta dalla pagina web o dalla console.

### Dalla console

| Comando | Cosa fa |
|---|---|
| `bm static` | I talkgroup statici (e, su BrandMeister, quelli dinamici) dell'hotspot |
| `bm add <tg> [slot]` | Aggiunge un talkgroup statico (slot 2 se non indicato) |
| `bm del <tg> [slot]` | Rimuove un talkgroup statico |
| `bm drop` | Scollega i talkgroup dinamici (BrandMeister) |
| `set bmkey <chiave>` · `set tgifkey <token>` | Salva la chiave; la risposta è solo *saved*. `set bmkey -` la elimina |
| `get bmkey` · `get tgifkey` | *set* o *not set* (la chiave non viene mai stampata) |


## Un talkgroup alla volta

Attivalo con l'interruttore nella pagina web oppure con `set single 1`. Quando il tuo ricetrasmettitore chiama un
talkgroup diverso, la chiamata passa come al solito; quando rilasci il PTT, l'hotspot scollega gli altri (4000)
e collega di nuovo quello nuovo. Alla fine ti trovi sempre solo sull'ultimo talkgroup che hai chiamato.

FreeDMR ha la stessa idea integrata: `SINGLE=1` nelle [opzioni](networks.md#options-rpto).

## Comandi remoti dalla tua radio { #remote-commands }

!!! tip "Su richiesta degli utenti"
    Come il RemoteCommand di Pi-Star: comanda l'hotspot dalla radio, comodo quando schermo e pagina
    web non sono a portata di mano.

!!! warning "Non ancora provato in aria"
    I comandi remoti dalla radio non sono ancora stati provati in aria. Se li provi, raccontaci com'è
    andata in [Aiuto](help.md).

Attivalo con l'interruttore **Remote commands from my radio** nella pagina DMR dell'interfaccia
web, oppure con `set rfcmd 1` sulla console (disattivato di default). Da quel momento una
**chiamata privata** dalla tua radio a uno di questi ID esegue un comando:

| Chiamata privata a | Cosa succede |
|---|---|
| 999001 | Riavvia l'hotspot (3 secondi dopo) |
| 999002 | Carica il profilo salvato successivo (lo schermo dice *Nessun profilo* se non ce ne sono) |
| 999003 | Accede di nuovo alla rete DMR |
| 999004 | Invia il tuo nominativo e l'indirizzo IP dell'hotspot in CW sulla frequenza dell'hotspot: ascoltalo con la radio quando non c'è schermo |
| 999005 | Attiva o disattiva "un talkgroup alla volta" |

Programma nella radio un contatto di chiamata privata per ogni comando. Le regole:

- contano solo le chiamate dal **tuo DMR ID** (quello nelle impostazioni dell'hotspot). Le altre
  radio vicine che chiamano lo stesso numero vengono ignorate, come tutto ciò che arriva dalla
  rete;
- la chiamata **non viene inviata alla rete**, e non collega né scollega alcun talkgroup;
- lo schermo mostra *COMANDO REMOTO* con l'azione eseguita, e il log una riga `[RFCMD]`.

## SMS e GPS dalla tua radio (BrandMeister) { #sms-gps }

I messaggi di testo e le posizioni GPS di una radio DMR ora passano dall'hotspot nei due sensi, come
su un hotspot Pi-Star: i preamboli dati, l'intestazione dati e i suoi blocchi vanno in rete, e i
messaggi che arrivano dalla rete (un SMS per te) vengono trasmessi alla radio. L'hotspot non legge il
testo; lo schermo mostra *SMS / dati* con mittente e destinatario, e il log una riga `[DMR] SMS/data`.
`stats` e `diag` contano le chiamate dati nei due sensi.

**Invia un SMS di prova.** Su BrandMeister, il servizio SMS **262993** risponde ai messaggi. Sulla
radio scrivi un messaggio di testo con la parola `help`, invialo come messaggio **privato** all'ID
262993 sul canale dell'hotspot (TS2) e aspetta qualche secondo: la risposta, con l'elenco dei comandi,
torna come SMS sulla radio. Il formato SMS della radio deve corrispondere al **Brand** scelto in
BrandMeister SelfCare; se la risposta non arriva, prova l'altro formato SMS della radio (su AnyTone:
*Motorola*, *Hytera* o *DMR standard*). Nella dashboard di BrandMeister (*Last Heard*) il messaggio
appare come chiamata dati dal tuo ID a 262993.

**GPS verso APRS.** Le radio con GPS inviano la posizione come chiamata dati privata al gateway APRS di
BrandMeister, ID **MCC + 999**: le prime tre cifre sono il codice del paese del tuo master BrandMeister
(310999 negli USA, 262999 in Germania, 724999 in Brasile). Sulla radio crea un contatto privato verso
quell'ID, sceglilo come destinazione del GPS e imposta un intervallo. In BrandMeister SelfCare indica
nominativo APRS, SSID, icona e **Brand**. Dopo qualche minuto la radio compare su
[aprs.fi](https://aprs.fi) con quel nominativo.

!!! note "Servizi di BrandMeister"
    262993 e il gateway APRS sono servizi di BrandMeister. Su altre reti le chiamate dati passano
    dall'hotspot allo stesso modo, ma ricevono risposta solo dove quella rete offre il servizio.

## Limite di tempo di trasmissione { #tot }

Una trasmissione della tua radio più lunga del limite (**180 secondi** di default) smette di andare in
rete finché non rilasci il PTT. È il `Timeout` di MMDVMHost: una radio con il PTT bloccato, o accesa
con il tasto premuto, non occupa un talkgroup o un riflettore per tutti. Vale in tutti i modi (DMR,
YSF, D-Star, P25, NXDN, M17 e C4FM > DMR). Quando succede lo schermo mostra *Limite TX* e il log lo
dice; la trasmissione successiva riparte da zero.

Si imposta nella pagina web (**Settings → Modem Settings**, scheda *RF Settings*, campo *TX time
limit*) o in console con `set tot 300`. `set tot 0` lo disattiva. `status` lo mostra (`tot_s`) insieme
a quante trasmissioni sono state tagliate dall'avvio (`tot_hits`).

## Preferiti

Fino a 16 talkgroup con un nome, mostrati nella schermata TALKGROUPS.

- Pagina web: **★ Add** accanto a un numero o a una voce del catalogo, **✕** per rimuovere.
- Console: `fav`, `fav add 91 World-wide`, `fav del 91`.

## Il catalogo BrandMeister

Nella pagina web, apri **Browse BrandMeister talkgroups**: l'elenco ufficiale (circa 1.850
talkgroup in 155 paesi) viene caricato dal tuo browser direttamente da
`api.brandmeister.network` (lo schermo ne ha una copia propria, vedi sopra). Scegli un paese, oppure cerca per
nome o numero, poi **Link** o **★**.

!!! note
    Alcuni talkgroup regionali non sono nell'elenco pubblico di BrandMeister. Digita invece il loro numero.
    Le altre reti non hanno un elenco pubblico: usa i numeri e i preferiti.

Per vedere quali talkgroup sono attivi adesso prima di collegarne uno, ruota la manopola fino alla
pagina **BM LIVE** ([Schermate](screens.md#bm-live)) o premi **Guarda** nella scheda della dashboard
*Talkgroup attivi (BrandMeister)*: premi su una riga (o **Collega**) per collegarlo.

## Riflettori XLX

Su un riflettore XLX, una chiamata privata al **4001–4026** seleziona il modulo A–Z e il 4000 scollega;
poi parla sul TG 9, time slot 2. `tg 4001` collega il modulo A dall'hotspot.
