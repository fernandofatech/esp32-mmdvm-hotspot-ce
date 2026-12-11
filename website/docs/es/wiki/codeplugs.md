---
description: "Codeplugs de ejemplo y ajustes para usar una radio DMR, C4FM, D-Star, P25, NXDN o M17 con el ESP32 MMDVM Hotspot CE: YAML de qdmr, CSV del CPS de OpenGD77 y tablas de ajustes."
---

# Codeplugs listos

!!! warning "Ejemplos: revísalos antes de escribirlos en tu radio"
    Estos archivos son puntos de partida, no codeplugs terminados. Ábrelos en el software de
    programación, revisa cada valor (frecuencia, código de color, tu ID) y solo entonces escríbelos en
    la radio. Guarda una copia del codeplug que tienes ahora en la radio.

Todos los archivos usan los **valores de fábrica** del hotspot: **434.000 MHz** símplex, **código de
color 1**, **time slot 2**. Si cambiaste la frecuencia o el código de color en la configuración del
hotspot, cámbialos también en el archivo (menú de la perilla → *Configurar la radio* muestra los valores
que necesita la radio). Sustituye los marcadores **1234567** (DMR ID) y **N0CALL** (indicativo) por los
tuyos.

## DMR { #dmr }

Todos los archivos DMR tienen los mismos canales, todos en la frecuencia del hotspot, TS2, código de
color 1:

| Canal | Contacto de transmisión | Para qué sirve |
|---|---|---|
| HS TG91 World | TG 91, llamada de grupo | BrandMeister mundial |
| HS TG724 Brazil | TG 724, llamada de grupo | BrandMeister Brasil (cámbialo por el TG de tu país) |
| HS TG9 Local | TG 9, llamada de grupo | Local: se queda en el hotspot |
| HS XLX TG6 | TG 6, llamada de grupo | Un [reflector XLX](dmr.md#xlx) como red DMR |
| HS Parrot 9990 | 9990, llamada privada | Parrot de BrandMeister: te devuelve lo que dices |
| HS Unlink 4000 | 4000, llamada privada | Quita los talkgroups dinámicos |

La lista de grupos de recepción *Hotspot RX* tiene los TG 9, 91, 724 y 6, así que los escuchas todos en
cualquiera de los canales. Todos los canales usan el nivel de potencia más bajo: la radio está al lado
del hotspot.

No necesitas un canal por talkgroup: el hotspot puede enlazar cualquier talkgroup por ti desde el menú
de la perilla (ver [Talkgroups](../talkgroups.md)), y tú hablas en un solo canal.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 y más) { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) es un programa de programación gratuito para Linux, Windows y
macOS que escribe un mismo formato de codeplug en muchas radios: AnyTone AT-D878UV, AT-D868UVE,
AT-D578UV, AT-D168UV, TYT MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity
GD-77, GD-73, Baofeng RD-5R y DM-32UV, BTECH DMR-6x2 y radios con el firmware OpenGD77 u OpenUV380 (la
lista completa está en el README de qdmr).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Abre qdmr, *File → Open*, elige el archivo.
2. En *Radio IDs*, cambia `1234567` / `N0CALL` por tu DMR ID y tu indicativo.
3. Revisa la frecuencia y el código de color de los seis canales.
4. *Device → Write codeplug*: qdmr detecta la radio y añade los ajustes propios de la radio que no
   están en el archivo.

El archivo se comprobó con el manual de qdmr (formato de codeplug, versión 0.14.0 del formato) y sus
archivos de ejemplo. Las radios con límites (largo del nombre del canal, número de zonas) las maneja
qdmr al escribir.

### CPS de OpenGD77 (CSV) { #opengd77 }

El CPS de OpenGD77 importa y exporta un codeplug como cuatro archivos CSV. Estos archivos siguen las
columnas que lee el CPS (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`):

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(los cuatro archivos en un zip), o uno a uno:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Lee el codeplug de la radio en el CPS de OpenGD77 y guárdalo (tu copia de seguridad).
2. Descomprime los cuatro archivos en una carpeta vacía.
3. Usa el menú CSV del CPS. **Import** reemplaza todos los canales, contactos, listas de TG y zonas por
   los de la carpeta; **Append** los añade a lo que tienes. El texto del menú cambia entre versiones del
   CPS: busca *CSV*.
4. Tu DMR ID y tu indicativo están en los ajustes generales del CPS, no en los archivos CSV.
5. Escribe el codeplug en la radio.

### CPS de AnyTone y CPS de TYT

Los formatos CSV del software de programación de AnyTone y de TYT cambian entre versiones del CPS y
modelos de radio, y no pudimos confirmar un formato que se importe en todas partes, así que aquí no hay
CSV para ellos. Usa qdmr (escribe directamente en las radios AnyTone y TYT), o escribe a mano los seis
canales de la tabla de arriba: lleva unos minutos. El paso a paso de cada radio está en la
[página de DMR](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN y M17 { #other-modes }

Estas radios se configuran normalmente en la propia radio, o su software de programación no tiene un
formato de importación que pudiéramos comprobar. Programa un canal con estos valores:

| Modo | Frecuencia | Modo en la radio | Código de acceso | Otros campos |
|---|---|---|---|---|
| C4FM | 434.000 MHz símplex | DN (digital estrecho) | DG-ID 00 (TX y RX) | ninguno; Wires-X no se usa. Ver [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434.000 MHz símplex (dúplex off) | DV, modo DR | ninguno | MY = tu indicativo, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. Ver [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434.000 MHz símplex | P25 convencional (fase 1) | NAC 293 | Talkgroup = el número del reflector P25, unit ID = tu DMR ID. Ver [P25](p25.md#setting-up-the-radio) |
| NXDN | 434.000 MHz símplex | NXDN 4800 (6,25 kHz) convencional | RAN 1 | Llamada de grupo al número del reflector NXDN, tu NXDN ID. Ver [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434.000 MHz símplex | M17 | CAN 0 | Origen = tu indicativo, destino `ALL`. Ver [M17](m17.md#setting-up-the-radio) |

`CALL` representa el indicativo del hotspot, completado con espacios para que la letra del módulo sea el
8.º carácter.

## ¿Encontraste un error?

Si un archivo no se importó en tu software, o una radio necesitó algo más, cuéntanoslo en
[Ayuda](../help.md) con el modelo de la radio y la versión del software. Las correcciones son
bienvenidas.
