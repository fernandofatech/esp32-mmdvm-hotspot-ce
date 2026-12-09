---
description: "CE Max: el hotspot DMR de mesa con pantalla táctil de 4\". Solo módulos listos (YD-ESP32-S3, pantalla SPI de 4\" con táctil y módem MMDVM_HS), conectados con jumpers, en una caja impresa en 3D. Ninguna placa para fabricar."
image: assets/og/max-en.jpg
---

# CE Max: pantalla grande, sin placa para fabricar

La **CE Max** es el hotspot de mesa de esta comunidad: una **pantalla táctil de 4"**, más fácil de
leer de lejos y de usar con el dedo. Usted la arma en casa solo con **módulos listos**, unidos con
cables con conector (jumpers). No hay placa para mandar a fabricar ni piezas para soldar en una placa:
solo los pines de los módulos, que a veces vienen sueltos.

![CE Max de pie en la mesa, con la pantalla de 4 pulgadas y la antena hacia arriba](../assets/max/hero.jpg)

!!! warning "Proyecto: nadie armó una todavía"
    El firmware compila (versión `ce-max`) y la caja se diseñó sobre las medidas de los módulos,
    pero **ninguna CE Max se armó todavía**: la pantalla de 4" y el táctil nunca funcionaron en hardware.
    Si arma una, cuente el resultado en un
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Qué obtiene

| De frente | De costado |
|---|---|
| ![de frente, con la barra táctil abajo](../assets/max/frente.jpg) | ![de costado, inclinada 15 grados en la cuna](../assets/max/lado.jpg) |
| ![por detrás: ventilación y los tornillos de la tapa](../assets/max/tras.jpg) | ![sin la tapa: módem, ESP32 y los cables](../assets/max/dentro.jpg) |

![todas las piezas separadas](../assets/max/explodida.jpg)

- **Pantalla táctil de 4,0"**, 480 x 320, el módulo rojo común (ST7796S con táctil resistivo
  XPT2046). La interfaz del hotspot ocupa la parte de arriba, ampliada, y abajo queda una **barra
  táctil** con cuatro botones: `<`, `OK`, `>` y `MENU`.
- **YD-ESP32-S3 N16R8**: es el hotspot, con Wi-Fi, redes y el panel web.
- **Módem MMDVM_HS simplex** en formato Raspberry Pi Zero, el mismo de los hotspots comerciales.
- **Antena arriba**, en un conector SMA de panel unido al módem por un cable corto.
- Funciona con **USB**, por el costado derecho: no tiene batería.
- Caja de **122 x 86 x 40 mm** en tres piezas impresas, de pie en una cuna inclinada 15°.

## Cuánto cuesta

Unos **US$ 40 a 60**, casi todo en el módem y la pantalla, más unos US$ 5 de plástico y tornillos. Los
precios cambian cada semana: verifique antes de comprar.

| Pieza | Cant. | Aprox. (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 MB de flash, 8 MB de PSRAM) | 1 | 6 a 9 |
| Pantalla 4,0" SPI 480x320 **ST7796S con táctil XPT2046** (la roja, con lector de SD) | 1 | 10 a 15 |
| Módem MMDVM_HS simplex, formato Pi Zero | 1 | 15 a 30 |
| Cable U.FL a SMA hembra de panel, unos 10 cm | 1 | 1 a 2 |
| Antena UHF con SMA macho | 1 | 2 a 4 |
| Jumpers hembra-hembra de 20 cm (una tira de 40) | 1 | 1,50 |
| Tornillos: 4 M3 x 8 (pantalla), 4 M3 x 10 (tapa), 4 M2.5 x 6 (módem) | | 1 |
| Unos 110 g de PETG | | 2,50 |

## Conexiones

Todo con jumpers hembra-hembra. Siga la tabla y verifique dos veces antes de conectar el USB.

| Señal | GPIO del ESP32 | Va a |
|---|---|---|
| Pantalla SCK / SDI (MOSI) | 12 / 11 | pantalla |
| Pantalla CS / DC / RESET / LED | 10 / 9 / 8 / 14 | pantalla |
| Táctil T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | pantalla (pines `T_`) |
| UART TX / RX del ESP32 | 17 / 18 | módem, pines 8 / 10 |
| BOOT0 / RESET del módem | 21 / 47 | módem, pines 38 / 40 |
| 5V | 5V | módem, pin 2, y VCC de la pantalla |
| 3V3 | 3V3 | módem, pin 1 |
| GND | GND | módem, pin 6, y GND de la pantalla |

