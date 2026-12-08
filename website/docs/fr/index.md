---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot : Community Edition

Un hotspot DMR, YSF, D-Star, P25 et NXDN qui tient dans la poche : un ESP32 avec une carte MMDVM_HS (ADF7021), du Wi-Fi, une batterie et un
écran de 1,9". Cette **édition communautaire** s'appuie sur l'
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** et ajoute
la prise en charge de tous les réseaux DMR Homebrew, le contrôle des talkgroups depuis le hotspot lui-même, un meilleur audio
réseau et des diagnostics bien plus poussés.

!!! note "En mémoire de PU4BLA"
    Cette édition est dédiée à Gustavo, PU4BLA (Silent Key, 2024), dont les vidéos ont appris à toute une génération de radioamateurs brésiliens à construire des hotspots MMDVM et à utiliser le DMR. [Lire l'hommage](in-memory.md).

!!! info "Pas la version officielle"
    Cette édition est maintenue par la communauté (contributeur principal : PU2TQF). Tout le mérite du
    logiciel d'origine revient à PD2EMC & PD8JO. Signalez les problèmes de cette édition dans
    [nos issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), et non aux auteurs d'origine.

!!! tip "Nouveau dans la v2026.12.07.4, à la demande des utilisateurs"
    YSF, D-Star, P25 et NXDN à côté du DMR, un mode à la fois : voir [Réseaux](networks.md#ysf-system-fusion). BM LIVE et le gestionnaire BrandMeister / TGIF : voir [Écrans](screens.md#bm-live) et [Talkgroups](talkgroups.md#bm-manager). Profils, étalonnage par le BER, commandes à distance depuis la radio, test de gigue, fichier d'assistance, page d'appel en direct et APRS-IS : voir le [Journal des modifications](changelog.md). La partie radio des nouveaux modes, l'étalonnage par le BER, les commandes à distance et le gestionnaire BrandMeister / TGIF ne sont pas encore testés en l'air.

[Installateur en ligne](web-installer.md){ .md-button .md-button--primary }
[Installer](install.md){ .md-button }
[Première configuration](setup.md){ .md-button }


## Tutoriel vidéo

<video controls preload="none" poster="../assets/video/tutorial-poster-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-fr.mp4"></video>

Commenté en français, avec sous-titres. Aussi en anglais, espagnol, portugais, italien et japonais.

Les nouveautés et une courte vidéo par fonction : [Vidéos](videos.md).

## Ce que vous obtenez

<div class="grid cards" markdown>

-   :material-access-point-network: **Tous les réseaux Homebrew**

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX et XLX, avec le bon port,
    le bon mot de passe et les bonnes options pour chacun, et un master de secours.

-   :material-radio-handheld: **DMR, YSF, D-Star, P25 et NXDN**

    Un seul mode voix à la fois, à changer depuis la molette, la page web ou la console sans
    redémarrage : réflecteurs YSF, D-Star (DCS, XLX, XRF), P25 et NXDN à côté du DMR (demandé par les
    utilisateurs).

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

-   :material-console: **Console série**

    Configurez le Wi-Fi, l'indicatif, les fréquences et le réseau par USB, sans l'interface web.

-   :material-battery-charging: **Économe en batterie**

    Le processeur ralentit et le Wi-Fi se met en veille tant que rien ne se passe.

-   :material-knob: **Tout au bouton rotatif**

    Talkgroups, lier la station entendue, réseaux Wi-Fi, Aujourd'hui, Réglage radio, code QR de la page web, luminosité et plus.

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

-   :material-cloud-download: **Mise à jour en ligne**

    Le hotspot installe tout seul la dernière version, au bouton ou depuis le web, et garde vos réglages.

-   :material-translate: **Six langues**

    Interface web et documentation en anglais, espagnol, portugais, italien, français et japonais.

</div>

## Matériel pris en charge

| Carte | Écran | Build |
|---|---|---|
| Hotspot de poche commercial (LilyGO **T-Display-S3** à l'intérieur, MMDVM_HS_Hat, batterie) | TFT ST7789 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 0,96" | `eth-elite` |

## Licence

Gratuit pour les radioamateurs titulaires d'une licence, pour un usage non commercial. **Aucun usage commercial** (vente d'appareils
avec ce firmware, installation ou support facturés) sans le consentement écrit de PD2EMC
et PD8JO. Voir [Crédits et licence](credits.md).
