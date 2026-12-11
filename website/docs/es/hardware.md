# Arma el tuyo

!!! tip "Pedido de los usuarios"
    Esta página se escribió a pedido de usuarios que querían armar el hotspot por su cuenta.

El hotspot son dos placas que se comunican por una línea serie: un **ESP32-S3 con pantalla a color** que
ejecuta este firmware (Wi-Fi, red, pantalla, página web) y un **módem MMDVM_HS** que se encarga de la
parte de radio (el mismo módem de los hotspots Pi-Star). Puedes comprarlas por separado y unirlas con
ocho cables, o comprar el hotspot de bolsillo ya armado, que trae las dos dentro.

## Cómo funciona

![Cómo funciona el hotspot: radio, módem, ESP32-S3, Wi-Fi y la red DMR](../assets/diagrams/architecture.svg)

Qué hace cada parte:

| Parte | Función |
|---|---|
| **Radio DMR** | Tu portátil o móvil, programado con la frecuencia, el color code, el slot y el talkgroup del hotspot ([Configuración](setup.md)). |
| **Módem MMDVM_HS** | Recibe y transmite DMR en UHF con muy poca potencia (unos milivatios, para la misma habitación o la misma casa). Su STM32 ejecuta el firmware abierto MMDVM_HS de CA6JAU y convierte la RF en tramas DMR y viceversa. |
| **ESP32-S3** | Ejecuta este firmware: habla con el módem por la línea serie, entra en la red DMR por Wi-Fi, encamina las tramas de voz en ambos sentidos, dibuja la pantalla y sirve la página web. |
| **Pantalla y perilla** | Muestran quién habla, el estado de la red y el menú; la perilla lo controla todo sin teléfono ([Pantallas](screens.md)). |
| **Batería** | Opcional. La T-Display-S3 la carga por USB y mide su tensión ([Energía](power.md)). |
| **Red DMR** | El hotspot entra como cualquier repetidor Homebrew ([Redes](networks.md)). |

Una llamada, paso a paso: pulsas el PTT de la radio → el módem recibe la RF y entrega tramas DMR al
ESP32 → el ESP32 las envía por internet a la red → la red las reparte a todos los del talkgroup. Las
llamadas que llegan de la red hacen el mismo camino al revés y salen del módem hacia tu radio.

## Opción 1: el hotspot de bolsillo ya armado

En internet se vende un hotspot de bolsillo con pantalla a color de 1,9", perilla y batería, que suele
anunciarse como "ESP32 MMDVM hotspot 1.9 inch LCD". Por dentro es el mismo diseño de la opción 2: un
módulo ESP32-S3 con el pinout de la LilyGO T-Display-S3 (marcado "JumboSPOT ESP32 V1.0") y un módem
MMDVM_HS simplex. Este firmware funciona en él: instálalo desde la página [Instalación](install.md).

!!! warning
    Esos aparatos los venden terceros con una copia modificada del firmware de PD2EMC y PD8JO, sin
    permiso de los autores (ver [Créditos](credits.md)). Este proyecto no vende nada y no tiene relación
    con esos vendedores. Si puedes, arma el tuyo.

