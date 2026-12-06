# Talkgroup

Con un ricetrasmettitore a canale singolo, cambiare talkgroup significava comporre il 4000 per scollegare il vecchio e
poi trasmettere sul nuovo. Questa edizione lo fa fare all'**hotspot**.

## Collegare un talkgroup

| Dove | Come |
|---|---|
| Schermo | Vai a **TALKGROUPS** (pulsante 2 / ruota la manopola), **premi** per scegliere, ruota per spostarti, **premi** di nuovo per collegare |
| Pagina web | *DMR Mode → Talkgroups*: premi **Link** su un preferito, digita un numero oppure sfoglia l'elenco |
| Console | `tg 91` |

L'hotspot invia una breve chiamata (circa un secondo, senza audio) al talkgroup, esattamente come trasmettere
su di esso dal ricetrasmettitore, e la rete lo aggiunge come talkgroup dinamico. Gli altri su quel talkgroup
possono vedere per un momento il tuo nominativo.

## Scollegare tutti i talkgroup (4000)

| Dove | Come |
|---|---|
| Schermo | **Tieni premuto il pulsante 2** in qualsiasi schermata |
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
`api.brandmeister.network`, quindi l'hotspot non ne tiene una copia in memoria. Scegli un paese, oppure cerca per
nome o numero, poi **Link** o **★**.

!!! note
    Alcuni talkgroup regionali non sono nell'elenco pubblico di BrandMeister. Digita invece il loro numero.
    Le altre reti non hanno un elenco pubblico: usa i numeri e i preferiti.

## Riflettori XLX

Su un riflettore XLX, una chiamata privata al **4001–4026** seleziona il modulo A–Z e il 4000 scollega;
poi parla sul TG 9, time slot 2. `tg 4001` collega il modulo A dall'hotspot.
