---
description: "DMR op de ESP32 MMDVM Hotspot CE: geschiedenis van de modus, geschikte portofoons en netwerken, wat de hotspot ondersteunt, en stap voor stap voor de hotspot en voor AnyTone-, TYT-, Retevis- en OpenGD77-portofoons."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-nl.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-nl.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Snelle instellingen</p>
<div class="ce-quick__item"><span>Frequentie</span><strong>434,000 MHz</strong><small>simplex, standaard van de hotspot</small></div>
<div class="ce-quick__item"><span>Radiotoegang</span><strong>CC 1 · TS2</strong><small>colour code 1, timeslot 2</small></div>
<div class="ce-quick__item"><span>Je identiteit</span><strong>DMR ID</strong><small>van RadioID</small></div>
<div class="ce-quick__item"><span>Praten op</span><strong>TG 91</strong><small>Wereldwijd; Parrot 9990 om te testen</small></div>
</div>

## Wat het is { #what-it-is }

DMR (Digital Mobile Radio) is een open digitale radiostandaard van ETSI, het European
Telecommunications Standards Institute. Het verdeelt een kanaal van 12,5 kHz in **twee timeslots**,
zodat één repeater twee gesprekken tegelijk draagt, en het gebruikt de spraakcodec **AMBE+2** van DVSI.

**Geschiedenis.** ETSI publiceerde de eerste DMR-standaard, TS 102 361, in april 2005, voor
professionele en zakelijke radio. Zendamateurs begonnen het rond 2010 te gebruiken, met het netwerk
DMR-MARC voorop, op repeaters die voor de professionele markt waren gebouwd. Goedkope portofoons volgden,
en in november 2015 begon **BrandMeister**: een wereldwijd netwerk van masters, gemaakt voor
zendamateurs. Hotspots zoals deze gebruiken het MMDVM-protocol en de software van Jonathan Naylor G4KLX,
die deze firmware volgt.

## Compatibiliteit { #compatibility }

**Portofoons.** Bijna elke DMR-portofoon werkt met een simplex-hotspot: hij hoeft alleen op dezelfde
frequentie te zenden en te ontvangen, met een colour code en timeslot 2.

