---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-home" markdown>

<section class="ce-hero2" aria-labelledby="ce-title" markdown>
<canvas class="ce-hero2__bg" aria-hidden="true"></canvas>
<div class="ce-hero2__grid" markdown>
<div class="ce-hero2__text" markdown>
<p class="ce-kicker"><span class="ce-live"></span>Community-firmware voor zendamateur-hotspots</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">Je portofoon op elk digitaal spraaknetwerk, met een hotspot die in je broekzak past.</p>
<p class="ce-hero2__pitch">Een DMR-, YSF-, D-Star-, P25-, NXDN- en M17-hotspot op een ESP32-S3 met een klein kleurenscherm en een draaiknop. Werkt met elk Homebrew DMR-netwerk en installeer je in ongeveer een minuut vanuit je browser.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Installeren in de browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Snel aan de slag](quickstart.md){ .md-button }
[:material-play-circle: Bekijk de video](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Gratis voor zendamateurs</li><li>Geen Raspberry Pi</li><li>Zeven talen</li><li>Communityproject</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="Het scherm van de hotspot, met echte schermafbeeldingen van de firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="Een DMR-verbinding op TG 91" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-nl.png" data-cap="Zeven talen op het scherm" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="Verbonden met BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="Wissel van modus zonder herstart" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="Een XLX-reflector op DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="Radio-instelling: programmeer je kanaal" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="Online update, stabiel of bèta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="Je roepnaam bij het opstarten" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>Een DMR-verbinding op TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">spraakmodi in één hotspot</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">DMR-netwerken klaar om te kiezen</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">talen op het scherm en het web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">om te installeren, vanuit de browser</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Overzicht</p>
<h2>Zie alles wat hij doet</h2>
<p>Ingesproken door PU2TQF, met ondertitels. Er is (nog) geen Nederlandse versie: deze video's zijn in het Engels.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="Zie alles wat hij doet">
<button type="button" aria-selected="true" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="In het Engels, met ondertitels: elke functie in één video, bijgewerkt met de spraakmodi, FCS-rooms, XLX op DMR en C4FM &gt; DMR.">Volledig overzicht <small>11 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/tutorial-en.mp4" data-poster="../assets/video/tutorial-poster-en.jpg" data-cap="In het Engels: installeren, instellen, netwerken, talkgroups, schermen en diagnose.">Handleiding <small>4 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/pocket-en.mp4" data-poster="../assets/video/pocket-poster-en.jpg" data-cap="In het Engels: waarom de open print er is en hoe hij van binnen werkt, met 3D-renders van de echte ontwerpbestanden.">De CE Pocket-print <small>5 min</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/completo-poster-en.jpg" src="../assets/video/completo-en.mp4"></video>
<p class="ce-player__cap">In het Engels, met ondertitels: elke functie in één video, bijgewerkt met de spraakmodi, FCS-rooms, XLX op DMR en C4FM &gt; DMR.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[Alle video's, en een korte video per functie :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hoe het werkt</p>
<h2>Van de doos naar je eerste verbinding in drie stappen</h2>
<p>Geen Raspberry Pi, geen SD-kaartimage, geen opdrachtregel.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Installeer vanuit de browser</h3>

Sluit de hotspot met een USB-kabel aan op een computer, open de [online installer](web-installer.md) in Chrome of Edge en druk op Installeren. Dat duurt ongeveer een minuut.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wifi en roepnaam</h3>

De installer vraagt naar je wifi (of verbind met je telefoon met `MMDVM-Setup`). Stel op de webpagina van de hotspot je roepnaam, DMR ID en frequentie in en kies een netwerk: poort en wachtwoord worden voor je ingevuld. [Eerste instelling](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Programmeer de portofoon en praat</h3>

Eén kanaal op de frequentie van de hotspot, colour code 1, timeslot 2. Roep de Parrot (9990) aan om je eigen stem terug te horen. [Snel aan de slag](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Spraakmodi</p>
<h2>Welke portofoon je ook hebt, hier is een modus voor</h2>
<p>De hotspot draait één modus tegelijk en wisselt in ongeveer een seconde via de draaiknop, de webpagina of de console, zonder herstart. Elke modus heeft een wikipagina: de geschiedenis, de portofoons, de netwerken en een stapsgewijze instelling.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroups en XLX</strong><span class="ce-mode__d">Elke DMR-portofoon. BrandMeister, TGIF, FreeDMR en elk Homebrew-netwerk, plus XLX-modules.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>YSF-reflectors en FCS-rooms</strong><span class="ce-mode__d">Yaesu System Fusion-portofoons: FT5D, FT3D, FTM-300D, FT-70D en andere.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS en XRF</strong><span class="ce-mode__d">Icom D-STAR-portofoons: ID-52, ID-50, IC-705, IC-9700 en andere.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>P25-reflectors</strong><span class="ce-mode__d">Fase 1-portofoons, vaak gebruikte hulpdienstportofoons. Het reflectornummer is de talkgroup.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>NXDN-reflectors</strong><span class="ce-mode__d">Kenwood NXDN- en Icom IDAS-portofoons, op NXDN 4800.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>De open modus</strong><span class="ce-mode__d">Codec 2 en de M17-reflectors, modules A tot Z, met een echotest en een parrottest.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Cross-modus</strong><span class="ce-mode__d">Een Yaesu-portofoon in DN praat op een DMR-talkgroup, zoals YSF2DMR op een Pi-Star.</span><span class="ce-mode__go">Lees de wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>Welke modus, welke portofoon?</strong><span class="ce-mode__d">Begin bij de portofoon die je hebt. De wiki heeft ook kant-en-klare codeplugs.</span><span class="ce-mode__go">Open de wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Netwerken</p>
<h2>Elk netwerk, al ingevuld</h2>
<p>Elk Homebrew DMR-netwerk spreekt hetzelfde protocol, dus de hotspot verbindt met allemaal op dezelfde manier. Kies een master uit de lijst: poort en openbaar wachtwoord worden voor je ingevuld.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">DMR-netwerken</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

Plus een reservemaster. Statische talkgroups op BrandMeister en TGIF vanaf de hotspot met je API-sleutel, en BM LIVE: de talkgroups die nu actief zijn, druk om mee te doen. [Netwerken](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Reflectors voor de andere modi</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Kies uit de ingebouwde lijsten, bewaar favorieten of typ een nummer met de draaiknop. [Spraakmodi](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">En verder</p>
<h2>Gemaakt voor dagelijks gebruik</h2>
<p>Het meeste hiervan kwam voort uit verzoeken van gebruikers.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroups zonder portofoon</h3>
<p>Favorieten, de volledige BrandMeister-lijst, een talkgroup intypen met de draaiknop, privé-oproepen en het station koppelen dat je hoort.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>De talkgroups die nu actief zijn op BrandMeister, op het scherm. Druk om te verbinden.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Online update</h3>
<p>Stabiel of bèta, via de draaiknop of de webpagina. Je instellingen blijven, en je kunt terug naar een eerdere versie.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Schone netwerkaudio</h3>
<p>Spraakframes bereiken de portofoon in het tempo van de modem zelf, één netwerkstroom tegelijk. Geen haperende, robotachtige stem meer.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS en GPS via DMR <span class="ce-new">nieuw</span></h3>
<p>Data-oproepen gaan door de hotspot, zoals op een Pi-Star: BrandMeister-SMS en GPS-posities naar APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnose</h3>
<p>Ping naar de master, de reden van een geweigerde login, audio-underruns, wifikwaliteit, een jittertest en een supportbestand zonder wachtwoorden.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Profielen</h3>
<p>Tot vijf profielen met de netwerk- en radio-instellingen van elke plek, geladen met de draaiknop zonder herstart.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Zuinig met de accu</h3>
<p>De CPU vertraagt en wifi slaapt als er niets gebeurt. Is de accu leeg, dan schakelt de hotspot netjes uit.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hardware</p>
<h2>Kant-en-klaar, uit onderdelen of op een open print</h2>
<p>De hotspot is een ESP32-S3 met kleurenscherm plus een MMDVM_HS-modem, dezelfde modem als in Pi-Star-hotspots. Kies wat bij je past.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Uitverkocht</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Kant-en-klare pocket-hotspot</strong><span>1,9&quot;-scherm, draaiknop en accu. Uitverkocht op AliExpress, maar veel exemplaren draaien elke dag deze firmware.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">Zelfbouw</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Bouw hem uit onderdelen</strong><span>Een LilyGO T-Display-S3, een MMDVM_HS-simplexmodem en acht draadjes. Draaiknop en accu zijn optioneel.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Prototype</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>Een open print gemaakt door deze community: alles op één print van 84 x 40 mm, door de fabriek gesoldeerd. Nog niet gebouwd.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Ontwerp</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>De goedkoopste bouw: drie kant-en-klare modules op een eenvoudige through-hole-print. Ongeveer US$ 24 tot 45.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Ontwerp</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>Een 4&quot;-touchscreen voor op het bureau, met kant-en-klare modules en jumperdraadjes. Geen print om te bestellen.</span></span></a>
</div>
<div class="ce-more" markdown>

Hij draait ook op de ETH-Elite ESP32-S3 met een JumboSPOT en een 0,96"-OLED. Boodschappenlijst en bedrading: [Zelf bouwen](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Al in de lucht</p>
<h2>Geen project op papier</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="Een pocket-hotspot met de Community Edition op BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>Een pocket-hotspot met de Community Edition op BrandMeister</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="Dezelfde hotspot op zijn geprinte standaard, tijdens het zenden" loading="lazy" decoding="async"><figcaption>Dezelfde hotspot op zijn geprinte standaard, tijdens het zenden (de gegevens van de beller zijn vervaagd)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

De kant-en-klare pocket-hotspot is uitverkocht op AliExpress, maar veel zendamateurs die hem kochten gebruiken deze firmware elke dag, in Brazilië, in Europa, in de Verenigde Staten, in India en elders, en anderen bouwen er zelf een uit losse onderdelen of met de open printplaten van dit project.

Bahia K9 (PY6MCD) gebruikt de pocket-hotspot met deze firmware elke dag. Zijn video's:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>Op de motor, onderweg</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>Thuis, oproepen uit de hele wereld</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menu en echotest met de portofoon</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>De zakhotspot van M0FXB, met de originele firmware</figcaption></figure>
</div>

Video's van Bahia K9. Meer op zijn Instagram: [op de motor, onderweg](https://www.instagram.com/reel/DgvMBGiK17c/), [thuis, oproepen uit de hele wereld](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu en echotest met de portofoon](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Video van M0FXB (HamTech), op [YouTube](https://youtube.com/shorts/y2wPYk4XM8g): dezelfde zakhotspot met de originele ESP32 MMDVM Hotspot-firmware van PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Nieuw</p>
<h2>Nieuwste versies</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Netwerkaudio op strenge portofoons</strong><span>Oproepen uit het netwerk bereiken nu portofoons zoals de TYT MD380, met mobile station-sync zoals MMDVMHost dat doet.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS en GPS via DMR</strong><span>BrandMeister-SMS en GPS naar APRS gaan door de hotspot, plus een maximale zendtijd.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>De open digitale spraakmodus, via de M17-reflectors, met een echotest en een parrottest.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Nederlands en de BrandMeister Edition</strong><span>Zeven talen op het scherm, en de lichtste build: alleen DMR op BrandMeister.</span></li>
</ol>
<div class="ce-more" markdown>

[Alle wijzigingen :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Dank</p>
<h2>Gebouwd op het werk van anderen, gemaakt met de community</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Dank
{: .ce-credits__title }

De originele software, de [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), is van **PD2EMC (Einstein) & PD8JO**. Deze editie zou niet bestaan zonder hun werk, en hun vermelding blijft in de code, de webpagina en het opstartscherm.

Community Edition: belangrijkste bijdrager **PU2TQF**. PD2EMC (Einstein), de oorspronkelijke auteur, helpt deze editie ook met ideeën en tests. Ook dank aan CA6JAU (MMDVM_HS-firmware), G4KLX (MMDVMHost en DMRGateway) en de netwerkteams.

Niet de officiële versie: meld problemen met deze editie in [onze issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), niet bij de oorspronkelijke auteurs. [Dank en licentie](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

Ter nagedachtenis aan PU4BLA
{: .ce-credits__title }

Deze editie is opgedragen aan Gustavo, PU4BLA (Silent Key, 2024), wiens YouTube-video's een generatie Braziliaanse zendamateurs leerden MMDVM-hotspots te bouwen en DMR te gebruiken. [Lees het eerbetoon](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Gemaakt met de community</p>

Foutmeldingen, tests op andere netwerken, vertalingen en foto's van andere printen helpen allemaal. De meeste nieuwe functies kwamen voort uit verzoeken van gebruikers.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Een probleem melden](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Bijdragen](contributing.md){ .md-button }
[:material-map-marker-radius: Communitykaart](map.md){ .md-button }

</div>
</div>

Gratis voor gelicentieerde zendamateurs, voor niet-commercieel gebruik. **Geen commercieel gebruik** (apparaten met deze firmware verkopen, geld vragen voor installatie of ondersteuning) zonder schriftelijke toestemming van PD2EMC en PD8JO. Zie [Dank en licentie](credits.md).
{: .ce-license }

</section>

</div>
