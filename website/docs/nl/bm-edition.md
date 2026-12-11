---
description: "De eenvoudigste build van dit project: alleen DMR op BrandMeister, verder niets te kiezen."
title: BrandMeister Edition
---

# BrandMeister Edition

De eenvoudigste en lichtste build van dit project, voor wie alleen **DMR op BrandMeister** gebruikt.
Het is dezelfde firmware met minder keuzes: niets wat je in de menu's verkeerd kunt zetten.

| | Community Edition | BrandMeister Edition |
|---|---|---|
| DMR op BrandMeister | ja | ja |
| Andere DMR-netwerken (TGIF, FreeDMR, ADN, DMR+, SystemX) en XLX | ja | nee |
| D-Star, M17, C4FM/YSF, P25, NXDN, C4FM naar DMR | ja | nee |
| Wi-Fi, webpagina, online update, talkgroups, BrandMeister live, kaart, MQTT, Telegram, APRS, POCSAG, accu | ja | ja |
| Grootte van de firmware (TFT-zakhotspot) | 3,09 MB | 2,96 MB |

## De jubileum-intro

Bij het opstarten speelt de BrandMeister Edition een kort eerbetoon aan het netwerk: de jaren sinds BrandMeister in 2014 begon (geteld vanaf de builddatum, dus elke release telt vanzelf mee), de masters en de repeaters en hotspots die wereldwijd online zijn, en een weetje over BrandMeister. Drie keer op de knop drukken opent nog steeds het herstel, zoals bij elke start. Het is een onofficieel eerbetoon van de gemeenschap.

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## Dezelfde code, elke update

De BrandMeister Edition wordt bij elke release uit dezelfde code gebouwd als de Community Edition: elke correctie en elke nieuwe functie komt op dezelfde dag in beide; alleen wat niet BrandMeister is blijft weg.

## Installeren

Kies in de [online installer](web-installer.md) **BrandMeister Edition**. Voorlopig bestaat die
alleen voor de TFT-zakhotspot (T-Display-S3).

Of, op een hotspot die al de Community Edition draait: **Firmware bijwerken › Editie: BrandMeister**, kies een versie en druk twee keer. Zonder kabel.

## Updates

Online updates blijven in dezelfde editie: een hotspot met de BrandMeister Edition downloadt
`tdisplay-s3-bm-app.bin` van elke release. Het scherm toont **BM** naast de versie, en
`status` in de console meldt `"edition":"BrandMeister Edition"`.

## Terug naar de volledige editie

Op de hotspot: **Firmware bijwerken › Editie: Community**, kies een versie en druk twee keer. Of installeer de *Community Edition* met de webinstaller. Instellingen blijven, tenzij je het apparaat wist.

Via de webpagina van de hotspot: **System › Firmware**. Op de BrandMeister Edition staat daar een melding met de knop **Install the Community Edition (complete)**, die in één keer de nieuwste complete versie installeert.
