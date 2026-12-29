---
description: "CE Lite：社区中成本最低的 DMR 热点。三个现成模块（ESP32-S3 DevKit、MMDVM_HS 调制解调器和 1.9\" SPI 屏幕）装在一块简单的 98 x 74 mm 通孔电路板上，配可立在桌面的 3D 打印外壳。约 US$ 24 至 45。"
image: assets/og/lite-en.jpg
---

# CE Lite：成本最低的热点

**CE Lite** 是本社区热点中成本最低的版本。它不像 [CE Pocket](pocket.md) 那样是一块由工厂全部焊好的板子，而是把**三个现成模块**装在一块只有通孔元件的简单电路板上，用普通烙铁就能焊接。它装在 3D 打印外壳中立在桌面上，屏幕和旋钮朝向您，天线朝上。

![装在外壳中的 CE Lite，立在桌面上，天线朝上](../assets/lite/hero.jpg)

!!! warning "仅为设计：还没有做出过实物"
    电路板通过了自动检查（DRC 和 ERC 均无错误），固件也能编译（`ce-lite`），但**目前还没有人做出过实物**，SPI 屏幕也没有在硬件上运行过。请小批量订购，做一台，然后在 [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) 中反馈。

## 视频

约两分钟，由 PU2TQF 解说：板上有什么、成本多少、如何制作。

<video controls preload="none" poster="../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/lite-en.mp4"></video>

## 成品是什么样

| 装在外壳中 | 侧面 |
|---|---|
| ![正面](../assets/lite/caixa-frente.jpg) | ![侧面，后仰 15 度](../assets/lite/caixa-lado.jpg) |
| ![背面：散热孔和走线槽](../assets/lite/caixa-tras.jpg) | ![打开的外壳：前壳、电路板和支架](../assets/lite/caixa-explodida.jpg) |

