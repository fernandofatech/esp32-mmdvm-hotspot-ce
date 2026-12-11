---
description: "Alle Homebrew-DMR-netwerken op de ESP32-hotspot: BrandMeister, TGIF, FreeDMR, XLX, ADN, SystemX en meer, met server, poort en opties van elk."
---

# Netwerken

Alle netwerken hieronder spreken hetzelfde **Homebrew (MMDVM)**-protocol, dus de hotspot maakt met
allemaal op dezelfde manier verbinding: alleen de host, poort, het wachtwoord en de opties verschillen.
Kies op de webpagina (*DMR Mode → DMR Network*) een master uit de lijst; de poort en het publieke
wachtwoord worden dan voor je ingevuld.

| Netwerk | Poort | Wachtwoord | Opties (RPTO) | Opmerkingen |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Persoonlijk: *SelfCare → Hotspot Security* | Niet gebruikt: stel statische talkgroups in via SelfCare | Kies de master van je land (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Persoonlijk: *tgif.network → User Security* | Niet gebruikt | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italië: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Opties worden volledig ondersteund. |
| **ADN Systems** | 62031 | `passw0rd` | Zelfde syntaxis als FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Masters worden als IP-adres opgegeven. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **XLX-reflectors** | **62030** | Willekeurig (`passw0rd`) | Niet gebruikt | Kies *XLX reflector* in de lijst, daarna de reflector en de module: zie [XLX-reflectors](#xlx). |

Statische talkgroups op BrandMeister en TGIF kun je ook vanaf de hotspot beheren, met een API-sleutel:
zie de [BrandMeister Manager](talkgroups.md#bm-manager).

Bronnen: de [DMR-hostlijst van Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), de websites
van de netwerken en de broncode van [DMRGateway](https://github.com/g4klx/DMRGateway). Hosts
veranderen: als een master niet meer antwoordt, kijk dan op de pagina van het netwerk zelf.

## XLX-reflectors { #xlx }

!!! tip "Op verzoek van gebruikers"
    Een XLX-reflector kan het DMR-netwerk van de hotspot zijn: kies de reflector uit de XLX-lijst en een
    module (A tot Z), zonder een adres op te zoeken. Je BrandMeister-master (of een andere), wachtwoord
    en opties blijven bewaard en komen terug als je weer een master kiest.

!!! warning "Deels getest in de lucht"
    Gebouwd op basis van de broncode van de XLX-reflector (xlxd) en de manier waarop DMRGateway
    (Pi-Star, WPSD) ermee praat. Het inloggen, het koppelen van de module en het teruggaan naar
    BrandMeister zijn getest op een echte reflector (XLX062, module D). Audio in beide richtingen is
    nog niet gecontroleerd: meldingen zijn welkom.

Hoe het werkt:

* De hotspot logt in op de reflector op UDP **62030** met je **DMR ID** (XLX-reflectors accepteren
  alleen ID's die ze kennen, dus het ESSID-achtervoegsel wordt weggelaten). Het wachtwoord wordt niet
  gecontroleerd, er wordt `passw0rd` gestuurd.
* Na elke login (ook na een herverbinding) koppelt hij de module met een korte **private call** op
  TS2: 4001 voor module A, 4002 voor B, tot 4026 voor Z. Bij het wisselen van module stuurt hij eerst
  4000 en daarna de nieuwe.
* De audio van de reflector komt op je portofoon binnen als een **group call naar TG 6 op TS2** (de
  reflector stuurt TG 9; de hotspot geeft die aan de portofoon door als TG 6, net als Pi-Star). Alles
  wat je als group call op TS2 uitzendt, gaat naar de gekoppelde module.
* Het scherm toont de reflector en de module (`XLX950 D`) in plaats van de talkgroup.

Stap voor stap:

1. Programmeer een kanaal in je portofoon: frequentie van de hotspot, de color code van de hotspot,
   **TS2**, contact **TG 6** (group call) en TG 6 in de RX-groepslijst. Optioneel: private-call-contacten
   4001 tot 4026 om vanaf de portofoon van module te wisselen, en 4000 om te ontkoppelen.
2. Web: **DMR Mode → DMR Network → Server**, kies **XLX reflector (choose below)** onderaan de lijst.
3. Typ het reflectornummer in *XLX reflector* (bijvoorbeeld `950`) of kies het uit de suggesties:
   de naam of het land en de startmodule van de reflector worden eronder getoond. Kies de **module**.
4. **Link now (no restart)** maakt direct verbinding. **Save** bewaart het voor de volgende start (en
   herstart).
5. Druk de PTT in op TG 6. Het log toont `Connected to XLX950` en `linking module D`.

Op het scherm van de hotspot: druk op de knop → **Talkgroups**. Met XLX als netwerk biedt dit menu
*XLX-reflectors* (de lijst), *Typ een XLX-nummer*, *Module* (draai om A tot Z te kiezen, druk om te
koppelen) en *Ontkoppelen*.

Console: `xlx` (status), `xlx list [text]`, `xlx link 950 D`, `xlx module E`, `xlx off` (terug naar
de master).

Vanaf de portofoon: een private call naar 4001 tot 4026 koppelt die module als er geen gekoppeld is
(stuur eerst 4000 om te wisselen), een private call naar 4000 ontkoppelt.

De reflectorlijst (ongeveer 900 reflectors) wordt indien nodig gedownload van
[pistar.uk XLXHosts.txt](https://www.pistar.uk/downloads/XLXHosts.txt) (nummer, adres, startmodule),
met het [XLX-register](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) als reserve, en de namen en
landen uit de reflectorlijst van het register. Hij wordt 7 dagen bewaard. Het adres van de gekozen
reflector wordt ook opgeslagen, zodat de hotspot bij het opstarten zonder de lijst verbinding maakt.

Profielen onthouden de XLX-keuze ook: een profiel dat op XLX is opgeslagen, laadt dezelfde reflector
en module.

| Probleem | Gebruikelijke oorzaak |
|---|---|
| *Waiting for the XLX list* | Nog geen internet, of de lijstservers antwoordden niet: de hotspot blijft het proberen |
| Geen antwoord op de login | De reflector ligt eruit of heeft geen DMR, of je DMR ID staat nog niet in zijn database (nieuwe ID's duren een dag) |
| Verbonden, maar niets te horen | Het is stil op de module, of de portofoon staat niet op TG 6 / TS2 (controleer de RX-groepslijst) |

## Reservemaster { #fallback-master }

*Fallback server* neemt een tweede master **van hetzelfde netwerk**. Als de loginpogingen op de
eerste mislukken, stapt de hotspot over naar de tweede en zet dat in het log. Laat het leeg om op één
master te blijven.

## Opties (RPTO) { #options-rpto }

Het veld *Options* wordt na de login verstuurd, precies zoals getypt (hoogstens 255 tekens). Zo
stellen FreeDMR, ADN, DMR+ en SystemX statische talkgroups in, de standaardreflector, de taal van de
gesproken meldingen en meer. BrandMeister en TGIF negeren het.

Voorbeeld voor FreeDMR, statische TG 91 op slot 2, maar één talkgroup tegelijk, timer van 10 minuten:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Loginproblemen { #login-problems }

Als de master de hotspot weigert, antwoordt hij met *NAK*; de console (`diag`) en het log vertellen
bij welke stap, en wat dat meestal betekent:

| Geweigerd bij | Gebruikelijke oorzaak |
|---|---|
| Login | Het DMR ID (of ID + ESSID) is niet bekend of niet toegestaan op dit netwerk |
| Password | Verkeerd hotspotwachtwoord. BrandMeister en TGIF gebruiken het persoonlijke wachtwoord van hun selfcarepagina, niet het wachtwoord van je account |
| Configuration | Dit ID is al verbonden vanaf een andere hotspot: geef elke hotspot zijn eigen ESSID |
| Running | De master heeft de sessie verbroken: vaak omdat hetzelfde ID elders inlogde |
| No answer | De host klopt niet, ligt eruit of wordt door je internet geblokkeerd: geen wachtwoordprobleem |

## Profielen { #profiles }

!!! tip "Op verzoek van gebruikers"
    Een zakhotspot gaat mee van plek naar plek: thuis, de club, op reis. **Profielen** bewaren de
    netwerk- en radio-instellingen van elke plek en wisselen ze allemaal tegelijk, zoals de
    profielbeheerder van WPSD.

Een profiel bevat precies de netwerk- en radio-instellingen: de DMR-bron (netwerk of ESP-NOW-relay),
master en reservemaster, poort, wachtwoord, opties (RPTO), het ID-achtervoegsel van de hotspot
(ESSID), RX- en TX-frequentie, color code, RF-vermogen, de favoriete talkgroups, *één talkgroup
tegelijk* en de talkgroup die vanaf de hotspot gekoppeld was toen je opsloeg. Wifinetwerken, de
weblogin, het scherm, de taal en de diensten (Telegram, MQTT, DAPNET...) horen **niet** bij een
profiel: die blijven zoals ze zijn.

Maximaal **5 profielen**, elk met een naam van maximaal 16 tekens.

- **Webpagina**: *DMR Mode*, kaart **Profiles**. Kies een nummer, typ een naam en sla de huidige
  instellingen op; elk opgeslagen profiel toont zijn netwerk, server, frequentie, color code en
  talkgroup, met *Load*, *Rename* en *Delete*. Het wachtwoord wordt nooit getoond: de pagina weet
  alleen dat er een is opgeslagen.
- **Op de hotspot**: druk op de knop, **Profielen**. Het actieve profiel heeft een groene stip; druk
  op een profiel om het te laden. De laatste regel, *Huidige opslaan als nieuw profiel*, slaat de
  instellingen in gebruik op als *Profiel N*.
- **Console**: `profile list`, `profile save 2 Club`, `profile load 2`, `profile rename 2 Club`,
  `profile del 2` (zie [Console](console.md)).

Een profiel laden past de instellingen toe, slaat ze op als de huidige en logt opnieuw in op het
netwerk **zonder herstart**: de hotspot sluit de sessie met de oude master, logt in op de nieuwe,
stuurt de nieuwe frequentie en color code naar de modem en koppelt na de login de talkgroup van het
profiel. Alleen een profiel dat wisselt tussen een netwerk en de ESP-NOW-relay herstart de hotspot.

De profielen staan in het interne flashgeheugen (`/profiles/<n>.json`, zonder het wachtwoord) en hun
wachtwoorden in het instellingengeheugen (NVS), net als de hoofdinstellingen. Ze horen **niet** bij
*Export configuration* of de configuratiesnapshots: na *Reset all settings* blijven de bestanden
staan, maar de wachtwoorden zijn weg, en een profiel laden houdt dan het wachtwoord dat in gebruik is
(sla het opnieuw op met het juiste).
## APRS-positierapport { #aprs-position-report }

!!! tip "Op verzoek van gebruikers"
    Net als Pi-Star kan de hotspot zichzelf op de APRS-kaart zetten (aprs.fi en andere).

In de webinterface: **Messaging → APRS Position**. Standaard uit.

| Instelling | Standaard | Opmerkingen |
|---|---|---|
| Enable | Uit | |
| SSID | 10 | Verstuurd als `CALL-10`; 0 betekent geen SSID |
| Interval | 30 min | Minimaal 10 min |
| Symbool | `/r` | Tabel en code, twee tekens |
| Commentaar | `ESP32 MMDVM Hotspot <frequency> MHz CC<colour code>` | Maximaal 60 tekens |
| Breedtegraad, lengtegraad | De locatie in Hotspot Config | Decimale graden. *Use this phone's location* vult ze in vanuit de browser |

De hotspot maakt verbinding met `rotate.aprs2.net:14580`, logt in met je roepnaam en de standaard
APRS-IS-passcode (berekend uit de roepnaam, niets te typen), stuurt één positierapport en verbreekt de
verbinding. Het eerste rapport gaat een minuut na het opstarten de deur uit, of direct als je de optie
aanzet, daarna één keer per interval. Het draait in een eigen achtergrondtaak, dus een trage server
raakt de DMR-audio nooit. Elk rapport staat in het log (`[APRS]`). Console: `aprs` toont de status en
het laatste resultaat, `aprs now` stuurt er direct een.

!!! note "Alleen internet"
    Dit meldt de positie alleen aan het APRS-IS-internetnetwerk. De hotspot zendt geen APRS uit via RF,
    en er wordt niets via DMR verstuurd.

*Use this phone's location* heeft een browser nodig die de locatie aan de pagina doorgeeft. De meeste
browsers doen dat alleen op beveiligde (https-)pagina's en de pagina van de hotspot is gewoon http,
dus misschien moet je de coördinaten zelf intypen (elke kaartapp toont ze).
## YSF (System Fusion) { #ysf-system-fusion }

!!! tip "Op verzoek van gebruikers"
    De hotspot spreekt ook **Yaesu System Fusion (C4FM)** via YSF-reflectors. Er is één modus tegelijk
    actief: DMR of YSF. Wisselen duurt een seconde en vraagt geen herstart.

!!! warning "Nog niet getest in de lucht"
    De netwerkkant is getest (reflectorlijst, koppelen, verbindingen van de reflector naar de
    portofoon), maar verbindingen vanaf een YSF-portofoon zijn nog niet in de lucht getest. Probeer je
    het, laat dan weten hoe het ging via [Hulp](help.md).

**De modus kiezen.** Op het scherm: druk op de knop → *Modus* → *YSF*. Op de webpagina: de keuze
*Active mode* op het dashboard, of *YSF Mode → Make YSF the active mode*. Op de console: `mode ysf`
(en `mode dmr` om terug te gaan). De keuze blijft na een herstart bewaard. De hotspot scant de modi
niet zelf: de actieve modus is de modus die werkt.

**De reflector kiezen.** De lijst met YSF-reflectors (de
[YSF-hostlijst van Pi-Star](https://www.pistar.uk/downloads/YSF_Hosts.txt)) wordt gedownload als je
hem voor het eerst opent en een week bewaard.

* Scherm: druk op de knop → *YSF-reflectors*: favorieten, per land, allemaal op naam, of typ het
  reflectornummer. *Aan favorieten toevoegen* zet de gekoppelde in je lijst.
* Webpagina: *YSF Mode → Reflector*: zoek op naam, beschrijving of nummer, filter op land, geef je
  favorieten een ster, of typ een host en poort die niet in de lijst staan.
* Console: `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

De opgeslagen reflector wordt bij elke start opnieuw gekoppeld (instelling *Link the saved reflector
at start*).

**De portofoon.** Programmeer een C4FM-kanaal op de frequentie van de hotspot, digitale modus *DN* of
*VW*, geen DG-ID (of 00). Het scherm toont wie er praat, de reflector en of de verbinding van je
portofoon (RF) of van de reflector (NET) komt; de naam komt van RadioID op basis van de roepnaam, als
het station er een heeft.

**Instellingen** (*YSF Mode → YSF Settings*): roepnaamachtervoegsel (verstuurd als *CALL-SUFFIX*,
laat leeg tenzij de reflector erom vraagt), hang time, TX-niveau (0 = het globale) en lage deviatie.

Niet ondersteund: Wires-X-commando's vanaf de portofoon (de reflector wordt op de hotspot gekozen). Om
een C4FM-portofoon op DMR-talkgroups te gebruiken, zie [C4FM-portofoon op DMR-talkgroups](crossmode.md).

### FCS-rooms { #fcs-rooms }

!!! tip "Op verzoek van gebruikers"
    FCS is het andere reflectornetwerk van System Fusion, naast YSF. In YSF-modus koppelt de hotspot
    **óf** een YSF-reflector **óf** een FCS-room, één tegelijk. Als je de ene koppelt, wordt de andere
    ontkoppeld.

Een room schrijf je als *FCSsss-rr*: server *sss* en room *rr*, bijvoorbeeld *FCS004-50* (nummer
`00450`). Elke server antwoordt op `fcssss.xreflector.net`, UDP-poort 62500. Het protocol volgt
YSFGateway van G4KLX: de hotspot stuurt elke 0,8 s een *PING* met de eerste zes tekens van je
roepnaam, stuurt je frequenties, locator (uit de breedte- en lengtegraad van de hotspot) en DMR ID als
de room antwoordt, en *CLOSE* als je ontkoppelt. Het roepnaamachtervoegsel uit de YSF-instellingen
wordt op FCS niet gebruikt.

De namen van de rooms komen uit de
[FCS-hostlijst van Pi-Star](https://www.pistar.uk/downloads/FCS_Hosts.txt) (de lijst van
xreflector.net), gedownload de eerste keer dat je de FCS-rooms opent en een week bewaard. Rooms zonder
naam (*nn*) worden niet getoond, maar kun je nog steeds op nummer koppelen. Als de lijst niet
gedownload kan worden, wordt de ingebouwde serverlijst gebruikt: elke room kun je dan nog steeds
intypen.

* Scherm: druk op de knop → *YSF-reflectors* → *FCS-rooms*: favoriete rooms, *Typ een roomnummer*
  (`00450`), of een server en daarna een van zijn rooms. *Aan favorieten toevoegen* op de YSF-pagina
  zet de gekoppelde room bij je favoriete rooms.
* Webpagina: *YSF Mode → FCS rooms*: typ een roomnummer, of zoek op naam of nummer, filter op server,
  geef je favorieten een ster.
* Console: `ysf fcs 00450` (ook `FCS00450` of `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <text>`, `ysf fcs fav [<room>]`; `ysf unlink` verlaat de room.

!!! warning "Deels getest in de lucht"
    Het koppelen aan FCS volgt de broncode van YSFGateway. De roomlijst (ongeveer 1400 rooms) en het
    koppelen zijn getest op live rooms (FCS001-00, -01 en -06 antwoordden op elke poll). Tijdens de
    test kwam er geen spraak door, dus de audio moet nog bevestigd worden: probeer je het, laat dan
    weten hoe het ging via [Hulp](help.md).

## D-Star { #d-star }

!!! tip "Op verzoek van gebruikers"
    De hotspot spreekt ook **D-Star** via DCS-, XLX- en XRF-reflectors. Er is één modus tegelijk
    actief: DMR, YSF of D-Star. Wisselen duurt een seconde en vraagt geen herstart.

!!! warning "Nog niet getest in de lucht"
    De netwerkkant is getest (DCS- en XRF-koppelingen, verbindingen vanaf de reflector), maar
    verbindingen vanaf een D-Star-portofoon, de UR-commando's en de echotest zijn nog niet in de lucht
    getest. Probeer je ze, laat dan weten hoe het ging via [Hulp](help.md).

**De modus kiezen.** Op het scherm: druk op de knop → *Modus* → *D-STAR*. Op de webpagina: de keuze
*Active mode* op het dashboard, of *D-Star Mode → Make D-Star the active mode*. Op de console:
`mode dstar`. De keuze blijft na een herstart bewaard.

**Ondersteunde reflectors.**

| Type | Protocol | Voorbeeld |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | niet ondersteund |

REF-reflectors (DPlus) accepteren alleen gateways die op het D-Star-netwerk geregistreerd zijn, dus de
hotspot kan ze niet koppelen. De meeste zijn ook bereikbaar via een XLX- of DCS-reflector: gebruik
die. De reflectorlijsten ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) en
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), van Pi-Star) worden gedownload als je ze voor
het eerst opent en een week bewaard.

* Scherm: druk op de knop → *D-Star-reflectors*: favorieten, XLX / DCS, XRF, of typ een XLX-nummer;
  draai dan naar de moduleletter en druk om te koppelen. *Aan favorieten toevoegen* zet de gekoppelde
  reflector en module in je lijst.
* Webpagina: *D-Star Mode → Reflector*: zoek op naam of host, filter op type, geef je favorieten een
  ster, of typ een naam. De knoppen *Link* gebruiken de module die bovenaan gekozen is.
* Console: `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

De opgeslagen reflector wordt bij elke start opnieuw gekoppeld (instelling *Link the saved reflector
at start*).

**De portofoon.** Programmeer een D-Star-kanaal (DR-modus) op de frequentie van de hotspot:

| Veld | Instellen op |
|---|---|
| MY | je roepnaam |
| RPT1 | de roepnaam van de hotspot met de moduleletter op de 8e plaats, bijvoorbeeld `PA1ABC B` |
| RPT2 | de roepnaam van de hotspot met `G` op de 8e plaats, bijvoorbeeld `PA1ABC G` |
| UR | `CQCQCQ` om op de reflector te praten |

De moduleletter is die uit *D-Star Settings* (standaard B). De hotspot accepteert elke RPT1 en RPT2,
maar met deze waarden gedraagt de portofoon zich zoals bij Pi-Star.

**Commando's vanaf de portofoon (veld UR).** Zet het commando in UR, druk een seconde de PTT in en
laat los. De hotspot voert het uit, stuurt het nooit naar de reflector, en antwoordt met een korte
uitzending waarvan de tekst het resultaat op de portofoon toont:

| UR | Doet |
|---|---|
| `XLX123BL` | koppelt XLX123 module B (reflector, module, `L`); ook `DCS001CL`, `XRF012AL` |
| `       U` | ontkoppelen (7 spaties, dan `U`) |
| `       I` | vertelt welke reflector gekoppeld is |
| `       E` | echotest: wat je zegt wordt teruggespeeld als je loslaat |

Zet UR terug op `CQCQCQ` om te praten. De antwoorden kun je uitzetten in *D-Star Settings*.

**Het scherm** toont wie er praat, de naam (van RadioID op basis van de roepnaam, als het station er
een heeft), de reflector en module, of de verbinding van je portofoon (RF) of van de reflector (NET)
komt, en de tekst die de portofoon meestuurt (slow data).

**Instellingen** (*D-Star Mode → D-Star Settings*): module van de hotspot, achtervoegsel van de
antwoorden van de hotspot, antwoord op de portofoon na UR-commando's, TX-niveau (0 = het globale) en
*Link the saved reflector at start*.

Niet ondersteund: REF-reflectors (DPlus), roepnaamroutering via ircDDB (UR = een roepnaam), GPS / DPRS
en fast data.

## P25 { #p25 }

!!! tip "Op verzoek van gebruikers"
    De hotspot spreekt ook **APCO P25 (fase 1)** via P25-reflectors. Het is nog een actieve modus, net
    als YSF: wisselen duurt een seconde en vraagt geen herstart.

!!! warning "Nog niet getest in de lucht"
    Verbindingen van het netwerk naar de portofoon zijn getest, maar verbindingen vanaf een
    P25-portofoon zijn nog niet in de lucht getest. Probeer je het, laat dan weten hoe het ging via
    [Hulp](help.md).

**De modus kiezen.** Op het scherm: druk op de knop → *Modus* → *P25*. Op de webpagina: *P25 Mode →
Make P25 the active mode*. Op de console: `mode p25` (en `mode dmr` om terug te gaan).

**De talkgroup kiezen.** Op P25 is het nummer van de reflector de talkgroup (bijvoorbeeld 10200). De
reflectorlijst (de [P25-hostlijst van Pi-Star](https://www.pistar.uk/downloads/P25_Hosts.txt)) wordt
gedownload als de modus start en een week bewaard.

* Scherm: druk op de knop → *P25-talkgroups*: favorieten, allemaal, of typ het nummer. *Toevoegen aan
  favorieten* zet de gekoppelde in je lijst.
* Webpagina: *P25 Mode → Talkgroup*: zoek op nummer of host, geef je favorieten een ster, of typ een
  nummer, host en poort die niet in de lijst staan.
* Console: `p25 link 10200`, `p25 link 12345 host:port`, `p25 unlink`, `p25 find <text>`, `p25 fav`.
* Portofoon: met *Follow the talkgroup of the radio* aan (de standaard) koppelt een verbinding naar
  een andere talkgroup uit de lijst die talkgroup, zoals P25Gateway dat doet. TG 9999 ontkoppelt.

Verbindingen vanaf je portofoon gaan altijd naar de gekoppelde talkgroup. De opgeslagen talkgroup
wordt bij elke start opnieuw gekoppeld (instelling *Link the saved talkgroup at start*).

**De portofoon.** Programmeer een conventioneel P25-kanaal op de frequentie van de hotspot met NAC 293
en de talkgroup van de reflector. Je radio-ID is je DMR ID: het scherm toont de beller met de naam
van RadioID.

**Instellingen** (*P25 Mode → P25 Settings*): NAC (3 hexadecimale cijfers; F7E accepteert elke NAC),
hang time, TX-niveau (0 = het globale), koppelen bij de start en de portofoon volgen. Console:
`p25 nac 293`, `p25 follow off`.

Niet ondersteund: fase 2 (TDMA), trunking en data (TSDU, PDU).

## NXDN { #nxdn }

!!! tip "Op verzoek van gebruikers"
    De hotspot spreekt ook **NXDN** (Kenwood NXDN, Icom IDAS) via NXDN-reflectors. Het is nog een
    actieve modus, net als YSF: wisselen duurt een seconde en vraagt geen herstart.

!!! warning "Nog niet getest in de lucht"
    Verbindingen van het netwerk naar de portofoon zijn getest, maar verbindingen vanaf een
    NXDN-portofoon zijn nog niet in de lucht getest. Probeer je het, laat dan weten hoe het ging via
    [Hulp](help.md).

**De modus kiezen.** Op het scherm: druk op de knop → *Modus* → *NXDN*. Op de webpagina: *NXDN Mode →
Make NXDN the active mode*. Op de console: `mode nxdn`.

**De talkgroup kiezen.** Net als bij P25 is het nummer van de reflector de talkgroup (bijvoorbeeld
65000). De lijst (de [NXDN-hostlijst van Pi-Star](https://www.pistar.uk/downloads/NXDN_Hosts.txt))
wordt gedownload als de modus start en een week bewaard. Scherm (*NXDN-talkgroups*), webpagina
(*NXDN Mode → Talkgroup*) en console (`nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`,
`nxdn fav`) werken zoals bij P25, en dat geldt ook voor *Follow the talkgroup of the radio*
(TG 9999 ontkoppelt).

**De portofoon.** Programmeer een conventioneel NXDN-kanaal op de frequentie van de hotspot: NXDN 4800
(6,25 kHz), RAN 1, een group call naar de talkgroup van de reflector. Je NXDN ID komt van RadioID: het
scherm toont de beller met de roepnaam uit de NXDN-database van RadioID.

**Instellingen** (*NXDN Mode → NXDN Settings*): RAN (0 tot 63), hang time, TX-niveau, koppelen bij de
start en de portofoon volgen. Console: `nxdn ran 1`.

Niet ondersteund: NXDN 9600 (12,5 kHz), trunking en dataverbindingen.
