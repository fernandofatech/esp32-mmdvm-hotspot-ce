---
description: "Il DMR sull'ESP32 MMDVM Hotspot CE: storia del modo, radio e reti compatibili, cosa supporta l'hotspot, e passo per passo per l'hotspot e per le radio AnyTone, TYT, Retevis e OpenGD77."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-it.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Impostazioni rapide</p>
<div class="ce-quick__item"><span>Frequenza</span><strong>434,000 MHz</strong><small>simplex, predefinita dell'hotspot</small></div>
<div class="ce-quick__item"><span>Accesso radio</span><strong>CC 1 · TS2</strong><small>color code 1, time slot 2</small></div>
<div class="ce-quick__item"><span>La tua identità</span><strong>DMR ID</strong><small>da RadioID</small></div>
<div class="ce-quick__item"><span>Dove parlare</span><strong>TG 91</strong><small>Mondiale; Parrot 9990 per provare</small></div>
</div>

## Cos'è { #what-it-is }

Il DMR (Digital Mobile Radio) è uno standard radio digitale aperto dell'ETSI, l'istituto europeo per gli
standard di telecomunicazione. Divide un canale da 12,5 kHz in **due time slot**, così un ponte porta
due chiamate insieme, e usa il codec voce **AMBE+2** di DVSI.

**Storia.** L'ETSI ha pubblicato il primo standard DMR, TS 102 361, nell'aprile 2005, per la radio
professionale e aziendale. I radioamatori hanno cominciato a usarlo intorno al 2010, sulla spinta della
rete DMR-MARC, con ponti costruiti per il mercato professionale. Sono arrivati portatili economici, e nel
novembre 2015 è nato **BrandMeister**: una rete mondiale di master fatta per i radioamatori. Gli hotspot
come questo usano il protocollo e il software MMDVM di Jonathan Naylor G4KLX, che questo firmware segue.

## Compatibilità { #compatibility }

**Radio.** Quasi ogni radio DMR funziona con un hotspot simplex: basta che trasmetta e riceva sulla
stessa frequenza con un color code e il time slot 2.

