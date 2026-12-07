# Actualización

El hotspot se actualiza solo desde las [versiones](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
de este proyecto: sin ordenador y sin archivos que descargar. Necesita internet en su Wi-Fi.

## Desde la perilla

Menú → **Firmware update**. La página muestra la versión del hotspot y la última publicada:

- *Up to date*: no hay nada que hacer.
- *Update available*: pulsa una vez (*push again to install*) y vuelve a pulsar. La descarga tarda
  alrededor de un minuto; el progreso se ve en la pantalla y el hotspot se reinicia con la versión nueva.

Cuando hay una versión esperando, el propio elemento del menú dice *Firmware update: vX ready*.

![Firmware update](../assets/screens/tft-update.png){ width="480" }

## Desde la página web

*Menu → System → Firmware*. La tarjeta **ESP32 firmware** muestra *Community Edition* con su versión
y la última publicada (*Check now* vuelve a consultar). **Install** la descarga y la graba; la página
sigue el progreso.

![Firmware page](../assets/screens/web/firmware.png)

*Other update options* conserva las vías anteriores: subir un archivo `.bin`, instalar el firmware original
de PD2EMC y PD8JO o, en la ETH-Elite, la imagen de fábrica.

## Desde la consola

```text
update            # estado: actual, última, progreso
update check      # consulta GitHub ahora
update install    # descarga e instala la última versión
```

## ¿Qué versión tengo?

La versión (por ejemplo *v2026.12.07.3*) aparece en letra grande cada vez que arranca el hotspot,
abajo a la izquierda en los menús de la perilla, en *Menú → Créditos*, en el pie de cada página web
y con `version` en la consola serie. Indícala cuando reportes un problema.

## Qué ocurre y qué es seguro

- El firmware se graba en el slot de aplicación **otro**; el que está en marcha no se toca hasta que el
  nuevo esté completo y verificado. Una descarga fallida o interrumpida no cambia nada: inténtalo de nuevo.
- Un archivo construido para otra placa se rechaza antes de grabar nada (*Wrong firmware*).
- Los ajustes (Wi-Fi, indicativo, red, favoritos) se conservan.
- Los builds hechos desde tu propio código fuente dicen `dev` y ven toda versión como más nueva.

!!! warning "Dual boot con el firmware de fábrica"
    Si conservas el firmware del vendedor en el primer slot y ejecutas este desde el segundo
    ([Instalación → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), una actualización graba
    en el primer slot y **reemplaza el firmware de fábrica**. Conserva tu copia de seguridad completa
    (`read_flash 0 ALL`): con ella siempre puedes volver a grabar el firmware de fábrica, o restaurarlo
    desde el [instalador en línea](web-installer.md).

## Otras vías

- **Instalador del navegador:** pulsa de nuevo el botón de instalar y elige *no* borrar: los ajustes se conservan.
- **Archivos de release:** `esptool write_flash 0x10000 <board>-app.bin`.
