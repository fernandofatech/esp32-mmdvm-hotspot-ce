---
description: "La version la plus simple de ce projet : uniquement DMR sur BrandMeister, rien à choisir."
title: BrandMeister Edition
---

# BrandMeister Edition

La version la plus simple et la plus légère de ce projet, pour qui n'utilise que **DMR sur
BrandMeister**. C'est le même firmware avec moins de choix : rien à rater dans les menus.

| | Community Edition | BrandMeister Edition |
|---|---|---|
| DMR sur BrandMeister | oui | oui |
| Autres réseaux DMR (TGIF, FreeDMR, ADN, DMR+, SystemX) et XLX | oui | non |
| D-Star, M17, C4FM/YSF, P25, NXDN, C4FM vers DMR | oui | non |
| Wi-Fi, page web, mise à jour en ligne, talkgroups, BrandMeister en direct, carte, MQTT, Telegram, APRS, POCSAG, batterie | oui | oui |
| Taille du firmware (hotspot de poche TFT) | 3,09 Mo | 2,96 Mo |

## L'ouverture anniversaire

Au démarrage, la BrandMeister Edition joue un petit hommage au réseau : les années depuis le début de BrandMeister en 2014 (comptées d'après la date de la version, chaque version compte toute seule), les masters, les relais et hotspots en ligne dans le monde, et une anecdote BrandMeister. Trois appuis sur le bouton ouvrent toujours la récupération, comme à chaque démarrage. C'est un hommage non officiel de la communauté.

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## Même code, chaque mise à jour

La BrandMeister Edition est construite à partir du même code que la Community Edition, à chaque version : chaque correction et chaque nouveauté arrivent dans les deux le même jour ; seul ce qui n'est pas BrandMeister reste dehors.

## Installation

Dans l'[installateur en ligne](web-installer.md), choisissez **BrandMeister Edition**. Pour
l'instant elle existe pour le hotspot de poche TFT (T-Display-S3).

Ou, sur un hotspot qui tourne déjà en Community Edition : **Mettre à jour le firmware › Édition : BrandMeister**, choisissez une version, appuyez deux fois. Sans câble.

## Mises à jour

La mise à jour en ligne reste dans la même édition : un hotspot BrandMeister Edition télécharge
`tdisplay-s3-bm-app.bin` à chaque version. L'écran affiche **BM** à côté de la version et le
`status` de la console indique `"edition":"BrandMeister Edition"`.

## Revenir à l'édition complète

Sur le hotspot : **Mettre à jour le firmware › Édition : Community**, choisissez une version, appuyez deux fois. Ou installez la *Community Edition* avec l'installateur web. Les réglages restent, sauf si vous effacez l'appareil.
