# Schermen

De zakhotspot heeft een aan/uit-schakelaar en één **draaiknop**: **draai** eraan om tussen de zes
pagina's te wisselen, **druk** om het menu te openen, **houd ingedrukt** om terug te gaan. De stipjes onderaan laten zien welke van de
zes pagina's op het scherm staat. Alle afbeeldingen hieronder zijn van een echt apparaat gemaakt met
`tools/screenshot.py`, met voorbeeldstations (`set privacy 1` en `demo`).

## Tijdens een verbinding

![Oproep](../assets/screens/tft-call.png){ width="480" }

Wie er praat (roepnaam, naam, plaats, land en vlag), de talkgroup en het tijdslot, hoelang de
verbinding al duurt, en een lijn op de wereldkaart van je hotspot naar het station. **TX** bovenaan
betekent dat de hotspot naar je portofoon uitzendt.

## In rust

![In rust](../assets/screens/tft-idle.png){ width="480" }

Het laatst gehoorde station blijft op het scherm staan, met het tijdstip waarop het werd gehoord.

## Recente verbindingen

![Recente verbindingen](../assets/screens/tft-recent.png){ width="480" }

## Netwerk

![Netwerk](../assets/screens/tft-network.png){ width="480" }

Verbindingsstatus en master, de modi die aan staan, wifi-netwerk, signaal en adres.

## Systeem

