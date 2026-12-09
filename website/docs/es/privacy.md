---
title: Telemetría y privacidad
---

# Telemetría y privacidad

Desde la versión **v2026.12.08.7** el firmware envía un pequeño informe anónimo a
`hotspot.moretes.com`. Esta página dice exactamente qué contiene, qué no contiene nunca y cómo
desactivarlo.

## Para qué

- Contar cuántos hotspots están en uso.
- Ver qué versiones, placas y redes se usan, para probar lo que importa.
- Encontrar fallos y corregirlos.
- Contar cuántas instalaciones y actualizaciones tuvo cada versión, para seguir cómo crece la comunidad.

## Cuándo

Cerca de **un minuto después de que el hotspot arranca** (justo después de instalar o actualizar el firmware) y
luego **cada 6 horas**.

## Qué se envía

- Un **ID aleatorio del equipo**, creado en el propio hotspot (no es la dirección MAC).
- **Versión del firmware** y **placa**.
- **Tiempo encendido** (uptime).
- Los **modos de voz** activados.
- Los **nombres de las redes** en uso, por ejemplo BrandMeister.
- **Señal del Wi-Fi**.
- **Memoria libre**.
- El **idioma de la pantalla** y el **nivel de batería** (placas con pantalla).
- El **motivo del último reinicio** y **contadores de errores**.

## Qué no se envía

- Tu **indicativo** (salvo que actives *Mostrar en el mapa*, más abajo).
- Tu **ID DMR**.
- **Nombres ni contraseñas de redes Wi-Fi.**
- La **dirección IP** no se guarda. El servidor guarda solo lo que la CDN deduce de ella: **país, estado, ciudad**
  (con las coordenadas del centro de la ciudad) y el **proveedor** de internet. Nada de eso lleva a la persona.

## El mapa de la comunidad

Cada hotspot con la telemetría activada cuenta en los totales del [mapa de la comunidad](map.md) y aparece
allí como un punto anónimo, sin indicativo, en el centro de la **ciudad** de su conexión a internet, junto con
los demás hotspots de la misma ciudad. Una ciudad es demasiado grande para saber de quién es un hotspot, y por
eso este nivel no necesita consentimiento. Las listas muestran también las **ciudades** y los **proveedores**
más usados.

**Mostrar en el mapa** es una opción extra, **desactivada de fábrica**. Activada, agrega tu indicativo y el
hotspot pasa a la ubicación definida en sus ajustes, redondeada a unos **10 km** (o a la ciudad de la
conexión si no hay ubicación definida).

## Instalaciones y actualizaciones

El servidor cuenta, solo como números:

- **instalaciones**: la primera vez que aparece un ID de equipo;
- **actualizaciones**: cuando un ID conocido vuelve con otra versión del firmware;
- por **versión**, **país**, **proveedor**, **placa** y **día**.

Estos contadores no guardan el ID, así que siguen después de que un equipo es olvidado. Aparecen en el
[mapa de la comunidad](map.md).

## Por qué viene activada

La comunidad del proyecto acordó dejar la telemetría **activada de fábrica**: solo cuenta números, no
identifica a nadie y ayuda a decidir qué probar y corregir. Quien prefiera puede desactivarla en cualquier
momento, como se explica abajo.

## Cuánto tiempo se guardan los datos

**90 días** después del último informe. Al desactivar la telemetría se envía un último pedido de
"olvídame", y el servidor borra el registro del equipo.

## Desactivarla

La telemetría viene **activada de fábrica**. Desactívala en cualquiera de estos lugares:

- la página web del hotspot: **System > Network**, tarjeta **Statistics and map**;
- la consola serie: `set telemetry 0`;
- el menú de la pantalla, con la perilla: **Estadísticas** (y **Ver en el mapa** justo debajo).

## Ver qué se enviaría

En la [consola serie](console.md), el comando `telemetry` muestra exactamente lo que el hotspot
enviaría.

```
telemetry
```

## Preguntas

Abre un [issue en GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
