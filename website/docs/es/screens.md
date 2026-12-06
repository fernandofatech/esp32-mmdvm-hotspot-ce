# Pantallas

El hotspot de bolsillo tiene un interruptor de encendido y una **perilla**: **gírala** para moverte entre las cinco
páginas, **púlsala** para abrir el menú, **mantenla pulsada** para volver. Los puntos de la parte inferior indican cuál de las cinco páginas se muestra. Todas las imágenes de abajo se tomaron de un dispositivo real con
`tools/screenshot.py`, usando estaciones de ejemplo (`set privacy 1` y `demo`).

## Durante una llamada

![Call](../assets/screens/tft-call.png){ width="480" }

Quién está hablando (indicativo, nombre, ciudad, país y bandera), el talkgroup y la ranura de tiempo, cuánto
lleva la llamada, y una línea en el mapa mundial desde tu hotspot hasta la estación. **TX** arriba
significa que el hotspot está transmitiendo a tu radio.

## En reposo

![Idle](../assets/screens/tft-idle.png){ width="480" }

La última estación escuchada permanece en la pantalla con la hora en que se escuchó.

## Llamadas recientes

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Red

![Network](../assets/screens/tft-network.png){ width="480" }

Estado de la conexión y master, los modos activos, red Wi-Fi, señal y dirección.

## Sistema

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

| Lista | Elección | Enlazado |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Perilla → menú → *Talkgroups*: gira para moverte, **pulsa** para enlazar. El punto verde marca el talkgroup
enlazado. Para soltarlos todos: menú → *Disconnect TG (4000)*. Ver [Talkgroups](talkgroups.md).

## Menú de la perilla

![Menu](../assets/screens/tft-menu.png){ width="480" }

| Elemento | Qué hace |
|---|---|
| Talkgroups | Elige un favorito y lo enlaza |
| Disconnect TG (4000) | Suelta los talkgroups dinámicos (muestra el enlazado, p. ej. *Disconnect TG 724*) |
| Web page (QR code) | Muestra un código QR: apunta la cámara del teléfono para abrir el panel web |
| Brightness | alto, medio, bajo (pulsa de nuevo para cambiar) |
| Screen off | Apaga la retroiluminación; gira o pulsa la perilla para despertarla |
| Screen timeout | nunca, 1, 5, 15 o 30 minutos sin uso (se guarda) |
| Rotate screen | Gira la imagen 180° (se guarda) |
| Send CW ID | Tu indicativo en Morse en la frecuencia del hotspot |
| Restart hotspot | Pulsa dos veces para confirmar |
| Back | Cierra el menú (o mantén pulsada la perilla) |

El menú se desplaza; la barra de la derecha muestra dónde estás. Se abre en el último elemento que usaste y
se cierra solo tras 15 segundos sin uso.

## Código QR de la página web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Sin teclear ninguna dirección IP: abre el menú, elige *Web page (QR code)* y apunta la cámara del teléfono a la
pantalla. Si el hotspot está en su propio punto de acceso (primera configuración), conéctate antes a su Wi-Fi.

## Interfaz web

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode*: red, puerto, contraseña (nunca se vuelve a mostrar una vez guardada), master de respaldo, opciones,
y la tarjeta **Talkgroups** con favoritos, el catálogo de BrandMeister, el botón de desconexión y
"un talkgroup a la vez".

## Tus propias capturas de pantalla

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
