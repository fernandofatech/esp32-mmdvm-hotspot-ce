---
description: "D-STAR en el ESP32 MMDVM Hotspot CE: historia, radios Icom y Kenwood compatibles, reflectores XLX, DCS y XRF, comandos UR, y paso a paso para el hotspot y para radios Icom en modo DR."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-es.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajustes rápidos</p>
<div class="ce-quick__item"><span>Frecuencia</span><strong>434.000 MHz</strong><small>simplex, valor de fábrica del hotspot</small></div>
<div class="ce-quick__item"><span>Acceso de la radio</span><strong>RPT1 · RPT2</strong><small>tu indicativo + B, tu indicativo + G</small></div>
<div class="ce-quick__item"><span>Tu identidad</span><strong>Indicativo</strong><small>el de Hotspot Config</small></div>
<div class="ce-quick__item"><span>Dónde hablar</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ para hablar</small></div>
</div>

## Qué es { #what-it-is }

D-STAR (Digital Smart Technologies for Amateur Radio) es un estándar de voz y datos digitales hecho para
la radioafición. La voz es digital (modo DV, GMSK a 4800 bit/s) con el códec **AMBE** de DVSI.

**Historia.** La Japan Amateur Radio League (JARL) empezó la investigación en 1998, con fondos del
Ministerio de Correos y Telecomunicaciones de Japón, y publicó el estándar en 2001. Es un protocolo
abierto: cualquiera puede fabricar radios para él. Icom sacó la primera radio D-STAR, la IC-2200H, en
2004 y todavía fabrica la mayoría. Los repetidores se enlazaban entre sí por reflectores (REF, con el
protocolo DPlus), a los que luego se sumaron DCS, XRF (DExtra) y **XLX**, el reflector de LX3JL y LX1IQ
que también lleva DMR, YSF y otros modos. Kenwood también fabrica portátiles D-STAR: la TH-D74 y la
TH-D75.

## Compatibilidad { #compatibility }

**Radios.**

| Familia de radios | Ejemplos | Notas |
|---|---|---|
| Portátiles Icom | ID-52A / ID-52A PLUS, ID-50A | Modo DR con la lista de repetidores, o campos de indicativo manuales |
| Móviles y estaciones base Icom | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | El mismo modo DR que las portátiles |
| Kenwood | TH-D75 (y la anterior TH-D74) | Portátiles D-STAR con modo DR; los menús son distintos de los de Icom |
| Otras | modelos Icom más antiguos | Cualquiera que envíe voz D-STAR DV en 70 cm funciona |

**Redes.**

| Tipo de reflector | Protocolo | En este hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Sí, por ejemplo `XLX123 B` |
| DCS | DCS (UDP 30051) | Sí, por ejemplo `DCS001 C` |
| XRF | DExtra (UDP 30001) | Sí, por ejemplo `XRF012 A` |
| REF | DPlus | **No**: REF solo acepta gateways registrados en la red D-STAR. Muchos reflectores REF también se alcanzan a través de un reflector XLX o DCS |

**Qué hace este hotspot en D-STAR**

| Función | Soportada |
|---|---|
| Voz hacia y desde reflectores XLX, DCS, XRF, módulos de la A a la Z | Sí |
| Enlazar y desenlazar desde la radio con comandos UR | Sí (abajo) |
| Prueba de eco y "¿qué reflector?" desde la radio | Sí (`       E`, `       I`) |
| Respuesta corta en la radio después de un comando | Sí (se puede desactivar) |
| Texto de datos lentos de la radio en la pantalla | Sí |
| Reflectores REF (DPlus) | No |
| Enrutamiento por indicativo a través de ircDDB (UR = un indicativo) | No |
| GPS / DPRS y datos rápidos | No |

!!! warning "Todavía no probado en el aire"
    La parte de red se probó (enlaces DCS y XRF, llamadas desde el reflector). Las llamadas desde una
    radio D-STAR, los comandos UR y la prueba de eco todavía no se han probado en el aire. Si los
    pruebas, cuéntanos cómo fue en [Ayuda](../help.md).

## Uso en el hotspot { #using-it-on-the-hotspot }

La identidad en D-STAR es tu **indicativo** (sin número de ID). Es el de *Configuración del hotspot*.

**Elige el modo**

* Pantalla: pulsa la perilla → *Modo: ...* → *D-STAR*.
* Página web: *Modos → Modo D-Star* → *Hacer de D-Star el modo activo*, o el selector *Modo activo*.
* Consola: `mode dstar`.

**Enlaza un reflector**

* Pantalla: pulsa la perilla → *Reflectores D-Star*: *Favoritos*, *XLX / DCS*, *XRF* o *Escribir un
  número XLX*, luego gira hasta la letra del módulo y pulsa. *Añadir a favoritos* lo guarda;
  *Desenlazar* lo quita.
* Página web: *Modo D-Star → Reflector*: elige el módulo arriba, busca, pulsa *Enlazar*.
* Consola: `dstar link XLX123 B`, `dstar unlink`, `dstar find <texto>`, `dstar fav XLX123 B`.

