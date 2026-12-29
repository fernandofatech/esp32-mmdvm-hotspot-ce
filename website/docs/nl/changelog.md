# Wijzigingen

Versienummers volgen de datum van de oorspronkelijke firmware (`YYYYMMDD`); de releases van deze
editie krijgen op GitHub de tag `vYYYY.MM.DD`.

## Community Edition, v2026.12.29.1 (december 2026): scherp Chinees, eerlijkere pagerwachtrij, meer vrij geheugen

- **Nieuw:** vereenvoudigd Chinees op het scherm gebruikt een 12×12-lettertype, veel beter leesbaar (gevraagd in [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). Meer teksten nagekeken door [@snjesus](https://github.com/snjesus).
- **Nieuw:** pagerberichten die je zelf stuurt gaan voor op die van DAPNET, en een nieuwere DAPNET-tijd vervangt de oude die nog wacht. Uit de oorspronkelijke firmware, door PD2EMC.
- **Verbeterd:** klok, led, DAPNET, Telegram en het zoeken naar het mesh gebruiken het extra geheugen (PSRAM). Zo blijft er meer intern geheugen over voor wifi en de webpagina's. De led-taak had bijna geen geheugen meer. Door PD2EMC.
- **Verbeterd:** met twee mesh-coördinators in de buurt blijft de hotspot bij één en wisselt hij pas als die stil is. Door PD2EMC.
- **Gewijzigd:** DMR > C4FM vult de radiovelden in die een Yaesu verwacht, net als YSF2DMR. Bedoeld voor de roepnaam op het scherm van de radio ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)); nog niet bevestigd op een Yaesu.

## Community Edition, v2026.12.28.3 (december 2026): de draaiknop werkt met elke voorinstelling

- **Opgelost:** op de T-Display-S3-zakhotspot zette de keuze *LilyGO T-Display-S3 + JumboSPOT* bij het instellen de draaiknop uit: indrukken werkte, draaien niet, en de pagina *Hardware* meldde *Rotary encoder: none*. Na de update werkt hij weer, zonder iets in te stellen. Gemeld door llbxl.

## Community Edition, v2026.12.28.2 (december 2026): alles in het Chinees

- **Nieuw:** het scherm spreekt vereenvoudigd Chinees (menu, **Taal**, of `set lang zh` in de console). De webpagina's hadden het al sinds de vorige versie.
- **Nieuw:** deze site en de hele handleiding in vereenvoudigd Chinees. De startpagina opent bij het eerste bezoek in de taal van je browser; in het Engels als we jouw taal niet hebben.

## Community Edition, v2026.12.28.1 (december 2026): geen herstartlus meer, webpagina's in het Chinees

- **Nieuw:** webpagina's in vereenvoudigd Chinees: kies **ZH** in het taalmenu. Vertaald door BD4TWO.
- **Opgelost:** de hotspot kon herstarten, soms bij elke start, als het netwerk opkwam of wijzigde terwijl een naam werd opgezocht. Gemeld door M7GLB.
- **Opgelost:** na het uitschakelen met een lege accu kon een hotspot met scherm donker en zonder modem wakker worden tot de stroom eraf ging. Door PD2EMC.
- **Opgelost:** in lijsten met meer dan 200 regels sprong de knop tien regels per klik. Eén klik is weer één regel; draai snel om er tien te springen. Door PD2EMC.
- **Opgelost:** Manitoba, Alberta en Brits-Columbia verzetten de klok niet meer. **Woon je daar, kies dan je tijdzone opnieuw op de pagina Network.** Door PD2EMC.

## Community Edition, v2026.12.27.2 (december 2026): pagerfixes, webpagina loopt niet meer vast via USB

- **Opgelost:** de webpagina kon vastlopen bij het versturen van een pagerbericht (POCSAG) terwijl de hotspot via USB aan een computer hing en niets de poort uitlas.
- **Opgelost:** lange berichten werden afgekapt. Een bericht gebruikt nu zoveel blokken als nodig, tot 80 tekens; eerst was er bij sommige pagernummers maar plaats voor 2.
- **Opgelost:** numerieke berichten konden extra nullen aan het eind tonen. `U`, `*`, `(` en `)` kunnen nu ook.
- **Opgelost:** het pagernummer (RIC) loopt van 1 tot 2097151, en de pagina vermeldt dat nu. Ze stelde het 7-cijferige DMR ID voor, een nummer dat geen pager kan hebben. **Gebruikte je je DMR ID, vul dan het nummer in dat in je pager staat.**
- **Opgelost:** na een bericht krijgt de actieve modus zijn eigen niveaus en wachttijd terug. Die bleven op de standaardwaarden tot de volgende moduswissel.
- **Opgelost:** een bericht wacht in elke modus op het einde van de oproep: 3 s na een netwerkoproep, 10 s na je eigen radio. Op een talkgroup die nooit pauzeert gaat het na 60 s in de eerste korte pauze uit. Idee van PD2EMC.
- **Opgelost:** DAPNET merkt een stil weggevallen verbinding op en verbindt opnieuw, en een regeleinde in een bericht maakt de lijst niet meer stuk.
- **Opgelost:** met het setup-netwerk aan werd een onbekend adres vanaf je thuisnetwerk naar 192.168.4.1 gestuurd.
- **Gewijzigd:** UniversalMesh bijgewerkt naar de versie van de originele firmware. Werkt samen met hotspots op de vorige versie.

## Community Edition, v2026.12.27.1 (december 2026): modem bij inschakelen, statische talkgroups op simplex

- **Opgelost:** op het commerciële bord met 1,9"-TFT kon het scherm na het inschakelen GEEN MODEM tonen. GPIO 15 wekt de modem en voedt ook het scherm, en zweefde tijdens de reset van de modem. De lijnen starten nu vóór de reset, de configuratie wordt pas verstuurd als de modem antwoordt (hooguit 12 s) en een modem die na 4 s nog stil is krijgt een tweede reset. Intussen toont het scherm OPSTARTEN. Gevonden en opgelost door PD2EMC.
- **Opgelost:** statische talkgroups op een simplex hotspot op BrandMeister. Ze geven alleen verkeer door op slot 0, dus de DMR-pagina biedt eerst **TS0** aan en markeert een statische op TS1/TS2 als niet gebruikt, en het knopmenu gebruikt TS0. Staat die van jou op TS2, verwijder hem dan en voeg hem toe op TS0. Gevonden door PD2EMC.
- **Opgelost:** lijsten (reflectors, talkgroups, servers) konden midden in een oproep worden gedownload in plaats van te wachten op een stille radio, door een timerfout.
- **Opgelost:** de UniversalMesh-taak heeft twee keer zoveel geheugen (8 KB), na een crash in de originele firmware, en wacht tot 20 s op Wi-Fi. Door PD2EMC.

## Community Edition, v2026.12.22.2 (december 2026): modem gevonden bij opstarten op batterij

