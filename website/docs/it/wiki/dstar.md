---
description: "D-STAR sull'ESP32 MMDVM Hotspot CE: storia, radio Icom e Kenwood compatibili, reflector XLX, DCS e XRF, comandi UR, e passo per passo per l'hotspot e per le radio Icom in modo DR."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-it.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Impostazioni rapide</p>
<div class="ce-quick__item"><span>Frequenza</span><strong>434,000 MHz</strong><small>simplex, predefinita dell'hotspot</small></div>
<div class="ce-quick__item"><span>Accesso radio</span><strong>RPT1 · RPT2</strong><small>il tuo nominativo + B, + G</small></div>
<div class="ce-quick__item"><span>La tua identità</span><strong>Nominativo</strong><small>quello di Hotspot Config</small></div>
<div class="ce-quick__item"><span>Dove parlare</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ per parlare</small></div>
</div>

## Cos'è { #what-it-is }

D-STAR (Digital Smart Technologies for Amateur Radio) è uno standard di voce e dati digitali fatto per
i radioamatori. La voce è digitale (modo DV, GMSK a 4800 bit/s) con il codec **AMBE** di DVSI.

**Storia.** La Japan Amateur Radio League (JARL) ha cominciato la ricerca nel 1998, con fondi del
Ministero delle Poste e Telecomunicazioni giapponese, e ha pubblicato lo standard nel 2001. È un
protocollo aperto: chiunque può costruire radio per D-STAR. Icom ha messo in commercio la prima radio
D-STAR, la IC-2200H, nel 2004 e ne produce ancora la maggior parte. I ponti venivano collegati tra loro
attraverso i reflector (REF, con il protocollo DPlus), a cui poi si sono aggiunti DCS, XRF (DExtra) e
**XLX**, il reflector di LX3JL e LX1IQ che porta anche DMR, YSF e altri modi. Anche Kenwood produce
portatili D-STAR: il TH-D74 e il TH-D75.

## Compatibilità { #compatibility }

**Radio.**

| Famiglia di radio | Esempi | Note |
|---|---|---|
| Portatili Icom | ID-52A / ID-52A PLUS, ID-50A | Modo DR con l'elenco dei ponti, oppure i campi nominativo a mano |
| Veicolari e stazioni base Icom | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | Lo stesso modo DR dei portatili |
| Kenwood | TH-D75 (e il più vecchio TH-D74) | Portatili D-STAR con modo DR; i menu sono diversi da quelli Icom |
| Altre | modelli Icom più vecchi | Funziona qualsiasi radio che trasmette voce D-STAR DV sui 70 cm |

**Reti.**

| Tipo di reflector | Protocollo | Su questo hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Sì, per esempio `XLX123 B` |
| DCS | DCS (UDP 30051) | Sì, per esempio `DCS001 C` |
| XRF | DExtra (UDP 30001) | Sì, per esempio `XRF012 A` |
| REF | DPlus | **No**: i REF accettano solo gateway registrati sulla rete D-STAR. Molti reflector REF sono raggiungibili anche da un reflector XLX o DCS |

**Cosa fa questo hotspot in D-STAR**

| Funzione | Supportata |
|---|---|
| Voce verso e dai reflector XLX, DCS, XRF, moduli da A a Z | Sì |
| Collegare e scollegare dalla radio con i comandi UR | Sì (più sotto) |
| Test eco e "quale reflector?" dalla radio | Sì (`       E`, `       I`) |
| Breve risposta sulla radio dopo un comando | Sì (si può disattivare) |
| Testo dei dati lenti dalla radio mostrato sullo schermo | Sì |
| Reflector REF (DPlus) | No |
| Instradamento per nominativo via ircDDB (UR = un nominativo) | No |
| GPS / DPRS e dati veloci | No |

!!! warning "Non ancora provato in aria"
    La parte di rete è stata provata (collegamenti DCS e XRF, chiamate dal reflector). Le chiamate da
    una radio D-STAR, i comandi UR e il test eco non sono ancora stati provati in aria. Se li provi,
    raccontaci com'è andata in [Aiuto](../help.md).

## Usarlo sull'hotspot { #using-it-on-the-hotspot }

L'identità D-STAR è il tuo **nominativo** (nessun numero ID). È quello di *Configurazione hotspot*.

**Scegli il modo**

* Schermo: premi la manopola → *Modo: ...* → *D-STAR*.
* Pagina web: *Modi → Modo D-Star* → *Rendi D-Star il modo attivo*, oppure il selettore *Modo attivo*.
* Console: `mode dstar`.

**Collega un reflector**

* Schermo: premi la manopola → *Reflector D-Star*: *Preferiti*, *XLX / DCS*, *XRF* o *Scrivi un numero
  XLX*, poi ruota fino alla lettera del modulo e premi. *Aggiungi ai preferiti* lo salva; *Scollega*
  lo lascia.
