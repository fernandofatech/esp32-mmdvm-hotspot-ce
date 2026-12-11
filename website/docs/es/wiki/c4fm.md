---
description: "Yaesu System Fusion (C4FM) en el ESP32 MMDVM Hotspot CE: historia, radios Yaesu compatibles, reflectores YSF y salas FCS, lo que no está soportado (Wires-X), y paso a paso para el hotspot y para radios FT5D, FT-70D y FTM."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-es.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajustes rápidos</p>
<div class="ce-quick__item"><span>Frecuencia</span><strong>434.000 MHz</strong><small>simplex, valor de fábrica del hotspot</small></div>
<div class="ce-quick__item"><span>Acceso de la radio</span><strong>DG-ID 00</strong><small>modo DN (VW también funciona en YSF)</small></div>
<div class="ce-quick__item"><span>Tu identidad</span><strong>Indicativo</strong><small>configurado en la radio</small></div>
<div class="ce-quick__item"><span>Dónde hablar</span><strong>YSF · FCS</strong><small>reflectores y salas</small></div>
</div>

## Qué es { #what-it-is }

System Fusion es el modo digital de Yaesu. Usa modulación **C4FM** en un canal de 12,5 kHz y tiene
varios modos de transmisión: **V/D** (en la radio aparece como **DN**: voz con el códec AMBE+2 en la
mitad del canal, datos en la otra mitad), **Voice FR** (aparece como **VW**: todo el canal para la voz,
códec IMBE), **Data FR** (datos de alta velocidad) y FM analógica simple. En un hotspot, "YSF" es el
nombre del protocolo de red y de los reflectores.

**Historia.** Yaesu lanzó System Fusion en septiembre de 2013 con la portátil FT1D, la móvil FTM-400D y
el repetidor DR-1. El enlace por internet propio de Yaesu es **WIRES-X**, que pasa por los equipos de
nodo de Yaesu. Los hotspots usan otro camino: los **reflectores YSF**, escritos por primera vez por
Jonathan Naylor G4KLX en 2016 como parte del software MMDVM, y las salas **FCS**, una segunda red de
reflectores (servidores en `xreflector.net`). Las propias FAQ de Yaesu indican que los hotspots se
conectan a reflectores YSF o FCS, que no forman parte de la red WIRES-X.

## Compatibilidad { #compatibility }

**Radios.** Cualquier radio Yaesu System Fusion:

| Familia de radios | Ejemplos | Notas |
|---|---|---|
| Portátiles | FT5D, FT-70D; antes FT1D, FT3D | DN y VW funcionan en reflectores YSF; solo DN en C4FM > DMR |
| Móviles | serie FTM-310D, FTM-510D; antes FTM-400D, FTM-300D | Igual |
| Repetidores | DR-1, DR-2X, DR-3X | No se usan con un hotspot |

**Redes.** Reflectores YSF (la lista de hosts YSF de Pi-Star, por número, nombre o país) y salas FCS
(`FCSsss-rr`). Una radio C4FM también puede hablar en un **talkgroup DMR** a través del
[modo cruzado C4FM > DMR](cross-modes.md).

**Qué hace este hotspot en C4FM**

| Función | Soportada |
|---|---|
| Voz hacia y desde reflectores YSF y salas FCS | Sí, DN y VW pasan sin cambios |
| Indicativo y nombre de quien llama en la pantalla | Sí (el nombre sale de RadioID por el indicativo) |
| Elegir el reflector o la sala en la pantalla, la página web o la consola | Sí |
| Comandos **Wires-X** desde la radio (la tecla Wires-X, búsqueda de salas, cambiar de sala desde la radio) | **No**: elige el reflector en el hotspot |
| Enrutamiento por DG-ID (DGIdGateway: distintos DG-ID a distintos reflectores) | No: un reflector a la vez |
| Radio C4FM en un talkgroup DMR | Sí, [C4FM > DMR](cross-modes.md), solo DN |

!!! warning "Todavía no probado en el aire"
    La parte de red se probó (lista de reflectores, enlace, llamadas del reflector a la radio), pero las
    llamadas desde una radio C4FM todavía no se han probado en el aire. El enlace FCS se probó en salas
    reales; el audio está por confirmar. Si lo pruebas, cuéntanos cómo fue en [Ayuda](../help.md).

## Uso en el hotspot { #using-it-on-the-hotspot }

La identidad en C4FM es tu **indicativo**.

**Elige el modo**

