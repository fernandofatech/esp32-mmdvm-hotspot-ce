# Talkgroups

Met een portofoon met één kanaal betekende van talkgroup wisselen vroeger: 4000 bellen om de oude los te koppelen
en daarna intoetsen op de nieuwe. Deze editie laat de **hotspot** dat doen.

## Een talkgroup koppelen

| Waar | Hoe |
|---|---|
| Scherm | **Druk op de knop** → *Talkgroups* → *Favourites* (of een andere optie, [hieronder](#on-the-screen-the-talkgroups-menu)), draai naar de gewenste, **druk** om te koppelen |
| Webpagina | *DMR Mode → Talkgroups*: druk op **Link** bij een favoriet, typ een nummer of blader door de lijst |
| Console | `tg 91` |

De hotspot stuurt een korte oproep (ongeveer een seconde, zonder audio) naar de talkgroup, precies alsof je
er met de portofoon op intoetst, en het netwerk voegt hem toe als dynamische talkgroup. Anderen op die talkgroup
zien je roepnaam misschien heel even.

## Op het scherm: het menu Talkgroups { #on-the-screen-the-talkgroups-menu }

*Op verzoek van gebruikers.* **Druk op de knop** → *Talkgroups* opent een kleine keuzelijst:

| Optie | Wat het doet |
|---|---|
| *Favourites* | Je favorieten, zoals voorheen: draai, **druk** om te koppelen |
| *All BrandMeister talkgroups* | De hele BrandMeister-lijst per regio: eerst je eigen land (de eerste drie cijfers van je DMR ID), dan *Worldwide* (nummers onder 1000), dan alle andere landen. Open er een, draai naar een talkgroup, **druk** om hem te koppelen |
| *Type a talkgroup* | Een cijfertoetsenbord (tot 7 cijfers). De naam verschijnt zodra het nummer in de BrandMeister-lijst staat; **OK** koppelt hem |
| *Private call* | Typ een roepnaam of een DMR ID: zie [privé-oproepmodus](#private-call-mode-new) hieronder |
| *Static talkgroups (BM)* | Alleen als er een API-sleutel is opgeslagen: de statische talkgroups van de hotspot op BrandMeister of TGIF, zie de [BrandMeister Manager](#bm-manager) |

**Houd** de knop ingedrukt om een stap terug te gaan. Snel draaien door een lange lijst verspringt vijf regels tegelijk.

De hotspot downloadt de BrandMeister-lijst (ongeveer 45 KB) de eerste keer dat je hem opent, houdt hem in
het geheugen en bewaart een kopie in zijn flash, zodat hij er na een herstart nog is; na zeven dagen wordt hij
opnieuw gedownload. Zonder internet meldt het scherm dat: **druk** om het opnieuw te proberen.

| Menu Talkgroups | Alle BrandMeister-talkgroups | De lijst van een regio |
|---|---|---|
| ![Menu Talkgroups](../assets/screens/tft-tg-menu.png) | ![BrandMeister-regio's](../assets/screens/tft-tg-bm-regions.png) | ![BrandMeister-lijst](../assets/screens/tft-tg-bm-list.png) |

Op het scherm toont de keuzelijst *Favourites (3)* (het getal is hoeveel favorieten je hebt opgeslagen),
*All BrandMeister talkgroups*, *Type a talkgroup* en *Private call*. Bij de regio's staat hoeveel
talkgroups elke regio heeft; binnen een regio staat op de onderste regel *push: link   hold: back*.

![Een talkgroup intikken](../assets/screens/tft-tg-type.png){ width="480" }

*Type a talkgroup*: draai naar een cijfer en **druk** om het in te tikken, *del* wist, **OK** koppelt. De naam
verschijnt boven het nummer zodra het overeenkomt met de BrandMeister-lijst (hier 724, *Brazil Nacional*).

## Privé-oproepmodus (nieuw) { #private-call-mode-new }

!!! warning "Nog niet in de lucht getest"
    *Op verzoek van gebruikers.* De privé-oproepmodus is nieuw in v2026.12.07.3 en is nog niet in de lucht
    getest. Probeer je hem, laat ons dan weten hoe het ging via [Hulp](help.md).

Roep één station privé aan vanaf een portofoon die alleen talkgroupkanalen heeft. **Druk op de knop** →
*Talkgroups* → *Private call*, typ de roepnaam (of het DMR ID) en kies **OK**: de hotspot zoekt
het station op bij radioid.net en toont de naam, de woonplaats en het ID. **Druk** om te beginnen, **houd ingedrukt** om te annuleren.

| Roepnaam of DMR ID | PRIV op het scherm | Privé-oproep annuleren |
|---|---|---|
| ![Toetsenbord voor privé-oproep](../assets/screens/tft-tg-private.png) | ![PRIV-markering](../assets/screens/tft-tg-priv-marker.png) | ![Privé-oproep annuleren](../assets/screens/tft-tg-menu-priv.png) |

Op het toetsenbord staat *Callsign or DMR ID, OK looks it up*: draai naar een toets, **druk** om hem in te tikken, *del*
wist, **OK** zoekt het station op.

Zolang de modus aan staat:

- gaat elke oproep van je portofoon naar het netwerk als **privé-oproep naar dat station**, op welke
  talkgroup de portofoon ook staat. Oproepen naar 4000 (loskoppelen) en 9990 (parrot) blijven ongewijzigd;
- toont het scherm bovenaan **PRIV** en de roepnaam;
- stopt hij vanzelf na **10 minuten** zonder oproep van je portofoon, of met
  *Cancel private call …* in het knopmenu.

Console: `private PU2XYZ`, `private 7241234`, `private off`, en `private` om de status te zien.

!!! note
    Je portofoon toont nog steeds de talkgroup die hij aanriep: de hotspot verandert de bestemming onderweg
    naar het netwerk. Het antwoord komt terug als privé-oproep naar je eigen DMR ID.

## Alle talkgroups loskoppelen (4000)

| Waar | Hoe |
|---|---|
| Scherm | **Druk op de knop** → *Disconnect TG (4000)* → **druk** |
| Webpagina | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF en XLX krijgen een privé-oproep naar 4000; FreeDMR, ADN en SystemX een groepsoproep naar
TG 4000, wat elk van hen verwacht. Statische talkgroups (ingesteld in BrandMeister SelfCare of met
RPTO-opties) blijven ongemoeid.

## BrandMeister Manager en TGIF Manager { #bm-manager }

!!! tip "Op verzoek van gebruikers"
    Zoals de BM Manager van Pi-Star en WPSD: bekijk, voeg toe en verwijder de **statische** talkgroups van je
    hotspot op BrandMeister of TGIF, en koppel de dynamische los, vanaf de hotspot zelf.

!!! warning "Nog niet in de lucht getest"
    BrandMeister Manager en TGIF Manager zijn nieuw en zijn nog niet in de lucht getest (ze hebben
    je eigen API-sleutel nodig). Probeer je ze, laat ons dan weten hoe het ging via [Hulp](help.md).

Statische talkgroups blijven altijd gekoppeld op het netwerk, ook na een herstart, tot je ze
verwijdert. Dynamische (gekoppeld door in te toetsen) vallen na een tijdje weg, of met 4000.

De manager verschijnt als de DMR-master BrandMeister (`*.brandmeister.network`) of TGIF
(`tgif.network`) is. Hij gebruikt het ID waarmee je hotspot inlogt: het DMR ID, of het DMR ID gevolgd door de
twee ESSID-cijfers (`724123401`). De kaart op de webpagina toont het.

### De API-sleutel

Voor wijzigingen is een persoonlijke sleutel nodig. De hotspot bewaart hem in zijn instellingen en toont hem nooit meer: de webpagina
en de console zeggen alleen of er een is opgeslagen, en hij wordt weggelaten uit de configuratie-export.

**BrandMeister**

1. Log in op [BrandMeister SelfCare](https://brandmeister.network/).
2. Open *Profile settings* (je roepnaam, rechtsboven) → *API keys* → *Add*.
3. Geef hem een naam, maak hem aan en **kopieer meteen de hele sleutel**: hij is lang, en BrandMeister
   toont hem maar één keer.
4. Plak hem in de hotspot: *DMR Mode → BrandMeister Manager → API key* → **Save key**, of
   `set bmkey <key>` in de [console](console.md).

De lijst lezen werkt zonder sleutel; toevoegen, verwijderen en loskoppelen hebben hem nodig. De sleutel moet horen bij
het account dat eigenaar is van het DMR ID van de hotspot.

**TGIF**

1. Log in op [TGIF Self Care](https://tgif.network/).
2. Open *Static Talkgroups & API Tokens*, typ het exacte ID van de hotspot (met de ESSID, zoals de kaart
   het toont), voeg als je wilt een label toe en maak het token aan.
3. Kopieer het meteen: TGIF toont het maar één keer, en het werkt alleen voor dat ID. Het is niet het wachtwoord
   van de hotspot.
4. Plak het in de hotspot: *DMR Mode → TGIF Manager → API key*, of `set tgifkey <token>`.

TGIF vraagt clients niet steeds opnieuw te pollen: de hotspot leest de lijst één keer als je de pagina opent en na elke
wijziging; **Refresh** leest hem opnieuw. TGIF heeft geen API voor dynamische talkgroups: gebruik daarvoor **Disconnect
talkgroups (4000)**. De aangeboden timeslots volgen wat TGIF meldt (simplex-hotspots: TS2),
en dat geldt ook voor de limiet per timeslot.

### Op de webpagina

*DMR Mode*, onder *Talkgroups*: de statische talkgroups met **✕** om er een te verwijderen, een nummer en een
timeslot met **Add static** (standaard TS2), de dynamische talkgroups met **Drop dynamic
talkgroups** (alleen BrandMeister) en **Refresh**. Problemen worden op de kaart uitgelegd: geen sleutel, sleutel
geweigerd (401), sleutel niet toegestaan voor dit ID (403), het netwerk kent de hotspot nog niet, geen
internet.

!!! note "Welk timeslot?"
    Een simplex-hotspot werkt op TS2, dus TS2 is de standaard. Oudere BrandMeister-instellingen gebruikten TS0 voor
    simplex-hotspots: komt een statische talkgroup niet door op TS2, probeer dan TS0. **Drop dynamic
    talkgroups** wist TS0, TS1 en TS2.

### Op het scherm

Met een sleutel opgeslagen voor het huidige netwerk heeft **Druk op de knop** → *Talkgroups* één optie extra,
*Static talkgroups (BM)* (of *(TGIF)*). Die leest de lijst van het netwerk:

- de eerste regel, *+ Make TG 91 static*, maakt de talkgroup waaraan je gekoppeld bent statisch (TS2). Die
  verschijnt alleen als die talkgroup nog niet statisch is;
- draai naar een statische talkgroup en **druk**: *Remove it from the static list?* **Drukken** verwijdert hem,
  **ingedrukt houden** annuleert.

De regel onder de lijst toont *Asking the network...*, *Done* of wat er misging. De sleutel zelf
stel je in op de webpagina of in de console.

### In de console

| Commando | Wat het doet |
|---|---|
| `bm static` | De statische (en op BrandMeister de dynamische) talkgroups van de hotspot |
| `bm add <tg> [slot]` | Een statische talkgroup toevoegen (slot 2 als je niets opgeeft) |
| `bm del <tg> [slot]` | Een statische talkgroup verwijderen |
| `bm drop` | De dynamische talkgroups loskoppelen (BrandMeister) |
| `set bmkey <key>` · `set tgifkey <token>` | De sleutel opslaan; het antwoord is alleen *saved*. `set bmkey -` verwijdert hem |
| `get bmkey` · `get tgifkey` | *set* of *not set* (de sleutel wordt nooit getoond) |


## Eén talkgroup tegelijk

Zet dit aan met de schakelaar op de webpagina of met `set single 1`. Roept je portofoon een andere
talkgroup aan, dan gaat de oproep zoals gewoonlijk door; laat je de PTT los, dan koppelt de hotspot de andere los (4000)
en koppelt de nieuwe opnieuw. Zo zit je altijd alleen op de talkgroup die je het laatst hebt aangeroepen.

FreeDMR heeft hetzelfde idee ingebouwd: `SINGLE=1` in de [opties](networks.md#options-rpto).

## Commando's op afstand vanaf je portofoon { #remote-commands }

!!! tip "Op verzoek van gebruikers"
    Zoals RemoteCommand van Pi-Star: bedien de hotspot vanaf de portofoon, handig als het scherm en de
    webpagina buiten bereik zijn.

!!! warning "Nog niet in de lucht getest"
    Commando's op afstand vanaf de portofoon zijn nog niet in de lucht getest. Probeer je ze, laat ons dan weten
    hoe het ging via [Hulp](help.md).

Zet dit aan met de schakelaar **Remote commands from my radio** op de DMR-pagina van de webinterface,
of met `set rfcmd 1` in de console (standaard uit). Daarna voert een **privé-oproep** van je portofoon naar een
van deze ID's een commando uit:

| Privé-oproep naar | Wat er gebeurt |
|---|---|
| 999001 | De hotspot herstarten (3 seconden later) |
| 999002 | Het volgende opgeslagen profiel laden (het scherm toont *No profiles* als er geen is opgeslagen) |
| 999003 | Opnieuw inloggen op het DMR-netwerk |
| 999004 | Je roepnaam en het IP-adres van de hotspot in CW uitzenden op de hotspotfrequentie: luister mee op de portofoon als er geen scherm is |
| 999005 | "Eén talkgroup tegelijk" aan- of uitzetten |

Programmeer in de portofoon één privé-oproepcontact per commando. De regels:

- alleen oproepen van **je eigen DMR ID** (het ID in de instellingen van de hotspot) tellen. Andere portofoons binnen
  bereik die hetzelfde nummer aanroepen worden genegeerd, net als alles wat van het netwerk komt;
- de oproep wordt **niet naar het netwerk gestuurd** en koppelt geen talkgroup en koppelt er ook geen los;
- het scherm toont *REMOTE COMMAND* met wat er is gedaan, en het log een regel `[RFCMD]`.

## Sms en GPS vanaf je portofoon (BrandMeister) { #sms-gps }

Tekstberichten en GPS-posities van een DMR-portofoon gaan nu in beide richtingen door de hotspot, net
als bij een Pi-Star-hotspot: de datapreambules, de dataheader en de datablokken gaan naar het netwerk,
en berichten uit het netwerk (een sms voor jou) worden naar de portofoon uitgezonden. De hotspot leest
de tekst niet; het scherm toont *SMS / data* met de afzender en de bestemming, en het logboek een regel
`[DMR] SMS/data`. `stats` en `diag` tellen de dataoproepen in beide richtingen.

**Stuur een testsms.** Op BrandMeister beantwoordt de sms-dienst **262993** berichten. Schrijf op de
portofoon een tekstbericht met het woord `help`, stuur het als **privé**bericht naar ID 262993 op het
kanaal van de hotspot (TS2) en wacht een paar seconden: het antwoord, met de lijst van commando's,
komt als sms terug op de portofoon. Het sms-formaat van de portofoon moet passen bij de **Brand** die
in BrandMeister SelfCare is gekozen; komt er geen antwoord, probeer dan het andere sms-formaat van de
portofoon (op AnyTone: *Motorola*, *Hytera* of *DMR standard*). Op het BrandMeister-dashboard
(*Last Heard*) staat het bericht als een dataoproep van jouw ID naar 262993.

**GPS naar APRS.** Portofoons met GPS sturen hun positie als privé-dataoproep naar de APRS-gateway van
BrandMeister, ID **MCC + 999**: de eerste drie cijfers zijn de landcode van je BrandMeister-master
(310999 in de VS, 262999 in Duitsland, 724999 in Brazilië). Maak in de portofoon een privécontact naar
dat ID, kies het als GPS-bestemming en stel een interval in. Vul in BrandMeister SelfCare je
APRS-roepnaam, SSID, icoon en **Brand** in. Een paar minuten later staat de portofoon onder die
roepnaam op [aprs.fi](https://aprs.fi).

!!! note "Diensten van BrandMeister"
    262993 en de APRS-gateway zijn diensten van BrandMeister. Op andere netwerken gaan dataoproepen
    net zo door de hotspot, maar ze krijgen alleen antwoord waar dat netwerk de dienst aanbiedt.

## Zendtijdlimiet { #tot }

Een uitzending van je portofoon die langer duurt dan de limiet (standaard **180 seconden**) gaat niet
meer naar het netwerk tot je de PTT loslaat. Het is de `Timeout` van MMDVMHost: een portofoon met een
vastzittende PTT, of een die aan staat met de knop ingedrukt, blokkeert geen talkgroup of reflector
voor iedereen. Het werkt in elke modus (DMR, YSF, D-Star, P25, NXDN, M17 en C4FM > DMR). Gebeurt het,
dan toont het scherm *Zendtijdlimiet* en meldt het logboek het; de volgende uitzending begint weer bij
nul.

Instellen op de webpagina (**Settings → Modem Settings**, kaart *RF Settings*, veld *TX time limit*)
of in de console met `set tot 300`. `set tot 0` zet het uit. `status` toont de waarde (`tot_s`) en
hoeveel uitzendingen sinds de start zijn afgekapt (`tot_hits`).

## Favorieten

Tot 16 talkgroups met een naam, getoond op het scherm TALKGROUPS.

- Webpagina: **★ Add** naast een nummer of een item uit de catalogus, **✕** om te verwijderen.
- Console: `fav`, `fav add 91 World-wide`, `fav del 91`.

## De BrandMeister-catalogus

Open op de webpagina **Browse BrandMeister talkgroups**: de officiële lijst (zo'n 1.850
talkgroups in 155 landen) wordt door je browser rechtstreeks geladen van
`api.brandmeister.network` (het scherm houdt een eigen kopie bij, zie hierboven). Kies een land, of zoek op
naam of nummer, en druk dan op **Link** of **★**.

!!! note
    Sommige regionale talkgroups staan niet in de openbare lijst van BrandMeister. Typ dan hun nummer.
    Andere netwerken hebben geen openbare lijst: gebruik nummers en favorieten.

Wil je zien welke talkgroups nu druk zijn voordat je er een koppelt, draai dan de knop naar de pagina **BM LIVE**
([Schermen](screens.md#bm-live)) of druk op **Watch** op de dashboardkaart *Active talkgroups
(BrandMeister)*: druk op een regel (of op **Link**) om hem te koppelen.

## XLX-reflectors

Op een XLX-reflector kiest een privé-oproep naar **4001–4026** module A–Z en koppelt 4000 los;
praat daarna op TG 9, timeslot 2. `tg 4001` koppelt module A vanaf de hotspot.
