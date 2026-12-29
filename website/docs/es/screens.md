# Pantallas

El hotspot de bolsillo tiene un interruptor de encendido y una **perilla**: **gírala** para moverte entre las seis
páginas, **púlsala** para abrir el menú, **mantenla pulsada** para volver. Los puntos de la parte inferior indican cuál de las seis páginas se muestra. Todas las imágenes de abajo se tomaron de un dispositivo real con
`tools/screenshot.py`, usando estaciones de ejemplo (`set privacy 1` y `demo`).

## Durante una llamada

![Call](../assets/screens/tft-call.png){ width="480" }

Quién está hablando (indicativo, nombre, ciudad, país y bandera), el talkgroup y la ranura de tiempo, cuánto
lleva la llamada, y una línea en el mapa mundial desde tu hotspot hasta la estación. **TX** arriba
significa que el hotspot está transmitiendo a tu radio.

## En reposo

![Idle](../assets/screens/tft-idle.png){ width="480" }

La última estación escuchada permanece en la pantalla con la hora en que se escuchó.

## Llamadas recientes

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Red

![Network](../assets/screens/tft-network.png){ width="480" }

Estado de la conexión y master, los modos activos, red Wi-Fi, señal y dirección.

## Sistema

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

![Menú Talkgroups](../assets/screens/tft-tg-menu.png){ width="480" }

