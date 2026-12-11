---
description: "Voorbeeldcodeplugs en instellingen om een DMR-, C4FM-, D-Star-, P25-, NXDN- of M17-portofoon te gebruiken met de ESP32 MMDVM Hotspot CE: qdmr YAML, CSV voor de OpenGD77 CPS en tabellen met instellingen."
---

# Kant-en-klare codeplugs

!!! warning "Voorbeelden: controleer ze voordat je ze naar je portofoon schrijft"
    Deze bestanden zijn een startpunt, geen afgewerkte codeplugs. Open ze in de programmeersoftware,
    controleer elke waarde (frequentie, colour code, je ID) en schrijf ze pas daarna naar de portofoon.
    Bewaar een back-up van de codeplug die nu in je portofoon staat.

Elk bestand gebruikt de **fabrieksinstellingen** van de hotspot: **434,000 MHz** simplex, **colour code
1**, **timeslot 2**. Heb je de frequentie of de colour code bij de installatie van de hotspot veranderd,
verander ze dan ook in het bestand (knopmenu → *Radio instellen* toont de waarden die de portofoon nodig
heeft). Vervang de plaatshouders **1234567** (DMR ID) en **N0CALL** (roepnaam) door die van jou.

## DMR { #dmr }

Alle DMR-bestanden bevatten dezelfde kanalen, allemaal op de frequentie van de hotspot, TS2, colour code
1:

| Kanaal | Zendcontact | Waarvoor |
|---|---|---|
| HS TG91 World | TG 91, groepsoproep | BrandMeister wereldwijd |
| HS TG724 Brazil | TG 724, groepsoproep | BrandMeister Brazilië (vervang het door de TG van je land) |
| HS TG9 Local | TG 9, groepsoproep | Lokaal: blijft op de hotspot |
| HS XLX TG6 | TG 6, groepsoproep | Een [XLX-reflector](dmr.md#xlx) als DMR-netwerk |
| HS Parrot 9990 | 9990, privé-oproep | BrandMeister Parrot: speelt terug wat je zegt |
| HS Unlink 4000 | 4000, privé-oproep | Laat de dynamische talkgroups los |

De receive group list *Hotspot RX* bevat TG 9, 91, 724 en 6, dus je hoort ze allemaal op elk kanaal.
Alle kanalen gebruiken het laagste vermogen: de portofoon staat naast de hotspot.

Je hebt geen kanaal per talkgroup nodig: de hotspot kan elke talkgroup voor je koppelen vanuit het
knopmenu (zie [Talkgroups](../talkgroups.md)), en je praat op dat ene kanaal.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 en meer) { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) is een gratis programmeerprogramma voor Linux, Windows en macOS
dat één codeplugformaat naar veel portofoons schrijft: AnyTone AT-D878UV, AT-D868UVE, AT-D578UV,
AT-D168UV, TYT MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity GD-77, GD-73,
Baofeng RD-5R en DM-32UV, BTECH DMR-6x2 en portofoons met de firmware OpenGD77 of OpenUV380 (de volledige
lijst staat in de README van qdmr).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Open qdmr, *File → Open*, kies het bestand.
2. Verander in *Radio IDs* `1234567` / `N0CALL` in je DMR ID en roepnaam.
3. Controleer de frequentie en de colour code van de zes kanalen.
4. *Device → Write codeplug*: qdmr herkent de portofoon en voegt de instellingen toe die eigen zijn aan
   de portofoon en niet in het bestand staan.

Het bestand is gecontroleerd tegen de handleiding van qdmr (codeplugformaat, versie 0.14.0 van het
formaat) en de voorbeeldbestanden. Portofoons met grenzen (lengte van kanaalnamen, aantal zones) worden
door qdmr afgehandeld bij het schrijven.

### OpenGD77 CPS (CSV) { #opengd77 }

De OpenGD77 CPS importeert en exporteert een codeplug als vier CSV-bestanden. Deze bestanden volgen de
kolommen die de CPS leest (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`):

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(de vier bestanden in één zip), of los:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Lees de codeplug uit de portofoon in de OpenGD77 CPS en sla hem op (je back-up).
2. Pak de vier bestanden uit in één lege map.
3. Gebruik het CSV-menu van de CPS. **Import** vervangt alle kanalen, contacten, TG-lijsten en zones
   door die in de map; **Append** voegt ze toe aan wat je hebt. De woorden in het menu verschillen per
   CPS-versie: zoek naar *CSV*.
4. Je DMR ID en roepnaam staan in de algemene instellingen van de CPS, niet in de CSV-bestanden.
5. Schrijf de codeplug naar de portofoon.

### AnyTone CPS en TYT CPS

De CSV-indelingen van de programmeersoftware van AnyTone en TYT verschillen per CPS-versie en per model,
en we konden geen indeling bevestigen die overal importeert, dus hier staat geen CSV voor ze. Gebruik
qdmr (het schrijft AnyTone- en TYT-portofoons direct), of typ de zes kanalen met de hand over uit de
tabel hierboven: dat kost een paar minuten. De stappen per portofoon staan op de
[DMR-pagina](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN en M17 { #other-modes }

Deze portofoons worden meestal op de portofoon zelf ingesteld, of hun programmeersoftware heeft geen
importformaat dat we konden controleren. Programmeer één kanaal met deze waarden:

| Modus | Frequentie | Modus op de portofoon | Toegangscode | Andere velden |
|---|---|---|---|---|
| C4FM | 434,000 MHz simplex | DN (digital narrow) | DG-ID 00 (TX en RX) | geen; Wires-X niet gebruikt. Zie [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434,000 MHz simplex (duplex uit) | DV, DR-modus | geen | MY = je roepnaam, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. Zie [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434,000 MHz simplex | P25 conventioneel (fase 1) | NAC 293 | Talkgroup = het nummer van de P25-reflector, unit ID = je DMR ID. Zie [P25](p25.md#setting-up-the-radio) |
| NXDN | 434,000 MHz simplex | NXDN 4800 (6,25 kHz) conventioneel | RAN 1 | Groepsoproep naar het nummer van de NXDN-reflector, je NXDN ID. Zie [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434,000 MHz simplex | M17 | CAN 0 | Bron = je roepnaam, bestemming `ALL`. Zie [M17](m17.md#setting-up-the-radio) |

`CALL` staat voor de roepnaam van de hotspot, aangevuld met spaties zodat de moduleletter het 8e teken is.

## Een fout gevonden?

Importeerde een bestand niet in je software, of had een portofoon iets anders nodig, laat het ons dan
weten via [Hulp](../help.md), met het model van de portofoon en de versie van de software. Correcties
zijn welkom.
