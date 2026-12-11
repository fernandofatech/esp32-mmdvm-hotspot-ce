---
description: "Installeer de ESP32 MMDVM Hotspot CE-firmware rechtstreeks vanuit Chrome of Edge via USB. Geen programma's installeren, niets compileren."
title: Online installer
hide:
  - toc
---

# Online installer en configurator

Alles gebeurt in je browser: niets te installeren, niets te compileren. Gebruik **Chrome of Edge**
op een computer en een USB-kabel **voor data**.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Kies de firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>: de complete firmware, alle modes en netwerken (aanbevolen)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>: een beperkte versie, alleen DMR op BrandMeister, zonder de andere modes. Kies deze alleen als je echt alleen dat wilt</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Originele</b> ESP32 MMDVM Hotspot van PD2EMC &amp; PD8JO, gebouwd uit hun nieuwste broncode</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Fabrieksfirmware</b>: de commerciële zakhotspot met TFT precies zoals geleverd (volledig herstel)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> Zakhotspot met TFT (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Versie <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="stabiel" data-beta="bèta" data-rec="aanbevolen" data-older="ouder" data-dev="Ontwikkelversie (branch main)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Installeer

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Verbinden en installeren</button></esp-web-install-button></p>

Kies de poort, vink bij een eerste installatie (of om te herstellen) **Erase device** aan en wacht
ongeveer een minuut.

Met de Community Edition vraagt de installer daarna om je **wifi** (Improv): kies het netwerk,
typ het wachtwoord en de hotspot maakt meteen verbinding; *Visit device* opent zijn webpagina. Je
kunt dit overslaan en stap 3 of het eigen configuratienetwerk van de hotspot gebruiken.

Sluit het venster van de installer voor stap 3.

!!! warning "Voordat je een commercieel apparaat overschrijft"
    De optie *Fabrieksfirmware* zet de software terug waarmee het werd verkocht, maar je eigen
    instellingen zijn na elk wissen weg. Wil je een exacte kopie van *jouw* apparaat bewaren, maak er
    dan eenmalig een met `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (zie [Installeren](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configureer (Community Edition)

Vul in wat je wilt instellen; lege velden blijven zoals ze zijn. Wachtwoorden gaan via de kabel
rechtstreeks naar de hotspot en worden nergens opgeslagen of naartoe gestuurd.

<div class="wi-form">
<label>Roepnaam <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>RX-frequentie (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>TX-frequentie (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Netwerk <select id="c-net"></select></label>
<label>Server <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Poort <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Wachtwoord <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Opties (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Naam wifi 1 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Wachtwoord wifi 1 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Naam wifi 2 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Wachtwoord wifi 2 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Scherm 180° draaien</label>
<label class="wi-check"><input id="c-single" type="checkbox"> Eén talkgroup tegelijk</label>
</div>

<p>
<button id="wi-read" class="md-button">Uitlezen uit hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Naar hotspot sturen en herstarten</button>
<button id="wi-diag" class="md-button">Diag uitvoeren</button>
</p>

<pre id="wi-log" class="wi-log">Niet verbonden.</pre>

</div>

De originele en de fabrieksfirmware hebben geen USB-console: configureer die via hun eigen
configuratienetwerk en webpagina. Liever zelf compileren? Zie [Bouwen vanuit de broncode](build.md):
dat werkt ook in de browser met GitHub Codespaces.
