---
description: "DMR en el ESP32 MMDVM Hotspot CE: historia del modo, radios y redes compatibles, qué soporta el hotspot, y paso a paso para el hotspot y para radios AnyTone, TYT, Retevis y OpenGD77."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-es.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajustes rápidos</p>
<div class="ce-quick__item"><span>Frecuencia</span><strong>434.000 MHz</strong><small>simplex, valor de fábrica del hotspot</small></div>
<div class="ce-quick__item"><span>Acceso de la radio</span><strong>CC 1 · TS2</strong><small>código de color 1, time slot 2</small></div>
<div class="ce-quick__item"><span>Tu identidad</span><strong>DMR ID</strong><small>de RadioID</small></div>
<div class="ce-quick__item"><span>Dónde hablar</span><strong>TG 91</strong><small>Mundial; Parrot 9990 para probar</small></div>
</div>

## Qué es { #what-it-is }

DMR (Digital Mobile Radio) es un estándar abierto de radio digital de ETSI, el Instituto Europeo de
Normas de Telecomunicaciones. Divide un canal de 12,5 kHz en **dos time slots**, así un repetidor lleva
dos llamadas a la vez, y usa el códec de voz **AMBE+2** de DVSI.

**Historia.** ETSI publicó el primer estándar DMR, TS 102 361, en abril de 2005, para la radio
profesional y de empresas. Los radioaficionados empezaron a usarlo hacia 2010, con la red DMR-MARC al
frente, en repetidores hechos para el mercado profesional. Luego llegaron las portátiles de bajo costo,
y en noviembre de 2015 arrancó **BrandMeister**: una red mundial de masters hecha para radioaficionados.
Los hotspots como este usan el protocolo y el software MMDVM de Jonathan Naylor G4KLX, que este firmware
sigue.

## Compatibilidad { #compatibility }

**Radios.** Casi cualquier radio DMR funciona con un hotspot símplex: solo tiene que transmitir y
recibir en la misma frecuencia con un código de color y el time slot 2.

