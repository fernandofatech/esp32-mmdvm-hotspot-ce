# Compilar a partir do código-fonte

## Com PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

Os resultados ficam em `.pio/build/<env>/`: `firmware.bin` (aplicação, para atualizações em `0x10000`)
e `firmware.factory.bin` (imagem completa, em `0x0`).

Gravar no dispositivo: `pio run -e tdisplay-s3 -t upload` (substitui o app0), ou
`tools/flash-app1.sh` para manter o firmware de fábrica (veja [Instalação](install.md#3-keep-the-factory-firmware-dual-boot)).

## No navegador (GitHub Codespaces)

Abra o repositório no GitHub → **Code → Codespaces → Create codespace** e rode
`pip install platformio && pio run -e tdisplay-s3`. Baixe
`.pio/build/tdisplay-s3/firmware.factory.bin` e grave com a página do
[ESP Web Tools](https://web.esphome.io) ou com o `esptool`.

## Seus próprios padrões

Todo valor padrão (indicativo, Wi-Fi, frequências, rede, favoritos) é um `#define` em
`include/config.h` protegido por `#ifndef`, então você pode definir os valores sem editar o arquivo:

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

Chaves úteis em `include/config.h`: `DMR_TX_FLOW_CONTROL` (áudio no ritmo do modem, ligado por padrão),
`HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Testes

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

O GitHub Actions compila as duas placas, roda os testes e publica este site junto com o firmware a
cada alteração. As tags `v*` viram releases.

## Estrutura

| Caminho | O que é |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup, configurações (NVS), laço principal |
| `src/mmdvm/` | Modem, DMR (rede, RF, talkgroups), POCSAG e outros modos |
| `src/system/` | Wi-Fi, console, energia, logger, servidor web, OTA |
| `src/display/` | Telas TFT e OLED |
| `src/web/` | Páginas web e tratadores da API |
| `src/boards/` | Perfis das placas (pinos, display) |
| `tools/` | Console, capturas de tela, gravação, slots de boot |
| `test/` | Testes no computador |
| `website/` | Este site (MkDocs) |
