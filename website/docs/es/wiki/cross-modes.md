---
description: "Modos cruzados en el ESP32 MMDVM Hotspot CE: una radio Yaesu C4FM en DN en un talkgroup DMR (C4FM > DMR), cómo funciona, qué no puede hacer, y paso a paso."
---

# Modos cruzados

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-es.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Ajustes rápidos</p>
<div class="ce-quick__item"><span>Frecuencia</span><strong>434.000 MHz</strong><small>simplex, valor de fábrica del hotspot</small></div>
<div class="ce-quick__item"><span>Acceso de la radio</span><strong>DN · DG-ID 00</strong><small>solo modo DN, no VW</small></div>
<div class="ce-quick__item"><span>Tu identidad</span><strong>DMR ID</strong><small>el del hotspot, de DMR Mode</small></div>
<div class="ce-quick__item"><span>Dónde hablar</span><strong>DMR TG</strong><small>un talkgroup DMR, por ejemplo TG 91</small></div>
</div>

Un modo cruzado deja que una radio de un modo hable en la red de otro. Este hotspot tiene uno:
**C4FM > DMR**, una radio Yaesu System Fusion en un talkgroup DMR. La guía completa, con la solución de
problemas y los contadores, es [Radio C4FM en talkgroups DMR](../crossmode.md); esta página es el
resumen.

## Qué es { #what-it-is }

En un Pi-Star el mismo trabajo lo hace YSF2DMR, un programa de Jonathan Naylor G4KLX y Andy Uribe CA6JAU
(la colección MMDVM_CM). Funciona porque C4FM en modo **DN** (modo V/D 2) y DMR llevan el mismo códec de
voz, AMBE+2, con distinta corrección de errores y distinta estructura de tramas. El hotspot pasa los bits
de voz de un formato al otro: el audio nunca se decodifica, así que no se pierde calidad y no hace falta
un chip vocoder. El código de este firmware es nuevo; MMDVM_CM se usó para comprobar la disposición de
los bits y para generar los vectores de prueba.

Los modos con códecs distintos no se pueden unir así. C4FM **VW** (velocidad completa, IMBE) necesitaría
un chip vocoder para pasar a DMR, así que el hotspot no lo convierte, y tampoco se unen a DMR D-STAR
(AMBE), P25 (IMBE) ni M17 (Codec 2).

| Modo cruzado | En este hotspot | Notas |
|---|---|---|
| C4FM (DN) > talkgroup DMR | **Sí** | Un talkgroup a la vez, TS2, llamadas de grupo, el login DMR del hotspot |
| C4FM (VW) > DMR | No | Códec distinto: la pantalla te pide poner la radio en DN |
| Radio DMR > reflector YSF (DMR2YSF) | No | No está en este firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 y otros | No | No están en este firmware |
| D-STAR o DMR en un reflector XLX | No es un modo cruzado | Cada radio usa su propio modo. Algunos reflectores XLX unen a usuarios de D-STAR, DMR y YSF de su lado; eso lo hace el reflector, no el hotspot |

## Compatibilidad { #compatibility }

* **Radios:** cualquier radio Yaesu System Fusion que pueda transmitir en **DN**. Ver la lista de radios
  en la [página de C4FM](c4fm.md#compatibility).
* **Redes:** la red DMR en la que el hotspot ya inicia sesión: BrandMeister, TGIF, FreeDMR, ADN,
  SystemX, DMR+ (ver [Redes](../networks.md)). No soportado: el *ESP-NOW relay* (un segundo hotspot sin
  login propio).
* **Qué llega a la radio:** las llamadas del talkgroup elegido. Las llamadas de otros talkgroups y las
  llamadas privadas no se pasan a la radio. La radio muestra el indicativo de la estación DMR (de la
  búsqueda en RadioID), o su DMR ID mientras el nombre todavía no se conoce.
* **Identidad:** tus llamadas salen con el DMR ID del hotspot (el de *Modo DMR*).

!!! warning "Probado a medias en el aire"
    DMR a C4FM se probó en el aire (TG 91 de BrandMeister a una radio C4FM). C4FM a DMR desde una radio
    Yaesu real todavía no se ha probado en el aire. Si lo pruebas, cuéntanoslo en [Ayuda](../help.md).

## Uso en el hotspot { #using-it-on-the-hotspot }

Primero haz que DMR funcione: el modo cruzado usa el DMR ID, la red, la contraseña y el código de color
de *Modo DMR*. La pantalla tiene que decir *CONECTADO* en DMR antes de seguir.

**En la pantalla**

1. Pulsa la perilla → *Modo: ...* → *C4FM > DMR*.
2. Pulsa la perilla → *Talkgroup C4FM > DMR*: elige uno de tus favoritos DMR o *Escribir un número*.
   La página dice entonces *Talkgroup 91  -  radio en DN* (con tu número), y el hotspot enlaza el
   talkgroup en el acto.

**En la página web**

1. *Modos → C4FM a DMR* → *Hacer de C4FM a DMR el modo activo*.
2. *Talkgroup DMR*: escribe el número y pulsa *Usar este talkgroup*, o *Usar* junto a un favorito.
3. La tarjeta *Estado del modo cruzado* muestra el talkgroup, la red DMR y los contadores.

**En la consola serie**

```text
xmode tg 91        talkgroup 91 (se guarda, y se enlaza enseguida si el modo está activo)
mode ysf2dmr       cambia a C4FM > DMR (o: xmode on)
xmode              talkgroup, estado de la red DMR y contadores
mode dmr           vuelve a DMR, el login DMR sigue activo
```

El nivel de TX, el tiempo de espera y la desviación baja vienen de *Modo YSF → Ajustes YSF*, porque en
este modo el módem trabaja en C4FM.

## Configurar la radio { #setting-up-the-radio }

Cualquier radio Yaesu C4FM, con este ejemplo práctico para los valores por defecto del hotspot:

| Ajuste | Valor |
|---|---|
| Frecuencia | 434.000 MHz, símplex (sin desplazamiento) |
| Modo | **DN** (pulsa la tecla D/X o MODE hasta que la pantalla muestre DN; ni VW ni FM) |
| DG-ID | 00 para TX y RX (o DG-ID desactivado) |
| Potencia | el nivel más bajo |
| Wires-X | no se usa |

Luego transmite: la pantalla muestra tu indicativo, *TG 91* y RX. Cuando sueltas el PTT, la llamada DMR
termina en el mismo momento. Los pasos detallados de la radio para FT5D, FT3D y FTM-300D están en la
[página de C4FM](c4fm.md#setting-up-the-radio).

## Para saber más { #go-deeper }

* [Radio C4FM en talkgroups DMR](../crossmode.md): la guía completa, la solución de problemas y los
  contadores.
* [MMDVM_CM (YSF2DMR y los demás programas de modo cruzado)](https://github.com/juribeparada/MMDVM_CM) de
  CA6JAU y G4KLX.
* [Modos de voz](../voice-modes.md) y [Redes](../networks.md) en este sitio.
