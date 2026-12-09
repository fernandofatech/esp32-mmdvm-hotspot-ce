---
description: "CE Lite: el hotspot DMR más barato de la comunidad. Tres módulos listos (ESP32-S3 DevKit, módem MMDVM_HS y pantalla SPI de 1,9\") en una placa simple de 98 x 74 mm, solo con piezas de agujero pasante, y una caja impresa en 3D que se mantiene de pie en la mesa. Unos US$ 24 a 45."
image: assets/og/lite-en.jpg
---

# CE Lite: el hotspot más barato

La **CE Lite** es la versión más barata del hotspot de esta comunidad. En lugar de una placa que la fábrica
suelda por completo, como la [CE Pocket](pocket.md), reúne **tres módulos listos** en una placa simple,
solo con piezas de agujero pasante, que usted suelda con un soldador común. Se mantiene de pie en la mesa
en una caja impresa en 3D, con la pantalla y la perilla hacia usted y la antena hacia arriba.

![CE Lite en su caja, de pie en la mesa, con la antena hacia arriba](../assets/lite/hero.jpg)

!!! warning "Solo diseño: todavía no se fabricó ninguna placa"
    La placa pasa las verificaciones automáticas (DRC y ERC sin errores) y el firmware compila
    (`ce-lite`), pero **nadie armó una todavía**, y la pantalla SPI aún no funcionó en hardware.
    Pida un lote pequeño, arme una y cuente el resultado en un
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Video

Unos dos minutos, narrado por PU2TQF: qué tiene la placa, cuánto cuesta y cómo armarla.

<video controls preload="none" poster="../../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-en.mp4"></video>

La narración está en inglés.

## Qué obtiene

| En la caja | De costado |
|---|---|
| ![de frente](../assets/lite/caixa-frente.jpg) | ![de costado, inclinada 15 grados hacia atrás](../assets/lite/caixa-lado.jpg) |
| ![por detrás: ventilación y canal del cable](../assets/lite/caixa-tras.jpg) | ![caja abierta: frente, placa y pie](../assets/lite/caixa-explodida.jpg) |

