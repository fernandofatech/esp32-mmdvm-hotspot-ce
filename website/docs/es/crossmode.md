# Radio C4FM en talkgroups DMR

!!! tip "A pedido de los usuarios"
    El modo cruzado **C4FM > DMR** permite que una radio Yaesu C4FM (System Fusion) hable en un talkgroup
    DMR, como el programa YSF2DMR en un Pi-Star. El hotspot usa la red DMR que ya configuraste:
    BrandMeister, TGIF, FreeDMR o cualquier otro master de [Redes](networks.md). No hay un segundo login.

!!! warning "Probado a medias en el aire"
    La conversión se probó en una computadora contra el programa de referencia, bit a bit, en los dos
    sentidos. En el aire, **DMR a C4FM** funciona: las llamadas del TG 91 de BrandMeister salieron del
    hotspot como C4FM sin errores de códec. **C4FM a DMR** (una radio Yaesu real hablando) todavía no se
    ha probado en el aire. Si lo pruebas, cuéntanos cómo fue en [Ayuda](help.md).

## Cómo funciona

DMR y C4FM en **DN** (digital estrecho, modo V/D 2) usan el mismo códec de voz (AMBE+2). El hotspot solo
pasa los bits de voz de un formato de radio al otro, así que el audio no se decodifica ni se vuelve a
codificar y no se pierde calidad.

**VW** (voz ancha, también llamado FR) usa otro códec. No se puede convertir a DMR sin un chip vocoder,
y el hotspot no lo tiene. Cuando la radio envía VW, no sale nada a la red y la pantalla, el registro y
la página web dicen: *pon la radio en DN*.

* Tus llamadas van a **un talkgroup** en el **time slot 2** como llamada de grupo, con el **DMR ID del
  hotspot** (el de *DMR Mode*).
* Las llamadas de ese talkgroup vuelven a la radio. La radio muestra el indicativo de la estación DMR
  (según la búsqueda en RadioID), o su DMR ID mientras el nombre aún no se conoce.
* Solo un talkgroup a la vez. Las llamadas de otros talkgroups y las llamadas privadas no se pasan a la
  radio.

## Paso a paso

### 1. Configura DMR primero

El modo cruzado usa los ajustes de DMR: DMR ID, red, contraseña y la frecuencia del hotspot. Comprueba
que el hotspot inicia sesión en la red DMR en *DMR Mode* antes de seguir (la pantalla dice
*CONNECTED*).

!!! note
    El modo *ESP-NOW relay* (un segundo hotspot sin login propio) no está soportado: el modo cruzado
    necesita su propio login en la red DMR.

### 2. Pon la radio en DN

En la radio Yaesu:

* sintoniza un canal en la **frecuencia del hotspot** (la misma frecuencia de RX y TX, símplex);
* pulsa la tecla **D/X** o **MODE** hasta que la pantalla muestre **DN** (ni VW ni FM);
* pon el **DG-ID en 00** (o desactiva el DG-ID).

El GPS de la radio no molesta. Wires-X no se usa.

### 3. Elige el modo

* **Pantalla:** pulsa la perilla, elige *Modo* y luego *C4FM > DMR*.
* **Página web:** *Modos, C4FM a DMR*, luego *Hacer de C4FM a DMR el modo activo*. El selector *Modo
  activo* del panel también sirve.
* **Consola:** `mode ysf2dmr` (o `xmode on`).

La elección se mantiene tras reiniciar. Volver a DMR (`mode dmr`) conserva el login DMR; cualquier otro
modo cierra la sesión en la red DMR como antes.

### 4. Elige el talkgroup

* **Pantalla:** pulsa la perilla, elige *Talkgroup C4FM > DMR* y luego uno de tus talkgroups DMR
  favoritos o *Escribir un número*.
* **Página web:** *C4FM a DMR, Talkgroup DMR*: escribe el número y pulsa *Usar este talkgroup*, o *Usar*
  junto a uno de tus favoritos.
* **Consola:** `xmode tg 91`.

El talkgroup se guarda. Cuando el modo está activo, el hotspot enlaza el talkgroup en la red de
inmediato (una llamada corta, igual que el elemento *Link TG* del menú), así lo escuchas antes de
hablar. Se vuelve a enlazar después de cada nuevo inicio de sesión en la red.

### 5. Habla

Pulsa el PTT en DN. La pantalla muestra tu indicativo, *TG 91* y RX. Suelta el PTT: la llamada termina en
DMR al mismo tiempo. Las llamadas del talkgroup se envían a la radio (TX en la pantalla).

## Ajustes

El nivel de TX, el tiempo de espera y la desviación baja son los de *Modo YSF → Ajustes YSF*: en este
modo el módem trabaja en C4FM. El código de color, el DMR ID y la red son los de *DMR Mode*.

## Solución de problemas

| Lo que ves | Por qué, y qué hacer |
|---|---|
| *La radio no está en DN* | La radio envía VW (FR) o el modo V/D 1. Ponla en DN. |
| No sale nada a la red, nota *ningún talkgroup elegido* | Elige un talkgroup (paso 4). |
| Nota *red DMR no conectada* | El login DMR está caído: ver [Problemas de inicio de sesión](networks.md#login-problems). |
| No escuchas nada del talkgroup | Comprueba que el talkgroup tenga tráfico. En BrandMeister un talkgroup dinámico se suelta tras 15 minutos sin una llamada desde el hotspot: elígelo otra vez, o hazlo estático en SelfCare. |
| Las otras estaciones oyen la llamada cortada al principio | El primer medio segundo se puede perder mientras la red enlaza el talkgroup. Espera un momento después de elegirlo. |

La página web *C4FM a DMR* y el comando de consola `xmode` muestran los contadores: llamadas en cada
sentido, tramas que no eran DN, llamadas de otros talkgroups, descartes de la cola.

## Créditos

La idea y el flujo de llamada siguen a **YSF2DMR** de Jonathan Naylor G4KLX y Andy Uribe CA6JAU
(MMDVM_CM). El código de este firmware es nuevo; MMDVM_CM se usó para comprobar la disposición de los
bits y para generar los vectores de prueba.
