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
<p class="ce-kicker"><span class="ce-live"></span>Firmware comunitario para hotspots de radioaficionado</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">Tu radio en todas las redes de voz digital, con un hotspot que cabe en el bolsillo.</p>
<p class="ce-hero2__pitch">Un hotspot DMR, YSF, D-Star, P25, NXDN y M17 en un ESP32-S3 con una pequeña pantalla a color y una perilla. Funciona con todas las redes DMR Homebrew y se instala desde el navegador en más o menos un minuto.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Instalar desde el navegador](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primeros pasos](quickstart.md){ .md-button }
[:material-play-circle: Ver el video](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Gratis para radioaficionados</li><li>Sin Raspberry Pi</li><li>Siete idiomas</li><li>Proyecto comunitario</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="La pantalla del hotspot, pasando por capturas reales del firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="Una llamada DMR en el TG 91" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-es.png" data-cap="Siete idiomas en la pantalla" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="Conectado a BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="Cambia de modo sin reiniciar" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="Un reflector XLX en DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="Ajuste de radio: programa tu canal" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="Actualización en línea, estable o beta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="Tu indicativo al encender" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>Una llamada DMR en el TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">modos de voz en un solo hotspot</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">redes DMR listas para elegir</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">idiomas en la pantalla y en la web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">para instalar, desde el navegador</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Presentación</p>
<h2>Mira todo lo que hace</h2>
<p>Narrado por PU2TQF, con subtítulos. El tutorial y las novedades están en español; el video completo de 11 minutos, por ahora, solo en inglés y portugués.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="Mira todo lo que hace">
<button type="button" aria-selected="true" data-src="../assets/video/tutorial-es.mp4" data-poster="../assets/video/tutorial-poster-es.jpg" data-cap="En español: instalación, configuración, redes, talkgroups, pantallas y diagnóstico.">Tutorial <small>4 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/novidades-es.mp4" data-poster="../assets/video/novidades-poster-es.jpg" data-cap="En español: el menú de la perilla, la actualización en línea, la web en varios idiomas, la batería y el Wi-Fi en el instalador.">Novedades <small>3 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="Narrado en inglés, con subtítulos: todas las funciones, incluidos los modos de voz, las salas FCS, XLX en DMR y C4FM &gt; DMR.">Video completo (inglés) <small>11 min</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/tutorial-poster-es.jpg" src="../assets/video/tutorial-es.mp4"></video>
<p class="ce-player__cap">En español: instalación, configuración, redes, talkgroups, pantallas y diagnóstico.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[Todos los videos, y uno corto por función :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Cómo funciona</p>
<h2>De la caja a tu primera llamada en tres pasos</h2>
<p>Sin Raspberry Pi, sin grabar tarjetas SD, sin línea de comandos.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Instala desde el navegador</h3>

Conecta el hotspot a una computadora con un cable USB, abre el [instalador en línea](web-installer.md) en Chrome o Edge y pulsa Instalar. Tarda alrededor de un minuto.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi e indicativo</h3>

El instalador pide tu Wi-Fi (o conéctate con el teléfono a la red `MMDVM-Setup`). En la página web del hotspot pon tu indicativo, tu ID DMR y la frecuencia, y elige una red: el puerto y la contraseña se completan solos. [Primera configuración](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Programa la radio y habla</h3>

Un canal en la frecuencia del hotspot, código de color 1, time slot 2. Llama al Parrot (9990) para escuchar tu propia voz. [Primeros pasos](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Modos de voz</p>
<h2>Tengas la radio que tengas, aquí hay un modo para ella</h2>
<p>El hotspot usa un modo a la vez y cambia en más o menos un segundo desde la perilla, la página web o la consola, sin reiniciar. Cada modo tiene su página en la wiki: la historia, las radios, las redes y la configuración paso a paso.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroups y XLX</strong><span class="ce-mode__d">Cualquier radio DMR. BrandMeister, TGIF, FreeDMR y todas las redes Homebrew, además de los módulos XLX.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>Reflectores YSF y salas FCS</strong><span class="ce-mode__d">Radios Yaesu System Fusion: FT5D, FT3D, FTM-300D, FT-70D y otras.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS y XRF</strong><span class="ce-mode__d">Radios Icom D-STAR: ID-52, ID-50, IC-705, IC-9700 y otras.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>Reflectores P25</strong><span class="ce-mode__d">Radios de fase 1, a menudo equipos usados de seguridad pública. El número del reflector es el talkgroup.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>Reflectores NXDN</strong><span class="ce-mode__d">Radios Kenwood NXDN e Icom IDAS, en NXDN 4800.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>El modo abierto</strong><span class="ce-mode__d">Codec 2 y los reflectores M17, módulos de la A a la Z, con prueba de eco y Parrot.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Modo cruzado</strong><span class="ce-mode__d">Una radio Yaesu en DN habla en un talkgroup DMR, como YSF2DMR en un Pi-Star.</span><span class="ce-mode__go">Leer en la wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>¿Qué modo, qué radio?</strong><span class="ce-mode__d">Empieza por la radio que tienes. La wiki también trae codeplugs listos.</span><span class="ce-mode__go">Abrir la wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Redes</p>
<h2>Todas las redes, ya completadas</h2>
<p>Todas las redes DMR Homebrew hablan el mismo protocolo, así que el hotspot se conecta a todas de la misma manera. Elige un master de la lista: el puerto y la contraseña pública se completan solos.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">Redes DMR</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

Y un master de respaldo. Talkgroups estáticos en BrandMeister y TGIF desde el hotspot con tu clave de API, y BM LIVE: los talkgroups activos ahora mismo, pulsa para entrar. [Redes](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Reflectores para los otros modos</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Elige en las listas incluidas, guarda favoritos o escribe un número con la perilla. [Modos de voz](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Y además</p>
<h2>Hecho para el uso diario</h2>
<p>La mayoría de estas funciones nació de pedidos de los usuarios.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroups sin usar la radio</h3>
<p>Favoritos, la lista completa de BrandMeister, escribir un talkgroup con la perilla, llamadas privadas y enlazar la estación que escuchas.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>Los talkgroups activos ahora en BrandMeister, en la pantalla. Pulsa para conectar.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Actualización en línea</h3>
<p>Canal estable o beta, desde la perilla o la página web. Tu configuración se mantiene y puedes volver a una versión anterior.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Audio de red limpio</h3>
<p>Las tramas de voz llegan a la radio al ritmo del propio módem, un flujo de red a la vez. Se acabó la voz entrecortada y robótica.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS y GPS por DMR <span class="ce-new">nuevo</span></h3>
<p>Las llamadas de datos pasan por el hotspot, como en un Pi-Star: SMS de BrandMeister y posiciones GPS a APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnóstico</h3>
<p>Ping al master, el motivo de un login rechazado, underruns de audio, calidad del Wi-Fi, prueba de jitter y un archivo de soporte sin contraseñas.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Perfiles</h3>
<p>Hasta cinco perfiles con la configuración de red y radio de cada lugar, cargados con la perilla sin reiniciar.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Cuida la batería</h3>
<p>La CPU baja la velocidad y el Wi-Fi descansa cuando no pasa nada. Con la celda vacía, el hotspot se apaga limpiamente.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Hardware</p>
<h2>Listo, armado con piezas o en una placa abierta</h2>
<p>El hotspot es un ESP32-S3 con pantalla a color más un módem MMDVM_HS, el mismo módem de los hotspots con Pi-Star. Elige el camino que más te convenga.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Agotado</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Hotspot de bolsillo listo</strong><span>Pantalla de 1,9&quot;, perilla y batería. Agotado en AliExpress, pero muchas unidades usan este firmware a diario.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">Hazlo tú</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Ármalo con piezas</strong><span>Una LilyGO T-Display-S3, un módem MMDVM_HS simplex y ocho cables. Perilla y batería opcionales.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Prototipo</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>Una placa abierta hecha por esta comunidad: todo en una sola placa de 84 x 40 mm, soldada en fábrica. Aún nadie la armó.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Diseño</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>El armado más barato: tres módulos listos en una placa sencilla de agujero pasante. Entre US$ 24 y 45, más o menos.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Diseño</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>Una pantalla táctil de 4&quot; para el escritorio, con módulos listos y cables jumper. Sin placa que encargar.</span></span></a>
</div>
<div class="ce-more" markdown>

También funciona en la ETH-Elite ESP32-S3 con JumboSPOT y OLED de 0,96". Lista de compras y conexiones: [Arma el tuyo](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Raspberry Pi</p>
<h2>¿Ya tienes un hotspot con Pi-Star o WPSD?</h2>
<p>QRV es el proyecto hermano para la Raspberry Pi con hat MMDVM: panel web con aspecto de radio, todos los modos incluido M17, modo cruzado C4FM a DMR y actualización del firmware del módem desde el navegador. Se instala junto a Pi-Star / WPSD y vuelve con un comando.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="qrv/"><span class="ce-hwcard__img"><span class="ce-badge">QRV</span><img src="assets/qrv/panel.jpg" alt="" width="1600" height="900" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>QRV Hotspot para la Raspberry Pi</strong><span>La misma comunidad, los mismos idiomas, en el hardware que ya tienes. Software libre (GPL).</span></span></a>
</div>
<div class="ce-more" markdown>

[Conoce QRV](qrv.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Ya en el aire</p>
<h2>No es un proyecto en papel</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="Un hotspot de bolsillo con la Community Edition en BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>Un hotspot de bolsillo con la Community Edition en BrandMeister</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="El mismo hotspot en su soporte impreso, transmitiendo una llamada" loading="lazy" decoding="async"><figcaption>El mismo hotspot en su soporte impreso, transmitiendo una llamada (los datos de quien llamó están difuminados)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

El hotspot de bolsillo ya armado se agotó en AliExpress, pero muchos radioaficionados que lo compraron usan este firmware a diario, en Brasil, en Europa, en Estados Unidos, en India y en otros lugares, y otros arman el suyo con piezas sueltas o con las placas abiertas de este proyecto.

Bahia K9 (PY6MCD) usa el hotspot de bolsillo con este firmware a diario. Sus videos:

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>En la moto, en la carretera</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>En casa, llamadas de todo el mundo</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menú y prueba de eco con la radio</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>El hotspot de bolsillo de M0FXB, con el firmware original</figcaption></figure>
</div>

Videos de Bahia K9. Más en su Instagram: [en la moto, en la carretera](https://www.instagram.com/reel/DgvMBGiK17c/), [en casa, llamadas de todo el mundo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menú y prueba de eco con la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Video de M0FXB (HamTech), en [YouTube](https://youtube.com/shorts/y2wPYk4XM8g): el mismo hotspot de bolsillo con el firmware original ESP32 MMDVM Hotspot, de PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Novedades</p>
<h2>Últimas versiones</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Audio de red en radios estrictas</strong><span>Las llamadas de la red ahora llegan a radios como la TYT MD380, con sync de estación móvil, como hace MMDVMHost.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS y GPS por DMR</strong><span>Los SMS de BrandMeister y el GPS hacia APRS pasan por el hotspot, además de un límite de tiempo de transmisión.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>El modo de voz digital abierto, a través de los reflectores M17, con prueba de eco y Parrot.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Neerlandés y la BrandMeister Edition</strong><span>Siete idiomas en la pantalla, y la versión más ligera: solo DMR en BrandMeister.</span></li>
</ol>
<div class="ce-more" markdown>

[Registro de cambios completo :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Créditos</p>
<h2>Sobre el trabajo de otros, hecho con la comunidad</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Créditos
{: .ce-credits__title }

El software original, el [ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), es de **PD2EMC (Einstein) & PD8JO**. Esta edición no existiría sin su trabajo, y sus créditos siguen en el código, la página web y la pantalla de inicio.

Community Edition: colaborador principal **PU2TQF**. PD2EMC (Einstein), el autor original, también ayuda a esta edición con ideas y pruebas. Gracias también a CA6JAU (firmware MMDVM_HS), a G4KLX (MMDVMHost y DMRGateway) y a los equipos de las redes.

No es la versión oficial: reporta los problemas de esta edición en [nuestras issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), no a los autores originales. [Créditos y licencia](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

En memoria de PU4BLA
{: .ce-credits__title }

Esta edición está dedicada a Gustavo, PU4BLA (Silent Key, 2024), cuyos videos enseñaron a una generación de radioaficionados de Brasil a armar hotspots MMDVM y usar DMR. [Leer el homenaje](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Hecho con la comunidad</p>

Los reportes de errores, las pruebas en otras redes, las traducciones y las fotos de otras placas ayudan. La mayoría de las novedades vinieron de pedidos de usuarios.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Reportar un problema](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Cómo contribuir](contributing.md){ .md-button }
[:material-map-marker-radius: Mapa de la comunidad](map.md){ .md-button }

</div>
</div>

Libre para radioaficionados con licencia, para uso no comercial. **Sin uso comercial** (vender dispositivos con este firmware, cobrar por instalación o soporte) sin el consentimiento por escrito de PD2EMC y PD8JO. Consulta [Créditos y licencia](credits.md).
{: .ce-license }

</section>

</div>
