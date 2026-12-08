# Redes

Todas las redes de abajo hablan el mismo protocolo **Homebrew (MMDVM)**, así que el hotspot se conecta a
todas de la misma manera: solo cambian el host, el puerto, la contraseña y las opciones. En la página web
(*DMR Mode → DMR Network*) elige un master de la lista y el puerto y la contraseña pública se completan
por ti.

| Red | Puerto | Contraseña | Opciones (RPTO) | Notas |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personal: *SelfCare → Hotspot Security* | No se usan: define los talkgroups estáticos en SelfCare | Elige el master de tu país (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personal: *tgif.network → User Security* | No se usan | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italia: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Las opciones están totalmente soportadas. |
| **ADN Systems** | 62031 | `passw0rd` | Misma sintaxis que FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Los masters se indican como direcciones IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Reflectores XLX** | **62030** | Cualquiera (`passw0rd`) | No se usan | Elige *Reflector XLX* en la lista y luego el reflector y el módulo: ver [Reflectores XLX](#xlx). |

Los talkgroups estáticos de BrandMeister y TGIF también se pueden gestionar desde el hotspot, con una
clave de API: mira el [gestor de BrandMeister](talkgroups.md#bm-manager).

Fuentes: la [lista de hosts DMR de Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), los sitios
web de las redes y el código fuente de [DMRGateway](https://github.com/g4klx/DMRGateway). Los hosts cambian: si un
master deja de responder, consulta la página de la propia red.

## Reflectores XLX { #xlx }

!!! tip "A pedido de los usuarios"
    Un reflector XLX puede ser la red DMR del hotspot: elige el reflector en la lista XLX y un módulo
    (de la A a la Z), sin buscar ninguna dirección. Tu master de BrandMeister (u otro), la contraseña y
    las opciones quedan guardados y vuelven cuando eliges un master otra vez.

!!! warning "Probado en parte en el aire"
    Hecho a partir del código fuente del reflector XLX (xlxd) y de la forma en que DMRGateway (Pi-Star,
    WPSD) habla con él. El login, el enlace del módulo y la vuelta a BrandMeister se probaron en un
    reflector real (XLX062, módulo D). El audio en los dos sentidos todavía no se ha comprobado: los
    reportes son bienvenidos.

Cómo funciona:

* El hotspot inicia sesión en el reflector por UDP **62030** con tu **DMR ID** (los reflectores XLX solo
  aceptan los ID que conocen, por eso se omite el sufijo ESSID). La contraseña no se comprueba; se
  envía `passw0rd`.
* Después de cada inicio de sesión (también tras una reconexión) enlaza el módulo con una **llamada
  privada** corta en TS2: 4001 para el módulo A, 4002 para el B, hasta 4026 para el Z. Al cambiar de
  módulo envía primero 4000 y luego el nuevo.
* El audio del reflector llega a tu radio como **llamada de grupo al TG 6 en TS2** (el reflector envía
  el TG 9; el hotspot se lo entrega a la radio como TG 6, igual que Pi-Star). Todo lo que transmitas
  como llamada de grupo en TS2 va al módulo enlazado.
* La pantalla muestra el reflector y el módulo (`XLX950 D`) en lugar del talkgroup.

Paso a paso:

1. Programa un canal en tu radio: frecuencia del hotspot, código de color del hotspot, **TS2**,
   contacto **TG 6** (llamada de grupo) y el TG 6 en la lista de grupos de recepción. Opcional:
   contactos de llamada privada 4001 a 4026 para cambiar de módulo desde la radio, y 4000 para
   desenlazar.
2. Web: **DMR Mode → DMR Network → Server**, elige **Reflector XLX (elegir abajo)** al final de la
   lista.
3. Escribe el número del reflector en *Reflector XLX* (por ejemplo `950`) o elígelo de las sugerencias:
   debajo aparecen el nombre o el país y el módulo de arranque del reflector. Elige el **módulo**.
4. **Enlazar ahora (sin reiniciar)** conecta al momento. **Guardar** lo guarda para el próximo arranque (y
   reinicia).
5. Transmite en el TG 6. El registro muestra `Connected to XLX950` y `linking module D`.

En la pantalla del hotspot: pulsa la perilla → **Talkgroups**. Con XLX como red, este menú ofrece
*Reflectores XLX* (la lista), *Escribir un número XLX*, *Módulo* (gira para elegir de la A a la Z, pulsa
para enlazar) y *Desenlazar*.

Consola: `xlx` (estado), `xlx list [texto]`, `xlx link 950 D`, `xlx module E`, `xlx off` (vuelve al
master).

Desde la radio: una llamada privada a 4001 hasta 4026 enlaza ese módulo cuando no hay ninguno enlazado
(envía antes 4000 para cambiar), y una llamada privada a 4000 desenlaza.

La lista de reflectores (unos 900) se descarga cuando hace falta desde
[pistar.uk XLXHosts.txt](https://www.pistar.uk/downloads/XLXHosts.txt) (número, dirección, módulo de
arranque), con el [registro XLX](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) como respaldo, y los
nombres y países de la lista de reflectores del registro. Se guarda 7 días. La dirección del reflector
elegido también se guarda, así el hotspot se conecta al arrancar sin la lista.

Los perfiles también guardan la elección XLX: un perfil guardado estando en XLX carga el mismo
reflector y módulo.

| Problema | Causa habitual |
|---|---|
| *Waiting for the XLX list* (esperando la lista XLX) | Todavía no hay internet, o los servidores de la lista no respondieron: el hotspot sigue intentando |
| Sin respuesta al login | El reflector está caído o no tiene DMR, o tu DMR ID aún no está en su base de datos (los ID nuevos tardan un día) |
| Conectado, pero no se oye nada | El módulo está en silencio, o la radio no está en TG 6 / TS2 (revisa la lista de grupos de recepción) |

## Master de respaldo

*Fallback server* recibe un segundo master **de la misma red**. Cuando los reintentos de inicio de sesión
en el primero fallan, el hotspot pasa al segundo y lo registra. Déjalo vacío para quedarte en uno solo.

## Opciones (RPTO) { #options-rpto }

El campo *Options* se envía después del inicio de sesión, exactamente como lo escribes (como máximo 255 caracteres). Así
FreeDMR, ADN, DMR+ y SystemX definen talkgroups estáticos, el reflector por defecto, el idioma de
los anuncios de voz y más. BrandMeister y TGIF lo ignoran.

Ejemplo para FreeDMR, TG 91 estático en la ranura 2, un solo talkgroup a la vez, temporizador de 10 minutos:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemas de inicio de sesión { #login-problems }

Cuando el master rechaza al hotspot responde *NAK*; la consola (`diag`) y el registro indican en qué
paso y qué suele significar:

| Rechazado en | Causa habitual |
|---|---|
| Login | El DMR ID (o ID + ESSID) no es conocido o no está permitido en esta red |
| Password | Contraseña del hotspot incorrecta. BrandMeister y TGIF usan la personal de su página de self-care, no la contraseña de tu cuenta |
| Configuration | Este ID ya está conectado desde otro hotspot: dale a cada hotspot su propio ESSID |
| Running | El master cerró la sesión: a menudo el mismo ID inició sesión en otro lugar |
| No answer | El host es incorrecto, está caído o tu internet lo bloquea: no es un problema de contraseña |

## Perfiles

!!! tip "A pedido de los usuarios"
    Un hotspot de bolsillo cambia de lugar: casa, el radioclub, un viaje. Los **perfiles** guardan los
    ajustes de red y de radio de cada lugar y los cambian todos a la vez, como el gestor de perfiles de WPSD.

Un perfil guarda exactamente los ajustes de red y de radio: el origen DMR (red o relé ESP-NOW), master y
master de respaldo, puerto, contraseña, opciones (RPTO), el sufijo del ID del hotspot (ESSID),
frecuencia de RX y TX, color code, potencia RF, los talkgroups favoritos, *un talkgroup a la vez* y el
talkgroup enlazado desde el hotspot cuando lo guardaste. Las redes Wi-Fi, el acceso web, la pantalla, el
idioma y los servicios (Telegram, MQTT, DAPNET...) **no** forman parte de un perfil: siguen como están.

Hasta **5 perfiles**, cada uno con un nombre de hasta 16 caracteres.

- **Página web**: *DMR Mode*, tarjeta **Perfiles**. Elige un número, escribe un nombre y guarda los
  ajustes actuales; cada perfil guardado muestra su red, servidor, frecuencia, color code y talkgroup,
  con *Cargar*, *Renombrar* y *Borrar*. La contraseña nunca se muestra: la página solo sabe que hay una guardada.
- **En el hotspot**: pulsa la perilla, **Profiles**. El perfil activo tiene un punto verde; pulsa uno
  para cargarlo. La última fila, *Guardar lo actual como perfil nuevo*, guarda los ajustes en uso como *Profile N*.
- **Consola**: `profile list`, `profile save 2 Club`, `profile load 2`, `profile rename 2 Club`,
  `profile del 2` (ver [Consola](console.md)).

Cargar un perfil aplica sus ajustes, los guarda como los actuales y vuelve a entrar en su red **sin
reiniciar**: el hotspot cierra la sesión con el master anterior, entra en el nuevo, envía la nueva
frecuencia y el color code al módem y, tras el login, enlaza el talkgroup del perfil. Solo un perfil que
cambia entre una red y el relé ESP-NOW reinicia el hotspot.

Los perfiles se guardan en la flash interna (`/profiles/<n>.json`, sin la contraseña) y sus contraseñas
en la memoria de ajustes (NVS), como los ajustes principales. **No** forman parte de *Export
configuration* ni de las instantáneas de configuración: tras *Reset all settings* los archivos se quedan,
pero sus contraseñas no, y al cargar uno se mantiene la contraseña en uso (vuelve a guardarlo con la correcta).
## Informe de posición APRS

!!! tip "Pedido por los usuarios"
    Como en Pi-Star, el hotspot puede aparecer en el mapa APRS (aprs.fi y otros).

En la interfaz web: **Mensajería → Posición APRS**. Desactivado por defecto.

| Ajuste | Por defecto | Notas |
|---|---|---|
| Activar | No | |
| SSID | 10 | Se envía como `INDICATIVO-10`; 0 significa sin SSID |
| Intervalo | 30 min | Mínimo 10 min |
| Símbolo | `/r` | Tabla y código, dos caracteres |
| Comentario | `ESP32 MMDVM Hotspot <frecuencia> MHz CC<código de color>` | Hasta 60 caracteres |
| Latitud, longitud | La ubicación de Configuración del hotspot | Grados decimales. *Usar la ubicación de este teléfono* las completa desde el navegador |

El hotspot se conecta a `rotate.aprs2.net:14580`, entra con tu indicativo y el passcode estándar de
APRS-IS (calculado a partir del indicativo, no hay que escribir nada), envía un informe de posición y
se desconecta. El primero sale un minuto después del arranque, o enseguida al activar la opción, y
luego uno por intervalo. Corre en su propia tarea de fondo, así que un servidor lento nunca afecta al
audio DMR. Cada informe queda en el registro (`[APRS]`). Consola: `aprs` muestra el estado y el último
resultado, `aprs now` envía uno al momento.

!!! note "Solo internet"
    Esto solo informa la posición a la red APRS-IS por internet. El hotspot no transmite APRS por RF
    y no se envía nada por DMR.

*Usar la ubicación de este teléfono* necesita un navegador que dé la ubicación a la página. La
mayoría solo lo hace en páginas seguras (https) y la página del hotspot es http, así que quizá tengas
que escribir las coordenadas (cualquier app de mapas las muestra).
## YSF (System Fusion)

!!! tip "A pedido de los usuarios"
    El hotspot también habla **Yaesu System Fusion (C4FM)** a través de reflectores YSF. Hay un modo
    activo a la vez: DMR o YSF. Cambiar tarda un segundo y no requiere reiniciar.

!!! warning "Aún no probado en el aire"
    La parte de red se probó (lista de reflectores, enlace, llamadas del reflector a la radio), pero las
    llamadas desde una radio YSF todavía no se han probado en el aire. Si lo usas, cuéntanos cómo fue en
    [Ayuda](help.md).

**Elegir el modo.** En la pantalla: pulsa la perilla → *Modo* → *YSF*. En la página web: el selector
*Modo activo* del panel, o *Modo YSF → Activar el modo YSF*. En la consola: `mode ysf` (y `mode dmr`
para volver). La elección se mantiene tras reiniciar. El hotspot no recorre los modos por sí solo:
funciona el modo activo.

**Elegir el reflector.** La lista de reflectores YSF (la
[lista de hosts YSF de Pi-Star](https://www.pistar.uk/downloads/YSF_Hosts.txt)) se descarga la primera
vez que la abres y se guarda una semana.

* Pantalla: pulsa la perilla → *Reflectores YSF*: favoritos, por país, todos por nombre, o escribe el
  número del reflector. *Añadir a favoritos* guarda el enlazado en tu lista.
* Página web: *Modo YSF → Reflector*: busca por nombre, descripción o número, filtra por país, marca
  favoritos con la estrella, o escribe un host y un puerto que no estén en la lista.
* Consola: `ysf link 21080`, `ysf link <nombre>`, `ysf link host:puerto`, `ysf unlink`, `ysf find <texto>`.

El reflector guardado se enlaza de nuevo en cada arranque (ajuste *Conectar el reflector guardado al
iniciar*).

**La radio.** Programa un canal C4FM en la frecuencia del hotspot, modo digital *DN* o *VW*, sin DG-ID
(o 00). La pantalla muestra quién habla, el reflector y si la llamada viene de tu radio (RF) o del
reflector (NET); el nombre sale de RadioID por indicativo, cuando la estación tiene uno.

**Ajustes** (*Modo YSF → Ajustes YSF*): sufijo del indicativo (se envía como *INDICATIVO-SUFIJO*, déjalo
vacío salvo que el reflector lo pida), tiempo de espera, nivel de TX (0 = el global) y desviación baja.

No soportado: comandos Wires-X desde la radio (el reflector se elige en el hotspot). Para usar una
radio C4FM en talkgroups DMR, ver [Radio C4FM en talkgroups DMR](crossmode.md).

### Salas FCS { #fcs-rooms }

!!! tip "A pedido de los usuarios"
    FCS es la otra red de reflectores de System Fusion, junto a YSF. En modo YSF el hotspot enlaza
    **o bien** un reflector YSF **o bien** una sala FCS, uno a la vez. Enlazar uno desenlaza el otro.

Una sala se escribe *FCSsss-rr*: servidor *sss* y sala *rr*, por ejemplo *FCS004-50* (número `00450`).
Cada servidor responde en `fcssss.xreflector.net`, puerto UDP 62500. El protocolo sigue a YSFGateway de
G4KLX: el hotspot envía un *PING* con los seis primeros caracteres de tu indicativo cada 0,8 s, envía
tus frecuencias, el locator (a partir de la latitud y longitud del hotspot) y el DMR ID cuando la sala
responde, y *CLOSE* cuando desenlazas. El sufijo del indicativo de los ajustes YSF no se usa en FCS.

Los nombres de las salas vienen de la
[lista de hosts FCS de Pi-Star](https://www.pistar.uk/downloads/FCS_Hosts.txt) (la lista de
xreflector.net), que se descarga la primera vez que abres las salas FCS y se guarda una semana. Las
salas sin nombre (*nn*) no aparecen en la lista, pero se pueden enlazar por número. Si la lista no se
puede descargar se usa la lista de servidores incluida: cualquier sala se puede escribir igual.

* Pantalla: pulsa la perilla → *Reflectores YSF* → *Salas FCS*: salas favoritas, *Escribir una sala*
  (`00450`), o un servidor y luego una de sus salas. *Añadir a favoritos* en la página YSF guarda la
  sala enlazada en tus salas favoritas.
* Página web: *Modo YSF → Salas FCS*: escribe un número de sala, o busca por nombre o número, filtra por
  servidor, marca favoritas con la estrella.
* Consola: `ysf fcs 00450` (también `FCS00450` o `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <texto>`, `ysf fcs fav [<sala>]`; `ysf unlink` sale de la sala.

!!! warning "Probado en parte en el aire"
    El enlace FCS sigue el código fuente de YSFGateway. La lista de salas (unas 1400) y el enlace se
    probaron en salas reales (FCS001-00, -01 y -06 respondieron a cada consulta). No pasó voz durante la
    prueba, así que el audio todavía está por confirmar: si lo pruebas, cuéntanos cómo fue en
    [Ayuda](help.md).

## D-Star { #d-star }

!!! tip "A pedido de los usuarios"
    El hotspot también habla **D-Star** por reflectores DCS, XLX y XRF. Hay un modo activo a la vez:
    DMR, YSF o D-Star. Cambiar lleva un segundo y no requiere reiniciar.

!!! warning "Aún no probado en el aire"
    La parte de red se probó (enlaces DCS y XRF, llamadas del reflector), pero las llamadas desde una
    radio D-Star, los comandos UR y la prueba de eco todavía no se han probado en el aire. Si los usas,
    cuéntanos cómo fue en [Ayuda](help.md).

**Elegir el modo.** En la pantalla: pulsa la perilla → *Modo* → *D-STAR*. En la página web: el
selector *Modo activo* del panel, o *Modo D-Star → Hacer de D-Star el modo activo*. En la consola:
`mode dstar`. La elección se conserva tras reiniciar.

**Reflectores soportados.**

| Tipo | Protocolo | Ejemplo |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | no soportado |

Los reflectores REF (DPlus) solo aceptan gateways registrados en la red D-Star, así que el hotspot no
puede enlazarlos. La mayoría también se alcanza por un reflector XLX o DCS: usa ese. Las listas de
reflectores ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) y
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), de Pi-Star) se descargan la primera vez que
las abres y se guardan una semana.

* Pantalla: pulsa la perilla → *Reflectores D-Star*: favoritos, XLX / DCS, XRF, o escribe un número
  XLX; luego gira hasta la letra del módulo y pulsa para enlazar. *Añadir a favoritos* guarda el
  reflector y el módulo enlazados en tu lista.
* Página web: *Modo D-Star → Reflector*: busca por nombre o host, filtra por tipo, marca favoritos con
  la estrella o escribe un nombre. Los botones *Enlazar* usan el módulo elegido arriba.
* Consola: `dstar link XLX123 B`, `dstar unlink`, `dstar find <texto>`, `dstar fav XLX123 B`.

El reflector guardado se enlaza de nuevo en cada inicio (ajuste *Conectar el reflector guardado al
iniciar*).

**La radio.** Programa un canal D-Star (modo DR) en la frecuencia del hotspot:

| Campo | Valor |
|---|---|
| MY | tu indicativo |
| RPT1 | el indicativo del hotspot con la letra del módulo en la 8.ª posición, por ejemplo `PA1ABC B` |
| RPT2 | el indicativo del hotspot con `G` en la 8.ª posición, por ejemplo `PA1ABC G` |
| UR | `CQCQCQ` para hablar en el reflector |

La letra del módulo es la de *Ajustes D-Star* (B por defecto). El hotspot acepta cualquier RPT1 y
RPT2, pero con estos valores la radio se comporta como con Pi-Star.

**Comandos desde la radio (campo UR).** Pon el comando en UR, transmite un segundo y suelta. El hotspot
lo ejecuta, nunca lo envía al reflector, y responde con una transmisión corta cuyo texto muestra el
resultado en la radio:

| UR | Hace |
|---|---|
| `XLX123BL` | enlaza XLX123 módulo B (reflector, módulo, `L`); también `DCS001CL`, `XRF012AL` |
| `       U` | desenlaza (7 espacios y luego `U`) |
| `       I` | dice qué reflector está enlazado |
| `       E` | prueba de eco: lo que dices se reproduce al soltar |

Vuelve a poner `CQCQCQ` en UR para hablar. Las respuestas se pueden apagar en *Ajustes D-Star*.

**La pantalla** muestra quién habla, el nombre (de RadioID por indicativo, cuando la estación lo tiene),
el reflector y el módulo, si la llamada viene de tu radio (RF) o del reflector (NET), y el texto que
envía la radio (datos lentos).

**Ajustes** (*Modo D-Star → Ajustes D-Star*): módulo del hotspot, sufijo de las respuestas del hotspot,
responder por radio tras comandos UR, nivel de TX (0 = el global) y *Conectar el reflector guardado al
iniciar*.

No soportado: reflectores REF (DPlus), enrutamiento por indicativo vía ircDDB (UR = un indicativo),
GPS / DPRS y datos rápidos.

## P25

!!! tip "A pedido de los usuarios"
    El hotspot también habla **APCO P25 (fase 1)** a través de reflectores P25. Es un modo activo más,
    como YSF: cambiar tarda un segundo y no requiere reiniciar.

!!! warning "Aún no probado en el aire"
    Las llamadas de la red a la radio se probaron, pero las llamadas desde una radio P25 todavía no se
    han probado en el aire. Si lo usas, cuéntanos cómo fue en [Ayuda](help.md).

**Elegir el modo.** En la pantalla: pulsa el mando → *Modo* → *P25*. En la página web: *P25 Mode →
Hacer de P25 el modo activo*. En la consola: `mode p25` (y `mode dmr` para volver).

**Elegir el talkgroup.** En P25 el número del reflector es el talkgroup (por ejemplo 10200). La lista de
reflectores (la [lista de hosts P25 de Pi-Star](https://www.pistar.uk/downloads/P25_Hosts.txt)) se
descarga cuando arranca el modo y se guarda una semana.

* Pantalla: pulsa el mando → *Talkgroups P25*: favoritos, todos, o escribe el número. *Añadir a
  favoritos* guarda el enlazado en tu lista.
* Página web: *P25 Mode → Talkgroup*: busca por número o host, marca tus favoritos con la estrella, o
  escribe un número, host y puerto que no estén en la lista.
* Consola: `p25 link 10200`, `p25 link 12345 host:puerto`, `p25 unlink`, `p25 find <texto>`, `p25 fav`.
* Radio: con *Seguir el talkgroup de la radio* activado (por defecto), una llamada a otro talkgroup de
  la lista enlaza ese, como hace P25Gateway. El TG 9999 desenlaza.

Las llamadas de tu radio siempre van al talkgroup enlazado. El talkgroup guardado se enlaza de nuevo
en cada arranque (ajuste *Enlazar el talkgroup guardado al iniciar*).

**La radio.** Programa un canal P25 convencional en la frecuencia del hotspot con NAC 293 y el talkgroup
del reflector. Tu ID de radio es tu ID DMR: la pantalla muestra quién habla con el nombre de RadioID.

**Ajustes** (*P25 Mode → Ajustes P25*): NAC (3 dígitos hexadecimales; F7E acepta cualquier NAC), tiempo
de espera, nivel de TX (0 = el global), enlazar al iniciar y seguir la radio. Consola: `p25 nac 293`,
`p25 follow off`.

No soportado: fase 2 (TDMA), trunking y datos (TSDU, PDU).

## NXDN

!!! tip "A pedido de los usuarios"
    El hotspot también habla **NXDN** (Kenwood NXDN, Icom IDAS) a través de reflectores NXDN. Es un modo
    activo más, como YSF: cambiar tarda un segundo y no requiere reiniciar.

!!! warning "Aún no probado en el aire"
    Las llamadas de la red a la radio se probaron, pero las llamadas desde una radio NXDN todavía no se
    han probado en el aire. Si lo usas, cuéntanos cómo fue en [Ayuda](help.md).

**Elegir el modo.** En la pantalla: pulsa el mando → *Modo* → *NXDN*. En la página web: *NXDN Mode →
Hacer de NXDN el modo activo*. En la consola: `mode nxdn`.

**Elegir el talkgroup.** Como en P25, el número del reflector es el talkgroup (por ejemplo 65000). La
lista (la [lista de hosts NXDN de Pi-Star](https://www.pistar.uk/downloads/NXDN_Hosts.txt)) se descarga
cuando arranca el modo y se guarda una semana. La pantalla (*Talkgroups NXDN*), la página web (*NXDN
Mode → Talkgroup*) y la consola (`nxdn link 65000`, `nxdn unlink`, `nxdn find <texto>`, `nxdn fav`)
funcionan como en P25, y también *Seguir el talkgroup de la radio* (el TG 9999 desenlaza).

**La radio.** Programa un canal NXDN convencional en la frecuencia del hotspot: NXDN 4800 (6,25 kHz),
RAN 1, llamada de grupo al talkgroup del reflector. Tu ID NXDN viene de RadioID: la pantalla muestra
quién habla con el indicativo de la base NXDN de RadioID.

**Ajustes** (*NXDN Mode → Ajustes NXDN*): RAN (de 0 a 63), tiempo de espera, nivel de TX, enlazar al
iniciar y seguir la radio. Consola: `nxdn ran 1`.

No soportado: NXDN 9600 (12,5 kHz), trunking y llamadas de datos.
