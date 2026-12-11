---
description: "D-STAR op de ESP32 MMDVM Hotspot CE: geschiedenis, geschikte portofoons van Icom en Kenwood, XLX-, DCS- en XRF-reflectors, UR-commando's, en stap voor stap voor de hotspot en voor Icom-portofoons in DR-modus."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-nl.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-nl.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Snelle instellingen</p>
<div class="ce-quick__item"><span>Frequentie</span><strong>434,000 MHz</strong><small>simplex, standaard van de hotspot</small></div>
<div class="ce-quick__item"><span>Radiotoegang</span><strong>RPT1 · RPT2</strong><small>je roepnaam + B, je roepnaam + G</small></div>
<div class="ce-quick__item"><span>Je identiteit</span><strong>Roepnaam</strong><small>die uit Hotspot Config</small></div>
<div class="ce-quick__item"><span>Praten op</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ om te praten</small></div>
</div>

## Wat het is { #what-it-is }

D-STAR (Digital Smart Technologies for Amateur Radio) is een standaard voor digitale spraak en data,
gemaakt voor zendamateurs. Spraak is digitaal (DV-modus, GMSK op 4800 bit/s) met de codec **AMBE** van
DVSI.

**Geschiedenis.** De Japan Amateur Radio League (JARL) begon het onderzoek in 1998, met geld van het
Japanse ministerie van Posterijen en Telecommunicatie, en publiceerde de standaard in 2001. Het is een
open protocol: iedereen mag er portofoons voor bouwen. Icom leverde de eerste D-STAR-portofoon, de
IC-2200H, in 2004 en maakt er nog steeds de meeste. Repeaters werden met elkaar verbonden via reflectors
(REF, met het DPlus-protocol), later aangevuld met DCS, XRF (DExtra) en **XLX**, de reflector van LX3JL
en LX1IQ die ook DMR, YSF en andere modi draagt. Kenwood maakt ook D-STAR-portofoons: de TH-D74 en de
TH-D75.

## Compatibiliteit { #compatibility }

**Portofoons.**

| Familie | Voorbeelden | Opmerkingen |
|---|---|---|
| Icom-portofoons | ID-52A / ID-52A PLUS, ID-50A | DR-modus met de repeaterlijst, of de roepnaamvelden met de hand |
| Icom-mobilofoons en -basisstations | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | Dezelfde DR-modus als de portofoons |
| Kenwood | TH-D75 (en de oudere TH-D74) | D-STAR-portofoons met DR-modus; de menu's verschillen van die van Icom |
| Andere | oudere Icom-modellen | Alles wat D-STAR DV-spraak op 70 cm zendt, werkt |

**Netwerken.**

| Type reflector | Protocol | Op deze hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Ja, bijvoorbeeld `XLX123 B` |
| DCS | DCS (UDP 30051) | Ja, bijvoorbeeld `DCS001 C` |
| XRF | DExtra (UDP 30001) | Ja, bijvoorbeeld `XRF012 A` |
| REF | DPlus | **Nee**: REF accepteert alleen gateways die op het D-STAR-netwerk geregistreerd zijn. Veel REF-reflectors zijn ook bereikbaar via een XLX- of DCS-reflector |

**Wat deze hotspot in D-STAR doet**

| Functie | Ondersteund |
|---|---|
| Spraak van en naar XLX-, DCS- en XRF-reflectors, modules A tot Z | Ja |
| Koppelen en ontkoppelen vanaf de portofoon met UR-commando's | Ja (hieronder) |
| Echotest en "welke reflector?" vanaf de portofoon | Ja (`       E`, `       I`) |
| Kort antwoord op de portofoon na een commando | Ja (kan uit) |
| Tekst uit de slow data van de portofoon op het scherm | Ja |
| REF-reflectors (DPlus) | Nee |
| Roepnaamroutering via ircDDB (UR = een roepnaam) | Nee |
| GPS / DPRS en fast data | Nee |

!!! warning "Nog niet getest in de lucht"
    De netwerkkant is getest (DCS- en XRF-koppelingen, oproepen vanaf de reflector). Oproepen vanaf een
    D-STAR-portofoon, de UR-commando's en de echotest zijn nog niet in de lucht getest. Probeer je ze,
    laat dan weten hoe het ging via [Hulp](../help.md).

## Gebruik op de hotspot { #using-it-on-the-hotspot }

De D-STAR-identiteit is je **roepnaam** (geen ID-nummer). Het is de roepnaam in *Hotspotconfiguratie*.

**Kies de modus**

* Scherm: druk op de knop → *Modus: ...* → *D-STAR*.
* Webpagina: *Modi → D-Star-mode* → *D-Star actieve mode maken*, of de keuzelijst *Actieve mode*.
* Console: `mode dstar`.

**Koppel een reflector**

* Scherm: druk op de knop → *D-Star-reflectors*: *Favorieten*, *XLX / DCS*, *XRF* of *Typ een
  XLX-nummer*, draai dan naar de moduleletter en druk. *Aan favorieten toevoegen* bewaart hem;
  *Ontkoppelen* laat hem los.
* Webpagina: *D-Star-mode → Reflector*: kies bovenaan de module, zoek, druk op *Koppelen*.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

