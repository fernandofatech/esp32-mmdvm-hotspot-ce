---
description: "ESP32 MMDVM Hotspot CE 的跨模式：处于 DN 的 Yaesu C4FM 电台在 DMR 通话组上通话 (C4FM > DMR)，工作原理、做不到的事，以及分步说明。"
---

# 跨模式

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-en.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">快速设置</p>
<div class="ce-quick__item"><span>频率</span><strong>434.000 MHz</strong><small>单工，热点默认值</small></div>
<div class="ce-quick__item"><span>电台接入</span><strong>DN · DG-ID 00</strong><small>仅限 DN 模式，不能用 VW</small></div>
<div class="ce-quick__item"><span>你的身份</span><strong>DMR ID</strong><small>热点的 ID，来自 DMR 模式</small></div>
<div class="ce-quick__item"><span>通话去处</span><strong>DMR TG</strong><small>一个 DMR 通话组，例如 TG 91</small></div>
</div>

跨模式让一种模式的电台在另一种模式的网络上通话。本热点有一个：**C4FM > DMR**，即 Yaesu System Fusion 电台在 DMR 通话组上通话。包含故障排除和计数器的完整指南见 [C4FM 电台上 DMR 通话组](../crossmode.md)；本页是概览。

## 这是什么 { #what-it-is }

在 Pi-Star 上，同样的工作由 YSF2DMR 完成，这是 Jonathan Naylor G4KLX 和 Andy Uribe CA6JAU 编写的程序（属于 MMDVM_CM 合集）。它之所以可行，是因为 **DN** 模式（V/D mode 2）的 C4FM 与 DMR 使用相同的语音编解码器 AMBE+2，只是纠错和帧结构不同。热点把语音比特从一种格式搬到另一种格式：音频从不解码，因此没有音质损失，也不需要声码器芯片。本固件中的代码是全新编写的；MMDVM_CM 用于核对比特布局和制作测试向量。

编解码器不同的模式无法这样连接。C4FM **VW**（全速率，IMBE）要转成 DMR 需要声码器芯片，所以热点不转换它；D-STAR (AMBE)、P25 (IMBE) 和 M17 (Codec 2) 也同样不与 DMR 互联。

| 跨模式 | 在本热点上 | 说明 |
|---|---|---|
| C4FM (DN) > DMR 通话组 | **是** | 一次一个通话组，TS2，组呼，使用热点的 DMR 登录 |
| C4FM (VW) > DMR | 否 | 编解码器不同：屏幕会提示你把电台设为 DN |
| DMR 电台 > YSF 反射器 (DMR2YSF) | 否 | 本固件中没有 |
| DMR > NXDN、YSF > NXDN、DMR > P25 等 | 否 | 本固件中没有 |
| D-STAR 或 DMR 上 XLX 反射器 | 不算跨模式 | 每台电台使用自己的模式。有些 XLX 反射器会在自己那一侧把 D-STAR、DMR 和 YSF 用户连在一起；那是反射器的工作，不是热点的 |

## 兼容性 { #compatibility }

* **电台：** 任何能以 **DN** 发射的 Yaesu System Fusion 电台。电台列表见 [C4FM 页面](c4fm.md#compatibility)。
* **网络：** 热点已经登录的 DMR 网络：BrandMeister、TGIF、FreeDMR、ADN、SystemX、DMR+（见[网络](../networks.md)）。不支持 *ESP-NOW 中继 (ESP-NOW relay)*（没有自己登录的第二台热点）。
* **哪些内容会到达电台：** 所选通话组上的呼叫。其他通话组上的呼叫和私人呼叫不会传给电台。电台显示 DMR 电台的呼号（来自 RadioID 查询），在尚未查到名称时显示其 DMR ID。
* **身份：** 你的呼叫以热点的 DMR ID 发出（即 *DMR 模式*中的那个）。

!!! warning "空中测试只完成一半"
    DMR 到 C4FM 已进行空中测试（BrandMeister TG 91 到 C4FM 电台）。由真实 Yaesu 电台发起的 C4FM 到 DMR 尚未进行空中测试。如果你试用了，请到[帮助](../help.md)告诉我们。

## 在热点上使用 { #using-it-on-the-hotspot }

先让 DMR 正常工作：跨模式使用 *DMR 模式*中的 DMR ID、网络、密码和色码。继续之前，屏幕在 DMR 下必须显示*已连接 (CONNECTED)*。

**在屏幕上**

1. 按下旋钮 → *模式：... (Mode)* → *C4FM > DMR*。
2. 按下旋钮 → *C4FM > DMR 通话组 (C4FM > DMR talkgroup)*：选择一个你收藏的 DMR 通话组，或选*输入通话组编号 (Type a talkgroup number)*。随后页面显示*通话组 91 - 电台设为 DN (Talkgroup 91 - radio in DN)*（编号为你所选的），热点会立即连接该通话组。

**在网页上**

1. *模式 → C4FM 转 DMR* → *将 C4FM 转 DMR 设为当前模式*。
2. *DMR 通话组*：输入编号并点击*使用此通话组*，或点击收藏项旁边的*使用*。
3. *跨模式状态*卡片显示通话组、DMR 网络和计数器。

**在串口控制台上**

```text
xmode tg 91        talkgroup 91 (saved, linked at once when the mode is active)
mode ysf2dmr       switch to C4FM > DMR (or: xmode on)
xmode              talkgroup, DMR network state and counters
mode dmr           back to DMR, the DMR login stays up
```

TX 电平、保持时间和低频偏取自 *YSF 模式 → YSF 设置*，因为在此模式下调制解调器运行的是 C4FM。

## 设置电台 { #setting-up-the-radio }

适用于任何 Yaesu C4FM 电台，以下是使用热点默认值的完整示例：

| 设置 | 值 |
|---|---|
| 频率 | 434.000 MHz，单工（无频差） |
| 模式 | **DN**（按 D/X 或 MODE 键直到显示 DN；不是 VW，也不是 FM） |
| DG-ID | TX 和 RX 均为 00（或关闭 DG-ID） |
| 功率 | 最低档 |
| Wires-X | 不使用 |

然后按下 PTT：屏幕显示你的呼号、*TG 91* 和 RX。松开 PTT 时，DMR 呼叫同时结束。FT5D、FT3D 和 FTM-300D 的详细电台步骤见 [C4FM 页面](c4fm.md#setting-up-the-radio)。

## 深入了解 { #go-deeper }

* [C4FM 电台上 DMR 通话组](../crossmode.md)：完整指南、故障排除和计数器。
* CA6JAU 和 G4KLX 的 [MMDVM_CM（YSF2DMR 及其他跨模式程序）](https://github.com/juribeparada/MMDVM_CM)。
* 本站的[语音模式](../voice-modes.md)和[网络](../networks.md)。