!!! info "Agotado (diciembre de 2026)"
    El anuncio habitual de este modelo en AliExpress está agotado, así que los enlaces que encuentres pueden ya no funcionar. Muchas unidades ya se usan con este firmware, y la comunidad pidió al vendedor que vuelva a ofrecerlo. Mientras tanto, arma el tuyo (opción 2) o usa las placas abiertas de este proyecto ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    Lo vendía [Selected Tool Store en AliExpress](https://a.aliexpress.com/_Evji2mA). Es un equipo muy bueno: si quieres uno, contacta con la tienda y pide que vuelva a venderlo. El firmware es gratuito y se instala desde el navegador en pocos minutos. Este es un proyecto de la comunidad: buscamos el amor por la radioafición, no el lucro.

## Opción 2: ármalo con piezas sueltas

### Lista de compras

| Cant. | Pieza | Qué buscar | Ejemplo |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | La versión **LCD 1,9" sencilla** (no AMOLED, no Touch, no Long). ESP32-S3 con 16 MB de flash y 8 MB de PSRAM. Pídela **con los pines soldados** si no sueldas. | [Tienda LILYGO en AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **Módem MMDVM_HS, simplex** | "MMDVM jumbospot simplex", "MMDVM_HS_Hat" para Raspberry Pi, **UHF** (430–440 MHz). Un chip ADF7021. Solo la placa o el kit con antena; no necesitas la Raspberry Pi, la OLED ni la caja. Las placas duplex (dos chips) aún no son compatibles. | [Placa](https://www.aliexpress.com/item/4000970674794.html), [kit con antena](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **Antena UHF** | Antena SMA pequeña para 430–440 MHz. Suele venir con el módem. | |
| 1 | **Encoder rotativo con pulsador** | EC11, 5 pines (A, B, C y dos del pulsador). Opcional pero recomendado: sin él usas los dos botones de la T-Display-S3. | [EC11 suelto](https://www.aliexpress.us/item/3256805559743740.html), [módulo EC11](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Batería Li-ion/LiPo** | Opcional. 3,7 V de una celda con conector **JST 1.25 mm** de 2 pines (el de la T-Display-S3); de 500 a 1500 mAh sobra. **Comprueba la polaridad** con la placa antes de conectarla: las baterías baratas la traen invertida. | [Buscar en AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Cables de puente** | Cables Dupont hembra-hembra, o cable fino si sueldas. | |

Los enlaces son ejemplos, no recomendaciones de un vendedor: los anuncios cambian a menudo, así que
revisa la descripción y las fotos antes de comprar. Los precios suelen rondar los 25 USD por la
T-Display-S3 y de 10 a 15 USD por el módem.

### Conexiones

El módem tiene un conector de 40 pines de Raspberry Pi. Solo se usan seis. El pin 1 es el del pad
cuadrado (o marcado "1"); los pines impares están en una fila y los pares en la otra.

![Conexión de la T-Display-S3 al módem MMDVM_HS y al encoder rotativo](../assets/diagrams/wiring.svg)

| T-Display-S3 | Va a | Notas |
|---|---|---|
| GPIO 43 | pin 8 del módem | El ESP32 transmite, el módem recibe (115200 baudios) |
| GPIO 44 | pin 10 del módem | El módem transmite, el ESP32 recibe |
| GPIO 17 | pin 38 del módem | BOOT0 del módem: solo se usa para actualizar el firmware del módem desde la página web |
| GPIO 18 | pin 40 del módem | RESET del módem: el hotspot reinicia el módem en cada arranque |
| 3V3 | pin 1 del módem | Alimenta el módem (consume bastante menos de 100 mA) |
| GND | pin 6 del módem | Masa común |
| GPIO 2 | encoder A | El firmware activa los pull-ups internos, no hacen falta resistencias |
| GPIO 1 | encoder B | Si la perilla gira al revés, intercambia A y B |
| GPIO 0 | pulsador del encoder | El otro pin del pulsador va a GND. Es el mismo pin del botón BOOT |
| GND | encoder C | Pin común, el del medio de los tres |

!!! note
    GPIO 0 también es el botón BOOT. Si la perilla está pulsada cuando la placa arranca, el ESP32 entra
    en modo descarga en lugar del hotspot; basta con soltarla y pulsar RESET.

Estos son los valores por defecto del firmware y los mismos pines del hotspot ya armado. Si cableas de
otra forma, cámbialos en la página web en **Settings → Hardware Settings**.

### Montaje

1. **Conecta y prueba antes de cerrar nada.** Conecta la T-Display-S3 al ordenador por USB-C.
2. **Instala el firmware** con el [instalador en línea](web-installer.md) (elige la versión TFT 1,9" / LilyGO).
3. **Conéctalo al Wi-Fi** y configura tu indicativo y tu DMR ID ([Configuración](setup.md)).
4. **Comprueba el módem.** La pantalla de estado no debe mostrar **NO MODEM**; en la página web, el
   firmware del módem aparece como `MMDVM_HS_Hat-v1.x.x`. Si dice NO MODEM, revisa primero los pines 8 y
   10 (TX y RX van cruzados: el TX del ESP32 va al RX del módem).
5. **Enrosca la antena antes de cualquier transmisión.** Transmitir sin antena puede dañar el módem.
6. **Programa tu radio** con la frecuencia, el color code y el slot que muestra la pantalla
   **Radio setup** del hotspot, y haz una llamada de prueba en el TG 91 o en un talkgroup de eco (parrot).
7. **Ciérralo.** Sirve una caja de proyectos pequeña o una carcasa impresa en 3D; deja la antena fuera
   de cualquier caja metálica.

!!! warning "Licencia y frecuencias"
    Es un equipo de radioaficionado: necesitas licencia de radioaficionado para transmitir, y la
    frecuencia debe estar dentro de la banda de aficionados de tu país y de su plan de banda para hotspots
    de voz digital. El firmware es gratuito para radioaficionados con licencia, solo para uso no comercial
    (ver [Créditos](credits.md)).

## La placa CE Lite (la más barata)

Una placa sencilla de 98 x 74 mm, solo con componentes de agujero pasante (basta un soldador común), que
recibe tres módulos ya armados: un ESP32-S3-DevKitC-1 N16R8, el mismo módem MMDVM_HS y una pantalla SPI
de 1,9" de 8 pines con el mismo panel que la T-Display-S3. Cuesta unos US$ 24 a 45 por hotspot, casi
todo el módem y el DevKit, y no lleva batería (funciona por USB). En el instalador, elige **CE Lite**.
Archivos, lista de piezas y montaje: [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). Todavía es un diseño: aún no se ha
fabricado ninguna placa. Página completa, con fotos, caja y vídeo: [CE Lite](ce-lite.md).

## La CE Max (pantalla de 4" táctil)

Una versión de escritorio sin ninguna placa que fabricar: YD-ESP32-S3 N16R8, pantalla SPI de 4" (480 x 320)
táctil y el módem MMDVM_HS, conectados con cables dupont en una caja impresa en 3D. Cuesta unos US$ 40 a 60.
En el instalador, elige **CE Max (4" touch)**. Todavía es un proyecto: nadie ha montado una. Página completa: [CE Max](ce-max.md).

## Otras placas

El firmware también funciona en la placa ETH-Elite ESP32-S3, con OLED y puerto Ethernet opcional
(versión `eth-elite`). Todos los GPIO de ambas placas están en
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
¿Lo armaste en otra placa? Abre un issue con los detalles para poder añadirla
([Contribuir](contributing.md)).
