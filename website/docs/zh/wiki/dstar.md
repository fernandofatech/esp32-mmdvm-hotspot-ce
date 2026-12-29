---
description: "ESP32 MMDVM Hotspot CE 上的 D-STAR：历史、兼容的 Icom 和 Kenwood 电台、XLX、DCS 和 XRF 反射器、UR 命令，以及热点和处于 DR 模式的 Icom 电台的分步设置。"
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">快速设置</p>
<div class="ce-quick__item"><span>频率</span><strong>434.000 MHz</strong><small>单工，热点默认值</small></div>
<div class="ce-quick__item"><span>电台接入</span><strong>RPT1 · RPT2</strong><small>你的呼号 + B，你的呼号 + G</small></div>
<div class="ce-quick__item"><span>你的身份</span><strong>呼号</strong><small>热点配置中的呼号</small></div>
<div class="ce-quick__item"><span>通话去处</span><strong>XLX · DCS · XRF</strong><small>通话时 UR = CQCQCQ</small></div>
</div>

## 这是什么 { #what-it-is }

D-STAR (Digital Smart Technologies for Amateur Radio) 是专为业余无线电制定的数字语音和数据标准。语音为数字方式（DV 模式，GMSK，4800 bit/s），使用 DVSI 的 **AMBE** 编解码器。

**历史。** 日本业余无线电联盟 (JARL) 于 1998 年在日本邮政省的资助下开始研究，并于 2001 年发布该标准。它是开放协议：任何人都可以为它制造电台。Icom 于 2004 年推出了首款 D-STAR 电台 IC-2200H，至今大多数 D-STAR 电台仍由它生产。中继台之间通过反射器互联（REF，使用 DPlus 协议），后来又加入了 DCS、XRF (DExtra) 和 **XLX**；XLX 是 LX3JL 和 LX1IQ 开发的反射器，同时支持 DMR、YSF 等其他模式。Kenwood 也生产 D-STAR 手持机：TH-D74 和 TH-D75。

## 兼容性 { #compatibility }

**电台。**

| 电台系列 | 示例 | 说明 |
|---|---|---|
| Icom 手持机 | ID-52A / ID-52A PLUS、ID-50A | 使用中继台列表的 DR 模式，或手动填写呼号字段 |
| Icom 车载台和固定台 | ID-5100A、ID-4100A、IC-705、IC-9700、IC-7100、IC-905 | 与手持机相同的 DR 模式 |
| Kenwood | TH-D75（以及较早的 TH-D74） | 带 DR 模式的 D-STAR 手持机；菜单与 Icom 不同 |
| 其他 | 较早的 Icom 型号 | 任何能在 70 cm 波段发送 D-STAR DV 语音的电台都可用 |

**网络。**

| 反射器类型 | 协议 | 在本热点上 |
|---|---|---|
| XLX | DCS (UDP 30051) | 是，例如 `XLX123 B` |
| DCS | DCS (UDP 30051) | 是，例如 `DCS001 C` |
| XRF | DExtra (UDP 30001) | 是，例如 `XRF012 A` |
| REF | DPlus | **否**：REF 只接受在 D-STAR 网络上注册过的网关。许多 REF 反射器也可以通过 XLX 或 DCS 反射器到达 |

**本热点在 D-STAR 下的功能**

| 功能 | 支持情况 |
|---|---|
| 与 XLX、DCS、XRF 反射器双向语音，模块 A 到 Z | 是 |
| 从电台用 UR 命令连接和断开 | 是（见下文） |
| 从电台进行回声测试和查询“当前是哪个反射器？” | 是（`       E`、`       I`） |
| 执行命令后在电台上给出简短回复 | 是（可关闭） |
| 在屏幕上显示电台发来的慢速数据文本 | 是 |
| REF (DPlus) 反射器 | 否 |
| 通过 ircDDB 的呼号路由（UR = 某个呼号） | 否 |
| GPS / DPRS 和快速数据 | 否 |

!!! warning "尚未进行空中测试"
    网络侧已经测试（DCS 和 XRF 连接、来自反射器的呼叫）。从 D-STAR 电台发起的呼叫、UR 命令和回声测试尚未进行空中测试。如果你试用了，请到[帮助](../help.md)告诉我们结果。

## 在热点上使用 { #using-it-on-the-hotspot }

D-STAR 的身份就是你的**呼号**（没有数字 ID），即*热点配置*中的呼号。

**选择模式**

* 屏幕：按下旋钮 → *模式：... (Mode)* → *D-STAR*。
* 网页：*模式 → D-Star 模式* → *将 D-Star 设为当前模式*，或使用*当前模式*选择框。
* 控制台：`mode dstar`。

**连接反射器**

* 屏幕：按下旋钮 → *D-Star 反射器 (D-Star reflectors)*：*收藏 (Favourites)*、*XLX / DCS*、*XRF* 或*输入 XLX 编号 (Type an XLX number)*，然后转到模块字母并按下。*加入收藏 (Add to favourites)* 保存它；*断开连接 (Unlink)* 将其断开。
* 网页：*D-Star 模式 → 反射器*：在顶部选择模块，搜索，点击*连接*。
* 控制台：`dstar link XLX123 B`、`dstar unlink`、`dstar find <text>`、`dstar fav XLX123 B`。