| Familia de radios | Ejemplos | Notas |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | CPS del fabricante o [qdmr](https://dm3mat.de/software/qdmr) |
| TYT y Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | CPS del fabricante o qdmr; la familia MD-UV380 también puede usar OpenGD77 |
| Radioddity y Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | CPS del fabricante o qdmr |
| Firmware abierto | OpenGD77 y sus versiones para RD-5R, DM-1801, MD-UV380 y DM-1701 | Firmware libre con su propio CPS ([OpenGD77](https://www.opengd77.com/)); qdmr también las programa |
| Radios DMR comerciales | Motorola, Hytera y otras | Necesitan un canal con la frecuencia del hotspot, el código de color y TS2; se programan con el software del fabricante |

**Redes.** El hotspot habla el protocolo Homebrew (MMDVM), así que inicia sesión en BrandMeister, TGIF,
FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX y otros masters Homebrew, y puede usar un **reflector XLX**
como su red DMR. Servidores, puertos y contraseñas: [Redes](../networks.md).

**Qué hace este hotspot en DMR**

| Función | Soportada |
|---|---|
| Llamadas de grupo a talkgroups, en los dos sentidos | Sí |
| Llamadas privadas (por ejemplo 9990 Parrot, 4000 desenlazar) | Sí |
| Enlazar talkgroups desde el hotspot (perilla, web, consola), sin programar la radio | Sí ([Talkgroups](../talkgroups.md)) |
| Modo de llamada privada (las llamadas de tu radio van a una estación) | Sí |
| Reflector XLX como red, módulos de la A a la Z | Sí ([abajo](#xlx)) |
| Talkgroups estáticos en BrandMeister y TGIF (clave de API) | Sí ([Gestor de BrandMeister](../talkgroups.md#bm-manager)) |
| Comandos remotos por llamada privada desde tu radio | Sí, desactivados por defecto ([Comandos remotos](../talkgroups.md#remote-commands)) |
| Talker Alias en la pantalla | Sí, recibido de la red |
| Time slot | **TS2** en un hotspot símplex (la página *Configurar la radio* muestra qué slot usar) |
| SMS DMR, GPS / posición y otros datos de la radio | **Sí**, en los dos sentidos: SMS de BrandMeister y GPS a APRS ([cómo](../talkgroups.md#sms-gps)) |
| Entrada tardía (radio escuchada después del inicio de una llamada) | Se muestra en la pantalla, no se envía a la red: una llamada se envía solo después de una cabecera de voz limpia |

## Uso en el hotspot { #using-it-on-the-hotspot }

La primera configuración (indicativo, DMR ID, red, contraseña, frecuencia, código de color) está en
[Primera configuración](../setup.md). Después:

**Elige el modo**

* Pantalla: pulsa la perilla → *Modo: ...* → *DMR*.
* Página web: el selector *Modo activo* del panel.
* Consola: `mode dmr`.

**Mira lo que necesita la radio.** Pulsa la perilla → *Configurar la radio*. La página muestra la
frecuencia, el código de color, el time slot (2), un talkgroup y tu ID: programa la radio exactamente con
estos valores.

**Elige el talkgroup**

* Desde la radio: transmite en un talkgroup. La red lo enlaza (talkgroup dinámico).
* Pantalla: pulsa la perilla → *Talkgroups* → *Favoritos*, *Todos los talkgroups de BrandMeister*,
  *Escribir un talkgroup* o *Llamada privada*. Gira y pulsa para enlazar.
* Página web: *Modos → Modo DMR → Talkgroups*: *Enlazar* junto a un favorito, o escribe un número.
* Consola: `tg 91`; `unlink` quita los talkgroups dinámicos; `fav add 724 Brazil` guarda un favorito.

Para quitarlo todo: pulsa la perilla → *Desconectar TG (4000)*, el botón web *Desconectar talkgroups
(4000)*, o una llamada privada a 4000 desde la radio.

### Reflector XLX en lugar de un master { #xlx }

Página web: *Modo DMR → Red DMR → Servidor → Reflector XLX*, elige el número y el módulo, *Enlazar ahora
(sin reiniciar)*. Pantalla: pulsa la perilla → *Talkgroups* → *Reflectores XLX*, *Escribir un número
XLX*, *Módulo*, *Desenlazar*. Consola: `xlx link 950 D`, `xlx module E`, `xlx off`. En la radio, habla en
el **TG 6**, TS2. Detalles: [Reflectores XLX](../networks.md#xlx).

## Configurar la radio { #setting-up-the-radio }

**Ejemplo práctico** con los valores por defecto del hotspot (cambia la frecuencia y el código de color
si los cambiaste):

| Campo | Valor |
|---|---|
| Tipo de canal | Digital (DMR) |
| Frecuencia de RX | 434.000 MHz |
| Frecuencia de TX | 434.000 MHz (símplex, sin desplazamiento) |
| Código de color | 1 |
| Time slot | 2 |
| Contacto de TX | TG 91, llamada de grupo |
| Lista de grupos de RX | TG 9, TG 91, TG 724 (tu país), TG 6 si usas XLX |
| ID de radio | tu DMR ID de [RadioID](https://www.radioid.net/), con tu indicativo |
| Potencia | el nivel más bajo |
| Contactos extra | 9990 llamada privada (Parrot), 4000 llamada privada (desenlazar) |

Cuando defines un ESSID, el hotspot inicia sesión con tu DMR ID más dos dígitos (por ejemplo
`123456701`); la radio sigue con tu ID simple de 7 dígitos.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

En el CPS de AnyTone:

1. *Digital Contact List* (*Talk Groups*): añade TG 91, 9, 724 como llamadas de grupo; 9990 y 4000 como
   llamadas privadas.
2. *Receive Group List*: una lista con TG 9, 91 y 724.
3. *Channel*: un canal nuevo con *Channel Type* = D-Digital, *Receive Frequency* y *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = la
   lista de arriba, *Radio ID* = tu ID, *Transmit Power* = Low.
4. *Zone*: pon el canal en una zona y escribe el codeplug.

Los nombres de los menús y de los campos cambian un poco entre versiones del CPS y modelos. qdmr puede
escribir el mismo canal desde nuestro [codeplug listo](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 y Retevis RT3S

En el CPS de TYT: añade los contactos en *Digital Contacts*, una *Digital RX Group List*, y luego un
canal con *Channel Mode* = Digital, la misma frecuencia de RX y TX, *Color Code* = 1, *Repeater Slot* =
2, *Contact Name* = TG 91 y la lista de grupos. Los nombres cambian según la versión del CPS; busca
*slot*, *color code* y *group list*. qdmr también soporta estas radios.

### Radioddity GD-77 (o cualquier radio) con OpenGD77

Carga los archivos CSV de [Codeplugs listos](codeplugs.md#opengd77) en el CPS de OpenGD77, o en la
radio: crea un canal nuevo en 434.000 MHz, pon *Colour Code* 1, *Timeslot* 2 y el contacto TG 91. En
OpenGD77 también puedes cambiar el talkgroup desde los menús de la propia radio; con este hotspot
también puedes dejar la radio en un solo canal y enlazar talkgroups desde la perilla.

### Pruébalo

1. Selecciona el canal y transmite dos segundos en el TG 91. La pantalla del hotspot muestra tu
   indicativo, *TG 91* y RX; la red enlaza el TG 91.
2. Selecciona *HS Parrot 9990* y di unas palabras: BrandMeister te las devuelve.
3. ¿Sin respuesta? Revisa primero el código de color y el time slot, y luego *Calibrar* en el menú de
   la perilla ([Pantallas](../screens.md#calibrate)) si la pantalla muestra una tasa de error de bits
   alta.

## Codeplugs listos { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml): qdmr, para radios AnyTone, TYT,
  Retevis, Radioddity, Baofeng DMR y OpenGD77.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip): importación CSV
  en el CPS de OpenGD77.

Qué contienen y cómo cargarlos: [Codeplugs listos](codeplugs.md#dmr). Son ejemplos: revísalos antes de
escribirlos en tu radio.

## Para saber más { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/): el estándar de la
  interfaz aérea DMR (descarga gratuita).
* [BrandMeister](https://brandmeister.network/) y la [wiki de BrandMeister](https://wiki.brandmeister.network/)
  (la wiki puede mostrar una verificación anti-bots antes de abrir).
* [TGIF](https://tgif.network/) y [FreeDMR](https://www.freedmr.uk/): otras redes DMR.
* [RadioID](https://www.radioid.net/): consigue tu DMR ID.
* [qdmr](https://dm3mat.de/software/qdmr) y su [manual](https://static.dm3mat.de/qdmr/manual/).
* [OpenGD77](https://www.opengd77.com/): firmware abierto para muchas radios DMR.
* [DVSI](https://www.dvsinc.com/): la empresa detrás del códec AMBE+2.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) y [DMRGateway](https://github.com/g4klx/DMRGateway)
  de G4KLX, y [xlxd](https://github.com/LX3JL/xlxd), el reflector XLX.
* [Pi-Star](https://www.pistar.uk/) y el [manual de WPSD](https://manual.wpsd.radio/): el software de
  hotspot para Raspberry Pi al que se refieren muchas guías.
* En este sitio: [Talkgroups](../talkgroups.md), [Redes](../networks.md),
  [Modos de voz](../voice-modes.md).
