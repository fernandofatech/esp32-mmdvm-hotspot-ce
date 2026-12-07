# Registro de cambios

Los números de versión siguen la fecha del firmware original (`YYYYMMDD`); las versiones de esta edición se etiquetan
como `vYYYY.MM.DD` en GitHub.

## Community Edition, v2026.12.07.3 (diciembre de 2026): primera versión oficial

- **Nuevo, a pedido de los usuarios:** tu propia pantalla de arranque desde la interfaz web (*Ajustes → Ajustes de hardware → Pantalla de arranque*): una imagen o tu indicativo, con vista previa en vivo; la versión y los créditos quedan abajo. Ver [Pantallas](screens.md).
- El idioma de la pantalla sigue el idioma del navegador usado en la primera configuración, hasta que elijas uno con la perilla o la consola.
- **Nuevo, a pedido de los usuarios:** *Menú → Talkgroups* llega a cualquier talkgroup: tus favoritos, todos los talkgroups de BrandMeister por región (la lista oficial, descargada por el hotspot) o escribe un número en la pantalla. Ver [Talkgroups](talkgroups.md).
- **Nuevo, a pedido de los usuarios:** modo de llamada privada. Escribe un indicativo o DMR ID en la pantalla (se busca en radioid.net) y lo que digas en la radio va a esa estación como llamada privada, hasta que lo canceles o tras 10 minutos sin llamadas. También `private <indicativo>` en la consola serie. Aún no probado en el aire.
- La versión es fácil de encontrar para reportar errores: en letra grande al encender, al pie de los menús, en *Menú → Créditos*, en el pie de la página web y con el comando `version` de la consola.
- **Corrección:** la pantalla podía apagarse al azar mientras el hotspot seguía funcionando. Ahora el hotspot refresca el panel cada pocos segundos y después de cada llamada, y el primer giro de la perilla tras un minuto sin tocarla reinicia el panel.
- *Menú → Créditos*: quién hizo el firmware y el homenaje a Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (diciembre de 2026)

- **Nuevo, a pedido de los usuarios:** la pantalla en seis idiomas. *Menú → Language* cambia entre inglés, español, portugués, italiano, francés y japonés (letras con acento y caracteres japoneses dibujados en la pantalla) y guarda la elección; también `set lang` en la consola serie. Cómo funciona: [Pantallas](screens.md).
- El módem responde después de cualquier reinicio: el hotspot ahora reinicia el módem por su pin RESET en cada arranque. Antes, un reinicio solo del ESP32 (actualización, reinicio desde la perilla) podía dejar el módem mudo hasta apagar y encender.
- **Nuevo, a pedido de los usuarios:** la página [Arma el tuyo](hardware.md), con cómo funciona el hotspot, el diagrama de conexiones y la lista de compras.

## Community Edition, v2026.12.07.1 (diciembre de 2026)

- **Nuevo, a pedido de los usuarios:** conectarse a una red Wi-Fi nueva solo con la perilla.
  *Wi-Fi networks → Search for networks...* lista las redes al alcance; pulsa una, escribe la
  contraseña en el teclado de la pantalla y el hotspot se conecta y la guarda en un espacio libre.
  Con una contraseña incorrecta el teclado vuelve con lo que escribiste. Cómo funciona:
  [Pantallas](screens.md).
- La pantalla se enciende la primera vez: tras un arranque en frío el panel a veces no recibía su
  configuración y quedaba oscuro hasta apagar y encender el hotspot. Ahora el panel se configura otra
  vez unos segundos después de encender, con el primer giro o pulsación de la perilla y cada vez que
  la pantalla despierta.

## Community Edition, v2026.12.06.9 (diciembre de 2026)

- Girar la perilla funciona en todos los hotspots: el perfil de la placa no tenía los pines de la perilla, así que al guardar los ajustes quedaba "ninguno" y la perilla solo hacía clic. Los pines de la placa comercial (A = GPIO 2, B = GPIO 1) son ahora el valor por defecto, y los hotspots que guardaron "ninguno" se corrigen al arrancar.

## Community Edition, v2026.12.06.8 (diciembre de 2026)

