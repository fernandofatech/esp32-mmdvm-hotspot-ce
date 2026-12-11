---
description: "Yaesu System Fusion (C4FM) sull'ESP32 MMDVM Hotspot CE: storia, radio Yaesu compatibili, reflector YSF e stanze FCS, cosa non è supportato (Wires-X), e passo per passo per l'hotspot e per le radio FT5D, FT-70D e FTM."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-it.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Impostazioni rapide</p>
<div class="ce-quick__item"><span>Frequenza</span><strong>434,000 MHz</strong><small>simplex, predefinita dell'hotspot</small></div>
<div class="ce-quick__item"><span>Accesso radio</span><strong>DG-ID 00</strong><small>modo DN (VW funziona anche su YSF)</small></div>
<div class="ce-quick__item"><span>La tua identità</span><strong>Nominativo</strong><small>impostato nella radio</small></div>
<div class="ce-quick__item"><span>Dove parlare</span><strong>YSF · FCS</strong><small>riflettori e stanze</small></div>
</div>

## Cos'è { #what-it-is }

System Fusion è il modo digitale di Yaesu. Usa la modulazione **C4FM** in un canale da 12,5 kHz e ha
diversi modi di trasmissione: **V/D** (sulla radio si vede come **DN**: voce con il codec AMBE+2 in metà
canale, dati nell'altra metà), **Voice FR** (si vede come **VW**: tutto il canale per la voce, codec
IMBE), **Data FR** (dati ad alta velocità) e il normale FM analogico. Su un hotspot "YSF" è il nome del
protocollo di rete e dei reflector.

**Storia.** Yaesu ha lanciato System Fusion nel settembre 2013 con il portatile FT1D, il veicolare
FTM-400D e il ponte DR-1. Il collegamento via internet di Yaesu è **WIRES-X**, che passa dagli apparati
nodo di Yaesu. Gli hotspot usano un'altra strada: i **reflector YSF**, scritti per la prima volta da
Jonathan Naylor G4KLX nel 2016 come parte del software MMDVM, e le stanze **FCS**, una seconda rete di
reflector (server su `xreflector.net`). Le FAQ di Yaesu stesse dicono che gli hotspot si collegano a
reflector YSF o FCS, che non fanno parte della rete WIRES-X.

## Compatibilità { #compatibility }

**Radio.** Qualsiasi radio Yaesu System Fusion:

| Famiglia di radio | Esempi | Note |
|---|---|---|
| Portatili | FT5D, FT-70D; prima FT1D, FT3D | DN e VW funzionano entrambi sui reflector YSF; solo DN su C4FM > DMR |
| Veicolari | serie FTM-310D, FTM-510D; prima FTM-400D, FTM-300D | Uguale |
| Ponti | DR-1, DR-2X, DR-3X | Non si usano con un hotspot |

