---
description: "The simplest build of this project: DMR on BrandMeister only, nothing else to choose."
title: BrandMeister Edition
---

# BrandMeister Edition

The simplest and lightest build of this project, for whoever only uses **DMR on BrandMeister**.
It is the same firmware with fewer choices: nothing to get wrong in the menus.

| | Community Edition | BrandMeister Edition |
|---|---|---|
| DMR on BrandMeister | yes | yes |
| Other DMR networks (TGIF, FreeDMR, ADN, DMR+, SystemX) and XLX | yes | no |
| D-Star, C4FM/YSF, P25, NXDN, C4FM to DMR | yes | no |
| Wi-Fi, web page, online update, talkgroups, BrandMeister live, map, MQTT, Telegram, APRS, POCSAG, battery | yes | yes |
| Firmware size (TFT pocket hotspot) | 3.07 MB | 2.93 MB |

## Installing

In the [online installer](web-installer.md) choose **BrandMeister Edition**. For now it exists for
the TFT pocket hotspot (T-Display-S3).

## Updates

Online updates stay in the same edition: a BrandMeister Edition hotspot downloads
`tdisplay-s3-bm-app.bin` from each release. The screen shows **BM** next to the version, and
the console `status` says `"edition":"BrandMeister Edition"`.

## Going back to the full edition

Install the *Community Edition* with the online installer. Your settings stay unless you erase
the device.