| 装配好的电路板 | 各个模块 |
|---|---|
| ![装有三个模块的电路板](../assets/lite/placa-hero.jpg) | ![从插座上取下的模块](../assets/lite/explodida.jpg) |
| ![俯视图](../assets/lite/frente.jpg) | ![电路板背面](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8**（或同为 2 x 22 引脚排列的兼容板）：热点本体，提供 Wi-Fi、网络和网页仪表板。USB 在底部。
- Raspberry Pi Zero 尺寸的 **MMDVM_HS 单工调制解调器**，与商品热点使用的相同，天线在顶部。
- **1.9" IPS 屏幕，170 x 320**，8 针 SPI 模块。与 T-Display-S3 使用同款玻璃面板，因此固件的所有画面看起来都一样。
- 可旋转、可按下的 EC11 **旋钮**、一个 **NEXT** 按钮和一个状态 **LED**。
- **USB** 供电：没有电池。
- **98 x 74 mm** 双层电路板，小于 10 x 10 cm（电路板厂最便宜的尺寸），**只有通孔元件**：不需要工厂装配。

## 成本

**每台热点约 US$ 24 至 45**，几乎都花在调制解调器和 DevKit 上，外壳另需约 US$ 5。模块来自价格每周都在变的店铺：购买前请核对。包含小元件 LCSC 编号的完整表格见
[电路板 README](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost)。

| 部件 | 数量 | 约价 (US$) |
|---|---|---|
| 98 x 74 mm 双层电路板（一批 5 块） | 1 | 0.40 + 运费 |
| ESP32-S3-DevKitC-1 N16R8 或兼容板 | 1 | 4.50 至 13 |
| MMDVM_HS 单工调制解调器，Pi Zero 尺寸 | 1 | 15 至 25 |
| 1.9" IPS ST7789 170x320 SPI 屏幕，8 针 | 1 | 3 至 5 |
| 排针/排母：2 个 1x22 排母、1 个 2x20 排针、1 个 1x8 排母 | | 0.60 |
| 带按键的 EC11 编码器（20 mm 轴）和旋钮帽 | 1 | 0.50 至 2.30 |
| 6 x 6 mm 轻触开关（高 5 mm）、3 mm LED、1k 电阻、100 µF、100 nF | | 0.15 |
| **外壳：**SMA 直角转接头，公对母 | 1 | 1 |
| **外壳：**L 形（90°）插头的 USB-C 线 | 1 | 2 |
| **外壳：**3 颗 M3 x 16 自攻螺丝和约 70 g PETG | | 1.60 |

## 连接

| 信号 | DevKit GPIO | 连接到 |
|---|---|---|
| ESP32 UART TX / RX | 17 / 18 | 调制解调器 8 / 10 脚 |
| 调制解调器 BOOT0 / RESET | 16 / 15 | 调制解调器 38 / 40 脚 |
| 屏幕 SCL / SDA | 12 / 11 | 屏幕 |
| 屏幕 CS / DC / RES / BLK | 10 / 9 / 14 / 13 | 屏幕 |
| 旋钮 A / B | 4 / 5 | EC11 |
| 旋钮按键 | 0 (BOOT) | EC11 |
| NEXT 按钮 | 6 | SW2 |
| 状态 LED | 7 | D1，经 R1 |

!!! tip "焊接前检查屏幕的引脚顺序"
    大多数 1.9" SPI 模块使用 `GND VCC SCL SDA RES DC CS BLK`，但有些卖家的引脚顺序不同。如果您的不一样，请用短跳线连接。

## 1. 订购电路板

把 [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip) 上传到 [JLCPCB](https://jlcpcb.com) 或 [PCBWay](https://www.pcbway.com)：**2 层，1.6 mm**，任意颜色，HASL（喷锡）表面处理，5 块。**不需要装配**：没有 SMD 元件。原理图和装配图在 [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab)。

## 2. 焊接

![电路板正面](../assets/lite/placa-top.png)

1. 先焊最矮的元件：R1、C2、NEXT 按钮。
2. DevKit 用的两个 1x22 排母、调制解调器用的 2x20 排针、屏幕用的 1x8 排母、C1（长脚接 `+`）和旋钮。
3. **LED**：如果要装外壳，请**保留长引脚**，让 LED 顶部高出电路板约 15 mm，这样才能从前壳的小孔中露出来。
4. 插上 DevKit（USB 朝底边）、调制解调器（SMA 朝上）和屏幕（正面朝上）。

## 3. 打印外壳

四个零件，**无需支撑**，位于
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa)：

| 文件 | 零件 | 打印方向 |
|---|---|---|
| `frente.stl` | 前壳：屏幕窗口、旋钮、NEXT、LED 和天线开口 | 正面朝下 |
| `fundo.stl` | 后壳：电路板支撑、螺丝孔、散热孔 | 背面朝下 |
| `pe.stl` | 支架：倾斜 15° 的托座、走线槽 | 底座朝下 |
| `botao.stl` | NEXT 按钮的按杆 | 头部朝下 |

PETG 或 ASA，层高 0.2 mm，3 层壁，填充 20%。合上后，外壳尺寸为 105 x 82.5 x 25 mm。

## 4. 组装

1. 把装好模块的电路板放在后壳的支撑上。
2. 从内侧把 NEXT 按杆放入前壳的孔中，然后把前壳盖在电路板上。三颗 **M3 x 16** 螺丝从背面拧入，穿过电路板，进入前壳的螺丝柱。前壳上的压块会把调制解调器压在排针上。
3. 把旋钮帽装到编码器轴上。
4. 通过上角的开口，把 **SMA 直角转接头**拧到调制解调器的 SMA 上，转到朝上，再拧上天线。没有天线时切勿发射。
5. 把带 **L 形插头**的 USB-C 线插入 DevKit 上标有 **USB** 的接口（在底部），把外壳放到支架上，让线从走线槽向后穿出。

## 5. 安装固件

1. 在 Chrome 或 Edge 中打开[网页安装器](web-installer.md)，选择 **Community Edition**（社区版）和 **CE Lite (DevKit + SPI TFT)** 开发板，点击 **Connect and install**（连接并安装）。
2. 热点会启动自己的 Wi-Fi 网络。加入该网络并完成[首次设置](setup.md)。
3. 如果您的调制解调器没有固件或版本较旧，请在网页的**系统 > 固件 > MMDVM Modem 固件**中刷写调制解调器固件。
4. 如果画面上下颠倒，在[串口控制台](console.md)中输入 `set flip 1`。

## 测试清单

请在 issue 中反馈，并附上照片：

- [ ] 上电前，**3V3** 和 **GND** 之间没有短路。
- [ ] 网页安装器能刷写，屏幕显示画面（SPI 屏幕是新部分）。
- [ ] 旋钮：旋转切换页面，按下打开菜单。NEXT 和 LED 正常。
- [ ] 能检测到调制解调器，电台能与热点通信。
- [ ] 装入外壳后：窗口能露出整个屏幕，旋钮和 NEXT 不摩擦，能看到 LED。
- [ ] 直角转接头上的天线牢固，USB 线能放进支架的走线槽。

## 许可证

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt)。由业余无线电社区制作，纪念 Gustavo（PU4BLA）。文件、生成这些文件的脚本和完整说明在
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite)。
