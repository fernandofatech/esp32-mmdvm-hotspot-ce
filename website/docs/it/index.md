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
<p class="ce-kicker"><span class="ce-live"></span>Firmware della comunità per hotspot radioamatoriali</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">La tua radio su tutte le reti di voce digitale, con un hotspot che sta in tasca.</p>
<p class="ce-hero2__pitch">Un hotspot DMR, YSF, D-Star, P25, NXDN e M17 su un ESP32-S3 con un piccolo schermo a colori e una manopola. Funziona con tutte le reti DMR Homebrew e si installa dal browser in circa un minuto.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Installa dal browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primi passi](quickstart.md){ .md-button }
[:material-play-circle: Guarda il video](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Gratis per i radioamatori</li><li>Senza Raspberry Pi</li><li>Sette lingue</li><li>Progetto della comunità</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="Lo schermo dell'hotspot, che scorre tra vere schermate del firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="Una chiamata DMR sul TG 91" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-it.png" data-cap="Sette lingue sullo schermo" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="Connesso a BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="Cambia modo senza riavviare" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="Un riflettore XLX in DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="Impostazioni radio: programma il tuo canale" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="Aggiornamento online, stabile o beta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="Il tuo nominativo all'avvio" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>Una chiamata DMR sul TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">modi voce in un solo hotspot</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">reti DMR pronte da scegliere</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">lingue sullo schermo e sul web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">per installare, dal browser</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Panoramica</p>
<h2>Guarda tutto quello che fa</h2>
<p>Narrato da PU2TQF, con sottotitoli. Il tutorial e le novità sono in italiano; il video completo di 11 minuti per ora esiste solo in inglese e in portoghese.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="Guarda tutto quello che fa">
<button type="button" aria-selected="true" data-src="../assets/video/tutorial-it.mp4" data-poster="../assets/video/tutorial-poster-it.jpg" data-cap="In italiano: installazione, configurazione, reti, talkgroup, schermate e diagnostica.">Tutorial <small>4 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/novidades-it.mp4" data-poster="../assets/video/novidades-poster-it.jpg" data-cap="In italiano: il menu della manopola, l'aggiornamento online, l'interfaccia web in più lingue, la batteria e il Wi-Fi nell'installer.">Novità <small>3 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="Narrato in inglese, con sottotitoli: tutte le funzioni, compresi i modi voce, le stanze FCS, XLX in DMR e C4FM &gt; DMR.">Video completo (inglese) <small>11 min</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/tutorial-poster-it.jpg" src="../assets/video/tutorial-it.mp4"></video>
<p class="ce-player__cap">In italiano: installazione, configurazione, reti, talkgroup, schermate e diagnostica.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[Tutti i video, e uno breve per ogni funzione :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Come funziona</p>
<h2>Dalla scatola alla prima chiamata in tre passi</h2>
<p>Niente Raspberry Pi, niente immagine su scheda SD, niente riga di comando.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Installa dal browser</h3>

Collega l'hotspot a un computer con un cavo USB, apri l'[installer online](web-installer.md) in Chrome o Edge e premi Installa. Ci vuole circa un minuto.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi e nominativo</h3>

L'installer chiede il tuo Wi-Fi (oppure collegati con il telefono alla rete `MMDVM-Setup`). Nella pagina web dell'hotspot inserisci nominativo, ID DMR e frequenza, poi scegli una rete: porta e password sono già compilate. [Prima configurazione](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Programma la radio e parla</h3>

Un canale sulla frequenza dell'hotspot, color code 1, time slot 2. Chiama il Parrot (9990) per riascoltare la tua voce. [Primi passi](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Modi voce</p>
<h2>Qualunque radio tu abbia, qui c'è il suo modo</h2>
<p>L'hotspot usa un modo alla volta e cambia in circa un secondo dalla manopola, dalla pagina web o dalla console, senza riavviare. Ogni modo ha la sua pagina nel wiki: la storia, le radio, le reti e la configurazione passo per passo.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroup e XLX</strong><span class="ce-mode__d">Qualsiasi radio DMR. BrandMeister, TGIF, FreeDMR e tutte le reti Homebrew, più i moduli XLX.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>Riflettori YSF e stanze FCS</strong><span class="ce-mode__d">Radio Yaesu System Fusion: FT5D, FT3D, FTM-300D, FT-70D e altre.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS e XRF</strong><span class="ce-mode__d">Radio Icom D-STAR: ID-52, ID-50, IC-705, IC-9700 e altre.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>Riflettori P25</strong><span class="ce-mode__d">Radio fase 1, spesso apparati usati della sicurezza pubblica. Il numero del riflettore è il talkgroup.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>Riflettori NXDN</strong><span class="ce-mode__d">Radio Kenwood NXDN e Icom IDAS, in NXDN 4800.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>Il modo aperto</strong><span class="ce-mode__d">Codec 2 e i riflettori M17, moduli dalla A alla Z, con test eco e Parrot.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Modo incrociato</strong><span class="ce-mode__d">Una radio Yaesu in DN parla su un talkgroup DMR, come YSF2DMR su un Pi-Star.</span><span class="ce-mode__go">Leggi il wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>Quale modo, quale radio?</strong><span class="ce-mode__d">Parti dalla radio che hai. Nel wiki ci sono anche codeplug pronti.</span><span class="ce-mode__go">Apri il wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Reti</p>
<h2>Tutte le reti, già compilate</h2>
<p>Tutte le reti DMR Homebrew parlano lo stesso protocollo, quindi l'hotspot si collega a tutte nello stesso modo. Scegli un master dalla lista: porta e password pubblica sono compilate per te.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">Reti DMR</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

Più un master di riserva. Talkgroup statici su BrandMeister e TGIF dall'hotspot con la tua chiave API, e BM LIVE: i talkgroup attivi in questo momento, premi per entrare. [Reti](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Riflettori per gli altri modi</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Scegli dalle liste incluse, tieni i preferiti o digita un numero con la manopola. [Modi voce](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">E inoltre</p>
<h2>Fatto per l'uso di tutti i giorni</h2>
<p>La maggior parte di queste funzioni è nata da richieste degli utenti.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroup senza la radio</h3>
<p>Preferiti, l'elenco completo di BrandMeister, digitare un talkgroup con la manopola, chiamate private e collegare la stazione che stai ascoltando.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>I talkgroup attivi in questo momento su BrandMeister, sullo schermo. Premi per collegarti.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Aggiornamento online</h3>
<p>Canale stabile o beta, dalla manopola o dalla pagina web. Le impostazioni restano e puoi tornare a una versione precedente.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Audio di rete pulito</h3>
<p>I frame voce arrivano alla radio al ritmo del modem, un flusso di rete alla volta. Basta voce a scatti e robotica.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS e GPS in DMR <span class="ce-new">nuovo</span></h3>
<p>Le chiamate dati passano dall'hotspot, come su un Pi-Star: SMS di BrandMeister e posizioni GPS verso APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnostica</h3>
<p>Ping al master, il motivo di un login rifiutato, underrun audio, qualità del Wi-Fi, un test di jitter e un file di supporto senza password.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Profili</h3>
<p>Fino a cinque profili con le impostazioni di rete e radio di ogni luogo, caricati con la manopola senza riavviare.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Attento alla batteria</h3>
<p>La CPU rallenta e il Wi-Fi riposa quando non succede nulla. Con la cella scarica, l'hotspot si spegne in modo pulito.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hardware</p>
<h2>Già pronto, con i componenti o su una scheda aperta</h2>
<p>L'hotspot è un ESP32-S3 con schermo a colori più un modem MMDVM_HS, lo stesso modem degli hotspot Pi-Star. Scegli la strada che fa per te.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Esaurito</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Hotspot tascabile pronto</strong><span>Schermo da 1,9&quot;, manopola e batteria. Esaurito su AliExpress, ma molti esemplari usano questo firmware ogni giorno.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">Fai da te</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Costruiscilo con i componenti</strong><span>Una LilyGO T-Display-S3, un modem MMDVM_HS simplex e otto fili. Manopola e batteria facoltative.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Prototipo</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>Una scheda aperta fatta da questa comunità: tutto su una sola scheda da 84 x 40 mm, saldata in fabbrica. Non ancora assemblata.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Progetto</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>La versione più economica: tre moduli pronti su una semplice scheda a fori passanti. Circa 24-45 US$.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Progetto</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>Uno schermo touch da 4&quot; per la scrivania, con moduli pronti e cavetti jumper. Nessuna scheda da ordinare.</span></span></a>
</div>
<div class="ce-more" markdown>

Funziona anche sulla ETH-Elite ESP32-S3 con JumboSPOT e OLED da 0,96". Lista della spesa e collegamenti: [Costruisci il tuo](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Già in onda</p>
<h2>Non è un progetto sulla carta</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="Un hotspot tascabile con la Community Edition su BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>Un hotspot tascabile con la Community Edition su BrandMeister</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="Lo stesso hotspot sul suo supporto stampato, mentre trasmette una chiamata" loading="lazy" decoding="async"><figcaption>Lo stesso hotspot sul suo supporto stampato, mentre trasmette una chiamata (i dati di chi chiama sono sfocati)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

L'hotspot tascabile già pronto è esaurito su AliExpress, ma molti radioamatori che lo hanno comprato usano questo firmware ogni giorno, in Brasile, in Europa, negli Stati Uniti, in India e altrove, e altri costruiscono il proprio con i componenti o con le schede aperte di questo progetto.

Bahia K9 (PY6MCD) usa l'hotspot tascabile con questo firmware ogni giorno. I suoi video:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>In moto, su strada</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>A casa, chiamate da tutto il mondo</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menu e test eco con la radio</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>L'hotspot tascabile di M0FXB, con il firmware originale</figcaption></figure>
</div>

Video di Bahia K9. Altro sul suo Instagram: [in moto, su strada](https://www.instagram.com/reel/DgvMBGiK17c/), [a casa, chiamate da tutto il mondo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu e test eco con la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Video di M0FXB (HamTech), su [YouTube](https://youtube.com/shorts/y2wPYk4XM8g): lo stesso hotspot tascabile con il firmware originale ESP32 MMDVM Hotspot, di PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Novità</p>
<h2>Ultime versioni</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Audio di rete sulle radio esigenti</strong><span>Le chiamate dalla rete ora arrivano a radio come la TYT MD380, con il sync da stazione mobile, come fa MMDVMHost.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS e GPS in DMR</strong><span>Gli SMS di BrandMeister e il GPS verso APRS passano dall'hotspot, più un limite di tempo di trasmissione.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>Il modo di voce digitale aperto, tramite i riflettori M17, con test eco e Parrot.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Olandese e la BrandMeister Edition</strong><span>Sette lingue sullo schermo, e la versione più leggera: solo DMR su BrandMeister.</span></li>
</ol>
<div class="ce-more" markdown>

[Registro delle modifiche completo :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Crediti</p>
<h2>Sul lavoro di altri, fatto con la comunità</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Crediti
{: .ce-credits__title }

Il software originale, l'[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), è di **PD2EMC (Einstein) & PD8JO**. Questa edizione non esisterebbe senza il loro lavoro, e i loro crediti restano nel codice, nella pagina web e nella schermata di avvio.

Community Edition: collaboratore principale **PU2TQF**. PD2EMC (Einstein), l'autore originale, aiuta anche questa edizione con idee e prove. Grazie anche a CA6JAU (firmware MMDVM_HS), a G4KLX (MMDVMHost e DMRGateway) e ai team delle reti.

Non è la versione ufficiale: segnala i problemi di questa edizione nelle [nostre issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), non agli autori originali. [Crediti e licenza](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

In memoria di PU4BLA
{: .ce-credits__title }

Questa edizione è dedicata a Gustavo, PU4BLA (Silent Key, 2024), i cui video hanno insegnato a una generazione di radioamatori brasiliani a costruire hotspot MMDVM e a usare il DMR. [Leggi l'omaggio](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Fatto con la comunità</p>

Segnalazioni di problemi, prove su altre reti, traduzioni e foto di altre schede aiutano tutte. La maggior parte delle novità è nata da richieste degli utenti.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Segnala un problema](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Come contribuire](contributing.md){ .md-button }
[:material-map-marker-radius: Mappa della comunità](map.md){ .md-button }

</div>
</div>

Libero per i radioamatori con licenza, per uso non commerciale. **Nessun uso commerciale** (vendita di dispositivi con questo firmware, installazione o assistenza a pagamento) senza il consenso scritto di PD2EMC e PD8JO. Vedi [Crediti e licenza](credits.md).
{: .ce-license }

</section>

</div>
