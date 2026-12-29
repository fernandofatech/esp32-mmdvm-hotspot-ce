# Consola serie

Conecta el hotspot por USB y abre cualquier terminal serie a **115200 baudios**. Escribe `help`. La consola
no necesita contraseña: el acceso físico al puerto USB es la autorización. Los secretos nunca se imprimen.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Comandos

| Comando | Qué hace |
|---|---|
| `help` | Lista de comandos |
| `version` | La versión de la Community Edition de este firmware (indícala al reportar un error) |
| `status` | Una línea de JSON: firmware, memoria, Wi-Fi, red, frecuencias, batería |
| `stats` | Contadores de red y audio en JSON (ver [Diagnóstico](diagnostics.md)) |
| `telemetry` · `telemetry send` | Muestra exactamente lo que envía el ping anónimo y el último resultado; `send` lo envía ahora. `set telemetry 0` lo apaga, `set map 1` muestra tu indicativo en el mapa ([Telemetría y privacidad](privacy.md)) |
| `diag` | Revisión legible: Wi-Fi, DNS, master, latencia, audio, módem, memoria |
| `jitter` · `jitter result` | Prueba de ping de 30 s al master DMR: latencia, jitter, pings perdidos y un resultado ([Diagnóstico](diagnostics.md)) |
| `support` | El archivo de soporte para reportes de error, sin ningún secreto ([Diagnóstico](diagnostics.md)) |
| `aprs` · `aprs now` | Informe de posición APRS-IS: estado y último resultado, o enviar uno ahora ([Redes](networks.md)) |
| `log on` / `log off` | Mostrar u ocultar el registro en vivo en este puerto |
| `logs [n]` | Las últimas *n* líneas del registro (40 por defecto) |
| `wifi list` | Redes guardadas (sin contraseñas); `*` marca la que está en uso |
| `wifi use <slot>` | Conecta ahora a la red guardada en esa ranura |
| `wifi scan` | Redes al alcance, con señal y canal |
| `wifi add <ssid> [password]` | Guarda una red en la primera ranura libre. Usa comillas en los nombres con espacios |
| `wifi del <slot>` | Borra la ranura 0–5 |
| `get <key>` / `set <key> <value>` | Leer o cambiar un ajuste (se guarda al instante) |
| `reconnect` | Iniciar sesión de nuevo en la red DMR |
| `tg <number>` | Enlazar un talkgroup |
| `private <call>` · `private <id>` · `private off` | Modo llamada privada: las llamadas de tu radio van a esa estación ([Talkgroups](talkgroups.md)) |
| `bm static` | Talkgroups estáticos (y dinámicos) del hotspot en BrandMeister o TGIF ([gestor de BrandMeister](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Añade o quita un talkgroup estático (slot 2 si no se indica) |
| `bm drop` | Suelta los talkgroups dinámicos por la API de BrandMeister |
| `unlink` | Soltar los talkgroups dinámicos (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoritos |
| `profile [list]` | Perfiles guardados (red, servidor, frecuencias, talkgroup); `*` marca el activo. Contraseñas solo como *set* / *not set* ([Redes](networks.md#perfiles)) |
| `profile save <n> [nombre]` | Guarda los ajustes actuales de red y radio como perfil 1–5 |
| `profile load <n>` | Aplica el perfil *n*, lo guarda como ajustes actuales y reconecta (sin reiniciar) |
| `profile rename <n> <nombre>` · `profile del <n>` | Renombra o borra un perfil |
| `hose [all\|country]` | Talkgroups de BrandMeister con actividad ahora (la página BM AHORA), primero las llamadas en curso; `all` / `country` cambian el filtro. Se conecta al flujo unos 15 s ([Pantallas](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Perfil de energía |
| `today` | Llamadas, tiempo en el aire y talkgroups más activos de hoy, en JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|off]` | Muestra o cambia el modo de voz activo (sin reiniciar), con los contadores del módem |
| `ysf [link <n\|nombre\|host:puerto>\|unlink\|find <texto>\|fav [<n>]]` | YSF: reflector, estado del enlace, últimas llamadas y paquetes recibidos/enviados; enlazar, desenlazar, buscar en la lista, favoritos ([Redes](networks.md#ysf-system-fusion)) |
| `dstar [link <refl> <módulo>\|unlink\|find <texto>\|fav [<refl> <módulo>]\|module <A-Z>]` | D-Star: reflector, estado del enlace, contadores y últimas llamadas; enlazar (`dstar link XLX123 B`), desenlazar, buscar en la lista, favoritos, módulo de este hotspot ([Redes](networks.md#d-star)) |
| `m17 [link <refl> <módulo>\|host <refl> <host> [puerto] <módulo>\|unlink\|parrot\|find <texto>\|suffix <letra>\|txl <n>]` | M17: reflector, estado del enlace, contadores y últimas llamadas; enlazar (`m17 link M17-XOR C`), enlazar un reflector que no está en la lista, desenlazar, prueba de loro, buscar en la lista, sufijo del hotspot, nivel de TX ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [host:puerto]\|unlink\|find <texto>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN: talkgroup, estado del enlace, últimas llamadas y paquetes recibidos/enviados; enlazar, desenlazar, buscar en la lista, favoritos, seguir la radio. `p25 nac <hex>` y `nxdn ran <n>` fijan el código de acceso de tu radio ([Redes](networks.md#p25)) |
| `update [check\|install]` | Actualización en línea: estado, consultar GitHub, instalar la última versión ([Actualización](update.md)) |
| `txtest` | Transmisión de prueba de 2 s (tu ID al TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Moverse por las páginas de la pantalla igual que la perilla: giro a la derecha, giro a la izquierda, pulsar, mantener pulsada |
| `screenshot` | La pantalla como RGB565 en base64 (`tools/screenshot.py` genera un PNG) |
| `demo [0-3]` | Muestra una llamada de ejemplo en la pantalla (estaciones ficticias), para fotos |
| `bootlogo reset` | Quita tu pantalla de arranque y vuelve a la predeterminada ([Pantallas](screens.md#pantalla-de-arranque-personalizada)) |
| `calib` | Ajustes de RX y TX y el BER de la última llamada de tu radio ([Calibrate](screens.md#calibrate)) |
| `reboot` | Reiniciar |
| `about` | Proyecto, autores y licencia |

### Claves para `get` y `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potencia RF 0–255), `server`, `server2`, `port`,
`password` (solo escritura), `options`, `single` (0/1), `flip` (0/1), `batcal` ([calibración de la batería](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url` y `privacy` (0/1: la pantalla muestra un indicativo, un nombre de Wi-Fi y unas
direcciones de ejemplo, y solo llamadas de `demo`, hasta el próximo reinicio). Usa comillas en los valores con espacios:
`set location "My Town"`.

`bmkey` y `tgifkey` son las claves de API del [gestor de BrandMeister y de TGIF](talkgroups.md#bm-manager):
`set bmkey <clave>` solo responde *saved*, `get bmkey` dice *set* o *not set* y `set bmkey -` la borra.

Los ajustes de radio (`rx`, `tx`, `cc`, `power`) se aplican después de `reboot`; los ajustes de red después de `reconnect`.

`rxoffset` y `txoffset` (corrección de frecuencia en Hz, de -100000 a 100000) se envían al módem
enseguida, entre transmisiones, sin reiniciar. `caltx` (0/1, por defecto 1): en la pantalla
*Calibrar* el ajuste de TX sigue al de RX. `rfcmd` (0/1, por defecto 0): [comandos remotos desde
tu radio](talkgroups.md#remote-commands). `tot` (segundos, 0 a 3600, por defecto 180, 0 = apagado): [límite de tiempo de
transmisión](talkgroups.md#tot) de las llamadas de tu radio, en todos los modos, aplicado al instante.

## Líneas legibles por máquina

Las líneas que empiezan con `@` son JSON (`@status {...}`, `@stats {...}`), fáciles de procesar desde scripts.
`tools/console.py --json stats` imprime solo esas.

## Capturas de pantalla

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
