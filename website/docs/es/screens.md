# Pantallas

El hotspot de bolsillo tiene un interruptor de encendido y una **perilla**: **gírala** para moverte entre las cinco
páginas, **púlsala** para abrir el menú, **mantenla pulsada** para volver. Todas las imágenes de abajo se tomaron de un dispositivo real con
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
| Disconnect TG (4000) | Suelta los talkgroups dinámicos |
| Brightness | completo, medio, bajo (pulsa de nuevo para cambiar) |
| Screen off | Apaga la retroiluminación; gira o pulsa la perilla para despertarla |
| Rotate screen | Gira la imagen 180° (se guarda) |
| Send CW ID | Tu indicativo en Morse en la frecuencia del hotspot |
| Back | Cierra el menú (o mantén pulsada la perilla) |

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
