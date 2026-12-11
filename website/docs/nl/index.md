---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Community-firmware voor zendamateur-hotspots</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">Een DMR-, YSF-, D-Star-, P25- en NXDN-hotspot op een ESP32-S3 met een klein scherm en een draaiknop. Werkt met elk Homebrew DMR-netwerk en installeer je vanuit je browser.</p>

[:material-usb-flash-drive: Installeren in de browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Snel aan de slag](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Andere manieren: [Installeren](install.md) · [Eerste instelling](setup.md) · [Wijzigingen](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="Het scherm van de hotspot tijdens een DMR-verbinding: roepnaam, naam, woonplaats, talkgroup en een kaart" width="320" height="170"></div>
</div>

</div>

Een DMR-, YSF-, D-Star-, P25- en NXDN-hotspot die in je broekzak past: een ESP32 met een MMDVM_HS-hat (ADF7021), wifi, een accu en een
scherm van 1,9". Deze **community edition** bouwt voort op de
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) van **PD2EMC & PD8JO** en voegt
ondersteuning toe voor elk Homebrew DMR-netwerk, talkgroupbeheer vanaf de hotspot zelf, betere
netwerkaudio en veel uitgebreidere diagnose.

## Wat je krijgt

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Elk Homebrew DMR-netwerk**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX en XLX, met de juiste poort, het juiste wachtwoord en de juiste opties voor elk netwerk, plus een fallback-master.

    [:octicons-arrow-right-24: Netwerken](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF en FCS, D-Star, M17, P25, NXDN**

    ---

    Eén spraakmodus tegelijk naast DMR, te wisselen met de knop, de webpagina of de console zonder herstart: YSF-reflectors en FCS-rooms, D-Star (DCS, XLX, XRF), M17, P25 en NXDN.

    [:octicons-arrow-right-24: Spraakmodi](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **C4FM-portofoon op DMR-talkgroups**

    ---

    Cross mode C4FM > DMR, zoals YSF2DMR op een Pi-Star: een Yaesu-portofoon in DN praat op één DMR-talkgroup via de DMR-login van de hotspot. De spraakbits worden verplaatst, niet gedecodeerd.

    [:octicons-arrow-right-24: Cross mode](crossmode.md)

-   :material-knob:{ .lg .middle } **Menu's op het scherm, met de knop**

    ---

    Talkgroups, het station koppelen dat je hoort, wifinetwerken, Vandaag, radio-instellingen, QR-code van de webpagina, helderheid en meer.

    [:octicons-arrow-right-24: Schermen](screens.md)

-   :material-cloud-download:{ .lg .middle } **Online updates, stabiel of bèta**

    ---

    De hotspot installeert zelf de nieuwste release, vanaf de knop of de webpagina, en houdt je instellingen vast. Kies het stabiele of het bètakanaal, of ga terug naar een eerdere versie.

    [:octicons-arrow-right-24: Bijwerken](update.md)

-   :material-translate:{ .lg .middle } **Webpagina in zeven talen**

    ---

    Webinterface en documentatie in het Engels, Spaans, Portugees, Italiaans, Frans, Japans en Nederlands.

    [:octicons-arrow-right-24: Webinterface](screens.md)

-   :material-console:{ .lg .middle } **Seriële console**

    ---

    Stel wifi, roepnaam, frequenties en netwerk in via USB, zonder de webinterface. `diag` en `stats` laten zien wat er gebeurt.

    [:octicons-arrow-right-24: Console](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, open hardware**

    ---

    Een open hotspotprint, gemaakt door deze community: ESP32-S3, MMDVM_HS-modem, scherm van 1,9", draaiknop, accu en USB-C op één print van 84 x 40 mm. Nog een prototype.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "Nieuw in v2026.12.08.1, op verzoek van gebruikers"
    FCS-rooms, XLX-reflectors op DMR en een C4FM-portofoon op DMR-talkgroups (C4FM > DMR). Nieuwe handleidingen: [Eerste stappen](quickstart.md) van nul tot de eerste verbinding, en [Spraakmodi](voice-modes.md) met de programmering van de portofoon voor DMR, C4FM, D-Star, P25 en NXDN. Zie de [Wijzigingen](changelog.md).


## Al in de lucht

Dit is geen project op papier. De kant-en-klare pocket-hotspot is uitverkocht op AliExpress, maar veel zendamateurs die hem kochten gebruiken deze firmware elke dag, in Brazilië, in Europa, in de Verenigde Staten, in India en elders, en anderen bouwen er zelf een uit losse onderdelen of met de open printplaten van dit project.

| | |
|---|---|
| ![Een pocket-hotspot met de Community Edition op BrandMeister](assets/uso/uso-mao.jpg) | ![Dezelfde hotspot op zijn geprinte standaard, tijdens het zenden](assets/uso/uso-mesa.jpg) |
| Een pocket-hotspot met de Community Edition op BrandMeister | Dezelfde hotspot op zijn geprinte standaard, tijdens het zenden (de gegevens van de beller zijn vervaagd) |

Bahia K9 (PY6MCD) gebruikt de pocket-hotspot met deze firmware elke dag. Zijn video's:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Op de motor, onderweg</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Thuis, oproepen uit de hele wereld</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menu en echotest met de portofoon</figcaption></figure></div>

<small>Video's van Bahia K9. Meer op zijn Instagram: [op de motor, onderweg](https://www.instagram.com/reel/DgvMBGiK17c/), [thuis, oproepen uit de hele wereld](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu en echotest met de portofoon](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## Hoe het werkt

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Installeren vanuit de browser**

Sluit de hotspot met een USB-kabel aan op een computer, open de [online installer](web-installer.md) in Chrome of Edge en druk op Installeren. Dat duurt ongeveer een minuut.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Verbind met je wifi**

De installer vraagt naar je wifi. Of verbind met je telefoon met het netwerk `MMDVM-Setup` en voeg daar je netwerk toe.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Roepnaam, ID en netwerk**

Stel op de webpagina van de hotspot je roepnaam, DMR ID en frequentie in en kies een netwerk. Poort en wachtwoord worden voor je ingevuld.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Programmeer de portofoon en praat**

Eén kanaal op de frequentie van de hotspot, colour code 1, timeslot 2. Roep de Parrot (9990) aan om jezelf terug te horen.

</div>

</div>

## Videohandleiding

<video controls preload="none" poster="../assets/video/tutorial-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-en.mp4"></video>

Ingesproken in het Engels, met ondertitels. Ook in het Spaans, Portugees, Italiaans, Frans en Japans.

De nieuwe functies, met een korte video per functie: [Video's](videos.md).

## En verder

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE en BrandMeister Manager**

    De talkgroups die nu actief zijn op BrandMeister, koppelen met één druk. Statische talkgroups op BrandMeister
    en TGIF vanaf de hotspot, met je eigen API-sleutel (op verzoek van gebruikers).

-   :material-swap-horizontal: **Talkgroups zonder de portofoon**

    Talkgroups koppelen en loskoppelen vanaf de hotspot: favorieten en de hele BrandMeister-lijst op het
    scherm, een talkgroup intikken met de knop, privé-oproepmodus, de lijst per land op de webpagina,
    en "één talkgroup tegelijk".

-   :material-waveform: **Schone netwerkaudio**

    Spraakframes gaan in het eigen tempo van de modem naar de portofoon, en maar één netwerkstroom tegelijk:
    geen hakkelende, robotachtige spraak meer.

-   :material-stethoscope: **Diagnose**

    Pingtijd naar de master, de reden van elke geweigerde login, audio-underruns, wifikwaliteit,
    geheugen: op de seriële console met `diag` en `stats`.
    Test van de netwerkjitter met een duidelijk oordeel, en een supportbestand waaruit elk wachtwoord is verwijderd
    (op verzoek van gebruikers).

-   :material-battery-charging: **Zuinig met de accu**

    De CPU gaat langzamer en wifi slaapt zolang er niets gebeurt.

-   :material-image-edit: **Je eigen opstartscherm**

    Je roepnaam of een afbeelding als de hotspot opstart, in te stellen op de webpagina (op verzoek van gebruikers).

-   :material-folder-account: **Profielen**

    Tot 5 profielen met de netwerk- en radio-instellingen van elke plek, geladen met de knop zonder
    herstart (op verzoek van gebruikers).

-   :material-tune-vertical: **Kalibratie en commando's op afstand**

    Stem de modem af op de BER van je portofoon met de knop, en bedien de hotspot met privé-oproepen
    vanaf je portofoon (op verzoek van gebruikers).

-   :material-account-voice: **Live Caller en APRS-IS**

    Een schermvullende pagina met wie er praat, voor een tablet of telefoon, en je positie op de APRS-kaart
    via internet (op verzoek van gebruikers).

</div>

## Ondersteunde hardware

| Print | Display | Build |
|---|---|---|
| Commerciële pocket-hotspot (met een LilyGO **T-Display-S3** erin, MMDVM_HS_Hat, accu) | 1,9" ST7789 TFT 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | 0,96" SSD1306 OLED | `eth-elite` |
| [CE Pocket](pocket.md) (open print gemaakt door deze community, **prototype**) | 1,9" ST7789 TFT 320×170 | `tdisplay-s3` |

!!! note "Ter nagedachtenis aan PU4BLA"
    Deze editie is opgedragen aan Gustavo, PU4BLA (Silent Key, 2024), wiens YouTube-video's een generatie Braziliaanse zendamateurs leerden MMDVM-hotspots te bouwen en DMR te gebruiken. [Lees het eerbetoon](in-memory.md).

!!! info "Niet de officiële versie"
    Deze editie wordt onderhouden door de community (hoofdbijdrager: PU2TQF). Alle eer voor de
    originele software gaat naar PD2EMC & PD8JO. Meld problemen met deze editie in
    [onze issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), niet bij de oorspronkelijke auteurs.

<div class="ce-community" markdown>

<div class="ce-community__text" markdown>
<p class="ce-community__title">Gemaakt met de community</p>

Foutmeldingen, tests op andere netwerken, vertalingen en foto's van andere printen helpen allemaal. De meeste nieuwe functies kwamen voort uit verzoeken van gebruikers.

</div>

<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Een probleem melden](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Zo draag je bij](contributing.md){ .md-button }
[:material-map-marker-radius: Communitykaart](map.md){ .md-button }

</div>

</div>

## Licentie

Gratis voor gelicentieerde zendamateurs, voor niet-commercieel gebruik. **Geen commercieel gebruik** (apparaten
met deze firmware verkopen, geld vragen voor installatie of ondersteuning) zonder schriftelijke toestemming van PD2EMC
en PD8JO. Zie [Credits en licentie](credits.md).
