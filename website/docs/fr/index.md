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
<p class="ce-kicker"><span class="ce-live"></span>Firmware communautaire pour hotspots radioamateurs</p>
<h1 id="ce-title">ESP32 MMDVM Hotspot <span class="ce-grad">CE</span></h1>
<p class="ce-hero2__lead">Votre radio sur tous les réseaux de voix numérique, avec un hotspot qui tient dans la poche.</p>
<p class="ce-hero2__pitch">Un hotspot DMR, YSF, D-Star, P25, NXDN et M17 sur un ESP32-S3 avec un petit écran couleur et une molette. Il fonctionne avec tous les réseaux DMR Homebrew et s'installe depuis le navigateur en une minute environ.</p>
<div class="ce-cta" markdown>

[:material-usb-flash-drive: Installer depuis le navigateur](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Premiers pas](quickstart.md){ .md-button }
[:material-play-circle: Voir la vidéo](#overview){ .ce-play }

</div>
<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>P25</li><li>NXDN</li><li>M17</li><li>C4FM &gt; DMR</li></ul>
<ul class="ce-trust"><li>Gratuit pour les radioamateurs</li><li>Sans Raspberry Pi</li><li>Sept langues</li><li>Projet communautaire</li></ul>
</div>
<div class="ce-hero2__media">
<div class="ce-dev" role="img" aria-label="L'écran du hotspot, qui fait défiler de vraies captures du firmware">
<span class="ce-dev__waves" aria-hidden="true"><i></i><i></i><i></i></span>
<span class="ce-dev__ant" aria-hidden="true"></span>
<span class="ce-dev__led" aria-hidden="true"></span>
<div class="ce-dev__body">
<div class="ce-dev__screen">
<img class="is-on" src="../assets/screens/tft-call.png" data-cap="Un appel DMR sur le TG 91" alt="" width="320" height="170" decoding="async">
<img src="../assets/screens/tft-lang-fr.png" data-cap="Sept langues à l'écran" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-network.png" data-cap="Connecté à BrandMeister" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-mode-menu.png" data-cap="Changer de mode sans redémarrer" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-xlx-home.png" data-cap="Un réflecteur XLX en DMR" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-radio.png" data-cap="Réglage radio : programmez votre canal" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-update.png" data-cap="Mise à jour en ligne, stable ou bêta" alt="" width="320" height="170" loading="lazy" decoding="async">
<img src="../assets/screens/tft-bootlogo.png" data-cap="Votre indicatif au démarrage" alt="" width="320" height="170" loading="lazy" decoding="async">
</div>
<div class="ce-dev__ctrl" aria-hidden="true"><span class="ce-dev__knob"></span><span class="ce-dev__btns"><i></i><i></i></span></div>
</div>
</div>
<p class="ce-dev__cap"><span data-cap>Un appel DMR sur le TG 91</span></p>
<div class="ce-dev__dots" aria-hidden="true"></div>
</div>
</div>
</section>

<div class="ce-counters">
<div class="ce-counter ce-reveal"><span class="ce-counter__v"><span data-count="6">6</span></span><span class="ce-counter__l">modes vocaux dans un seul hotspot</span></div>
<div class="ce-counter ce-reveal" style="--d:.08s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">réseaux DMR prêts à choisir</span></div>
<div class="ce-counter ce-reveal" style="--d:.16s"><span class="ce-counter__v"><span data-count="7">7</span></span><span class="ce-counter__l">langues à l'écran et sur le web</span></div>
<div class="ce-counter ce-reveal" style="--d:.24s"><span class="ce-counter__v">~<span data-count="1">1</span><small>min</small></span><span class="ce-counter__l">pour installer, depuis le navigateur</span></div>
</div>

<section class="ce-sec" id="overview" markdown>
<div class="ce-sec__head ce-sec__head--c ce-reveal">
<p class="ce-kicker">Présentation</p>
<h2>Voyez tout ce qu'il fait</h2>
<p>Commenté par PU2TQF, avec sous-titres. Le tutoriel et les nouveautés existent en français ; la vidéo complète de 11 minutes n'existe pour l'instant qu'en anglais et en portugais.</p>
</div>
<div class="ce-player ce-reveal">
<div class="ce-player__tabs" role="group" aria-label="Voyez tout ce qu'il fait">
<button type="button" aria-selected="true" data-src="../assets/video/tutorial-fr.mp4" data-poster="../assets/video/tutorial-poster-fr.jpg" data-cap="En français : installation, configuration, réseaux, talkgroups, écrans et diagnostic.">Tutoriel <small>4 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/novidades-fr.mp4" data-poster="../assets/video/novidades-poster-fr.jpg" data-cap="En français : le menu de la molette, la mise à jour en ligne, l'interface web multilingue, la batterie et le Wi-Fi dans l'installateur.">Nouveautés <small>3 min</small></button>
<button type="button" aria-selected="false" data-src="../assets/video/completo-en.mp4" data-poster="../assets/video/completo-poster-en.jpg" data-cap="Commentée en anglais, avec sous-titres : toutes les fonctions, y compris les modes vocaux, les salles FCS, XLX en DMR et C4FM &gt; DMR.">Vidéo complète (anglais) <small>11 min</small></button>
</div>
<video controls playsinline preload="none" poster="../assets/video/tutorial-poster-fr.jpg" src="../assets/video/tutorial-fr.mp4"></video>
<p class="ce-player__cap">En français : installation, configuration, réseaux, talkgroups, écrans et diagnostic.</p>
</div>
<div class="ce-more ce-sec__head--c" markdown>

[Toutes les vidéos, et une courte vidéo par fonction :octicons-arrow-right-24:](videos.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Comment ça marche</p>
<h2>De la boîte au premier contact en trois étapes</h2>
<p>Pas de Raspberry Pi, pas d'image de carte SD, pas de ligne de commande.</p>
</div>
<div class="ce-how" markdown>
<div class="ce-howstep ce-reveal" markdown>
<span class="ce-howstep__n">1</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-update.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Installez depuis le navigateur</h3>

Branchez le hotspot à un ordinateur avec un câble USB, ouvrez l'[installateur en ligne](web-installer.md) dans Chrome ou Edge et cliquez sur Installer. Cela prend environ une minute.

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.12s" markdown>
<span class="ce-howstep__n">2</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-wifi.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Wi-Fi et indicatif</h3>

L'installateur demande votre Wi-Fi (ou rejoignez le réseau `MMDVM-Setup` avec votre téléphone). Sur la page web du hotspot, saisissez votre indicatif, votre ID DMR et la fréquence, puis choisissez un réseau : le port et le mot de passe sont remplis pour vous. [Première configuration](setup.md)

</div>
</div>
<div class="ce-howstep ce-reveal" style="--d:.24s" markdown>
<span class="ce-howstep__n">3</span>
<div class="ce-howstep__card" markdown>
<img src="../assets/screens/tft-call.png" alt="" width="320" height="170" loading="lazy" decoding="async">
<h3>Programmez la radio et parlez</h3>

Un canal sur la fréquence du hotspot, color code 1, time slot 2. Appelez le Parrot (9990) pour entendre votre propre voix. [Premiers pas](quickstart.md)

</div>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Modes vocaux</p>
<h2>Quelle que soit votre radio, elle a son mode ici</h2>
<p>Le hotspot utilise un mode à la fois et en change en une seconde environ, depuis la molette, la page web ou la console, sans redémarrer. Chaque mode a sa page dans le wiki : l'histoire, les radios, les réseaux et la configuration pas à pas.</p>
</div>
<div class="ce-modes">
<a class="ce-mode ce-reveal" href="wiki/dmr/" style="--c:#c25100"><span class="ce-mode__tag">DMR</span><strong>Talkgroups et XLX</strong><span class="ce-mode__d">N'importe quelle radio DMR. BrandMeister, TGIF, FreeDMR et tous les réseaux Homebrew, plus les modules XLX.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/c4fm/" style="--c:#1f6fb2;--d:.05s"><span class="ce-mode__tag">C4FM / YSF</span><strong>Réflecteurs YSF et salles FCS</strong><span class="ce-mode__d">Radios Yaesu System Fusion : FT5D, FT3D, FTM-300D, FT-70D et d'autres.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/dstar/" style="--c:#6a4bd6;--d:.1s"><span class="ce-mode__tag">D-STAR</span><strong>XLX, DCS et XRF</strong><span class="ce-mode__d">Radios Icom D-STAR : ID-52, ID-50, IC-705, IC-9700 et d'autres.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/p25/" style="--c:#0b7a6c;--d:.15s"><span class="ce-mode__tag">P25</span><strong>Réflecteurs P25</strong><span class="ce-mode__d">Radios phase 1, souvent d'anciens postes de sécurité publique. Le numéro du réflecteur est le talkgroup.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/nxdn/" style="--c:#b42357"><span class="ce-mode__tag">NXDN</span><strong>Réflecteurs NXDN</strong><span class="ce-mode__d">Radios Kenwood NXDN et Icom IDAS, en NXDN 4800.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/m17/" style="--c:#1c7a47;--d:.05s"><span class="ce-mode__tag">M17</span><strong>Le mode ouvert</strong><span class="ce-mode__d">Codec 2 et les réflecteurs M17, modules de A à Z, avec test d'écho et Parrot.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/cross-modes/" style="--c:#8a5a00;--d:.1s"><span class="ce-mode__tag">C4FM &gt; DMR</span><strong>Mode croisé</strong><span class="ce-mode__d">Une radio Yaesu en DN parle sur un talkgroup DMR, comme YSF2DMR sur un Pi-Star.</span><span class="ce-mode__go">Lire le wiki</span></a>
<a class="ce-mode ce-reveal" href="wiki/" style="--c:#13315c;--d:.15s"><span class="ce-mode__tag">WIKI</span><strong>Quel mode, quelle radio ?</strong><span class="ce-mode__d">Partez de la radio que vous avez. Le wiki propose aussi des codeplugs prêts à l'emploi.</span><span class="ce-mode__go">Ouvrir le wiki</span></a>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Réseaux</p>
<h2>Tous les réseaux, déjà remplis</h2>
<p>Tous les réseaux DMR Homebrew parlent le même protocole, le hotspot se connecte donc à tous de la même façon. Choisissez un master dans la liste : le port et le mot de passe public sont remplis pour vous.</p>
</div>
<div class="ce-nets" markdown>
<div class="ce-nets__box ce-reveal" markdown>
<p class="ce-nets__title">Réseaux DMR</p>
<ul class="ce-pills"><li>BrandMeister</li><li>TGIF</li><li>FreeDMR</li><li>ADN Systems</li><li>DMR+ <small>IPSC2</small></li><li>SystemX <small>FreeSTAR</small></li><li>XLX</li></ul>

Avec un master de secours. Talkgroups statiques sur BrandMeister et TGIF depuis le hotspot avec votre clé d'API, et BM LIVE : les talkgroups actifs en ce moment, appuyez pour les rejoindre. [Réseaux](networks.md)
{: .ce-nets__note }

</div>
<div class="ce-nets__box ce-reveal" style="--d:.1s" markdown>
<p class="ce-nets__title">Réflecteurs des autres modes</p>
<ul class="ce-pills"><li>YSF</li><li>FCS</li><li>D-Star <small>XLX · DCS · XRF</small></li><li>P25</li><li>NXDN</li><li>M17 <small>mrefd</small></li></ul>

Choisissez dans les listes intégrées, gardez des favoris ou tapez un numéro avec la molette. [Modes vocaux](voice-modes.md)
{: .ce-nets__note }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Et aussi</p>
<h2>Pensé pour tous les jours</h2>
<p>La plupart de ces fonctions viennent de demandes d'utilisateurs.</p>
</div>
<div class="ce-feats" markdown>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-swap-horizontal:</span>
<h3>Talkgroups sans la radio</h3>
<p>Favoris, la liste complète de BrandMeister, taper un talkgroup avec la molette, appels privés et relier la station que vous entendez.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-broadcast:</span>
<h3>BM LIVE</h3>
<p>Les talkgroups actifs en ce moment sur BrandMeister, à l'écran. Appuyez pour vous connecter.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-cloud-download:</span>
<h3>Mise à jour en ligne</h3>
<p>Canal stable ou bêta, depuis la molette ou la page web. Vos réglages restent, et vous pouvez revenir à une version précédente.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-waveform:</span>
<h3>Audio réseau propre</h3>
<p>Les trames vocales arrivent à la radio au rythme du modem, un seul flux réseau à la fois. Fini la voix hachée et robotique.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.00s" markdown>
<span class="ce-feat__i">:material-message-text:</span>
<h3>SMS et GPS en DMR <span class="ce-new">nouveau</span></h3>
<p>Les appels de données passent par le hotspot, comme sur un Pi-Star : SMS BrandMeister et positions GPS vers APRS.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.06s" markdown>
<span class="ce-feat__i">:material-stethoscope:</span>
<h3>Diagnostic</h3>
<p>Ping vers le master, la raison d'un login refusé, les underruns audio, la qualité du Wi-Fi, un test de gigue et un fichier de support sans mots de passe.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.12s" markdown>
<span class="ce-feat__i">:material-folder-account:</span>
<h3>Profils</h3>
<p>Jusqu'à cinq profils avec les réglages réseau et radio de chaque lieu, chargés à la molette sans redémarrer.</p>
</div>
<div class="ce-feat ce-reveal" style="--d:0.18s" markdown>
<span class="ce-feat__i">:material-battery-charging:</span>
<h3>Économe en batterie</h3>
<p>Le CPU ralentit et le Wi-Fi se met en veille quand rien ne se passe. Batterie vide, le hotspot s'éteint proprement.</p>
</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Matériel</p>
<h2>Tout prêt, en pièces détachées ou sur une carte ouverte</h2>
<p>Le hotspot, c'est un ESP32-S3 avec écran couleur plus un modem MMDVM_HS, le même modem que les hotspots Pi-Star. Choisissez la voie qui vous convient.</p>
</div>
<div class="ce-hw">
<a class="ce-hwcard ce-reveal" href="hardware/"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--out">Épuisé</span><img src="../assets/uso/uso-mao.jpg" alt="" width="937" height="1000" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>Hotspot de poche tout prêt</strong><span>Écran de 1,9&quot;, molette et batterie. Épuisé sur AliExpress, mais beaucoup d'exemplaires tournent avec ce firmware chaque jour.</span></span></a>
<a class="ce-hwcard ce-reveal" href="hardware/" style="--d:.06s"><span class="ce-hwcard__img ce-hwcard__img--contain"><span class="ce-badge ce-badge--diy">DIY</span><img src="../assets/diagrams/architecture.svg" alt="" width="960" height="470" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>À monter soi-même</strong><span>Une LilyGO T-Display-S3, un modem MMDVM_HS simplex et huit fils. Molette et batterie en option.</span></span></a>
<a class="ce-hwcard ce-reveal" href="pocket/" style="--d:.12s"><span class="ce-hwcard__img"><span class="ce-badge ce-badge--proto">Prototype</span><img src="../assets/pocket/hero.jpg" alt="" width="1400" height="933" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Pocket</strong><span>Une carte ouverte faite par cette communauté : tout sur une seule carte de 84 x 40 mm, soudée en usine. Pas encore assemblée.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-lite/" style="--d:.18s"><span class="ce-hwcard__img"><span class="ce-badge">Conception</span><img src="../assets/lite/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Lite</strong><span>Le montage le moins cher : trois modules tout prêts sur une carte simple à composants traversants. Environ 24 à 45 US$.</span></span></a>
<a class="ce-hwcard ce-reveal" href="ce-max/" style="--d:.24s"><span class="ce-hwcard__img"><span class="ce-badge">Conception</span><img src="../assets/max/hero.jpg" alt="" width="1600" height="1066" loading="lazy" decoding="async"></span><span class="ce-hwcard__body"><strong>CE Max</strong><span>Un écran tactile de 4&quot; pour le bureau, avec des modules tout prêts et des fils jumper. Aucune carte à commander.</span></span></a>
</div>
<div class="ce-more" markdown>

Il fonctionne aussi sur l'ETH-Elite ESP32-S3 avec un JumboSPOT et un OLED de 0,96". Liste d'achats et câblage : [Construire le vôtre](hardware.md).

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Déjà en service</p>
<h2>Pas un projet sur le papier</h2>
</div>
<div class="ce-use" markdown>
<div class="ce-use__photos ce-reveal">
<figure><img src="../assets/uso/uso-mao.jpg" alt="Un hotspot de poche avec la Community Edition sur BrandMeister" width="937" height="1000" loading="lazy" decoding="async"><figcaption>Un hotspot de poche avec la Community Edition sur BrandMeister</figcaption></figure>
<figure><img src="../assets/uso/uso-mesa.jpg" alt="Le même hotspot sur son support imprimé, en train d'émettre un appel" loading="lazy" decoding="async"><figcaption>Le même hotspot sur son support imprimé, en train d'émettre un appel (les informations de l'appelant sont floutées)</figcaption></figure>
</div>
<div class="ce-use__text ce-reveal" style="--d:.1s" markdown>

Le hotspot de poche tout prêt est épuisé sur AliExpress, mais beaucoup de radioamateurs qui l'ont acheté utilisent ce firmware tous les jours, au Brésil, en Europe, aux États-Unis, en Inde et ailleurs, et d'autres construisent le leur avec des composants ou avec les cartes ouvertes de ce projet.

Bahia K9 (PY6MCD) utilise le hotspot de poche avec ce firmware au quotidien. Ses vidéos :

<div class="ce-clips">
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption>À moto, sur la route</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption>À la maison, des appels du monde entier</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption>Menu et test d'écho avec la radio</figcaption></figure>
<figure><video controls playsinline preload="none" poster="../assets/uso/m0fxb-y2wPYk4XM8g.jpg"><source src="../assets/uso/m0fxb-y2wPYk4XM8g.mp4" type="video/mp4"></video><figcaption>Le hotspot de poche de M0FXB, avec le firmware original</figcaption></figure>
</div>

Vidéos de Bahia K9. Plus sur son Instagram : [à moto, sur la route](https://www.instagram.com/reel/DgvMBGiK17c/), [à la maison, des appels du monde entier](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu et test d'écho avec la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).
{: .ce-use__credit }

Vidéo de M0FXB (HamTech), sur [YouTube](https://youtube.com/shorts/y2wPYk4XM8g) : le même hotspot de poche avec le firmware original ESP32 MMDVM Hotspot, de PD2EMC & PD8JO.
{: .ce-use__credit }

</div>
</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Nouveautés</p>
<h2>Dernières versions</h2>
</div>
<ol class="ce-tl">
<li class="ce-reveal"><span class="ce-tl__v">v2026.12.11.7</span><strong>Audio réseau sur les radios exigeantes</strong><span>Les appels du réseau arrivent maintenant sur des radios comme la TYT MD380, avec la synchro de station mobile, comme MMDVMHost.</span></li>
<li class="ce-reveal" style="--d:.08s"><span class="ce-tl__v">v2026.12.11.6</span><strong>SMS et GPS en DMR</strong><span>Les SMS BrandMeister et le GPS vers APRS passent par le hotspot, plus une limite de durée d'émission.</span></li>
<li class="ce-reveal" style="--d:.16s"><span class="ce-tl__v">v2026.12.11.5</span><strong>M17</strong><span>Le mode de voix numérique ouvert, via les réflecteurs M17, avec test d'écho et Parrot.</span></li>
<li class="ce-reveal" style="--d:.24s"><span class="ce-tl__v">v2026.12.11.1 · .2</span><strong>Néerlandais et la BrandMeister Edition</strong><span>Sept langues à l'écran, et la version la plus légère : DMR sur BrandMeister uniquement.</span></li>
</ol>
<div class="ce-more" markdown>

[Journal des modifications complet :octicons-arrow-right-24:](changelog.md)

</div>
</section>

<section class="ce-sec" markdown>
<div class="ce-sec__head ce-reveal">
<p class="ce-kicker">Crédits</p>
<h2>Sur le travail des autres, fait avec la communauté</h2>
</div>
<div class="ce-credits" markdown>
<div class="ce-credits__box ce-reveal" markdown>

Crédits
{: .ce-credits__title }

Le logiciel d'origine, l'[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), est de **PD2EMC (Einstein) & PD8JO**. Cette édition n'existerait pas sans leur travail, et leurs crédits restent dans le code, la page web et l'écran de démarrage.

Community Edition : contributeur principal **PU2TQF**. PD2EMC (Einstein), l'auteur d'origine, aide aussi cette édition avec des idées et des essais. Merci aussi à CA6JAU (firmware MMDVM_HS), à G4KLX (MMDVMHost et DMRGateway) et aux équipes des réseaux.

Ce n'est pas la version officielle : signalez les problèmes de cette édition dans [nos issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), pas aux auteurs d'origine. [Crédits et licence](credits.md)

</div>
<div class="ce-tribute ce-reveal" style="--d:.1s" markdown>

<span class="ce-tribute__call">PU4BLA</span>

En mémoire de PU4BLA
{: .ce-credits__title }

Cette édition est dédiée à Gustavo, PU4BLA (Silent Key, 2024), dont les vidéos ont appris à toute une génération de radioamateurs brésiliens à construire des hotspots MMDVM et à utiliser le DMR. [Lire l'hommage](in-memory.md)

</div>
</div>

<div class="ce-community ce-reveal" markdown>
<div class="ce-community__text" markdown>
<p class="ce-community__title">Fait avec la communauté</p>

Les rapports de bugs, les essais sur d'autres réseaux, les traductions et les photos d'autres cartes aident tous. La plupart des nouveautés viennent de demandes d'utilisateurs.

</div>
<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Signaler un problème](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Comment contribuer](contributing.md){ .md-button }
[:material-map-marker-radius: Carte de la communauté](map.md){ .md-button }

</div>
</div>

Gratuit pour les radioamateurs titulaires d'une licence, pour un usage non commercial. **Aucun usage commercial** (vente d'appareils avec ce firmware, installation ou support facturés) sans le consentement écrit de PD2EMC et PD8JO. Voir [Crédits et licence](credits.md).
{: .ce-license }

</section>

</div>
