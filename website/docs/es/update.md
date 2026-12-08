# Actualización

El hotspot se actualiza solo desde las [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
de este proyecto: sin computadora y sin archivo que descargar. Necesita internet en su Wi-Fi.

## Canales: estable y beta {#canales-estable-y-beta}

| Canal | Qué recibe | Forma de la versión |
|---|---|---|
| **Estable** (por defecto) | Versiones ya probadas en el aire por más gente. Recomendado para todos. | `v2026.12.08.2` |
| **Beta** | Versiones de prueba con las novedades, publicadas antes de ser estables. Las versiones estables más nuevas también aparecen aquí. | `v2026.12.09.1-beta` |

El canal solo decide qué versión ofrece el hotspot como *la actualización*. Siempre puede instalar
a mano cualquier versión de la lista, de cualquier canal.

Cambie el canal con la perilla (primera fila de la página de actualización), en la página web
(*Canal de actualización*) o en la consola (`update channel beta`). Una compilación beta empieza ya
en el canal beta.

!!! tip "¿Encontró un problema en una beta?"
    Abra un [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) con la versión
    (por ejemplo *v2026.12.09.1-beta*) y lo que pasó. Volver a la estable lleva un minuto (vea abajo).

## Desde la perilla

Menú → **Actualizar firmware**. La página muestra:

- la versión del hotspot y el estado (*Actualizado*, *Actualización disponible: vX*, ...);
- **Canal: Estable / Beta**, la primera fila: pulse para cambiarlo;
- las versiones que GitHub tiene para esta placa, de la más nueva a la más antigua, cada una con
  *estable* o *beta* e *instalada*, *la más nueva* o su fecha.

Gire hasta una versión y pulse: la ayuda cambia a *PULSE OTRA VEZ PARA INSTALAR vX*. Pulse otra
vez. El hotspot se reinicia, descarga la versión justo después de arrancar (cerca de un minuto,
*no lo apague*) y se reinicia otra vez con ella.

## Volver a una versión anterior (rollback) {#rollback}

Elija una versión más antigua en la misma lista (perilla, página web o `update install <versión>`).
Se instala igual que una actualización. Los ajustes se mantienen.

!!! note "Versiones anteriores a v2026.12.08.2"
    No tienen canales ni lista de versiones. Si vuelve a una de ellas, su propia actualización lo
    lleva a la versión **estable** más nueva; para una beta u otra versión use el
    [instalador en línea](web-installer.md) sin borrar.

## Desde la página web

*Menu → System → Firmware*. La tarjeta **ESP32 firmware** muestra la versión, el selector **Canal de
actualización** y la versión más nueva del canal (*Check now* pregunta otra vez a GitHub). *Install
the update and restart* la instala. **Elegir una versión (volver atrás)** lista todas las versiones
con un botón *Install*. La página sigue el progreso y se recarga cuando el hotspot vuelve.

## Desde la consola

```text
update                    # estado: esta compilación, canal, la más nueva del canal
update check              # preguntar a GitHub ahora
update list               # todas las versiones de esta placa, estables y beta
update channel stable     # o: update channel beta
update install            # la versión más nueva del canal
update install v2026.12.07.4   # exactamente esta versión (más nueva o más antigua)
```

## Desde el navegador

El [instalador en línea](web-installer.md) tiene un selector de **Versión**: estable más nueva
(recomendada), beta más nueva, versiones anteriores y la compilación de desarrollo. No borre si
quiere mantener sus ajustes.

## ¿Qué versión tengo?

La versión (por ejemplo *v2026.12.08.2*) aparece en letra grande cada vez que el hotspot arranca,
abajo a la izquierda en los menús de la perilla, en *Menú → Créditos*, al pie de todas las páginas
web y con `version` en la consola serie. Indíquela cuando informe un problema.

## Qué pasa, y qué es seguro

- **Primero se reinicia.** HTTPS necesita memoria interna que un hotspot encendido hace horas ya no
  tiene en un solo bloque (era el error *Download failed (HTTP -5)*). Por eso guarda el pedido, se
  reinicia y descarga justo después de arrancar, antes de que la red DMR y el módem ocupen esa
  memoria. Luego se reinicia en la versión nueva.
- El firmware se escribe en el **otro** slot; el que está funcionando no se toca hasta que el nuevo
  está completo y verificado. Una descarga que falla no cambia nada: el hotspot arranca normalmente
  con la versión que tenía y muestra el motivo.
- Un archivo para otra placa se rechaza antes de escribir nada (*Wrong firmware*).
- Los ajustes (Wi-Fi, indicativo, red, favoritos) se mantienen.

!!! warning "Dual boot con el firmware de fábrica"
    Si mantiene el firmware del vendedor en el primer slot y usa este en el segundo
    ([Instalación → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), una
    actualización escribe en el primer slot y **reemplaza el firmware de fábrica**. Guarde la copia
    completa (`read_flash 0 ALL`).

## Números de versión

`vAÑO.MES.DÍA.N`: la fecha de la release y su número ese día. Una beta añade `-beta` (`-beta.2`
para una segunda). El mismo número sin `-beta` es más nuevo que la beta: la beta pasó a estable.

## Otras formas

- **Instalador en el navegador:** instale otra vez y elija *no* borrar: los ajustes se mantienen.
- **Archivos de la release:** `esptool write_flash 0x10000 <placa>-app.bin`.
