# Spraakmodi

De hotspot spreekt **DMR, C4FM (YSF en FCS), D-Star, M17, P25 en NXDN**, en kan een C4FM-portofoon op een
DMR-talkgroup zetten. Er is steeds één modus actief; wisselen duurt een seconde en vraagt geen herstart.
Deze pagina is de korte versie per modus: wat je in de portofoon programmeert en hoe je kiest waar je
praat. De details staan in [Netwerken](networks.md).

!!! info "Modi-wiki"
    Voor de geschiedenis van elke modus, de portofoons die hem spreken, een uitgewerkt voorbeeld voor
    de portofoon en kant-en-klare codeplugs, zie de [Modi-wiki](wiki/index.md).

| Je portofoon | Modus op de hotspot | Waar je praat | Je hebt nodig |
|---|---|---|---|
| DMR | DMR | talkgroups van BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX | DMR ID |
| DMR | DMR met een XLX-reflector | een XLX-module (A tot Z) | DMR ID |
| Yaesu C4FM | YSF | YSF-reflectors of FCS-rooms | roepnaam |
| Yaesu C4FM (DN) | C4FM > DMR | één DMR-talkgroup | DMR ID |
| D-Star | D-STAR | XLX-, DCS- en XRF-reflectors | roepnaam |
| M17 | M17 | M17-reflectors (mrefd), modules A tot Z | roepnaam |
| P25 | P25 | P25-reflectors (het nummer is de talkgroup) | DMR ID |
| NXDN | NXDN | NXDN-reflectors (het nummer is de talkgroup) | NXDN ID |

In elke modus gebruikt de portofoon de **frequentie van de hotspot** voor zowel RX als TX (simplex).

## De modus wisselen

* **Scherm:** druk de draaiknop in → *Mode*, draai naar de modus en druk.
* **Webpagina:** de keuzelijst *Active mode* op het dashboard.
* **Console:** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

De modus blijft bewaard na een herstart. *Off (no voice mode)* houdt wifi en de webpagina aan, met de
modem stil.