El táctil tiene sus propios cables, separados de los de la pantalla. El lector de SD de la pantalla no se usa.

## 1. Imprima la caja

Tres piezas, **sin soportes**, en
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa):

| Archivo | Pieza | Impresión |
|---|---|---|
| `frente.stl` | marco y paredes: ventana de la pantalla, columnas, agujero de la antena, ventana del USB | cara hacia abajo |
| `traseira.stl` | tapa trasera: rieles del ESP32, separadores del módem, ventilación | lado exterior abajo |
| `pe.stl` | cuna inclinada 15° | base abajo |

PETG o ASA, capas de 0,2 mm, 3 paredes, 20% de relleno.

!!! tip "Mida sus módulos antes"
    La caja sigue las medidas más comunes: pantalla de 105,4 x 68 mm con agujeros M3 a 3,2 mm de los bordes,
    YD-ESP32-S3 de 64 x 28 mm, módem de 65 x 30 mm. Si su módulo es diferente, las medidas están
    al comienzo de `caixa_max.py`: cámbielas y genere los STL de nuevo con Blender.

## 2. Ármela

1. Fije la **pantalla** en las cuatro columnas del frente con tornillos M3 x 8, el vidrio hacia la ventana
   y los pines del lado izquierdo.
2. Pase el **conector SMA de panel** por el agujero de arriba, de adentro hacia afuera, y ajuste la tuerca.
3. Fije el **módem** en los separadores de la tapa con M2.5 x 6, los chips hacia adentro, y conecte el
   U.FL del cable de la antena.
4. Encaje el **ESP32** boca abajo entre los rieles de la tapa, con el USB hacia el lado de la ventana.
5. Conecte los **jumpers** según la tabla de arriba.
6. Cierre la tapa con cuatro M3 x 10 y apoye la caja en la cuna. Enrosque la antena: nunca transmita
   sin ella.

## 3. Instale el firmware

1. Abra el [instalador web](web-installer.md) en Chrome o Edge, elija **Community Edition** y la
   placa **CE Max (4" touch)**, y haga clic en **Connect and install**.
2. El hotspot crea su propia red Wi-Fi. Conéctese a ella y termine la [configuración inicial](setup.md).
3. Grabe el firmware del módem desde la página web, en **System > Firmware > MMDVM Modem Firmware**, si
   su módem vino sin él o con una versión antigua.

## 4. Calibre el táctil

Cada pantalla táctil sale de fábrica un poco diferente. Si el toque cae en el botón equivocado, calíbrela
desde la [consola serie](console.md), con el cable USB conectado a la computadora:

1. Escriba `touch`. Durante 5 segundos el hotspot muestra el valor crudo de cada toque y dónde cae en la pantalla.
2. Toque cerca de las cuatro esquinas y anote los valores de x y de y en los bordes.
3. Guarde con `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. El valor por defecto es
   `300 3800 300 3800 1 0 0`. Use `swap` 1 si al mover el dedo en horizontal cambia la y, e `invx`/`invy`
   1 si un eje está invertido.
4. `get touchcal` muestra lo que está guardado y `set touchcal default` vuelve al valor por defecto.

Un toque en la parte de arriba de la pantalla solo la despierta: los controles están en la barra de abajo, para que un
toque sin querer no elija nada en el menú. Mantener `OK` presionado casi un segundo hace lo mismo que
mantener presionada la perilla en las otras versiones.

!!! tip "Si la imagen se ve rara"
    - **Fondo blanco o colores en negativo:** cambie `CE_MAX_TFT_INVERT` a `true` en
      `src/boards/board_ce_max.h` y compile de nuevo.
    - **Imagen al revés:** `set flip 1` en la consola (el táctil gira junto).
    - **Imagen con fallas o rayas:** acorte los cables de la pantalla. Son 40 MHz pasando por jumpers.

## Lista de pruebas

Repórtelo en un issue, con fotos:

- [ ] El instalador graba y la pantalla de 4" muestra la imagen, con los colores correctos y del lado correcto.
- [ ] La barra táctil responde: `<` y `>` cambian la pantalla, `OK` confirma, `MENU` abre el menú.
- [ ] El módem se detecta y el radio habla con el hotspot.
- [ ] Los módulos caben en la caja y la tapa cierra sin apretar los cables.
- [ ] El cable USB entra por la ventana del costado con la caja en la cuna.

## Licencia

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) para la caja. Hecha por la comunidad de
radioaficionados, en memoria de Gustavo, PU4BLA. Los archivos y los scripts que los generan están en
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