反射器列表（DCS 和 XRF，来自 Pi-Star）在首次使用时下载，并保留一周。每次启动时会重新连接已保存的反射器。

**设置**（*D-Star 模式 → D-Star 设置*）：热点模块（默认 B）、回复后缀（默认 `INFO`）、开启或关闭回复、TX 电平（0 = 使用全局值）、*启动时连接已保存的反射器*。控制台：`dstar module C`。

## 设置电台 { #setting-up-the-radio }

**完整示例。** 呼号 `PA1ABC`（请换成你的），热点模块 B（默认），热点频率 434.000 MHz：

| 字段 | 值 |
|---|---|
| 频率 | 434.000 MHz |
| 双工 | 关闭（单工） |
| 模式 | DV |
| MY | `PA1ABC`（你的呼号） |
| RPT1 | `PA1ABC B`（热点呼号，模块字母在第 8 位） |
| RPT2 | `PA1ABC G`（第 8 位为 `G`：网关） |
| UR | `CQCQCQ`，在已连接的反射器上通话 |
| 功率 | 最低档 |

呼号要用空格补齐到 7 个字符，使模块字母落在第 8 位（`PA1ABC B` 有一个空格，`PU2ABC B` 也是，`K1AB   B` 有三个）。热点接受任何 RPT1 和 RPT2，但使用这些值时，电台的表现与配合 Pi-Star 时相同。

### Icom ID-52、ID-50、IC-705、IC-9700（DR 模式）

Icom 电台使用 **DR 模式**和**中继台列表**：DR 只对列表中的条目有效。

1. 把热点加入中继台列表。在 ID-52 上，列表位于 *MENU → MEMORY → Repeater List*；在 Icom 的 CS 软件中则是 *Repeater List* 页面。菜单名称各有不同；请查找 *Repeater List*。
2. 填写条目：名称（例如 *Hotspot*）、**呼号 (call sign)** `PA1ABC B`（你的呼号，模块在第 8 位）、**网关呼号 (gateway call sign)** `PA1ABC G`、频率 **434.000 MHz**、双工 **OFF**。有些电台会先询问类型：请选择 DV 中继台类型，这样才会显示网关字段。
3. 按 **DR**。将 **FROM**（接入中继台）设为 *Hotspot*。
4. 将 **TO** 设为本地 CQ / *Use Reflector* 条目（UR = `CQCQCQ`），即可在热点已连接的反射器上通话。
5. 按下 PTT。热点屏幕显示你的呼号、反射器和 RX。

在 Kenwood TH-D74 / TH-D75 上思路相同（中继台列表、FROM、TO）；名称以 Kenwood 的为准。

### 不使用 DR 模式

大多数 D-STAR 电台也允许为 DV 信道手动输入四个呼号字段（MY、UR、RPT1、RPT2）。请使用上面的表格。菜单名称各有不同；请查找 *Call Sign*。

### 从电台发送命令（UR 字段）

把命令填入 UR，按住 PTT 一秒后松开。热点会执行该命令，绝不会把它发送到反射器，并用一次短发射作答，其文本显示结果：

| UR | 作用 |
|---|---|
| `XLX123BL` | 连接 XLX123 模块 B（反射器、模块、`L`）；也可用 `DCS001CL`、`XRF012AL` |
| `       U` | 断开连接（7 个空格，然后 `U`） |
| `       I` | 告知当前连接的是哪个反射器 |
| `       E` | 回声测试：松开 PTT 后回放你说的话 |

通话前请把 UR 改回 `CQCQCQ`。在 Icom 电台上，TO 列表可以将这些作为 *Reflector* 命令保存（*Link to Reflector*、*Unlink Reflector*、*Echo Test*、*Repeater Information*）；菜单名称各有不同。

## 现成的写频文件 { #ready-codeplug }

Icom 电台可以用 CSV 导入中继台列表，但各型号的列不同，我们无法确认一种通用格式，所以这里暂时没有文件。请按上面的表格手动添加这一个热点条目（另见[现成的写频文件](codeplugs.md#other-modes)）。

## 深入了解 { #go-deeper }

* [JARL D-STAR 标准](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf)（PDF，英文）。
* [Icom：D-STAR](https://icomamerica.com/explore/d-star/)：电台以及 D-STAR 的工作原理。
* [xlxd](https://github.com/LX3JL/xlxd)：XLX 反射器。
* G4KLX 的 [DStarGateway](https://github.com/g4klx/DStarGateway) 和 [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)，本固件遵循的参考实现。
* [Pi-Star](https://www.pistar.uk/)：热点所用 DCS 和 XRF 反射器列表的来源。
* 本站：[网络：D-Star](../networks.md#d-star)、[语音模式](../voice-modes.md)。
