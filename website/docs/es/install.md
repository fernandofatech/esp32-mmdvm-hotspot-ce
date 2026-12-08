# Instalación

Hay tres maneras de instalar. La primera es la más fácil; la tercera conserva el firmware de fábrica
que venía con un hotspot comercial.

## 1. Desde el navegador (recomendado)

El [instalador en línea](web-installer.md) hace esto y además configura indicativo, red y Wi-Fi, o devuelve el firmware original o el de fábrica. Los botones rápidos:

Usa **Chrome o Edge** en una computadora (Web Serial no está disponible en Firefox ni en Safari, ni
en teléfonos). Conecta el hotspot con un cable USB de **datos** y pulsa el botón de tu placa:

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Placa | |
|---|---|
| Hotspot de bolsillo comercial con TFT (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

Estos botones instalan la versión **estable** más nueva. Para la **beta** o una versión **anterior**, use el [instalador en línea](web-installer.md) y elíjala en *Versión*. Vea [Actualizar](update.md#canales-estable-y-beta).

1. Elige el puerto serie (en macOS `usbmodem…`, en Windows `COM…`).
2. Elige **Erase device** en una primera instalación. Esto borra todo lo que hay en el hotspot, incluido
   el firmware de fábrica y sus ajustes.
3. Espera cerca de un minuto. El hotspot se reinicia con este firmware.
4. Continúa con la [primera configuración](setup.md).

!!! tip "El puerto no aparece"
    Usa un cable que transmita datos (muchos cables de carga no lo hacen). Si aun así no aparece,
    mantén pulsado el botón **BOOT** mientras conectas el cable. En Windows 10 puede hacer falta el
    [controlador CP210x/CH34x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) en
    algunas placas; la T-Display-S3 usa el USB nativo del ESP32-S3 y no necesita controlador.

## 2. Desde la línea de comandos

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

Los archivos `*-factory.bin` están en la [página de releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
Contienen el bootloader, la tabla de particiones y el firmware: grábalos en la dirección `0x0`.
Para actualizar y **conservar tus ajustes**, graba solo la aplicación: `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. Conservar el firmware de fábrica (dual boot) { #3-keep-the-factory-firmware-dual-boot }

El hotspot comercial con TFT tiene dos ranuras de aplicación de 3 MB. El firmware del vendedor está en **app0**.
Puedes poner este firmware en **app1** y alternar entre los dos cuando quieras:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Ambos firmwares leen la misma área de ajustes (NVS), así que el Wi-Fi y el indicativo se mantienen.

!!! warning "Haz una copia de seguridad primero"
    Antes de grabar algo en un dispositivo comercial, guarda toda la flash una vez:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. Con ese archivo siempre puedes
    volver exactamente a lo que compraste.

## Actualización

Una vez instalado, el hotspot se actualiza solo: menú de la perilla → *Firmware update*, la página web
*Firmware* o `update install` en la consola. Ver [Actualización](update.md).
