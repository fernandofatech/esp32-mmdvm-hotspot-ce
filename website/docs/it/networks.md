# Reti

Tutte le reti qui sotto parlano lo stesso protocollo **Homebrew (MMDVM)**, quindi l'hotspot si collega a tutte
allo stesso modo: cambiano solo host, porta, password e opzioni. Nella pagina web
(*DMR Mode → DMR Network*) scegli un master dall'elenco e la porta e la password pubblica vengono
compilate per te.

| Rete | Porta | Password | Opzioni (RPTO) | Note |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personale: *SelfCare → Hotspot Security* | Non usate: imposta i talkgroup statici in SelfCare | Scegli il master del tuo paese (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personale: *tgif.network → User Security* | Non usate | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italia: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Le opzioni sono supportate per intero. |
| **ADN Systems** | 62031 | `passw0rd` | Stessa sintassi di FreeDMR | Host `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | I master si indicano con indirizzi IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Host `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Reflector XLX** | **62030** | Qualsiasi (`passw0rd`) | Non usate | Scegli *Reflector XLX* nell'elenco, poi il reflector e il modulo: vedi [Reflector XLX](#xlx). |

I talkgroup statici di BrandMeister e TGIF si possono gestire anche dall'hotspot, con una chiave API:
vedi la [gestione BrandMeister](talkgroups.md#bm-manager).

Fonti: l'[elenco host DMR di Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), i siti web delle
reti e i sorgenti di [DMRGateway](https://github.com/g4klx/DMRGateway). Gli host cambiano: se un
master smette di rispondere, controlla la pagina della rete.

## Reflector XLX { #xlx }

!!! tip "Richiesto dagli utenti"
    Un reflector XLX può essere la rete DMR dell'hotspot: scegli il reflector dall'elenco XLX e un
    modulo (da A a Z), nessun indirizzo da cercare. Il tuo master BrandMeister (o un altro), la password
    e le opzioni restano salvati e tornano quando scegli di nuovo un master.

!!! warning "Provato in aria in parte"
    Costruito a partire dal sorgente dei reflector XLX (xlxd) e dal modo in cui DMRGateway (Pi-Star,
    WPSD) ci parla. Il login, il collegamento al modulo e il ritorno a BrandMeister sono stati provati su
    un reflector vero (XLX062, modulo D). L'audio nei due sensi non è ancora stato verificato: le
    segnalazioni sono benvenute.

Come funziona:

* L'hotspot entra nel reflector sulla porta UDP **62030** con il tuo **DMR ID** (i reflector XLX
  accettano solo gli ID che conoscono, quindi il suffisso ESSID non viene usato). La password non viene
  controllata, si invia `passw0rd`.
* Dopo ogni login (anche dopo una riconnessione) collega il modulo con una breve **chiamata privata**
  sul TS2: 4001 per il modulo A, 4002 per il B, fino al 4026 per la Z. Per cambiare modulo invia prima
  il 4000, poi quello nuovo.
* L'audio del reflector arriva alla tua radio come **chiamata di gruppo al TG 6 sul TS2** (il reflector
  invia il TG 9; l'hotspot lo passa alla radio come TG 6, come Pi-Star). Tutto quello che trasmetti come
  chiamata di gruppo sul TS2 va al modulo collegato.
* Lo schermo mostra il reflector e il modulo (`XLX950 D`) al posto del talkgroup.

Passo dopo passo:

1. Programma un canale sulla radio: frequenza dell'hotspot, color code dell'hotspot, **TS2**, contatto
   **TG 6** (chiamata di gruppo) e il TG 6 nella lista dei gruppi in ricezione. Facoltativo: contatti di
   chiamata privata da 4001 a 4026 per cambiare modulo dalla radio, e 4000 per scollegare.
2. Web: **Modo DMR → Rete DMR → Server**, scegli **Reflector XLX (scegli sotto)** in fondo all'elenco.
3. Scrivi il numero del reflector in *Reflector XLX* (per esempio `950`) o sceglilo dai suggerimenti:
   sotto compaiono il nome o il paese e il modulo iniziale del reflector. Scegli il **modulo**.
4. **Collega ora (senza riavvio)** si collega subito. **Salva** lo conserva per il prossimo avvio (e
   riavvia).
5. Trasmetti sul TG 6. Il log mostra `Connected to XLX950` e `linking module D`.

Sullo schermo dell'hotspot: premi la manopola → **Talkgroup**. Con XLX come rete questo menu offre
*Reflector XLX* (l'elenco), *Scrivi un numero XLX*, *Modulo* (ruota per scegliere da A a Z, premi per
collegare) e *Scollega*.

Console: `xlx` (stato), `xlx list [testo]`, `xlx link 950 D`, `xlx module E`, `xlx off` (ritorno al
master).

Dalla radio: una chiamata privata da 4001 a 4026 collega quel modulo quando non ce n'è nessuno
collegato (per cambiare invia prima il 4000), una chiamata privata al 4000 scollega.

L'elenco dei reflector (circa 900) si scarica quando serve da
[pistar.uk XLXHosts.txt](https://www.pistar.uk/downloads/XLXHosts.txt) (numero, indirizzo, modulo
iniziale), con il [registro XLX](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) come riserva, e i nomi
e i paesi dall'elenco dei reflector del registro. Viene conservato per 7 giorni. Anche l'indirizzo del
reflector scelto viene salvato, così l'hotspot si collega all'avvio senza l'elenco.

Anche i profili conservano la scelta XLX: un profilo salvato mentre sei su XLX carica lo stesso
reflector e lo stesso modulo.

| Problema | Causa abituale |
|---|---|
| *In attesa della lista XLX* | Non c'è ancora internet, o i server della lista non hanno risposto: l'hotspot continua a provare |
| Nessuna risposta al login | Il reflector è spento o non ha il DMR, oppure il tuo DMR ID non è ancora nel suo database (gli ID nuovi ci mettono un giorno) |
| Collegato, ma non si sente niente | Il modulo è silenzioso, oppure la radio non è sul TG 6 / TS2 (controlla la lista dei gruppi in ricezione) |

## Master di riserva

*Fallback server* accetta un secondo master **della stessa rete**. Dopo che i tentativi di login sul
primo falliscono, l'hotspot passa al secondo e lo registra nel log. Lascialo vuoto per restare su uno solo.

## Opzioni (RPTO) { #options-rpto }

Il campo *Options* viene inviato dopo il login, esattamente come digitato (al massimo 255 caratteri). È il modo in cui
FreeDMR, ADN, DMR+ e SystemX impostano i talkgroup statici, il riflettore predefinito, la lingua degli
annunci vocali e altro. BrandMeister e TGIF lo ignorano.

Esempio per FreeDMR, TG 91 statico sullo slot 2, un solo talkgroup alla volta, timer di 10 minuti:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemi di login { #login-problems }

Quando il master rifiuta l'hotspot risponde con un *NAK*; la console (`diag`) e il log indicano a quale
passo e che cosa significa di solito:

| Rifiutato a | Causa abituale |
|---|---|
| Login | Il DMR ID (o ID + ESSID) non è noto o non è consentito su questa rete |
| Password | Password dell'hotspot errata. BrandMeister e TGIF usano quella personale della loro pagina self-care, non la password del tuo account |
| Configuration | Questo ID è già collegato da un altro hotspot: dai a ogni hotspot il suo ESSID |
| Running | Il master ha chiuso la sessione: spesso lo stesso ID è connesso altrove |
| No answer | L'host è sbagliato, spento o bloccato dalla tua connessione internet: non è un problema di password |

## Profili

!!! tip "Richiesto dagli utenti"
    Un hotspot tascabile cambia posto: casa, il radioclub, un viaggio. I **profili** conservano le
    impostazioni di rete e radio di ogni posto e le cambiano tutte insieme, come il gestore dei profili di WPSD.

Un profilo contiene esattamente le impostazioni di rete e radio: l'origine DMR (rete o relay ESP-NOW),
master e master di riserva, porta, password, opzioni (RPTO), il suffisso dell'ID dell'hotspot (ESSID),
frequenza RX e TX, color code, potenza RF, i talkgroup preferiti, *un talkgroup alla volta* e il
talkgroup collegato dall'hotspot quando l'hai salvato. Reti Wi-Fi, accesso web, schermo, lingua e
servizi (Telegram, MQTT, DAPNET...) **non** fanno parte di un profilo: restano come sono.

Fino a **5 profili**, ognuno con un nome di massimo 16 caratteri.

- **Pagina web**: *DMR Mode*, scheda **Profili**. Scegli un numero, scrivi un nome e salva le
  impostazioni attuali; ogni profilo salvato mostra rete, server, frequenza, color code e talkgroup, con
  *Carica*, *Rinomina* ed *Elimina*. La password non viene mai mostrata: la pagina sa solo che ce n'è una salvata.
- **Sull'hotspot**: premi la manopola, **Profiles**. Il profilo attivo ha un punto verde; premine uno per
  caricarlo. L'ultima riga, *Salva le attuali come nuovo profilo*, salva le impostazioni in uso come *Profile N*.
- **Console**: `profile list`, `profile save 2 Club`, `profile load 2`, `profile rename 2 Club`,
  `profile del 2` (vedi [Console](console.md)).

Caricare un profilo applica le sue impostazioni, le salva come attuali e rientra nella sua rete **senza
riavvio**: l'hotspot chiude la sessione con il vecchio master, entra nel nuovo, invia al modem la nuova
frequenza e il color code e, dopo il login, collega il talkgroup del profilo. Solo un profilo che passa
tra una rete e il relay ESP-NOW riavvia l'hotspot.

I profili stanno nella flash interna (`/profiles/<n>.json`, senza password) e le loro password nella
memoria delle impostazioni (NVS), come le impostazioni principali. **Non** fanno parte di *Export
configuration* né degli snapshot della configurazione: dopo *Reset all settings* i file restano ma le
password no, e caricandone uno resta la password in uso (salvalo di nuovo con quella giusta).
## Rapporto di posizione APRS

!!! tip "Richiesto dagli utenti"
    Come su Pi-Star, l'hotspot può comparire sulla mappa APRS (aprs.fi e altre).

Nell'interfaccia web: **Messaggistica → Posizione APRS**. Spento per impostazione predefinita.

| Impostazione | Predefinito | Note |
|---|---|---|
| Attiva | Spento | |
| SSID | 10 | Inviato come `NOMINATIVO-10`; 0 significa nessun SSID |
| Intervallo | 30 min | Minimo 10 min |
| Simbolo | `/r` | Tabella e codice, due caratteri |
| Commento | `ESP32 MMDVM Hotspot <frequenza> MHz CC<color code>` | Fino a 60 caratteri |
| Latitudine, longitudine | La posizione di Configurazione hotspot | Gradi decimali. *Usa la posizione di questo telefono* le compila dal browser |

L'hotspot si collega a `rotate.aprs2.net:14580`, entra con il tuo nominativo e il passcode standard
APRS-IS (calcolato dal nominativo, niente da digitare), invia un rapporto di posizione e si
scollega. Il primo parte un minuto dopo l'avvio, o subito quando attivi l'opzione, poi uno per
intervallo. Gira in un proprio task in background, quindi un server lento non tocca mai l'audio DMR.
Ogni rapporto è nel log (`[APRS]`). Console: `aprs` mostra lo stato e l'ultimo esito, `aprs now` ne
invia uno subito.

!!! note "Solo internet"
    Questo comunica la posizione solo alla rete internet APRS-IS. L'hotspot non trasmette APRS in RF
    e nulla viene inviato via DMR.

*Usa la posizione di questo telefono* richiede un browser che dia la posizione alla pagina. La
maggior parte lo fa solo su pagine sicure (https) e la pagina dell'hotspot è in http, quindi potresti
dover scrivere le coordinate a mano (qualsiasi app di mappe le mostra).
## YSF (System Fusion)

!!! tip "Su richiesta degli utenti"
    L'hotspot parla anche **Yaesu System Fusion (C4FM)** tramite i reflector YSF. È attivo un solo modo
    alla volta: DMR o YSF. Il cambio richiede un secondo e nessun riavvio.

!!! warning "Non ancora provato in aria"
    La parte di rete è stata provata (elenco dei reflector, collegamento, chiamate dal reflector alla
    radio), ma le chiamate da una radio YSF non sono ancora state provate in aria. Se lo provi,
    raccontaci com'è andata in [Aiuto](help.md).

**Scegliere il modo.** Sullo schermo: premi la manopola → *Modo* → *YSF*. Nella pagina web: il
selettore *Modo attivo* della dashboard, oppure *Modo YSF → Rendi YSF il modo attivo*. Dalla console:
`mode ysf` (e `mode dmr` per tornare). La scelta resta dopo un riavvio. L'hotspot non scorre i modi da
solo: funziona il modo attivo.

**Scegliere il reflector.** L'elenco dei reflector YSF (l'[elenco host YSF di
Pi-Star](https://www.pistar.uk/downloads/YSF_Hosts.txt)) viene scaricato la prima volta che lo apri e
conservato per una settimana.

* Schermo: premi la manopola → *Reflector YSF*: preferiti, per paese, tutti per nome, oppure digita il
  numero del reflector. *Aggiungi ai preferiti* mette quello collegato nel tuo elenco.
* Pagina web: *Modo YSF → Reflector*: cerca per nome, descrizione o numero, filtra per paese, segna i
  preferiti con la stella, oppure scrivi host e porta di un reflector non in elenco.
* Console: `ysf link 21080`, `ysf link <nome>`, `ysf link host:porta`, `ysf unlink`, `ysf find <testo>`.

Il reflector salvato viene ricollegato a ogni avvio (impostazione *Collega il reflector salvato
all'avvio*).

**La radio.** Programma un canale C4FM sulla frequenza dell'hotspot, modo digitale *DN* o *VW*, senza
DG-ID (o 00). Lo schermo mostra chi parla, il reflector e se la chiamata arriva dalla tua radio (RF) o
dal reflector (NET); il nome arriva da RadioID tramite il nominativo, quando la stazione è registrata.

**Impostazioni** (*Modo YSF → Impostazioni YSF*): suffisso del nominativo (inviato come
*NOMINATIVO-SUFFISSO*, lascialo vuoto se il reflector non lo chiede), tempo di hang, livello TX (0 =
quello globale) e deviazione bassa.

Non supportati: i comandi Wires-X dalla radio (il reflector si sceglie sull'hotspot). Per usare una
radio C4FM sui talkgroup DMR, vedi [Radio C4FM sui talkgroup DMR](crossmode.md).

### Stanze FCS { #fcs-rooms }

!!! tip "Richiesto dagli utenti"
    FCS è l'altra rete di reflector System Fusion, accanto a YSF. In modo YSF l'hotspot collega
    **o** un reflector YSF **o** una stanza FCS, uno alla volta. Collegarne uno scollega l'altro.

Una stanza si scrive *FCSsss-rr*: server *sss* e stanza *rr*, per esempio *FCS004-50* (numero `00450`).
Ogni server risponde su `fcssss.xreflector.net`, porta UDP 62500. Il protocollo segue YSFGateway di
G4KLX: l'hotspot invia un *PING* con i primi sei caratteri del tuo nominativo ogni 0,8 s, invia le tue
frequenze, il locatore (dalla latitudine e longitudine dell'hotspot) e il DMR ID quando la stanza
risponde, e *CLOSE* quando scolleghi. Il suffisso del nominativo delle impostazioni YSF non si usa su
FCS.

I nomi delle stanze arrivano dall'[elenco host FCS di Pi-Star](https://www.pistar.uk/downloads/FCS_Hosts.txt)
(l'elenco di xreflector.net), scaricato la prima volta che apri le stanze FCS e conservato per una
settimana. Le stanze senza nome (*nn*) non compaiono nell'elenco ma si possono collegare lo stesso con il
numero. Quando l'elenco non si può scaricare si usa l'elenco dei server integrato: ogni stanza si può
comunque scrivere.

* Schermo: premi la manopola → *Reflector YSF* → *Stanze FCS*: stanze preferite, *Digita una stanza*
  (`00450`), oppure un server e poi una delle sue stanze. *Aggiungi ai preferiti* nella pagina YSF mette
  la stanza collegata tra le tue stanze preferite.
* Pagina web: *Modo YSF → Stanze FCS*: scrivi il numero di una stanza, oppure cerca per nome o numero,
  filtra per server, segna i preferiti con la stella.
* Console: `ysf fcs 00450` (anche `FCS00450` o `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <testo>`, `ysf fcs fav [<stanza>]`; `ysf unlink` lascia la stanza.

!!! warning "Provato in aria in parte"
    Il collegamento FCS segue il sorgente di YSFGateway. L'elenco delle stanze (circa 1400) e il
    collegamento sono stati provati su stanze reali (FCS001-00, -01 e -06 hanno risposto a ogni poll).
    Durante la prova non è passata voce, quindi l'audio è ancora da confermare: se lo provi, raccontaci
    com'è andata in [Aiuto](help.md).

## D-Star { #d-star }

!!! tip "Su richiesta degli utenti"
    L'hotspot parla anche **D-Star** tramite i reflector DCS, XLX e XRF. È attivo un modo alla volta:
    DMR, YSF o D-Star. Il cambio richiede un secondo e nessun riavvio.

!!! warning "Non ancora provato in aria"
    La parte di rete è stata provata (collegamenti DCS e XRF, chiamate dal reflector), ma le chiamate da
    una radio D-Star, i comandi UR e il test eco non sono ancora stati provati in aria. Se li provi,
    raccontaci com'è andata in [Aiuto](help.md).

**Scegliere il modo.** Sullo schermo: premi la manopola → *Modo* → *D-STAR*. Nella pagina web: il
selettore *Modo attivo* nella dashboard, oppure *Modo D-Star → Rendi D-Star il modo attivo*. Dalla
console: `mode dstar`. La scelta resta dopo un riavvio.

**Reflector supportati.**

| Tipo | Protocollo | Esempio |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | non supportato |

I reflector REF (DPlus) accettano solo gateway registrati sulla rete D-Star, quindi l'hotspot non può
collegarli. Quasi tutti sono raggiungibili anche da un reflector XLX o DCS: usa quello. Gli elenchi dei
reflector ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) e
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), di Pi-Star) si scaricano la prima volta che
li apri e restano per una settimana.

* Schermo: premi la manopola → *Reflector D-Star*: preferiti, XLX / DCS, XRF, oppure digita un numero
  XLX; poi gira fino alla lettera del modulo e premi per collegare. *Aggiungi ai preferiti* tiene nel
  tuo elenco il reflector e il modulo collegati.
* Pagina web: *Modo D-Star → Reflector*: cerca per nome o host, filtra per tipo, metti la stella ai
  preferiti o digita un nome. I pulsanti *Collega* usano il modulo scelto in alto.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <testo>`, `dstar fav XLX123 B`.

Il reflector salvato viene ricollegato a ogni avvio (impostazione *Collega il reflector salvato
all'avvio*).

**La radio.** Programma un canale D-Star (modo DR) sulla frequenza dell'hotspot:

| Campo | Valore |
|---|---|
| MY | il tuo nominativo |
| RPT1 | il nominativo dell'hotspot con la lettera del modulo all'8ª posizione, per esempio `PA1ABC B` |
| RPT2 | il nominativo dell'hotspot con `G` all'8ª posizione, per esempio `PA1ABC G` |
| UR | `CQCQCQ` per parlare sul reflector |

La lettera del modulo è quella di *Impostazioni D-Star* (B di default). L'hotspot accetta qualsiasi
RPT1 e RPT2, ma con questi valori la radio si comporta come con Pi-Star.

**Comandi dalla radio (campo UR).** Metti il comando in UR, trasmetti per un secondo e rilascia.
L'hotspot lo esegue, non lo invia mai al reflector, e risponde con una breve trasmissione il cui testo
mostra il risultato sulla radio:

| UR | Cosa fa |
|---|---|
| `XLX123BL` | collega XLX123 modulo B (reflector, modulo, `L`); anche `DCS001CL`, `XRF012AL` |
| `       U` | scollega (7 spazi, poi `U`) |
| `       I` | dice quale reflector è collegato |
| `       E` | test eco: quello che dici viene riprodotto quando rilasci |

Rimetti `CQCQCQ` in UR per parlare. Le risposte si possono disattivare in *Impostazioni D-Star*.

**Lo schermo** mostra chi parla, il nome (da RadioID per nominativo, se la stazione ne ha uno), il
reflector e il modulo, se la chiamata arriva dalla tua radio (RF) o dal reflector (NET), e il testo
che invia la radio (dati lenti).

**Impostazioni** (*Modo D-Star → Impostazioni D-Star*): modulo dell'hotspot, suffisso delle risposte
dell'hotspot, risposta via radio dopo i comandi UR, livello TX (0 = quello globale) e *Collega il
reflector salvato all'avvio*.

Non supportati: reflector REF (DPlus), instradamento per nominativo via ircDDB (UR = un nominativo),
GPS / DPRS e dati veloci.

## P25

!!! tip "Su richiesta degli utenti"
    L'hotspot parla anche **APCO P25 (fase 1)** tramite i reflector P25. È un modo attivo in più, come
    YSF: il cambio richiede un secondo e nessun riavvio.

!!! warning "Non ancora provato in aria"
    Le chiamate dalla rete alla radio sono state provate, ma le chiamate da una radio P25 non sono
    ancora state provate in aria. Se lo provi, raccontaci com'è andata in [Aiuto](help.md).

**Scegliere il modo.** Sullo schermo: premi la manopola → *Modo* → *P25*. Nella pagina web: *P25 Mode →
Rendi P25 il modo attivo*. Nella console: `mode p25` (e `mode dmr` per tornare).

**Scegliere il talkgroup.** In P25 il numero del reflector è il talkgroup (per esempio 10200). L'elenco
dei reflector (la [lista host P25 di Pi-Star](https://www.pistar.uk/downloads/P25_Hosts.txt)) viene
scaricato all'avvio del modo e tenuto per una settimana.

* Schermo: premi la manopola → *Talkgroup P25*: preferiti, tutti, oppure digita il numero. *Aggiungi ai
  preferiti* tiene quello collegato nel tuo elenco.
* Pagina web: *P25 Mode → Talkgroup*: cerca per numero o host, segna i preferiti con la stella, oppure
  digita numero, host e porta che non sono nell'elenco.
* Console: `p25 link 10200`, `p25 link 12345 host:porta`, `p25 unlink`, `p25 find <testo>`, `p25 fav`.
* Radio: con *Segui il talkgroup della radio* attivo (predefinito), una chiamata verso un altro
  talkgroup dell'elenco collega quello, come fa P25Gateway. Il TG 9999 scollega.

Le chiamate dalla tua radio vanno sempre al talkgroup collegato. Il talkgroup salvato viene ricollegato
a ogni avvio (impostazione *Collega il talkgroup salvato all'avvio*).

**La radio.** Programma un canale P25 convenzionale sulla frequenza dell'hotspot con NAC 293 e il
talkgroup del reflector. L'ID della tua radio è il tuo ID DMR: lo schermo mostra chi parla con il nome da
RadioID.

**Impostazioni** (*P25 Mode → Impostazioni P25*): NAC (3 cifre esadecimali; F7E accetta qualsiasi NAC),
tempo di hang, livello TX (0 = quello globale), collegamento all'avvio e segui la radio. Console:
`p25 nac 293`, `p25 follow off`.

Non supportati: fase 2 (TDMA), trunking e dati (TSDU, PDU).

## NXDN

!!! tip "Su richiesta degli utenti"
    L'hotspot parla anche **NXDN** (Kenwood NXDN, Icom IDAS) tramite i reflector NXDN. È un modo attivo
    in più, come YSF: il cambio richiede un secondo e nessun riavvio.

!!! warning "Non ancora provato in aria"
    Le chiamate dalla rete alla radio sono state provate, ma le chiamate da una radio NXDN non sono
    ancora state provate in aria. Se lo provi, raccontaci com'è andata in [Aiuto](help.md).

**Scegliere il modo.** Sullo schermo: premi la manopola → *Modo* → *NXDN*. Nella pagina web: *NXDN Mode
→ Rendi NXDN il modo attivo*. Nella console: `mode nxdn`.

**Scegliere il talkgroup.** Come in P25, il numero del reflector è il talkgroup (per esempio 65000).
L'elenco (la [lista host NXDN di Pi-Star](https://www.pistar.uk/downloads/NXDN_Hosts.txt)) viene
scaricato all'avvio del modo e tenuto per una settimana. Schermo (*Talkgroup NXDN*), pagina web (*NXDN
Mode → Talkgroup*) e console (`nxdn link 65000`, `nxdn unlink`, `nxdn find <testo>`, `nxdn fav`)
funzionano come in P25, e così anche *Segui il talkgroup della radio* (il TG 9999 scollega).

**La radio.** Programma un canale NXDN convenzionale sulla frequenza dell'hotspot: NXDN 4800 (6,25 kHz),
RAN 1, chiamata di gruppo al talkgroup del reflector. Il tuo ID NXDN viene da RadioID: lo schermo mostra
chi parla con il nominativo del database NXDN di RadioID.

**Impostazioni** (*NXDN Mode → Impostazioni NXDN*): RAN (da 0 a 63), tempo di hang, livello TX,
collegamento all'avvio e segui la radio. Console: `nxdn ran 1`.

Non supportati: NXDN 9600 (12,5 kHz), trunking e chiamate dati.
