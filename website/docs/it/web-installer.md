---
title: Installer online
hide:
  - toc
---

# Installer e configuratore online

Tutto avviene nel tuo browser: niente da installare, niente da compilare. Usa **Chrome o Edge**
su un computer e un cavo USB **dati**.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Scegli il firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>: il firmware completo, tutti i modi e le reti (consigliato)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>: versione ridotta, solo DMR su BrandMeister, senza gli altri modi. Sceglila solo se è proprio quello che vuoi</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Originale</b> ESP32 MMDVM Hotspot di PD2EMC &amp; PD8JO, compilato dal loro sorgente più recente</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Firmware di fabbrica</b>: l'hotspot tascabile commerciale con TFT esattamente come venduto (ripristino completo)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> Hotspot tascabile con TFT (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Versione <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="stabile" data-beta="beta" data-rec="consigliata" data-older="precedente" data-dev="Build di sviluppo (ramo main)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Installa

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Connetti e installa</button></esp-web-install-button></p>

Scegli la porta, seleziona **Erase device** alla prima installazione (o per ripristinare) e attendi
circa un minuto.

Con la Community Edition l'installer chiede poi il tuo **Wi-Fi** (Improv): scegli la rete, scrivi la
password e l'hotspot vi si collega subito; *Visit device* apre la sua pagina web. Puoi saltarlo e
usare il passo 3 o la rete di configurazione dell'hotspot.

Chiudi la finestra dell'installer prima del passo 3.

!!! warning "Prima di sovrascrivere un dispositivo commerciale"
    L'opzione *Firmware di fabbrica* ripristina il software con cui è stato venduto, ma le tue
    impostazioni vanno perse dopo qualsiasi cancellazione. Per conservare una copia esatta del *tuo*
    dispositivo, salvala una volta con `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (vedi [Installazione](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configura (Community Edition)

Compila ciò che vuoi impostare; i campi vuoti restano come sono. Le password vengono inviate
direttamente all'hotspot tramite il cavo e non vengono mai memorizzate né inviate altrove.

<div class="wi-form">
<label>Nominativo <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>Frequenza RX (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>Frequenza TX (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Rete <select id="c-net"></select></label>
<label>Server <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Porta <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Password <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Opzioni (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Nome del Wi-Fi 1 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Password del Wi-Fi 1 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Nome del Wi-Fi 2 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Password del Wi-Fi 2 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Ruota lo schermo di 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> Un talkgroup alla volta</label>
</div>

<p>
<button id="wi-read" class="md-button">Leggi dall'hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Invia all'hotspot e riavvia</button>
<button id="wi-diag" class="md-button">Esegui diag</button>
</p>

<pre id="wi-log" class="wi-log">Non connesso.</pre>

</div>

I firmware originale e di fabbrica non hanno console USB: configurali tramite la loro rete di
configurazione e la loro pagina web. Preferisci compilare da solo? Vedi [Compilare dal sorgente](build.md):
funziona anche nel browser con GitHub Codespaces.
