---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Firmware communautaire pour hotspots radioamateurs</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">Un hotspot DMR, YSF, D-Star, P25 et NXDN sur un ESP32-S3 avec un petit écran et une molette. Il fonctionne avec tous les réseaux DMR Homebrew et s'installe depuis le navigateur.</p>

[:material-usb-flash-drive: Installer depuis le navigateur](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Premiers pas](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Autres méthodes : [Installer](install.md) · [Première configuration](setup.md) · [Journal des modifications](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="L'écran du hotspot pendant un appel DMR : indicatif, nom, ville, talkgroup et une carte" width="320" height="170"></div>
</div>

</div>

Un hotspot DMR, YSF, D-Star, P25 et NXDN qui tient dans la poche : un ESP32 avec une carte MMDVM_HS (ADF7021), du Wi-Fi, une batterie et un
écran de 1,9". Cette **édition communautaire** s'appuie sur l'
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** et ajoute
la prise en charge de tous les réseaux DMR Homebrew, le contrôle des talkgroups depuis le hotspot lui-même, un meilleur audio
réseau et des diagnostics bien plus poussés.

## Ce que vous obtenez

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Tous les réseaux DMR Homebrew**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX et XLX, avec le bon port, le bon mot de passe et les bonnes options pour chacun, et un master de secours.

    [:octicons-arrow-right-24: Réseaux](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF et FCS, D-Star, M17, P25, NXDN**

    ---

    Un mode voix à la fois à côté du DMR, changé depuis la molette, la page web ou la console sans redémarrage : réflecteurs YSF et salons FCS, D-Star (DCS, XLX, XRF), M17, P25 et NXDN.

    [:octicons-arrow-right-24: Modes voix](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **Radio C4FM sur les talkgroups DMR**

    ---

    Mode croisé C4FM > DMR, comme YSF2DMR sur un Pi-Star : une radio Yaesu en DN parle sur un talkgroup DMR via la connexion DMR du hotspot. Les bits de voix sont déplacés, pas décodés.

    [:octicons-arrow-right-24: Mode croisé](crossmode.md)

-   :material-knob:{ .lg .middle } **Menus à l'écran, à la molette**

    ---

    Talkgroups, lier la station que vous entendez, réseaux Wi-Fi, Aujourd'hui, Réglage radio, QR code de la page web, luminosité et plus.

    [:octicons-arrow-right-24: Écrans](screens.md)

-   :material-cloud-download:{ .lg .middle } **Mise à jour en ligne, stable ou bêta**

    ---

    Le hotspot installe lui-même la dernière version, depuis la molette ou la page web, et garde vos réglages. Choisissez le canal stable ou bêta, ou revenez à une version précédente.

    [:octicons-arrow-right-24: Mettre à jour](update.md)

-   :material-translate:{ .lg .middle } **Page web en sept langues**

    ---

    Interface web et documentation en anglais, espagnol, portugais, italien, français, japonais et néerlandais.

    [:octicons-arrow-right-24: Interface web](screens.md)

-   :material-console:{ .lg .middle } **Console série**

    ---

    Réglez le Wi-Fi, l'indicatif, les fréquences et le réseau par USB, sans l'interface web. `diag` et `stats` montrent ce qui se passe.

    [:octicons-arrow-right-24: Console](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, matériel ouvert**

    ---

    Une carte hotspot ouverte conçue par cette communauté : ESP32-S3, modem MMDVM_HS, écran de 1,9", molette, batterie et USB-C sur une seule carte de 84 x 40 mm. Encore un prototype.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "Nouveau dans la v2026.12.08.1, à la demande des utilisateurs"
    Salons FCS, réflecteurs XLX en DMR et une radio C4FM sur les talkgroups DMR (C4FM > DMR). Nouveaux guides : [Premiers pas](quickstart.md), de zéro au premier appel, et [Modes voix](voice-modes.md), avec la programmation de la radio pour le DMR, le C4FM, le D-Star, le P25 et le NXDN. Voir le [Journal des modifications](changelog.md).


## Déjà en service

Ce n'est pas un projet sur le papier. Le hotspot de poche tout prêt est épuisé sur AliExpress, mais beaucoup de radioamateurs qui l'ont acheté utilisent ce firmware tous les jours, au Brésil, en Europe, aux États-Unis, en Inde et ailleurs, et d'autres construisent le leur avec des composants ou avec les cartes ouvertes de ce projet.

| | |
|---|---|
| ![Un hotspot de poche avec la Community Edition sur BrandMeister](assets/uso/uso-mao.jpg) | ![Le même hotspot sur son support imprimé, en train d'émettre un appel](assets/uso/uso-mesa.jpg) |
| Un hotspot de poche avec la Community Edition sur BrandMeister | Le même hotspot sur son support imprimé, en train d'émettre un appel (les informations de l'appelant sont floutées) |

Bahia K9 (PY6MCD) utilise le hotspot de poche avec ce firmware au quotidien. Ses vidéos :

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">À moto, sur la route</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">À la maison, des appels du monde entier</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menu et test d'écho avec la radio</figcaption></figure></div>

<small>Vidéos de Bahia K9. Plus sur son Instagram : [à moto, sur la route](https://www.instagram.com/reel/DgvMBGiK17c/), [à la maison, des appels du monde entier](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu et test d'écho avec la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## Comment ça marche

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Installez depuis le navigateur**

Branchez le hotspot à un ordinateur avec un câble USB, ouvrez l'[installateur en ligne](web-installer.md) dans Chrome ou Edge et cliquez sur Installer. Cela prend environ une minute.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Connectez-le à votre Wi-Fi**

L'installateur demande votre Wi-Fi. Ou rejoignez le réseau `MMDVM-Setup` avec votre téléphone et ajoutez-y votre réseau.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Indicatif, ID et réseau**

Sur la page web du hotspot, saisissez votre indicatif, votre ID DMR et la fréquence, puis choisissez un réseau. Le port et le mot de passe sont remplis pour vous.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Programmez la radio et parlez**

Un canal sur la fréquence du hotspot, color code 1, time slot 2. Appelez le Parrot (9990) pour vous entendre.

</div>

</div>

## Tutoriel vidéo

<video controls preload="none" poster="../assets/video/tutorial-poster-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-fr.mp4"></video>

Commenté en français, avec sous-titres. Aussi en anglais, espagnol, portugais, italien et japonais.

Les nouveautés et une courte vidéo par fonction : [Vidéos](videos.md).

## Et aussi

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE et gestionnaire BrandMeister**

    Les talkgroups actifs en ce moment sur BrandMeister, appuyez pour lier. Talkgroups statiques sur
    BrandMeister et TGIF depuis le hotspot, avec votre propre clé d'API (demandé par les utilisateurs).

-   :material-swap-horizontal: **Des talkgroups sans la radio**

    Liez et libérez des talkgroups depuis le hotspot : favoris et toute la liste BrandMeister à
    l'écran, taper un talkgroup avec la molette, le mode appel privé, la liste par pays sur la page
    web, et « un talkgroup à la fois ».

-   :material-waveform: **Un audio réseau propre**

    Les trames de voix partent vers la radio au rythme du modem lui-même, et un seul flux réseau à la fois :
    fini la parole hachée et robotique.

-   :material-stethoscope: **Diagnostics**

    Temps de ping vers le master, raison de chaque connexion refusée, underruns audio, qualité du Wi-Fi,
    mémoire : sur la console série avec `diag` et `stats`.
    Test de gigue réseau avec un verdict clair, et un fichier d'assistance sans aucun mot de passe
    (demandé par les utilisateurs).

-   :material-battery-charging: **Économe en batterie**

    Le processeur ralentit et le Wi-Fi se met en veille tant que rien ne se passe.

-   :material-image-edit: **Votre écran de démarrage**

    Votre indicatif ou une image au démarrage du hotspot, réglé depuis la page web (demandé par les utilisateurs).

-   :material-folder-account: **Profils**

    Jusqu'à 5 profils avec les réglages réseau et radio de chaque lieu, chargés depuis la molette sans
    redémarrage (demandé par les utilisateurs).

-   :material-tune-vertical: **Étalonnage et commandes à distance**

    Réglez le modem d'après le BER de votre radio avec la molette, et pilotez le hotspot par des
    appels privés depuis votre radio (demandé par les utilisateurs).

-   :material-account-voice: **Appel en direct et APRS-IS**

    Une page plein écran avec qui parle, pour une tablette ou un téléphone, et votre position sur la
    carte APRS par internet (demandé par les utilisateurs).

</div>

## Matériel pris en charge

| Carte | Écran | Build |
|---|---|---|
| Hotspot de poche commercial (LilyGO **T-Display-S3** à l'intérieur, MMDVM_HS_Hat, batterie) | TFT ST7789 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 0,96" | `eth-elite` |

!!! note "En mémoire de PU4BLA"
    Cette édition est dédiée à Gustavo, PU4BLA (Silent Key, 2024), dont les vidéos ont appris à toute une génération de radioamateurs brésiliens à construire des hotspots MMDVM et à utiliser le DMR. [Lire l'hommage](in-memory.md).

!!! info "Pas la version officielle"
    Cette édition est maintenue par la communauté (contributeur principal : PU2TQF). Tout le mérite du
    logiciel d'origine revient à PD2EMC & PD8JO. Signalez les problèmes de cette édition dans
    [nos issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), et non aux auteurs d'origine.

<div class="ce-community" markdown>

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

## Licence

Gratuit pour les radioamateurs titulaires d'une licence, pour un usage non commercial. **Aucun usage commercial** (vente d'appareils
avec ce firmware, installation ou support facturés) sans le consentement écrit de PD2EMC
et PD8JO. Voir [Crédits et licence](credits.md).
