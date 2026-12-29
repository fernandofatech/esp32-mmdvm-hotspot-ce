---
description: "CE Pocket：一块 84 x 40 mm 电路板上的完整 DMR 热点。ESP32-S3、MMDVM_HS 调制解调器（ADF7021 + STM32）、1.9\" 彩色屏幕、旋钮、LED、扬声器、micro-SD、电池和 USB-C。附 Gerber、BOM 和 3D 打印外壳。"
image: assets/og/pocket-en.jpg
---

# CE Pocket：制作这块板

**CE Pocket** 是本社区设计的开源热点电路板：ESP32-S3、MMDVM_HS 调制解调器、1.9" 彩色屏幕、旋钮、LED、扬声器、micro-SD、电池和 USB-C，全部集成在**一块 84 x 40 mm 的电路板**上。所有元件都由工厂焊接。您只需插上屏幕、合上 3D 打印外壳，再从本站安装固件。

![立在桌面上的 CE Pocket，装在 3D 打印外壳中](../assets/pocket/hero.jpg)

!!! warning "原型：还没有人做出过实物"
    设计通过了所有自动检查（DRC：0 个错误，0 个未连接焊盘），但**目前还没有人做出过实物**。第一批板子就是测试。请下最小批量（5 块），先做一块，按照[测试清单](#7-test-checklist)逐项检查，并在 [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) 中反馈结果。为团体大批量订购，请等到原型验证可用**之后**。

**下载整份指南的 PDF：**
[English](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-build-guide-en.pdf) ·
[Português](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-guia-de-montagem-pt.pdf)

## 视频：由来与设计

约五分钟，由 PU2TQF 解说：为什么要做这块板、内部如何工作，以及每个元件为什么放在现在的位置。

<video controls preload="none" poster="/assets/video/pocket-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="/assets/video/pocket-en.mp4"></video>

## 成品是什么样

| 正面 | 背面 |
|---|---|
| ![正面](../assets/pocket/frente.jpg) | ![背面，散热孔在下方](../assets/pocket/verso.jpg) |
| ![旋钮和两个圆形按钮](../assets/pocket/knob.jpg) | ![顶边的天线和 USB-C](../assets/pocket/portas.jpg) |
| ![侧面](../assets/pocket/lateral.jpg) | ![背面的 Qwiic 扩展接口](../assets/pocket/expansao.jpg) |

另外还有**野外主题**，灵感来自手持式野外电台：两侧带防滑纹握把、四角有护角、背面有铭牌和扬声器格栅。可以单色打印，也可以多色打印（橄榄绿、黑色和沙色），见[野外主题](#field-theme)：

| 野外主题 | 野外主题，背面 |
|---|---|
| ![野外主题](../assets/pocket/campo-hero.jpg) | ![野外主题，背面](../assets/pocket/campo-verso.jpg) |

用透明 PETG 打印则能看到里面的电路板，就像商品热点的亚克力外壳：

| 透明 PETG | 透明 PETG，背面 |
|---|---|
| ![透明外壳](../assets/pocket/clara-hero.jpg) | ![透明外壳，背面](../assets/pocket/clara-verso.jpg) |

- **ESP32-S3-WROOM-1 N16R8**（16 MB 闪存，8 MB PSRAM）：运行本固件。
- **MMDVM_HS 调制解调器**：ADF7021 + STM32F103 + 14.7456 MHz TCXO。射频部分直接采用久经验证的 MMDVM_HS_Hat r2.0 布线，没有重新绘制。UHF，单工。
- **1.9" 170 x 320 彩色屏幕**，与 LilyGO T-Display-S3 使用同一款面板。
- 可旋转、可按下的**旋钮**，以及 **SCREEN** 和 **RESET** 按钮。
- **顶边的 10 个 LED**，向上发光，不会照到屏幕：**TX** 和 **RX**（来自调制解调器）、**NET**（已连接到网络，BrandMeister 或其他网络）、**WIFI**、**AUX**、4 点 **LEVEL** 指示条（信号、BER 或电池），以及 USB-C 旁边的 **CHG**（充电中）。
- 格栅后面的**扬声器**，配 2.5 W 功放：提示音、语音提示，以后还可以像收音机一样收听网络（见[声音](#sound)）。
- **USB-C** 位于顶边，与天线分居两端：立在桌面上就能充电，也用于刷写固件和串口控制台。
- 内置**锂聚合物电池**（603450，约 1000 mAh），以 300 mA 充电，带**电源开关**。
- 外壳内的 **micro-SD**，用于日志、列表和用户数据库。
- 背面的 **Qwiic/STEMMA QT 扩展接口**（I2C），外加 GPIO 焊盘，方便社区扩展这块板。见[扩展](#expansion-qwiic-and-gpio)。
- 引脚分配与 T-Display-S3 相同，因此**社区版固件无需修改即可运行**。

![爆炸图：上盖、旋钮帽、电路板、电池、底壳](../assets/pocket/explodida.jpg)

## 各部分的位置

![电路板正面](../assets/pocket/mapa-frente.svg)

![电路板背面](../assets/pocket/mapa-verso.svg)


## 看看内部

真正干活的部分都在电路板背面。每个模块都有编号：

![电路板背面的架构](../assets/pocket/arquitetura-verso-en.jpg)

![电路板正面的架构](../assets/pocket/arquitetura-frente-en.jpg)

| | |
|---|---|
| ![UHF 射频与调制解调器：ADF7021、STM32、TCXO](../assets/pocket/zoom-radio.jpg) | ![ESP32-S3 模组](../assets/pocket/zoom-esp32.jpg) |
| ![USB-C、充电器、3.3 V 和 micro-SD](../assets/pocket/zoom-energia.jpg) | ![正面：旋钮、LED、按钮](../assets/pocket/zoom-frente.jpg) |
| ![整块电路板，正面](../assets/pocket/placa-frente.jpg) | ![整块电路板，背面](../assets/pocket/placa-verso.jpg) |

## 扩展：Qwiic 和 GPIO {#expansion-qwiic-and-gpio}

这块板生来就是为了扩展。背面旋钮下方有一个 **Qwiic / STEMMA QT** 连接器（JST SH 1 mm，4 针，3.3 V I2C），这是 SparkFun 和 Adafruit 的标准，外壳上为它开了窗口。**Grove** 和 **M5Stack**（Port A）模块可以用 Qwiic 转 Grove 线连接。旁边还有两个焊盘，留给想更进一步的人。

| 位置 | 信号 | ESP32-S3 GPIO |
|---|---|---|
| Qwiic，1 脚 | GND | |
| Qwiic，2 脚 | 3.3 V（最大约 200 mA） | |
| Qwiic，3 脚 | SDA（板上有 4.7k 上拉） | GPIO 16 |
| Qwiic，4 脚 | SCL（板上有 4.7k 上拉） | GPIO 21 |
| 焊盘 **G3** | 空闲输入/输出（也可用作 ADC） | GPIO 3 |
| 焊盘 **VSYS** | 电池或 USB，3.5 至 5 V，位于开关之前 | |

![外壳背面的 Qwiic 扩展接口](../assets/pocket/expansao.jpg)

板上的 LED 扩展芯片也挂在同一条 I2C 总线上，地址为 **0x24**：请避免使用同一地址的模块。固件目前还没有使用这个接口，它是留给社区的。可以接什么？这里有一些**点子**：

- **温湿度传感器**（SHT31、BME280）：在屏幕上显示天气，热点在车里过热时发出警告。
- **GPS**（Qwiic u-blox 模块）：没有互联网也有准确时间，还能通过 DMR/APRS 发送位置。
- **RTC 时钟**（DS3231）：热点关机时继续走时。
- **第二块 OLED 屏幕**（SSD1306 Qwiic）：在额外的小屏幕上显示最近通话，或做成信号面板。
- **电流计**（INA219）：测量电池的真实耗电，得到准确的剩余时间。
- **加速度计**（LIS3DH、MPU6050）：根据设备的摆放方向自动旋转屏幕。
- **端口扩展芯片**（PCF8574、MCP23017）：增加按钮、LED 或继电器。
- **I2C 键盘**（M5Stack CardKB）：不用手机也能输入呼号和通话组。
- **G3 接蜂鸣器或 LED**：有人呼叫时响一声，或点亮醒目的“正在发射”灯。
- **G3 接额外按钮**：一键直达您最喜欢的通话组。

做出成果了？欢迎提交 [pull request](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls)，或在 [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) 中告诉我们：我们希望把它做成所有人都能用的固件选项。

## LED 指示灯

| LED | 颜色 | 含义 |
|---|---|---|
| TX | 红 | 热点正在向您的电台发射 |
| RX | 绿 | 热点正在接收您的电台 |
| NET | 绿 | 已连接到网络服务器（BrandMeister、TGIF、XLX...） |
| WIFI | 蓝 | 已连接到 Wi-Fi |
| AUX | 黄 | 供固件自由使用（私呼、模式、提醒） |
| LEVEL 1 至 4 | 绿、绿、黄、红 | 电平条：电台信号、BER 或电池 |
| CHG | 红 | 电池充电中 |

TX、RX 和 CHG 自行工作（直接连到调制解调器和充电器）。NET、WIFI、AUX 和 LEVEL 通过 I2C 扩展芯片（TCA9534，地址 0x24）驱动，需要固件支持，计划在下一个版本中加入。所有 LED 都透过外壳顶边的小窗向上发光，在房间另一头也能看到，又不会在屏幕前闪烁。

## 声音 {#sound}

背面格栅后方留有位置，可安装 **20 x 15 mm 矩形扬声器**（最高 4 mm，8 Ω），由 **PAM8302A** 2.5 W 功放驱动。ESP32 通过 GPIO 15 输出音频，扩展芯片只在有声音时才打开功放，以节省电池。

- **固件马上就能实现的功能：**有人呼叫时响一声、网络断开时告警，以及播放预先录制的语音提示（“已连接”、“通话组 724”）。
- **像收音机一样收听网络**，例如不开手持机就能听到您所在团体的通话组：这需要 ESP32 解码数字语音。**M17** 使用开放的 Codec2，是最简单的途径。**DMR、YSF、D-Star 和 NXDN** 使用专有的 AMBE 声码器：用软件解码会涉及许可和专利问题，每个人需要根据自己所在国家的情况自行判断。硬件已经就绪，等待愿意尝试的人。

各部件如何组合，以及旋转一周的全貌：

<video src="/assets/pocket/montagem.mp4" controls muted loop playsinline width="100%"></video>

<video src="/assets/pocket/giro.mp4" controls muted loop playsinline width="100%"></video>

## 需要准备什么 {#what-you-need}

### 向工厂订购（一次下单） {#from-the-factory-one-order}

裸板加上双面所有已焊接的元件。文件都在代码仓库中：

| 文件 | 用途 |
|---|---|
| [`ce-pocket-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-gerbers.zip) | 电路板本身（先上传这个） |
| [`bom-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-jlcpcb.csv) + [`posicao-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-jlcpcb.csv) | 用于 **JLCPCB** 的元件清单和坐标 |
| [`bom-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-pcbway.csv) + [`posicao-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-pcbway.csv) | 用于 **PCBWay** 的元件清单（含制造商料号）和坐标 |
| [`ce-pocket-montagem-frente.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-frente.pdf)、[`-verso.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-verso.pdf) | 装配图，用于核对元件方向 |

也可以一次全部下载：
[`ce-pocket-v0.2-kit.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-v0.2-kit.zip)（生产文件、外壳 STL 文件和本指南的 PDF）。

### 另行购买的部件

| 数量 | 部件 | 选购要点 |
|---|---|---|
| 1 | **1.9" TFT 屏幕** | 170 x 320，ST7789，**8 位并口**，**30 针 0.5 mm 排线**：即 T-Display-S3 的面板。PCBWay 可以代为采购（在其 BOM 的最后一行）。搜索：“1.9 inch TFT ST7789 170x320 30 pin”。 |
| 1 | **锂聚合物电池** | 3.7 V，**603450**（50 x 34 x 6 mm）或更小，**带保护电路**，插头为 **Molex PicoBlade 1.25 mm，2 针**（T-Display-S3 的电池插头）。搜索：“603450 lipo 1.25mm”。 |
| 1 | **UHF 天线** | SMA **公头**，430-440 MHz，**直式，4 至 5 cm，无折叠关节**（口袋热点和手持机用的“短棒”天线）。热点立在桌面上时，天线笔直向上。 |
| 1 | **micro-SD 卡** | 可选。最大 32 GB，格式化为 FAT32。它一直留在外壳内。 |
| 1 | **扬声器** | 可选。矩形 20 x 15 mm，最高 4 mm，8 Ω，0.5 至 1 W，带引线。 |
| 1 | **Qwiic 线** | 可选，仅用于扩展接口。Qwiic 转 Qwiic，或用于 Grove/M5Stack 模块的 Qwiic 转 Grove。 |
| 2 | **M2 x 12 自攻螺丝** | 用于合上外壳。 |
| 1 | **3.5 mm 泡棉垫** | 垫在电池下方。双面泡棉胶带也可以。 |
| 1 | **薄双面胶** | 把屏幕固定在电路板上。 |
| 4 | **5 mm 硅胶脚垫** | 可选。 |
| 约 30 g | **PETG 或 ASA 耗材** | 用于外壳。不要用 PLA：在高温的车内会变软。 |

工具：万用表（检查电池极性）、小号十字螺丝刀、3D 打印机（或有打印机的朋友，或打印服务）、装有 Chrome 或 Edge 的电脑，以及一根 **USB-C 数据线**。

## 一步步买齐所有东西

一次性买齐下面的东西会便宜很多。链接都是搜索结果，您可以自行挑选评价好、能寄到您所在国家的卖家。付款前请对照[需要准备什么](#what-you-need)核对细节。

1. **已装配的电路板**（一次下单，含运输约 2 至 4 周）：
   [JLCPCB 报价](https://cart.jlcpcb.com/quote)或
   [PCBWay 装配服务](https://www.pcbway.com/pcb-assembly.html)。详细步骤见
   [1. 订购电路板](#1-order-the-board)。
2. **屏幕**，如果工厂不随板寄送：
   [1.9" TFT ST7789 170x320，30 针](https://www.aliexpress.com/w/wholesale-1.9-inch-tft-st7789-170x320-30pin.html)。
   必须是带 30 针排线的 8 位并口版本，不是 8 针的 SPI 版本。
3. **电池**：[带 1.25 mm 插头的 603450 锂聚合物电池](https://www.aliexpress.com/w/wholesale-603450-lipo-battery-1.25mm.html)。
   需带保护电路。更小的型号（502540、503035）也能装下。
4. **天线**：[直式 SMA 公头 UHF 短天线](https://www.aliexpress.com/w/wholesale-sma-male-433mhz-stubby-antenna.html)。
   SMA **公头**（中间有针），433 MHz，4 至 5 cm，无折叠关节。
5. **螺丝和脚垫**：[M2 x 12 自攻螺丝](https://www.aliexpress.com/w/wholesale-m2x12-self-tapping-screw.html)、
   [5 mm 硅胶脚垫](https://www.aliexpress.com/w/wholesale-silicone-bumper-feet-5mm.html)。
6. **胶带**：电池用 [3 mm 双面泡棉胶带](https://www.aliexpress.com/w/wholesale-double-sided-foam-tape-3mm.html)，
   屏幕用[薄双面胶](https://www.aliexpress.com/w/wholesale-double-sided-tape-thin-strong.html)。
7. **micro-SD**（可选）：任意 32 GB 以内的 [micro-SD 卡](https://www.aliexpress.com/w/wholesale-micro-sd-card-32gb.html)。
8. **外壳**：用 [PETG](https://www.aliexpress.com/w/wholesale-petg-filament-1.75mm.html) 自己打印（深灰或透明；野外主题用橄榄绿、黑色和沙色），
   或把 STL 文件交给打印服务，例如
   [JLC3DP](https://jlcpcb.com/3d-printing) 的尼龙（MJF），可与电路板放在同一个购物车。
9. **扬声器**（可选）：[2015 8 欧扬声器](https://www.aliexpress.com/w/wholesale-speaker-2015-8ohm.html)
   （20 x 15 mm，最高 4 mm，带引线）。
10. **扩展**（可选）：一根 [Qwiic 线](https://www.aliexpress.com/w/wholesale-qwiic-cable.html)或
   [Qwiic 转 Grove 线](https://www.aliexpress.com/w/wholesale-qwiic-to-grove-cable.html)，以及您想用的模块。
11. **您可能没有的工具**：[USB-C 数据线](https://www.aliexpress.com/w/wholesale-usb-c-data-cable.html)、检查电池极性用的便宜
   [万用表](https://www.aliexpress.com/w/wholesale-digital-multimeter.html)，以及仅当调制解调器无法从网页刷写时才需要的
   [ST-Link V2](https://www.aliexpress.com/w/wholesale-st-link-v2.html)。

## 1. 订购电路板 {#1-order-the-board}

在线下单，上传上面的文件，最后付款。两家工厂都需要注册账号。

### JLCPCB

1. 在 [jlcpcb.com](https://jlcpcb.com) 点击 **Order now**，上传 `ce-pocket-gerbers.zip`。
2. 电路板选项：
    - **层数：4**，厚度 **1.6 mm**。
    - 表面处理：**ENIG**（沉金；QFN 封装的射频芯片和 0.5 mm 屏幕连接器在沉金板上好焊得多）。
    - 数量：第一批原型选 **5**。
    - 其他选项保持默认。
3. 打开 **PCB Assembly**：
    - 类型：**Standard**。
    - 装配面：**Both sides**（旋钮、按钮和 LED 在正面，其余都在背面）。接受旋钮所需的通孔焊接工序。
    - 装配数量：首次测试 2 块就够了。
4. 上传 `bom-jlcpcb.csv` 和 `posicao-jlcpcb.csv`。
5. 在元件页面逐行检查。LCSC 编号对应的都是常见元件，但库存会变化。**没有 LCSC 编号的行需要手动匹配**：调制解调器的射频小电容和电感、屏幕连接器、电池连接器和 micro-SD 卡座。请使用该行的数值和封装，以及 `bom-pcbway.csv` 中的制造商料号。
6. 在贴片预览中，对照[装配图](#from-the-factory-one-order)检查 **U1**（ADF7021）、**U2**（STM32）、**U10**（ESP32）、**J11**、**J12** 和三个 LED 的旋转方向。背面元件的旋转角度和 LED 极性是最常见的错误。

### PCBWay

1. 在 [pcbway.com](https://www.pcbway.com) 依次选择 **PCB Instant Quote** → **PCB Assembly**，上传 `ce-pocket-gerbers.zip`：4 层，1.6 mm，ENIG。
2. 提交 `bom-pcbway.csv` 和 `posicao-pcbway.csv`。这份 BOM 每一行都有制造商料号。
3. 在备注中填写：*“Assemble both sides. LCD1 (last BOM line) is not soldered: please source it and ship it loose with the boards.”*（双面装配。LCD1（BOM 最后一行）不焊接：请代为采购，并与电路板一起散装寄出。）
4. PCBWay 会审核文件，在您付款前发来报价。

## 2. 打印外壳

四个零件（按钮打印两个），**无需支撑**，文件在
[`hardware/ce-pocket/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa)：

![打印平台上的零件](../assets/pocket/mesa.jpg)

| 文件 | 零件 | 摆放方式 |
|---|---|---|
| `tampa.stl` | 上盖：屏幕窗口、按钮孔、顶边 LED 窗口、LED 名称 | 正面朝下 |
| `fundo.stl` | 底壳：电池和扬声器托架、螺丝柱、散热格栅和 Qwiic 窗口 | 底面贴平台 |
| `capa-knob.stl` | 旋钮帽 | 倒置 |
| `botao.stl` | SCREEN/RESET 按钮，**打印 2 个** | 凸缘贴平台，顶部朝上 |

- **PETG 或 ASA**，层高 0.2 mm，3 至 4 层壁，填充 20%，喷嘴 0.4 mm。
- 按钮很小：两个一起打印，或与其他零件一起打印，让每一层有时间冷却。
- 如果某个开口偏紧，用钻头扩一下。切勿强行把电路板压进去。

合上后，外壳尺寸为 **88 x 44 x 17 mm**（旋钮处 21 mm）。只保留了用得到的开口：顶部的 SMA、USB-C 和 LED 窗口，右侧的开关，正面的旋钮和按钮，以及背面的散热孔和 Qwiic 接口。micro-SD 留在内部：换卡需要打开外壳。

### 野外主题 {#field-theme}

同一款外壳，外观像手持式野外电台，位于
[`hardware/ce-pocket/caixa-campo/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa-campo)。
零件相同，装配方法也相同。

| 野外主题 | 背面 | 操作面板 |
|---|---|---|
| ![野外主题](../assets/pocket/campo-hero.jpg) | ![格栅和护角](../assets/pocket/campo-verso.jpg) | ![黑色操作面板](../assets/pocket/campo-knob.jpg) |

- **单色：**从该文件夹打印 `tampa.stl`、`fundo.stl`、`capa-knob.stl` 和 `botao.stl`，与普通外壳一样。橄榄绿很好看。
- **多色**（AMS、MMU 或手动换料）：打开 `ce-pocket-campo-multicor.3mf`。切片软件询问是否把各零件作为一个对象载入时，选择**是**，然后为每个零件选择耗材：**corpo**（主体）用橄榄绿，**preto**（黑色）用于护角、握把、操作面板、屏幕边框和背面格栅，**areia**（沙色）用于铭牌。旋钮帽和按钮用黑色。
- 上盖的彩色部分镶嵌在表面（0.6 mm）：上盖正面朝下打印时，只有最初几层需要换色。这些部分也提供单独的 STL 文件（`tampa-corpo`、`tampa-preto`、`tampa-areia`、`fundo-corpo`、`fundo-preto`）。

## 3. 组装

| 电池放入底壳 | 装上电路板 | 合上上盖 |
|---|---|---|
| ![电池放在底壳的泡棉上](../assets/pocket/passo1.jpg) | ![装上电路板，插好电池](../assets/pocket/passo2.jpg) | ![合上上盖，装好旋钮](../assets/pocket/passo3.jpg) |

1. **屏幕。**把屏幕排线穿过电路板左边缘的开槽。在背面掀起 **J11** 的锁扣，将排线**触点朝向电路板**插入，再压下锁扣。用薄双面胶把面板固定在正面标出的轮廓内。屏幕下方印有项目参与者的呼号。
2. **电池极性。请勿跳过这一步。**用万用表检查电池插头：**1 脚，即 J13 旁标有 `+` 的一侧，必须是正极。**很多便宜电池的线是反的，而电池接反会烧毁充电器。如果您的电池是反的，请对调插头里的两个压接端子（用针挑起小塑料卡扣）。
3. **电池放入底壳。**把泡棉垫贴在底壳的托架里，将电池放在上面，引线朝向插头。把右边缘的开关拨到 **OFF**。
4. **扬声器**（可选）：把引线焊到电路板背面靠近 micro-SD 的 **SPK+** 和 **SPK-** 焊盘，再把扬声器放入底壳的托架，布面朝向格栅。引线沿底边走，贴着电池。
5. **装上电路板**，屏幕朝上，把电池插入 **J13**。
6. **按钮。**从内侧把两个按钮放入上盖的孔中，凸缘朝下。翻转上盖时用手指按住它们。
7. **上盖。**按压到位：它会卡入底壳的台阶。从下方拧入两颗 **M2 x 12** 螺丝，穿过电路板进入上盖。拧到贴合即可，不要太紧。
8. **旋钮。**把旋钮帽套在编码器上，用编码器自带的 M7 螺母和垫圈固定，再把旋钮按上去。
9. 拧上**天线**。没有天线时切勿发射。

## 4. 安装固件

1. 插上 **USB-C**（开关可以保持 OFF：USB 会为电路板供电并给电池充电）。电池充电时 **CHG** LED 会亮。
2. 在 Chrome 或 Edge 中打开[网页安装器](web-installer.md)，选择 **Community Edition**（社区版）和 **TFT pocket hotspot (T-Display-S3)**（TFT 口袋热点），然后点击 **Connect and install**（连接并安装）。电路板会显示为 USB 串口。
3. 热点会启动自己的 Wi-Fi 网络。连接上去并完成[首次设置](setup.md)：呼号、DMR ID、网络、频率和您家里的 Wi-Fi。
4. 设置过程中，**开发板**请选择 **1.9" TFT hotspot (commercial board)**（1.9" TFT 热点，商品板）：它的旋钮引脚与 Pocket 相同（A = GPIO 2，B = GPIO 1）。
5. 如果画面上下颠倒，在[串口控制台](console.md)中输入 `set flip 1`（或 `set flip 0`）。画面会立即翻转并保存。

## 5. 安装调制解调器固件

调制解调器的 STM32 出厂时是空白的。热点可以通过连到 ESP32 的 BOOT0 和 NRST 线自行对它编程，不需要编程器。

1. 在热点的网页上打开**系统 > 固件**。
2. 在 **MMDVM Modem 固件**中选择**单工 MMDVM Modem v1.6.1**（即 CA6JAU 的 `mmdvm_hs_hat_fw.bin`，为配备 14.7456 MHz TCXO 的 MMDVM_HS_Hat 编译，正是 Pocket 所用的配置）。
3. 点击**下载并刷写**，等到 100%，然后重启。
4. 现在**系统 > Modem** 应显示调制解调器的版本。

如果在空白芯片上通过网页刷写失败，请把 ST-Link 接到正面旋钮右侧的 **SWD 焊盘**（1 = 3V3、SWDIO、SWCLK、NRST、GND），把同一个 `mmdvm_hs_hat_fw.bin` 写入地址 `0x08000000`。然后请在 issue 中反馈：这说明自动刷写需要修复。

## 6. 最后的设置

- **micro-SD：** **默认关闭**。在**系统 > 硬件 > SD 卡**中启用并保存。卡座在电路板背面的底边：请在合上外壳前插入卡（按到咔嗒一声，再按一次则弹出）。
- **频偏：**与任何 MMDVM_HS 热点一样校准。电台放在近处讲话，同时在[诊断页面](diagnostics.md)观察 BER，调整 RX 频偏，直到 BER 尽可能低。
- **电池：**充电约需 4 小时。不要在阳光下或密闭的车内充电。如果全天使用 USB 供电，请不要装电池。

## 7. 测试清单 {#7-test-checklist}

请在第一批板子上检查以下各项，并把结果连同照片发到 issue：

- [ ] 首次上电前，**3V3** 和 **GND** 之间没有短路（万用表通断挡）。
- [ ] 接上 USB：SWD 焊盘 1 有 3.3 V，装有电池时 CHG LED 点亮，没有电池时熄灭或闪烁。
- [ ] 电路板能通过 USB 识别，网页安装器可以刷写。
- [ ] 屏幕显示画面，方向正确（或执行 `set flip` 后正确）。
- [ ] 旋钮：旋转切换页面，按下打开菜单。SCREEN 和 RESET 正常。
- [ ] Wi-Fi 能连接，网页能打开。
- [ ] 调制解调器固件能从网页刷写，并显示调制解调器版本。
- [ ] TX 和 RX LED 点亮；您的电台能听到热点，热点也能听到您的电台。
- [ ] LED 的光能透过顶边的小窗。
- [ ] 校准后 BER 低于 1%。
- [ ] 电池：拔掉 USB 后能靠电池运行，开关能关机，并且能充电。
- [ ] micro-SD 启用后能挂载。
- [ ] 活动按钮能弹回，不会卡住。
- [ ] Qwiic：开机时，连接器 2 脚与 1 脚之间有 3.3 V。
- [ ] 发射使用 30 分钟后，没有任何地方烫手。

## 故障排除

| 现象 | 检查 |
|---|---|
| 什么都不亮，没有 USB | USB-C 线只能充电（换用数据线）；USB-C（J12）或 ESP32（U10）有连锡。 |
| 屏幕全白或全黑 | 排线没有完全插入 J11、锁扣未压下，或触点方向错误。 |
| 画面上下颠倒 | 在串口控制台输入 `set flip 1`。 |
| 旋钮没有反应 | 设置中的开发板必须是 **1.9" TFT hotspot (commercial board)**。 |
| “未检测到 Modem” | 刷写调制解调器固件（第 5 步）。然后检查 U2 和 14.7456 MHz TCXO（X1）。 |
| 电台听不到热点 | 天线装好了吗？两边的频率和色码一致吗？然后检查 RX/TX 频偏。 |
| 装有电池但 CHG LED 不亮 | 电池极性；保护电路已触发（用 USB 充一次电）；开关位置不影响充电。 |

其他问题：请[提交 issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)，并附上电路板两面的照片。

## 许可证

调制解调器部分来自 Mathis Schmieder 及贡献者的 MMDVM_HS_Hat r2.0，采用
[CC BY-NC-SA 3.0](https://creativecommons.org/licenses/by-nc-sa/3.0/) 许可。CE Pocket 是采用**相同许可证**的衍生作品：您可以为自己和朋友制作、分享和修改，但**不得销售牟利**。

设计文件、生成这些文件的脚本以及完整的技术说明在
[`hardware/ce-pocket`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket)。
