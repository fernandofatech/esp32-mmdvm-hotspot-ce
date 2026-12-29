---
description: "通过 USB，直接在 Chrome 或 Edge 中安装 ESP32 MMDVM Hotspot CE 固件。无需安装工具，无需编译。"
title: 网页安装器
hide:
  - toc
---

# 网页安装器和配置工具

一切都在浏览器中完成：不需要安装任何东西，也不需要编译。请在电脑上使用 **Chrome 或 Edge**，并准备一根 USB **数据**线。

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. 选择固件

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>社区版 (Community Edition)</b>：完整固件，支持所有模式和网络（推荐）</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>：精简版，仅支持 BrandMeister 上的 DMR，没有其他模式。确实只需要这些时才选它</label>
<label><input type="radio" name="wi-fw" value="original"> <b>原版</b> PD2EMC 和 PD8JO 的 ESP32 MMDVM Hotspot，由其最新源代码构建</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>出厂固件</b>：商品 TFT 口袋热点出厂时的原样固件（完整恢复）</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> TFT 口袋热点 (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>版本 <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="稳定版" data-beta="beta" data-rec="推荐" data-older="旧版本" data-dev="开发版（main 分支）"></span>
<p id="wi-note" class="wi-note"></p>

## 2. 安装

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">连接并安装</button></esp-web-install-button></p>

选择串口；首次安装（或恢复固件）时选择 **Erase device**（擦除设备），等待大约一分钟。

安装社区版时，安装器随后会询问你的 **Wi-Fi**（Improv）：选择网络，输入密码，热点会立即连接；*Visit device* 会打开它的网页。你也可以跳过这一步，改用第 3 步或热点自己的设置网络。

进行第 3 步之前，请先关闭安装器窗口。

!!! warning "覆盖商品设备之前"
    *出厂固件*选项可以恢复设备出售时自带的软件，但只要擦除过，你自己的设置就没有了。要保留*你这台*设备的完整副本，请先用下面的命令保存一次：
    `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin`（参见[安装](install.md#3-keep-the-factory-firmware-dual-boot)）。

## 3. 配置（社区版）

填写你想设置的内容，留空的字段保持不变。密码通过 USB 线直接发送到热点，不会被保存，也不会发送到其他任何地方。

<div class="wi-form">
<label>呼号 <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>色码 <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>接收频率 (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>发射频率 (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>网络 <select id="c-net"></select></label>
<label>服务器 <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>端口 <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>密码 <input id="c-password" type="password" autocomplete="off" placeholder="热点密码"></label>
<label>选项 (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Wi-Fi 1 名称 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Wi-Fi 1 密码 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Wi-Fi 2 名称 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Wi-Fi 2 密码 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> 屏幕旋转 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> 一次一个通话组</label>
</div>

<p>
<button id="wi-read" class="md-button">从热点读取</button>
<button id="wi-send" class="md-button md-button--primary">发送到热点并重启</button>
<button id="wi-diag" class="md-button">运行 diag</button>
</p>

<pre id="wi-log" class="wi-log">未连接。</pre>

</div>

原版固件和出厂固件没有 USB 控制台：请通过它们自己的设置网络和网页进行配置。想自己编译？参见[从源代码构建](build.md)：借助 GitHub Codespaces，在浏览器中也能完成。
