---
title: Installateur en ligne
hide:
  - toc
---

# Installateur et configurateur en ligne

Tout se passe dans votre navigateur : rien à installer, rien à compiler. Utilisez **Chrome ou Edge**
sur un ordinateur et un câble USB **de données**.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Choisissez le firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b> : le firmware complet, tous les modes et réseaux (recommandé)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b> : version réduite, uniquement DMR sur BrandMeister, sans les autres modes. Choisissez-la seulement si c'est vraiment ce que vous voulez</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Original</b> ESP32 MMDVM Hotspot de PD2EMC &amp; PD8JO, compilé à partir de leur dernier code source</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Firmware d'usine</b> : le hotspot de poche commercial avec TFT exactement tel que livré (restauration complète)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> Hotspot de poche avec TFT (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Version <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="stable" data-beta="bêta" data-rec="recommandée" data-older="ancienne" data-dev="Build de développement (branche main)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Installez

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Connecter et installer</button></esp-web-install-button></p>

Choisissez le port, sélectionnez **Erase device** lors d'une première installation (ou pour restaurer)
et patientez environ une minute.

Avec la Community Edition, l'installateur demande ensuite votre **Wi-Fi** (Improv) : choisissez le réseau,
saisissez le mot de passe et le hotspot le rejoint aussitôt ; *Visit device* ouvre sa page web. Vous
pouvez l'ignorer et utiliser l'étape 3 ou le réseau de configuration du hotspot.

Fermez la fenêtre de l'installateur avant l'étape 3.

!!! warning "Avant d'écraser un appareil commercial"
    L'option *Firmware d'usine* remet le logiciel avec lequel il a été vendu, mais vos propres
    réglages sont perdus après tout effacement. Pour conserver une copie exacte de *votre* appareil,
    sauvegardez-la une fois avec `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (voir [Installation](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configurez (Community Edition)

Renseignez ce que vous souhaitez définir ; les champs vides restent inchangés. Les mots de passe
sont envoyés directement au hotspot par le câble et ne sont jamais stockés ni transmis ailleurs.

<div class="wi-form">
<label>Indicatif <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>Fréquence RX (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>Fréquence TX (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Réseau <select id="c-net"></select></label>
<label>Serveur <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Port <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Mot de passe <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Options (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Nom du Wi-Fi 1 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Mot de passe du Wi-Fi 1 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Nom du Wi-Fi 2 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Mot de passe du Wi-Fi 2 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Faire pivoter l'écran de 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> Un seul talkgroup à la fois</label>
</div>

<p>
<button id="wi-read" class="md-button">Lire depuis le hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Envoyer au hotspot et redémarrer</button>
<button id="wi-diag" class="md-button">Lancer diag</button>
</p>

<pre id="wi-log" class="wi-log">Non connecté.</pre>

</div>

Les firmwares original et d'usine n'ont pas de console USB : configurez-les via leur propre réseau
de configuration et leur page web. Vous préférez compiler vous-même ? Voir [Compiler depuis les sources](build.md) :
cela fonctionne aussi dans le navigateur avec GitHub Codespaces.