* Pagina web: *Modo D-Star → Reflector*: scegli il modulo in alto, cerca, premi *Collega*.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <testo>`, `dstar fav XLX123 B`.

Gli elenchi dei reflector (DCS e XRF, di Pi-Star) si scaricano la prima volta e restano per una
settimana. Il reflector salvato viene ricollegato a ogni avvio.

**Impostazioni** (*Modo D-Star → Impostazioni D-Star*): il modulo dell'hotspot (B di default), il
suffisso delle risposte (`INFO` di default), risposte attive o no, livello TX (0 = quello globale),
*Collega il reflector salvato all'avvio*. Console: `dstar module C`.

## Configurare la radio { #setting-up-the-radio }

**Esempio completo.** Nominativo `PA1ABC` (qui va il tuo), modulo dell'hotspot B (quello di default),
frequenza dell'hotspot 434,000 MHz:

| Campo | Valore |
|---|---|
| Frequenza | 434,000 MHz |
| Duplex | Off (simplex) |
| Modo | DV |
| MY | `PA1ABC` (il tuo nominativo) |
| RPT1 | `PA1ABC B` (il nominativo dell'hotspot, la lettera del modulo all'8ª posizione) |
| RPT2 | `PA1ABC G` (`G` all'8ª posizione: il gateway) |
| UR | `CQCQCQ` per parlare sul reflector collegato |
| Potenza | il livello più basso |

Il nominativo si completa con spazi fino a 7 caratteri, così la lettera del modulo finisce all'8ª
posizione (`PA1ABC B` ha uno spazio, anche `PU2ABC B`, `K1AB   B` tre). L'hotspot accetta qualsiasi
RPT1 e RPT2, ma con questi valori la radio si comporta come con un Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (modo DR)

Le radio Icom usano il **modo DR** con un **elenco dei ponti**: il DR funziona solo con le voci
dell'elenco.

1. Aggiungi l'hotspot all'elenco dei ponti. Sulla ID-52 l'elenco è in *MENU → MEMORY → Repeater
   List*; nel software CS di Icom è la pagina *Repeater List*. Il nome del menu cambia; cerca
   *Repeater List*.
2. Compila la voce: un nome (per esempio *Hotspot*), il **call sign** `PA1ABC B` (il tuo nominativo,
   modulo all'8ª posizione), il **gateway call sign** `PA1ABC G`, la frequenza **434,000 MHz**, duplex
   **OFF**. Alcune radio chiedono prima il tipo: scegli il tipo di ponte DV, così compare il campo del
   gateway.
3. Premi **DR**. Imposta **FROM** (il ponte di accesso) su *Hotspot*.
4. Imposta **TO** sulla voce CQ locale / *Use Reflector* (UR = `CQCQCQ`) per parlare sul reflector che
   l'hotspot ha collegato.
5. Trasmetti. Lo schermo dell'hotspot mostra il tuo nominativo, il reflector e RX.

Sui Kenwood TH-D74 / TH-D75 l'idea è la stessa (elenco dei ponti, FROM, TO); i nomi sono quelli di
Kenwood.

### Senza modo DR

Quasi tutte le radio D-STAR permettono anche di scrivere i quattro campi nominativo (MY, UR, RPT1, RPT2)
per un canale DV. Usa la tabella qui sopra. Il nome del menu cambia; cerca *Call Sign*.

### Comandi dalla radio (campo UR)

Metti il comando in UR, trasmetti per un secondo e rilascia. L'hotspot lo esegue, non lo invia mai al
reflector, e risponde con una breve trasmissione il cui testo mostra il risultato:

| UR | Cosa fa |
|---|---|
| `XLX123BL` | collega XLX123 modulo B (reflector, modulo, `L`); anche `DCS001CL`, `XRF012AL` |
| `       U` | scollega (7 spazi, poi `U`) |
| `       I` | dice quale reflector è collegato |
| `       E` | test eco: quello che dici viene riprodotto quando rilasci |

Rimetti `CQCQCQ` in UR per parlare. Sulle radio Icom l'elenco TO può contenere questi comandi come
comandi *Reflector* (*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater Information*); il
nome del menu cambia.

## Codeplug pronto { #ready-codeplug }

Le radio Icom importano l'elenco dei ponti in CSV, ma le colonne cambiano da modello a modello e non
abbiamo potuto confermare un formato unico, quindi qui non c'è ancora un file. Aggiungi a mano l'unica
voce dell'hotspot con la tabella qui sopra (vedi anche [Codeplug pronti](codeplugs.md#other-modes)).

## Per approfondire { #go-deeper }

* [Standard D-STAR della JARL](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (PDF, in inglese).
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): radio e come funziona D-STAR.
* [xlxd](https://github.com/LX3JL/xlxd): il reflector XLX.
* [DStarGateway](https://github.com/g4klx/DStarGateway) e [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  di G4KLX, il riferimento che questo firmware segue.
* [Pi-Star](https://www.pistar.uk/): la fonte degli elenchi dei reflector DCS e XRF usati dall'hotspot.
* Su questo sito: [Reti: D-Star](../networks.md#d-star), [Modi voce](../voice-modes.md).
