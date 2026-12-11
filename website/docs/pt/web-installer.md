---
description: "Instale o firmware ESP32 MMDVM Hotspot CE direto pelo Chrome ou Edge, por USB. Sem programa para instalar e sem compilar."
title: Instalador online
hide:
  - toc
---

# Instalador e configurador online

Tudo acontece no seu navegador: nada para instalar, nada para compilar. Use **Chrome ou Edge**
em um computador e um cabo USB **de dados**.

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

<div id="wi" markdown>

## 1. Escolha o firmware

<div class="wi-choice">
<label><input type="radio" name="wi-fw" value="ce" checked> <b>Community Edition</b>: a versão completa, com todos os modos e redes (recomendada)</label>
<label><input type="radio" name="wi-fw" value="bm"> <b>BrandMeister Edition</b>: versão reduzida, só DMR na BrandMeister, sem os outros modos. Escolha só se é isso mesmo que você quer</label>
<label><input type="radio" name="wi-fw" value="original"> <b>Original</b> ESP32 MMDVM Hotspot de PD2EMC &amp; PD8JO, compilado a partir do código mais recente deles</label>
<label><input type="radio" name="wi-fw" value="stock"> <b>Firmware de fábrica</b>: o hotspot de bolso comercial com TFT exatamente como saiu da loja (restauração completa)</label>
</div>

<div class="wi-choice">
<label><input type="radio" name="wi-board" value="tdisplay-s3" checked> Hotspot de bolso com TFT (T-Display-S3)</label>
<label><input type="radio" name="wi-board" value="eth-elite"> ETH-Elite (OLED)</label>
</div>

<p id="wi-ver-wrap" class="wi-choice"><label>Versão <select id="wi-ver"></select></label></p>
<span id="wi-t" hidden data-stable="estável" data-beta="beta" data-rec="recomendada" data-older="anterior" data-dev="Build de desenvolvimento (branch main)"></span>
<p id="wi-note" class="wi-note"></p>

## 2. Instale

<p><esp-web-install-button id="wi-button"><button slot="activate" class="md-button md-button--primary">Conectar e instalar</button></esp-web-install-button></p>

Escolha a porta, marque **Erase device** em uma primeira instalação (ou para restaurar) e aguarde
cerca de um minuto.

Com a Community Edition o instalador pergunta em seguida o seu **Wi-Fi** (Improv): escolha a rede,
digite a senha e o hotspot entra nela na hora; *Visit device* abre a página web dele. Você pode
pular isso e usar o passo 3 ou a rede de configuração do próprio hotspot.

Feche a janela do instalador antes do passo 3.

!!! warning "Antes de sobrescrever um aparelho comercial"
    A opção *Firmware de fábrica* devolve o software com que ele foi vendido, mas as suas
    configurações se perdem em qualquer apagamento. Para guardar uma cópia exata do *seu* aparelho,
    salve-a uma vez com `esptool --chip esp32s3 read_flash 0 ALL my-backup.bin` (veja [Instalação](install.md#3-keep-the-factory-firmware-dual-boot)).

## 3. Configure (Community Edition)

Preencha o que quiser definir; os campos vazios ficam como estão. As senhas vão direto para o
hotspot pelo cabo e nunca são guardadas nem enviadas a nenhum outro lugar.

<div class="wi-form">
<label>Indicativo <input id="c-callsign" placeholder="N0CALL"></label>
<label>DMR ID <input id="c-id" inputmode="numeric" placeholder="1234567"></label>
<label>ESSID (0-99) <input id="c-essid" inputmode="numeric" placeholder="1"></label>
<label>Color code <input id="c-cc" inputmode="numeric" placeholder="1"></label>
<label>Frequência RX (Hz) <input id="c-rx" inputmode="numeric" placeholder="433050000"></label>
<label>Frequência TX (Hz) <input id="c-tx" inputmode="numeric" placeholder="433050000"></label>
<label>Rede <select id="c-net"></select></label>
<label>Servidor <input id="c-server" placeholder="2001.master.brandmeister.network"></label>
<label>Porta <input id="c-port" inputmode="numeric" placeholder="62031"></label>
<label>Senha <input id="c-password" type="password" autocomplete="off" placeholder="hotspot password"></label>
<label>Opções (RPTO) <input id="c-options" placeholder="TS2=91;SINGLE=1"></label>
<label>Nome do Wi-Fi 1 <input id="c-ssid1" placeholder="Home WiFi"></label>
<label>Senha do Wi-Fi 1 <input id="c-pass1" type="password" autocomplete="off"></label>
<label>Nome do Wi-Fi 2 <input id="c-ssid2" placeholder="My Phone"></label>
<label>Senha do Wi-Fi 2 <input id="c-pass2" type="password" autocomplete="off"></label>
<label class="wi-check"><input id="c-flip" type="checkbox"> Girar a tela em 180°</label>
<label class="wi-check"><input id="c-single" type="checkbox"> Um talkgroup por vez</label>
</div>

<p>
<button id="wi-read" class="md-button">Ler do hotspot</button>
<button id="wi-send" class="md-button md-button--primary">Enviar ao hotspot e reiniciar</button>
<button id="wi-diag" class="md-button">Executar diag</button>
</p>

<pre id="wi-log" class="wi-log">Não conectado.</pre>

</div>

Os firmwares original e de fábrica não têm console USB: configure-os pela própria rede de
configuração e página web deles. Prefere compilar você mesmo? Veja [Compilar a partir do código](build.md):
também funciona no navegador com o GitHub Codespaces.
