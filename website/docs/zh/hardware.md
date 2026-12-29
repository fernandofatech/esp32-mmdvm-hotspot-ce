---
description: "自己动手制作 ESP32 MMDVM 热点：LilyGO T-Display-S3、MMDVM_HS 扩展板、天线、电池和外壳，或使用 CE Pocket 电路板。"
---

# 自己动手制作

!!! tip "应用户要求"
    本页应希望自己制作热点的用户要求而写。

热点由两块通过串口通信的板子组成：一块**带彩色屏幕的 ESP32-S3**，运行本固件（Wi-Fi、网络、屏幕、网页）；一块负责射频部分的 **MMDVM_HS 调制解调器**（与 Pi-Star 热点使用的相同）。您可以分别购买，用八根线连接起来，也可以购买两者都已内置的成品口袋热点。

## 工作原理

![热点的工作原理：电台、调制解调器、ESP32-S3、Wi-Fi 和 DMR 网络](../assets/diagrams/architecture.svg)

各部分的作用：

| 部分 | 作用 |
|---|---|
| **DMR 电台** | 您的手持机或车载台，写入热点的频率、色码、时隙和通话组（[设置](setup.md)）。 |
| **MMDVM_HS 调制解调器** | 以极低功率（几毫瓦，覆盖同一房间或屋内）在 UHF 上收发 DMR。它的 STM32 运行 CA6JAU 的开源 MMDVM_HS 固件，在射频信号和 DMR 帧之间相互转换。 |
| **ESP32-S3** | 运行本固件：通过串口与调制解调器通信，经 Wi-Fi 登录 DMR 网络，双向转发语音帧，绘制屏幕并提供网页。 |
| **屏幕和旋钮** | 显示谁在讲话、网络状态和菜单；只用旋钮就能操作一切，不需要手机（[屏幕](screens.md)）。 |
| **电池** | 可选。T-Display-S3 通过 USB 为它充电并测量电压（[电源](power.md)）。 |
| **DMR 网络** | 热点像任何 Homebrew 中继台一样登录（[网络](networks.md)）。 |

一次通话的过程：您按下电台的 PTT → 调制解调器接收射频信号，把 DMR 帧交给 ESP32 → ESP32 通过互联网发送到网络 → 网络转发给该通话组中的所有人。来自网络的通话沿同一路径反向传输，从调制解调器发射到您的电台。

## 方案 1：成品口袋热点

网上有售一款带 1.9" 彩色屏幕、旋钮和电池的口袋热点，通常描述为“ESP32 MMDVM hotspot 1.9 inch LCD”。内部设计与方案 2 相同：一个引脚与 LilyGO T-Display-S3 一致的 ESP32-S3 模块（标有“JumboSPOT ESP32 V1.0”）和一个 MMDVM_HS 单工调制解调器。本固件可在其上运行：请从[安装](install.md)页面安装。



