---
description: "本项目最简单的版本：只有 BrandMeister 上的 DMR，没有别的需要选择。"
title: BrandMeister Edition
---

# BrandMeister Edition

本项目最简单、最轻量的版本，适合只使用 **BrandMeister 上的 DMR** 的用户。固件相同，只是选项更少：菜单里没有会选错的东西。

| | Community Edition（社区版） | BrandMeister Edition |
|---|---|---|
| BrandMeister 上的 DMR | 有 | 有 |
| 其他 DMR 网络（TGIF、FreeDMR、ADN、DMR+、SystemX）和 XLX | 有 | 无 |
| D-Star、M17、C4FM/YSF、P25、NXDN、C4FM 转 DMR | 有 | 无 |
| Wi-Fi、网页、在线更新、通话组、BrandMeister 实时、地图、MQTT、Telegram、APRS、POCSAG、电池 | 有 | 有 |
| 固件大小（TFT 口袋热点） | 3.09 MB | 2.96 MB |

## 周年纪念开场

启动时，BrandMeister Edition 会播放一段向该网络致敬的短片：BrandMeister 自 2014 年创立以来的年数（从编译日期算起，因此每个版本都会自动计算）、全球在线的主服务器以及中继台和热点，还有一条关于 BrandMeister 的小知识。与每次启动一样，按三次按钮仍可进入恢复模式。这是社区的非官方致敬。

| | | |
|---|---|---|
| ![1](../assets/screens/tft-bm-intro-1.png) | ![2](../assets/screens/tft-bm-intro-2.png) | ![3](../assets/screens/tft-bm-intro-3.png) |

## 相同的代码，每次更新都同步

在每个版本中，BrandMeister Edition 都与社区版由相同的代码编译而成：每个修复和每项新功能都在同一天进入两个版本，只有与 BrandMeister 无关的部分不包含在内。

## 安装

在[在线安装器](web-installer.md)中选择 **BrandMeister Edition**。目前仅提供给 TFT 口袋热点（T-Display-S3）。

或者，在已运行社区版的热点上：**固件更新 › 版本类型：BrandMeister**（Firmware update › Edition: BrandMeister），选择一个版本，按两次。不需要数据线。

## 更新

在线更新会保持在同一版本类型：BrandMeister Edition 热点从每次发布中下载 `tdisplay-s3-bm-app.bin`。屏幕上的版本号旁边显示 **BM**，控制台的 `status` 显示 `"edition":"BrandMeister Edition"`。

## 回到完整版

在热点上：**固件更新 › 版本类型：Community**（Firmware update › Edition: Community），选择一个版本，按两次。或者用网页安装器安装 *Community Edition*。除非您擦除设备，否则设置会保留。

在热点的网页上：**系统 › 固件**。在 BrandMeister Edition 上，那里会显示一条提示，带有**安装 Community Edition（完整版）**按钮，可一步安装最新的完整版。
