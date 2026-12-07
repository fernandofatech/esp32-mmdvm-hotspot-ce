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

## Un talkgroup alla volta

Attivalo con l'interruttore nella pagina web oppure con `set single 1`. Quando il tuo ricetrasmettitore chiama un
talkgroup diverso, la chiamata passa come al solito; quando rilasci il PTT, l'hotspot scollega gli altri (4000)
e collega di nuovo quello nuovo. Alla fine ti trovi sempre solo sull'ultimo talkgroup che hai chiamato.

FreeDMR ha la stessa idea integrata: `SINGLE=1` nelle [opzioni](networks.md#options-rpto).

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

## Riflettori XLX

Su un riflettore XLX, una chiamata privata al **4001–4026** seleziona il modulo A–Z e il 4000 scollega;
poi parla sul TG 9, time slot 2. `tg 4001` collega il modulo A dall'hotspot.
