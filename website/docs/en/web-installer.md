---
description: "Install the ESP32 MMDVM Hotspot CE firmware straight from Chrome or Edge over USB. No tools to install, no compiling."
title: Online installer
hide:
  - toc
---

# Online installer and configurator

Everything happens in your browser: nothing to install, nothing to compile. Use **Chrome or Edge**
on a computer and a USB **data** cable.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Choose the firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>: the complete firmware, every mode and network (recommended)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>: a reduced version, DMR on BrandMeister only, without the other modes. Pick it only if that is really what you want</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Original</b> ESP32 MMDVM Hotspot by PD2EMC &amp; PD8JO, built from their latest source</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Factory firmware</b>: the commercial TFT pocket hotspot exactly as shipped (full restore)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> TFT pocket hotspot (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Version <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="stable" data-beta="beta" data-rec="recommended" data-older="older" data-dev="Development build (main branch)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Install

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Connect and install</button></esp-web-install-button></p>

Pick the port, choose **Erase device** on a first install (or to restore), wait about one minute.

With the Community Edition the installer then asks for your **Wi-Fi** (Improv): pick the network,
type the password, and the hotspot joins it at once; *Visit device* opens its web page. You can
skip it and use step 3 or the hotspot's own setup network instead.

Close the installer window before step 3.

!!! warning "Before you overwrite a commercial device"
    The *Factory firmware* option brings back the software it was sold with, but your own
    settings are gone after any erase. To keep an exact copy of *your* device, save it once with
    `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (see [Install](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configure (Community Edition)

Fill in what you want to set; empty fields are left as they are. Passwords are sent straight to
the hotspot over the cable and are never stored or sent anywhere else.

<div class="wi-form">
<label>Callsign <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>RX frequency (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>TX frequency (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Network <select id="c-net"></select></label>
<label>Server <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Port <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Password <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Options (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Wi-Fi 1 name <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Wi-Fi 1 password <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Wi-Fi 2 name <input id="c-ssid2" placeholder="My Phone"></label>
<label>Wi-Fi 2 password <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Rotate the screen 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> One talkgroup at a time</label>
</div>

<p>
<button id="wi-read" class="md-button">Read from hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Send to hotspot and restart</button>
<button id="wi-diag" class="md-button">Run diag</button>
</p>

<pre id="wi-log" class="wi-log">Not connected.</pre>

</div>

The original and factory firmwares have no USB console: configure them through their own setup
network and web page. Prefer to compile yourself? See [Build from source](build.md): it also works
in the browser with GitHub Codespaces.