Las listas de reflectores (DCS y XRF, de Pi-Star) se descargan la primera vez y se guardan una semana.
El reflector guardado se vuelve a enlazar en cada arranque.

**Ajustes** (*Modo D-Star → Ajustes D-Star*): el módulo del hotspot (B por defecto), el sufijo de las
respuestas (`INFO` por defecto), respuestas activadas o no, nivel de TX (0 = el global), *Conectar el
reflector guardado al iniciar*. Consola: `dstar module C`.

## Configurar la radio { #setting-up-the-radio }

**Ejemplo práctico.** Indicativo `PA1ABC` (aquí va el tuyo), módulo B del hotspot (el valor por
defecto), frecuencia del hotspot 434.000 MHz:

| Campo | Valor |
|---|---|
| Frecuencia | 434.000 MHz |
| Dúplex | Off (símplex) |
| Modo | DV |
| MY | `PA1ABC` (tu indicativo) |
| RPT1 | `PA1ABC B` (el indicativo del hotspot, la letra del módulo en la 8.ª posición) |
| RPT2 | `PA1ABC G` (`G` en la 8.ª posición: el gateway) |
| UR | `CQCQCQ` para hablar en el reflector enlazado |
| Potencia | el nivel más bajo |

El indicativo se completa con espacios hasta 7 caracteres para que la letra del módulo caiga en la 8.ª
posición (`PA1ABC B` tiene un espacio, `PU2ABC B` también, `K1AB   B` tres). El hotspot acepta cualquier
RPT1 y RPT2, pero con estos valores la radio se comporta como con un Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (modo DR)

Las radios Icom usan el **modo DR** con una **lista de repetidores**: DR solo funciona con las entradas
de la lista.

1. Añade el hotspot a la lista de repetidores. En la radio la lista está en *MENU → MEMORY → Repeater
   List* en la ID-52; en el software CS de Icom es la página *Repeater List*. El nombre del menú cambia;
   busca *Repeater List*.
2. Rellena la entrada: un nombre (por ejemplo *Hotspot*), el **call sign** `PA1ABC B` (tu indicativo,
   el módulo en la 8.ª posición), el **gateway call sign** `PA1ABC G`, la frecuencia **434.000 MHz**,
   dúplex **OFF**. Algunas radios piden primero el tipo: elige el tipo de repetidor DV, así se muestra el
   campo del gateway.
3. Pulsa **DR**. Pon **FROM** (el repetidor de acceso) en *Hotspot*.
4. Pon **TO** en la entrada CQ local / *Use Reflector* (UR = `CQCQCQ`) para hablar en el reflector que
   el hotspot tiene enlazado.
5. Transmite. La pantalla del hotspot muestra tu indicativo, el reflector y RX.

En la Kenwood TH-D74 / TH-D75 la idea es la misma (lista de repetidores, FROM, TO); los nombres son los
de Kenwood.

### Sin modo DR

La mayoría de las radios D-STAR también te dejan escribir los cuatro campos de indicativo (MY, UR,
RPT1, RPT2) para un canal DV. Usa la tabla de arriba. El nombre del menú cambia; busca *Call Sign*.

### Comandos desde la radio (campo UR)

Pon el comando en UR, transmite un segundo y suelta. El hotspot lo ejecuta, nunca lo envía al reflector,
y responde con una transmisión corta cuyo texto muestra el resultado:

| UR | Hace |
|---|---|
| `XLX123BL` | enlaza XLX123 módulo B (reflector, módulo, `L`); también `DCS001CL`, `XRF012AL` |
| `       U` | desenlaza (7 espacios, luego `U`) |
| `       I` | dice qué reflector está enlazado |
| `       E` | prueba de eco: lo que dices se reproduce cuando sueltas |

Vuelve a poner UR en `CQCQCQ` para hablar. En las radios Icom la lista TO puede guardar estos comandos
como *Reflector* (*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater Information*); el
nombre del menú cambia.

## Codeplug listo { #ready-codeplug }

Las radios Icom importan listas de repetidores en CSV, pero las columnas cambian entre modelos y no
pudimos confirmar un formato, así que todavía no hay archivo aquí. Añade a mano la única entrada del
hotspot con la tabla de arriba (ver también [Codeplugs listos](codeplugs.md#other-modes)).

## Para saber más { #go-deeper }

* [Estándar D-STAR de la JARL](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (PDF, en inglés).
* [Icom: D-STAR](https://icomamerica.com/explore/d-star/): radios y cómo funciona D-STAR.
* [xlxd](https://github.com/LX3JL/xlxd): el reflector XLX.
* [DStarGateway](https://github.com/g4klx/DStarGateway) y [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  de G4KLX, la referencia que sigue este firmware.
* [Pi-Star](https://www.pistar.uk/): el origen de las listas de reflectores DCS y XRF que usa el hotspot.
* En este sitio: [Redes: D-Star](../networks.md#d-star), [Modos de voz](../voice-modes.md).
