# Registro de cambios

Los números de versión siguen la fecha del firmware original (`YYYYMMDD`); las versiones de esta edición se etiquetan
como `vYYYY.MM.DD` en GitHub.

## Community Edition, primera versión (diciembre de 2026)

Basada en el firmware original `20261206_ESP32_BETA`.

**Redes**

- Todas las redes Homebrew: BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  con puerto y contraseña pública por red.
- Opciones RPTO, master de respaldo, dirección del master resuelta una vez por inicio de sesión (sin consulta DNS por cada paquete
  de voz), paquetes de otras direcciones ignorados.
- Rechazos de inicio de sesión explicados por paso; tiempo de ida y vuelta del ping.

**Talkgroups**

- Enlazar y soltar talkgroups desde el hotspot (pantalla, web, consola).
- Favoritos, pantalla TALKGROUPS, catálogo de BrandMeister por país.
- Un talkgroup a la vez.

**Audio**

- Audio de red al ritmo de la cola del módem (GET_STATUS), un solo flujo de red a la vez.

**Sistema**

- Consola serie con `status`, `diag`, `stats`, Wi-Fi y ajustes.
- Perfiles de energía.
- SQLite solo en placas con tarjeta SD (−390 KB en la placa TFT).
- La contraseña de red guardada ya no se envía al navegador.
- Los ajustes de hora de la página web los usa NTP.

**Herramientas y proyecto**

- Grabar en app1 y cambiar las ranuras de arranque, capturas de pantalla por USB, pruebas en el equipo anfitrión, CI, este sitio.
