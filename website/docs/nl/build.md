# Bouwen vanuit de broncode

## Met PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

Het resultaat staat in `.pio/build/<env>/`: `firmware.bin` (applicatie, voor updates op `0x10000`)
en `firmware.factory.bin` (volledige image, op `0x0`).

Naar het apparaat schrijven: `pio run -e tdisplay-s3 -t upload` (vervangt app0), of
`tools/flash-app1.sh` om de fabrieksfirmware te houden (zie [Installeren](install.md#3-keep-the-factory-firmware-dual-boot)).

## In de browser (GitHub Codespaces)

Open de repository op GitHub → **Code → Codespaces → Create codespace**, en daarna
`pip install platformio && pio run -e tdisplay-s3`. Download
`.pio/build/tdisplay-s3/firmware.factory.bin` en schrijf die met de pagina
[ESP Web Tools](https://web.esphome.io) of met `esptool`.

## Je eigen standaardwaarden

Elke standaardwaarde (roepnaam, Wi-Fi, frequenties, netwerk, favorieten) is een `#define` in
`include/config.h`, beschermd door `#ifndef`, dus je kunt ze instellen zonder het bestand te wijzigen:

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

Handige schakelaars in `include/config.h`: `DMR_TX_FLOW_CONTROL` (audio in het tempo van de modem,
standaard aan), `HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Tests

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions bouwt beide boards, draait de tests en publiceert bij elke wijziging deze site met
de firmware. Tags `v*` worden releases.

## Indeling

| Pad | Wat |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup, instellingen (NVS), hoofdlus |
| `src/mmdvm/` | Modem, DMR (netwerk, RF, talkgroups), POCSAG en andere modes |
| `src/system/` | Wi-Fi, console, voeding, logger, webserver, OTA |
| `src/display/` | TFT- en OLED-schermen |
| `src/web/` | Webpagina's en API-handlers |
| `src/boards/` | Boardprofielen (pinnen, display) |
| `tools/` | Console, schermafbeeldingen, flashen, opstartslots |
| `test/` | Tests op de computer |
| `website/` | Deze site (MkDocs) |