![Menu van de draaiknop](../assets/screens/tft-mode-menu.png){ width="320" }
![Modus](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**Portofoon:** colour code van de hotspot (1), **tijdslot 2**, een groepsoproepcontact naar de
talkgroup (bijvoorbeeld TG 91), de talkgroups in de receive group list. Privé-oproep 4000 verbreekt de
verbinding; privé-oproep 9990 is de Parrot op BrandMeister.

**De talkgroup kiezen:** druk erop de PTT in vanaf je portofoon, of druk de draaiknop in →
*Talkgroups* en koppel hem vanaf de hotspot (geen programmering van de portofoon nodig). Zie
[Talkgroups](talkgroups.md).

## DMR op een XLX-reflector { #xlx }

!!! tip "Nieuw, op verzoek van gebruikers"
    De lijst met XLX-reflectors zit in de hotspot: kies het nummer en de module, geen adres opzoeken.

**Portofoon:** het DMR-kanaal hierboven, met contact **TG 6** (groepsoproep) op tijdslot 2. Optioneel:
privé-oproepen 4001 tot 4026 wisselen de module (A tot Z), 4000 ontkoppelt.

**De reflector kiezen:** op de webpagina, *DMR Mode → DMR Network → Server → XLX reflector*. Daarna op
het scherm de draaiknop indrukken → *Talkgroups*: *XLX reflectors* (de lijst, ongeveer 900), *Type an
XLX number*, *Module* en *Unlink*. Console: `xlx link 950 D`, `xlx module E`, `xlx off` om terug te gaan
naar je master.

![XLX op het hoofdscherm](../assets/screens/tft-xlx-home.png){ width="320" }
![XLX-menu](../assets/screens/tft-xlx-chooser.png){ width="320" }
![XLX-lijst](../assets/screens/tft-xlx-list.png){ width="320" }
![XLX-module](../assets/screens/tft-xlx-module.png){ width="320" }

Details: [XLX-reflectors](networks.md#xlx).

## C4FM: YSF-reflectors

**Portofoon (Yaesu):** een kanaal op de frequentie van de hotspot, digitale modus **DN** of **VW**,
DG-ID **00** (of uit). Wires-X wordt niet gebruikt.

**De reflector kiezen:** druk de draaiknop in → *YSF reflectors*: favorieten, per land, alle op naam,
of typ het nummer. Console: `ysf link 21080`, `ysf unlink`.

![YSF op het hoofdscherm](../assets/screens/tft-ysf-home.png){ width="320" }
![YSF-reflectors](../assets/screens/tft-ysf-chooser.png){ width="320" }
![Per land](../assets/screens/tft-ysf-groups.png){ width="320" }
![Reflectorlijst](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM: FCS-rooms { #fcs }

!!! tip "Nieuw, op verzoek van gebruikers"
    FCS is het andere C4FM-netwerk. In YSF-modus koppelt de hotspot een YSF-reflector **of** een
    FCS-room.

**Portofoon:** hetzelfde C4FM-kanaal als bij YSF.

**De room kiezen:** druk de draaiknop in → *YSF reflectors* → *FCS rooms*: favoriete rooms, *Type a
room number* (bijvoorbeeld `00450` voor FCS004-50), of een server en daarna een room. Console:
`ysf fcs 00450`, `ysf fcs list 4`.

![Item FCS-rooms](../assets/screens/tft-ysf-fcs.png){ width="320" }
![FCS-servers](../assets/screens/tft-fcs-servers.png){ width="320" }
![FCS-rooms](../assets/screens/tft-fcs-rooms.png){ width="320" }

Details: [FCS-rooms](networks.md#fcs-rooms).

## C4FM-portofoon op een DMR-talkgroup { #c4fm-dmr }

!!! tip "Nieuw, op verzoek van gebruikers"
    Zoals YSF2DMR op een Pi-Star: je Yaesu praat op een DMR-talkgroup via de DMR-login die je al hebt.

**Portofoon:** het C4FM-kanaal, maar **alleen DN** (VW kan niet worden omgezet; het scherm meldt het).

**De talkgroup kiezen:** stel eerst DMR in (het gebruikt dezelfde login). Druk daarna de draaiknop in →
*Mode* → *C4FM > DMR*, en in het menu *C4FM > DMR talkgroup*: een van je DMR-favorieten, of typ een
nummer. Console: `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR tijdens een oproep](../assets/screens/tft-x2d-home.png){ width="320" }
![Menu](../assets/screens/tft-x2d-menu.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg.png){ width="320" }

Details: [C4FM-portofoon op DMR-talkgroups](crossmode.md).

## D-Star

**Portofoon:** een kanaal in DR-modus op de frequentie van de hotspot:

| Veld | Instellen op |
|---|---|
| MY | je roepnaam |
| RPT1 | roepnaam van de hotspot, moduleletter op de 8e plaats (`PA1ABC B`) |
| RPT2 | roepnaam van de hotspot, `G` op de 8e plaats (`PA1ABC G`) |
| UR | `CQCQCQ` |

**De reflector kiezen:** druk de draaiknop in → *D-Star reflectors*: favorieten, XLX / DCS, XRF of
typ een XLX-nummer, daarna de module. Vanaf de portofoon: UR `XLX123BL` koppelt, `       U`
ontkoppelt. Console: `dstar link XLX123 B`. REF-reflectors (DPlus) worden niet ondersteund.

![D-Star op het hoofdscherm](../assets/screens/tft-ds-home.png){ width="320" }
![D-Star-reflectors](../assets/screens/tft-ds-chooser.png){ width="320" }
![Reflectorlijst](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**Portofoon:** een M17-kanaal op de frequentie van de hotspot, bron = je roepnaam, CAN 0. De bestemming
maakt niet uit: gesprekken gaan naar de gekoppelde reflector.

**De reflector kiezen:** druk de draaiknop in → *M17-reflectors* → *Reflectorlijst*, daarna de module.
Vanaf de portofoon: bestemming `M17-XOR C` koppelt, `UNLINK` ontkoppelt, `ECHO` is de echotest.
Console: `m17 link M17-XOR C`.

Details: [M17](m17.md).

## P25

**Portofoon:** een conventioneel P25-kanaal op de frequentie van de hotspot, **NAC 293**, de talkgroup
van de reflector (bijvoorbeeld 10200). Je radio-ID is je DMR ID.

**De talkgroup kiezen:** druk de draaiknop in → *P25 talkgroups*, of roep vanaf de portofoon een andere
talkgroup uit de lijst aan (TG 9999 ontkoppelt). Console: `p25 link 10200`.

![P25 op het hoofdscherm](../assets/screens/tft-p25-home.png){ width="320" }
![P25-talkgroups](../assets/screens/tft-p25-chooser.png){ width="320" }
![P25-lijst](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**Portofoon:** een conventioneel NXDN-kanaal op de frequentie van de hotspot, **NXDN 4800 (6,25 kHz)**,
**RAN 1**, een groepsoproep naar de talkgroup van de reflector (bijvoorbeeld 65000).

**De talkgroup kiezen:** druk de draaiknop in → *NXDN talkgroups*, of roep hem aan vanaf de portofoon
(TG 9999 ontkoppelt). Console: `nxdn link 65000`.

![NXDN op het hoofdscherm](../assets/screens/tft-nxdn-home.png){ width="320" }
![NXDN-talkgroups](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## Luisteren in de browser { #player }

De knop 🔊 in de bovenbalk van de webpagina opent de **speler**: een venstertje dat het gesprek dat via de
hotspot gaat in de browser afspeelt, ongeveer een halve seconde later. Hij speelt alle zeven spraakmodi:
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** en **YSF** in brede (VW) en normale (DN) modus, van de
reflector en van je eigen radio. Versleutelde gesprekken blijven stil. Voor een BrandMeister-talkgroup heeft
de Live-pagina ook de link **Luister op Hoseline**.

De eerste keer laadt de browser de spraakdecoder (ongeveer 200 KB) van GitHub en geeft een kopie aan de
hotspot, die hem in LittleFS bewaart. De speler en de decoders zijn het werk van PD2EMC in de originele
firmware; de decoders zijn Codec 2 en de IMBE- en D-Star-decoders van RadioFoundry en de
dmr-vocoder van VA3BPF voor AMBE+2, gebruikt met zijn toestemming voor radioamateurs (credits op de pagina License).

### Praten vanuit de speler (M17) { #talk }

In **M17**-modus, gekoppeld aan een reflector, toont de speler ook een knop **Ingedrukt houden om te praten**.
Houd hem (of de spatiebalk) ingedrukt en praat; laat los om te stoppen. Met **Tik om te beginnen, tik om te
stoppen** aangevinkt begint één tik en stopt de volgende, en de play/pauze-knop van een headset of oordopjes
doet hetzelfde zolang de speler speelt. De browser neemt de microfoon op en codeert zelf Codec 2; de hotspot
stuurt het naar de reflector als een oproep van jouw roepnaam, alleen via het netwerk (hij zendt het niet op
RF uit). Terwijl er een oproep in de lucht is antwoordt de knop "bezet", en na 3 minuten stopt het.

- **De microfoon heeft HTTPS nodig.** Browsers openen de microfoon alleen op beveiligde pagina's, en de
  hotspot spreekt HTTP. Zet hem achter een reverse proxy met HTTPS in je netwerk (Traefik, Caddy, nginx) of
  voeg in Chrome of Edge (ook op Android) het adres van de hotspot toe onder
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. Op een iPhone of iPad werkt alleen HTTPS.
- **Bluetooth-headset:** koppel hem met de telefoon of computer. De ESP32-S3 heeft alleen Bluetooth LE, zonder
  de Classic-profielen die een headset gebruikt (A2DP, HFP), dus de hotspot kan er zelf geen koppelen.
- Voorlopig alleen M17. De andere modi hebben een spraakencoder in de browser nodig; DMR wacht op de
  toestemming van de auteur om zijn encoder te gebruiken.

## Wat in de lucht is getest

De netwerkkant van elke modus is getest op live reflectors en talkgroups. Oproepen vanaf een echte
portofoon zijn getest op DMR. Bij de andere modi volgt de radiokant de referentiesoftware (MMDVMHost en
de gateways van G4KLX) en de testvectoren, maar is nog niet met een echte portofoon geprobeerd. Gebruik
je er een van, laat dan in [Hulp](help.md) weten hoe het ging: daar heeft iedereen wat aan.
