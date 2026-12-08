# Solución de problemas

??? question "La radio no escucha nada de la red"
    - `diag`: ¿*Network* está en OK? Si no, mira la línea de inicio de sesión y los [problemas de inicio de sesión](networks.md#login-problems).
    - Frecuencia y código de color en la radio exactamente iguales a los del hotspot, **ranura de tiempo 2**.
    - ¿Hay un talkgroup enlazado? BrandMeister solo envía lo que te suscribiste: `tg 91` para probar.
    - `txtest`: tu radio debería mostrar tu indicativo y TG 9. Si no, es el lado de RF
      (frecuencia, código de color o la lista de RX de la radio).

??? question "La red no me escucha"
    - El registro debería mostrar `RF→Net` cuando transmites. Si no aparece nada: el hotspot no decodifica
      tu radio. Revisa frecuencia, código de color, ranura 2 y prueba otra frecuencia.
    - `RS FAILED` en el registro: la señal es débil o está fuera de frecuencia. Acércate, o ajusta el
      desfase de RX del módem (*Modem Settings*).

??? question "El audio se corta o suena robótico"
    - `diag` → *Audio underruns* y *Latency*. Underruns con latencia alta o señal Wi-Fi débil:
      acércate al punto de acceso o usa el perfil de energía `performance`.
    - Underruns con buena conexión: por favor abre un issue con `stats`.

??? question "Audio entrecortado desde mi radio, o BER alto"
    Lo más probable es que el módem esté un poco desviado de frecuencia. Calíbralo: menú de la
    perilla, *Calibrar* ([cómo](screens.md#calibrate)). Transmite, gira la perilla hasta que el BER
    sea el más bajo y pulsa para guardar. Sin pantalla: `calib` muestra el BER de la última
    llamada, y `set rxoffset <Hz>` / `set txoffset <Hz>` cambian los ajustes enseguida; vuelve a
    transmitir y compara.

??? question "Inicio de sesión rechazado"
    Ver [problemas de inicio de sesión](networks.md#login-problems). Lo más común: BrandMeister o TGIF con
    la contraseña de la cuenta en lugar de la contraseña del **hotspot**, y dos hotspots con el mismo ID
    sin ESSID distintos.

??? question "Sigue abriendo MMDVM-Setup"
    Ninguna de las redes Wi-Fi guardadas respondió. `wifi scan` muestra lo que hay al alcance; `wifi list`
    lo que está guardado. Hotspots de teléfonos: activa *Maximise compatibility* (iPhone), solo 2,4 GHz.

??? question "La pantalla está oscura después de una actualización"
    Se instaló el firmware de las placas OLED en una placa TFT. Instala la compilación `tdisplay-s3`
    desde la [página de instalación](install.md).

??? question "La pantalla se puso negra mientras el hotspot seguía funcionando"
    Corregido en la v2026.12.07.3: el hotspot ahora refresca el panel cada pocos segundos y después
    de cada llamada, y el primer giro de la perilla tras un minuto sin tocarla reinicia el panel. Con
    una versión anterior, [actualiza](update.md).

    Si aún pasa: gira la perilla una vez y espera un segundo. Si la pantalla sigue negra,
    [abre un issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) con
    la versión (pie de la página web, o `version` en la consola) y qué estaba haciendo el hotspot en
    ese momento.

??? question "La pantalla está al revés"
    `set flip 1` en la consola, o *Rotate screen 180°* en el panel web.

??? question "Olvidé la contraseña web"
    Usa la consola: todo se puede configurar allí, sin el inicio de sesión web. Como último recurso,
    pulsa la perilla tres veces durante la pantalla de arranque y confirma con tres pulsaciones más:
    esto **borra todos los ajustes** (vuelve a admin / pi-star, sin Wi-Fi).

??? question "Volver al firmware de fábrica"
    Si instalaste con `tools/flash-app1.sh`: `tools/slot.py app0`. Si borraste el dispositivo:
    graba tu copia de seguridad (`esptool write_flash 0 backup-16MB.bin`). Sin copia de seguridad, consulta el
    [archivo del firmware de fábrica](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).

Cuando reportes un problema, indica la versión: está abajo en los menús, en *Menú → Créditos*, en
el pie de la página web y en la respuesta a `version` en la consola. Agrega también la salida de
`diag`.
O simplemente adjunta el [archivo de soporte](diagnostics.md): tiene todo eso, sin ninguna contraseña.
