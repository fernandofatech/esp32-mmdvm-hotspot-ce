---
description: "CE Max : le hotspot DMR de bureau avec écran tactile de 4\". Uniquement des modules prêts à l'emploi (YD-ESP32-S3, écran SPI tactile de 4\" et modem MMDVM_HS), reliés par des jumpers, dans un boîtier imprimé en 3D. Aucune carte à faire fabriquer."
image: assets/og/max-en.jpg
---

# CE Max : grand écran, aucune carte à faire fabriquer

La **CE Max** est le hotspot de bureau de cette communauté : un **écran tactile de 4"**, plus facile à
lire de loin et à utiliser du doigt. Vous la montez chez vous uniquement avec des **modules prêts à
l'emploi**, reliés par des fils à connecteur (jumpers). Pas de carte à faire fabriquer ni de composant à
souder sur une carte : seulement les broches des modules, qui arrivent parfois en vrac.

![CE Max debout sur le bureau, avec l'écran de 4 pouces et l'antenne vers le haut](../assets/max/hero.jpg)

!!! warning "Projet : personne n'en a encore monté une"
    Le firmware compile (version `ce-max`) et le boîtier a été dessiné d'après les dimensions des modules,
    mais **aucune CE Max n'a encore été montée** : l'écran de 4" et le tactile n'ont jamais tourné sur du matériel.
    Si vous en montez une, racontez le résultat dans une
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Ce que vous obtenez

| De face | De côté |
|---|---|
| ![de face, avec la barre tactile en bas](../assets/max/frente.jpg) | ![de côté, inclinée de 15 degrés dans le berceau](../assets/max/lado.jpg) |
| ![arrière : aérations et vis du capot](../assets/max/tras.jpg) | ![sans le capot : modem, ESP32 et les fils](../assets/max/dentro.jpg) |

![toutes les pièces séparées](../assets/max/explodida.jpg)

- **Écran tactile de 4,0"**, 480 x 320, le module rouge courant (ST7796S avec tactile résistif
  XPT2046). L'interface du hotspot occupe la partie haute, agrandie, et en bas se trouve une **barre
  tactile** à quatre boutons : `<`, `OK`, `>` et `MENU`.
- **YD-ESP32-S3 N16R8** : c'est le hotspot, avec le Wi-Fi, les réseaux et le tableau de bord web.
- **Modem MMDVM_HS simplex** au format Raspberry Pi Zero, le même que dans les hotspots du commerce.
- **Antenne en haut**, sur un connecteur SMA de panneau relié au modem par un câble court.
- Alimentée par **USB**, sur le côté droit : pas de batterie.
- Boîtier de **122 x 86 x 40 mm** en trois pièces imprimées, debout dans un berceau incliné de 15°.

## Ce que ça coûte

Environ **40 à 60 US$**, presque tout pour le modem et l'écran, plus environ 5 US$ de plastique et de
vis. Les prix changent chaque semaine : vérifiez avant d'acheter.

| Pièce | Qté | Env. (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 Mo de flash, 8 Mo de PSRAM) | 1 | 6 à 9 |
| Écran 4,0" SPI 480x320 **ST7796S avec tactile XPT2046** (le rouge, avec lecteur SD) | 1 | 10 à 15 |
| Modem MMDVM_HS simplex, format Pi Zero | 1 | 15 à 30 |
| Câble U.FL vers SMA femelle de panneau, environ 10 cm | 1 | 1 à 2 |
| Antenne UHF avec SMA mâle | 1 | 2 à 4 |
| Jumpers femelle-femelle de 20 cm (une nappe de 40) | 1 | 1,50 |
| Vis : 4 M3 x 8 (écran), 4 M3 x 10 (capot), 4 M2.5 x 6 (modem) | | 1 |
| Environ 110 g de PETG | | 2,50 |

## Connexions

Tout avec des jumpers femelle-femelle. Suivez le tableau et vérifiez deux fois avant de brancher l'USB.

| Signal | GPIO de l'ESP32 | Va vers |
|---|---|---|
| Écran SCK / SDI (MOSI) | 12 / 11 | écran |
| Écran CS / DC / RESET / LED | 10 / 9 / 8 / 14 | écran |
| Tactile T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | écran (broches `T_`) |
| UART TX / RX de l'ESP32 | 17 / 18 | modem, broches 8 / 10 |
| BOOT0 / RESET du modem | 21 / 47 | modem, broches 38 / 40 |
| 5V | 5V | modem, broche 2, et VCC de l'écran |
| 3V3 | 3V3 | modem, broche 1 |
| GND | GND | modem, broche 6, et GND de l'écran |

Le tactile a ses propres fils, séparés de ceux de l'écran. Le lecteur SD de l'écran n'est pas utilisé.

