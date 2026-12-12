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
<p class="ce-kicker"><span class="ce-live"></span>Community firmware for amateur radio hotspots</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">Your radio on every digital voice network, from a hotspot that fits in a pocket.</p>
<p class="ce-hero2__pitch">A DMR, YSF, D-Star, P25, NXDN and M17 hotspot on an ESP32-S3 with a small colour screen and a knob. It works with every Homebrew DMR network and installs from your browser in about a minute.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Install in the browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Quick start](quickstart.md){ .md-button }
[:material-play-circle: Watch the overview](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Free for licensed hams</li><li>No Raspberry Pi</li><li>Seven languages</li><li>Community project</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="The hotspot screen, cycling through real screenshots of the firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="assets/screens/tft-call.png" data-cap="A DMR call on TG 91" alt="" width="320" height="170" decoding="async">
<img src="assets/screens/tft-lang-en.png" data-cap="Seven languages on the screen" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-network.png" data-cap="Connected to BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-mode-menu.png" data-cap="Switch modes with no restart" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-xlx-home.png" data-cap="An XLX reflector on DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-radio.png" data-cap="Radio setup: program your channel" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-update.png" data-cap="Online update, stable or beta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="assets/screens/tft-bootlogo.png" data-cap="Your callsign at boot" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>A DMR call on TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">voice modes, one hotspot</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">DMR networks ready to pick</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">languages on the screen and the web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">to install, from the browser</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Overview</p>
<h2>See everything it does</h2>
<p>Narrated by PU2TQF, with captions: install, setup, networks, talkgroups, the screens, online update, battery, diagnostics and the voice modes.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="See everything it does">
<button type="button" aria-selected="true" data-src="assets/video/completo-en.mp4" data-poster="assets/video/completo-poster-en.jpg" data-cap="Every feature in one video, updated for the voice modes, FCS rooms, XLX on DMR, C4FM &gt; DMR, BM LIVE, profiles and calibration.">Full overview <small>11 min</small></button>
<button type="button" aria-selected="false" data-src="assets/video/guia-en.mp4" data-poster="assets/video/guia-poster-en.jpg" data-cap="The device outside and inside, every DMR network, the five voice modes and a real call on TG 91.">Complete guide <small>11 min</small></button>
<button type="button" aria-selected="false" data-src="assets/video/pocket-en.mp4" data-poster="assets/video/pocket-poster-en.jpg" data-cap="Why the open board exists and how it works inside, with 3D renders of the real design files.">CE Pocket board <small>5 min</small></button>
</div>
<video controls playsinline preload="none" poster="assets/video/completo-poster-en.jpg" src="assets/video/completo-en.mp4"></video>
<p class="ce-player__cap">Every feature in one video, updated for the voice modes, FCS rooms, XLX on DMR, C4FM &gt; DMR, BM LIVE, profiles and calibration.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[All the videos, and one short video per feature :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">How it works</p>
<h2>From the box to your first call in three steps</h2>
<p>No Raspberry Pi, no SD card image, no command line.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Install from the browser</h3>

Plug the hotspot into a computer with a USB cable, open the [online installer](web-installer.md) in Chrome or Edge and click Install. It takes about a minute.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi and callsign</h3>

The installer asks for your Wi-Fi (or join `MMDVM-Setup` from your phone). On the hotspot's web page, enter your callsign, DMR ID and frequency, and pick a network: port and password are filled in. [First setup](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Program the radio and talk</h3>

One channel on the hotspot frequency, colour code 1, time slot 2. Call the Parrot (9990) to hear your own voice. [Quick start](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Voice modes</p>
<h2>Whatever radio you have, it has a mode here</h2>
<p>The hotspot runs one mode at a time and switches in about a second from the knob, the web page or the console, with no restart. Each mode has a wiki page: the story, the radios, the networks and a step by step setup.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroups and XLX</strong><span class="ce-mode__d">Any DMR radio. BrandMeister, TGIF, FreeDMR and every Homebrew network, plus XLX modules.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>YSF reflectors and FCS rooms</strong><span class="ce-mode__d">Yaesu System Fusion radios: FT5D, FT3D, FTM-300D, FT-70D and others.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS and XRF</strong><span class="ce-mode__d">Icom D-STAR radios: ID-52, ID-50, IC-705, IC-9700 and others.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>P25 reflectors</strong><span class="ce-mode__d">Phase 1 radios, often used public-safety sets. The reflector number is the talkgroup.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>NXDN reflectors</strong><span class="ce-mode__d">Kenwood NXDN and Icom IDAS radios, on NXDN 4800.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>The open mode</strong><span class="ce-mode__d">Codec 2 and the M17 reflectors, modules A to Z, with an echo and a parrot test.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Cross mode</strong><span class="ce-mode__d">A Yaesu radio in DN talks on a DMR talkgroup, like YSF2DMR on a Pi-Star.</span><span class="ce-mode__go">Read the wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>Which mode, which radio?</strong><span class="ce-mode__d">Start from the radio you own. The wiki also has ready codeplugs.</span><span class="ce-mode__go">Open the wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Networks</p>
<h2>Every network, already filled in</h2>
<p>Every Homebrew DMR network speaks the same protocol, so the hotspot connects to all of them the same way. Pick a master from the list: the port and public password are filled in for you.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">DMR networks</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

Plus a fallback master. Static talkgroups on BrandMeister and TGIF from the hotspot with your API key, and BM LIVE: the talkgroups active right now, push to join. [Networks](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Reflectors for the other modes</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Pick from the built-in lists, keep favourites or type a number with the knob. [Voice modes](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">And also</p>
<h2>Made for daily use</h2>
<p>Most of these came from users' requests.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroups without the radio</h3>
<p>Favourites, the full BrandMeister list, type a talkgroup with the knob, private calls, and link the station you hear.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>The talkgroups active on BrandMeister right now, on the screen. Push to connect.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Online update</h3>
<p>Stable or beta channel, from the knob or the web page. Your settings stay, and you can go back to an earlier version.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Clean network audio</h3>
<p>Voice frames reach the radio at the modem's own pace, one network stream at a time. No more choppy, robotic voice.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS and GPS over DMR <span class="ce-new">new</span></h3>
<p>Data calls pass through, as on Pi-Star: BrandMeister SMS and GPS positions to APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnostics</h3>
<p>Ping to the master, the reason for a refused login, audio underruns, Wi-Fi quality, a jitter test and a support file without passwords.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Profiles</h3>
<p>Up to five profiles with the network and radio settings of each place, loaded from the knob with no restart.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Easy on the battery</h3>
<p>The CPU slows down and Wi-Fi sleeps while nothing happens. When the cell is empty the hotspot shuts down cleanly.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hardware</p>
<h2>Ready-made, from parts or an open board</h2>
<p>The hotspot is an ESP32-S3 with a colour screen plus an MMDVM_HS modem, the same modem Pi-Star hotspots use. Pick the way that suits you.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Sold out</span><img src="assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Ready-made pocket hotspot</strong><span>1.9&quot; screen, knob and battery. Sold out on AliExpress, but many units run this firmware every day.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">DIY</span><img src="assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Build it from parts</strong><span>A LilyGO T-Display-S3, an MMDVM_HS simplex modem and eight wires. Knob and battery are optional.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Prototype</span><img src="assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>An open board made by this community: everything on one 84 x 40 mm board, soldered by the factory. Not built yet.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Design</span><img src="assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>The lowest cost build: three ready-made modules on a simple through hole board. About US$ 24 to 45.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Design</span><img src="assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>A 4&quot; touch screen for the desk, from ready-made modules and jumpers. No board to order.</span></span></a>
</div>
<div class="ce-more" markdown>

It also runs on the ETH-Elite ESP32-S3 with a JumboSPOT and a 0.96" OLED. Shopping list and wiring: [Build your own](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Raspberry Pi</p>
<h2>Already have a Pi-Star or WPSD hotspot?</h2>
<p>QRV is the sister project for the Raspberry Pi with an MMDVM hat: a radio-style web panel, every mode including M17, cross-mode C4FM to DMR and modem firmware updates from the browser. It installs next to Pi-Star / WPSD and switches back with one command.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="qrv/"><span class="ce-hwcard__img"><span class="ce-badge">QRV</span><img src="assets/qrv/panel.jpg" alt="" width="1600" height="900" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>QRV Hotspot for the Raspberry Pi</strong><span>Same community, same languages, on the hardware you already have. Free software (GPL).</span></span></a>
</div>
<div class="ce-more" markdown>

[Meet QRV](qrv.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Already on the air</p>
<h2>Not a project on paper</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="assets/uso/uso-mao.jpg" alt="A pocket hotspot running the Community Edition on BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>A pocket hotspot running the Community Edition on BrandMeister</figcaption></figure>
<figure><img src="assets/uso/uso-mesa.jpg" alt="The same hotspot on its printed stand, transmitting a call" loading="lazy" decoding="async"><figcaption>The same hotspot on its printed stand, transmitting a call (the caller's details are blurred)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

The ready-made pocket hotspot sold out on AliExpress, but many hams who bought it now run this firmware every day, in Brazil, in Europe, in the United States, in India and elsewhere, and others build their own from parts or with the open boards of this project.

Bahia K9 (PY6MCD) uses the pocket hotspot with this firmware every day. His videos:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="assets/uso/bahia-DgvMBGiK17c.jpg"><source src="assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>On the motorbike, on the road</figcaption></figure>
<figure><video controls playsinline preload="none" poster="assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>At home, calls from all over the world</figcaption></figure>
<figure><video controls playsinline preload="none" poster="assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menu and echo test with the radio</figcaption></figure>
<figure><video controls playsinline preload="none" poster="assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>The pocket hotspot at M0FXB, with the original firmware</figcaption></figure>
</div>

Videos by Bahia K9. More on his Instagram: [on the motorbike, on the road](https://www.instagram.com/reel/DgvMBGiK17c/), [at home, calls from all over the world](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu and echo test with the radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Video by M0FXB (HamTech), on [YouTube](https://youtube.com/shorts/y2wPYk4XM8g): the same pocket hotspot running the original ESP32 MMDVM Hotspot firmware by PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">What's new</p>
<h2>Latest releases</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Network audio on strict radios</strong><span>Network calls now reach radios such as the TYT MD380, with mobile station sync as MMDVMHost does.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS and GPS over DMR</strong><span>BrandMeister SMS and GPS to APRS pass through the hotspot, plus a transmit time limit.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>The open digital voice mode, through the M17 reflectors, with an echo and a parrot test.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Dutch and the BrandMeister Edition</strong><span>Seven languages on the screen, and the lightest build: DMR on BrandMeister only.</span></li>
</ol>
<div class="ce-more" markdown>

[Full changelog :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Credits</p>
<h2>Built on the work of others, made with the community</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Credits
{: .ce-credits__title }

The original software, the [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), is by **PD2EMC (Einstein) & PD8JO**. This edition would not exist without their work, and their credits stay in the code, the web page and the boot screen.

Community Edition: main contributor **PU2TQF**. PD2EMC (Einstein), the original author, also helps this edition with ideas and tests. Thanks also to CA6JAU (MMDVM_HS firmware), G4KLX (MMDVMHost and DMRGateway) and the network teams.

This is not the official version: report problems with this edition in [our issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), not to the original authors. [Credits and license](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

In memory of PU4BLA
{: .ce-credits__title }

This edition is dedicated to Gustavo, PU4BLA (Silent Key, 2024), whose videos taught a generation of Brazilian hams to build MMDVM hotspots and use DMR. [Read the tribute](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Made with the community</p>

Bug reports, tests on other networks, translations and photos of other boards all help. Most of the new features came from users' requests.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Report a problem](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: How to contribute](contributing.md){ .md-button }
[:material-map-marker-radius: Community map](map.md){ .md-button }

</div>
</div>

Free for licensed radio amateurs, for non-commercial use. **No commercial use** (selling devices with this firmware, charging for installation or support) without the written consent of PD2EMC and PD8JO. See [Credits and license](credits.md).
{: .ce-license }

</section>

</div>
