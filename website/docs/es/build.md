# Compilar desde el código fuente

## Con PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

Los resultados quedan en `.pio/build/<env>/`: `firmware.bin` (aplicación, para actualizaciones en `0x10000`)
y `firmware.factory.bin` (imagen completa, en `0x0`).

Grabar en el dispositivo: `pio run -e tdisplay-s3 -t upload` (reemplaza app0), o
`tools/flash-app1.sh` para conservar el firmware de fábrica (ver [Instalación](install.md#3-keep-the-factory-firmware-dual-boot)).

## En el navegador (GitHub Codespaces)

Abre el repositorio en GitHub → **Code → Codespaces → Create codespace** y luego
`pip install platformio && pio run -e tdisplay-s3`. Descarga
`.pio/build/tdisplay-s3/firmware.factory.bin` y grábalo con la página de
[ESP Web Tools](https://web.esphome.io) o con `esptool`.

## Tus propios valores por defecto

Cada valor por defecto (indicativo, Wi-Fi, frecuencias, red, favoritos) es un `#define` en
`include/config.h` protegido con `#ifndef`, así que puedes definirlos sin editar el archivo:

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

Interruptores útiles en `include/config.h`: `DMR_TX_FLOW_CONTROL` (audio al ritmo del módem, activado por defecto),
`HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Pruebas

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions compila ambas placas, ejecuta las pruebas y publica este sitio junto con el firmware en
cada cambio. Las etiquetas `v*` se convierten en releases.

## Estructura

| Ruta | Qué contiene |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup, ajustes (NVS), bucle principal |
| `src/mmdvm/` | Módem, DMR (red, RF, talkgroups), POCSAG y otros modos |
| `src/system/` | Wi-Fi, consola, energía, registro (logger), servidor web, OTA |
| `src/display/` | Pantallas TFT y OLED |
| `src/web/` | Páginas web y manejadores de la API |
| `src/boards/` | Perfiles de placa (pines, pantalla) |
| `tools/` | Consola, capturas de pantalla, grabación, ranuras de arranque |
| `test/` | Pruebas en el equipo anfitrión |
| `website/` | Este sitio (MkDocs) |
