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
| D-Star, M17, C4FM/YSF, P25, NXDN, C4FM to DMR | yes | no |
| Wi-Fi, web page, online update, talkgroups, BrandMeister live, map, MQTT, Telegram, APRS, POCSAG, battery | yes | yes |
| Firmware size (TFT pocket hotspot) | 3.09 MB | 2.96 MB |

## The anniversary intro

When it starts, the BrandMeister Edition plays a short tribute to the network: the years since BrandMeister began in 2014 (counted from the build date, so each release counts on its own), the masters and the repeaters and hotspots online around the world, and a BrandMeister fact. Three presses of the button still open recovery, as on every boot. It is an unofficial community tribute.

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## Same code, every update

The BrandMeister Edition is built from the same code as the Community Edition, in every release: every fix and every new feature arrives in both on the same day, only the parts that are not BrandMeister stay out.

## Installing

In the [online installer](web-installer.md) choose **BrandMeister Edition**. For now it exists for
the TFT pocket hotspot (T-Display-S3).

Or, on a hotspot that already runs the Community Edition: **Update firmware › Edition: BrandMeister**, pick a version, push twice. No cable needed.

## Updates

Online updates stay in the same edition: a BrandMeister Edition hotspot downloads
`tdisplay-s3-bm-app.bin` from each release. The screen shows **BM** next to the version, and
the console `status` says `"edition":"BrandMeister Edition"`.

## Back to the complete edition

On the hotspot: **Update firmware › Edition: Community**, pick a version, push twice. Or install the *Community Edition* with the web installer. Settings stay unless you erase the device.

From the hotspot's web page: **System › Firmware**. On the BrandMeister Edition it shows a notice with the button **Install the Community Edition (complete)**, which installs the newest complete version in one go.
