# Instalação

Há três formas de instalar. A primeira é a mais fácil; a terceira mantém o firmware de fábrica
que veio com um hotspot comercial.

## 1. Pelo navegador (recomendado)

O [instalador online](web-installer.md) faz isso e ainda configura indicativo, rede e Wi-Fi, ou devolve o firmware original ou o de fábrica. Os botões rápidos:

Use **Chrome ou Edge** em um computador (o Web Serial não está disponível no Firefox nem no Safari,
nem em celulares). Conecte o hotspot com um cabo USB **de dados** e aperte o botão da sua placa:

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Placa | |
|---|---|
| Hotspot de bolso comercial com TFT (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

Estes botões instalam a versão **estável** mais nova. Para a **beta** ou uma versão **anterior**, use o [instalador online](web-installer.md) e escolha em *Versão*. Veja [Atualizar](update.md#canais-estavel-e-beta).

1. Escolha a porta serial (no macOS `usbmodem…`, no Windows `COM…`).
2. Escolha **Erase device** na primeira instalação. Isso apaga tudo no hotspot, inclusive o
   firmware de fábrica e as configurações dele.
3. Aguarde cerca de um minuto. O hotspot reinicia com este firmware.
4. Continue com a [primeira configuração](setup.md).

!!! tip "A porta não aparece"
    Use um cabo que transmita dados (muitos cabos de carregamento não transmitem). Se ainda assim não
    aparecer, segure o botão **BOOT** enquanto conecta o cabo. O Windows 10 pode precisar do
    [driver CP210x/CH34x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) em
    algumas placas; a T-Display-S3 usa o USB nativo do ESP32-S3 e não precisa de driver.

## 2. Pela linha de comando

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

Os arquivos `*-factory.bin` estão na [página de releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
Eles contêm o bootloader, a tabela de partições e o firmware: grave-os no endereço `0x0`.
Para atualizar e **manter suas configurações**, grave só a aplicação: `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. Manter o firmware de fábrica (dual boot) { #3-keep-the-factory-firmware-dual-boot }

O hotspot comercial com TFT tem dois slots de aplicação de 3 MB. O firmware do vendedor fica no **app0**.
Você pode colocar este firmware no **app1** e alternar entre os dois quando quiser:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Os dois firmwares leem a mesma área de configurações (NVS), então Wi-Fi e indicativo são aproveitados.

!!! warning "Faça um backup antes"
    Antes de gravar qualquer coisa em um dispositivo comercial, salve toda a flash uma vez:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. Com esse arquivo você sempre pode
    voltar exatamente ao que comprou.

## Atualização

Depois de instalado, o hotspot se atualiza sozinho: menu do knob → *Firmware update*, a página web
*Firmware* ou `update install` no console. Veja [Atualização](update.md).