**Reti.** Reflector YSF (l'elenco host YSF di Pi-Star, per numero, nome o paese) e stanze FCS
(`FCSsss-rr`). Una radio C4FM può anche parlare su un **talkgroup DMR** con il
[modo incrociato C4FM > DMR](cross-modes.md).

**Cosa fa questo hotspot in C4FM**

| Funzione | Supportata |
|---|---|
| Voce verso e dai reflector YSF e dalle stanze FCS | Sì, DN e VW passano senza modifiche |
| Nominativo e nome di chi chiama sullo schermo | Sì (nome da RadioID tramite il nominativo) |
| Scelta del reflector o della stanza sullo schermo, nella pagina web o dalla console | Sì |
| Comandi **Wires-X** dalla radio (il tasto Wires-X, ricerca delle stanze, cambio di stanza dalla radio) | **No**: scegli il reflector sull'hotspot |
| Instradamento per DG-ID (DGIdGateway: DG-ID diversi verso reflector diversi) | No: un reflector alla volta |
| Radio C4FM su un talkgroup DMR | Sì, [C4FM > DMR](cross-modes.md), solo DN |

!!! warning "Non ancora provato in aria"
    La parte di rete è stata provata (elenco dei reflector, collegamento, chiamate dal reflector alla
    radio), ma le chiamate da una radio C4FM non sono ancora state provate in aria. Il collegamento FCS
    è stato provato su stanze reali; l'audio è ancora da confermare. Se lo provi, raccontaci com'è
    andata in [Aiuto](../help.md).

## Usarlo sull'hotspot { #using-it-on-the-hotspot }

L'identità C4FM è il tuo **nominativo**.

**Scegli il modo**

* Schermo: premi la manopola → *Modo: ...* → *YSF*.
* Pagina web: *Modi → Modo YSF* → *Rendi YSF il modo attivo*, oppure il selettore *Modo attivo*.
* Console: `mode ysf`.

**Collega un reflector YSF**

* Schermo: premi la manopola → *Reflector YSF*: *Preferiti*, *Per paese*, *Tutti (per nome)*, *Digita
  un numero*. *Aggiungi ai preferiti* salva quello collegato; *Scollega* lo lascia.
* Pagina web: *Modo YSF → Reflector*: cerca per nome, descrizione o numero, filtra per paese, premi
  *Collega*. Un reflector che non è nell'elenco si può scrivere come host e porta.
* Console: `ysf link 21080`, `ysf link <nome>`, `ysf link host:porta`, `ysf unlink`, `ysf find <testo>`.

**Oppure una stanza FCS**

* Schermo: premi la manopola → *Reflector YSF* → *Stanze FCS*: stanze preferite, scrivi il numero di
  una stanza (`00450` è FCS004-50), oppure un server e poi una stanza.
* Pagina web: *Modo YSF → Stanze FCS*.
* Console: `ysf fcs 00450` (anche `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <testo>`.

Collegare una stanza scollega il reflector YSF, e viceversa. Quello salvato viene ricollegato a ogni
avvio. Dettagli: [Reti: YSF](../networks.md#ysf-system-fusion) e
[Stanze FCS](../networks.md#fcs-rooms).

**Impostazioni** (*Modo YSF → Impostazioni YSF*): suffisso del nominativo (lascialo vuoto se il
reflector non lo chiede), tempo di hang, livello TX (0 = quello globale), deviazione bassa, *Collega il
reflector salvato all'avvio*.

## Configurare la radio { #setting-up-the-radio }

**Esempio completo** con i valori di default dell'hotspot:

| Impostazione | Valore |
|---|---|
| Frequenza | 434,000 MHz |
| Shift | nessuno (simplex) |
| Modo | **DN** (anche VW funziona sui reflector YSF; per C4FM > DMR serve DN) |
| DG-ID | **00** in TX e in RX (o DG-ID disattivato) |
| Potenza | il livello più basso |
| Nominativo | il tuo nominativo, impostato nella radio |

### Yaesu FT5D, FT3D, FT-70D (portatili)

1. Sintonizza il VFO (o una memoria) su **434,000 MHz**, simplex: controlla che la radio non aggiunga
   uno shift da ponte su questa frequenza.
2. Premi il tasto **D/X** (MODE su alcuni modelli) finché il display mostra **DN**.
3. Imposta il **DG-ID** a 00 in trasmissione e in ricezione. Il nome del menu cambia con il modello;
   cerca *DG-ID*.
4. Metti la potenza al livello più basso e salva la frequenza in una memoria.
5. Trasmetti: lo schermo dell'hotspot mostra il tuo nominativo e il reflector.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (veicolari)

Gli stessi passi sulla banda che usi: frequenza 434,000 MHz senza shift, **D/X** su **DN**, DG-ID 00,
potenza bassa.

### A proposito di Wires-X

Il tasto **Wires-X** della radio parla con i nodi WIRES-X di Yaesu. L'hotspot non gli risponde, quindi
qui l'elenco delle stanze e la ricerca delle stanze della radio non fanno niente. Cambia reflector o
stanza sull'hotspot: manopola, pagina web o console.

## Codeplug pronto { #ready-codeplug }

Le radio Yaesu si configurano sulla radio stessa; la tabella qui sopra è tutto quello che serve alla
radio. Vedi [Codeplug pronti](codeplugs.md#other-modes).

## Per approfondire { #go-deeper }

* [Yaesu](https://www.yaesu.com/): radio System Fusion e manuali.
* [Pagina della Yaesu FT-70DR](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  le cui FAQ spiegano il DG-ID e la differenza tra WIRES-X e i reflector YSF / FCS.
* [YSFClients](https://github.com/g4klx/YSFClients) di G4KLX: YSFGateway, il riferimento per questo modo.
* [xreflector.net](http://xreflector.net/): server FCS (http semplice).
* [Pi-Star](https://www.pistar.uk/): la fonte degli elenchi YSF e FCS usati dall'hotspot.
* Su questo sito: [Reti: YSF](../networks.md#ysf-system-fusion), [Modi incrociati](cross-modes.md),
  [Modi voce](../voice-modes.md).
