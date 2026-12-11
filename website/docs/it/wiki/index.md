---
description: "Quale modo voce digitale va con quale radio, e cosa fa l'ESP32 MMDVM Hotspot CE in ciascuno: DMR, C4FM (YSF e FCS), D-Star, P25, NXDN, M17 e C4FM > DMR."
---

# Quale modo, quale radio

Questo wiki ha una pagina per ogni modo voce dell'hotspot. Ogni pagina racconta la storia del modo in
poche righe, elenca le radio e le reti che lo parlano, dice esattamente cosa fa e cosa non fa l'hotspot
in quel modo e ti guida passo per passo sull'hotspot e sulla radio. La versione breve di ogni modo è in
[Modi voce](../voice-modes.md); i dettagli dei server sono in [Reti](../networks.md).

## Parti dalla tua radio

Il modo lo decide la radio che hai. Cercala nella prima colonna:

| La tua radio | Modo sull'hotspot | Pagina |
|---|---|---|
| Una radio DMR: AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| Una radio Yaesu System Fusion (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (reflector e stanze FCS) | [C4FM / YSF](c4fm.md) |
| La stessa radio Yaesu, ma vuoi i talkgroup DMR | C4FM > DMR | [Modi incrociati](cross-modes.md) |
| Una radio Icom D-STAR (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| Una radio P25 (spesso una radio usata dei servizi di emergenza) | P25 | [P25](p25.md) |
| Una radio NXDN (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| Una radio M17 (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Alcune radio parlano più di un modo. Scegli il modo che userai di più: l'hotspot lavora in **un modo
alla volta** e non scorre da un modo all'altro. Il cambio richiede circa un secondo e nessun riavvio.

## I modi a confronto

| Modo | Codec voce | Canale | Codice di accesso radio | La tua identità sulla rete | Dove parli |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12,5 kHz, 2 time slot | Color code (1 di default sull'hotspot), time slot 2 | DMR ID | Talkgroup (BrandMeister, TGIF, FreeDMR...) o un modulo XLX |
| C4FM | AMBE+2 (DN) o IMBE (VW) | 12,5 kHz | DG-ID 00 | Nominativo | Reflector YSF, stanze FCS |
| D-STAR | AMBE | circa 6 kHz (GMSK) | nessuno (campi RPT1 / RPT2) | Nominativo | Reflector XLX, DCS, XRF |
| P25 fase 1 | IMBE | 12,5 kHz | NAC (293 di default sull'hotspot) | DMR ID | Reflector P25 (numero = talkgroup) |
| NXDN | AMBE+2 | 6,25 kHz (NXDN 4800) | RAN (1 di default sull'hotspot) | NXDN ID | Reflector NXDN (numero = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Nominativo | Reflector M17, moduli da A a Z |

Il codec conta per un motivo: due modi si possono unire senza un chip vocoder solo quando usano lo
stesso codec. Per questo una radio C4FM in **DN** può parlare in DMR attraverso l'hotspot, e in VW no.
Vedi [Modi incrociati](cross-modes.md).

## Cosa hanno in comune tutti i modi su questo hotspot

* **Simplex, una frequenza.** La radio riceve e trasmette sulla frequenza dell'hotspot. Quella di
  fabbrica è **434,000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` in `include/config.h`); cambiala nella
  prima configurazione con una frequenza per hotspot consentita nel tuo paese e lontana dagli ingressi
  dei ponti e dai satelliti. Tutti i modi usano la stessa frequenza.
* **Un solo posto per scegliere il modo.** Premi la manopola → *Modo: ...*, il selettore *Modo attivo*
  della dashboard web, oppure `mode <nome>` sulla [console seriale](../console.md).
* **La scelta resta** dopo un riavvio, e così il reflector o il talkgroup di ogni modo.
* **Basta poca potenza.** La radio sta accanto all'hotspot: usa il livello di potenza più basso.

## File pronti per la radio

[Codeplug pronti](codeplugs.md) ha file da caricare nel software di programmazione (qdmr per molte radio
DMR, il CPS di OpenGD77) e tabelle di impostazioni per i modi le cui radio non importano un file.