| Famiglia di radio | Esempi | Note |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | CPS di fabbrica o [qdmr](https://dm3mat.de/software/qdmr) |
| TYT e Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | CPS di fabbrica o qdmr; la famiglia MD-UV380 può anche usare OpenGD77 |
| Radioddity e Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | CPS di fabbrica o qdmr |
| Firmware aperto | OpenGD77 e le sue versioni per RD-5R, DM-1801, MD-UV380 e DM-1701 | Firmware libero con il suo CPS ([OpenGD77](https://www.opengd77.com/)); anche qdmr le programma |
| Radio DMR professionali | Motorola, Hytera e altre | Serve un canale con la frequenza dell'hotspot, il color code e il TS2; si programmano con il software del costruttore |

**Reti.** L'hotspot parla il protocollo Homebrew (MMDVM), quindi entra in BrandMeister, TGIF, FreeDMR,
ADN Systems, DMR+ (IPSC2), SystemX e altri master Homebrew, e può usare un **reflector XLX** come rete
DMR. Server, porte e password: [Reti](../networks.md).

**Cosa fa questo hotspot in DMR**

| Funzione | Supportata |
|---|---|
| Chiamate di gruppo ai talkgroup, in entrambe le direzioni | Sì |
| Chiamate private (per esempio 9990 Parrot, 4000 scollega) | Sì |
| Collegare talkgroup dall'hotspot (manopola, web, console), senza programmare la radio | Sì ([Talkgroup](../talkgroups.md)) |
| Modalità chiamata privata (le chiamate dalla tua radio vanno a una stazione) | Sì |
| Reflector XLX come rete, moduli da A a Z | Sì ([più sotto](#xlx)) |
| Talkgroup statici su BrandMeister e TGIF (chiave API) | Sì ([Gestione BrandMeister](../talkgroups.md#bm-manager)) |
| Comandi remoti con una chiamata privata dalla tua radio | Sì, spenti di default ([Comandi remoti](../talkgroups.md#remote-commands)) |
| Talker Alias mostrato sullo schermo | Sì, ricevuto dalla rete |
| Time slot | **TS2** su un hotspot simplex (la pagina *Impostazioni radio* mostra quale slot usare) |
| SMS DMR, GPS / posizione e altri dati dalla radio | **Sì**, nei due sensi: SMS di BrandMeister e GPS verso APRS ([come](../talkgroups.md#sms-gps)) |
| Late entry (radio sentita dopo l'inizio di una chiamata) | Mostrata sullo schermo, non inviata alla rete: una chiamata parte solo dopo un header voce pulito |

## Usarlo sull'hotspot { #using-it-on-the-hotspot }

La prima configurazione (nominativo, DMR ID, rete, password, frequenza, color code) è in
[Prima configurazione](../setup.md). Poi:

**Scegli il modo**

* Schermo: premi la manopola → *Modo: ...* → *DMR*.
* Pagina web: il selettore *Modo attivo* della dashboard.
* Console: `mode dmr`.

**Guarda cosa serve alla radio.** Premi la manopola → *Impostazioni radio*. La pagina mostra la
frequenza, il color code, il time slot (2), un talkgroup e il tuo ID: programma la radio esattamente
con questi valori.

**Scegli il talkgroup**

* Dalla radio: trasmetti su un talkgroup. La rete lo collega (talkgroup dinamico).
* Schermo: premi la manopola → *Talkgroup* → *Preferiti*, *Tutti i talkgroup BrandMeister*, *Scrivi un
  talkgroup* o *Chiamata privata*. Ruota e premi per collegare.
* Pagina web: *Modi → Modo DMR → Talkgroup*: *Collega* accanto a un preferito, oppure scrivi un numero.
* Console: `tg 91`; `unlink` lascia i talkgroup dinamici; `fav add 724 Brazil` salva un preferito.

Per lasciare tutto: premi la manopola → *Scollega TG (4000)*, il pulsante web *Scollega i talkgroup
(4000)*, oppure una chiamata privata al 4000 dalla radio.

### Reflector XLX al posto di un master { #xlx }

Pagina web: *Modo DMR → Rete DMR → Server → Reflector XLX*, scegli il numero e il modulo, *Collega ora
(senza riavvio)*. Schermo: premi la manopola → *Talkgroup* → *Reflector XLX*, *Scrivi un numero XLX*,
*Modulo*, *Scollega*. Console: `xlx link 950 D`, `xlx module E`, `xlx off`. Sulla radio, parla sul
**TG 6**, TS2. Dettagli: [Reflector XLX](../networks.md#xlx).

## Configurare la radio { #setting-up-the-radio }

**Esempio completo** con i valori di default dell'hotspot (cambia la frequenza e il color code se li hai
modificati):

| Campo | Valore |
|---|---|
| Tipo di canale | Digitale (DMR) |
| Frequenza RX | 434,000 MHz |
| Frequenza TX | 434,000 MHz (simplex, senza shift) |
| Color code | 1 |
| Time slot | 2 |
| Contatto TX | TG 91, chiamata di gruppo |
| Lista dei gruppi in ricezione | TG 9, TG 91, TG 724 (il tuo paese), TG 6 se usi XLX |
| ID radio | il tuo DMR ID da [RadioID](https://www.radioid.net/), con il tuo nominativo |
| Potenza | il livello più basso |
| Contatti in più | 9990 chiamata privata (Parrot), 4000 chiamata privata (scollega) |

Quando imposti un ESSID, l'hotspot entra in rete come il tuo DMR ID con due cifre in più (per esempio
`123456701`); la radio tiene il tuo ID semplice da 7 cifre.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

Nel CPS AnyTone:

1. *Digital Contact List* (*Talk Groups*): aggiungi i TG 91, 9, 724 come chiamate di gruppo; 9990 e
   4000 come chiamate private.
2. *Receive Group List*: una lista con i TG 9, 91 e 724.
3. *Channel*: un canale nuovo con *Channel Type* = D-Digital, *Receive Frequency* e *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = la
   lista qui sopra, *Radio ID* = il tuo ID, *Transmit Power* = Low.
4. *Zone*: metti il canale in una zona e scrivi il codeplug.

I nomi dei menu e dei campi cambiano un po' tra versioni del CPS e modelli. qdmr può scrivere lo stesso
canale dal nostro [codeplug pronto](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 e Retevis RT3S

Nel CPS TYT: aggiungi i contatti in *Digital Contacts*, una *Digital RX Group List*, poi un canale con
*Channel Mode* = Digital, la stessa frequenza in RX e TX, *Color Code* = 1, *Repeater Slot* = 2,
*Contact Name* = TG 91 e la lista dei gruppi. Le parole cambiano con la versione del CPS; cerca *slot*,
*color code* e *group list*. Anche qdmr supporta queste radio.

### Radioddity GD-77 (o qualsiasi radio) con OpenGD77

Carica i file CSV di [Codeplug pronti](codeplugs.md#opengd77) nel CPS di OpenGD77, oppure sulla radio:
crea un canale nuovo su 434,000 MHz, imposta *Colour Code* 1, *Timeslot* 2 e il contatto TG 91. Con
OpenGD77 puoi anche cambiare talkgroup dai menu della radio; con questo hotspot puoi anche lasciare la
radio su un canale e collegare i talkgroup dalla manopola.

### Provalo

1. Scegli il canale e trasmetti per due secondi sul TG 91. Lo schermo dell'hotspot mostra il tuo
   nominativo, *TG 91* e RX; la rete collega il TG 91.
2. Scegli *HS Parrot 9990* e di' qualche parola: BrandMeister te le ripete.
3. Nessuna risposta? Controlla prima il color code e il time slot, poi *Calibra* nel menu della
   manopola ([Schermate](../screens.md#calibrate)) se lo schermo mostra un tasso di errori di bit alto.

## Codeplug pronti { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr, per le radio AnyTone,
  TYT, Retevis, Radioddity, Baofeng DMR e OpenGD77.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): importazione CSV
  del CPS di OpenGD77.

Cosa contengono e come caricarli: [Codeplug pronti](codeplugs.md#dmr). Sono esempi: controllali prima di
scriverli nella radio.

## Per approfondire { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): lo standard
  dell'interfaccia radio DMR (download gratuito).
* [BrandMeister](https://brandmeister.network/) e il [wiki di BrandMeister](https://wiki.brandmeister.network/)
  (il wiki può mostrare un controllo anti-bot prima di aprirsi).
* [TGIF](https://tgif.network/) e [FreeDMR](https://www.freedmr.uk/): altre reti DMR.
* [RadioID](https://www.radioid.net/): per avere il tuo DMR ID.
* [qdmr](https://dm3mat.de/software/qdmr) e il suo [manuale](https://static.dm3mat.de/qdmr/manual/).
* [OpenGD77](https://www.opengd77.com/): firmware aperto per molte radio DMR.
* [DVSI](https://www.dvsinc.com/): l'azienda del codec AMBE+2.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) e [DMRGateway](https://github.com/g4klx/DMRGateway)
  di G4KLX, e [xlxd](https://github.com/LX3JL/xlxd), il reflector XLX.
* [Pi-Star](https://www.pistar.uk/) e il [manuale WPSD](https://manual.wpsd.radio/): il software per
  hotspot su Raspberry Pi a cui fanno riferimento molte guide.
* Su questo sito: [Talkgroup](../talkgroups.md), [Reti](../networks.md),
  [Modi voce](../voice-modes.md).