![Systeem](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

![Talkgroupmenu](../assets/screens/tft-tg-menu.png){ width="480" }

| Lijst | Kiezen | Gekoppeld |
|---|---|---|
| ![TG-lijst](../assets/screens/tft-tg-list.png) | ![Kiezen](../assets/screens/tft-choose-tg.png) | ![Gekoppeld](../assets/screens/tft-linked.png) |

Draaiknopmenu → *Talkgroups* opent een keuzescherm: *Favourites*, *All BrandMeister talkgroups* (de hele
officiële lijst, per regio), *Type a talkgroup* en *Private call*. Draai in een lijst om te bewegen en
**druk** om te koppelen; het groene stipje markeert de gekoppelde talkgroup. Alles loskoppelen: menu →
*Disconnect TG (4000)*. Elke optie, met afbeeldingen: [Talkgroups](talkgroups.md#on-the-screen-the-talkgroups-menu).

## BrandMeister live { #bm-live }

!!! tip "Op verzoek van gebruikers"
    De zesde pagina, **BM LIVE**, laat zien welke BrandMeister-talkgroups op dit moment bezet zijn, zoals
    [Hoseline](https://hose.brandmeister.network): nummer en naam van de talkgroup, wie er praat (met
    de vlag van het land van de roepnaam) en **now** zolang de verbinding in de lucht is, of hoe lang geleden de
    laatste verbinding eindigde. Lopende verbindingen staan bovenaan, daarna de meest recente; er passen zes regels op het scherm.

- **Filter**: *My country* (de standaard) toont de talkgroups van het land in je DMR ID, op basis van
  de eerste drie cijfers (204 Nederland: 204, 2041, 20412, ...). *All of BrandMeister* toont alles,
  ook wereldwijde talkgroups zoals 91. Heeft je DMR ID geen landcode, dan toont de pagina alles.
- **Druk** op de knop om te kiezen: de lijst staat stil, **draai** om te bewegen, **druk** op een regel om
  die talkgroup te koppelen (hetzelfde als koppelen vanuit het menu Talkgroups). Druk op de regel *Filter* om
  te wisselen tussen *My country* en *All of BrandMeister* (wordt bewaard). **Houd ingedrukt** om weg te gaan zonder te koppelen.
- De pagina blijft tot 10 minuten op het scherm zonder dat je de knop aanraakt. Een verbinding op je
  hotspot neemt het scherm nog steeds over, en daarna komt de pagina terug.
- De hotspot maakt **alleen verbinding met de BrandMeister Last Heard-feed zolang deze pagina op het scherm staat**
  (of de dashboardkaart meekijkt, of het consolecommando `hose` loopt) en verbreekt die een paar
  seconden nadat je weggaat, zodat hij nooit concurreert met je DMR-audio. Terwijl het scherm slaapt
  maakt hij geen verbinding.
- Op andere netwerken (TGIF, FreeDMR, ...) zegt de pagina alleen *BrandMeister only*. Als de feed niet
  antwoordt, toont hij *Feed unavailable* en blijft hij het opnieuw proberen.
- Het webdashboard heeft dezelfde lijst in de kaart **Active talkgroups (BrandMeister)**: druk op
  **Watch** (hij maakt alleen verbinding zolang Watch aan staat en het tabblad zichtbaar is), kies het filter en
  **Link** een talkgroup.

## Draaiknopmenu

| Menu | Tijdens of na een verbinding |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu met Link TG](../assets/screens/tft-menu-heard.png) |

| Item | Wat het doet |
|---|---|
| Mode: *DMR* | De actieve spraakmodus: DMR, YSF, D-Star, P25, NXDN of Off. Druk op een modus om meteen te wisselen, zonder herstart (zie [Netwerken](networks.md#ysf-system-fusion)). Alleen de modi die deze firmware ondersteunt staan erin |
| YSF reflectors | Alleen als YSF de actieve modus is (dan staat het bovenaan): favorieten, per land, alles op naam, een nummer intypen, de gekoppelde aan favorieten toevoegen of eruit halen, ontkoppelen. Zolang YSF actief is, zijn de talkgroup-items verborgen |
| D-Star reflectors | Alleen als D-Star de actieve modus is (dan staat het bovenaan): favorieten, XLX / DCS, XRF, een XLX-nummer intypen, dan draaien naar de moduleletter en drukken; de gekoppelde aan favorieten toevoegen of eruit halen, ontkoppelen. Zolang D-Star actief is, zijn de talkgroup-items verborgen |
| P25 talkgroups / NXDN talkgroups | Alleen als P25 of NXDN de actieve modus is (dan staat het bovenaan): favorieten, alle talkgroups, een talkgroupnummer intypen, de gekoppelde aan favorieten toevoegen of eruit halen, ontkoppelen. Het reflectornummer is de talkgroup (zie [Netwerken](networks.md#p25)) |
| Link TG *n* (*callsign*) | Verschijnt als een station praat (of net praatte) op een talkgroup waaraan je niet gekoppeld bent: één druk koppelt hem. Tijdens een verbinding opent het menu op dit item |
| Talkgroups | Favorieten, elke BrandMeister-talkgroup per regio, een nummer intypen, of een privé-oproep (zie [Talkgroups](talkgroups.md)) |
| Cancel private call *callsign* | Verschijnt alleen als de privé-oproepmodus aan staat: beëindigt die |
| Disconnect TG (4000) | Verbreekt de dynamische talkgroups (toont de gekoppelde, bv. *Disconnect TG 204*) |
| Wi-Fi networks | Je bewaarde netwerken met hun signaal; druk op een netwerk om ernaar over te schakelen, of zoek een nieuw netwerk en typ het wachtwoord in met de knop |
| Web page (QR code) | Toont een QR-code: richt de camera van je telefoon erop om het dashboard te openen |
| Today | Verbindingen, zendtijd en drukste talkgroups sinds middernacht |
| Radio setup | Wat je in je portofoon moet programmeren: frequentie, color code, tijdslot, ID |
| Profiles | Je bewaarde netwerk-/radioprofielen, het actieve met een groen stipje: druk op een profiel om het te laden en opnieuw te verbinden zonder herstart; de laatste regel bewaart de huidige instellingen als nieuw profiel. Als er geen zijn, staat er hoe je er een maakt (zie [Netwerken](networks.md#profiles)) |
| Calibrate | De modemfrequentie fijn afstemmen op de BER van de uitzendingen van je portofoon (zie [Kalibreren](#calibrate)) |
| Brightness | hoog, midden, laag (wordt bewaard) |
| Screen off | Achtergrondverlichting uit; draai of druk op de knop om hem te wekken |
| Screen timeout | nooit, 1, 5, 15 of 30 minuten zonder gebruik (wordt bewaard) |
| Battery saver | Op de accu wordt helderheid *hoog* teruggezet naar *midden* (wordt bewaard, standaard aan) |
| Statistics | Anonieme gebruiksping aan of uit (standaard aan). Uit wist het record van deze hotspot op de server. Zie [Telemetrie en privacy](privacy.md) |
| Show on map | Alleen met Statistics aan: je roepnaam op de [communitykaart](map.md), locatie afgerond op ongeveer 10 km (standaard uit) |
| Rotate screen | Het beeld 180° draaien (wordt bewaard) |
| Language | De schermtaal: English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Elke druk gaat naar de volgende (wordt bewaard) |
| Send CW ID | Je roepnaam in morse op de frequentie van de hotspot |
| Firmware update | Zoekt naar een nieuwe release en installeert die (zie [Updaten](update.md)). Er staat *Firmware update: vX ready* als er een klaarstaat |
| Credits | De versie, wie de firmware maakte, en het eerbetoon aan Gustavo, PU4BLA (zie [Credits](#credits)) |
| Restart hotspot | Twee keer drukken om te bevestigen |
| Back | Het menu sluiten (of de knop ingedrukt houden) |

Het menu scrolt; de balk rechts laat zien waar je bent. Het opent op het item dat je het laatst gebruikte en
sluit vanzelf na 15 seconden zonder gebruik (de pagina's hieronder na 60 seconden).

## Schermtaal

!!! tip "Op verzoek van gebruikers"
    Het scherm spreekt Engels, Spaans, Portugees, Italiaans, Frans, Japans, Nederlands en vereenvoudigd Chinees. Open het menu, ga naar
    **Language** en druk op de knop tot het menu in de taal staat die je wilt; die verandert meteen en
    blijft na een herstart behouden. Het item eindigt altijd op *(Language)* in het Engels, zodat je het
    ook kunt vinden op een scherm dat je niet kunt lezen. Vanaf de seriële console: `set lang nl` (`en`, `es`, `pt`, `it`,
    `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

Zolang je geen taal kiest, volgt het scherm de taal van de browser die je bij de eerste configuratie gebruikte (de webpagina geeft die eenmalig door aan de hotspot); na elke keuze via de knop of de console blijft het zoals jij het instelde.

## Eigen opstartscherm { #custom-boot-screen }

!!! tip "Op verzoek van gebruikers"
    Zet je eigen afbeelding of roepnaam op het opstartscherm, rechtstreeks vanuit de webinterface: **Settings →
    Hardware Settings**, kaart **Boot screen** (alleen boards met een scherm).

| Op de webpagina | Op de hotspot |
|---|---|
| ![Kaart Boot screen](../assets/screens/web/bootlogo.png) | ![Eigen opstartscherm](../assets/screens/tft-bootlogo.png) |

- **Afbeelding**: kies een PNG-, JPG-, GIF- of WebP-bestand. Het wordt in het scherm gepast met een achtergrondkleur
  (overgenomen uit de linkerbovenhoek van de afbeelding, die je kunt wijzigen); *crop to fill* vult in plaats daarvan
  het hele vlak.
- **Tekst**: een roepnaam (tot 16 tekens) en een optionele kleinere tweede regel, met tekst- en
  achtergrondkleur. De tekst wordt zo groot gemaakt als past.

De voorbeeldweergave toont precies wat het scherm zal tonen, met de strook onderaan: de versie en
de credits van de auteurs blijven daar altijd staan. **Save to hotspot** slaat het op en de hotspot toont het
meteen 3 seconden, en daarna bij elke start. **Back to the default** verwijdert het (ook `bootlogo reset`
op de seriële console).

## QR-code van de webpagina

![QR-code](../assets/screens/tft-qr.png){ width="480" }

Geen IP-adres intypen: open het menu, kies *Web page (QR code)* en richt de camera van je telefoon op het
scherm. Staat de hotspot in zijn eigen access point (eerste configuratie), maak dan eerst verbinding met zijn wifi.

## Wifi-netwerken { #wi-fi-networks }

![Wifi-netwerken](../assets/screens/tft-wifi.png){ width="480" }

De netwerken die op de hotspot zijn bewaard (tot 6), het netwerk dat in gebruik is groen gemarkeerd, en het signaal van elk
netwerk binnen bereik (*not seen* als het niet in de buurt is). Draai om te kiezen en **druk** om de opties van het netwerk te openen:

- **Connect**: de hotspot maakt verbinding met dat netwerk en toont het resultaat. Antwoordt het niet, dan
  probeert hij weer alle bewaarde netwerken, zoals bij het aanzetten.
- **Forget this network**: wist de naam en het wachtwoord van de hotspot. Druk één keer, de regel wordt
  rood met *Push again to forget*, en druk nog eens om te bevestigen. Is het het netwerk dat in gebruik is, dan
  verlaat de hotspot het en zoekt hij een ander bewaard netwerk.
- **Back**, of de knop ingedrukt houden, gaat terug naar de lijst.

### Met de knop verbinden met een nieuw netwerk

!!! tip "Op verzoek van gebruikers"
    Toegevoegd in v2026.12.07.1 op verzoek van gebruikers: verbind met een nieuw wifi-netwerk met alleen de knop, zonder
    telefoon of computer.

De laatste regel van de lijst, *Search for networks...*, zoekt naar de netwerken binnen bereik.

| Netwerken binnen bereik | Wachtwoordtoetsenbord |
|---|---|
| ![Netwerken binnen bereik](../assets/screens/tft-wifi-scan.png) | ![Wachtwoordtoetsenbord](../assets/screens/tft-wifi-keyboard.png) |
| **Verbinden** | **Verkeerd wachtwoord** |
| ![Verbinden](../assets/screens/tft-wifi-joining.png) | ![Verkeerd wachtwoord](../assets/screens/tft-wifi-wrong.png) |

1. Druk op *Search for networks...*. Na een paar seconden toont de lijst de netwerken binnen bereik,
   sterkste eerst: het netwerk in gebruik (*in use*), de al bewaarde (*saved*), open netwerken (*open*),
   een slotje bij die met een wachtwoord en het signaal in dBm. *Search again*, onderaan, zoekt opnieuw.
2. Druk op een netwerk. Een bewaard netwerk verbindt meteen, en bij een netwerk met wachtwoord opent een toetsenbord. Een
   open netwerk (zonder wachtwoord) vraagt **twee drukken**: de eerste markeert het alleen met *again?*, zodat je met één
   druk te veel niet op iemands open netwerk belandt.
3. **Draai** op het toetsenbord om van toets naar toets te gaan (na de laatste toets begint het weer bij
   de eerste) en **druk** om de toets te typen. Onderste rij: `ABC`/`abc` hoofd- of kleine letters, `#+=` symbolen,
   `space`, `del` wist het laatste teken, `hide`/`show` verbergt het wachtwoord, `OK` maakt verbinding. Een
   wifi-wachtwoord heeft minstens 8 tekens.
4. Tijdens het verbinden toont het scherm *Connecting to ...*. Lukt het, dan wordt het netwerk **bewaard**
   in een vrije plek (dezelfde plek als die naam al bewaard is; zijn alle 6 plekken bezet, dan wordt de laatste
   die niet de standaard is en niet in gebruik vervangen) en gaat de hotspot ermee verder,
   inclusief het DMR-netwerk. Lukt het niet, dan komt het toetsenbord terug met wat je typte, klaar om te verbeteren,
   en de reden: *check the password* (wachtwoord geweigerd), *network not found* (buiten bereik of
   alleen 5 GHz), *got no IP* (verbonden, maar het netwerk gaf geen adres) of *no answer* (het
   netwerk antwoordde niet). De hotspot wacht tot 30 s, en tot 45 s als hij al verbonden is en alleen
   het adres nog ontbreekt: een telefoonhotspot, vooral van een iPhone, wordt traag wakker. Zet op een iPhone
   *Maximize Compatibility* aan en houd het scherm Persoonlijke hotspot open tijdens het verbinden.

**Ingedrukt houden** gaat één stap terug: toetsenbord, lijst met netwerken, bewaarde netwerken, menu. Netwerken kun je
ook nog steeds toevoegen via de webpagina, de console of de [installer](web-installer.md).

## Vandaag

![Vandaag](../assets/screens/tft-today.png){ width="480" }

Sinds lokale middernacht: aantal verbindingen (en hoeveel er van je eigen portofoon kwamen), zendtijd, de langste
verbinding en de drukste talkgroups. Dezelfde gegevens op de console: `today`.

## Radio-instellingen

![Radio-instellingen](../assets/screens/tft-radio.png){ width="480" }

Alles wat het kanaal van je portofoon nodig heeft, in grote letters: frequentie, color code, tijdslot, een
talkgroup om mee te beginnen en je DMR ID. Handig als je een portofoon programmeert terwijl je niet thuis bent.

## Kalibreren { #calibrate }

!!! tip "Op verzoek van gebruikers"
    Zoals de kalibratie in Pi-Star (MMDVMCal), maar met de draaiknop, zonder computer.

!!! warning "Nog niet in de lucht getest"
    Het scherm Calibrate werkt, maar kalibreren op de BER van een echte portofoon is nog niet in de
    lucht getest. Probeer je het, laat ons dan bij [Hulp](help.md) weten hoe het ging.

Een goedkope MMDVM_HS-modem zit vaak een paar honderd Hz naast de frequentie. De hotspot decodeert je
portofoon nog wel, maar met fouten: haperende of robotachtige audio op het netwerk, `RS FAILED` in de log.
**Druk op de knop** en kies *Calibrate*:

- het grote getal links is de **RX-offset** in Hz; rechts de **BER** (bit error
  rate) van de uitzending van je portofoon, live terwijl je praat en daarna bewaard: groen onder 1 %,
  geel onder 3 %, rood daarboven;
- **druk de PTT van je portofoon in** en praat een paar seconden. Elke talkgroup is goed: zolang dit scherm
  open is, wordt er niets naar het netwerk gestuurd;
- **draai** aan de knop om de offset met 25 Hz te verschuiven (snel draaien verschuift 100 Hz). De modem krijgt de
  nieuwe waarde zodra je de PTT loslaat, zonder herstart (intussen staat er *applying after this call...*);
- druk opnieuw de PTT in en vergelijk. Elke uitzending voegt een regel toe aan de historie eronder (offset en BER,
  nieuwste eerst);
- **drukken** bewaart de offset met de laagste BER; **ingedrukt houden** gaat weg en zet de oude waarden terug.

De TX-offset verschuift evenveel mee (*(follows RX)* op het scherm), omdat RX en TX op deze modems hetzelfde
kristal delen. Alleen RX kalibreren: `set caltx 0` op de console. De offsets staan
ook op de webpagina (*Modem Settings*, *RF Settings*, met de BER van de laatste verbinding) en op de
console: `calib`, `set rxoffset -150`.

Een goed resultaat is een BER onder 1 %. Komt hij nooit onder 3 %, controleer dan de afstand, de color code
en de antenne voordat je verder gaat dan ongeveer 2 kHz naar boven of beneden.

## Firmware-update

![Firmware-update](../assets/screens/tft-update.png){ width="480" }

Bij het openen van de pagina wordt op GitHub naar de nieuwste release gezocht. Is er een nieuwere, druk dan één keer om
te activeren en nog een keer om te installeren; de voortgang staat op het scherm en de hotspot herstart vanzelf. Zie
[Updaten](update.md).

## Credits

![Credits](../assets/screens/tft-credits.png){ width="480" }

Menu → *Credits*: de versie, de originele firmware van PD2EMC & PD8JO, de modemfirmware van
CA6JAU, de Community Edition van PU2TQF, en het eerbetoon aan Gustavo, PU4BLA (Silent Key 2024). Zie
[Ter nagedachtenis aan PU4BLA](in-memory.md).

### Waar je de versie ziet

De versie (bijvoorbeeld *v2026.12.07.3*) staat in grote letters op het opstartscherm, linksonder
in de menu's en lijsten, in *Credits*, in de voettekst van de webpagina, en via `version` op de
seriële console. Vermeld hem als je een probleem meldt.

## Webinterface

![Dashboard](../assets/screens/web/dashboard.png)

*Dashboard*: het live scherm van de hotspot met dezelfde bediening als de draaiknop, de laatste verbindingen en de status van elke modus en dienst.

![DMR-pagina](../assets/screens/web/dmr.png)

*DMR Mode*: netwerk, poort, wachtwoord (na het opslaan nooit meer getoond), reservemaster, opties,
en de kaart **Talkgroups** met favorieten, de BrandMeister-catalogus, de knop om los te koppelen en
"one talkgroup at a time".

### Talen

![Firmwarepagina in het Japans](../assets/screens/web/firmware-ja.png)

De webinterface spreekt Engels, Spaans, Portugees, Italiaans, Frans, Japans, Nederlands en vereenvoudigd Chinees. Hij volgt de
taal van de browser; de keuzelijst rechtsboven (EN, ES, PT, IT, FR, JA, NL, ZH) verandert hem, en de keuze
blijft bewaard in die browser.

### Live { #live }

!!! tip "Op verzoek van gebruikers"
    Een schermvullende pagina die op een wereldkaart laat zien wie er praat. Gebruik hem op een tablet of telefoon naast
    de portofoon, een tv aan de muur of een livestream (OBS).

![Live tijdens een verbinding](../assets/screens/web/live-call.png)

Open `http://<hotspot>/live`, *Live* in het menu, of *⛶ Live* op de kaart *On Air* van het dashboard.
Tijdens een verbinding:

- vertrekt er een lijn uit het land van de beller die langs de kortste weg over de
  aardbol je station bereikt, en zoomt de kaart in om beide uiteinden te tonen;
- toont de kaart de roepnaam met vlag, naam, plaats, provincie/staat en land, de talkgroup en zijn naam,
  het slot, de duur, de geschatte afstand tot jou (van het midden van het land van de beller tot
  je locatorvak, ook boven de boog geschreven), en de talker alias als de portofoon er een stuurt;
- is een verbinding van je eigen portofoon (*RF*) groen, en zoomt de kaart in op jouw omgeving.

Als er niemand praat, toont de kaart de wereld met jouw station in het midden, een stip voor elk land van de
laatst gehoorde stations, en rechts de lijst met de zendtijd van elk station (⏱). De bovenbalk toont je roepnaam, locatorvak,
modus, netwerk en hoeveel verbindingen en minuten audio er vandaag waren.

![Live in rust](../assets/screens/web/live-idle.png)

**Privacy:** de pagina toont nooit je exacte positie, alleen het locatorvak van 4 tekens (ongeveer
100 × 200 km). Bellers verschijnen in het midden van hun land. Wil je zelfs het vak verbergen, voeg dan `?hideme` toe.

**Licht:** de kaart, het script en de opmaak blijven in de browsercache (ongeveer 15 KB gecomprimeerd, één keer
gedownload). Daarna haalt de pagina alleen een JSON van minder dan 1 KB op: elke 1,5 s tijdens een verbinding, elke 3 s in
rust, en niets zolang het tabblad verborgen is. De hotspot bouwt die JSON hooguit elke 0,7 s, dus
meerdere open schermen kosten evenveel als één. Animaties gebruiken alleen wat de browser versnelt, en
stoppen als het systeem *beweging verminderen* aan heeft staan.

| Adres | Waarvoor |
|---|---|
| `/live` | Kaart, kaart van de beller en lijst (tv, tablet) |
| `/live?view=map` | Zonder de lijst |
| `/live?view=card` | Alleen de kaart van de beller, venstervullend (browserbron in OBS) |
| `/live?view=card&bg=clear` | Hetzelfde met een transparante achtergrond, over de camera heen |
| `/live?hideme` | Zonder jouw positie op de kaart |

De knop ♫ speelt twee korte piepjes als een verbinding begint (standaard uit; de keuze blijft bewaard in de
browser). ⛶ schakelt naar volledig scherm, en het scherm blijft aan zolang de pagina open is, waar de
browser dat toestaat. Staand staat de kaart in een band bovenaan en de lijst eronder. Hij gebruikt
dezelfde login als de andere pagina's.

<img src="../../assets/screens/web/live-phone.png" alt="Live op een telefoon" width="260">

!!! tip "In een livestream met OBS"
    Voeg een *Browser Source* toe met `http://<hotspot>/live?view=card&bg=clear`, breedte 1280 en hoogte
    320, en zet hem in een hoek van de scène. De tekst volgt de grootte van de bron. Staat de web-
    login aan, log dan één keer in via de knop *Interact* van de bron.

![Kaart voor OBS](../assets/screens/web/live-obs.png)

## Je eigen schermafbeeldingen

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