- Audio limpio en la radio: el módem transmitía con casi el doble de la desviación normal (nivel de TX 255 en lugar de 128), así que las radios decodificaban mal el hotspot, con audio entrecortado y sin mostrar quién habla. Ahora se usa el nivel de TX de los ajustes del módem (128 por defecto, igual que el firmware de fábrica).

## Community Edition, v2026.12.06.7 (diciembre de 2026)

- De nuevo al día con el firmware original: el nuevo asistente de configuración (indicativo, búsqueda del DMR ID, ubicación y zona horaria en una sola página), una lista de zonas horarias en los ajustes de hora con horario de verano automático, la página de llamadas recientes con filas más grandes y el nombre de quien habla, y la corrección de las listas de llamadas con caracteres de control.
- Los textos del asistente de configuración están traducidos a los seis idiomas.

## Community Edition, v2026.12.06.6 (diciembre de 2026)

- El brillo elegido en el panel web también se guarda (antes solo desde la perilla).
- Nueva página [Videos](videos.md): novedades y un video corto por función.
- Todos los videos (novedades, tutorial completo y los ocho clips) ahora están narrados en inglés, español, portugués, italiano, francés y japonés, con subtítulos en el mismo idioma. El README muestra las pantallas y el panel web.

## Community Edition, v2026.12.06.5 (diciembre de 2026)

- El hotspot ya no se congela conectado a una computadora sin terminal abierta (salía de la red y de BrandMeister hasta abrir el puerto serie). El log en el puerto USB ahora omite líneas en lugar de esperar.
- Página web de firmware: el estado de la actualización también se traduce.

## Community Edition, v2026.12.06.4 (diciembre de 2026)

**Corrección**

- *No modem* desde la actualización de la perilla (v2026.12.06.2 y v2026.12.06.3): la corrección de la
  pantalla oscura impedía que arrancara la línea de despertar del módem, así que el lado de radio no
  funcionaba. Actualiza a esta versión.
- La página de actualización ya no corta la nota sobre el otro slot.

## Community Edition, v2026.12.06.3 (diciembre de 2026)

**Pantalla (menú de la perilla)**

- *Link TG n (callsign)*: mientras una estación habla en un talkgroup al que no estás enlazado, una
  pulsación lo enlaza.
- *Wi-Fi networks*: señal de cada red guardada, pulsa para cambiar.
- *Today*: llamadas, tiempo en el aire, llamada más larga y talkgroups más activos desde la medianoche.
- *Radio setup*: frecuencia, color code, time slot e ID en letra grande.
- *Firmware update*: busca la última versión y la instala.
- El brillo se guarda; *Battery saver* atenúa la pantalla con batería.

**Actualización**

- Actualización en línea desde el hotspot (perilla, página web *Firmware*, `update` en la consola), con
  comprobación de la placa y progreso en la pantalla. Cada build lleva su versión.

**Batería**

- Estimación del tiempo restante con batería; avisos al 15 % y al 5 % (pantalla, registro, MQTT).

**Interfaz web**

- En inglés, español, portugués, italiano, francés y japonés: selector arriba a la derecha, o el idioma
  del navegador.

**Configuración**

- Improv Wi-Fi por USB: el instalador en línea pide el Wi-Fi justo después de grabar.

**Consola**

- `today`, `update [check|install]`, `wifi use <slot>`; la lista de Wi-Fi se oculta en modo privacidad.

## Community Edition, actualización de la perilla (diciembre de 2026)

**Pantalla**

- Todo funciona solo con la perilla (el hotspot de bolsillo no tiene otro botón): girar cambia de
  página, pulsar abre el menú, mantener pulsada vuelve.
- Menú: Talkgroups, Disconnect TG, Web page QR code, Brightness, Screen off, Screen timeout,
  Rotate screen, Send CW ID, Restart. Se desplaza y recuerda el último elemento.
- Código QR con la dirección del panel web: sin teclear la IP en el teléfono.
- Los puntos de la parte inferior muestran en qué página estás.
- Corrección: la pantalla se quedaba oscura tras un arranque en frío hasta el siguiente ciclo de
  encendido (el pin de alimentación de la pantalla quedaba flotando hasta que arrancaba la serie de
  despertar del módem).
- Panel web: la pantalla en vivo tiene un botón *hold* (volver); consola `screen hold`.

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