- **Opgelost:** op een hotspot op batterij werd het modem bij het opstarten soms niet herkend (versie "Unknown"), vooral als de wifi meteen verbond. De vijf versievragen aan het modem liepen nooit door een verkeerde voorwaarde, waardoor de detectie van één poging afhing. Nu lopen ze wel, start de wifi pas als het modem klaar is met opstarten (ongeveer 4 s, hooguit 10 s) en wordt een modem dat antwoordt zonder versie nog een paar keer opnieuw gestart. Op verzoek van gebruikers (#63).

## Community Edition, v2026.12.22.1 (december 2026): Chinese pagers op POCSAG

- **Nieuw:** optie **Codering voor Chinese pagers (YD/T 1053)** in de POCSAG-configuratiekaart, standaard uit. Aan zet elke alfanumerieke page die de hotspot uitzendt (DAPNET, testbericht, `/api/send-pocsag`) om naar de Chinese standaard: ASCII-stukken krijgen SI (0x0F) ervoor, Chinese stukken SO (0x0E) plus GB2312 zonder het hoogste bit, en `?` vervangt wat GB2312 niet kent. Berichten die al gecodeerd zijn (beginnend met 0x0E of 0x0F) gaan ongewijzigd. Gevraagd en op een echte pager getest door BD4TWO (#60).

## Community Edition, v2026.12.20.1 (december 2026): geluid in de speler, luisteren in VLC, de setup kiest de modus

- **Nieuw:** de webspeler heeft een menu **Geluid**: *Vlak*, *Radiostem* (300 tot 3000 Hz, minder brom en ruis), *Helder* (iets meer presence, goed met oordopjes) en *Aangepast*, vier schuiven van ±12 dB (Laag, Mid, Presence, Hoog), bewaard in de browser. Onder de beller toont een **waterval** van 0 tot 4 kHz wat je hoort; klik voor balken of uit. De beller verschijnt als "nu aan het spelen" op het vergrendelscherm, in de meldingen en op het scherm van auto of headset. Van PD2EMC, overgenomen uit de originele firmware.
- **Nieuw:** **luisteren in VLC** met `tools/hotspot-listen` (Node.js 18 of nieuwer, niets te installeren): speelt de hotspot als WAV-stream op `http://localhost:8000/`, met de beller als titel. In deze editie logt het in met de weblogin en blijft de browser ingelogd. Van PD2EMC.
- **Nieuw:** de setup vraagt **je radio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) en **waar je wilt praten** (DMR-talkgroups of een reflector) en maakt dat de actieve modus, crossmodi inbegrepen; paren die een vocoder nodig hebben zijn grijs. Vroeger liet de setup altijd DMR op BrandMeister staan. De BrandMeister Edition blijft alleen DMR. Van PD2EMC.
- **Verbeterd:** de kaart **Modi** op de startpagina toont bovenaan de actieve modus met zijn status en de andere modi als knoppen, gegroepeerd per radio; de lijst Actieve modus is net zo gegroepeerd. Van PD2EMC.
- **Verbeterd:** een verloren DMR-netwerkpakket is een korte pauze in de webspeler, zoals op de radio, in plaats van een sprong. Van PD2EMC.
- **Gewijzigd:** UniversalMesh van PD8JO is nu **v2.0.0-beta.5**, opgehaald bij het bouwen in plaats van de oude v1-kopie. De mesh gebruikt PSRAM en de hotspot meldt zich aan met zijn roepnaam. v1 en v2 delen geen mesh: werk alle hotspots en ontvangers van een relay bij. Port van upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (december 2026): nog drie crossmodes, praten vanuit de speler

- **Nieuw:** praten vanuit de webspeler in **M17**. Gekoppeld aan een reflector toont de speler *Ingedrukt houden om te praten*: de browser neemt je microfoon op, codeert Codec 2 en de hotspot stuurt het naar de reflector als oproep van je roepnaam, alleen via het netwerk (niets op RF). Houd de knop ingedrukt, tik om te beginnen en te stoppen, de spatiebalk of de play/pauze-knop van je headset. Browsers openen de microfoon alleen op veilige pagina's: gebruik HTTPS (een reverse proxy) of sta het adres toe in Chrome. De hotspot kan geen Bluetooth-headset koppelen (de ESP32-S3 heeft geen klassieke Bluetooth); koppel hem met de telefoon. DMR wacht op toestemming voor de encoder. Zie [Spraakmodi](voice-modes.md#talk).
- **Opgelost:** op borden zonder OLED (T-Display-S3 en de andere TFT-borden) crashte de herstart na een firmware-update via de webpagina eerst (reset reason panic, core dump). De nieuwe firmware stond er al op; nu is de herstart schoon. Ook naar de originele firmware gestuurd.
- **Nieuw:** drie crossmodes van PD2EMC, overgenomen uit de originele firmware: **DMR naar YSF** (een DMR-radio op een YSF-reflector), **NXDN naar DMR** (een NXDN-radio op een DMR-talkgroup) en **DMR naar NXDN** (een DMR-radio op een NXDN-reflector). Net als C4FM naar DMR verplaatsen ze de AMBE+2-spraakbits zonder vocoder. Hun geheugen komt uit het PSRAM als de mode voor het eerst start. Niet in de BrandMeister Edition; in deze editie nog niet in de lucht getest. Zie [Crossmode](crossmode.md).
- **Nieuw:** het webmenu heeft een submenu **Crossmodes** met de vier crossmodes (C4FM naar DMR is daarheen verhuisd vanuit *Modes*). Het dashboard, het scherm en de console kennen de nieuwe modes; de modelijst op het scherm scrolt als hij langer is dan het scherm. Port van upstream (PD2EMC).
- **Verbeterd:** de pagina C4FM naar DMR toont *Standby* als de mode uit staat, wat er nu gebeurt en de hele lijst van BrandMeister-talkgroups met een knop *Use*. De buffers staan nu ook in het PSRAM, en de webspeler hoort beide richtingen. Port van upstream (PD2EMC).
- **Verbeterd:** op een drukke frequentie konden de reflectorlijsten minutenlang op "Laden..." blijven staan, omdat een download wachtte op 5 s stilte op de radio. Op borden met PSRAM gaat een download die 60 s heeft gewacht nu tijdens het gesprek door (het geheugen wordt nog steeds gecontroleerd). Idee van upstream (PD2EMC).
- **Verbeterd:** de routes van de webserver staan in het PSRAM, zodat er meer intern geheugen overblijft voor Wi-Fi en de netwerkaudio. Port van upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (december 2026): DMR, YSF DN en NXDN in de speler in de browser

- **Nieuw:** de speler in de browser speelt nu ook **DMR**, **YSF normale modus (DN)** en **NXDN**: alle zeven spraakmodi van de hotspot zijn in de browser te horen. DMR werkt vanaf je radio en vanaf het netwerk; versleutelde gesprekken worden overgeslagen. YSF DN- en NXDN-spraak wordt op de hotspot omgezet naar DMR-frames (met de C4FM-naar-DMR- en NXDN-code van deze editie), zodat één decoder alle drie speelt. Door PD2EMC, overgenomen uit de originele firmware.
- **Nieuw:** de AMBE+2-decoder is **dmr-vocoder** van Junqiang Shi VA3BPF (OpenDMR), gebruikt met zijn schriftelijke toestemming voor radioamateurs, die ook deze Community Edition dekt. Commercieel gebruik van dat deel, ook hardware die met deze firmware wordt verkocht, vraagt zijn aparte toestemming; er worden geen octrooirechten verleend (AMBE+2 is technologie van DVSI). Bedankt, Junqiang! Details op de pagina Licentie en in THIRD_PARTY_NOTICES.md.
- **Verbeterd:** een browser of hotspot die nog een oude decoder heeft (de cache van GitHub kan het oude bestand na een versie nog uren leveren) slaat die over en vervangt de kopie op de hotspot door de volledige. De decoder is nu ongeveer 200 KB. Port van upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (december 2026): speler in de browser, P25/NXDN-gesprekken in één stuk, Hoseline-link

- **Nieuw:** speler in de browser. De knop 🔊 in de bovenbalk opent een venstertje dat het gesprek dat via de hotspot gaat in de browser afspeelt: **M17**, **P25**, **D-Star** en **YSF brede modus (VW)**. De hotspot geeft alleen de gecodeerde spraak door; de browser decodeert die (WebAssembly), ongeveer een halve seconde later. Automatisch volume brengt zachte en luide stations op hetzelfde niveau. De decoder (ongeveer 170 KB) blijft na het eerste gebruik op de hotspot; tot dan komt hij van GitHub. DMR en YSF DN (AMBE+2) hebben nog geen geluid. Gemaakt door PD2EMC, overgenomen uit de originele firmware.
- **Opgelost:** P25- en NXDN-gesprekken van een reflector kwamen in stukjes aan. De netwerkbewaking vergeleek een oudere tijd met die van het net gelezen pakket, de rekensom liep over en het gesprek "verliep" na bijna elk pakket. Hetzelfde patroon zat in C4FM naar DMR en is ook opgelost. Radiogesprekken verlopen in geen enkele modus meer per ongeluk. Gevonden en opgelost door PD2EMC.
- **Opgelost:** een opgeslagen netwerk kiezen op het scherm terwijl de hotspot in de instelmodus stond, kon hem herstarten (de netwerkzoektocht en het verbinden gebruikten tegelijk de Wi-Fi). Port van upstream (PD2EMC).
- **Nieuw:** de Live-pagina toont **Luister op Hoseline** tijdens een BrandMeister-groepsgesprek (TG 91 en hoger): dat opent BrandMeisters Hoseline voor die talkgroup. Idee van PD2EMC.
- **Verbeterd:** de startpagina en het browsertabblad laten zien welke hotspot het is: roepnaam, ESSID en locatie (bijvoorbeeld `PU2TQF (02) - Shack`) in plaats van de netwerknaam, die overal gelijk was. Port van upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (december 2026): talkgroupnamen, SD-kaart formatteren, geen herstart bij opnieuw verbinden

- **Opgelost:** de hotspot kon herstarten (reden "panic") tijdens het opnieuw verbinden met het DMR-netwerk, als de kloksynchronisatie op hetzelfde moment haar server opzocht. De naamopzoeking van Arduino wiste de DNS-cache vanuit de DMR-taak zonder de vergrendeling van de netwerkstack; de firmware zoekt namen nu op een manier op die vanuit elke taak veilig is. Gevonden in een core dump van de CE-hotspot.
- **Opgelost:** het einde van een netwerkgesprek kon wegvallen: TX STOP ging naar de modem terwijl die nog spraak in de wachtrij had. Nu wacht hij tot de modem de wachtrij heeft afgespeeld (hooguit 5 s). De reset bij een vastgelopen modem werkt ook als de modem vanaf het begin van een gesprek niets aanneemt. Port van upstream (PD2EMC).
- **Nieuw:** de gesprekkenlijst op de startpagina toont de BrandMeister-naam van de talkgroup naast het nummer (volledige naam bij aanwijzen). Port van upstream (PD2EMC).
- **Nieuw:** de roepnaam in het ON AIR-vak en in de gesprekkenlijst opent de QRZ.com-pagina. Port van upstream (PD2EMC).
- **Nieuw:** System > SD Card formatteert de kaart als FAT32, ook een kaart die de hotspot niet kan lezen (Raspberry Pi- of exFAT-kaart). Typ FORMAT om te bevestigen; alles op de kaart wordt gewist. Port van upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (december 2026): urenlang stabiel op drukke talkgroups

- **Opgelost:** na lang aanhoudend verkeer kon de modem blijven "zenden" zonder audio en zonder naam, tot een moduswissel. Net als in MMDVMHost gaat de modem nu tussen de gesprekken in rust (3 s na een gesprek van het netwerk, 10 s na een gesprek van je eigen portofoon), zodat de radiochip bij elk gesprek opnieuw wordt ingesteld. Neemt hij toch geen audio meer aan, dan merkt de hotspot dat binnen 3 s en reset hij de modem zelf (`[MODEM] TX stalled` in het log). Gemeld door PD2EMC.
- **Verbeterd:** 2000 bellers onthouden (waren er 100), in PSRAM in plaats van het interne geheugen dat de Wi-Fi nodig heeft. Op een drukke talkgroup worden vaste sprekers één keer opgezocht, niet opnieuw midden in hun gesprek. Overgenomen van upstream (PD2EMC).
- **Verbeterd:** downloads van de serverlijsten wachten tot de radio 5 s stil is en er genoeg geheugen vrij is, zodat ze nooit het geheugen van de netwerkaudio afnemen. Overgenomen van upstream (PD2EMC).
- **Opgelost:** de anonieme ping ging op de T-Display-S3 nooit de deur uit: hij wachtte op 24 KB vrij intern geheugen, meer dan dat bord bij normaal gebruik heeft. Hij volgt nu dezelfde regel als de downloads.
- **Nieuw:** als het DMR-netwerk niet meer antwoordt terwijl de Wi-Fi nog verbonden zegt te zijn, pingt de hotspot de router. Geen antwoord: de Wi-Fi verbindt opnieuw, en na twee pogingen zonder resultaat herstart de hotspot (nooit in de eerste 10 minuten, en alleen als het netwerk sinds het opstarten werkte, zodat een internetstoring geen herstarts veroorzaakt). Overgenomen van upstream (PD2EMC).
- **Opgelost (CE Lite, CE Max):** elke USB-upload wiste een deel van de opgeslagen instellingen, omdat de bootselector erbovenop werd geschreven. `tools/slot.py` leest nu van het apparaat waar die hoort. Gemeld door PD2EMC.
- **Opgelost:** de teller voor een lege modemwachtrij (`stats`) telde er na het laatste frame één per gesprek; hij telt nu alleen echte gaten in de audio.

## Community Edition, v2026.12.11.16 (december 2026): DMR-serverlijst altijd actueel

- **Nieuw:** de serverlijst op de DMR-pagina komt nu uit `DMR_Hosts.txt` van pistar.uk, zo'n 340 masters: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ en andere Homebrew, gegroepeerd per netwerk. De lijst blijft op de hotspot bewaard en wordt elke 7 dagen ververst, dus nieuwe servers verschijnen zonder nieuwe firmware. Zonder internet geldt de ingebouwde lijst van 58 masters. De installatiewizard toont alleen BrandMeister en TGIF. Overgenomen van upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (december 2026): CE herkenbaar op BrandMeister

- **Nieuw:** in de apparatenlijst van BrandMeister toont de kolom *Hardware* `ESP32_Hotspot_CE (MMDVM)`, zodat de CE zich onderscheidt van de originele firmware.

## Community Edition, v2026.12.11.14 (december 2026): echte versie op BrandMeister

- **Opgelost:** de apparatenlijst van BrandMeister (kolom *Firmware*) toonde `20261206_ESP32_BETA` voor elke CE-hotspot, een constante uit upstream. Nu staat er de geïnstalleerde versie, bijvoorbeeld `20261211_ESP32_CE_13` (BrandMeister Edition: `_CE_BM_`). De versie moet met de datum beginnen, anders weigert BrandMeister de configuratie.

## Community Edition, v2026.12.11.13 (december 2026): kolom pakketverlies

- **Nieuw:** een kolom *Verlies* in de gesprekslijst voor netwerkgesprekken: hoeveel spraakpakketten niet aankwamen, zoals MMDVMHost, ook in het logboek aan het eind van het gesprek. De BER van radiogesprekken wordt nu gemeten op de AMBE-fouten van elke burst, net als bij netwerkgesprekken. Overgenomen van upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (december 2026): modem stabiel bij lange gesprekken, alleen eigen ID en BER

- **Opgelost:** het MMDVM_HS-modem verlaat de DMR-modus na 2 s zonder GET_STATUS. De CE vroeg dat alleen tijdens netwerkaudio, dus lange gesprekken vanaf de radio en stille tijd liepen tegen de watchdog aan: knipperende DMR-led en verloren frames midden in het gesprek. De hotspot vraagt het nu elke 250 ms, net als MMDVMHost. Overgenomen van upstream (PD2EMC), gemeld door BI7JTA.
- **Opgelost:** v2026.12.11.10 en v2026.12.11.11 verschenen niet in *Firmware bijwerken*. De versielijst bestond uit de eerste 12 van GitHub, dat tags als tekst sorteert, waardoor .9 vóór .10 kwam. De lijst wordt nu op publicatiedatum gesorteerd.
- **Nieuw:** *Alleen mijn DMR-ID (self only)* op de DMR-pagina (of `set self 1` in de console), zoals SelfOnly in MMDVMHost: alleen gesprekken van je eigen ID gaan van de radio naar het netwerk; andere radio's blijven lokaal en staan als geweigerd. Standaard uit. Overgenomen van upstream (PD2EMC).
- **Nieuw:** de BER van je stem gaat naar het netwerk (DMRD-byte 53, AMBE-bitfouten per burst, zoals MMDVMHost), en netwerkgesprekken tonen ook een BER in de gesprekslijst en het logboek. Overgenomen van upstream (PD2EMC), dat de AMBE-indeling van de CE gebruikt.

## Community Edition, v2026.12.11.11 (december 2026): netwerk wisselen op de webpagina werkt meteen

- **Opgelost:** het DMR-netwerk opslaan op de webpagina bewaarde het alleen, en de volgende herverbinding ging terug naar de oude server. Wie van BrandMeister naar TGIF wisselde, bleef op BrandMeister. Opslaan meldt nu af bij de oude server en meteen aan bij de nieuwe, zonder herstart. Hetzelfde voor `reconnect` in de console.
- **Verbeterd:** als het netwerk het hotspotwachtwoord weigert, toont het scherm *FOUT WACHTWOORD* in rood in plaats van eindeloos *verbinden...*. Meest voorkomend: het BrandMeister-wachtwoord op TGIF; elk netwerk heeft een eigen wachtwoord.

## Community Edition, v2026.12.11.10 (december 2026): netwerkaudio zonder onderbrekingen, en Talker Alias

- **Opgelost:** bij netwerkgesprekken kon de audio wegvallen en terugkomen terwijl het gesprek op de radio bleef staan. Het modem zet de zender uit zodra de wachtrij leeg is, dus één laat pakket liet de draaggolf vallen. Nu begint elk gesprek, net als in MMDVMHost, met 360 ms buffer, worden verloren pakketten stilte en houdt een pauze zonder pakketten de zender tot 1,4 s in de lucht. Overgenomen van upstream (PD2EMC).
- **Nieuw:** *Naam als Talker Alias sturen* (DMR-modus, kaart Talkgroups, of `set ta 1` in de console) stuurt roepnaam en naam van de beller naar radio's die Talker Alias tonen, zoals AnyTone. Standaard uit, net als in MMDVMHost, en stopt vanzelf als de beller een eigen alias stuurt. Overgenomen van upstream (PD2EMC).
- Op BrandMeister staat de hotspot als *ESP32_Hotspot (MMDVM)* in de kolom Hardware. Overgenomen van upstream (PD2EMC).
- **Verbeterd:** de kaart *Profielen* toont het netwerk dat wordt opgeslagen en legt uit dat de naam het netwerk niet kiest. Noemt de naam een ander netwerk (bijvoorbeeld "TGIF" terwijl BrandMeister in gebruik is), dan vraagt hij het eerst. Daarom "wisselden" sommige profielen niet.

## Community Edition, v2026.12.11.9 (december 2026): makkelijker terug naar de complete firmware

- **Verbeterd:** op de BrandMeister Edition meldt de webpagina (*System → Firmware*) dat dit de versie met alleen DMR op BrandMeister is, met de knop *Install the Community Edition (complete)*, die in één keer de nieuwste complete versie installeert, instellingen blijven. Eerder stond er "Community Edition" op de versieregel, ook op de BrandMeister Edition.
- **Verbeterd:** in de [webinstaller](web-installer.md) staat de Community Edition als de complete, aanbevolen firmware en de BrandMeister Edition als de beperkte, zodat niemand per ongeluk de verkeerde kiest.
- De anonieme ping vermeldt nu de editie (compleet of BrandMeister), zodat we weten hoeveel apparaten elk draaien.

## Community Edition, v2026.12.11.8 (december 2026): ruimte voor nieuwe functies, stabielere online update

- **Opgelost:** na veel moduswissels of uren verkeer kon het zoeken naar updates mislukken met "Release list unavailable (site -1, GitHub -1)" tot een herstart. De gehoorde oproepen (roepnaam, naam, plaats, land) nemen geen kleine stukjes van het interne geheugen meer in dat HTTPS nodig heeft, en een controle zonder antwoord wordt opnieuw geprobeerd voordat hij opgeeft.
- **Verbeterd:** de firmware is ongeveer 300 KB kleiner met dezelfde functies, zodat de T-Display-S3 ruimte heeft voor wat komt. Bestaande hotspots houden hun partities en updaten online zoals altijd.
- **Nieuw:** consolecommando `heap` toont hoe het interne geheugen verdeeld is, voor foutmeldingen.

## Community Edition, v2026.12.11.7 (december 2026): netwerkaudio op strenge portofoons

- **Opgelost:** spraakbursts van het netwerk gaan nu met mobiel-station (MS) sync naar de portofoon, zoals MMDVMHost doet. Strenge portofoons zoals de TYT MD380 negeerden repeater (BS) sync op een simplex kanaal en speelden geen netwerkaudio af.
- **Opgelost:** de hotspot leest bij elke ronde alle wachtende netwerkpakketten in plaats van één, zodat de UDP-wachtrij niet overloopt als de taak even hapert.
- Fixes uit de originele firmware van PD2EMC (Einstein), naar aanleiding van het rapport van BI7JTA (upstream issue #22).

## Community Edition, v2026.12.11.6 (december 2026): sms en GPS via DMR, zendtijdlimiet

- **Nieuw:** [sms en GPS vanaf een DMR-portofoon](talkgroups.md#sms-gps) gaan door de hotspot: datapreambules, dataheaders en datablokken gaan naar het netwerk en terug naar de portofoon, zoals bij Pi-Star. Sms via BrandMeister (probeer `help` naar 262993) en GPS naar APRS (aprs.fi) werken nu via de hotspot. Het scherm toont *SMS / data*, `stats` en `diag` tellen de dataoproepen.
- **Nieuw:** [zendtijdlimiet](talkgroups.md#tot): een uitzending van de portofoon langer dan 180 s (instelbaar, 0 = uit) gaat niet meer naar het netwerk tot de PTT wordt losgelaten, in elke modus. Webpagina *Settings → Modem Settings*, console `set tot`, zichtbaar in `status`.
- Dataoproepen moeten nog in de lucht getest worden; meldingen zijn welkom bij [Hulp](help.md).

## Community Edition, v2026.12.11.5 (december 2026): M17

- **Nieuw:** [M17](m17.md), de open digitale spraakmodus, via de M17-reflectors (mrefd): de reflectorlijst van pistar.uk of een met de hand ingevulde host, modules A tot Z, koppelen en ontkoppelen vanuit de bestemming van de portofoon, een echotest en een papegaaitest zonder portofoon, automatisch opnieuw koppelen. Op het scherm, de webpagina (*Modi → M17-mode*) en de console (`m17`). Alleen in de Community Edition. Getest met een reflector en de echo heen en terug; meldingen van wie een M17-portofoon heeft zijn welkom.
- **Opgelost:** *C4FM > DMR* zet bij het wisselen van modus niet langer de M17-activeringsbit van de modem aan.
- **Verbeterd:** de pictogrammen van de webapp nemen 18 KB minder flash in, met hetzelfde uiterlijk.
- **Opgelost:** na een moduswissel toont het hoofdscherm niet meer de laatste oproep van de vorige modus onder de kop van de nieuwe modus.
- **Credits:** het Over-scherm noemt PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (december 2026): reparatie van de accukalibratie

- **Opgelost:** *Accu is vol (kalibreren)* bleef op 62 s staan terwijl de hotspot zond (de metingen tellen alleen met de zender uit). Nu wachten nieuwe netwerkgesprekken die minuut met metingen af, en het scherm meldt wanneer het op de zender wacht. De automatische kalibratie na het laden onderbreekt de radio nooit.

## Community Edition, v2026.12.11.3 (december 2026): van editie wisselen op de hotspot

- **Nieuw:** op de zakhotspot met scherm heeft *Firmware bijwerken* een regel **Editie** onder het kanaal: druk erop om de BrandMeister Edition te kiezen (of, vanuit de BrandMeister Edition, de Community Edition), kies een versie en de hotspot herstart ermee. Instellingen blijven. Ook op de webpagina (Firmware, *Editie*) en in de console (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (december 2026): Nederlands, de BrandMeister-jubileumintro

- **Nieuw:** Nederlands op het scherm, de webpagina en deze site: nu zeven talen.
- **Nieuw:** de [BrandMeister Edition](bm-edition.md) start met een jubileumintro: 12 jaar BrandMeister, het netwerk rond de wereld en een weetje over BrandMeister. Een onofficieel eerbetoon van de gemeenschap.
- **Verbeterd:** een lang menulabel wacht 2 s voordat het scrolt, scrolt iets langzamer en begint opnieuw vooraan als je er terugkomt.
- **Opgelost:** de BrandMeister Edition toont geen YSF-label meer op het statusscherm.

## Community Edition, v2026.12.11.1 (december 2026): grotere letters in het menu en bij Wi-Fi, BrandMeister Edition

- **Verbeterd:** het menu, de Wi-Fi-pagina's en de updatepagina gebruiken het grote lettertype, leesbaar in de zon en zonder bril. Vier regels per pagina; een lang label wordt afgekapt met ".." en scrolt langzaam als je het selecteert, zodat er niets verloren gaat.
- **Nieuw:** [BrandMeister Edition](bm-edition.md), de eenvoudigste en lichtste build: alleen DMR op BrandMeister, met Wi-Fi, webpagina, online update en alle diensten. Kies hem in de [online installer](web-installer.md) (TFT-zakhotspot).
- **Verbeterd:** vóór de slaapstand bij een lege accu krijgen de knoppinnen hun pull-ups, zodat een board met een niet-aangesloten knop niet meteen weer wakker wordt.

## Community Edition, v2026.12.11 (december 2026): uitschakelen bij lege accu, USB via de poort, reden van herstart

- **Nieuw:** met een lege cel (3,30 V gedurende 20 s op accu) schakelt de hotspot netjes uit in deep sleep, met de modem in reset, in plaats van in een lus van herstarts te belanden. Een knop maakt hem wakker.
- **Verbeterd:** aan een computer wordt USB herkend via de poort zelf, zodat een volle cel aan een computerpoort nooit voor accu wordt aangezien. Een board zonder cel toont USB en geeft geen accuwaarschuwingen.
- **Nieuw:** het log meldt waarom de hotspot het laatst herstartte ("brownout", "task watchdog"...), ook in `status` als `reset`, en noteert elke 30 minuten het vrije geheugen.
- Ideeën uit de voedingscode van Meshtastic.

## Community Edition, v2026.12.10.2 (december 2026): accu vastgehouden tijdens elke uitzending

- **Verbeterd:** de accumeting wordt nu vastgehouden zolang de modem in de lucht is, in elke mode, ook bij POCSAG-pages en de CW-ID, en nog 3 s daarna. Eerder werden alleen spraakverbindingen vanaf het netwerk overgeslagen. De kalibratie neemt 30 metingen buiten uitzendingen. Dezelfde regel als de oorspronkelijke firmware, zodat beide de accu op dezelfde manier meten.

## Community Edition, v2026.12.10.1 (december 2026): één accukalibratie, samen met de oorspronkelijke firmware

- **Verbeterd:** de accukalibratie gebruikt nu hetzelfde model en dezelfde opslag als de oorspronkelijke firmware (één correctiefactor in NVS `hwcal`), zodat een apparaat die behoudt als het tussen de twee wisselt. Drie manieren om hem te krijgen: vanzelf na een lange laadbeurt, **Accu is vol** (knopmenu, webpagina *System*, `set batcal full`), of een meting met een multimeter (`set batcal 4.07`), die de automatische nooit overschrijft. De webpagina, de console en `status` tonen waar hij vandaan komt.
- **Verbeterd:** metingen tijdens het zenden worden overgeslagen, zodat de lading niet meer bij elke verbinding een paar % zakt.
- `/api/battery-cal` werkt zoals in de oorspronkelijke firmware, plus `action=measured&volts=`. Details in [Voeding en accu](power.md).

## Community Edition, v2026.12.10 (december 2026): accukalibratie

- **Opgelost:** een volledig geladen hotspot kon *86 %* tonen. Elk apparaat leert nu zijn eigen 100 % na een lange laadbeurt (3 uur of meer op USB, gemeten 2 minuten na het loskoppelen), en `set batcal <volts>` in de console corrigeert de ADC met een multimetermeting. Details in [Voeding en accu](power.md).

## Community Edition, v2026.12.09.7 (december 2026): kaart per stad, installaties en updates

- **Verbeterd:** op de [communitykaart](map.md) verschijnt een anonieme hotspot in het centrum van de stad van zijn internetverbinding, en de lijsten tonen de meest gebruikte steden en internetproviders. Het IP-adres wordt nog steeds nooit opgeslagen. Eigenaren die *Toon op de kaart* aanzetten, verschijnen nog steeds met hun roepnaam op ongeveer 10 km.
- **Nieuw:** de kaart toont hoeveel **installaties** en **updates** de firmware heeft gehad, per versie, per land en per dag. Dat zijn alleen tellers en ze zeggen niets over wie.
- **Opgelost:** het anonieme rapport kon nooit vertrekken op een hotspot die al uren aan stond, omdat het zonder iets te zeggen wachtte op 60 KB vrij intern geheugen. Het gaat nu ongeveer een minuut na het opstarten de deur uit, terwijl het geheugen nog vrij is, en het commando `telemetry` laat zien wanneer het op geheugen wacht.
- Telemetrie blijft **standaard aan**, zoals met de community afgesproken. Details in [Telemetrie en privacy](privacy.md).

## Community Edition, v2026.12.09.6 (december 2026): CE Max, 4"-touchscreen

- **Nieuw:** [CE Max](ce-max.md), een bureauhotspot zonder enig board te bestellen: YD-ESP32-S3 N16R8, een 4"-SPI-scherm (480 x 320, ST7796S) met XPT2046-touch en de MMDVM_HS-modem, bedraad met jumperdraadjes in een 3D-geprinte behuizing. De interface staat vergroot bovenaan, met daaronder een touchbalk: `<`, `OK`, `>` en `MENU`. In de installer: **CE Max (4" touch)**. Nog een ontwerp: niemand heeft er nog een gebouwd.
- **Nieuw:** consolecommando's `touch`, `set touchcal` en `get touchcal` om het touchscreen te kalibreren (alleen CE Max).
- **Nieuw:** de [CE Lite](ce-lite.md) heeft een eigen pagina, een 3D-geprinte behuizing die op het bureau staat en een video met gesproken uitleg.
- **Verbeterd:** op de pagina *Live* is de kaart scherper als hij op een land inzoomt. De gedetailleerde kaart wordt door de browser van de kijker opgehaald nadat de ingebouwde kaart op het scherm staat; offline blijft de gewone kaart. `?lowres` zet het uit.

## Community Edition, v2026.12.09.5 (december 2026): CE Lite, de goedkoopste build

- **Nieuw:** het [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite)-board, 98 x 74 mm en alleen through-hole, waar drie kant-en-klare modules op gaan: een ESP32-S3 DevKit N16R8, een MMDVM_HS-modem en een 1,9"-SPI-scherm (hetzelfde glas als de T-Display-S3). Ongeveer US$ 24 tot 45 per hotspot. Nog een ontwerp: er is nog geen board gemaakt.
- **Nieuw:** `ce-lite`-firmware met het scherm op SPI en vanaf het begin app-slots van 6 MB. In de installer te vinden als **CE Lite**.

## Community Edition, v2026.12.09.4 (december 2026): grenzen en het land opgelicht op het scherm

- **Nieuw:** het kaartje op het scherm van het apparaat toont nu de landsgrenzen, als een donkerdere tint van het land (geen zwarte lijn, zodat kleine landen niet verdwijnen).
- **Nieuw:** op het scherm licht het land van het station in de lucht op: oranje vanaf het netwerk, groen vanaf de radio, en gedimd zodra de verbinding voorbij is. Als het land oplicht, wordt de stip een klein wit puntje zodat het land niet bedekt wordt. Landen kleiner dan een schermpixel houden de gewone oranje stip.
- Kosten: 1,7 KB meer firmware en geen extra accuverbruik; het scherm tekent alleen opnieuw als de verbinding verandert.

## Community Edition, v2026.12.09.3 (december 2026): grenzen en het land opgelicht op Live

- **Verbeterd:** het inzoomen op een verbinding toont nu het hele land van het station in de lucht (de VS met Alaska, heel Rusland, Canada tot in het noorden). Kleine verre stukken zoals Hawaï worden weggelaten, zodat de kaart niet te ver uitzoomt.
- **Verbeterd:** de kaart op de pagina *Live* tekent nu de grens van elk land. Eerder was het alleen de omtrek van het land, en buurlanden (vooral in Europa) werden één vlek. Bedankt voor de tip, Einstein.
- **Nieuw:** tijdens een verbinding licht het land van het station in de lucht op in de kleur van de verbinding (oranje vanaf het netwerk, groen vanaf de radio).
- **Opgelost:** met `?view=card` (de OBS-kaart) vulde de pagina de browserconsole met fouten van de verborgen kaart.

## Community Edition, v2026.12.09.2 (december 2026): vlaggen op Windows, knop Live

- **Opgelost:** op Windows verschenen vlaggen als twee letters ("US", "ID"), omdat het systeem geen kleurenvlaggen heeft. De pagina merkt dat zelf en tekent de vlaggen met het Twemoji-lettertype (alleen vlaggen, 78 KB, één keer gedownload van jsDelivr en door de browser bewaard). Zonder internet blijven de letters staan.
- **Verbeterd:** *Live* is nu een rode knop rechts in de balk, naast de taal. Eerder stond hij onder *Home* en brak het menu.

## Community Edition, v2026.12.09.1 (december 2026): pagina Live met wereldkaart

**Live**

- **Nieuw:** de pagina [Live](screens.md#live) (`/live`) heeft nu een wereldkaart. Een geanimeerde lijn vertrekt uit het land van de beller en bereikt jouw station via de kortste weg over de aardbol, en de kaart zoomt in op beide uiteinden. Het idee kwam van het oorspronkelijke project (PD2EMC en PD8JO) en is hier lichter opnieuw gebouwd.
- Stippen op de kaart voor de laatst gehoorde stations, de verbindingen en minuten van vandaag in de bovenbalk, de geschatte afstand van elke verbinding, de zendtijd van elk station in de lijst, een optionele piep als een verbinding begint, en *Live* in het menu.
- Voor livestreams: `?view=card` toont alleen de kaart (browserbron in OBS), `?bg=clear` maakt de achtergrond transparant, `?view=map` laat de lijst weg en `?hideme` laat jouw positie weg.
- Je positie wordt alleen getoond als locatorvak (4 tekens), nooit met de coördinaten uit de instellingen.
- Licht voor de hotspot: kaart en script blijven in de browsercache (ongeveer 15 KB), de JSON wordt hooguit elke 0,7 s gemaakt voor alle schermen samen, en de pagina stopt met opvragen zolang het tabblad verborgen is.

## Community Edition, v2026.12.09 (december 2026): geheugen

- **Opgelost:** het instellingengeheugen (NVS) liep vol en nieuwe instellingen werden niet meer opgeslagen. Het Wi-Fi-stuurprogramma hield een eigen kopie van het netwerk bij, en oude sleutels die niet meer gebruikt werden bleven staan. Beide worden bij het opstarten opgeruimd.
- **Opgelost:** als de hotspot uren aan stond, raakte het interne geheugen op en faalden de webpagina en de updatecontrole. Geheugenaanvragen boven 128 bytes gaan nu naar PSRAM.
- De fix is ook naar het oorspronkelijke project gestuurd.

## Community Edition, v2026.12.08.7 (december 2026): nieuwe site, communitykaart, anonieme statistieken

**Site**

- **Nieuw, op verzoek van gebruikers:** de documentatie is verhuisd naar [hotspot.moretes.com](https://hotspot.moretes.com/) met een nieuwe opzet: tabbladen per onderwerp (Aan de slag, Gebruik, Hardware, Naslag, Community), een nieuwe startpagina en een balk die de nieuwste versie toont. Het adres op GitHub Pages blijft werken.
- **Nieuw:** de [communitykaart](map.md): hoeveel hotspots er in de lucht zijn, in welke landen, met welke versies, boards, modes en netwerken.

**Statistieken**

- **Nieuw:** ongeveer elke 6 uur stuurt de hotspot een anoniem rapport: een willekeurige ID die op de hotspot is gemaakt, versie, board, spraakmode, netwerknaam, Wi-Fi-signaal, vrij geheugen, reden van herstart en fouttellers. Er worden geen roepnaam, DMR ID, Wi-Fi-namen, wachtwoorden of IP-adressen bewaard. Het voedt de kaart en laat zien waar we verder aan moeten werken (crashes, netwerken die falen, versies die nog in gebruik zijn).
- Standaard aan, uit met één schakelaar: knopmenu *Statistieken*, webpagina *System > Network*, kaart *Statistieken en kaart*, of `set telemetry 0` in de console. Uitzetten wist het record op de server. Het scherm meldt het één keer, na de update.
- **Toon op kaart** (standaard uit) zet je roepnaam op de kaart, op de locatie uit de instellingen afgerond op ongeveer 10 km.
- `telemetry` in de console toont precies wat er verstuurd wordt. Alles staat beschreven in [Telemetrie en privacy](privacy.md).

## Community Edition, v2026.12.08.6 (december 2026): een opgeslagen netwerk vergeten met de knop, hotspots van telefoons

**Wi-Fi**

- **Nieuw, op verzoek van gebruikers:** een opgeslagen netwerk vergeten op de hotspot zelf. Een druk op een netwerk in de lijst opent *Verbinden*, *Dit netwerk vergeten* en *Terug*; vergeten vraagt een tweede druk en wist de naam en het wachtwoord. Zie [Schermen](screens.md#wi-fi-networks).
- **Opgelost:** verbinden met de hotspot van een telefoon, vooral een iPhone, mislukte omdat de hotspot na 15 s opgaf. Hij wacht nu 30 s op een nieuw netwerk en tot 45 s als hij al verbonden is en alleen het IP-adres nog ontbreekt.
- Als hij geen verbinding krijgt, zegt het scherm waarom: wachtwoord geweigerd, netwerk niet gevonden (5 GHz?), geen IP of geen antwoord. Eerder stond er altijd *controleer het wachtwoord*. Het log bewaart de foutcode.
- Een open netwerk (zonder wachtwoord) in de lijst vraagt twee drukken, zodat één druk te veel de hotspot niet op iemands open netwerk zet. Een druk precies op het moment dat de lijst verschijnt, wordt genegeerd.

## Community Edition, v2026.12.08.2 (december 2026): stabiel en bèta-kanaal, terugzetten

**Updates**

- **Opgelost:** *Download failed (HTTP -5)* bij de online update. Een hotspot die al een tijd in de lucht was, had te weinig intern geheugen over voor HTTPS. De update herstart nu eerst en downloadt direct na het opstarten, en herstart daarna in de nieuwe versie.
- **Nieuw:** updatekanalen. **Stabiel** (standaard) krijgt geteste versies; **bèta** krijgt testversies eerst. Bèta's krijgen de tag `-beta` en worden als pre-release gepubliceerd, zodat oudere firmware alleen stabiele versies blijft krijgen.
- **Nieuw:** kies en installeer elke gepubliceerde versie, ook oudere (terugzetten), met de knop, de webpagina, de console (`update list`, `update install <version>`) en de online installer (*Versie*). Zie [Updaten](update.md).
- `diag` toont hoe vol het instellingengeheugen (NVS) is.

## Community Edition, v2026.12.08.1 (december 2026): FCS, XLX op DMR, C4FM > DMR

**Nieuwe netwerken**

- **Nieuw, op verzoek van gebruikers:** FCS-rooms in de YSF-mode, naast de YSF-reflectors. Ongeveer 1400 rooms met naam uit de lijst van xreflector.net, per server of per nummer (`00450` = FCS004-50), favoriete rooms, op het scherm (*YSF-reflectors → FCS-rooms*), de webpagina (*YSF Mode → FCS rooms*) en de console (`ysf fcs`). Linken en de roomlijst zijn getest op actieve rooms. Zie [FCS-rooms](networks.md#fcs-rooms).
- **Nieuw, op verzoek van gebruikers:** XLX-reflectors als DMR-netwerk: kies de reflector uit een lijst van ongeveer 900 (nummer, land, startmodule) en de module A tot Z, zonder adres op te zoeken. De radio praat op TG 6, timeslot 2; privé-oproepen 4001 tot 4026 wisselen de module. Je BrandMeister- (of andere) master blijft opgeslagen en komt terug met `xlx off`. Inloggen en linken van een module zijn getest op een actieve reflector. Zie [XLX-reflectors](networks.md#xlx).
- **Nieuw, op verzoek van gebruikers:** cross-mode C4FM > DMR, zoals YSF2DMR op een Pi-Star: een Yaesu-radio in DN praat op één DMR-talkgroup via de DMR-login van de hotspot, zonder vocoder en zonder kwaliteitsverlies (de spraakbits worden verplaatst, niet gedecodeerd). DMR naar C4FM is in de lucht getest op TG 91; een echte Yaesu-radio die met DMR praat, moet nog getest worden. Zie [C4FM-radio op DMR-talkgroups](crossmode.md).

**Handleidingen**

- Nieuw: [Eerste stappen](quickstart.md): van een nieuwe hotspot tot de eerste verbinding, stap voor stap.
- Nieuw: [Spraakmodes](voice-modes.md): per mode één korte sectie met de radioprogrammering en de schermen.
- Schermafbeeldingen van elk nieuw scherm in het Engels en het Portugees.

**Fixes**

- De pagina *Mode* past zeven modes boven de hulpregel, en de melding bij het wisselen valt niet meer over de lijst.
- Lange schermtitels (bijvoorbeeld in het Portugees) gebruiken het kleine lettertype in plaats van afgekapt te worden.
- De hoofdletter I met accent (Í) loopt op het scherm niet meer samen met het accent.
- Lijsttellers (FCS-rooms, XLX-reflectors) zijn naar de titel verplaatst, weg van de hulpregel.
- C4FM > DMR: een pauze tot 3 s in de netwerkaudio knipt een verbinding niet meer in tweeën, net als bij DMR, P25 en NXDN.
- Het scherm flitst niet meer wit als je na een pauze aan de knop draait (gemeld door een gebruiker): het paneel wordt dan niet meer gereset, en als het toch gereset moet worden, blijft de achtergrondverlichting uit tot het beeld terug is.

## Community Edition, v2026.12.07.4 (december 2026): DMR, YSF, D-Star, P25 en NXDN

**Nieuwe spraakmodes**

- **Nieuw, op verzoek van gebruikers:** de hotspot spreekt ook YSF (System Fusion), D-Star, P25 en NXDN. Er is één spraakmode tegelijk actief: DMR, YSF, D-Star, P25 of NXDN, te wisselen met de knop (*Menu → Mode*), de webpagina of de console (`mode ysf`) zonder herstart; de keuze wordt opgeslagen. Het dashboard heeft een keuze voor de actieve mode, en het dashboard en de recente verbindingen tonen de mode van elke verbinding. Zie [Netwerken](networks.md#ysf-system-fusion).
- YSF-reflectors: favorieten, per land, per naam of per nummer op het scherm; zoeken, filteren, favorieten of je eigen host op de webpagina; `ysf` in de console.
- D-Star: link DCS-, XLX- en XRF-reflectors en -modules vanaf het scherm, de webpagina of de console (`dstar link XLX123 B`). Vanaf de radio linkt het UR-veld (`XLX123BL`), ontkoppelt het (`       U`), meldt het welke reflector gelinkt is (`       I`) en start het een echotest (`       E`); de hotspot antwoordt met een kort tekstbericht. Het scherm toont de tekst die de radio stuurt. REF-reflectors (DPlus) worden niet ondersteund: gebruik de XLX- of DCS-reflector die eraan gelinkt is. Zie [D-Star](networks.md#d-star).
- P25 (fase 1) en NXDN: het reflectornummer is de talkgroup. Link hem vanaf het scherm, de webpagina of de console (`p25`, `nxdn`), met favorieten en de Pi-Star-lijst. P25 NAC (standaard 293) en NXDN RAN (standaard 1); met *Volg de talkgroup van de radio* linkt het oproepen van een talkgroup vanaf de radio die talkgroup, en TG 9999 ontkoppelt. Zie [P25](networks.md#p25) en [NXDN](networks.md#nxdn).
- Het verbindingsscherm toont de roepnaam met de naam uit RadioID, de reflector of talkgroup, en RF of NET.

**BrandMeister**

- **Nieuw, op verzoek van gebruikers:** schermpagina *BM LIVE*, zoals de Hoseline van BrandMeister: de talkgroups die nu actief zijn op BrandMeister, lopende verbindingen eerst, met de spreker, de vlag en hoe lang geleden. Druk om te kiezen, druk op een regel om hem te linken; filter *Mijn land* of *Heel BrandMeister* (wordt opgeslagen). Ook de kaart *Active talkgroups (BrandMeister)* op het dashboard en `hose` in de console. De feed is alleen open zolang je ernaar kijkt. Zie [Schermen](screens.md#bm-live).
- **Nieuw, op verzoek van gebruikers:** BrandMeister Manager en TGIF Manager: bekijk, voeg toe en verwijder de statische talkgroups van de hotspot en laat de dynamische vallen, vanaf de DMR-webpagina, de knop (*Talkgroups → Statische talkgroups*) of de console (`bm static|add|del|drop`). Daarvoor is je BrandMeister API key of TGIF-token nodig; die blijft op de hotspot en wordt nooit meer getoond of geëxporteerd. Nog niet in de lucht getest. Zie [Talkgroups](talkgroups.md#bm-manager).

**Hulpmiddelen**

- **Nieuw, op verzoek van gebruikers:** configuratieprofielen. Tot 5 profielen met een naam, met het DMR-netwerk, server en fallback, poort, wachtwoord, opties, ESSID, RX- en TX-frequentie, colour code, RF-vermogen, favorieten, "één TG tegelijk" en de gelinkte talkgroup. Laad er een met de knop (*Menu → Profielen*), de DMR-webpagina of de console (`profile list|save|load|rename|del`): de hotspot logt in op de nieuwe server en stemt de modem opnieuw af zonder herstart. Wachtwoorden van profielen worden nooit getoond op de webpagina of de console. Zie [Netwerken](networks.md).
- **Nieuw, op verzoek van gebruikers:** *Kalibreren* in het knopmenu: stel de frequentie-offset van de modem af op de BER van de uitzendingen van je radio, live, met een geschiedenis per stap. TX schuift evenveel mee; drukken slaat op, vasthouden annuleert. Wordt tussen uitzendingen toegepast, zonder herstart. *Modem Settings* toont de BER van de laatste verbinding vanaf je radio, en RF-instellingen worden zonder reboot toegepast. Console: `calib`, `set rxoffset`, `set txoffset`, `caltx`. BER-kalibratie is nog niet in de lucht getest. Zie [Schermen](screens.md#calibrate).
- **Nieuw, op verzoek van gebruikers:** commando's op afstand vanaf je radio (standaard uit). Een privé-oproep vanaf je eigen DMR ID naar 999001 herstart, 999002 laadt het volgende profiel, 999003 logt opnieuw in, 999004 stuurt je roepnaam en IP-adres in CW, 999005 zet "één talkgroup tegelijk" aan of uit. Wordt nooit naar het netwerk gestuurd; andere radio's worden genegeerd. Console `rfcmd`. Nog niet in de lucht getest. Zie [Talkgroups](talkgroups.md#remote-commands).
- **Nieuw, op verzoek van gebruikers:** jittertest van het netwerk: 30 pings naar de DMR-server geven de latency, de jitter, de verloren pings en een duidelijk oordeel ("goed voor spraak", "kan robotachtig klinken", "slecht"). Op de kaart *Diagnostics* van *System Status* en `jitter` in de console. Zie [Diagnose](diagnostics.md).
- **Nieuw, op verzoek van gebruikers:** supportbestand: één tekstbestand met de versie, status, diagnose, tellers, instellingen en het recente log, met elk wachtwoord, elke sleutel en elk token verwijderd. Download het vanaf de kaart *Diagnostics* of met `support` in de console; het formulier voor een bugmelding vraagt erom.
- **Nieuw, op verzoek van gebruikers:** pagina *Live Caller* (`/live`): de huidige verbinding schermvullend (roepnaam, vlag, naam, locatie, talkgroup en de naam ervan, slot, duur, RF of netwerk, talker alias) en de laatste 10 gehoorde stations, voor een tablet of een telefoon. Gelinkt vanaf het dashboard. Zie [Schermen](screens.md).
- **Nieuw, op verzoek van gebruikers:** positierapport via APRS-IS (standaard uit): alleen via internet, nooit via RF. *Messaging → APRS Position* op de webpagina, `aprs` en `aprs now` in de console. Zie [Netwerken](networks.md).

**Fixes**

- Spraak in elke mode, niet alleen DMR, houdt de CPU op volle snelheid in de voedingsprofielen *balanced* en *saver*.
- P25- en NXDN-verbindingen van verre reflectors vallen niet meer uiteen in veel korte verbindingen: tot 3 s netwerkjitter wordt getolereerd.
- Zoeken naar Wi-Fi vond geen netwerken zolang de hotspot niet verbonden was (gemeld door een gebruiker): de pogingen om opnieuw te verbinden braken de scan af. Een scan pauzeert ze nu, en een mislukte scan wordt opnieuw geprobeerd.
- BM LIVE houdt zijn stack in PSRAM: ongeveer 9 KB meer intern RAM zolang de pagina open is, naast DMR en TLS.

**Wat er getest is**

- Getest op een T-Display-S3-hotspot: profielen, de schermen *Kalibreren* en *Profielen*, de jittertest, het supportbestand (geen geheimen erin), de APRS-IS-status, BM LIVE met het landenfilter, YSF (lijst en link naar twee reflectors), D-Star (links naar DCS en XRF), P25- en NXDN-verbindingen vanaf het netwerk afgespeeld op de radio, en wisselen tussen DMR en elke mode zonder herstart.
- Nog niet in de lucht getest, omdat ze een radio van die mode of je eigen API key nodig hebben: verbindingen vanaf een YSF-, D-Star-, P25- of NXDN-radio, de UR-commando's en de echotest van D-Star, BER-kalibratie, commando's op afstand vanaf de radio, en BrandMeister / TGIF Manager. Probeer je ze, laat dan weten hoe het ging via [Hulp](help.md).

## Community Edition, v2026.12.07.3 (december 2026): eerste officiële release

- **Nieuw, op verzoek van gebruikers:** je eigen opstartscherm vanuit de webinterface (*Settings → Hardware Settings → Boot screen*): een afbeelding of je roepnaam, met een live voorbeeld; de versie en de credits blijven onderaan. Zie [Schermen](screens.md#custom-boot-screen).
- De schermtaal volgt de taal van de browser die voor de eerste setup gebruikt werd, totdat je er een kiest met de knop of in de console.
- **Nieuw, op verzoek van gebruikers:** *Menu → Talkgroups* bereikt elke talkgroup: je favorieten, elke BrandMeister-talkgroup per regio (de officiële lijst, door de hotspot gedownload), of tik een nummer in op het scherm. Zie [Talkgroups](talkgroups.md).
- **Nieuw, op verzoek van gebruikers:** modus voor privé-oproepen. Tik een roepnaam of DMR ID in op het scherm (opgezocht op radioid.net) en wat je in de radio zegt, gaat als privé-oproep naar dat station, totdat je het annuleert of na 10 minuten zonder verbinding. Ook `private <call>` in de seriële console. Nog niet in de lucht getest.
- De versie is makkelijk te vinden, voor bugmeldingen: in grote letters bij het opstarten van de hotspot, onderaan de menu's, in *Menu → Credits*, in de voettekst van de webpagina en met het consolecommando `version`.
- **Fix:** het scherm kon zomaar donker worden terwijl de hotspot gewoon bleef werken. De hotspot ververst het paneel nu om de paar seconden en na elke verbinding, en de eerste draai aan de knop na een minuut niets doen herstart het paneel.
- *Menu → Credits*: wie de firmware gemaakt heeft, en het eerbetoon aan Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (december 2026)

- **Nieuw, op verzoek van gebruikers:** het scherm in zes talen. *Menu → Taal* wisselt tussen Engels, Spaans, Portugees, Italiaans, Frans en Japans (letters met accenten en Japanse tekens op het scherm getekend) en onthoudt de keuze; ook `set lang` in de seriële console. Hoe het werkt: [Schermen](screens.md).
- De modem antwoordt na elke herstart: de hotspot reset de modem nu bij elke start via zijn RESET-pin. Eerder kon een herstart van alleen de ESP32 (update, reboot via de knop) de modem stil laten tot de voeding uit en weer aan ging.
- **Nieuw, op verzoek van gebruikers:** de pagina [Zelf bouwen](hardware.md), met hoe de hotspot werkt, het bedradingsschema en een boodschappenlijst.

## Community Edition, v2026.12.07.1 (december 2026)

- **Nieuw, op verzoek van gebruikers:** verbinden met een nieuw Wi-Fi-netwerk met alleen de knop. *Wi-Fi-netwerken →
  Zoek netwerken...* toont de netwerken binnen bereik; druk op een netwerk, tik het wachtwoord in op het
  schermtoetsenbord en de hotspot maakt verbinding en slaat het op in een vrij slot. Bij een verkeerd wachtwoord komt het
  toetsenbord terug met wat je getikt had. Hoe het werkt: [Schermen](screens.md).
- Het scherm gaat aan bij de eerste keer inschakelen: na een koude start miste het paneel soms zijn
  initialisatie en bleef het donker tot de hotspot uit en weer aan werd gezet. Het paneel wordt nu
  een paar seconden na het inschakelen opnieuw ingesteld, bij de eerste draai of druk op de knop en telkens als het scherm
  wakker wordt.

## Community Edition, v2026.12.06.9 (december 2026)

- Draaien aan de knop werkt op elke hotspot: het boardprofiel had geen knoppinnen, dus een opgeslagen instelling bewaarde "none" en de knop klikte alleen. De knoppinnen van het commerciële board (A = GPIO 2, B = GPIO 1) zijn nu de standaard, en hotspots die "none" hadden opgeslagen worden bij het opstarten hersteld.

## Community Edition, v2026.12.06.8 (december 2026)

- Heldere audio op de radio: de modem zond met bijna twee keer de normale zwaai (TX-niveau 255 in plaats van 128), waardoor radio's de hotspot slecht decodeerden, met hakkelende audio en zonder dat de beller getoond werd. Het TX-niveau uit Modem Settings (standaard 128, hetzelfde als de fabrieksfirmware) wordt nu gebruikt.

## Community Edition, v2026.12.06.7 (december 2026)

- Weer bij met de oorspronkelijke firmware: de nieuwe setupwizard (roepnaam, DMR ID opzoeken, locatie en tijdzone op één pagina), een lijst met tijdzones in de tijdinstellingen met vanzelf zomertijd, de pagina Recent Calls met grotere regels en de voornaam van de beller, en de fix voor verbindingslijsten met stuurtekens.
- De teksten van de setupwizard in de webinterface zijn in de zes talen vertaald.

## Community Edition, v2026.12.06.6 (december 2026)

- De helderheid die je op het webdashboard kiest, wordt nu ook opgeslagen (eerder alleen vanaf de knop).
- Nieuwe pagina [Video's](videos.md): wat er nieuw is, en één korte video per functie.
- Elke video (wat er nieuw is, de volledige tutorial en de acht korte clips) heeft nu gesproken uitleg in het Engels, Spaans, Portugees, Italiaans, Frans en Japans, met ondertitels in dezelfde taal. De README toont de schermen en de webinterface.

## Community Edition, v2026.12.06.5 (december 2026)

- De hotspot loopt niet meer vast als hij aan een computer hangt zonder open terminal (hij viel van het netwerk en van BrandMeister tot de seriële poort geopend werd). Het log op de USB-poort slaat nu regels over in plaats van te wachten.
- Firmwarepagina op het web: de updatestatus is nu ook vertaald.

## Community Edition, v2026.12.06.4 (december 2026)

**Fix**

- *No modem* sinds de knopupdate (v2026.12.06.2 en v2026.12.06.3): de fix voor het donkere scherm hield de
  wake-uplijn van de modem tegen, zodat de radiokant niet werkte. Update naar deze versie.
- De updatepagina kapt de opmerking over het andere slot niet meer af.

## Community Edition, v2026.12.06.3 (december 2026)

**Scherm (knopmenu)**

- *Link TG n (roepnaam)*: terwijl een station praat op een talkgroup waar je niet aan gelinkt bent, linkt één druk
  die talkgroup.
- *Wi-Fi-netwerken*: signaal van elk opgeslagen netwerk, druk om te wisselen.
- *Vandaag*: verbindingen, zendtijd, langste verbinding en drukste talkgroups sinds middernacht.
- *Radio-instellingen*: frequentie, colour code, timeslot en ID in grote letters.
- *Firmware-update*: controleert de nieuwste release en installeert die.
- Helderheid wordt opgeslagen; *Accubesparing* dimt het scherm op accu.

**Updaten**

- Online update vanaf de hotspot (knop, webpagina *Firmware*, console `update`), met controle van het board
  en voortgang op het scherm. Elke build draagt zijn versie mee.

**Accu**

- Schatting van de resterende tijd op accu; waarschuwingen bij 15 % en 5 % (scherm, log, MQTT).

**Webinterface**

- In het Engels, Spaans, Portugees, Italiaans, Frans en Japans: keuze rechtsboven, of de
  taal van de browser.

**Setup**

- Improv Wi-Fi via USB: de online installer vraagt direct na het flashen om de Wi-Fi.

**Console**

- `today`, `update [check|install]`, `wifi use <slot>`; de Wi-Fi-lijst is verborgen in privacymodus.

## Community Edition, knopupdate (december 2026)

**Scherm**

- Alles werkt met alleen de knop (de zakhotspot heeft geen andere knop): draaien wisselt de
  pagina, drukken opent het menu, vasthouden gaat terug.
- Menu: Talkgroups, TG loskoppelen, QR-code van de webpagina, Helderheid, Scherm uit, Scherm-timeout,
  Scherm draaien, CW-ID sturen, Herstarten. Het scrolt en onthoudt het laatste item.
- QR-code met het adres van het dashboard: geen IP om op de telefoon in te tikken.
- Paginastippen onderaan laten zien waar je bent.
- Fix: het scherm bleef na een koude start donker tot de volgende keer uit en aan (de voedingspin van het display
  zweefde tot de seriële wake-up van de modem begon).
- Webdashboard: het live scherm krijgt een knop *vasthouden* (terug); console `screen hold`.

## Community Edition, eerste release (december 2026)

Gebaseerd op de oorspronkelijke firmware `20261206_ESP32_BETA`.

**Netwerken**

- Alle Homebrew-netwerken: BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  met poort en openbaar wachtwoord per netwerk.
- RPTO-opties, fallback-master, adres van de master één keer per login opgezocht (geen DNS-lookup per
  spraakpakket), pakketten van andere adressen genegeerd.
- Geweigerde logins per stap uitgelegd; round-trip-tijd van de ping.

**Talkgroups**

- Talkgroups linken en laten vallen vanaf de hotspot (scherm, web, console).
- Favorieten, scherm TALKGROUPS, BrandMeister-catalogus per land.
- Eén talkgroup tegelijk.

**Audio**

- Netwerkaudio in het tempo van de wachtrij van de modem (GET_STATUS), één netwerkstroom tegelijk.

**Systeem**

- Seriële console met `status`, `diag`, `stats`, Wi-Fi en instellingen.
- Voedingsprofielen.
- SQLite alleen op boards met een SD-kaart (−390 KB op het TFT-board).
- Het opgeslagen netwerkwachtwoord wordt niet meer naar de browser gestuurd.
- Tijdinstellingen van de webpagina worden door NTP gebruikt.

**Hulpmiddelen en project**

- Flashen naar app1 en opstartslots wisselen, schermafbeeldingen via USB, tests op de computer, CI, deze site.