## 1. Imprimez le boîtier

Trois pièces, **sans supports**, dans
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa) :

| Fichier | Pièce | Impression |
|---|---|---|
| `frente.stl` | cadre et parois : fenêtre de l'écran, colonnes, trou de l'antenne, fenêtre de l'USB | face vers le bas |
| `traseira.stl` | capot arrière : rails de l'ESP32, entretoises du modem, aérations | face extérieure vers le bas |
| `pe.stl` | berceau incliné de 15° | base vers le bas |

PETG ou ASA, couches de 0,2 mm, 3 parois, remplissage 20 %.

!!! tip "Mesurez vos modules d'abord"
    Le boîtier suit les dimensions les plus courantes : écran de 105,4 x 68 mm avec trous M3 à 3,2 mm des bords,
    YD-ESP32-S3 de 64 x 28 mm, modem de 65 x 30 mm. Si votre module est différent, les dimensions sont
    en haut de `caixa_max.py` : modifiez-les et régénérez les STL avec Blender.

## 2. Assemblez

1. Fixez l'**écran** sur les quatre colonnes de la façade avec des vis M3 x 8, la vitre tournée vers la fenêtre
   et les broches du côté gauche.
2. Passez le **connecteur SMA de panneau** dans le trou du haut, de l'intérieur vers l'extérieur, et serrez l'écrou.
3. Fixez le **modem** sur les entretoises du capot avec des M2.5 x 6, les puces vers l'intérieur, et branchez le
   U.FL du câble d'antenne.
4. Glissez l'**ESP32** à l'envers entre les rails du capot, l'USB du côté de la fenêtre.
5. Branchez les **jumpers** selon le tableau ci-dessus.
6. Fermez le capot avec quatre M3 x 10 et posez le boîtier dans le berceau. Vissez l'antenne : n'émettez jamais
   sans elle.

## 3. Installez le firmware

1. Ouvrez l'[installateur web](web-installer.md) dans Chrome ou Edge, choisissez **Community Edition** et la
   carte **CE Max (4" touch)**, puis cliquez sur **Connect and install**.
2. Le hotspot crée son propre réseau Wi-Fi. Connectez-vous-y et terminez la [première configuration](setup.md).
3. Flashez le firmware du modem depuis la page web, dans **System > Firmware > MMDVM Modem Firmware**, si
   votre modem est arrivé sans firmware ou avec une ancienne version.

## 4. Calibrez le tactile

Chaque écran tactile sort d'usine un peu différent. Si une touche tombe sur le mauvais bouton, calibrez
depuis la [console série](console.md), avec le câble USB branché à l'ordinateur :

1. Tapez `touch`. Pendant 5 secondes, le hotspot affiche la valeur brute de chaque appui et l'endroit où il tombe à l'écran.
2. Touchez près des quatre coins et notez les valeurs de x et de y sur les bords.
3. Enregistrez avec `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. La valeur par défaut est
   `300 3800 300 3800 1 0 0`. Mettez `swap` à 1 si un mouvement horizontal du doigt change y, et `invx`/`invy`
   à 1 si un axe est inversé.
4. `get touchcal` affiche ce qui est enregistré et `set touchcal default` revient à la valeur par défaut.

Un appui sur la partie haute de l'écran ne fait que le réveiller : les commandes sont dans la barre du bas, pour qu'un
appui involontaire ne choisisse rien dans le menu. Maintenir `OK` presque une seconde fait la même chose que
maintenir le bouton rotatif sur les autres versions.

!!! tip "Si l'image est bizarre"
    - **Fond blanc ou couleurs en négatif :** passez `CE_MAX_TFT_INVERT` à `true` dans
      `src/boards/board_ce_max.h` et recompilez.
    - **Image à l'envers :** `set flip 1` dans la console (le tactile pivote avec).
    - **Image qui saute ou avec des rayures :** raccourcissez les fils de l'écran. Ce sont 40 MHz qui passent par des jumpers.

## Liste de tests

Faites un retour dans une issue, avec des photos :

- [ ] L'installateur flashe et l'écran de 4" affiche l'image, avec les bonnes couleurs et dans le bon sens.
- [ ] La barre tactile répond : `<` et `>` changent d'écran, `OK` confirme, `MENU` ouvre le menu.
- [ ] Le modem est détecté et la radio communique avec le hotspot.
- [ ] Les modules tiennent dans le boîtier et le capot ferme sans pincer les fils.
- [ ] Le câble USB entre par la fenêtre latérale avec le boîtier dans le berceau.

## Licence

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) pour le boîtier. Réalisée par la communauté des
radioamateurs, en mémoire de Gustavo, PU4BLA. Les fichiers et les scripts qui les génèrent sont dans
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