| Familie | Voorbeelden | Opmerkingen |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | CPS van de fabrikant of [qdmr](https://dm3mat.de/software/qdmr) |
| TYT en Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | CPS van de fabrikant of qdmr; de MD-UV380-familie kan ook OpenGD77 draaien |
| Radioddity en Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | CPS van de fabrikant of qdmr |
| Open firmware | OpenGD77 en de versies voor de RD-5R, DM-1801, MD-UV380 en DM-1701 | Vrije firmware met een eigen CPS ([OpenGD77](https://www.opengd77.com/)); qdmr programmeert ze ook |
| Commerciële DMR-portofoons | Motorola, Hytera en andere | Hebben een kanaal nodig met de frequentie van de hotspot, de colour code en TS2; geprogrammeerd met de software van de fabrikant |

**Netwerken.** De hotspot spreekt het Homebrew-protocol (MMDVM), dus hij logt in op BrandMeister, TGIF,
FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX en andere Homebrew-masters, en hij kan een
**XLX-reflector** als DMR-netwerk gebruiken. Servers, poorten en wachtwoorden: [Netwerken](../networks.md).

**Wat deze hotspot in DMR doet**

| Functie | Ondersteund |
|---|---|
| Groepsoproepen naar talkgroups, in beide richtingen | Ja |
| Privé-oproepen (bijvoorbeeld 9990 Parrot, 4000 ontkoppelen) | Ja |
| Talkgroups koppelen vanaf de hotspot (knop, web, console), zonder de portofoon te programmeren | Ja ([Talkgroups](../talkgroups.md)) |
| Privé-oproepmodus (oproepen van je portofoon gaan naar één station) | Ja |
| XLX-reflector als netwerk, modules A tot Z | Ja ([hieronder](#xlx)) |
| Statische talkgroups op BrandMeister en TGIF (API-sleutel) | Ja ([BrandMeister Manager](../talkgroups.md#bm-manager)) |
| Commando's op afstand per privé-oproep vanaf je portofoon | Ja, standaard uit ([Commando's op afstand](../talkgroups.md#remote-commands)) |
| Talker Alias op het scherm | Ja, ontvangen van het netwerk |
| Timeslot | **TS2** op een simplex-hotspot (de pagina *Radio instellen* toont welk slot je gebruikt) |
| DMR-sms, GPS / positie en andere data van de portofoon | **Ja**, in beide richtingen: BrandMeister-sms en gps naar APRS ([hoe](../talkgroups.md#sms-gps)) |
| Late entry (portofoon gehoord na het begin van een oproep) | Op het scherm getoond, niet naar het netwerk gestuurd: een oproep wordt pas verstuurd na een schone spraakheader |

## Gebruik op de hotspot { #using-it-on-the-hotspot }

De eerste installatie (roepnaam, DMR ID, netwerk, wachtwoord, frequentie, colour code) staat in
[Eerste installatie](../setup.md). Daarna:

**Kies de modus**

* Scherm: druk op de knop → *Modus: ...* → *DMR*.
* Webpagina: de keuzelijst *Actieve mode* op het dashboard.
* Console: `mode dmr`.

**Kijk wat de portofoon nodig heeft.** Druk op de knop → *Radio instellen*. De pagina toont de
frequentie, de colour code, de timeslot (2), een talkgroup en je ID: programmeer de portofoon met precies
deze waarden.

**Kies de talkgroup**

* Vanaf de portofoon: druk de PTT in op een talkgroup. Het netwerk koppelt hem (dynamische talkgroup).
* Scherm: druk op de knop → *Talkgroups* → *Favorieten*, *Alle BrandMeister-talkgroups*, *Typ een
  talkgroup* of *Privé-oproep*. Draai en druk om te koppelen.
* Webpagina: *Modi → DMR-mode → Talkgroups*: *Koppelen* naast een favoriet, of typ een nummer.
* Console: `tg 91`; `unlink` laat de dynamische talkgroups los; `fav add 724 Brazil` bewaart een
  favoriet.

Alles loskoppelen: druk op de knop → *TG ontkoppelen (4000)*, de webknop *Talkgroups loskoppelen
(4000)*, of een privé-oproep naar 4000 vanaf de portofoon.

### XLX-reflector in plaats van een master { #xlx }

Webpagina: *DMR-mode → DMR-netwerk → Server → XLX-reflector*, kies het nummer en de module, *Nu linken
(geen herstart)*. Scherm: druk op de knop → *Talkgroups* → *XLX-reflectors*, *Typ een XLX-nummer*,
*Module*, *Ontkoppelen*. Console: `xlx link 950 D`, `xlx module E`, `xlx off`. Praat op de portofoon op
**TG 6**, TS2. Details: [XLX-reflectors](../networks.md#xlx).

## De portofoon instellen { #setting-up-the-radio }

**Uitgewerkt voorbeeld** met de standaardwaarden van de hotspot (vervang de frequentie en de colour
code als je ze hebt veranderd):

| Veld | Waarde |
|---|---|
| Kanaaltype | Digitaal (DMR) |
| RX-frequentie | 434,000 MHz |
| TX-frequentie | 434,000 MHz (simplex, geen offset) |
| Colour code | 1 |
| Timeslot | 2 |
| TX-contact | TG 91, groepsoproep |
| RX group list | TG 9, TG 91, TG 724 (je land), TG 6 als je XLX gebruikt |
| Radio ID | je DMR ID van [RadioID](https://www.radioid.net/), met je roepnaam |
| Vermogen | het laagste niveau |
| Extra contacten | 9990 privé-oproep (Parrot), 4000 privé-oproep (ontkoppelen) |

Als je een ESSID instelt, logt de hotspot in met je DMR ID plus twee cijfers (bijvoorbeeld
`123456701`); de portofoon houdt je gewone ID van 7 cijfers.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

In de AnyTone CPS:

1. *Digital Contact List* (*Talk Groups*): voeg TG 91, 9 en 724 toe als groepsoproep; 9990 en 4000 als
   privé-oproep.
2. *Receive Group List*: een lijst met TG 9, 91 en 724.
3. *Channel*: een nieuw kanaal met *Channel Type* = D-Digital, *Receive Frequency* en *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = de
   lijst hierboven, *Radio ID* = je ID, *Transmit Power* = Low.
4. *Zone*: zet het kanaal in een zone en schrijf de codeplug.

De namen van menu's en velden verschillen een beetje per CPS-versie en model. qdmr kan hetzelfde kanaal
schrijven vanuit onze [kant-en-klare codeplug](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 en Retevis RT3S

In de TYT CPS: voeg de contacten toe onder *Digital Contacts*, een *Digital RX Group List*, en dan een
kanaal met *Channel Mode* = Digital, dezelfde RX- en TX-frequentie, *Color Code* = 1, *Repeater Slot* =
2, *Contact Name* = TG 91 en de group list. De woorden verschillen per CPS-versie; zoek naar *slot*,
*color code* en *group list*. qdmr ondersteunt deze portofoons ook.

### Radioddity GD-77 (of elke portofoon) met OpenGD77

Laad de CSV-bestanden van [Kant-en-klare codeplugs](codeplugs.md#opengd77) in de OpenGD77 CPS, of op de
portofoon zelf: maak een nieuw kanaal op 434,000 MHz, stel *Colour Code* 1, *Timeslot* 2 en het contact
TG 91 in. Met OpenGD77 kun je de talkgroup ook in de menu's van de portofoon zelf wisselen; met deze
hotspot kun je de portofoon ook op één kanaal laten staan en talkgroups met de knop koppelen.

### Testen

1. Kies het kanaal en druk twee seconden de PTT in op TG 91. Het scherm van de hotspot toont je
   roepnaam, *TG 91* en RX; het netwerk koppelt TG 91.
2. Kies *HS Parrot 9990* en zeg een paar woorden: BrandMeister speelt ze terug.
3. Geen antwoord? Controleer eerst de colour code en de timeslot, en dan *Kalibreren* in het menu van de
   knop ([Schermen](../screens.md#calibrate)) als het scherm een hoge bitfoutratio toont.

## Kant-en-klare codeplugs { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr, voor AnyTone-, TYT-,
  Retevis-, Radioddity-, Baofeng DMR- en OpenGD77-portofoons.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): CSV-import voor
  de OpenGD77 CPS.

Wat erin zit en hoe je ze laadt: [Kant-en-klare codeplugs](codeplugs.md#dmr). Het zijn voorbeelden:
controleer ze voordat je ze naar je portofoon schrijft.

## Verder lezen { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): de standaard voor
  de DMR-luchtinterface (gratis te downloaden).
* [BrandMeister](https://brandmeister.network/) en de [BrandMeister-wiki](https://wiki.brandmeister.network/)
  (de wiki kan een botcontrole tonen voordat hij opent).
* [TGIF](https://tgif.network/) en [FreeDMR](https://www.freedmr.uk/): andere DMR-netwerken.
* [RadioID](https://www.radioid.net/): vraag je DMR ID aan.
* [qdmr](https://dm3mat.de/software/qdmr) en de [handleiding](https://static.dm3mat.de/qdmr/manual/).
* [OpenGD77](https://www.opengd77.com/): open firmware voor veel DMR-portofoons.
* [DVSI](https://www.dvsinc.com/): het bedrijf achter de codec AMBE+2.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) en [DMRGateway](https://github.com/g4klx/DMRGateway)
  van G4KLX, en [xlxd](https://github.com/LX3JL/xlxd), de XLX-reflector.
* [Pi-Star](https://www.pistar.uk/) en de [WPSD-handleiding](https://manual.wpsd.radio/): de
  hotspotsoftware voor de Raspberry Pi waar veel handleidingen naar verwijzen.
* Op deze site: [Talkgroups](../talkgroups.md), [Netwerken](../networks.md),
  [Spraakmodi](../voice-modes.md).
