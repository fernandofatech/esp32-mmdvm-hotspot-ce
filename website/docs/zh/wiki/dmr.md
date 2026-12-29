---
description: "ESP32 MMDVM Hotspot CE 上的 DMR：模式历史、兼容的电台和网络、热点支持的功能，以及热点和 AnyTone、TYT、Retevis、OpenGD77 电台的分步设置。"
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">快速设置</p>
<div class="ce-quick__item"><span>频率</span><strong>434.000 MHz</strong><small>单工，热点默认值</small></div>
<div class="ce-quick__item"><span>电台接入</span><strong>CC 1 · TS2</strong><small>色码 1，时隙 2</small></div>
<div class="ce-quick__item"><span>你的身份</span><strong>DMR ID</strong><small>从 RadioID 获取</small></div>
<div class="ce-quick__item"><span>通话去处</span><strong>TG 91</strong><small>全球；测试用 Parrot 9990</small></div>
</div>

## 这是什么 { #what-it-is }

DMR (Digital Mobile Radio) 是欧洲电信标准化协会 ETSI 制定的开放数字无线电标准。它把一个 12.5 kHz 信道分成**两个时隙**，因此一台中继台可以同时承载两路通话；语音使用 DVSI 的 **AMBE+2** 编解码器。

**历史。** ETSI 于 2005 年 4 月发布了首个 DMR 标准 TS 102 361，面向专业和商用无线电。业余无线电爱好者大约从 2010 年开始使用它，由 DMR-MARC 网络带头，使用的是为专业市场制造的中继台。随后出现了低价手持机，2015 年 11 月 **BrandMeister** 启动：一个为业余无线电爱好者打造的全球主站网络。像本机这样的热点使用 Jonathan Naylor G4KLX 的 MMDVM 协议和软件，本固件也遵循它们。

## 兼容性 { #compatibility }

**电台。** 几乎所有 DMR 电台都能与单工热点配合使用：只需要能在同一频率上收发，并设置色码和时隙 2。

