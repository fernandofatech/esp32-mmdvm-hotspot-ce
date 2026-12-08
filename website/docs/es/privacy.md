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

## Cuándo

Más o menos **cada 6 horas**, y una vez unos minutos después de que el hotspot arranca.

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
- La **dirección IP** no se guarda. El servidor guarda solo el país y la ciudad que la CDN deduce de
  ella.

## El mapa de la comunidad

Todo hotspot con la telemetría activada cuenta en los totales del [mapa de la comunidad](map.md) y
aparece ahí como un punto anónimo, sin indicativo: en la ciudad de su conexión a internet tal como la
ve la CDN, redondeada a unos **100 km**, junto con los demás hotspots de la misma zona.

**Mostrar en el mapa** es una opción adicional, **desactivada de fábrica**. Activada, agrega tu
indicativo, y el hotspot se ubica en la posición definida en la configuración del hotspot,
redondeada a unos **10 km** (o en la ciudad de la conexión redondeada a 10 km si no hay posición
definida).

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
