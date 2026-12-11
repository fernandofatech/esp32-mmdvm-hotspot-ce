---
description: "NXDN en el ESP32 MMDVM Hotspot CE: historia, radios Kenwood NEXEDGE e Icom IDAS, reflectores NXDN, RAN 1, qué soporta el hotspot, y paso a paso para el hotspot y la radio."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-es.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajustes rápidos</p>
<div class="ce-quick__item"><span>Frecuencia</span><strong>434.000 MHz</strong><small>simplex, valor de fábrica del hotspot</small></div>
<div class="ce-quick__item"><span>Acceso de la radio</span><strong>RAN 1</strong><small>NXDN 4800, 6,25 kHz</small></div>
<div class="ce-quick__item"><span>Tu identidad</span><strong>NXDN ID</strong><small>de RadioID</small></div>
<div class="ce-quick__item"><span>Dónde hablar</span><strong>TG 65000</strong><small>número del reflector = talkgroup</small></div>
</div>

## Qué es { #what-it-is }

NXDN es un protocolo de radio digital de banda estrecha para la radio profesional. Usa FDMA con FSK de 4
niveles en un canal de **6,25 kHz** (4800 bit/s, "NXDN 4800") o de 12,5 kHz, y el códec de voz
**AMBE+2**. Kenwood lo vende como **NEXEDGE** e Icom como **IDAS**. El **RAN** (Radio Access Number)
separa las radios que están en la misma frecuencia, como el código de color de DMR.

**Historia.** Icom y Kenwood empezaron a desarrollar NXDN juntas en 2003, lo anunciaron en 2005 y
sacaron los primeros productos en 2006. En radioafición es un modo de nicho, usado con radios
profesionales. Los radioaficionados hablan a través de **reflectores NXDN**, numerados como talkgroups,
escritos por Jonathan Naylor G4KLX como parte de NXDNClients, cuyo gateway elige el reflector según el
talkgroup al que llama la radio.

## Compatibilidad { #compatibility }

**Radios.** Radios Kenwood NEXEDGE e Icom IDAS, y otras radios NXDN, que se puedan programar con un
canal **NXDN 4800 (6,25 kHz) convencional** en la frecuencia del hotspot (70 cm). Comprueba el rango de
frecuencias del modelo y que puedes conseguir su software de programación.

**Redes.** Reflectores NXDN de la lista de hosts NXDN de Pi-Star. El número del reflector **es** el
talkgroup: el TG 65000 es el reflector 65000.

**Qué hace este hotspot en NXDN**

| Función | Soportada |
|---|---|
| Voz NXDN 4800 (6,25 kHz) hacia y desde reflectores NXDN | Sí |
| Enlazar desde la radio: llamar a otro talkgroup de la lista lo enlaza | Sí (*Seguir el talkgroup de la radio*, activado por defecto) |
| Desenlazar desde la radio | Sí, una llamada de grupo al TG 9999 |
| Comprobación del RAN | Sí: RAN 1 por defecto (de 0 a 63) |
| Indicativo de quien llama en la pantalla | Sí, de la base de datos NXDN de RadioID |
| NXDN 9600 (12,5 kHz), trunking, llamadas de datos | No |

!!! warning "Todavía no probado en el aire"
    Se probaron las llamadas de la red a la radio; las llamadas desde una radio NXDN todavía no se han
    probado en el aire. Si lo pruebas, cuéntanos cómo fue en [Ayuda](../help.md).

## Uso en el hotspot { #using-it-on-the-hotspot }

**Elige el modo**

* Pantalla: pulsa la perilla → *Modo: ...* → *NXDN*.
* Página web: *Modos → Modo NXDN* → *Hacer de NXDN el modo activo*.
* Consola: `mode nxdn`.

**Enlaza un talkgroup**

* Pantalla: pulsa la perilla → *Talkgroups NXDN*: *Favoritos*, *Todos los talkgroups*, *Escribir un
  número*. *Añadir a favoritos* guarda el enlazado; *Desenlazar* lo quita.
* Página web: *Modo NXDN → Talkgroup*.
* Consola: `nxdn link 65000`, `nxdn unlink`, `nxdn find <texto>`, `nxdn fav`.
* Radio: llama a otro talkgroup de la lista para enlazarlo; el TG 9999 desenlaza.

El talkgroup guardado se vuelve a enlazar en cada arranque.

**Ajustes** (*Modo NXDN → Ajustes NXDN*): RAN (de 0 a 63), tiempo de espera, nivel de TX (0 = el
global), enlazar al iniciar, seguir a la radio. Consola: `nxdn ran 1`, `nxdn follow off`.

## Configurar la radio { #setting-up-the-radio }

**Ejemplo práctico** con los valores por defecto del hotspot:

| Campo | Valor |
|---|---|
| Tipo de canal | Convencional, digital NXDN |
| Ancho de banda / velocidad | 6,25 kHz, NXDN 4800 (no 9600) |
| Frecuencia de RX y TX | 434.000 MHz (símplex, sin desplazamiento) |
| RAN | 1 (RX y TX) |
| Llamada | llamada de grupo al talkgroup 65000 (o el reflector que quieras) |
| Unit ID | tu NXDN ID de [RadioID](https://www.radioid.net/) |
| Potencia | el nivel más bajo |
| Opcional | un segundo grupo 9999 para desenlazar desde la radio |

El software de programación de Kenwood y el de Icom llaman a estos campos de forma distinta. Los nombres
cambian; busca *conventional channel*, *NXDN*, *6.25 kHz* o *narrow*, *RAN*, *talk group* y *unit ID*.

Cuando transmites en el 65000, la pantalla del hotspot muestra tu indicativo, *TG 65000* y RX. Si no
aparece nada, revisa el RAN: el registro dice *Ignored a frame with another RAN* cuando no coincide.

## Codeplug listo { #ready-codeplug }

No hay un formato de archivo común para las radios NXDN: usa la tabla de arriba. Ver
[Codeplugs listos](codeplugs.md#other-modes).

## Para saber más { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/): el grupo de la industria detrás de NXDN, con los estándares
  abiertos de NXDN para descargar.
* [NXDNClients](https://github.com/g4klx/NXDNClients) de G4KLX: NXDNGateway, la referencia para este
  modo.
* [RadioID](https://www.radioid.net/): IDs de NXDN.
* [DVSI](https://www.dvsinc.com/): el códec AMBE+2.
* En este sitio: [Redes: NXDN](../networks.md#nxdn), [Modos de voz](../voice-modes.md).