| 电台系列 | 示例 | 说明 |
|---|---|---|
| AnyTone | AT-D878UV、AT-D878UVII、AT-D578UV、AT-D168UV、AT-D868UVE | 原厂 CPS 或 [qdmr](https://dm3mat.de/software/qdmr) |
| TYT 和 Retevis | MD-380、MD-390、MD-UV380、MD-UV390、MD-2017，Retevis RT3S、RT8、RT82 | 原厂 CPS 或 qdmr；MD-UV380 系列还可运行 OpenGD77 |
| Radioddity 和 Baofeng | GD-77、GD-73、RD-5R、DM-1801、DM-32UV | 原厂 CPS 或 qdmr |
| 开源固件 | OpenGD77 及其适用于 RD-5R、DM-1801、MD-UV380 和 DM-1701 的版本 | 自带 CPS 的免费固件 ([OpenGD77](https://www.opengd77.com/))；qdmr 也能为它们写频 |
| 商用 DMR 电台 | Motorola、Hytera 等 | 需要一个设有热点频率、色码和 TS2 的信道；用厂商软件写频 |

**网络。** 热点使用 Homebrew (MMDVM) 协议，因此可以登录 BrandMeister、TGIF、FreeDMR、ADN Systems、DMR+ (IPSC2)、SystemX 和其他 Homebrew 主站，还可以把 **XLX 反射器**用作 DMR 网络。服务器、端口和密码见：[网络](../networks.md)。

**本热点在 DMR 下的功能**

| 功能 | 支持情况 |
|---|---|
| 通话组组呼，双向 | 是 |
| 私人呼叫（例如 9990 回声测试、4000 断开连接） | 是 |
| 从热点（旋钮、网页、控制台）连接通话组，无需给电台写频 | 是（[通话组](../talkgroups.md)） |
| 私人呼叫模式（你电台的呼叫只发给一个台） | 是 |
| 以 XLX 反射器作为网络，模块 A 到 Z | 是（[见下文](#xlx)） |
| BrandMeister 和 TGIF 上的静态通话组（API 密钥） | 是（[BrandMeister 管理器](../talkgroups.md#bm-manager)） |
| 从你的电台通过私人呼叫发送远程命令 | 是，默认关闭（[远程命令](../talkgroups.md#remote-commands)） |
| 在屏幕上显示 Talker Alias | 是，从网络接收 |
| 时隙 | 单工热点上为 **TS2**（*电台设置 (Radio setup)* 页面会显示应使用哪个时隙） |
| 来自电台的 DMR 短信、GPS / 位置和其他数据 | **是**，双向：BrandMeister 短信，以及 GPS 到 APRS（[方法](../talkgroups.md#sms-gps)） |
| 迟后进入（呼叫开始后才收到电台信号） | 在屏幕上显示，但不发送到网络：只有收到完整无误的语音头之后才会发送呼叫 |

## 在热点上使用 { #using-it-on-the-hotspot }

首次设置（呼号、DMR ID、网络、密码、频率、色码）见[首次设置](../setup.md)。然后：

**选择模式**

* 屏幕：按下旋钮 → *模式：... (Mode)* → *DMR*。
* 网页：仪表板上的*当前模式*选择框。
* 控制台：`mode dmr`。

**查看电台需要的值。** 按下旋钮 → *电台设置*。该页面显示频率、色码、时隙 (2)、一个通话组和你的 ID：请严格按这些值给电台写频。

**选择通话组**

* 从电台：在某个通话组上按下 PTT。网络会连接它（动态通话组）。
* 屏幕：按下旋钮 → *通话组 (Talkgroups)* → *收藏 (Favourites)*、*全部 BrandMeister 通话组 (All BrandMeister talkgroups)*、*输入通话组 (Type a talkgroup)* 或*私人呼叫 (Private call)*。转动并按下即可连接。
* 网页：*模式 → DMR 模式 → 通话组*：点击收藏项旁边的*连接*，或输入编号。
* 控制台：`tg 91`；`unlink` 断开动态通话组；`fav add 724 Brazil` 保存一个收藏。

要全部断开：按下旋钮 → *断开通话组 (4000) (Disconnect TG (4000))*，或点击网页按钮*断开通话组 (4000)*，或从电台向 4000 发起私人呼叫。

### 用 XLX 反射器代替主站 { #xlx }

网页：*DMR 模式 → DMR 网络 → 服务器 → XLX 反射器*，选择编号和模块，点击*立即连接（不重启）*。屏幕：按下旋钮 → *通话组* → *XLX 反射器 (XLX reflectors)*、*输入 XLX 编号 (Type an XLX number)*、*模块 (Module)*、*断开连接 (Unlink)*。控制台：`xlx link 950 D`、`xlx module E`、`xlx off`。在电台上使用 **TG 6**、TS2 通话。详情见：[XLX 反射器](../networks.md#xlx)。

## 设置电台 { #setting-up-the-radio }

使用热点默认值的**完整示例**（如果你改过频率和色码，请相应替换）：

| 字段 | 值 |
|---|---|
| 信道类型 | 数字 (DMR) |
| RX 频率 | 434.000 MHz |
| TX 频率 | 434.000 MHz（单工，无频差） |
| 色码 | 1 |
| 时隙 | 2 |
| TX 联系人 | TG 91，组呼 |
| RX 组列表 | TG 9、TG 91、TG 724（你的国家），使用 XLX 时加上 TG 6 |
| Radio ID | 从 [RadioID](https://www.radioid.net/) 获取的 DMR ID，并填入你的呼号 |
| 功率 | 最低档 |
| 附加联系人 | 9990 私人呼叫（回声测试），4000 私人呼叫（断开连接） |

设置 ESSID 后，热点会以你的 DMR ID 再加两位数字登录（例如 `123456701`）；电台仍使用原本的 7 位 ID。

### AnyTone AT-D878UV、AT-D578UV、AT-D168UV

在 AnyTone CPS 中：

1. *Digital Contact List*（*Talk Groups*）：将 TG 91、9、724 添加为组呼；将 9990 和 4000 添加为私人呼叫。
2. *Receive Group List*：建立一个包含 TG 9、91 和 724 的列表。
3. *Channel*：新建信道，*Channel Type* = D-Digital，*Receive Frequency* 和 *Transmit Frequency* = 434.00000，*Color Code* = 1，*Slot* = 2，*Contact* = TG 91，*Receive Group List* = 上面的列表，*Radio ID* = 你的 ID，*Transmit Power* = Low。
4. *Zone*：把信道放入一个区域，然后写入电台。

菜单和字段名称在不同 CPS 版本和型号之间略有差异。qdmr 可以用我们的[现成写频文件](codeplugs.md#qdmr)写入相同的信道。

### TYT MD-380 / MD-UV380 和 Retevis RT3S

在 TYT CPS 中：在 *Digital Contacts* 下添加联系人，建立一个 *Digital RX Group List*，然后新建信道，*Channel Mode* = Digital，RX 和 TX 频率相同，*Color Code* = 1，*Repeater Slot* = 2，*Contact Name* = TG 91，并选择该组列表。用词因 CPS 版本而异；请查找 *slot*、*color code* 和 *group list*。qdmr 也支持这些电台。

### 使用 OpenGD77 的 Radioddity GD-77（或任何电台）

在 OpenGD77 CPS 中载入[现成的写频文件](codeplugs.md#opengd77)里的 CSV 文件，或直接在电台上操作：新建一个 434.000 MHz 的信道，设置 *Colour Code* 1、*Timeslot* 2 和 TG 91 联系人。在 OpenGD77 上，你还可以从电台自己的菜单更换通话组；配合本热点，你也可以让电台停在一个信道上，用旋钮连接通话组。

### 测试

1. 选择该信道，在 TG 91 上按住 PTT 两秒。热点屏幕显示你的呼号、*TG 91* 和 RX；网络会连接 TG 91。
2. 选择 *HS Parrot 9990* 并说几句话：BrandMeister 会回放它们。
3. 没有回应？先检查色码和时隙；如果屏幕显示误码率很高，再使用旋钮菜单上的*校准 (Calibrate)*（[屏幕](../screens.md#calibrate)）。

## 现成的写频文件 { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)：qdmr 格式，适用于 AnyTone、TYT、Retevis、Radioddity、Baofeng DMR 和 OpenGD77 电台。
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)：用于 OpenGD77 CPS 的 CSV 导入。

其中的内容以及载入方法见：[现成的写频文件](codeplugs.md#dmr)。它们只是示例：写入电台前请检查。

## 深入了解 { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/)：DMR 空中接口标准（免费下载）。
* [BrandMeister](https://brandmeister.network/) 和 [BrandMeister wiki](https://wiki.brandmeister.network/)（打开 wiki 前可能会出现机器人验证）。
* [TGIF](https://tgif.network/) 和 [FreeDMR](https://www.freedmr.uk/)：其他 DMR 网络。
* [RadioID](https://www.radioid.net/)：获取你的 DMR ID。
* [qdmr](https://dm3mat.de/software/qdmr) 及其[手册](https://static.dm3mat.de/qdmr/manual/)。
* [OpenGD77](https://www.opengd77.com/)：适用于许多 DMR 电台的开源固件。
* [DVSI](https://www.dvsinc.com/)：AMBE+2 编解码器背后的公司。
* G4KLX 的 [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) 和 [DMRGateway](https://github.com/g4klx/DMRGateway)，以及 XLX 反射器 [xlxd](https://github.com/LX3JL/xlxd)。
* [Pi-Star](https://www.pistar.uk/) 和 [WPSD 手册](https://manual.wpsd.radio/)：许多教程所指的 Raspberry Pi 热点软件。
* 本站：[通话组](../talkgroups.md)、[网络](../networks.md)、[语音模式](../voice-modes.md)。