!!! info "已售罄（2026 年 12 月）"
    该型号常见的 AliExpress 商品已售罄，您找到的链接可能已失效。许多设备已经在使用本固件，社区也已请卖家重新上架。在此期间，您可以自己制作（方案 2），或使用本项目的开源电路板（[CE Pocket](pocket.md)、[CE Lite](ce-lite.md)）。

    它曾由 [AliExpress 上的 Selected Tool Store](https://a.aliexpress.com/_Evji2mA) 销售。这是一款很好的设备：如果您想要一台，请联系店铺，请他们重新上架。固件免费，几分钟就能从浏览器安装。这是一个社区项目：我们追求的是对业余无线电的热爱，而不是利润。

## 方案 2：用零件制作

### 购物清单

| 数量 | 部件 | 选购要点 | 示例 |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | **普通 1.9" LCD** 版本（不是 AMOLED、Touch 或 Long）。ESP32-S3，16 MB 闪存和 8 MB PSRAM。如果您不会焊接，请订购**已焊好排针**的版本。 | [AliExpress 上的 LILYGO 店铺](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **MMDVM_HS 调制解调器，单工** | “MMDVM jumbospot simplex”，用于 Raspberry Pi 的“MMDVM_HS_Hat”，**UHF**（430–440 MHz）。一颗 ADF7021 芯片。单板或带天线的套件均可；不需要 Raspberry Pi、OLED 或外壳。暂不支持双工板（两颗芯片）。 | [单板](https://www.aliexpress.com/item/4000970674794.html)、[带天线的套件](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **UHF 天线** | 430–440 MHz 的小型 SMA 天线。通常随调制解调器附带。 | |
| 1 | **带按键的旋转编码器** | EC11，5 针（A、B、C 和两个开关针脚）。可选但推荐：没有它时，使用 T-Display-S3 的两个按钮。 | [EC11 单品](https://www.aliexpress.us/item/3256805559743740.html)、[EC11 模块](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **锂离子/锂聚合物电池** | 可选。3.7 V 单节，**JST 1.25 mm** 2 针插头（T-Display-S3 的接口）；500 至 1500 mAh 足够。插入前请对照开发板**检查极性**：便宜的电池常常是反的。 | [在 AliExpress 搜索](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **杜邦线** | 母对母杜邦线；如果焊接，用细导线即可。 | |

链接只是示例，并非推荐某个卖家：商品经常变动，购买前请核对描述和照片。T-Display-S3 的价格通常在 25 USD 左右，调制解调器为 10 至 15 USD。

### 接线

调制解调器有一个 40 针的 Raspberry Pi 排针，只用到其中六个针脚。1 脚是方形焊盘的那个（或标有“1”）；奇数脚在一排，偶数脚在另一排。

![T-Display-S3 与 MMDVM_HS 调制解调器和旋转编码器的接线](../assets/diagrams/wiring.svg)

| T-Display-S3 | 连接到 | 说明 |
|---|---|---|
| GPIO 43 | 调制解调器 8 脚 | ESP32 发送，调制解调器接收（115200 波特） |
| GPIO 44 | 调制解调器 10 脚 | 调制解调器发送，ESP32 接收 |
| GPIO 17 | 调制解调器 38 脚 | 调制解调器 BOOT0：仅用于从网页更新调制解调器固件 |
| GPIO 18 | 调制解调器 40 脚 | 调制解调器 RESET：热点每次启动时都会复位调制解调器 |
| 3V3 | 调制解调器 1 脚 | 为调制解调器供电（电流远低于 100 mA） |
| GND | 调制解调器 6 脚 | 公共地 |
| GPIO 2 | 编码器 A | 固件启用内部上拉，无需电阻 |
| GPIO 1 | 编码器 B | 如果旋钮方向相反，对调 A 和 B |
| GPIO 0 | 编码器开关 | 开关的另一脚接 GND。与 BOOT 按钮是同一引脚 |
| GND | 编码器 C | 公共端，三个针脚中间的那个 |

!!! note
    GPIO 0 也是 BOOT 按钮。如果上电时按着旋钮，ESP32 会进入下载模式而不是启动热点；松开旋钮并按 RESET 即可。

这些是固件的默认值，与成品热点的引脚相同。如果您的接线不同，请在网页的**设置 → 硬件设置**中修改。

### 组装

1. **先接线测试，再合上外壳。**用 USB-C 把 T-Display-S3 连接到电脑。
2. 从[网页安装器](web-installer.md)**安装固件**（选择 1.9" TFT / LilyGO 版本）。
3. **连接到 Wi-Fi**，设置您的呼号和 DMR ID（[设置](setup.md)）。
4. **检查调制解调器。**状态画面不能显示 **NO MODEM**（无调制解调器）；网页上，调制解调器固件显示为 `MMDVM_HS_Hat-v1.x.x`。如果显示 NO MODEM，先检查 8 脚和 10 脚（TX 和 RX 交叉连接：ESP32 的 TX 接调制解调器的 RX）。
5. **任何发射之前先拧上天线。**无天线发射可能损坏调制解调器。
6. **给电台写频**，使用热点**电台设置**（Radio setup）画面上显示的频率、色码和时隙，然后在 TG 91 或回声测试 (Parrot) 通话组上进行一次测试呼叫。
7. **合上外壳。**小型项目盒或 3D 打印外壳都可以；如果是金属盒，天线必须在盒外。

!!! warning "执照与频率"
    这是业余无线电设备：发射需要业余无线电执照，频率必须在您所在国家的业余频段内，并符合数字语音热点的频段规划。固件对持有执照的业余无线电爱好者免费，仅限非商业用途（见[致谢](credits.md)）。

## 方案 3：CE Pocket 电路板

本社区制作的开源电路板，把上述所有东西集成在一块 84 x 40 mm 的板上，由工厂装配：见 [CE Pocket：制作这块板](pocket.md)。它仍是原型。

## CE Lite 电路板（最便宜）

一块简单的 98 x 74 mm 电路板，只有通孔元件（一把普通烙铁就够了），装上三个现成模块：ESP32-S3-DevKitC-1 N16R8、同样的 MMDVM_HS 调制解调器，以及与 T-Display-S3 使用同款玻璃面板的 8 针 1.9" SPI 屏幕。每台热点约 US$ 24 至 45，主要花在调制解调器和 DevKit 上；没有电池（USB 供电）。在安装器中选择 **CE Lite**。文件、零件清单和装配说明：[hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite)。目前仍只是设计，还没有做出过实物。带图片、外壳和视频的完整页面：[CE Lite](ce-lite.md)。

## CE Max（4" 触摸屏）

一款完全不用订购电路板的桌面机型：YD-ESP32-S3 N16R8、带触摸的 4" SPI 屏幕（480 x 320）和 MMDVM_HS 调制解调器，用杜邦线连接，装在 3D 打印外壳中。约 US$ 40 至 60。在安装器中选择 **CE Max (4" touch)**。目前仍只是设计，还没有人做出过实物。完整页面：[CE Max](ce-max.md)。

## 其他开发板

固件也能在 ETH-Elite ESP32-S3 开发板上运行，它带有 OLED 和可选的以太网口（构建目标 `eth-elite`）。两种开发板的所有 GPIO 都列在
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md) 中。
用其他开发板做成了？请提交 issue 说明细节，以便加入支持（[参与贡献](contributing.md)）。
