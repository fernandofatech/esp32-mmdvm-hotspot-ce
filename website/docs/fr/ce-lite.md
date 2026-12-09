---
description: "CE Lite : le hotspot DMR le moins cher de la communauté. Trois modules prêts à l'emploi (ESP32-S3 DevKit, modem MMDVM_HS et écran SPI de 1,9\") sur une carte simple de 98 x 74 mm, uniquement en composants traversants, et un boîtier imprimé en 3D qui tient debout sur le bureau. Environ 24 à 45 US$."
image: assets/og/lite-en.jpg
---

# CE Lite : le hotspot le moins cher

La **CE Lite** est la version la moins chère du hotspot de cette communauté. Au lieu d'une carte que l'usine
soude entièrement, comme la [CE Pocket](pocket.md), elle réunit **trois modules prêts à l'emploi** sur
une carte simple, uniquement en composants traversants, que vous soudez avec un fer ordinaire. Elle tient
debout sur le bureau dans un boîtier imprimé en 3D, l'écran et le bouton rotatif face à vous et l'antenne vers le haut.

![CE Lite dans son boîtier, debout sur le bureau, antenne vers le haut](../assets/lite/hero.jpg)

!!! warning "Conception seulement : aucune carte n'a encore été fabriquée"
    La carte passe les vérifications automatiques (DRC et ERC sans erreur) et le firmware compile
    (`ce-lite`), mais **personne n'en a encore monté une**, et l'écran SPI n'a pas encore tourné sur du matériel.
    Commandez un petit lot, montez-en une et racontez le résultat dans une
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Vidéo

Environ deux minutes, narrée par PU2TQF : ce qu'il y a sur la carte, ce qu'elle coûte et comment la monter.

<video controls preload="none" poster="../../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-en.mp4"></video>

La narration est en anglais.

## Ce que vous obtenez

