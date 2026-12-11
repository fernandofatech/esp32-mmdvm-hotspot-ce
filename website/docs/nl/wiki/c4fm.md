---
description: "Yaesu System Fusion (C4FM) op de ESP32 MMDVM Hotspot CE: geschiedenis, geschikte Yaesu-portofoons, YSF-reflectors en FCS-rooms, wat niet wordt ondersteund (Wires-X), en stap voor stap voor de hotspot en voor de FT5D, de FT-70D en de FTM-portofoons."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-nl.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-nl.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Snelle instellingen</p>
<div class="ce-quick__item"><span>Frequentie</span><strong>434,000 MHz</strong><small>simplex, standaard van de hotspot</small></div>
<div class="ce-quick__item"><span>Radiotoegang</span><strong>DG-ID 00</strong><small>modus DN (VW werkt ook op YSF)</small></div>
<div class="ce-quick__item"><span>Je identiteit</span><strong>Roepnaam</strong><small>ingesteld in de portofoon</small></div>
<div class="ce-quick__item"><span>Praten op</span><strong>YSF · FCS</strong><small>reflectors en rooms</small></div>
</div>

## Wat het is { #what-it-is }

System Fusion is de digitale modus van Yaesu. Het gebruikt **C4FM**-modulatie in een kanaal van
12,5 kHz en heeft meerdere zendmodi: **V/D** (op de portofoon **DN**: spraak met de codec AMBE+2 in de
helft van het kanaal, data in de andere helft), **Voice FR** (op de portofoon **VW**: het hele kanaal voor
spraak, codec IMBE), **Data FR** (snelle data) en gewoon analoog FM. Op een hotspot is "YSF" de naam van
het netwerkprotocol en van de reflectors.

**Geschiedenis.** Yaesu lanceerde System Fusion in september 2013 met de portofoon FT1D, de mobilofoon
FTM-400D en de repeater DR-1. De eigen internetkoppeling van Yaesu is **WIRES-X**, die via de
node-apparatuur van Yaesu loopt. Hotspots gebruiken een andere weg: **YSF-reflectors**, in 2016 als
eerste geschreven door Jonathan Naylor G4KLX als deel van de MMDVM-software, en **FCS**-rooms, een tweede
netwerk van reflectors (servers op `xreflector.net`). De FAQ van Yaesu zelf meldt dat hotspots
verbinden met YSF- of FCS-reflectors, die geen deel zijn van het WIRES-X-netwerk.

## Compatibiliteit { #compatibility }

**Portofoons.** Elke Yaesu System Fusion-portofoon:

| Familie | Voorbeelden | Opmerkingen |
|---|---|---|
| Portofoons | FT5D, FT-70D; eerder FT1D, FT3D | DN en VW werken allebei op YSF-reflectors; alleen DN op C4FM > DMR |
| Mobilofoons | FTM-310D-serie, FTM-510D; eerder FTM-400D, FTM-300D | Hetzelfde |
| Repeaters | DR-1, DR-2X, DR-3X | Niet gebruikt met een hotspot |

**Netwerken.** YSF-reflectors (de YSF-hostlijst van Pi-Star, op nummer, naam of land) en FCS-rooms
(`FCSsss-rr`). Een C4FM-portofoon kan ook op een **DMR-talkgroup** praten via de
[crossmode C4FM > DMR](cross-modes.md).

**Wat deze hotspot in C4FM doet**

