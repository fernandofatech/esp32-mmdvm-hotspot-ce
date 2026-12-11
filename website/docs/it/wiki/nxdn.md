---
description: "NXDN sull'ESP32 MMDVM Hotspot CE: storia, radio Kenwood NEXEDGE e Icom IDAS, reflector NXDN, RAN 1, cosa supporta l'hotspot, e passo per passo per l'hotspot e la radio."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-it.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Impostazioni rapide</p>
<div class="ce-quick__item"><span>Frequenza</span><strong>434,000 MHz</strong><small>simplex, predefinita dell'hotspot</small></div>
<div class="ce-quick__item"><span>Accesso radio</span><strong>RAN 1</strong><small>NXDN 4800, 6,25 kHz</small></div>
<div class="ce-quick__item"><span>La tua identità</span><strong>NXDN ID</strong><small>da RadioID</small></div>
<div class="ce-quick__item"><span>Dove parlare</span><strong>TG 65000</strong><small>numero del riflettore = talkgroup</small></div>
</div>

## Cos'è { #what-it-is }

NXDN è un protocollo radio digitale a banda stretta per la radio professionale. Usa FDMA con FSK a 4
livelli in un canale da **6,25 kHz** (4800 bit/s, "NXDN 4800") o da 12,5 kHz, e il codec voce
**AMBE+2**. Kenwood lo vende come **NEXEDGE** e Icom come **IDAS**. Il **RAN** (Radio Access Number)
tiene separate le radio sulla stessa frequenza, come il color code del DMR.

**Storia.** Icom e Kenwood hanno cominciato a sviluppare NXDN insieme nel 2003, lo hanno annunciato nel
2005 e hanno messo in commercio i primi prodotti nel 2006. Tra i radioamatori è un modo di nicchia, usato
con radio professionali. I radioamatori parlano attraverso i **reflector NXDN**, numerati come
talkgroup, scritti da Jonathan Naylor G4KLX come parte di NXDNClients, il cui gateway sceglie il
reflector dal talkgroup che chiama la radio.

## Compatibilità { #compatibility }

**Radio.** Le radio Kenwood NEXEDGE e Icom IDAS, e altre radio NXDN, che si possono programmare con un
canale **NXDN 4800 (6,25 kHz) convenzionale** sulla frequenza dell'hotspot (70 cm). Controlla la gamma
di frequenze del modello e che tu possa avere il suo software di programmazione.

**Reti.** Reflector NXDN dall'elenco host NXDN di Pi-Star. Il numero del reflector **è** il talkgroup:
il TG 65000 è il reflector 65000.

**Cosa fa questo hotspot in NXDN**

| Funzione | Supportata |
|---|---|
| Voce NXDN 4800 (6,25 kHz) verso e dai reflector NXDN | Sì |
| Collegare dalla radio: chiamare un altro talkgroup dell'elenco lo collega | Sì (*Segui il talkgroup della radio*, attivo di default) |
| Scollegare dalla radio | Sì, una chiamata di gruppo al TG 9999 |
| Controllo del RAN | Sì: RAN 1 di default (da 0 a 63) |
| Nominativo di chi chiama sullo schermo | Sì, dal database NXDN di RadioID |
| NXDN 9600 (12,5 kHz), trunking, chiamate dati | No |

!!! warning "Non ancora provato in aria"
    Le chiamate dalla rete alla radio sono state provate; le chiamate da una radio NXDN non sono ancora
    state provate in aria. Se lo provi, raccontaci com'è andata in [Aiuto](../help.md).

## Usarlo sull'hotspot { #using-it-on-the-hotspot }

**Scegli il modo**

* Schermo: premi la manopola → *Modo: ...* → *NXDN*.
* Pagina web: *Modi → Modo NXDN* → *Rendi NXDN il modo attivo*.
* Console: `mode nxdn`.

**Collega un talkgroup**

* Schermo: premi la manopola → *Talkgroup NXDN*: *Preferiti*, *Tutti i talkgroup*, *Digita un
  numero*. *Aggiungi ai preferiti* salva quello collegato; *Scollega* lo lascia.
* Pagina web: *Modo NXDN → Talkgroup*.
* Console: `nxdn link 65000`, `nxdn unlink`, `nxdn find <testo>`, `nxdn fav`.
* Radio: chiama un altro talkgroup dell'elenco per collegarlo; il TG 9999 scollega.

Il talkgroup salvato viene ricollegato a ogni avvio.

**Impostazioni** (*Modo NXDN → Impostazioni NXDN*): RAN (da 0 a 63), tempo di hang, livello TX (0 =
quello globale), collegamento all'avvio, segui la radio. Console: `nxdn ran 1`, `nxdn follow off`.

## Configurare la radio { #setting-up-the-radio }

**Esempio completo** con i valori di default dell'hotspot:

| Campo | Valore |
|---|---|
| Tipo di canale | Convenzionale, digitale NXDN |
| Larghezza di banda / velocità | 6,25 kHz, NXDN 4800 (non 9600) |
| Frequenza RX e TX | 434,000 MHz (simplex, senza shift) |
| RAN | 1 (RX e TX) |
| Chiamata | chiamata di gruppo al talkgroup 65000 (o il reflector che vuoi) |
| Unit ID | il tuo NXDN ID da [RadioID](https://www.radioid.net/) |
| Potenza | il livello più basso |
| Facoltativo | un secondo gruppo 9999 per scollegare dalla radio |

I software di programmazione Kenwood e Icom chiamano questi campi in modo diverso. I nomi cambiano;
cerca *conventional channel*, *NXDN*, *6.25 kHz* o *narrow*, *RAN*, *talk group* e *unit ID*.

Quando trasmetti sul 65000, lo schermo dell'hotspot mostra il tuo nominativo, *TG 65000* e RX. Se non
compare niente, controlla il RAN: il log dice *Ignored a frame with another RAN* quando non
corrisponde.

## Codeplug pronto { #ready-codeplug }

Non esiste un formato di file comune per le radio NXDN: usa la tabella qui sopra. Vedi
[Codeplug pronti](codeplugs.md#other-modes).

## Per approfondire { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): il gruppo industriale dietro NXDN, con gli standard aperti
  NXDN da scaricare.
* [NXDNClients](https://github.com/g4klx/NXDNClients) di G4KLX: NXDNGateway, il riferimento per questo
  modo.
* [RadioID](https://www.radioid.net/): ID NXDN.
* [DVSI](https://www.dvsinc.com/): il codec AMBE+2.
* Su questo sito: [Reti: NXDN](../networks.md#nxdn), [Modi voce](../voice-modes.md).
