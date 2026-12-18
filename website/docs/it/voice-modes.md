# Modi voce

L'hotspot parla **DMR, C4FM (YSF e FCS), D-Star, M17, P25 e NXDN**, e può mettere una radio C4FM su un
talkgroup DMR. È attivo un modo alla volta; il cambio richiede un secondo e nessun riavvio. Questa pagina
è la versione breve di ogni modo: cosa programmare sulla radio e come scegliere dove parlare. I dettagli
sono in [Reti](networks.md).

!!! info "Wiki dei modi"
    Per la storia di ogni modo, le radio che lo parlano, una configurazione completa della radio e i
    codeplug pronti, vedi il [Wiki dei modi](wiki/index.md).

| La tua radio | Modo sull'hotspot | Dove parli | Ti serve |
|---|---|---|---|
| DMR | DMR | talkgroup di BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX | DMR ID |
| DMR | DMR con un reflector XLX | un modulo XLX (da A a Z) | DMR ID |
| Yaesu C4FM | YSF | reflector YSF o stanze FCS | nominativo |
| Yaesu C4FM (DN) | C4FM > DMR | un talkgroup DMR | DMR ID |
| D-Star | D-STAR | reflector XLX, DCS e XRF | nominativo |
| M17 | M17 | reflector M17 (mrefd), moduli da A a Z | nominativo |
| P25 | P25 | reflector P25 (il numero è il talkgroup) | DMR ID |
| NXDN | NXDN | reflector NXDN (il numero è il talkgroup) | NXDN ID |

In ogni modo la radio usa la **frequenza dell'hotspot** sia in RX sia in TX (simplex).

## Cambiare modo

* **Schermo:** premi la manopola → *Modo*, ruota fino al modo e premi.
* **Pagina web:** il selettore *Modo attivo* della dashboard.
* **Console:** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

Il modo resta dopo un riavvio. *Spento (nessun modo voce)* tiene acceso il Wi-Fi e la pagina web con il
modem in silenzio.

