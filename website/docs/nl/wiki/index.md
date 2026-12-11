---
description: "Welke digitale spraakmodus bij welke portofoon hoort, en wat de ESP32 MMDVM Hotspot CE in elke modus doet: DMR, C4FM (YSF en FCS), D-Star, P25, NXDN, M17 en C4FM > DMR."
---

# Welke modus, welke portofoon

Deze wiki heeft één pagina per spraakmodus van de hotspot. Elke pagina vertelt in een paar regels de
geschiedenis van de modus, noemt de portofoons en netwerken die hem spreken, zegt precies wat de hotspot
in die modus wel en niet doet, en loopt stap voor stap door de hotspot en de portofoon. De korte versie
van elke modus staat in [Spraakmodi](../voice-modes.md); de details van de servers staan in
[Netwerken](../networks.md).

## Begin bij je portofoon

De modus hangt af van de portofoon die je hebt. Zoek hem op in de eerste kolom:

| Je portofoon | Modus op de hotspot | Pagina |
|---|---|---|
| Een DMR-portofoon: AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| Een Yaesu System Fusion-portofoon (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (reflectors en FCS-rooms) | [C4FM / YSF](c4fm.md) |
| Dezelfde Yaesu-portofoon, maar je wilt DMR-talkgroups | C4FM > DMR | [Crossmodes](cross-modes.md) |
| Een Icom D-STAR-portofoon (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| Een P25-portofoon (vaak een gebruikte portofoon van de hulpdiensten) | P25 | [P25](p25.md) |
| Een NXDN-portofoon (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| Een M17-portofoon (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Sommige portofoons spreken meer dan één modus. Kies de modus die je het meest gebruikt: de hotspot draait
**één modus tegelijk** en scant niet tussen modi. Wisselen duurt ongeveer een seconde en vraagt geen
herstart.

## De modi naast elkaar

| Modus | Spraakcodec | Kanaal | Toegangscode van de portofoon | Je identiteit op het netwerk | Waar je praat |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12,5 kHz, 2 timeslots | Colour code (standaard op de hotspot 1), timeslot 2 | DMR ID | Talkgroups (BrandMeister, TGIF, FreeDMR...) of een XLX-module |
| C4FM | AMBE+2 (DN) of IMBE (VW) | 12,5 kHz | DG-ID 00 | Roepnaam | YSF-reflectors, FCS-rooms |
| D-STAR | AMBE | ongeveer 6 kHz (GMSK) | geen (velden RPT1 / RPT2) | Roepnaam | XLX-, DCS- en XRF-reflectors |
| P25 fase 1 | IMBE | 12,5 kHz | NAC (standaard op de hotspot 293) | DMR ID | P25-reflectors (nummer = talkgroup) |
| NXDN | AMBE+2 | 6,25 kHz (NXDN 4800) | RAN (standaard op de hotspot 1) | NXDN ID | NXDN-reflectors (nummer = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Roepnaam | M17-reflectors, modules A tot Z |

De codec is om één reden belangrijk: twee modi kunnen alleen zonder vocoderchip worden verbonden als ze
dezelfde codec gebruiken. Daarom kan een C4FM-portofoon in **DN** via de hotspot op DMR praten, en kan
VW dat niet. Zie [Crossmodes](cross-modes.md).

## Wat alle modi op deze hotspot gemeen hebben

* **Simplex, één frequentie.** De portofoon ontvangt en zendt op de frequentie van de hotspot. De
  fabrieksinstelling is **434,000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` in `include/config.h`); verander
  hem bij de eerste installatie in een hotspotfrequentie die in je land is toegestaan en uit de buurt van
  repeateringangen en satellieten ligt. Alle modi gebruiken dezelfde frequentie.
* **Eén plek om de modus te kiezen.** Druk op de knop → *Modus: ...*, de keuzelijst *Actieve mode* van
  het webdashboard, of `mode <name>` op de [seriële console](../console.md).
* **De keuze blijft bewaard** na een herstart, net als de reflector of talkgroup van elke modus.
* **Laag vermogen is genoeg.** De portofoon staat naast de hotspot: gebruik het laagste vermogen.

## Kant-en-klare bestanden voor de portofoon

[Kant-en-klare codeplugs](codeplugs.md) heeft bestanden die je in programmeersoftware kunt laden (qdmr
voor veel DMR-portofoons, de OpenGD77 CPS), en tabellen met instellingen voor de modi waarvan de
portofoons geen bestand importeren.