* Pantalla: pulsa la perilla → *Modo: ...* → *YSF*.
* Página web: *Modos → Modo YSF* → *Activar el modo YSF*, o el selector *Modo activo*.
* Consola: `mode ysf`.

**Enlaza un reflector YSF**

* Pantalla: pulsa la perilla → *Reflectores YSF*: *Favoritos*, *Por país*, *Todos (por nombre)*,
  *Escribir un número*. *Añadir a favoritos* guarda el enlazado; *Desenlazar* lo quita.
* Página web: *Modo YSF → Reflector*: busca por nombre, descripción o número, filtra por país, pulsa
  *Enlazar*. Un reflector que no está en la lista se puede escribir como host y puerto.
* Consola: `ysf link 21080`, `ysf link <nombre>`, `ysf link host:puerto`, `ysf unlink`, `ysf find <texto>`.

**O una sala FCS**

* Pantalla: pulsa la perilla → *Reflectores YSF* → *Salas FCS*: salas favoritas, escribe un número de
  sala (`00450` es FCS004-50), o un servidor y luego una sala.
* Página web: *Modo YSF → Salas FCS*.
* Consola: `ysf fcs 00450` (también `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <texto>`.

Enlazar una sala desenlaza el reflector YSF, y al revés. El guardado se vuelve a enlazar en cada
arranque. Detalles: [Redes: YSF](../networks.md#ysf-system-fusion) y
[Salas FCS](../networks.md#fcs-rooms).

**Ajustes** (*Modo YSF → Ajustes YSF*): sufijo del indicativo (déjalo vacío salvo que el reflector lo
pida), tiempo de espera, nivel de TX (0 = el global), desviación baja, *Conectar el reflector guardado
al iniciar*.

## Configurar la radio { #setting-up-the-radio }

**Ejemplo práctico** con los valores por defecto del hotspot:

| Ajuste | Valor |
|---|---|
| Frecuencia | 434.000 MHz |
| Desplazamiento | ninguno (símplex) |
| Modo | **DN** (VW también funciona en reflectores YSF; DN es obligatorio para C4FM > DMR) |
| DG-ID | **00** para TX y RX (o DG-ID desactivado) |
| Potencia | el nivel más bajo |
| Indicativo | tu indicativo, configurado en la radio |

### Yaesu FT5D, FT3D, FT-70D (portátiles)

1. Sintoniza el VFO (o una memoria) en **434.000 MHz**, símplex: comprueba que la radio no añade un
   desplazamiento de repetidor en esta frecuencia.
2. Pulsa la tecla **D/X** (MODE en algunos modelos) hasta que la pantalla muestre **DN**.
3. Pon el **DG-ID** en 00 para transmitir y recibir. El nombre del menú cambia según el modelo; busca
   *DG-ID*.
4. Pon la potencia en el nivel más bajo y guarda la frecuencia como memoria.
5. Transmite: la pantalla del hotspot muestra tu indicativo y el reflector.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (móviles)

Los mismos pasos en la banda que uses: frecuencia 434.000 MHz sin desplazamiento, **D/X** a **DN**,
DG-ID 00, potencia baja.

### Sobre Wires-X

La tecla **Wires-X** de la radio habla con los nodos WIRES-X de Yaesu. El hotspot no le responde, así
que la lista de salas y la búsqueda de salas de la radio no hacen nada aquí. Cambia de reflector o de
sala en el hotspot: perilla, página web o consola.

## Codeplug listo { #ready-codeplug }

Las radios Yaesu se configuran en la propia radio; la tabla de arriba es todo lo que la radio necesita.
Ver [Codeplugs listos](codeplugs.md#other-modes).

## Para saber más { #go-deeper }

* [Yaesu](https://www.yaesu.com/): radios System Fusion y manuales.
* [Página de la Yaesu FT-70DR](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  cuyas FAQ explican el DG-ID y la diferencia entre WIRES-X y los reflectores YSF / FCS.
* [YSFClients](https://github.com/g4klx/YSFClients) de G4KLX: YSFGateway, la referencia para este modo.
* [xreflector.net](http://xreflector.net/): servidores FCS (http simple).
* [Pi-Star](https://www.pistar.uk/): el origen de las listas YSF y FCS que usa el hotspot.
* En este sitio: [Redes: YSF](../networks.md#ysf-system-fusion), [Modos cruzados](cross-modes.md),
  [Modos de voz](../voice-modes.md).