| Placa armada | Los módulos |
|---|---|
| ![placa con los tres módulos](../assets/lite/placa-hero.jpg) | ![módulos fuera de sus zócalos](../assets/lite/explodida.jpg) |
| ![vista superior](../assets/lite/frente.jpg) | ![reverso de la placa](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (o un clon con la misma distribución de pines de 2 x 22): es el hotspot,
  con Wi-Fi, redes y el panel web. USB hacia abajo.
- **Módem MMDVM_HS simplex** en formato Raspberry Pi Zero, el mismo de los hotspots comerciales, con
  la antena arriba.
- **Pantalla IPS de 1,9" y 170 x 320**, módulo SPI de 8 pines. Es el mismo vidrio de la T-Display-S3,
  así que todas las pantallas del firmware se ven igual.
- **Perilla** EC11 que gira y se presiona, un botón **NEXT** y un **LED** de estado.
- Funciona con **USB**: no tiene batería.
- Placa de **98 x 74 mm**, dos capas, por debajo de 10 x 10 cm (el tamaño más barato en los fabricantes), con
  **solo piezas de agujero pasante**: sin ensamblaje en fábrica.

## Cuánto cuesta

Unos **US$ 24 a 45 por hotspot**, casi todo en el módem y el DevKit, más unos US$ 5 para
la caja. Los módulos vienen de tiendas cuyos precios cambian cada semana: verifique antes de comprar. La tabla
completa, con los códigos LCSC de las piezas pequeñas, está en el
[README de la placa](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Pieza | Cant. | Aprox. (US$) |
|---|---|---|
| Placa de 98 x 74 mm, 2 capas (lote de 5) | 1 | 0,40 + envío |
| ESP32-S3-DevKitC-1 N16R8 o clon | 1 | 4,50 a 13 |
| Módem MMDVM_HS simplex, formato Pi Zero | 1 | 15 a 25 |
| Pantalla IPS 1,9" ST7789 170x320 SPI, 8 pines | 1 | 3 a 5 |
| Tiras de pines: 2 hembra 1x22, 1 macho 2x20, 1 hembra 1x8 | | 0,60 |
| Encoder EC11 con pulsador, eje de 20 mm, y tapa de perilla | 1 | 0,50 a 2,30 |
| Pulsador 6 x 6 mm (5 mm de alto), LED 3 mm, resistencia 1k, 100 µF, 100 nF | | 0,15 |
| **Caja:** adaptador SMA de 90°, macho a hembra | 1 | 1 |
| **Caja:** cable USB-C con conector en L (90°) | 1 | 2 |
| **Caja:** 3 tornillos autorroscantes M3 x 16 y unos 70 g de PETG | | 1,60 |

## Conexiones

| Señal | GPIO del DevKit | Va a |
|---|---|---|
| UART TX / RX del ESP32 | 17 / 18 | módem, pines 8 / 10 |
| BOOT0 / RESET del módem | 16 / 15 | módem, pines 38 / 40 |
| Pantalla SCL / SDA | 12 / 11 | pantalla |
| Pantalla CS / DC / RES / BLK | 10 / 9 / 14 / 13 | pantalla |
| Perilla A / B | 4 / 5 | EC11 |
| Pulsador de la perilla | 0 (BOOT) | EC11 |
| Botón NEXT | 6 | SW2 |
| LED de estado | 7 | D1, a través de R1 |

!!! tip "Verifique el orden de los pines de la pantalla antes de soldar"
    La mayoría de los módulos SPI de 1,9" usa `GND VCC SCL SDA RES DC CS BLK`, pero algunos vendedores
    cambian pines. Si el suyo es distinto, conéctelo con puentes cortos.

## 1. Pida la placa

Suba [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
a [JLCPCB](https://jlcpcb.com) o [PCBWay](https://www.pcbway.com): **2 capas, 1,6 mm**, cualquier color,
acabado HASL, 5 placas. **Sin ensamblaje**: no hay piezas SMD. El esquemático y los planos de montaje
están en [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Suelde

![la placa, frente](../assets/lite/placa-top.png)

1. Primero las piezas más bajas: R1, C2, el botón NEXT.
2. Las dos tiras hembra de 1x22 del DevKit, la tira macho de 2x20 del módem, la hembra de 1x8
   de la pantalla, C1 (la pata larga va al `+`) y la perilla.
3. El **LED**: si va a usar la caja, deje las **patas largas**, con la punta del LED a unos 15 mm
   de la placa, para que se vea por el agujerito del frente.
4. Enchufe el DevKit con el USB en el borde inferior, el módem con el SMA arriba y la pantalla
   mirando hacia arriba.

## 3. Imprima la caja

Cuatro piezas, **sin soportes**, en
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa):

| Archivo | Pieza | Impresión |
|---|---|---|
| `frente.stl` | frente: ventana de la pantalla, perilla, NEXT, LED y abertura de la antena | cara hacia abajo |
| `fundo.stl` | fondo: apoyos de la placa, agujeros de los tornillos, ventilación | parte trasera abajo |
| `pe.stl` | pie: cuna inclinada 15°, canal del cable | base abajo |
| `botao.stl` | vástago del botón NEXT | cabeza abajo |

PETG o ASA, capas de 0,2 mm, 3 paredes, 20% de relleno. Cerrada, la caja mide 105 x 82,5 x 25 mm.

## 4. Ármelo

1. Apoye la placa, con los módulos, sobre los apoyos del fondo.
2. Coloque el vástago del NEXT en su agujero del frente, desde adentro, y cierre el frente sobre la placa.
   Tres tornillos **M3 x 16** entran por detrás, atraviesan la placa y se fijan en las columnas del frente. Los topes
   del frente sujetan el módem en su conector.
3. Encaje la tapa de la perilla en el eje del encoder.
4. Enrosque el **adaptador SMA de 90°** en el SMA del módem, por la abertura de la esquina superior,
   gírelo hacia arriba y enrosque la antena. Nunca transmita sin antena.
5. Conecte un cable USB-C con **conector en L** en el puerto del DevKit marcado **USB** (abajo), apoye la
   caja en el pie y pase el cable hacia atrás por el canal.

## 5. Instale el firmware

1. Abra el [instalador web](web-installer.md) en Chrome o Edge, elija **Community Edition** y la
   placa **CE Lite (DevKit + SPI TFT)**, y haga clic en **Connect and install**.
2. El hotspot crea su propia red Wi-Fi. Conéctese a ella y termine la [configuración inicial](setup.md).
3. Grabe el firmware del módem desde la página web, en **System > Firmware > MMDVM Modem Firmware**, si
   su módem vino sin él o con una versión antigua.
4. Si la imagen aparece al revés, escriba `set flip 1` en la [consola serie](console.md).

## Lista de pruebas

Repórtelo en un issue, con fotos:

- [ ] Antes de encender, sin cortocircuito entre **3V3** y **GND**.
- [ ] El instalador web graba y la pantalla muestra la imagen (la pantalla SPI es la parte nueva).
- [ ] Perilla: girar cambia la pantalla, presionar abre el menú. NEXT y el LED funcionan.
- [ ] El módem se detecta y el radio habla con el hotspot.
- [ ] En la caja: la pantalla se ve entera por la ventana, la perilla y el NEXT no rozan, el LED
      se ve.
- [ ] La antena en el adaptador de 90° queda firme y el cable USB entra en el canal del pie.

## Licencia

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Hecha por la comunidad de radioaficionados, en memoria
de Gustavo, PU4BLA. Los archivos, los scripts que los generan y las notas completas están en
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