| Dans le boîtier | De côté |
|---|---|
| ![de face](../assets/lite/caixa-frente.jpg) | ![de côté, incliné de 15 degrés vers l'arrière](../assets/lite/caixa-lado.jpg) |
| ![arrière : aérations et passage du câble](../assets/lite/caixa-tras.jpg) | ![boîtier ouvert : façade, carte et pied](../assets/lite/caixa-explodida.jpg) |

| Carte montée | Les modules |
|---|---|
| ![carte avec les trois modules](../assets/lite/placa-hero.jpg) | ![modules sortis de leurs supports](../assets/lite/explodida.jpg) |
| ![vue de dessus](../assets/lite/frente.jpg) | ![dos de la carte](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (ou un clone avec le même brochage 2 x 22) : c'est le hotspot lui-même, avec
  le Wi-Fi, les réseaux et le tableau de bord web. USB en bas.
- **Modem MMDVM_HS simplex** au format Raspberry Pi Zero, le même que dans les hotspots du commerce, avec
  l'antenne en haut.
- **Écran IPS de 1,9", 170 x 320**, module SPI à 8 broches. Même dalle que le T-Display-S3, donc tous les écrans
  du firmware ont le même rendu.
- **Bouton rotatif** EC11 qui tourne et s'enfonce, un bouton **NEXT** et une **LED** d'état.
- Alimenté par **USB** : pas de batterie.
- Carte de **98 x 74 mm**, deux couches, sous les 10 x 10 cm (la taille la moins chère chez les fabricants), avec
  **uniquement des composants traversants** : pas d'assemblage en usine.

## Ce que ça coûte

Environ **24 à 45 US$ par hotspot**, presque tout pour le modem et le DevKit, plus environ 5 US$ pour
le boîtier. Les modules viennent de boutiques dont les prix changent chaque semaine : vérifiez avant d'acheter. Le
tableau complet, avec les références LCSC des petits composants, se trouve dans le
[README de la carte](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Composant | Qté | Approx. (US$) |
|---|---|---|
| Carte de 98 x 74 mm, 2 couches (lot de 5) | 1 | 0,40 + port |
| ESP32-S3-DevKitC-1 N16R8 ou clone | 1 | 4,50 à 13 |
| Modem MMDVM_HS simplex, format Pi Zero | 1 | 15 à 25 |
| Écran IPS 1,9" ST7789 170x320 SPI, 8 broches | 1 | 3 à 5 |
| Barrettes : 2 femelles 1x22, 1 mâle 2x20, 1 femelle 1x8 | | 0,60 |
| Encodeur EC11 avec poussoir, axe de 20 mm, et capuchon de bouton | 1 | 0,50 à 2,30 |
| Poussoir 6 x 6 mm (5 mm de haut), LED 3 mm, résistance 1k, 100 µF, 100 nF | | 0,15 |
| **Boîtier :** adaptateur SMA coudé, mâle vers femelle | 1 | 1 |
| **Boîtier :** câble USB-C avec fiche en L (90°) | 1 | 2 |
| **Boîtier :** 3 vis autotaraudeuses M3 x 16 et environ 70 g de PETG | | 1,60 |

## Connexions

| Signal | GPIO du DevKit | Va vers |
|---|---|---|
| UART TX / RX de l'ESP32 | 17 / 18 | modem, broches 8 / 10 |
| BOOT0 / RESET du modem | 16 / 15 | modem, broches 38 / 40 |
| Écran SCL / SDA | 12 / 11 | écran |
| Écran CS / DC / RES / BLK | 10 / 9 / 14 / 13 | écran |
| Bouton rotatif A / B | 4 / 5 | EC11 |
| Poussoir du bouton rotatif | 0 (BOOT) | EC11 |
| Bouton NEXT | 6 | SW2 |
| LED d'état | 7 | D1, via R1 |

!!! tip "Vérifiez l'ordre des broches de l'écran avant de souder"
    La plupart des modules SPI de 1,9" utilisent `GND VCC SCL SDA RES DC CS BLK`, mais certains vendeurs
    inversent des broches. Si le vôtre est différent, câblez-le avec des fils courts.

## 1. Commandez la carte

Envoyez [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
à [JLCPCB](https://jlcpcb.com) ou [PCBWay](https://www.pcbway.com) : **2 couches, 1,6 mm**, n'importe quelle couleur,
finition HASL, 5 cartes. **Sans assemblage** : il n'y a aucun composant CMS. Le schéma et les plans de montage
sont dans [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Soudez

![la carte, face avant](../assets/lite/placa-top.png)

1. Les composants les plus bas d'abord : R1, C2, le bouton NEXT.
2. Les deux barrettes femelles 1x22 du DevKit, la barrette mâle 2x20 du modem, la femelle 1x8
   de l'écran, C1 (la patte longue va au `+`) et le bouton rotatif.
3. La **LED** : si vous utilisez le boîtier, gardez les **pattes longues**, avec le sommet de la LED à environ 15 mm
   au-dessus de la carte, pour qu'elle se voie par le petit trou de la façade.
4. Enfichez le DevKit avec l'USB sur le bord du bas, le modem avec le SMA en haut et l'écran
   face vers le haut.

## 3. Imprimez le boîtier

Quatre pièces, **sans supports**, dans
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa) :

| Fichier | Pièce | Impression |
|---|---|---|
| `frente.stl` | façade : fenêtre de l'écran, bouton rotatif, NEXT, LED et ouverture de l'antenne | face vers le bas |
| `fundo.stl` | fond : appuis de la carte, trous des vis, aérations | dos vers le bas |
| `pe.stl` | pied : berceau incliné de 15°, passage du câble | base vers le bas |
| `botao.stl` | poussoir du bouton NEXT | tête vers le bas |

PETG ou ASA, couches de 0,2 mm, 3 parois, remplissage 20 %. Fermé, le boîtier mesure 105 x 82,5 x 25 mm.

## 4. Assemblez

1. Posez la carte, avec les modules, sur les appuis du fond.
2. Placez le poussoir NEXT dans son trou de la façade, par l'intérieur, et refermez la façade sur la carte.
   Trois vis **M3 x 16** entrent par l'arrière, traversent la carte et se vissent dans les colonnes de la façade. Les cales
   de la façade maintiennent le modem sur son connecteur.
3. Emboîtez le capuchon sur l'axe de l'encodeur.
4. Vissez l'**adaptateur SMA coudé** sur le SMA du modem, par l'ouverture du coin supérieur,
   orientez-le vers le haut et vissez l'antenne. N'émettez jamais sans antenne.
5. Branchez un câble USB-C à **fiche en L** sur le port du DevKit marqué **USB** (en bas), posez le
   boîtier sur le pied et faites passer le câble vers l'arrière par le passage.

## 5. Installez le firmware

1. Ouvrez l'[installateur web](web-installer.md) dans Chrome ou Edge, choisissez **Community Edition** et la
   carte **CE Lite (DevKit + SPI TFT)**, puis cliquez sur **Connect and install**.
2. Le hotspot crée son propre réseau Wi-Fi. Connectez-vous-y et terminez la [première configuration](setup.md).
3. Flashez le firmware du modem depuis la page web, dans **System > Firmware > MMDVM Modem Firmware**, si
   votre modem est arrivé sans firmware ou avec une ancienne version.
4. Si l'image est à l'envers, tapez `set flip 1` dans la [console série](console.md).

## Liste de tests

Faites un retour dans une issue, avec des photos :

- [ ] Avant la mise sous tension, pas de court-circuit entre **3V3** et **GND**.
- [ ] L'installateur web flashe et l'écran affiche l'image (l'écran SPI est la partie nouvelle).
- [ ] Bouton rotatif : tourner change d'écran, appuyer ouvre le menu. NEXT et la LED fonctionnent.
- [ ] Le modem est détecté et la radio communique avec le hotspot.
- [ ] Dans le boîtier : l'écran se voit en entier par la fenêtre, le bouton rotatif et NEXT ne frottent pas, la LED
      est visible.
- [ ] L'antenne sur l'adaptateur coudé est bien fixée et le câble USB passe dans le passage du pied.

## Licence

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Réalisée par la communauté des radioamateurs, en mémoire
de Gustavo, PU4BLA. Les fichiers, les scripts qui les génèrent et les notes complètes sont dans
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