| Functie | Ondersteund |
|---|---|
| Spraak van en naar YSF-reflectors en FCS-rooms | Ja, DN en VW gaan ongewijzigd door |
| Roepnaam en naam van de beller op het scherm | Ja (naam van RadioID op basis van de roepnaam) |
| De reflector of room kiezen op het scherm, de webpagina of de console | Ja |
| **Wires-X**-commando's vanaf de portofoon (de Wires-X-toets, rooms zoeken, van room wisselen vanaf de portofoon) | **Nee**: kies de reflector op de hotspot |
| DG-ID-routering (DGIdGateway: verschillende DG-ID's naar verschillende reflectors) | Nee: één reflector tegelijk |
| C4FM-portofoon op een DMR-talkgroup | Ja, [C4FM > DMR](cross-modes.md), alleen DN |

!!! warning "Nog niet getest in de lucht"
    De netwerkkant is getest (reflectorlijst, koppelen, oproepen van de reflector naar de portofoon),
    maar oproepen vanaf een C4FM-portofoon zijn nog niet in de lucht getest. Koppelen met FCS is getest
    op echte rooms; de audio moet nog worden bevestigd. Probeer je het, laat dan weten hoe het ging via
    [Hulp](../help.md).

## Gebruik op de hotspot { #using-it-on-the-hotspot }

De C4FM-identiteit is je **roepnaam**.

**Kies de modus**

* Scherm: druk op de knop → *Modus: ...* → *YSF*.
* Webpagina: *Modi → YSF-mode* → *YSF actieve mode maken*, of de keuzelijst *Actieve mode*.
* Console: `mode ysf`.

**Koppel een YSF-reflector**

* Scherm: druk op de knop → *YSF-reflectors*: *Favorieten*, *Per land*, *Alle reflectors (op naam)*,
  *Typ een reflectornummer*. *Aan favorieten toevoegen* bewaart de gekoppelde; *Ontkoppelen* laat hem
  los.
* Webpagina: *YSF-mode → Reflector*: zoek op naam, beschrijving of nummer, filter op land, druk op
  *Koppelen*. Een reflector die niet in de lijst staat, kun je als host en poort typen.
* Console: `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

**Of een FCS-room**

* Scherm: druk op de knop → *YSF-reflectors* → *FCS-rooms*: favoriete rooms, typ een roomnummer
  (`00450` is FCS004-50), of eerst een server en dan een room.
* Webpagina: *YSF-mode → FCS-rooms*.
* Console: `ysf fcs 00450` (ook `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <text>`.

Een room koppelen ontkoppelt de YSF-reflector, en andersom. De opgeslagen wordt bij elke start opnieuw
gekoppeld. Details: [Netwerken: YSF](../networks.md#ysf-system-fusion) en
[FCS-rooms](../networks.md#fcs-rooms).

**Instellingen** (*YSF-mode → YSF-instellingen*): achtervoegsel van de roepnaam (laat het leeg tenzij de
reflector erom vraagt), hang time, TX-niveau (0 = het globale), lage deviatie, *De opgeslagen reflector
linken bij start*.

## De portofoon instellen { #setting-up-the-radio }

**Uitgewerkt voorbeeld** met de standaardwaarden van de hotspot:

| Instelling | Waarde |
|---|---|
| Frequentie | 434,000 MHz |
| Shift | geen (simplex) |
| Modus | **DN** (VW werkt ook op YSF-reflectors; DN is nodig voor C4FM > DMR) |
| DG-ID | **00** voor TX en RX (of DG-ID uit) |
| Vermogen | het laagste niveau |
| Roepnaam | je roepnaam, ingesteld in de portofoon |

### Yaesu FT5D, FT3D, FT-70D (portofoons)

1. Stem de VFO (of een geheugen) af op **434,000 MHz**, simplex: controleer dat de portofoon op deze
   frequentie geen repeatershift toevoegt.
2. Druk op de toets **D/X** (MODE op sommige modellen) tot het display **DN** toont.
3. Zet de **DG-ID** op 00 voor zenden en ontvangen. De naam van het menu verschilt per model; zoek naar
   *DG-ID*.
4. Zet het vermogen op het laagste niveau en sla de frequentie op in een geheugen.
5. Druk de PTT in: het scherm van de hotspot toont je roepnaam en de reflector.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (mobilofoons)

Dezelfde stappen op de band die je gebruikt: frequentie 434,000 MHz zonder shift, **D/X** op **DN**,
DG-ID 00, laag vermogen.

### Over Wires-X

De toets **Wires-X** van de portofoon praat met de WIRES-X-nodes van Yaesu. De hotspot antwoordt daar
niet op, dus de roomlijst en het zoeken naar rooms op de portofoon doen hier niets. Wissel van reflector
of room op de hotspot: knop, webpagina of console.

## Kant-en-klare codeplug { #ready-codeplug }

Yaesu-portofoons worden op de portofoon zelf ingesteld; de tabel hierboven is alles wat de portofoon
nodig heeft. Zie [Kant-en-klare codeplugs](codeplugs.md#other-modes).

## Verder lezen { #go-deeper }

* [Yaesu](https://www.yaesu.com/): System Fusion-portofoons en handleidingen.
* [Pagina van de Yaesu FT-70DR](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  waarvan de FAQ DG-ID uitlegt en het verschil tussen WIRES-X en YSF- / FCS-reflectors.
* [YSFClients](https://github.com/g4klx/YSFClients) van G4KLX: YSFGateway, de referentie voor deze
  modus.
* [xreflector.net](http://xreflector.net/): FCS-servers (gewoon http).
* [Pi-Star](https://www.pistar.uk/): de bron van de YSF- en FCS-lijsten die de hotspot gebruikt.
* Op deze site: [Netwerken: YSF](../networks.md#ysf-system-fusion), [Crossmodes](cross-modes.md),
  [Spraakmodi](../voice-modes.md).
