# Diagnóstico

## `diag`: la revisión rápida

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` marca algo que merece atención. Cada línea:

| Línea | Qué mirar |
|---|---|
| Wi-Fi | Señal: mejor que −60 dBm es buena; por debajo de −72 dBm espera cortes de audio |
| DNS | Si el nombre del master se resuelve. Un fallo aquí es de tu internet o de tu DNS, no de la red |
| Network | Estado de la sesión, y el paso y la antigüedad del último rechazo (ver [Redes](networks.md#login-problems)) |
| Latency | Tiempo de ping al master. Por encima de 250 ms la red está lejos o internet está saturado |
| Audio | *Underruns*: el módem se quedó sin tramas de voz en medio de una llamada (audio entrecortado). *Dropped*: nuestra cola se desbordó. *Overlapping*: llegó un segundo flujo mientras uno se estaba reproduciendo y se ignoró |
| Modem | La versión del firmware MMDVM_HS. "no answer" significa que el hat no se está comunicando con el ESP32 |
| Memory | La RAM interna libre más baja desde el arranque. Por debajo de 20 KB empiezan los fallos |
| Security | Se ignoraron paquetes de direcciones distintas a la del master |

## `stats`: los contadores

`stats` imprime JSON con todo lo ocurrido desde el arranque:

| Campo | Significado |
|---|---|
| `server`, `master_ip`, `connected_s` | Dónde, con qué dirección y durante cuánto tiempo está conectado |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Historial de inicios de sesión |
| `dns_failures` | Consultas del nombre del master que fallaron |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive y tiempo de ida y vuelta |
| `rx_packets`, `tx_packets`, `tx_errors` | Paquetes desde y hacia el master |
| `foreign_packets` | Paquetes de otras direcciones (ignorados) |
| `net_calls`, `net_frames` | Llamadas y tramas de voz recibidas de la red |
| `net_queue_drops`, `net_contention` | Tramas perdidas por cola llena, flujos superpuestos ignorados |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Cortes de audio en la radio, respuestas de estado del módem que nunca llegaron, tamaño de la cola del módem |

## Registros

- Consola: `log on` para el registro en vivo, `logs 100` para las últimas líneas.
- Página web: *Serial Monitor*.
- MQTT: cada llamada y evento se publica cuando MQTT está configurado.

## Prueba de jitter de red

!!! tip "Pedido por los usuarios"
    ¿Tu internet es lo bastante buena para DMR? El hotspot hace ping al master DMR una vez por
    segundo durante 30 segundos y responde con palabras sencillas.

Iníciala en la página web (**Información → Estado del sistema**, tarjeta **Diagnóstico**,
*Ejecutar prueba de jitter*) o con `jitter` en la consola serie: el resultado llega a los 30 segundos
más o menos, y `jitter result` lo vuelve a mostrar después.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Resultado | Cuándo |
|---|---|
| Buena para voz | Menos del 2 % perdido, media por debajo de 200 ms y jitter por debajo de 40 ms |
| Puede sonar robótica | Hasta 10 % perdido, media hasta 400 ms o jitter hasta 100 ms |
| Mala | Peor que eso, o ninguna respuesta |

El *jitter* es cuánto cambia el tiempo de ida y vuelta de un ping al siguiente. El hotspot guarda un
poco de audio en búfer, así que un camino estable importa más que uno rápido. Haz la prueba cuando
nadie esté hablando. Necesita conexión a un master Homebrew (no funciona en un relé ESP-NOW).

## Archivo de soporte

!!! tip "Pedido por los usuarios"
    Un solo archivo con todo lo necesario para ayudarte, seguro para compartir.

**Información → Estado del sistema → Diagnóstico → Descargar archivo de soporte** descarga
`support-<indicativo>-<versión>-<fecha>.txt` con la versión, la placa, el tiempo encendido y el
motivo del último reinicio, la salida de `status`, `diag` y `stats`, la última prueba de jitter, el
estado de APRS, todos los ajustes y el registro reciente. Cada contraseña, clave y token (Wi-Fi, web,
DMR, MQTT, Telegram, DAPNET, WireGuard, OTA) se reemplaza por *(set, redacted)*: por patrón de nombre
y por una lista fija, así que un ajuste nuevo también queda cubierto. El archivo sigue teniendo tu
indicativo, ID DMR, nombres de redes Wi-Fi, ubicación y direcciones IP: léelo antes de publicarlo y
quita lo que prefieras. `support` en la consola imprime el mismo texto.

## Reportar un problema

Por favor adjunta la salida de `status`, `diag` y `stats`, y `logs 100` de alrededor del momento en que
ocurrió, al [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
No contienen contraseñas. Quita tus direcciones IP si lo prefieres.
Lo más fácil: adjunta el [archivo de soporte](diagnostics.md) descrito arriba, que contiene todo esto.
