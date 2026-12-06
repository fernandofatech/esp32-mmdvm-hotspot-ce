# Energía y batería

El hotspot funciona mucho tiempo con su batería cuando no trabaja a fondo. Tres perfiles:

| Perfil | CPU | Wi-Fi | Úsalo cuando |
|---|---|---|---|
| `performance` | 240 MHz siempre | nunca duerme | Conectado a la corriente, latencia mínima |
| `balanced` (por defecto) | 240 MHz mientras trabaja, 80 MHz en reposo | reposo ligero del módem | Uso diario |
| `saver` | igual que balanced | reposo profundo mientras está inactivo | Días largos con batería. Los primeros paquetes de una llamada pueden llegar tarde: en nuestras pruebas el audio de red tuvo más cortes |

*Trabajando* significa una llamada en la radio o desde la red, alguien usando la página web o la consola,
o una actualización. Después de 20 segundos sin nada de eso el hotspot queda *inactivo*.

Cámbialo con `power saver` en la consola. `status` muestra el perfil, el reloj de la CPU y si el
hotspot está inactivo.

## Batería

La página *System* muestra el voltaje, la carga y, tras unos 10 minutos con batería, una estimación del
tiempo restante (*~3h20 left*). La consola también la tiene: `status` → `battery.remaining_min`.

- **Battery saver** (menú de la perilla, activado por defecto): con batería el brillo *alto* pasa a
  *medio*; vuelve a alto al conectar el cable.
- **Avisos** al 15 % y al 5 %: un mensaje en la pantalla, una línea en el registro y, con MQTT activo,
  un evento.

## Más batería

- Pantalla: menú de la perilla → *Brightness* (alto, medio, bajo; se guarda), *Battery saver*, *Screen off* (gira o pulsa la perilla para despertarla) o *Screen timeout* (también en el panel web).
- Servicios que no uses (MQTT, DAPNET, Telegram, WireGuard): déjalos apagados.
- Potencia RF: el valor más bajo que llegue a tu radio es más que suficiente para un hotspot de bolsillo.
