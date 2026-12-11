---
description: "La versione più semplice di questo progetto: solo DMR su BrandMeister, niente da scegliere."
title: BrandMeister Edition
---

# BrandMeister Edition

La versione più semplice e leggera di questo progetto, per chi usa solo **DMR su BrandMeister**.
È lo stesso firmware con meno scelte: niente da sbagliare nei menu.

| | Community Edition | BrandMeister Edition |
|---|---|---|
| DMR su BrandMeister | sì | sì |
| Altre reti DMR (TGIF, FreeDMR, ADN, DMR+, SystemX) e XLX | sì | no |
| D-Star, M17, C4FM/YSF, P25, NXDN, C4FM verso DMR | sì | no |
| Wi-Fi, pagina web, aggiornamento online, talkgroup, BrandMeister dal vivo, mappa, MQTT, Telegram, APRS, POCSAG, batteria | sì | sì |
| Dimensione del firmware (hotspot tascabile con TFT) | 3,09 MB | 2,96 MB |

## L'apertura per l'anniversario

All'accensione la BrandMeister Edition mostra un piccolo omaggio alla rete: gli anni da quando BrandMeister è nato, nel 2014 (contati dalla data della versione, così ogni versione conta da sola), i master e i ripetitori e hotspot in onda nel mondo, e una curiosità su BrandMeister. Tre pressioni del pulsante aprono ancora il ripristino, come a ogni avvio. È un omaggio non ufficiale della comunità.

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## Stesso codice, ogni aggiornamento

La BrandMeister Edition nasce dallo stesso codice della Community Edition, in ogni versione: ogni correzione e ogni novità arrivano a entrambe lo stesso giorno; resta fuori solo ciò che non è BrandMeister.

## Installazione

Nell'[installer online](web-installer.md) scegli **BrandMeister Edition**. Per ora esiste per
l'hotspot tascabile con TFT (T-Display-S3).

Oppure, su un hotspot che usa già la Community Edition: **Aggiorna firmware › Edizione: BrandMeister**, scegli una versione e premi due volte. Senza cavo.

## Aggiornamenti

L'aggiornamento online resta nella stessa edizione: un hotspot BrandMeister Edition scarica
`tdisplay-s3-bm-app.bin` da ogni versione. Lo schermo mostra **BM** accanto alla versione e lo
`status` della console dice `"edition":"BrandMeister Edition"`.

## Tornare all'edizione completa

Sull'hotspot: **Aggiorna firmware › Edizione: Community**, scegli una versione e premi due volte. Oppure installa la *Community Edition* con l'installer web. Le impostazioni restano, a meno che tu non cancelli il dispositivo.

Dalla pagina web dell'hotspot: **System › Firmware**. Nella BrandMeister Edition mostra un avviso con il pulsante **Install the Community Edition (complete)**, che installa in una volta la versione completa più recente.
