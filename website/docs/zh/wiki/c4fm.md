---
description: "ESP32 MMDVM Hotspot CE 上的 Yaesu System Fusion (C4FM)：历史、兼容的 Yaesu 电台、YSF 反射器与 FCS 房间、不支持的功能 (Wires-X)，以及热点和 FT5D、FT-70D、FTM 系列电台的分步设置。"
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">快速设置</p>
<div class="ce-quick__item"><span>频率</span><strong>434.000 MHz</strong><small>单工，热点默认值</small></div>
<div class="ce-quick__item"><span>电台接入</span><strong>DG-ID 00</strong><small>DN 模式（VW 在 YSF 上也可用）</small></div>
<div class="ce-quick__item"><span>你的身份</span><strong>呼号</strong><small>在电台中设置</small></div>
<div class="ce-quick__item"><span>通话去处</span><strong>YSF · FCS</strong><small>反射器和房间</small></div>
</div>

## 这是什么 { #what-it-is }

System Fusion 是 Yaesu 的数字模式。它在 12.5 kHz 信道内使用 **C4FM** 调制，有几种发射方式：**V/D**（电台上显示为 **DN**：一半信道传语音，使用 AMBE+2 编解码器，另一半传数据）、**Voice FR**（显示为 **VW**：整个信道都用于语音，使用 IMBE 编解码器）、**Data FR**（高速数据）以及普通模拟 FM。在热点上，“YSF” 指的是网络协议和反射器的名称。

**历史。** Yaesu 于 2013 年 9 月推出 System Fusion，首批产品是 FT1D 手持机、FTM-400D 车载台和 DR-1 中继台。Yaesu 自己的互联网互联系统是 **WIRES-X**，通过 Yaesu 的节点设备运行。热点走的是另一条路：**YSF 反射器**，最初由 Jonathan Naylor G4KLX 于 2016 年作为 MMDVM 软件的一部分编写；以及 **FCS** 房间，即第二个反射器网络（服务器位于 `xreflector.net`）。Yaesu 自己的 FAQ 也说明，热点连接的是 YSF 或 FCS 反射器，它们不属于 WIRES-X 网络。

## 兼容性 { #compatibility }

**电台。** 任何 Yaesu System Fusion 电台：

| 电台系列 | 示例 | 说明 |
|---|---|---|
| 手持机 | FT5D、FT-70D；较早的 FT1D、FT3D | 在 YSF 反射器上 DN 和 VW 都可用；C4FM > DMR 只能用 DN |
| 车载台 | FTM-310D 系列、FTM-510D；较早的 FTM-400D、FTM-300D | 同上 |
| 中继台 | DR-1、DR-2X、DR-3X | 不与热点搭配使用 |

**网络。** YSF 反射器（Pi-Star 的 YSF 主机列表，可按编号、名称或国家查找）和 FCS 房间（`FCSsss-rr`）。C4FM 电台还可以通过 [C4FM > DMR 跨模式](cross-modes.md) 在 **DMR 通话组**上通话。

**本热点在 C4FM 下的功能**

| 功能 | 支持情况 |
|---|---|
| 与 YSF 反射器和 FCS 房间双向语音 | 是，DN 和 VW 原样通过 |
| 在屏幕上显示呼叫者的呼号和姓名 | 是（姓名按呼号从 RadioID 查询） |
| 在屏幕、网页或控制台上选择反射器或房间 | 是 |
| 来自电台的 **Wires-X** 命令（Wires-X 键、房间搜索、从电台更换房间） | **否**：请在热点上选择反射器 |
| DG-ID 路由（DGIdGateway：不同的 DG-ID 对应不同的反射器） | 否：一次只能连接一个反射器 |
| C4FM 电台在 DMR 通话组上通话 | 是，[C4FM > DMR](cross-modes.md)，仅限 DN |

!!! warning "尚未进行空中测试"
    网络侧已经测试（反射器列表、连接、从反射器到电台的呼叫），但从 C4FM 电台发起的呼叫还没有进行空中测试。FCS 连接已在真实房间上测试；音频仍待确认。如果你试用了，请到[帮助](../help.md)告诉我们结果。

## 在热点上使用 { #using-it-on-the-hotspot }

C4FM 的身份就是你的**呼号**。

**选择模式**

