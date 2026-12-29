# Ayuda y preguntas frecuentes

## Dónde preguntar

| Quieres | Ve a |
|---|---|
| Hacer una pregunta, compartir un consejo | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Informar de algo que no funciona | [Nuevo issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Sugerir una función | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Mostrar tu montaje | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Informar de un problema de seguridad | [Aviso privado](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Cualquier idioma es bienvenido. Adjuntar la salida de `diag` (consola USB, o **Run diag** en el
[instalador en línea](web-installer.md)) responde a la mayoría de las preguntas de una vez.

Para reportar un error, adjunta el archivo de soporte: **Información → Estado del sistema → Diagnóstico → Descargar archivo de soporte** (o `support` en la consola). Incluye la versión, `diag`, `stats`, los ajustes y el registro reciente, sin ninguna contraseña ([Diagnóstico](diagnostics.md)).

## Preguntas frecuentes

??? question "¿Qué redes DMR admite?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) y reflectores XLX:
    todas hablan el mismo protocolo Homebrew. BrandMeister es la más probada en el aire hasta
    ahora; los informes de las demás redes son muy bienvenidos. Consulta [Redes](networks.md).

??? question "¿Es el firmware oficial?"
    No. Es una edición de la comunidad construida sobre el trabajo de PD2EMC y PD8JO, que no son
    responsables de ella. Los problemas de esta edición van a nuestros issues, no a ellos.

??? question "¿Cómo abro el panel web sin saber la dirección IP?"
    Pulsa la perilla → *Web page (QR code)* y apunta la cámara del teléfono a la pantalla. La dirección
    también está en la página Status (gira la perilla) y en `http://<hostname>.local/`.

??? question "La pantalla está oscura al encender"
    Gira o pulsa la perilla: la pantalla puede estar apagada (menú → *Screen off*) o dormida (*Screen timeout*).
    Las versiones anteriores a la actualización de la perilla también podían quedarse oscuras tras un arranque
    en frío hasta el siguiente ciclo de encendido: actualiza el firmware. Si la pantalla se pone negra
    mientras el hotspot sigue funcionando, ver [Solución de problemas](troubleshooting.md) (corregido
    en la v2026.12.07.3).

??? question "¿Cómo actualizo el firmware?"
    Desde el propio hotspot, sin ordenador: pulsa la perilla → *Firmware update*, o la página web
    *Firmware*, o `update install` en la consola. Ver [Actualización](update.md).

??? question "¿Puede la página web estar en mi idioma?"
    Sí: inglés, español, portugués, italiano, francés, japonés, neerlandés y chino simplificado. Usa el selector de arriba a la derecha de
    cada página; por defecto sigue el idioma del navegador.

??? question "¿Cómo cambio entre el Wi-Fi de casa y el del teléfono?"
    Guarda ambos (web *WiFi Config*, `wifi add` en la consola o el instalador). En la calle el hotspot
    encuentra solo la que esté al alcance; para forzar una, pulsa la perilla → *Wi-Fi networks* y pulsa la
    red.

??? question "¿Funcionará con mi radio?"
    Con cualquier radio DMR (Tier II). Programa un canal símplex con la frecuencia del hotspot, el
    mismo color code y **time slot 2**.

??? question "¿Símplex o dúplex? ¿Qué time slot?"
    Las placas compatibles son símplex (MMDVM_HS con un ADF7021), así que el hotspot trabaja en el
    time slot 2.

??? question "¿Y D-Star, YSF, P25 y NXDN?"
    YSF (System Fusion), D-Star, P25 y NXDN funcionan: elige uno como modo activo en la pantalla, la
    página web o la consola, y escoge un reflector o talkgroup (ver [YSF](networks.md#ysf-system-fusion),
    [D-Star](networks.md#d-star), [P25](networks.md#p25) y [NXDN](networks.md#nxdn)). Hay un modo activo
    a la vez y cambiar no requiere reiniciar.
    La parte de red de los cuatro modos se probó; las llamadas desde una radio YSF, D-Star, P25 o NXDN
    todavía no se han probado en el aire, así que tus reportes son bienvenidos.

??? question "¿Cómo cambio los talkgroups sin la radio?"
    En la pantalla (página TALKGROUPS), en la página web, o con `tg 91` en la consola. Para soltar
    todo: pulsa la perilla → *Disconnect TG (4000)*. Consulta [Talkgroups](talkgroups.md).

??? question "Enlacé un talkgroup y al cabo de un rato se quedó en silencio"
    Los talkgroups dinámicos caducan tras un tiempo sin que transmitas en ellos (la red decide
    cuánto). Vuelve a enlazarlo, o hazlo estático en la página de autogestión de la red.

??? question "¿Puedo volver al firmware de fábrica?"
    Sí: [instalador en línea](web-installer.md) → *Factory firmware*. O mantén los dos instalados y
    cambia con `tools/slot.py` ([Instalación](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "¿Pierdo mis ajustes al actualizar?"
    No, siempre que no elijas *Erase device*. La actualización web (*Firmware*) y
    `write_flash 0x10000 <board>-app.bin` los conservan.

??? question "¿Puede usar el hotspot de mi teléfono?"
    Sí: guárdalo como una de las seis redes Wi-Fi. En un iPhone activa *Maximise Compatibility*
    (2,4 GHz). El hotspot prueba las redes guardadas en orden.

??? question "Tengo dos hotspots con el mismo DMR ID"
    Dale a cada uno un ESSID distinto (`set essid 1`, `set essid 2`); si no, la red desconecta uno
    de ellos.

??? question "¿Qué frecuencia debo usar?"
    Una permitida para hotspots por el plan de bandas de tu país, lejos de las entradas de
    repetidores y de los segmentos de satélite. Pregunta a tu sociedad nacional si tienes dudas.

??? question "¿Cuánto dura la batería?"
    Depende de la batería y del uso. El perfil `balanced` (por defecto) y una pantalla más tenue
    ayudan; consulta [Energía y batería](power.md).

??? question "¿Puedo vender hotspots con este firmware?"
    No sin el consentimiento por escrito de PD2EMC y PD8JO: la licencia es no comercial. Consulta
    [Créditos y licencia](credits.md).

¿Sigues atascado? Consulta [Solución de problemas](troubleshooting.md) y [Diagnóstico](diagnostics.md), y
luego pregunta en [Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
