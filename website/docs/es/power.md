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

### Calibración

La carga se calcula a partir del voltaje de la celda, y cada equipo lo lee un poco distinto: el ADC
del ESP32 y el divisor de voltaje tienen tolerancias. Un equipo recién cargado podía mostrar *86 %*.
Por eso cada equipo guarda un factor de corrección, y hay tres formas de obtenerlo:

- **Solo:** tras 3 horas o más en USB la carga está completa. Al desconectar, el hotspot espera 2 minutos,
  promedia un minuto de lecturas y las toma como llena. Lo hace tras cada carga larga y promedia con
  el valor anterior, así sigue el envejecimiento de la celda.
- **Batería llena:** para hacerlo ahora, carga del todo, quita el USB y elige *Batería llena
  (calibrar)* en el menú de la perilla, el botón de la página *System* de la web o `set batcal full`
  en la [consola](console.md). Tarda unos 3 minutos; deja el USB fuera.
- **Con un multímetro (lo más exacto):** con batería, mide la celda y escribe `set batcal 4.07` (tu
  lectura) en la consola. La calibración automática nunca la sustituye.

Las lecturas tomadas mientras el hotspot transmite se descartan: el voltaje baja con la corriente
mayor, y la carga caía unos % en cada llamada. `get batcal`, la página *System* y `status` →
`battery.cal` / `battery.cal_src` muestran el factor y su origen. `set batcal default` (o *Reset to
default* en la web) vuelve a no corregir. El factor se guarda con los ajustes de hardware (NVS
`hwcal`, igual que el firmware original), así que un reset de fábrica lo conserva.

### Batería vacía

Cuando la celda queda en 3,30 V (0 %) durante 20 segundos con batería, el hotspot muestra "Vacía, apagando", lo registra, envía `battery_shutdown` por MQTT y entra en sueño profundo, con el módem retenido en reset. Agotar la celda solo terminaría en una serie de reinicios. Para volver, conecta el USB y pulsa cualquiera de los botones.

Sin celda (placa sola en USB) el hotspot muestra **USB** y no da avisos de batería. En el puerto de un ordenador, el USB se detecta por el propio puerto, así que una celda llena en el ordenador siempre muestra USB. Con un cargador de pared sigue decidiendo la tensión.

## Más batería

- Pantalla: menú de la perilla → *Brightness* (alto, medio, bajo; se guarda), *Battery saver*, *Screen off* (gira o pulsa la perilla para despertarla) o *Screen timeout* (también en el panel web).
- Servicios que no uses (MQTT, DAPNET, Telegram, WireGuard): déjalos apagados.
- Potencia RF: el valor más bajo que llegue a tu radio es más que suficiente para un hotspot de bolsillo.