* 屏幕：按下旋钮 → *模式：... (Mode)* → *YSF*。
* 网页：*模式 → YSF 模式* → *将 YSF 设为当前模式*，或使用*当前模式*选择框。
* 控制台：`mode ysf`。

**连接 YSF 反射器**

* 屏幕：按下旋钮 → *YSF 反射器 (YSF reflectors)*：*收藏 (Favourites)*、*按国家 (By country)*、*全部反射器（按名称）(All reflectors (by name))*、*输入反射器编号 (Type a reflector number)*。*加入收藏 (Add to favourites)* 保存当前连接的反射器；*断开连接 (Unlink)* 将其断开。
* 网页：*YSF 模式 → 反射器*：按名称、描述或编号搜索，按国家筛选，然后点击*连接*。列表中没有的反射器可以按主机和端口手动输入。
* 控制台：`ysf link 21080`、`ysf link <name>`、`ysf link host:port`、`ysf unlink`、`ysf find <text>`。

**或者连接 FCS 房间**

* 屏幕：按下旋钮 → *YSF 反射器* → *FCS 房间 (FCS rooms)*：收藏的房间、输入房间编号（`00450` 即 FCS004-50），或先选服务器再选房间。
* 网页：*YSF 模式 → FCS 房间*。
* 控制台：`ysf fcs 00450`（也可用 `FCS004-50`）、`ysf fcs list 4`、`ysf fcs find <text>`。

连接房间会断开 YSF 反射器，反之亦然。每次启动时会重新连接已保存的那一个。详情见：[网络：YSF](../networks.md#ysf-system-fusion) 和 [FCS 房间](../networks.md#fcs-rooms)。

**设置**（*YSF 模式 → YSF 设置*）：呼号后缀（除非反射器要求，否则留空）、保持时间、TX 电平（0 = 使用全局值）、低频偏、*启动时连接已保存的反射器*。

## 设置电台 { #setting-up-the-radio }

使用热点默认值的**完整示例**：

| 设置 | 值 |
|---|---|
| 频率 | 434.000 MHz |
| 频差 | 无（单工） |
| 模式 | **DN**（VW 在 YSF 反射器上也可用；C4FM > DMR 必须用 DN） |
| DG-ID | TX 和 RX 均为 **00**（或关闭 DG-ID） |
| 功率 | 最低档 |
| 呼号 | 你的呼号，在电台中设置 |

### Yaesu FT5D、FT3D、FT-70D（手持机）

1. 将 VFO（或一个存储信道）调到 **434.000 MHz**，单工：确认电台在此频率上没有自动加入中继频差。
2. 按 **D/X** 键（部分型号为 MODE），直到显示 **DN**。
3. 将发射和接收的 **DG-ID** 都设为 00。菜单名称因型号而异；请查找 *DG-ID*。
4. 将功率设为最低档，并把频率存为一个存储信道。
5. 按下 PTT：热点屏幕会显示你的呼号和反射器。

### Yaesu FTM-310D、FTM-510D、FTM-300D、FTM-400D（车载台）

在你使用的频段上执行相同步骤：频率 434.000 MHz，无频差，用 **D/X** 切到 **DN**，DG-ID 00，低功率。

### 关于 Wires-X

电台的 **Wires-X** 键是与 Yaesu 的 WIRES-X 节点通信的。热点不会应答它，所以电台的房间列表和房间搜索在这里不起作用。请改在热点上更换反射器或房间：用旋钮、网页或控制台。

## 现成的写频文件 { #ready-codeplug }

Yaesu 电台直接在机身上设置；上面的表格就是电台所需的全部内容。参见[现成的写频文件](codeplugs.md#other-modes)。

## 深入了解 { #go-deeper }

* [Yaesu](https://www.yaesu.com/)：System Fusion 电台和说明书。
* [Yaesu FT-70DR 页面](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds)，其 FAQ 解释了 DG-ID 以及 WIRES-X 与 YSF / FCS 反射器的区别。
* G4KLX 的 [YSFClients](https://github.com/g4klx/YSFClients)：YSFGateway，此模式的参考实现。
* [xreflector.net](http://xreflector.net/)：FCS 服务器（普通 http）。
* [Pi-Star](https://www.pistar.uk/)：热点所用 YSF 和 FCS 列表的来源。
* 本站：[网络：YSF](../networks.md#ysf-system-fusion)、[跨模式](cross-modes.md)、[语音模式](../voice-modes.md)。