De reflectorlijsten (DCS en XRF, van Pi-Star) worden de eerste keer gedownload en een week bewaard. De
opgeslagen reflector wordt bij elke start opnieuw gekoppeld.

**Instellingen** (*D-Star-mode → D-Star-instellingen*): de module van de hotspot (standaard B), het
achtervoegsel van de antwoorden (standaard `INFO`), antwoorden aan of uit, TX-niveau (0 = het globale),
*De opgeslagen reflector linken bij start*. Console: `dstar module C`.

## De portofoon instellen { #setting-up-the-radio }

**Uitgewerkt voorbeeld.** Roepnaam `PA1ABC` (hier komt de jouwe), module B van de hotspot (de
standaard), frequentie van de hotspot 434,000 MHz:

| Veld | Waarde |
|---|---|
| Frequentie | 434,000 MHz |
| Duplex | Uit (simplex) |
| Modus | DV |
| MY | `PA1ABC` (je roepnaam) |
| RPT1 | `PA1ABC B` (de roepnaam van de hotspot, de moduleletter op de 8e plaats) |
| RPT2 | `PA1ABC G` (`G` op de 8e plaats: de gateway) |
| UR | `CQCQCQ` om op de gekoppelde reflector te praten |
| Vermogen | het laagste niveau |

De roepnaam wordt met spaties aangevuld tot 7 tekens, zodat de moduleletter op de 8e plaats komt
(`PA1ABC B` heeft één spatie, `PU2ABC B` ook, `K1AB   B` drie). De hotspot accepteert elke RPT1 en
RPT2, maar met deze waarden gedraagt de portofoon zich zoals bij een Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (DR-modus)

Icom-portofoons gebruiken de **DR-modus** met een **repeaterlijst**: DR werkt alleen voor items in die
lijst.

1. Zet de hotspot in de repeaterlijst. Op de ID-52 staat de lijst onder *MENU → MEMORY → Repeater
   List*; in de CS-software van Icom is het de pagina *Repeater List*. De naam van het menu verschilt;
   zoek naar *Repeater List*.
2. Vul het item in: een naam (bijvoorbeeld *Hotspot*), de **call sign** `PA1ABC B` (je roepnaam,
   module op de 8e plaats), de **gateway call sign** `PA1ABC G`, de frequentie **434,000 MHz**, duplex
   **OFF**. Sommige portofoons vragen eerst het type: kies het type DV-repeater, zodat het
   gatewayveld verschijnt.
3. Druk op **DR**. Zet **FROM** (de toegangsrepeater) op *Hotspot*.
4. Zet **TO** op het lokale CQ-item / *Use Reflector* (UR = `CQCQCQ`) om te praten op de reflector die
   de hotspot heeft gekoppeld.
5. Druk de PTT in. Het scherm van de hotspot toont je roepnaam, de reflector en RX.

Op de Kenwood TH-D74 / TH-D75 is het idee hetzelfde (repeaterlijst, FROM, TO); de namen zijn die van
Kenwood.

### Zonder DR-modus

Bij de meeste D-STAR-portofoons kun je voor een DV-kanaal ook de vier roepnaamvelden (MY, UR, RPT1,
RPT2) intypen. Gebruik de tabel hierboven. De naam van het menu verschilt; zoek naar *Call Sign*.

### Commando's vanaf de portofoon (veld UR)

Zet het commando in UR, druk een seconde de PTT in en laat los. De hotspot voert het uit, stuurt het
nooit naar de reflector, en antwoordt met een korte uitzending waarvan de tekst het resultaat toont:

| UR | Doet |
|---|---|
| `XLX123BL` | koppelt XLX123 module B (reflector, module, `L`); ook `DCS001CL`, `XRF012AL` |
| `       U` | ontkoppelen (7 spaties, dan `U`) |
| `       I` | vertelt welke reflector gekoppeld is |
| `       E` | echotest: wat je zegt wordt teruggespeeld als je loslaat |

Zet UR terug op `CQCQCQ` om te praten. Op Icom-portofoons kan de TO-lijst deze als
*Reflector*-commando's bevatten (*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater
Information*); de naam van het menu verschilt.

## Kant-en-klare codeplug { #ready-codeplug }

Icom-portofoons importeren repeaterlijsten als CSV, maar de kolommen verschillen per model en we konden
geen indeling bevestigen, dus hier staat nog geen bestand. Voeg het ene hotspotitem met de hand toe met
de tabel hierboven (zie ook [Kant-en-klare codeplugs](codeplugs.md#other-modes)).

## Verder lezen { #go-deeper }

* [JARL D-STAR-standaard](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (pdf, Engels).
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): portofoons en hoe D-STAR werkt.
* [xlxd](https://github.com/LX3JL/xlxd): de XLX-reflector.
* [DStarGateway](https://github.com/g4klx/DStarGateway) en [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  van G4KLX, de referentie die deze firmware volgt.
* [Pi-Star](https://www.pistar.uk/): de bron van de DCS- en XRF-reflectorlijsten die de hotspot
  gebruikt.
* Op deze site: [Netwerken: D-Star](../networks.md#d-star), [Spraakmodi](../voice-modes.md).
