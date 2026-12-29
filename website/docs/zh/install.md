# 安装

安装方式有三种。第一种最简单；第三种可以保留商品热点自带的出厂固件。

## 1. 在浏览器中安装（推荐）

[网页安装器](web-installer.md)可以完成安装，还能设置呼号、网络和 Wi-Fi，或者恢复原版固件或出厂固件。下面是快捷按钮：

请在电脑上使用 **Chrome 或 Edge**（Firefox、Safari 和手机都不支持 Web Serial）。用 USB **数据**线连接热点，然后按下与你的开发板对应的按钮：

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| 开发板 | |
|---|---|
| 商品 TFT 口袋热点 (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

这些按钮安装最新的**稳定版**。需要 **beta** 版或**较早**的版本时，请使用[网页安装器](web-installer.md)，在*版本*中选择。参见[更新](update.md#channels-stable-and-beta)。

1. 选择串口（macOS 上是 `usbmodem…`，Windows 上是 `COM…`）。
2. 首次安装时选择 **Erase device**（擦除设备）。这会清除热点上的所有内容，包括出厂固件及其设置。
3. 等待大约一分钟。热点会重启并运行这个固件。
4. 继续进行[首次设置](setup.md)。

!!! tip "找不到串口"
    请使用能传输数据的线（许多充电线不行）。如果仍然不出现，请按住 **BOOT** 按钮再插入数据线。在 Windows 10 上，某些开发板可能需要
    [CP210x/CH34x 驱动程序](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)；
    T-Display-S3 使用 ESP32-S3 的原生 USB，不需要驱动程序。

## 2. 用命令行安装

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

`*-factory.bin` 文件在[发布页面](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)。它们包含引导加载程序、分区表和固件：请写入地址 `0x0`。要更新并**保留设置**，只写入应用程序即可：`write_flash 0x10000 tdisplay-s3-app.bin`。

## 3. 保留出厂固件（双启动） {#3-keep-the-factory-firmware-dual-boot}

商品 TFT 热点有两个 3 MB 的应用程序分区。卖家的固件在 **app0** 中。你可以把这个固件放进 **app1**，并随时在两者之间切换：

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

两个固件读取同一个设置区 (NVS)，所以 Wi-Fi 和呼号可以沿用。

!!! warning "先做备份"
    在向商品设备写入任何内容之前，先把整个闪存保存一次：
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`。有了这个文件，你随时可以恢复到购买时的状态。

## 更新

安装之后，热点可以自行更新：旋钮菜单 → *固件更新*（Firmware update）、网页的*固件*页面，或者在控制台输入 `update install`。参见[更新](update.md)。
