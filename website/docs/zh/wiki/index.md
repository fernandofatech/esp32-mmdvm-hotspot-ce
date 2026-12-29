---
description: "哪种数字语音模式适合哪种电台，以及 ESP32 MMDVM Hotspot CE 在每种模式下的功能：DMR、C4FM（YSF 和 FCS）、D-Star、P25、NXDN、M17 和 C4FM > DMR。"
---

# 什么模式，配什么电台

本 wiki 为热点的每种语音模式各设一页。每一页用几行文字介绍该模式的来历，列出支持它的电台和网络，准确说明热点在该模式下能做什么、不能做什么，并一步步带你设置热点和电台。各模式的简要版本见[语音模式](../voice-modes.md)；服务器详情见[网络](../networks.md)。

## 从你的电台开始

用什么模式取决于你手上的电台。请在第一列中找到它：

| 你的电台 | 热点上的模式 | 页面 |
|---|---|---|
| DMR 电台：AnyTone、TYT、Retevis、Radioddity、Baofeng DMR、Motorola、Hytera…… | DMR | [DMR](dmr.md) |
| Yaesu System Fusion 电台（FT5D、FT3D、FTM-300D、FT-70D……） | YSF（反射器和 FCS 房间） | [C4FM / YSF](c4fm.md) |
| 同样的 Yaesu 电台，但你想上 DMR 通话组 | C4FM > DMR | [跨模式](cross-modes.md) |
| Icom D-STAR 电台（ID-52、ID-50、IC-705、IC-9700……） | D-STAR | [D-Star](dstar.md) |
| P25 电台（常见的是二手公共安全电台） | P25 | [P25](p25.md) |
| NXDN 电台（Kenwood NXDN、Icom IDAS） | NXDN | [NXDN](nxdn.md) |
| M17 电台（CS7000-M17、OpenRTX、Module17） | M17 | [M17](m17.md) |

有些电台支持不止一种模式。请选择你最常用的那种：热点**一次只运行一种模式**，不会在各模式间扫描。切换大约需要一秒，无需重启。

## 各模式对比

| 模式 | 语音编解码器 | 信道 | 电台接入码 | 你在网络上的身份 | 通话去处 |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12.5 kHz，2 个时隙 | 色码（热点默认 1），时隙 2 | DMR ID | 通话组（BrandMeister、TGIF、FreeDMR……）或 XLX 模块 |
| C4FM | AMBE+2 (DN) 或 IMBE (VW) | 12.5 kHz | DG-ID 00 | 呼号 | YSF 反射器、FCS 房间 |
| D-STAR | AMBE | 约 6 kHz (GMSK) | 无（RPT1 / RPT2 字段） | 呼号 | XLX、DCS、XRF 反射器 |
| P25 第 1 阶段 | IMBE | 12.5 kHz | NAC（热点默认 293） | DMR ID | P25 反射器（编号 = 通话组） |
| NXDN | AMBE+2 | 6.25 kHz (NXDN 4800) | RAN（热点默认 1） | NXDN ID | NXDN 反射器（编号 = 通话组） |
| M17 | Codec 2 | 9 kHz | CAN 0 | 呼号 | M17 反射器，模块 A 到 Z |

编解码器之所以重要，只有一个原因：两种模式只有在使用相同编解码器时，才能不用声码器芯片就互联。这就是为什么处于 **DN** 的 C4FM 电台可以通过热点在 DMR 上通话，而 VW 不行。参见[跨模式](cross-modes.md)。

## 本热点上各模式的共同点

* **单工，一个频率。** 电台在热点频率上收发。出厂默认为 **434.000 MHz**（`include/config.h` 中的 `DMR_RX_FREQ` / `DMR_TX_FREQ`）；请在首次设置时改成你所在国家允许的热点频率，并避开中继台上行频率和卫星频率。所有模式都使用同一个频率。
* **在一处选择模式。** 按下旋钮 → *模式：... (Mode)*、网页仪表板上的*当前模式*选择框，或在[串口控制台](../console.md)输入 `mode <name>`。
* **选择会保留**到重启之后，各模式的反射器或通话组也一样。
* **低功率就够了。** 电台就在热点旁边：请使用最低功率档。

## 现成的电台文件

[现成的写频文件](codeplugs.md)中有可以载入写频软件的文件（支持许多 DMR 电台的 qdmr、OpenGD77 CPS），以及为电台无法导入文件的模式准备的设置表。
