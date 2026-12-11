---
title: Instalador en línea
hide:
  - toc
---

# Instalador y configurador en línea

Todo ocurre en tu navegador: nada que instalar, nada que compilar. Usa **Chrome o Edge**
en una computadora y un cable USB de **datos**.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Elige el firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>: la versión completa, con todos los modos y redes (recomendada)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>: versión reducida, solo DMR en BrandMeister, sin los otros modos. Elígela solo si es eso lo que quieres</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Original</b> ESP32 MMDVM Hotspot de PD2EMC &amp; PD8JO, compilado desde su código más reciente</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Firmware de fábrica</b>: el hotspot de bolsillo comercial con TFT exactamente como se vendió (restauración completa)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> Hotspot de bolsillo con TFT (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Versión <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="estable" data-beta="beta" data-rec="recomendada" data-older="anterior" data-dev="Compilación de desarrollo (rama main)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Instala

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Conectar e instalar</button></esp-web-install-button></p>

Elige el puerto, marca **Erase device** en una primera instalación (o para restaurar) y espera
alrededor de un minuto.

Con la Community Edition el instalador te pide después tu **Wi-Fi** (Improv): elige la red, escribe la
contraseña y el hotspot se une a ella al instante; *Visit device* abre su página web. Puedes saltarte
este paso y usar el paso 3 o la red de configuración propia del hotspot.

Cierra la ventana del instalador antes del paso 3.

!!! warning "Antes de sobrescribir un dispositivo comercial"
    La opción *Firmware de fábrica* devuelve el software con el que se vendió, pero tus propios
    ajustes se pierden con cualquier borrado. Para conservar una copia exacta de *tu* dispositivo,
    guárdala una vez con `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (consulta [Instalación](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configura (Community Edition)

Rellena lo que quieras definir; los campos vacíos se dejan como están. Las contraseñas se envían
directamente al hotspot por el cable y nunca se guardan ni se envían a ningún otro lugar.

<div class="wi-form">
<label>Indicativo <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>Frecuencia RX (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>Frecuencia TX (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Red <select id="c-net"></select></label>
<label>Servidor <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Puerto <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Contraseña <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Opciones (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Nombre del Wi-Fi 1 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Contraseña del Wi-Fi 1 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Nombre del Wi-Fi 2 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Contraseña del Wi-Fi 2 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Girar la pantalla 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> Un talkgroup a la vez</label>
</div>

<p>
<button id="wi-read" class="md-button">Leer del hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Enviar al hotspot y reiniciar</button>
<button id="wi-diag" class="md-button">Ejecutar diag</button>
</p>

<pre id="wi-log" class="wi-log">No conectado.</pre>

</div>

Los firmwares original y de fábrica no tienen consola USB: configúralos con su propia red de
configuración y página web. ¿Prefieres compilar tú mismo? Consulta [Compilar desde el código](build.md):
también funciona en el navegador con GitHub Codespaces.