![Menu della manopola](../assets/screens/tft-mode-menu.png){ width="320" }
![Modo](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**Radio:** color code dell'hotspot (1), **time slot 2**, un contatto di chiamata di gruppo verso il
talkgroup (per esempio TG 91), i talkgroup nella lista dei gruppi in ricezione. La chiamata privata 4000
scollega; la chiamata privata 9990 è il Parrot su BrandMeister.

**Scegliere il talkgroup:** trasmetti su di esso dalla radio, oppure premi la manopola → *Talkgroup* e
collegalo dall'hotspot (senza programmare la radio). Vedi [Talkgroup](talkgroups.md).

## DMR su un reflector XLX { #xlx }

!!! tip "Novità, richiesto dagli utenti"
    L'elenco dei reflector XLX è nell'hotspot: scegli il numero e il modulo, nessun indirizzo da cercare.

**Radio:** il canale DMR qui sopra, con il contatto **TG 6** (chiamata di gruppo) sul time slot 2.
Facoltativo: le chiamate private da 4001 a 4026 cambiano modulo (da A a Z), il 4000 scollega.

**Scegliere il reflector:** nella pagina web, *Modo DMR → Rete DMR → Server → Reflector XLX*. Poi sullo
schermo, premi la manopola → *Talkgroup*: *Reflector XLX* (l'elenco, circa 900), *Scrivi un numero XLX*,
*Modulo* e *Scollega*. Console: `xlx link 950 D`, `xlx module E`, `xlx off` per tornare al tuo master.

![XLX home](../assets/screens/tft-xlx-home.png){ width="320" }
![Menu XLX](../assets/screens/tft-xlx-chooser.png){ width="320" }
![Elenco XLX](../assets/screens/tft-xlx-list.png){ width="320" }
![Modulo XLX](../assets/screens/tft-xlx-module.png){ width="320" }

Dettagli: [Reflector XLX](networks.md#xlx).

## C4FM: reflector YSF

**Radio (Yaesu):** un canale sulla frequenza dell'hotspot, modo digitale **DN** o **VW**, DG-ID **00**
(o disattivato). Wires-X non si usa.

**Scegliere il reflector:** premi la manopola → *Reflector YSF*: preferiti, per paese, tutti per nome, o
scrivi il numero. Console: `ysf link 21080`, `ysf unlink`.

![YSF home](../assets/screens/tft-ysf-home.png){ width="320" }
![Reflector YSF](../assets/screens/tft-ysf-chooser.png){ width="320" }
![Per paese](../assets/screens/tft-ysf-groups.png){ width="320" }
![Elenco dei reflector](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM: stanze FCS { #fcs }

!!! tip "Novità, richiesto dagli utenti"
    FCS è l'altra rete C4FM. In modo YSF l'hotspot collega un reflector YSF **oppure** una stanza FCS.

**Radio:** lo stesso canale C4FM dello YSF.

**Scegliere la stanza:** premi la manopola → *Reflector YSF* → *Stanze FCS*: stanze preferite, *Digita
una stanza* (per esempio `00450` per FCS004-50), oppure un server e poi una stanza. Console:
`ysf fcs 00450`, `ysf fcs list 4`.

![Voce Stanze FCS](../assets/screens/tft-ysf-fcs.png){ width="320" }
![Server FCS](../assets/screens/tft-fcs-servers.png){ width="320" }
![Stanze FCS](../assets/screens/tft-fcs-rooms.png){ width="320" }

Dettagli: [Stanze FCS](networks.md#fcs-rooms).

## Radio C4FM su un talkgroup DMR { #c4fm-dmr }

!!! tip "Novità, richiesto dagli utenti"
    Come YSF2DMR su un Pi-Star: la tua Yaesu parla su un talkgroup DMR attraverso il login DMR che hai
    già.

**Radio:** il canale C4FM, ma **solo DN** (il VW non si può convertire; lo schermo te lo dice).

**Scegliere il talkgroup:** configura prima il DMR (usa lo stesso login). Poi premi la manopola →
*Modo* → *C4FM > DMR*, e nel menu *Talkgroup C4FM > DMR*: uno dei tuoi preferiti DMR o scrivi un
numero. Console: `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR durante una chiamata](../assets/screens/tft-x2d-home.png){ width="320" }
![Menu](../assets/screens/tft-x2d-menu.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg.png){ width="320" }

Dettagli: [Radio C4FM sui talkgroup DMR](crossmode.md).

## D-Star

**Radio:** un canale in modo DR sulla frequenza dell'hotspot:

| Campo | Valore |
|---|---|
| MY | il tuo nominativo |
| RPT1 | nominativo dell'hotspot, lettera del modulo all'8ª posizione (`PA1ABC B`) |
| RPT2 | nominativo dell'hotspot, `G` all'8ª posizione (`PA1ABC G`) |
| UR | `CQCQCQ` |

**Scegliere il reflector:** premi la manopola → *Reflector D-Star*: preferiti, XLX / DCS, XRF o scrivi
un numero XLX, poi il modulo. Dalla radio: UR `XLX123BL` collega, `       U` scollega. Console:
`dstar link XLX123 B`. I reflector REF (DPlus) non sono supportati.

![D-Star home](../assets/screens/tft-ds-home.png){ width="320" }
![Reflector D-Star](../assets/screens/tft-ds-chooser.png){ width="320" }
![Elenco dei reflector](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**Radio:** un canale M17 sulla frequenza dell'hotspot, sorgente = il tuo nominativo, CAN 0. La
destinazione può essere qualsiasi: le chiamate vanno al reflector collegato.

**Scegliere il reflector:** premi la manopola → *Reflector M17* → *Elenco reflector*, poi il modulo.
Dalla radio: destinazione `M17-XOR C` collega, `UNLINK` scollega, `ECHO` è il test eco. Console:
`m17 link M17-XOR C`.

Dettagli: [M17](m17.md).

## P25

**Radio:** un canale P25 convenzionale sulla frequenza dell'hotspot, **NAC 293**, il talkgroup del
reflector (per esempio 10200). L'ID della tua radio è il tuo DMR ID.

**Scegliere il talkgroup:** premi la manopola → *Talkgroup P25*, oppure chiama dalla radio un altro
talkgroup dell'elenco (il TG 9999 scollega). Console: `p25 link 10200`.

![P25 home](../assets/screens/tft-p25-home.png){ width="320" }
![Talkgroup P25](../assets/screens/tft-p25-chooser.png){ width="320" }
![Elenco P25](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**Radio:** un canale NXDN convenzionale sulla frequenza dell'hotspot, **NXDN 4800 (6,25 kHz)**,
**RAN 1**, una chiamata di gruppo al talkgroup del reflector (per esempio 65000).

**Scegliere il talkgroup:** premi la manopola → *Talkgroup NXDN*, oppure chiamalo dalla radio (il
TG 9999 scollega). Console: `nxdn link 65000`.

![NXDN home](../assets/screens/tft-nxdn-home.png){ width="320" }
![Talkgroup NXDN](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## Ascoltare nel browser { #player }

Il pulsante 🔊 nella barra in alto della pagina web apre il **lettore**: una finestrella che riproduce la
chiamata che passa dall'hotspot, nel browser, con circa mezzo secondo di ritardo. Riproduce tutti e sette i modi voce:
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** e **YSF** in modalità larga (VW) e normale (DN), dal
riflettore e dalla tua radio. Le chiamate cifrate restano mute. Per un talkgroup BrandMeister la pagina Live
ha anche il link **Ascolta su Hoseline**.

La prima volta il browser carica il decodificatore (circa 200 KB) da GitHub e ne consegna una copia
all'hotspot, che la tiene in LittleFS. Il lettore e i decodificatori sono opera di PD2EMC nel firmware
originale; i decodificatori sono Codec 2 e i decodificatori IMBE e D-Star di RadioFoundry e il
dmr-vocoder di VA3BPF per l'AMBE+2, usato con il suo permesso per il radiantismo (crediti nella pagina License).

### Parlare dal player (M17) { #talk }

In modalità **M17**, collegato a un reflector, il player mostra anche il pulsante **Tieni premuto per
parlare**. Tienilo premuto (o la barra spaziatrice) e parla; rilascia per smettere. Con **Tocca per iniziare,
tocca per smettere** spuntato, un tocco inizia e il successivo smette, e il tasto play/pausa delle cuffie fa
lo stesso mentre il player suona. Il browser registra il microfono e codifica Codec 2 da solo; l'hotspot lo
manda al reflector come chiamata del tuo nominativo, solo in rete (non lo trasmette in RF). Con una chiamata in
aria il pulsante risponde "occupato", e la chiamata si ferma dopo 3 minuti.

- **Il microfono vuole HTTPS.** I browser aprono il microfono solo su pagine sicure, e l'hotspot serve HTTP.
  Mettilo dietro un reverse proxy con HTTPS nella tua rete (Traefik, Caddy, nginx) oppure, in Chrome o Edge
  (anche su Android), aggiungi l'indirizzo dell'hotspot in
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. Su iPhone o iPad funziona solo HTTPS.
- **Cuffie Bluetooth:** abbinale al telefono o al computer. L'ESP32-S3 ha solo Bluetooth LE, senza i profili
  Classic che usano le cuffie (A2DP, HFP), quindi l'hotspot non può abbinarle da solo.
- Per ora solo M17. Gli altri modi richiedono un codificatore vocale nel browser; il DMR aspetta il permesso
  dell'autore per usare il suo codificatore.

## Cosa è stato provato in aria

La parte di rete di ogni modo è stata provata su reflector e talkgroup reali. Le chiamate da una radio
vera sono state provate in DMR. Per gli altri modi la parte radio segue il software di riferimento
(MMDVMHost e i gateway di G4KLX) e i vettori di test, ma non è ancora stata provata con una radio vera.
Se ne usi uno, raccontaci com'è andata in [Aiuto](help.md): serve a tutti.