| Lista | Elección | Enlazado |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Perilla → menú → *Talkgroups* abre un menú de elección: *Favoritos*, *Todos los talkgroups de
BrandMeister* (la lista oficial completa, por región), *Escribir un talkgroup* y *Llamada privada*.
En una lista, gira para moverte y **pulsa** para enlazar; el punto verde marca el talkgroup
enlazado. Para soltarlos todos: menú → *Disconnect TG (4000)*. Cada opción, con imágenes:
[Talkgroups](talkgroups.md#en-la-pantalla-el-menu-talkgroups).

## BrandMeister en vivo { #bm-live }

!!! tip "A pedido de los usuarios"
    La sexta página, **BM AHORA**, muestra qué talkgroups de BrandMeister tienen actividad en este
    momento, como [Hoseline](https://hose.brandmeister.network): número y nombre del talkgroup, quién
    habla (con la bandera del país de su indicativo) e **ya** mientras la llamada está en el aire, o
    hace cuánto terminó la última. Primero las llamadas en curso, después las más recientes; caben seis
    filas en la pantalla.

- **Filtro**: *Mi país* (por defecto) muestra los talkgroups del país de tu ID DMR, según sus tres
  primeras cifras (724 Brasil: 724, 7240, 72411, ...). *Todo BrandMeister* lo muestra todo, también
  los talkgroups mundiales como el 91. Si tu ID DMR no tiene código de país, la página lo muestra todo.
- **Pulsa** la perilla para elegir: la lista deja de moverse, **gira** para moverte y **pulsa** sobre
  una fila para enlazar ese talkgroup (igual que desde el menú Talkgroups). Pulsa sobre la línea
  *Filtro* para cambiar entre *Mi país* y *Todo BrandMeister* (se guarda). **Mantén pulsada** para
  salir sin enlazar.
- La página se queda en pantalla hasta 10 minutos sin tocar la perilla. Una llamada en tu hotspot
  sigue ocupando la pantalla, y la página vuelve después.
- El hotspot se conecta al flujo Last Heard de BrandMeister **solo mientras esta página está en
  pantalla** (o la tarjeta del panel web está en *Ver*, o se ejecuta el comando de consola `hose`) y
  se desconecta unos segundos después de salir, así que nunca compite con tu audio DMR. No se conecta
  mientras la pantalla duerme.
- En otras redes (TGIF, FreeDMR, ...) la página solo dice *Solo BrandMeister*. Si el flujo no
  responde, muestra *Sin datos* y sigue reintentando.
- El panel web tiene la misma lista en la tarjeta **Talkgroups activos (BrandMeister)**: pulsa
  **Ver** (solo se conecta mientras *Ver* está activo y la pestaña visible), elige el filtro y
  **enlaza** un talkgroup.

## Menú de la perilla

| Menú | Durante o después de una llamada |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Elemento | Qué hace |
|---|---|
| Modo: *DMR* | El modo de voz activo: DMR, YSF, D-Star, P25, NXDN o Apagado. Pulsa uno para cambiar al momento, sin reiniciar (ver [Redes](networks.md#ysf-system-fusion)). Solo aparecen los modos que este firmware soporta |
| Reflectores YSF | Solo con YSF como modo activo (sale primero): favoritos, por país, todos por nombre, escribir un número, añadir o quitar el enlazado de favoritos, desenlazar. Con YSF activo se ocultan las opciones de talkgroups |
| Reflectores D-Star | Solo con D-Star como modo activo (sale primero): favoritos, XLX / DCS, XRF, escribir un número XLX y luego girar hasta la letra del módulo y pulsar; añadir o quitar el enlazado de favoritos, desenlazar. Con D-Star activo se ocultan las opciones de talkgroups |
| Talkgroups P25 / Talkgroups NXDN | Solo con P25 o NXDN como modo activo (sale primero): favoritos, todos los talkgroups, escribir un número, añadir o quitar el enlazado de favoritos, desenlazar. El número del reflector es el talkgroup (ver [Redes](networks.md#p25)) |
| Link TG *n* (*indicativo*) | Aparece mientras una estación habla (o acaba de hablar) en un talkgroup al que no estás enlazado: una pulsación lo enlaza. Durante una llamada el menú se abre en este elemento |
| Talkgroups | Favoritos, todos los talkgroups de BrandMeister por región, escribir un número o una llamada privada (ver [Talkgroups](talkgroups.md)) |
| Cancelar llamada privada *indicativo* | Aparece solo mientras el modo llamada privada está activo: lo termina |
| Disconnect TG (4000) | Suelta los talkgroups dinámicos (muestra el enlazado, p. ej. *Disconnect TG 724*) |
| Wi-Fi networks | Tus redes guardadas con su señal; pulsa una para cambiar a ella, o busca una red nueva y escribe su contraseña con la perilla |
| Web page (QR code) | Muestra un código QR: apunta la cámara del teléfono para abrir el panel web |
| Today | Llamadas, tiempo en el aire y talkgroups más activos desde la medianoche |
| Radio setup | Qué programar en tu radio: frecuencia, color code, time slot, ID |
| Profiles | Tus perfiles de red y radio guardados, el activo con un punto verde: pulsa uno para cargarlo y reconectar sin reiniciar; la última fila guarda los ajustes actuales como perfil nuevo. Sin perfiles, explica cómo crear uno (ver [Redes](networks.md#perfiles)) |
| Calibrate | Ajusta la frecuencia del módem según el BER de las transmisiones de tu radio (ver [Calibrate](#calibrate)) |
| Brightness | alto, medio, bajo (se guarda) |
| Screen off | Apaga la retroiluminación; gira o pulsa la perilla para despertarla |
| Screen timeout | nunca, 1, 5, 15 o 30 minutos sin uso (se guarda) |
| Battery saver | Con batería, el brillo *alto* pasa a *medio* (se guarda, activado por defecto) |
| Statistics | Activa o apaga el ping anónimo de uso (por defecto: activo). Apagarlo borra el registro de este hotspot en el servidor. Ver [Telemetría y privacidad](privacy.md) |
| Show on map | Solo con Statistics activo: tu indicativo en el [mapa de la comunidad](map.md), ubicación redondeada a unos 10 km (por defecto: apagado) |
| Rotate screen | Gira la imagen 180° (se guarda) |
| Language | El idioma de la pantalla: English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Cada pulsación pasa al siguiente (se guarda) |
| Send CW ID | Tu indicativo en Morse en la frecuencia del hotspot |
| Firmware update | Busca una versión nueva y la instala (ver [Actualización](update.md)). Dice *Firmware update: vX ready* cuando hay una esperando |
| Credits | La versión, quién hizo el firmware y el homenaje a Gustavo, PU4BLA (ver [Créditos](#creditos)) |
| Restart hotspot | Pulsa dos veces para confirmar |
| Back | Cierra el menú (o mantén pulsada la perilla) |

El menú se desplaza; la barra de la derecha muestra dónde estás. Se abre en el último elemento que usaste y
se cierra solo tras 15 segundos sin uso (las páginas de abajo, tras 60 segundos).

## Idioma de la pantalla

!!! tip "A pedido de los usuarios"
    La pantalla habla inglés, español, portugués, italiano, francés, japonés, neerlandés y chino simplificado. Abre el menú, ve a
    **Language** y pulsa la perilla hasta que el menú aparezca en el idioma que quieres; cambia al
    instante y se mantiene después de reiniciar. La opción siempre termina con *(Language)* en inglés,
    para encontrarla aunque no entiendas lo que dice la pantalla. Por la consola serie: `set lang es`
    (`en`, `es`, `pt`, `it`, `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

Mientras no elijas un idioma, la pantalla sigue el idioma del navegador usado en la primera configuración (la página web se lo indica al hotspot una vez); después de cualquier elección con la perilla o la consola, se queda como la dejaste.

## Pantalla de arranque personalizada

!!! tip "Pedido por los usuarios"
    Pon tu propia imagen o tu indicativo en la pantalla de arranque, directamente desde la interfaz web:
    **Ajustes → Ajustes de hardware**, tarjeta **Pantalla de arranque** (solo placas con pantalla).

| En la página web | En el hotspot |
|---|---|
| ![Tarjeta Pantalla de arranque](../assets/screens/web/bootlogo.png) | ![Pantalla de arranque personalizada](../assets/screens/tft-bootlogo.png) |

- **Imagen**: elige un archivo PNG, JPG, GIF o WebP. Se ajusta a la pantalla sobre un color de fondo
  (tomado de la esquina superior izquierda de la imagen, puedes cambiarlo); *recortar para llenar*
  cubre toda el área.
- **Texto**: un indicativo (hasta 16 caracteres) y una segunda línea opcional más pequeña, con colores
  de texto y de fondo. El texto se hace tan grande como cabe.

La vista previa muestra exactamente lo que mostrará la pantalla, con la franja inferior: la versión y
los créditos de los autores siempre quedan allí. **Guardar en el hotspot** la guarda y el hotspot la
muestra 3 segundos de inmediato y luego en cada arranque. **Volver al predeterminado** la quita
(también `bootlogo reset` en la consola serie).

## Código QR de la página web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Sin teclear ninguna dirección IP: abre el menú, elige *Web page (QR code)* y apunta la cámara del teléfono a la
pantalla. Si el hotspot está en su propio punto de acceso (primera configuración), conéctate antes a su Wi-Fi.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

Las redes guardadas en el hotspot (hasta 6), la que está en uso marcada en verde, y la señal de cada una
al alcance (*not seen* si no se ve). Gira para elegir, **pulsa** para cambiar: el hotspot se conecta a esa
red y muestra el resultado. Si no responde, el hotspot vuelve a probar todas las redes guardadas, como al
encender.

### Conectarse a una red nueva con la perilla

!!! tip "Pedido de los usuarios"
    Añadido en v2026.12.07.1 a pedido de los usuarios: conectarse a una red Wi-Fi nueva solo con la perilla,
    sin teléfono ni computadora.

La última línea de la lista, *Search for networks...*, busca las redes al alcance.

| Redes al alcance | Teclado de la contraseña |
|---|---|
| ![Redes al alcance](../assets/screens/tft-wifi-scan.png) | ![Teclado de la contraseña](../assets/screens/tft-wifi-keyboard.png) |
| **Conectando** | **Contraseña incorrecta** |
| ![Conectando](../assets/screens/tft-wifi-joining.png) | ![Contraseña incorrecta](../assets/screens/tft-wifi-wrong.png) |

1. Pulsa *Search for networks...*. En unos segundos la lista muestra las redes al alcance, de la más
   fuerte a la más débil: la que está en uso (*in use*), las ya guardadas (*saved*), las abiertas
   (*open*), un candado en las que tienen contraseña y la señal en dBm. *Search again*, al final,
   busca otra vez.
2. Pulsa una red. Una guardada se conecta enseguida, una abierta se conecta sin contraseña y en las
   demás se abre un teclado.
3. En el teclado, **gira** para pasar de tecla en tecla (después de la última vuelve a la primera) y
   **pulsa** para escribirla. Fila de abajo: `ABC`/`abc` mayúsculas o minúsculas, `#+=` símbolos,
   `space` espacio, `del` borra el último carácter, `hide`/`show` oculta la contraseña, `OK` conecta.
   Una contraseña de Wi-Fi tiene al menos 8 caracteres.
4. Mientras conecta, la pantalla muestra *Connecting to ...*. Si funciona, la red se **guarda** en un
   espacio libre (en el mismo si ese nombre ya está guardado; con los 6 ocupados, se reemplaza el
   último que no sea el predeterminado ni el que está en uso) y el hotspot sigue con ella, red DMR
   incluida. Si no, el teclado vuelve con *Did not connect: check the password* y lo que escribiste,
   listo para corregir.

**Mantener pulsado** vuelve un paso: teclado, lista de redes, redes guardadas, menú. Las redes se
pueden seguir añadiendo en la página web, en la consola o en el [instalador](web-installer.md).

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

Desde la medianoche local: número de llamadas (y cuántas vinieron de tu radio), tiempo en el aire, la
llamada más larga y los talkgroups más activos. Los mismos datos en la consola: `today`.

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

Todo lo que necesita el canal de tu radio, en letra grande: frecuencia, color code, time slot, un
talkgroup para empezar y tu DMR ID. Útil al programar una radio lejos de casa.

## Calibrate { #calibrate }

!!! tip "A pedido de los usuarios"
    Como la calibración de Pi-Star (MMDVMCal), pero con la perilla y sin ordenador.

!!! warning "Aún no probado en el aire"
    La pantalla Calibrate funciona, pero la calibración por el BER de una radio real todavía no se ha
    probado en el aire. Si la usas, cuéntanos cómo fue en [Ayuda](help.md).

Un módem MMDVM_HS económico suele estar desviado algunos cientos de Hz. El hotspot sigue
decodificando tu radio, pero con errores: audio entrecortado o robótico en la red, `RS FAILED` en
el registro. **Pulsa la perilla** y elige *Calibrar*:

- el número grande de la izquierda es el **ajuste de RX** en Hz; a la derecha, el **BER** (tasa de
  errores de bit) de la transmisión de tu radio, en vivo mientras hablas y guardado después: verde
  por debajo del 1 %, amarillo por debajo del 3 %, rojo por encima;
- **transmite con tu radio** y habla unos segundos. Sirve cualquier talkgroup: mientras esta
  pantalla está abierta no se envía nada a la red;
- **gira** la perilla para mover el ajuste 25 Hz (un giro rápido mueve 100 Hz). El módem recibe el
  valor nuevo en cuanto sueltas el PTT, sin reiniciar (mientras tanto se ve *se aplica al
  terminar...*);
- vuelve a transmitir y compara. Cada transmisión agrega una entrada al historial de abajo (ajuste
  y BER, la más reciente primero);
- **pulsar** guarda el ajuste con el BER más bajo; **mantener** sale y deja los valores anteriores.

El ajuste de TX se mueve lo mismo (*(sigue a RX)* en la pantalla), porque en estos módems RX y TX
usan el mismo cristal. Para calibrar solo RX: `set caltx 0` en la consola. Los ajustes también
están en la página web (*Modem Settings*, *RF Settings*, con el BER de la última llamada) y en la
consola: `calib`, `set rxoffset -150`.

Un buen resultado es un BER por debajo del 1 %. Si nunca baja del 3 %, revisa la distancia, el
color code y la antena antes de ir más allá de unos 2 kHz hacia cualquier lado.

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

Al abrir la página se consulta en GitHub la última versión. Cuando hay una más nueva, pulsa una vez para
armar y otra para instalar; el progreso se ve en la pantalla y el hotspot se reinicia solo. Ver
[Actualización](update.md).

## Créditos

![Créditos](../assets/screens/tft-credits.png){ width="480" }

Menú → *Créditos*: la versión, el firmware original de PD2EMC & PD8JO, el firmware del módem de
CA6JAU, la Community Edition de PU2TQF y el homenaje a Gustavo, PU4BLA (Silent Key 2024). Ver
[En memoria de PU4BLA](in-memory.md).

### Dónde ver la versión

La versión (por ejemplo *v2026.12.07.3*) aparece en letra grande en la pantalla de arranque, abajo
a la izquierda en los menús y listas, en *Créditos*, en el pie de la página web y con `version` en
la consola serie. Indícala cuando reportes un problema.

## Interfaz web

![Dashboard](../assets/screens/web/dashboard.png)

*Panel*: la pantalla del hotspot en vivo con los mismos controles que la perilla, las últimas llamadas y el estado de cada modo y servicio.

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: red, puerto, contraseña (nunca se vuelve a mostrar una vez guardada), master de respaldo, opciones,
y la tarjeta **Talkgroups** con favoritos, el catálogo de BrandMeister, el botón de desconexión y
"un talkgroup a la vez".

### Idiomas

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

La interfaz web habla inglés, español, portugués, italiano, francés, japonés, neerlandés y chino simplificado. Sigue el idioma del
navegador; el selector de arriba a la derecha (EN, ES, PT, IT, FR, JA, NL, ZH) lo cambia, y la elección se
guarda en ese navegador.

### En vivo { #live }

!!! tip "Pedido de los usuarios"
    Una página a pantalla completa que muestra quién habla en un mapamundi. Sirve para una tableta o
    un móvil junto a la radio, una TV en la pared o una transmisión en vivo (OBS).

![En vivo durante una llamada](../assets/screens/web/live-call.png)

Abra `http://<hotspot>/live`, *En vivo* en el menú, o *⛶ Live* en la tarjeta *On Air* del panel.
Durante una llamada:

- una línea sale del país de quien habla y llega a su estación por el camino más corto del globo, y
  el mapa se acerca para mostrar los dos extremos;
- la tarjeta muestra el indicativo con la bandera, nombre, ciudad, estado y país, talkgroup y su
  nombre, slot, duración, la distancia aproximada hasta usted (del centro del país de quien habla a su
  cuadrado del locator, escrita también sobre el arco) y el talker alias cuando la radio lo envía;
- una llamada de su propia radio (*RF*) aparece en verde, y el mapa se acerca a su zona.

Sin nadie hablando, el mapa muestra el mundo centrado en su estación, un punto por cada país de las
últimas estaciones oídas y la lista a la derecha, con el tiempo de transmisión de cada una (⏱). Arriba quedan su indicativo, el cuadrado del
locator, el modo, la red y cuántas llamadas y minutos de audio hubo hoy.

![En vivo en espera](../assets/screens/web/live-idle.png)

**Privacidad:** la página nunca muestra su posición exacta, solo el cuadrado del locator de 4
caracteres (unos 100 × 200 km). Quien habla aparece en el centro de su país. Para ocultar también el
cuadrado, use `?hideme`.

**Ligera:** el mapa, el script y el estilo quedan en la caché del navegador (unos 15 KB comprimidos,
descargados una vez). Después la página solo pide un JSON de menos de 1 KB: cada 1,5 s durante una
llamada, cada 3 s en reposo, y nada con la pestaña oculta. El hotspot arma ese JSON como mucho cada
0,7 s, así que varias pantallas abiertas cuestan lo mismo que una. Las animaciones usan solo lo que el
navegador acelera y se detienen si el sistema tiene *reducir movimiento* activado.

| Dirección | Para qué |
|---|---|
| `/live` | Mapa, tarjeta y lista (TV, tableta) |
| `/live?view=map` | Sin la lista |
| `/live?view=card` | Solo la tarjeta de quien habla, ocupando toda la ventana (fuente de navegador en OBS) |
| `/live?view=card&bg=clear` | Lo mismo con fondo transparente, sobre la cámara |
| `/live?hideme` | Sin su posición en el mapa |

El botón ♫ suena dos pitidos cortos al empezar una llamada (viene apagado; la elección queda guardada
en el navegador). ⛶ pasa a pantalla completa, y la pantalla no se apaga con la página abierta, donde
el navegador lo permite. En vertical, el mapa queda en una franja arriba y la lista abajo. Usa el
mismo login que las demás páginas.

<img src="../../assets/screens/web/live-phone.png" alt="En vivo en el móvil" width="260">

!!! tip "En una transmisión con OBS"
    Agregue una *Fuente de navegador* con `http://<hotspot>/live?view=card&bg=clear`, ancho 1280 y
    alto 320, y póngala en una esquina de la escena. El texto sigue el tamaño de la fuente. Con el
    login de la interfaz activado, entre una vez con el botón *Interactuar* de la fuente.

![Tarjeta para OBS](../assets/screens/web/live-obs.png)

## Tus propias capturas de pantalla

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
