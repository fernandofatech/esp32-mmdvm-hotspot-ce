---
title: 用于 Raspberry Pi 的 QRV Hotspot
description: "QRV Hotspot：CE 的姊妹项目，适合已有 Raspberry Pi 和 MMDVM 扩展板的用户。DMR、D-Star、YSF、P25、NXDN、M17、电台风格的网页面板，以及 C4FM 到 DMR 的跨模式。"
---

# 用于 Raspberry Pi 的 QRV Hotspot

**已经有 Pi-Star 或 WPSD 热点了？**QRV 是 CE 的姊妹项目，用于带 MMDVM 扩展板的 Raspberry Pi。同一个社区、同样的理念、同样的多种语言，运行在您已有的硬件上。它与 Pi-Star / WPSD 并存安装，一条命令即可切换回去。

![QRV 电台面板](../assets/qrv/panel.jpg){ loading=lazy }

[:material-download: 安装 QRV](https://fernandofatech.github.io/qrv-hotspot/install/){ .md-button .md-button--primary }
[:material-book-open-variant: 完整文档](https://fernandofatech.github.io/qrv-hotspot/){ .md-button }
[:material-github: 源代码](https://github.com/fernandofatech/qrv-hotspot){ .md-button }

## 选 CE 还是 QRV？

| | ESP32 Hotspot CE | QRV Hotspot |
|---|---|---|
| 主机 | ESP32-S3（几美元） | Raspberry Pi（Zero 2 W 或更好） |
| 调制解调器 | MMDVM_HS 单工 | MMDVM_HS 扩展板（单工或双工）、USB 接口的 MMDVM |
| 屏幕 | 热点上带旋钮的彩色 TFT | 手机/电脑上的网页面板，可选 OLED |
| 安装 | 从浏览器安装，1 分钟 | 通过 SSH 执行一条命令 |
| 模式 | DMR、YSF、FCS、D-Star、P25、NXDN、M17 | DMR、D-Star、YSF/FCS、P25、NXDN、M17、POCSAG、APRS |
| 最适合 | 新的口袋热点 | 让 Pi-Star / WPSD 热点重获新生 |

## 工作原理

QRV 保留每个 MMDVM 热点都在运行的射频程序（MMDVM-Host 和 G4KLX 的各个网关），使用官方原版、不作修改，并用一个小程序 `ce-pid` 和一个网页面板取代其周边的一切。

```text
Your radio ⇄ MMDVM hat ⇄ MMDVM-Host ⇄ gateways ⇄ BrandMeister / reflectors
                          │            │
                          └── MQTT ────┴──► ce-pid ──► web panel, OLED
```

- **屏幕上的电台。**LCD、按键、RX/TX/Wi-Fi/CPU 表头、实时地图、带写频文件 (codeplug) 的 VFO 和 MEM、命令行（`91`、`ysf brazil`、`dcs001 c`、`m17 m17-m17 c`）和键盘快捷键。手机、平板或电脑上都是同一个画面。
- **调制解调器的所有模式**，每个都有开关，网络也已预先填好。
- **M17**，可从浏览器更新调制解调器固件（MMDVM_HS 1.6），并会先备份。
- **C4FM ⇄ DMR 跨模式**，不需要声码器，与 CE 一样。
- 每次网络通话后用 DMR 语音**播报呼号**。
- 在面板中管理 **BrandMeister 通话组**：定时、一次一个通话组、空闲时断开。
- **Telegram**、浏览器提醒和 Prometheus 指标。

## 三步安装

1. 通过 SSH 登录 Pi（Pi-Star、WPSD 或 32 位 Raspberry Pi OS）。
2. 运行：

    ```bash
    curl -fsSL https://github.com/fernandofatech/qrv-hotspot/releases/latest/download/install-qrv.sh | sudo bash
    sudo qrv on
    ```

3. 打开 `http://<ip-of-the-pi>/`，设置密码并检查设置（QRV 会从 Pi-Star / WPSD 导入呼号、ID、频率和网络）。

`sudo qrv off` 会把旧系统原样恢复。

<div class="grid" markdown>

![手机上的 QRV](../assets/qrv/phone.jpg){ loading=lazy width=300 }

<div markdown>

## 开放，人人可用

QRV 是自由软件（GPL-2.0-or-later）。它自己的代码根据公开规范编写，没有使用 Pi-Star 或 WPSD 的任何代码。射频程序来自 G4KLX，调制解调器固件来自 CA6JAU，每个版本都列出了它们的确切提交。

欢迎在 [GitHub](https://github.com/fernandofatech/qrv-hotspot) 上提交 issue、翻译和 pull request。

</div>
</div>
