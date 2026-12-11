---
description: "Qué modo de voz digital va con qué radio, y qué hace el ESP32 MMDVM Hotspot CE en cada uno: DMR, C4FM (YSF y FCS), D-Star, P25, NXDN, M17 y C4FM > DMR."
---

# Qué modo, qué radio

Esta wiki tiene una página por cada modo de voz del hotspot. Cada página cuenta la historia del modo en
pocas líneas, lista las radios y redes que lo hablan, dice exactamente qué hace y qué no hace el hotspot
en ese modo, y te guía paso a paso en el hotspot y en la radio. La versión corta de cada modo está en
[Modos de voz](../voice-modes.md); los detalles de los servidores están en [Redes](../networks.md).

## Empieza por tu radio

El modo lo decide la radio que tienes. Búscala en la primera columna:

| Tu radio | Modo en el hotspot | Página |
|---|---|---|
| Una radio DMR: AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| Una radio Yaesu System Fusion (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (reflectores y salas FCS) | [C4FM / YSF](c4fm.md) |
| La misma radio Yaesu, pero quieres talkgroups DMR | C4FM > DMR | [Modos cruzados](cross-modes.md) |
| Una radio Icom D-STAR (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| Una radio P25 (muchas veces una radio usada de seguridad pública) | P25 | [P25](p25.md) |
| Una radio NXDN (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| Una radio M17 (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Algunas radios hablan más de un modo. Elige el modo que más vayas a usar: el hotspot trabaja en **un
modo a la vez** y no salta de uno a otro. Cambiar lleva más o menos un segundo y no requiere reiniciar.

## Los modos lado a lado

| Modo | Códec de voz | Canal | Código de acceso de la radio | Tu identidad en la red | Dónde hablas |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12,5 kHz, 2 time slots | Código de color (en el hotspot, 1 por defecto), time slot 2 | DMR ID | Talkgroups (BrandMeister, TGIF, FreeDMR...) o un módulo XLX |
| C4FM | AMBE+2 (DN) o IMBE (VW) | 12,5 kHz | DG-ID 00 | Indicativo | Reflectores YSF, salas FCS |
| D-STAR | AMBE | unos 6 kHz (GMSK) | ninguno (campos RPT1 / RPT2) | Indicativo | Reflectores XLX, DCS, XRF |
| P25 fase 1 | IMBE | 12,5 kHz | NAC (en el hotspot, 293 por defecto) | DMR ID | Reflectores P25 (número = talkgroup) |
| NXDN | AMBE+2 | 6,25 kHz (NXDN 4800) | RAN (en el hotspot, 1 por defecto) | NXDN ID | Reflectores NXDN (número = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Indicativo | Reflectores M17, módulos de la A a la Z |

El códec importa por una razón: dos modos se pueden unir sin un chip vocoder solo cuando usan el mismo
códec. Por eso una radio C4FM en **DN** puede hablar en DMR a través del hotspot, y por eso VW no puede.
Ver [Modos cruzados](cross-modes.md).

## Lo que todos los modos tienen en común en este hotspot

* **Símplex, una frecuencia.** La radio recibe y transmite en la frecuencia del hotspot. El valor de
  fábrica es **434.000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` en `include/config.h`); cámbialo en la
  primera configuración por una frecuencia de hotspot permitida en tu país y lejos de las entradas de
  repetidores y de los satélites. Todos los modos usan esa misma frecuencia.
* **Un solo lugar para elegir el modo.** Pulsa la perilla → *Modo: ...*, el selector *Modo activo* del
  panel web, o `mode <nombre>` en la [consola serie](../console.md).
* **La elección se mantiene** tras reiniciar, y también el reflector o el talkgroup de cada modo.
* **Basta con poca potencia.** La radio está al lado del hotspot: usa su nivel de potencia más bajo.

## Archivos de radio listos

[Codeplugs listos](codeplugs.md) tiene archivos que puedes cargar en el software de programación (qdmr
para muchas radios DMR, el CPS de OpenGD77), y tablas de ajustes para los modos cuyas radios no importan
un archivo.
