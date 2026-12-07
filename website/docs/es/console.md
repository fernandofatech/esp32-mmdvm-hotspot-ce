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
| `diag` | Revisión legible: Wi-Fi, DNS, master, latencia, audio, módem, memoria |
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
| `unlink` | Soltar los talkgroups dinámicos (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoritos |
| `power [performance\|balanced\|saver]` | Perfil de energía |
| `today` | Llamadas, tiempo en el aire y talkgroups más activos de hoy, en JSON |
| `update [check\|install]` | Actualización en línea: estado, consultar GitHub, instalar la última versión ([Actualización](update.md)) |
| `txtest` | Transmisión de prueba de 2 s (tu ID al TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Moverse por las páginas de la pantalla igual que la perilla: giro a la derecha, giro a la izquierda, pulsar, mantener pulsada |
| `screenshot` | La pantalla como RGB565 en base64 (`tools/screenshot.py` genera un PNG) |
| `demo [0-3]` | Muestra una llamada de ejemplo en la pantalla (estaciones ficticias), para fotos |
| `bootlogo reset` | Quita tu pantalla de arranque y vuelve a la predeterminada ([Pantallas](screens.md#pantalla-de-arranque-personalizada)) |
| `reboot` | Reiniciar |
| `about` | Proyecto, autores y licencia |

### Claves para `get` y `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (potencia RF 0–255), `server`, `server2`, `port`,
`password` (solo escritura), `options`, `single` (0/1), `flip` (0/1), `lang` (en, es, pt, it, fr, ja), `lat`, `lon`, `location`,
`description`, `url` y `privacy` (0/1: la pantalla muestra un indicativo, un nombre de Wi-Fi y unas
direcciones de ejemplo, y solo llamadas de `demo`, hasta el próximo reinicio). Usa comillas en los valores con espacios:
`set location "My Town"`.

Los ajustes de radio (`rx`, `tx`, `cc`, `power`) se aplican después de `reboot`; los ajustes de red después de `reconnect`.

## Líneas legibles por máquina

Las líneas que empiezan con `@` son JSON (`@status {...}`, `@stats {...}`), fáciles de procesar desde scripts.
`tools/console.py --json stats` imprime solo esas.

## Capturas de pantalla

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
