---
description: "ESP32 MMDVM Hotspot CE 上的 NXDN：历史、Kenwood NEXEDGE 和 Icom IDAS 电台、NXDN 反射器、RAN 1、热点支持的功能，以及热点和电台的分步设置。"
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">快速设置</p>
<div class="ce-quick__item"><span>频率</span><strong>434.000 MHz</strong><small>单工，热点默认值</small></div>
<div class="ce-quick__item"><span>电台接入</span><strong>RAN 1</strong><small>NXDN 4800，6.25 kHz</small></div>
<div class="ce-quick__item"><span>你的身份</span><strong>NXDN ID</strong><small>从 RadioID 获取</small></div>
<div class="ce-quick__item"><span>通话去处</span><strong>TG 65000</strong><small>反射器编号 = 通话组</small></div>
</div>

## 这是什么 { #what-it-is }

NXDN 是面向专业双向无线电的窄带数字协议。它在 **6.25 kHz** 信道（4800 bit/s，即“NXDN 4800”）或 12.5 kHz 信道中使用 FDMA 和 4 电平 FSK，语音采用 **AMBE+2** 编解码器。Kenwood 以 **NEXEDGE** 之名销售，Icom 则称为 **IDAS**。**RAN** (Radio Access Number) 用于区分同一频率上的电台，类似 DMR 的色码。

**历史。** Icom 和 Kenwood 于 2003 年开始共同开发 NXDN，2005 年对外公布，2006 年推出首批产品。在业余无线电中它属于小众模式，使用的是专业电台。爱好者通过 **NXDN 反射器**通话，反射器像通话组一样编号，由 Jonathan Naylor G4KLX 作为 NXDNClients 的一部分编写，其网关根据电台呼叫的通话组选择反射器。

## 兼容性 { #compatibility }

**电台。** 能够在热点频率 (70 cm) 上写入**常规 NXDN 4800 (6.25 kHz)** 信道的 Kenwood NEXEDGE、Icom IDAS 以及其他 NXDN 电台。请确认该型号的频率范围，以及你能否得到它的写频软件。

**网络。** 来自 Pi-Star NXDN 主机列表的 NXDN 反射器。反射器编号**就是**通话组：TG 65000 即反射器 65000。

**本热点在 NXDN 下的功能**

| 功能 | 支持情况 |
|---|---|
| 与 NXDN 反射器双向 NXDN 4800 (6.25 kHz) 语音 | 是 |
| 从电台连接：呼叫列表中的另一个通话组即可连接它 | 是（*跟随电台的通话组*，默认开启） |
| 从电台断开连接 | 是，向 TG 9999 发起组呼 |
| RAN 检查 | 是：默认 RAN 1（0 到 63） |
| 在屏幕上显示呼叫者呼号 | 是，来自 RadioID 的 NXDN 数据库 |
| NXDN 9600 (12.5 kHz)、集群、数据呼叫 | 否 |

!!! warning "尚未进行空中测试"
    从网络到电台的呼叫已经测试；从 NXDN 电台发起的呼叫尚未进行空中测试。如果你试用了，请到[帮助](../help.md)告诉我们结果。

## 在热点上使用 { #using-it-on-the-hotspot }

**选择模式**

* 屏幕：按下旋钮 → *模式：... (Mode)* → *NXDN*。
* 网页：*模式 → NXDN 模式* → *将 NXDN 设为当前模式*。
* 控制台：`mode nxdn`。

**连接通话组**

* 屏幕：按下旋钮 → *NXDN 通话组 (NXDN talkgroups)*：*收藏 (Favourites)*、*全部通话组 (All talkgroups)*、*输入通话组编号 (Type a talkgroup number)*。*加入收藏 (Add to favourites)* 保存当前连接的通话组；*断开连接 (Unlink)* 将其断开。
* 网页：*NXDN 模式 → 通话组*。
* 控制台：`nxdn link 65000`、`nxdn unlink`、`nxdn find <text>`、`nxdn fav`。
* 电台：呼叫列表中的另一个通话组即可连接它；TG 9999 断开连接。

每次启动时会重新连接已保存的通话组。

**设置**（*NXDN 模式 → NXDN 设置*）：RAN（0 到 63）、保持时间、TX 电平（0 = 使用全局值）、启动时连接、跟随电台。控制台：`nxdn ran 1`、`nxdn follow off`。

## 设置电台 { #setting-up-the-radio }

使用热点默认值的**完整示例**：

| 字段 | 值 |
|---|---|
| 信道类型 | 常规，数字 NXDN |
| 带宽 / 速率 | 6.25 kHz，NXDN 4800（不是 9600） |
| RX 和 TX 频率 | 434.000 MHz（单工，无频差） |
| RAN | 1（RX 和 TX） |
| 呼叫 | 组呼到通话组 65000（或你想用的反射器） |
| 设备 ID (Unit ID) | 从 [RadioID](https://www.radioid.net/) 获取的 NXDN ID |
| 功率 | 最低档 |
| 可选 | 第二个组 9999，用于从电台断开连接 |

Kenwood 和 Icom 的写频软件对这些字段的叫法不同。名称各异；请查找 *conventional channel*、*NXDN*、*6.25 kHz* 或 *narrow*、*RAN*、*talk group* 和 *unit ID*。

在 65000 上按下 PTT 时，热点屏幕会显示你的呼号、*TG 65000* 和 RX。如果没有任何显示，请检查 RAN：不匹配时日志中会出现 *Ignored a frame with another RAN*。

## 现成的写频文件 { #ready-codeplug }

NXDN 电台没有通用的文件格式：请使用上面的表格。参见[现成的写频文件](codeplugs.md#other-modes)。

## 深入了解 { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/)：NXDN 背后的行业组织，可下载 NXDN 开放标准。
* G4KLX 的 [NXDNClients](https://github.com/g4klx/NXDNClients)：NXDNGateway，此模式的参考实现。
* [RadioID](https://www.radioid.net/)：NXDN ID。
* [DVSI](https://www.dvsinc.com/)：AMBE+2 编解码器。
* 本站：[网络：NXDN](../networks.md#nxdn)、[语音模式](../voice-modes.md)。
