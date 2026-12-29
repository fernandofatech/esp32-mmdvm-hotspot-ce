# 从源代码构建

## 使用 PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

构建结果在 `.pio/build/<env>/` 中：`firmware.bin`（应用程序，用于更新，写入 `0x10000`）
和 `firmware.factory.bin`（完整镜像，写入 `0x0`）。

写入设备：`pio run -e tdisplay-s3 -t upload`（替换 app0），或者用
`tools/flash-app1.sh` 保留出厂固件（见[安装](install.md#3-keep-the-factory-firmware-dual-boot)）。

## 在浏览器中构建（GitHub Codespaces）

在 GitHub 上打开仓库 → **Code → Codespaces → Create codespace**，然后运行
`pip install platformio && pio run -e tdisplay-s3`。下载
`.pio/build/tdisplay-s3/firmware.factory.bin`，再用
[ESP Web Tools](https://web.esphome.io) 页面或 `esptool` 写入。

## 设置你自己的默认值

每个默认值（呼号、Wi-Fi、频率、网络、收藏）都是 `include/config.h` 中由 `#ifndef` 保护的
`#define`，所以无需编辑该文件就能设置：

```ini
; platformio_override.ini (not committed)
[env:tdisplay-s3]
build_flags =
    ${env.build_flags}
    -DBOARD_TDISPLAY_S3
    -DDMR_CALLSIGN=\"N0CALL\"
    -DDMR_ID=1234567
    -DDMR_FAVORITES=\"91=World-wide;3100=USA\"
```

`include/config.h` 中实用的开关：`DMR_TX_FLOW_CONTROL`（由调制解调器控制音频节奏，默认开启）、
`HEAP_DEBUG`、`DEBUG_DMR_LOOKUP`。

## 测试

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

每次改动后，GitHub Actions 都会构建两种开发板的固件、运行测试，并发布本网站和固件。
`v*` 标签会成为正式发布版本。

## 目录结构

| 路径 | 内容 |
|---|---|
| `esp32_mmdvm_hotspot.ino` | 初始化、设置 (NVS)、主循环 |
| `src/mmdvm/` | 调制解调器、DMR（网络、RF、通话组）、POCSAG 及其他模式 |
| `src/system/` | Wi-Fi、控制台、电源、日志、网页服务器、OTA |
| `src/display/` | TFT 和 OLED 屏幕 |
| `src/web/` | 网页和 API 处理程序 |
| `src/boards/` | 开发板配置（引脚、显示屏） |
| `tools/` | 控制台、截图、刷写、启动槽位 |
| `test/` | 在电脑上运行的测试 |
| `website/` | 本网站 (MkDocs) |
