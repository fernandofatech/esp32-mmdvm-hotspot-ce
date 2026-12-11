# Talkgroups

Con una radio de un solo canal, cambiar de talkgroup significaba marcar 4000 para soltar el anterior y
luego transmitir en el nuevo. Esta edición permite que lo haga el **hotspot**.

## Enlazar un talkgroup

| Dónde | Cómo |
|---|---|
| Pantalla | **Pulsa la perilla** → *Talkgroups* → *Favoritos* (u otra opción, [más abajo](#en-la-pantalla-el-menu-talkgroups)), gira hasta el que quieras, **pulsa** para enlazar |
| Página web | *DMR Mode → Talkgroups*: pulsa **Link** en un favorito, escribe un número o explora la lista |
| Consola | `tg 91` |

El hotspot envía una llamada corta (cerca de un segundo, sin audio) al talkgroup, exactamente como transmitir
en él desde la radio, y la red lo agrega como talkgroup dinámico. Otros en ese talkgroup
pueden ver tu indicativo por un momento.

## En la pantalla: el menú Talkgroups

*Pedido por los usuarios.* **Pulsa la perilla** → *Talkgroups* abre un pequeño menú de elección:

| Opción | Qué hace |
|---|---|
| *Favoritos* | Tus favoritos, como antes: gira y **pulsa** para enlazar |
| *Todos los talkgroups de BrandMeister* | La lista completa de BrandMeister por región: primero tu país (los tres primeros dígitos de tu DMR ID), luego *Mundial* (números por debajo de 1000) y luego todos los demás países. Abre uno, gira hasta el talkgroup y **pulsa** para enlazarlo |
| *Escribir un talkgroup* | Un teclado numérico (hasta 7 dígitos). El nombre aparece cuando el número está en la lista de BrandMeister; **OK** lo enlaza |
| *Llamada privada* | Escribe un indicativo o un DMR ID: mira el [modo llamada privada](#modo-llamada-privada-nuevo) más abajo |
| *Talkgroups estáticos (BM)* | Solo con una clave de API guardada: los talkgroups estáticos del hotspot en BrandMeister o TGIF, mira el [gestor de BrandMeister](#bm-manager) |

**Mantén** la perilla para volver un paso. Girando rápido por una lista larga, la selección avanza cinco filas a la vez.

El hotspot descarga la lista de BrandMeister (unos 45 KB) la primera vez que la abres, la guarda en
memoria y una copia en su flash, así que sigue ahí tras reiniciar; a los siete días se descarga de
nuevo. Sin internet la pantalla lo indica: **pulsa** para reintentar.

| Menú Talkgroups | Todos los talkgroups de BrandMeister | Lista de una región |
|---|---|---|
| ![Menú Talkgroups](../assets/screens/tft-tg-menu.png) | ![Regiones de BrandMeister](../assets/screens/tft-tg-bm-regions.png) | ![Lista de BrandMeister](../assets/screens/tft-tg-bm-list.png) |

En la pantalla el menú dice *Favoritos (3)* (el número es cuántos favoritos guardaste),
*Todos los talkgroups de BrandMeister*, *Escribir un talkgroup* y *Llamada privada*. Las regiones
muestran cuántos talkgroups tiene cada una; dentro de una región la línea de abajo dice
*pulsar: conectar   mantener: volver*.

![Escribir un talkgroup](../assets/screens/tft-tg-type.png){ width="480" }

*Escribir un talkgroup*: gira hasta un dígito y **pulsa** para escribirlo, *del* borra, **OK**
enlaza. El nombre aparece encima del número en cuanto coincide con la lista de BrandMeister (aquí
724, *Brazil Nacional*).

## Modo llamada privada (nuevo)

!!! warning "Aún no probado en el aire"
    *Pedido por los usuarios.* El modo llamada privada es nuevo en la v2026.12.07.3 y todavía no se ha
    probado en el aire. Si lo usas, cuéntanos cómo fue en [Ayuda](help.md).

Llama a una estación en privado desde una radio que solo tiene canales de talkgroup. **Pulsa la
perilla** → *Talkgroups* → *Llamada privada*, escribe el indicativo (o el DMR ID) y elige **OK**: el
hotspot lo busca en radioid.net y muestra el nombre, la ciudad y el ID. **Pulsa** para activarlo,
**mantén** para cancelar.

| Indicativo o DMR ID | PRIV en la pantalla | Cancelar llamada privada |
|---|---|---|
| ![Teclado de llamada privada](../assets/screens/tft-tg-private.png) | ![Marca PRIV](../assets/screens/tft-tg-priv-marker.png) | ![Cancelar llamada privada](../assets/screens/tft-tg-menu-priv.png) |

El teclado dice *Indicativo o DMR ID, OK lo busca*: gira hasta una tecla, **pulsa** para escribirla,
*del* borra, **OK** busca la estación.

Mientras está activo:

- cada llamada de tu radio va a la red como **llamada privada a esa estación**, sea cual sea el
  talkgroup de la radio. Las llamadas a 4000 (desconectar) y 9990 (loro) no cambian;
- la pantalla muestra **PRIV** y el indicativo arriba;
- termina solo tras **10 minutos** sin llamadas de tu radio, o con
  *Cancelar llamada privada …* en el menú de la perilla.

Consola: `private PU2XYZ`, `private 7241234`, `private off`, y `private` para ver el estado.

!!! note
    Tu radio sigue mostrando el talkgroup al que llamó: el hotspot cambia el destino camino de la
    red. La respuesta vuelve como llamada privada a tu propio DMR ID.

## Soltar todos los talkgroups (4000)

| Dónde | Cómo |
|---|---|
| Pantalla | **Pulsa la perilla** → *Disconnect TG (4000)* → **pulsa** |
| Página web | **Disconnect talkgroups (4000)** |
| Consola | `unlink` |

BrandMeister, TGIF y XLX reciben una llamada privada a 4000; FreeDMR, ADN y SystemX una llamada de grupo al
TG 4000, que es lo que espera cada una. Los talkgroups estáticos (definidos en BrandMeister SelfCare o con
opciones RPTO) no se ven afectados.

## Gestor de BrandMeister y de TGIF { #bm-manager }

!!! tip "Pedido por los usuarios"
    Como el BM Manager de Pi-Star y WPSD: ver, añadir y quitar los talkgroups **estáticos** de tu
    hotspot en BrandMeister o TGIF, y soltar los dinámicos, desde el propio hotspot.

!!! warning "Aún no probado en el aire"
    El gestor de BrandMeister y el de TGIF son nuevos y todavía no se han probado en el aire (necesitan
    tu propia clave de API). Si los usas, cuéntanos cómo fue en [Ayuda](help.md).

Los talkgroups estáticos siguen enlazados en la red todo el tiempo, también después de reiniciar,
hasta que los quites. Los dinámicos (enlazados al transmitir) se sueltan al cabo de un rato o con 4000.

El gestor aparece cuando el master DMR es BrandMeister (`*.brandmeister.network`) o TGIF
(`tgif.network`). Usa el ID con el que entra tu hotspot: el DMR ID, o el DMR ID seguido de las dos
cifras del ESSID (`724123401`). La tarjeta de la página web lo muestra.

### La clave de API

Para hacer cambios hace falta una clave personal. El hotspot la guarda en sus ajustes y no la vuelve a
mostrar: la página web y la consola solo dicen si hay una guardada, y no sale en la exportación de la
configuración.

**BrandMeister**

1. Entra en [BrandMeister SelfCare](https://brandmeister.network/).
2. Abre *Profile settings* (tu indicativo, arriba a la derecha) → *API keys* → *Add*.
3. Ponle un nombre, créala y **copia la clave entera** enseguida: es larga y BrandMeister la muestra
   una sola vez.
4. Pégala en el hotspot: *DMR Mode → Gestor de BrandMeister → Clave de API* → **Guardar clave**, o
   `set bmkey <clave>` en la [consola](console.md).

Ver la lista funciona sin clave; añadir, quitar y soltar la necesitan. La clave tiene que ser de la
cuenta dueña del DMR ID del hotspot.

**TGIF**

1. Entra en [TGIF Self Care](https://tgif.network/).
2. Abre *Static Talkgroups & API Tokens*, escribe el ID exacto del hotspot (con el ESSID, como lo
   muestra la tarjeta), una etiqueta si quieres, y crea el token.
3. Cópialo enseguida: TGIF lo muestra una sola vez y solo sirve para ese ID. No es la contraseña del
   hotspot.
4. Pégalo en el hotspot: *DMR Mode → Gestor de TGIF → Clave de API*, o `set tgifkey <token>`.

TGIF pide que los clientes no consulten sin parar: el hotspot lee la lista una vez al abrir la página
y después de cada cambio; **Refresh** la vuelve a leer. TGIF no tiene API para los talkgroups
dinámicos: para ellos usa **Disconnect talkgroups (4000)**. Los timeslots que se ofrecen siguen lo
que informa TGIF (hotspots simplex: TS2), igual que el límite por timeslot.

### En la página web

*DMR Mode*, debajo de *Talkgroups*: los talkgroups estáticos con **✕** para quitar uno, un número y un
timeslot con **Añadir estático** (TS2 por defecto), los talkgroups dinámicos con **Quitar talkgroups
dinámicos** (solo BrandMeister) y **Refresh**. Los problemas se explican en la tarjeta: sin clave,
clave rechazada (401), clave no válida para este ID (403), la red todavía no conoce el hotspot, sin
internet.

!!! note "¿Qué timeslot?"
    Un hotspot simplex trabaja en TS2, así que TS2 viene por defecto. Configuraciones antiguas de
    BrandMeister usaban TS0 para hotspots simplex: si un talkgroup estático no llega en TS2, prueba
    TS0. **Quitar talkgroups dinámicos** limpia TS0, TS1 y TS2.

### En la pantalla

Con una clave guardada para la red actual, **Pulsa la perilla** → *Talkgroups* tiene una opción más,
*Talkgroups estáticos (BM)* (o *(TGIF)*). Lee la lista de la red:

- la primera fila, *+ Hacer estático el TG 91*, hace estático el talkgroup al que estás enlazado
  (TS2). Solo aparece cuando ese talkgroup todavía no es estático;
- gira hasta un talkgroup estático y **pulsa**: *¿Quitarlo de la lista de estáticos?* **Pulsa** para
  quitarlo, **mantén** para cancelar.

La línea bajo la lista muestra *Consultando la red...*, *Hecho* o qué salió mal. La clave se pone en
la página web o en la consola.

### En la consola

| Comando | Qué hace |
|---|---|
| `bm static` | Los talkgroups estáticos (y, en BrandMeister, los dinámicos) del hotspot |
| `bm add <tg> [slot]` | Añade un talkgroup estático (slot 2 si no se indica) |
| `bm del <tg> [slot]` | Quita un talkgroup estático |
| `bm drop` | Suelta los talkgroups dinámicos (BrandMeister) |
| `set bmkey <clave>` · `set tgifkey <token>` | Guarda la clave; la respuesta es solo *saved*. `set bmkey -` la borra |
| `get bmkey` · `get tgifkey` | *set* o *not set* (la clave nunca se imprime) |


## Un talkgroup a la vez

Actívalo con el interruptor de la página web o con `set single 1`. Cuando tu radio llama a otro
talkgroup, la llamada pasa como siempre; cuando sueltas el PTT, el hotspot suelta los demás (4000)
y enlaza de nuevo el nuevo. Siempre terminas solo en el último talkgroup que llamaste.

FreeDMR trae la misma idea integrada: `SINGLE=1` en las [opciones](networks.md#options-rpto).

## Comandos remotos desde tu radio { #remote-commands }

!!! tip "A pedido de los usuarios"
    Como el RemoteCommand de Pi-Star: controla el hotspot desde la radio, útil cuando la pantalla y
    la página web no están a mano.

!!! warning "Aún no probado en el aire"
    Los comandos remotos desde la radio todavía no se han probado en el aire. Si los usas, cuéntanos
    cómo fue en [Ayuda](help.md).

Actívalo con el interruptor **Remote commands from my radio** en la página DMR de la interfaz web,
o con `set rfcmd 1` en la consola (desactivado por defecto). Entonces una **llamada privada** desde
tu radio a uno de estos IDs ejecuta un comando:

| Llamada privada a | Qué ocurre |
|---|---|
| 999001 | Reinicia el hotspot (3 segundos después) |
| 999002 | Carga el siguiente perfil guardado (la pantalla dice *Sin perfiles* si no hay ninguno) |
| 999003 | Vuelve a iniciar sesión en la red DMR |
| 999004 | Envía tu indicativo y la dirección IP del hotspot en CW en la frecuencia del hotspot: escúchala en la radio cuando no hay pantalla |
| 999005 | Activa o desactiva "un talkgroup a la vez" |

Programa en la radio un contacto de llamada privada por comando. Las reglas:

- solo cuentan las llamadas desde **tu propio DMR ID** (el de la configuración del hotspot). Otras
  radios cercanas que llamen al mismo número se ignoran, igual que todo lo que llega de la red;
- la llamada **no se envía a la red**, y no enlaza ni suelta ningún talkgroup;
- la pantalla muestra *COMANDO REMOTO* con lo que se hizo, y el registro una línea `[RFCMD]`.

## SMS y GPS desde tu radio (BrandMeister) { #sms-gps }

Los mensajes de texto y las posiciones GPS de una radio DMR ahora pasan por el hotspot en los dos
sentidos, como en un hotspot Pi-Star: los preámbulos de datos, la cabecera de datos y sus bloques van
a la red, y los mensajes que llegan de la red (un SMS para ti) se transmiten a la radio. El hotspot no
lee el texto; la pantalla muestra *SMS / datos* con el origen y el destino, y el registro una línea
`[DMR] SMS/data`. `stats` y `diag` cuentan las llamadas de datos en los dos sentidos.

**Envía un SMS de prueba.** En BrandMeister, el servicio de SMS **262993** responde mensajes. En la
radio, escribe un mensaje de texto con la palabra `help`, envíalo como mensaje **privado** al ID
262993 en el canal del hotspot (TS2) y espera unos segundos: la respuesta, con la lista de comandos,
vuelve como SMS a la radio. El formato de SMS de la radio debe coincidir con la **Brand** elegida en
BrandMeister SelfCare; si no llega respuesta, prueba el otro formato de SMS de la radio (en AnyTone:
*Motorola*, *Hytera* o *DMR standard*). En el panel de BrandMeister (*Last Heard*) el mensaje aparece
como una llamada de datos de tu ID a 262993.

**GPS a APRS.** Las radios con GPS envían su posición como llamada de datos privada a la pasarela APRS
de BrandMeister, ID **MCC + 999**: las tres primeras cifras son el código de país de tu master de
BrandMeister (310999 en EE. UU., 262999 en Alemania, 724999 en Brasil). En la radio, crea un contacto
privado a ese ID, elígelo como destino del GPS y define un intervalo. En BrandMeister SelfCare, indica
tu indicativo APRS, SSID, icono y **Brand**. Unos minutos después la radio aparece en
[aprs.fi](https://aprs.fi) con ese indicativo.

!!! note "Servicios de BrandMeister"
    262993 y la pasarela APRS son servicios de BrandMeister. En otras redes las llamadas de datos
    pasan por el hotspot igual, pero solo reciben respuesta donde esa red ofrece el servicio.

## Límite de tiempo de transmisión { #tot }

Una transmisión de tu radio más larga que el límite (**180 segundos** por defecto) deja de ir a la red
hasta que sueltes el PTT. Es el `Timeout` de MMDVMHost: una radio con el PTT trabado, o encendida con
la tecla apretada, no bloquea un grupo de conversación ni un reflector para todos. Funciona en todos
los modos (DMR, YSF, D-Star, P25, NXDN, M17 y C4FM > DMR). Cuando ocurre, la pantalla muestra
*Límite de TX* y el registro lo dice; la siguiente transmisión empieza de cero.

Ajústalo en la página web (**Settings → Modem Settings**, tarjeta *RF Settings*, campo *TX time
limit*) o en la consola con `set tot 300`. `set tot 0` lo desactiva. `status` lo muestra (`tot_s`) y
cuántas transmisiones se cortaron desde el arranque (`tot_hits`).

## Favoritos

Hasta 16 talkgroups con nombre, que se muestran en la pantalla TALKGROUPS.

- Página web: **★ Add** junto a un número o a una entrada del catálogo, **✕** para quitar.
- Consola: `fav`, `fav add 91 World-wide`, `fav del 91`.

## El catálogo de BrandMeister

En la página web, abre **Browse BrandMeister talkgroups**: la lista oficial (alrededor de 1.850
talkgroups en 155 países) la carga tu navegador directamente desde
`api.brandmeister.network` (la pantalla tiene su propia copia, mira arriba). Elige un país, o busca por
nombre o número, y luego **Link** o **★**.

!!! note
    Algunos talkgroups regionales no están en la lista pública de BrandMeister. Escribe su número en su lugar.
    Otras redes no tienen lista pública: usa números y favoritos.

Para ver qué talkgroups tienen actividad ahora mismo antes de enlazar uno, gira la perilla hasta la
página **BM AHORA** ([Pantallas](screens.md#bm-live)) o pulsa **Ver** en la tarjeta del panel
*Talkgroups activos (BrandMeister)*: pulsa sobre una fila (o **Enlazar**) para enlazarlo.

## Reflectores XLX

En un reflector XLX, una llamada privada a **4001–4026** selecciona el módulo A–Z y 4000 desconecta;
luego habla en el TG 9, ranura de tiempo 2. `tg 4001` enlaza el módulo A desde el hotspot.
