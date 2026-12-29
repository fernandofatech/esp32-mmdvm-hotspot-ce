# Registro de cambios

Los números de versión siguen la fecha del firmware original (`YYYYMMDD`); las versiones de esta edición se etiquetan
como `vYYYY.MM.DD` en GitHub.

## Community Edition, v2026.12.29.1 (diciembre de 2026): chino nítido, cola del pager más justa, más memoria libre

- **Nuevo:** el chino simplificado en la pantalla usa una fuente 12×12, mucho más legible (pedido en [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). Más textos revisados por [@snjesus](https://github.com/snjesus).
- **Nuevo:** los mensajes de pager que envías tú pasan antes que los de DAPNET, y una hora nueva de DAPNET sustituye a la antigua que aún espera. Del firmware original, por PD2EMC.
- **Mejorado:** reloj, LED, DAPNET, Telegram y búsqueda del mesh usan la memoria extra (PSRAM), lo que deja más memoria interna para el Wi-Fi y las páginas web. La tarea del LED estaba casi sin memoria. Por PD2EMC.
- **Mejorado:** con dos coordinadores de mesh cerca, el hotspot se queda con uno y cambia solo cuando deja de responder. Por PD2EMC.
- **Cambiado:** DMR > C4FM rellena los campos de radio que espera un Yaesu, como hace YSF2DMR. Pensado para el indicativo en la pantalla de la radio ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)); aún sin confirmar en un Yaesu.

## Community Edition, v2026.12.28.3 (diciembre de 2026): la perilla gira con cualquier preajuste

- **Corregido:** en el hotspot de bolsillo T-Display-S3, elegir *LilyGO T-Display-S3 + JumboSPOT* en la configuración apagaba la perilla: hacía clic pero no giraba, y la página *Hardware* decía *Rotary encoder: none*. Vuelve a funcionar con la actualización, sin configurar nada. Informado por llbxl.

## Community Edition, v2026.12.28.2 (diciembre de 2026): todo en chino

- **Nuevo:** la pantalla habla chino simplificado (menú, **Idioma**, o `set lang zh` en la consola). Las páginas web ya lo tenían desde la versión anterior.
- **Nuevo:** este sitio y todo el manual en chino simplificado. La página de inicio se abre en el idioma de tu navegador en la primera visita; en inglés si no tenemos el tuyo.

## Community Edition, v2026.12.28.1 (diciembre de 2026): fin de los reinicios en bucle, páginas en chino

- **Nuevo:** páginas web en chino simplificado: elige **ZH** en el menú de idioma. Traducción de BD4TWO.
- **Corregido:** el hotspot podía reiniciarse, a veces en cada arranque, cuando la red subía o cambiaba mientras buscaba un nombre. Informado por M7GLB.
- **Corregido:** tras apagarse con la batería vacía, un hotspot con pantalla podía despertar a oscuras y sin módem hasta cortar la corriente. Por PD2EMC.
- **Corregido:** en listas de más de 200 elementos el mando saltaba diez filas por clic. Un clic vuelve a ser una fila; gíralo rápido para saltar diez. Por PD2EMC.
- **Corregido:** Manitoba, Alberta y Columbia Británica ya no cambian la hora. **Si vives allí, vuelve a elegir tu zona horaria en la página Network.** Por PD2EMC.

## Community Edition, v2026.12.27.2 (diciembre de 2026): correcciones en el buscapersonas, la web ya no se cuelga con el USB

- **Corregido:** la página web podía colgarse al enviar un mensaje de buscapersonas (POCSAG) con el hotspot conectado al USB de un ordenador y nada leyendo el puerto.
- **Corregido:** los mensajes largos llegaban cortados. Ahora usan los bloques que necesiten, hasta 80 caracteres; antes, en algunos números solo cabían 2.
- **Corregido:** los mensajes numéricos podían mostrar ceros de más al final. También se pueden enviar `U`, `*`, `(` y `)`.
- **Corregido:** el número del buscapersonas (RIC) va de 1 a 2097151, y la página ahora lo indica. Sugería el DMR ID de 7 dígitos, un número que ningún buscapersonas puede tener. **Si usabas tu DMR ID, pon el número configurado en tu buscapersonas.**
- **Corregido:** después de un mensaje, el modo activo recupera sus propios niveles y tiempo de espera. Se quedaban en los valores por defecto hasta el siguiente cambio de modo.
- **Corregido:** el mensaje espera a que termine la llamada en todos los modos: 3 s tras una llamada de la red, 10 s tras tu radio. En un talkgroup que nunca para, sale en la primera pausa corta después de 60 s. Idea de PD2EMC.
- **Corregido:** DAPNET detecta una conexión que murió en silencio y vuelve a conectar, y un salto de línea en un mensaje ya no rompe la lista.
- **Corregido:** con la red de configuración encendida, una dirección inexistente abierta desde la red de casa se enviaba a 192.168.4.1.
- **Cambiado:** UniversalMesh actualizado a la versión del firmware original. Funciona con hotspots en la versión anterior.

## Community Edition, v2026.12.27.1 (diciembre de 2026): módem al encender, talkgroups estáticos en símplex

- **Corregido:** en la placa comercial con TFT de 1,9" la pantalla podía mostrar SIN MÓDEM al encender. El GPIO 15 sirve a la vez para despertar el módem y alimentar la pantalla, y quedaba flotante durante el reset del módem. Ahora las líneas arrancan antes del reset, la configuración se envía solo cuando el módem responde (12 s como máximo) y un módem que sigue mudo a los 4 s recibe un segundo reset. Mientras tanto la pantalla muestra INICIANDO. Encontrado y corregido por PD2EMC.
- **Corregido:** talkgroups estáticos en un hotspot símplex en BrandMeister. Solo pasan tráfico en el slot 0, así que la página DMR ofrece primero **TS0** y marca un estático en TS1/TS2 como no usado, y el menú del botón usa TS0. Si el tuyo está en TS2, quítalo y añádelo en TS0. Encontrado por PD2EMC.
- **Corregido:** las listas (reflectores, talkgroups, servidores) podían descargarse en mitad de una llamada, en vez de esperar a que la radio estuviera libre, por un error de temporizador.
- **Corregido:** la tarea de UniversalMesh tiene el doble de memoria (8 KB), tras un fallo visto en el firmware original, y espera hasta 20 s al Wi-Fi. De PD2EMC.

## Community Edition, v2026.12.22.2 (diciembre de 2026): módem detectado al arrancar con batería

- **Corregido:** con el hotspot a batería, a veces el módem no se reconocía al arrancar (versión "Unknown"), sobre todo cuando el Wi-Fi conectaba enseguida. Las cinco consultas de versión al módem nunca se ejecutaban por una condición errónea y la detección dependía de un solo intento. Ahora se ejecutan, el Wi-Fi arranca después de que el módem termina de iniciar (unos 4 s, como máximo 10 s) y un módem que responde sin dar su versión se inicia de nuevo algunas veces. Según lo pedido por los usuarios (#63).

## Community Edition, v2026.12.22.1 (diciembre de 2026): buscapersonas chinos en POCSAG

- **Nuevo:** opción **Codificación para buscapersonas chinos (YD/T 1053)** en la tarjeta de configuración de POCSAG, apagada por defecto. Encendida, cada página alfanumérica que transmite el hotspot (DAPNET, mensaje de prueba, `/api/send-pocsag`) sigue el estándar chino: los tramos ASCII llevan SI (0x0F) delante, los tramos en chino llevan SO (0x0E) y GB2312 sin el bit alto, y `?` sustituye lo que GB2312 no tiene. Los mensajes ya codificados (que empiezan con 0x0E o 0x0F) se envían sin cambios. Pedido y probado en un buscapersonas real por BD4TWO (#60).

## Community Edition, v2026.12.20.1 (diciembre de 2026): sonido en el reproductor, escuchar en VLC, el setup elige el modo

- **Nuevo:** el reproductor web tiene el menú **Sonido**: *Plano*, *Voz de radio* (300 a 3000 Hz, menos zumbido y siseo), *Clara* (un poco más de presencia, buena con auriculares) y *Personalizado*, cuatro controles de ±12 dB (Graves, Medios, Presencia, Agudos) guardados en el navegador. Debajo de quien habla, una **cascada** de 0 a 4 kHz muestra lo que oyes; un clic cambia a barras o apagado. Quien habla aparece como "reproduciendo ahora" en la pantalla de bloqueo, las notificaciones y la pantalla del coche o de los auriculares. De PD2EMC, traído del firmware original.
- **Nuevo:** **escuchar en VLC** con `tools/hotspot-listen` (Node.js 18 o más nuevo, nada que instalar): reproduce el hotspot como stream WAV en `http://localhost:8000/`, con quien habla en el título. En esta edición entra con el login web y el navegador sigue conectado. De PD2EMC.
- **Nuevo:** el setup pregunta **tu radio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) y **dónde quieres hablar** (talkgroups DMR o un reflector) y lo deja como modo activo, modos cruzados incluidos; los pares que necesitan vocoder quedan en gris. Antes el setup siempre dejaba DMR en BrandMeister. La BrandMeister Edition sigue solo con DMR. De PD2EMC.
- **Mejorado:** la tarjeta **Modos** de la página de inicio muestra el modo activo con su estado arriba y los demás modos como botones agrupados por radio; la lista Modo activo se agrupa igual. De PD2EMC.
- **Mejorado:** un paquete DMR perdido en la red es una pausa corta en el reproductor web, como en la radio, en vez de un salto. De PD2EMC.
- **Cambiado:** UniversalMesh de PD8JO ahora es la **v2.0.0-beta.5**, descargada al compilar en lugar de la copia antigua v1. La malla usa PSRAM y el hotspot se registra con su indicativo. v1 y v2 no comparten la misma malla: actualiza todos los hotspots y receptores de un relay. Port del upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (diciembre de 2026): tres modos cruzados más, hablar desde el reproductor

- **Nuevo:** hablar desde el reproductor web en **M17**. Enlazado a un reflector, el reproductor muestra *Mantén para hablar*: el navegador graba tu micrófono, codifica Codec 2 y el hotspot lo envía al reflector como llamada de tu indicativo, solo por la red (nada por RF). Mantén el botón, toca para empezar y terminar, la barra espaciadora o el botón play/pausa de tus auriculares. Los navegadores solo abren el micrófono en páginas seguras: usa HTTPS (un proxy inverso) o permite la dirección en Chrome. El hotspot no puede emparejar auriculares Bluetooth (el ESP32-S3 no tiene Bluetooth clásico); empareja con el teléfono. DMR espera el permiso del codificador. Ver [Modos de voz](voice-modes.md#talk).
- **Corregido:** en las placas sin OLED (T-Display-S3 y las demás TFT) el reinicio tras actualizar el firmware desde la web fallaba antes (motivo panic, core dump). El firmware nuevo ya estaba instalado; ahora el reinicio es limpio. Enviado también al firmware original.
- **Nuevo:** tres modos cruzados de PD2EMC, traídos del firmware original: **DMR a YSF** (una radio DMR en un reflector YSF), **NXDN a DMR** (una radio NXDN en un talkgroup DMR) y **DMR a NXDN** (una radio DMR en un reflector NXDN). Como C4FM a DMR, mueven los bits de voz AMBE+2 sin vocoder. Su memoria sale de la PSRAM cuando el modo arranca por primera vez. No están en la BrandMeister Edition; todavía no probados en el aire en esta edición. Ver [Modo cruzado](crossmode.md).
- **Nuevo:** el menú web tiene el submenú **Modos cruzados** con los cuatro modos cruzados (C4FM a DMR pasó allí desde *Modos*). El panel, la pantalla y la consola conocen los modos nuevos; la lista de modos de la pantalla se desplaza cuando es más larga que la pantalla. Port del upstream (PD2EMC).
- **Mejorado:** la página C4FM a DMR muestra *Standby* con el modo apagado, lo que pasa ahora y la lista completa de talkgroups de BrandMeister con un botón *Usar*. Sus buffers también están ahora en la PSRAM, y el reproductor web oye los dos sentidos. Port del upstream (PD2EMC).
- **Mejorado:** en una frecuencia con mucho tráfico las listas de reflectores podían quedarse en "Cargando..." durante minutos, porque la descarga esperaba 5 s de radio en silencio. En las placas con PSRAM una descarga que esperó 60 s ahora se hace durante la llamada (la memoria se sigue comprobando). Idea del upstream (PD2EMC).
- **Mejorado:** las rutas del servidor web se guardan en la PSRAM, lo que deja más memoria interna para el Wi-Fi y el audio de la red. Port del upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (diciembre de 2026): DMR, YSF DN y NXDN en el reproductor del navegador

- **Nuevo:** el reproductor del navegador ahora también reproduce **DMR**, **YSF en modo normal (DN)** y **NXDN**: los siete modos de voz del hotspot se pueden escuchar en el navegador. DMR funciona desde tu radio y desde la red; las llamadas cifradas quedan fuera. La voz de YSF DN y NXDN se reempaqueta como tramas DMR en el propio hotspot (con el código de C4FM a DMR y de NXDN de esta edición), así un solo decodificador reproduce los tres. Hecho por PD2EMC, traído del firmware original.
- **Nuevo:** el decodificador AMBE+2 es **dmr-vocoder** de Junqiang Shi VA3BPF (OpenDMR), usado con su permiso por escrito para radioaficionados, que también cubre esta Community Edition. El uso comercial de esa parte, incluido hardware vendido con este firmware, necesita un permiso aparte de él; no se conceden derechos de patente (AMBE+2 es tecnología de DVSI). ¡Gracias, Junqiang! Detalles en la página Licencia y en THIRD_PARTY_NOTICES.md.
- **Mejorado:** un navegador o hotspot que todavía tenga un decodificador antiguo (la caché de GitHub puede servir el archivo viejo durante horas tras una versión) lo salta y reemplaza la copia del hotspot por la completa. El decodificador ahora ocupa unos 200 KB. Port del upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (diciembre de 2026): reproductor en el navegador, llamadas P25/NXDN enteras y enlace a Hoseline

- **Nuevo:** reproductor en el navegador. El botón 🔊 de la barra superior abre una ventanita que reproduce la llamada que pasa por el hotspot, en el propio navegador: **M17**, **P25**, **D-Star** y **YSF en modo ancho (VW)**. El hotspot solo entrega la voz codificada; el navegador la decodifica (WebAssembly) con medio segundo de retraso. El volumen automático iguala estaciones bajas y altas. El decodificador (unos 170 KB) queda guardado en el hotspot tras el primer uso; hasta entonces viene de GitHub. DMR y YSF DN (AMBE+2) aún no tienen sonido. Hecho por PD2EMC, traído del firmware original.
- **Corregido:** las llamadas P25 y NXDN de un reflector llegaban cortadas. El vigilante de la red comparaba una hora más antigua con la del paquete recién leído, la cuenta daba la vuelta y la llamada "caducaba" tras casi cada paquete. El mismo patrón estaba en C4FM a DMR, también corregido. Las llamadas de radio, en todos los modos, ya no caducan por error. Encontrado y corregido por PD2EMC.
- **Corregido:** elegir una red guardada en la pantalla con el hotspot en modo de configuración podía reiniciarlo (la búsqueda de redes y la conexión usaban el Wi-Fi a la vez). Port del upstream (PD2EMC).
- **Nuevo:** la página Live muestra **Escuchar en Hoseline** durante una llamada de grupo en BrandMeister (TG 91 en adelante): abre Hoseline de BrandMeister en ese talkgroup. Idea de PD2EMC.
- **Mejorado:** la página de inicio y la pestaña del navegador muestran qué hotspot es: indicativo, ESSID y ubicación (por ejemplo `PU2TQF (02) - Shack`) en lugar del nombre de red, igual en todos. Port del upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (diciembre de 2026): nombres de los talkgroups, formateo de la SD y sin reinicio al reconectar

- **Corregido:** el hotspot podía reiniciarse (motivo "panic") al reconectarse a la red DMR, cuando la sincronización del reloj buscaba su servidor en el mismo momento. La búsqueda de nombres de Arduino vaciaba la caché DNS desde la tarea DMR sin el bloqueo de la pila de red; ahora el firmware resuelve nombres de forma segura desde cualquier tarea. Encontrado en un core dump del hotspot CE.
- **Corregido:** el final de una llamada de la red podía cortarse: el TX STOP llegaba al módem con voz todavía en cola. Ahora espera a que el módem reproduzca toda la cola (5 s como máximo). El reinicio del módem bloqueado también funciona cuando el módem no acepta nada desde el inicio de la llamada. Port del upstream (PD2EMC).
- **Nuevo:** la lista de llamadas de la página de inicio muestra el nombre del talkgroup en BrandMeister junto al número (nombre completo al pasar el ratón). Port del upstream (PD2EMC).
- **Nuevo:** el indicativo en el recuadro EN EL AIRE y en la lista de llamadas abre su página de QRZ.com. Port del upstream (PD2EMC).
- **Nuevo:** System > SD Card formatea la tarjeta en FAT32, también una tarjeta que el hotspot no puede leer (tarjeta de Raspberry Pi o exFAT). Hay que escribir FORMAT para confirmar; se borra todo lo que hay en la tarjeta. Port del upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (diciembre de 2026): estable durante horas en talkgroups con mucho tráfico

- **Corregido:** tras mucho tráfico seguido, el módem podía seguir "transmitiendo" sin audio ni nombre hasta un cambio de modo. Ahora, como en MMDVMHost, el módem pasa a reposo entre llamadas (3 s después de una llamada de la red, 10 s después de una de tu radio), así su chip de radio se configura de nuevo en cada llamada. Si aun así deja de aceptar audio, el hotspot lo nota en 3 s y reinicia el módem solo (`[MODEM] TX stalled` en el log). Reportado por PD2EMC.
- **Mejorado:** 2000 llamantes guardados (antes 100), en PSRAM en lugar de la memoria interna que usa el Wi-Fi. En un talkgroup con mucho tráfico, los habituales se consultan una sola vez y no de nuevo en medio de su llamada. Port del upstream (PD2EMC).
- **Mejorado:** las descargas de las listas de servidores esperan a que la radio lleve 5 s en silencio y haya memoria libre, para no quitarle memoria al audio de la red. Port del upstream (PD2EMC).
- **Corregido:** el ping anónimo nunca salía en la T-Display-S3: esperaba 24 KB de memoria interna libre, más de lo que esa placa tiene en uso normal. Ahora sigue la misma regla que las descargas.
- **Nuevo:** cuando la red DMR deja de responder y el Wi-Fi aún dice conectado, el hotspot hace ping al router. Sin respuesta, el Wi-Fi se reconecta; tras dos intentos sin resultado, el hotspot se reinicia (nunca en los primeros 10 minutos y solo si la red funcionó desde el arranque, para que un corte de internet no cause reinicios). Port del upstream (PD2EMC).
- **Corregido (CE Lite, CE Max):** cada carga por USB borraba parte de los ajustes guardados, porque el selector de arranque se escribía encima. `tools/slot.py` ahora lee del propio equipo dónde va. Reportado por PD2EMC.
- **Corregido:** el contador de vaciados de la cola del módem (`stats`) sumaba uno por llamada tras el último cuadro; ahora cuenta solo los cortes reales de audio.

## Community Edition, v2026.12.11.16 (diciembre de 2026): lista de servidores DMR siempre al día

- **Nuevo:** la lista de servidores de la página DMR ahora viene del `DMR_Hosts.txt` de pistar.uk, unos 340 servidores: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ y otros Homebrew, agrupados por red. Se guarda en el hotspot y se renueva cada 7 días, así los servidores nuevos aparecen sin firmware nuevo. Sin internet se usa la lista integrada de 58 servidores. El asistente inicial muestra solo BrandMeister y TGIF. Port del upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (diciembre de 2026): la CE se reconoce en BrandMeister

- **Nuevo:** en la lista de equipos de BrandMeister la columna *Hardware* muestra `ESP32_Hotspot_CE (MMDVM)`, y la CE se distingue del firmware original.

## Community Edition, v2026.12.11.14 (diciembre de 2026): versión real en BrandMeister

- **Corregido:** la lista de equipos de BrandMeister (columna *Firmware*) mostraba `20261206_ESP32_BETA` en todos los hotspots de la CE, una constante heredada del upstream. Ahora muestra la versión instalada, por ejemplo `20261211_ESP32_CE_13` (BrandMeister Edition: `_CE_BM_`). La versión debe empezar por la fecha, si no BrandMeister rechaza la configuración.

## Community Edition, v2026.12.11.13 (diciembre de 2026): columna de pérdida de paquetes

- **Nuevo:** columna *Pérdida* en la lista de llamadas para las llamadas de la red: cuántos paquetes de voz no llegaron, como MMDVMHost, también en el log al terminar. El BER de las llamadas de la radio ahora se mide por los errores AMBE de cada burst, igual que el de la red. Port del upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (diciembre de 2026): módem estable en llamadas largas, solo mi ID y BER

- **Corregido:** el módem MMDVM_HS sale del modo DMR tras 2 s sin GET_STATUS. La CE solo preguntaba durante el audio de la red, así que las llamadas largas de la radio y el tiempo en reposo caían en el watchdog: LED DMR parpadeando y tramas perdidas a mitad de llamada. Ahora el hotspot pregunta cada 250 ms, como MMDVMHost. Port del upstream (PD2EMC), reportado por BI7JTA.
- **Corregido:** las versiones v2026.12.11.10 y v2026.12.11.11 no aparecían en *Actualizar firmware*. La lista se armaba con las 12 primeras de GitHub, que ordena las etiquetas como texto, y la .9 venía antes de la .10. Ahora se ordena por fecha de publicación.
- **Nuevo:** *Solo mi ID DMR (self only)* en la página DMR (o `set self 1` en la consola), como SelfOnly de MMDVMHost: solo las llamadas de tu propio ID van de la radio a la red; las otras radios quedan locales y aparecen como rechazadas. Apagado por defecto. Port del upstream (PD2EMC).
- **Nuevo:** el BER de tu voz va a la red (byte 53 del DMRD, errores de bit AMBE de cada burst, como MMDVMHost), y las llamadas de la red también muestran BER en la lista de llamadas y en el log. Port del upstream (PD2EMC), que usa el formato AMBE de la CE.

## Community Edition, v2026.12.11.11 (diciembre de 2026): cambiar de red en la web se aplica al momento

- **Corregido:** guardar la red DMR en la página web solo la almacenaba, y la siguiente reconexión volvía al servidor anterior. Quien cambiaba de BrandMeister a TGIF seguía en BrandMeister. Ahora guardar sale del servidor anterior y entra en el nuevo al momento, sin reiniciar. Lo mismo con `reconnect` en la consola.
- **Mejorado:** cuando la red rechaza la contraseña del hotspot, la pantalla muestra *CLAVE ERRÓNEA* en rojo en vez de quedarse en *conectando*. El caso más común es usar la contraseña de BrandMeister en TGIF: cada red tiene la suya.

## Community Edition, v2026.12.11.10 (diciembre de 2026): audio de la red sin cortes y Talker Alias

- **Corregido:** en llamadas de la red el audio podía cortarse y volver con la llamada todavía abierta en la radio. El módem apaga el transmisor cuando su cola se vacía, así que un paquete atrasado tumbaba la portadora. Ahora, como en MMDVMHost, cada llamada empieza con 360 ms de margen, los paquetes perdidos se vuelven silencio y una pausa sin paquetes mantiene el transmisor hasta 1,4 s. Port del upstream (PD2EMC).
- **Nuevo:** *Enviar nombre como Talker Alias* (modo DMR, tarjeta de talkgroups, o `set ta 1` en la consola) envía el indicativo y el nombre de quien habla a radios que muestran Talker Alias, como AnyTone. Viene apagado, como en MMDVMHost, y se detiene solo cuando quien habla envía su propio alias. Port del upstream (PD2EMC).
- En BrandMeister el hotspot aparece como *ESP32_Hotspot (MMDVM)* en la columna Hardware. Port del upstream (PD2EMC).
- **Mejorado:** la tarjeta *Perfiles* muestra la red que se va a guardar y explica que el nombre no elige la red. Si el nombre menciona otra red (por ejemplo "TGIF" con BrandMeister en uso), avisa antes de guardar. Era el motivo de perfiles que "no cambiaban".

## Community Edition, v2026.12.11.9 (diciembre de 2026): más fácil volver a la versión completa

- **Mejorado:** en la BrandMeister Edition, la página web (*System → Firmware*) avisa que es la versión solo con DMR en BrandMeister y tiene el botón *Install the Community Edition (complete)*, que instala la versión completa más nueva de una vez, manteniendo la configuración. Antes mostraba "Community Edition" en la línea de versión incluso en la BrandMeister Edition.
- **Mejorado:** en el [instalador web](web-installer.md), la Community Edition aparece como la versión completa y recomendada, y la BrandMeister Edition como la reducida, para que nadie elija la equivocada sin querer.
- El ping anónimo ahora indica la edición (completa o BrandMeister), para saber cuántos equipos usan cada una.

## Community Edition, v2026.12.11.8 (diciembre de 2026): espacio para novedades, actualización en línea más estable

- **Corregido:** tras muchos cambios de modo u horas de tráfico, la búsqueda de actualizaciones podía fallar con "Release list unavailable (site -1, GitHub -1)" hasta reiniciar. Las llamadas escuchadas (indicativo, nombre, ciudad, país) ya no ocupan trozos pequeños de la memoria interna que necesita HTTPS, y una comprobación sin respuesta se repite antes de rendirse.
- **Mejorado:** el firmware es unos 300 KB más pequeño con las mismas funciones, así que el T-Display-S3 tiene espacio para lo que viene. Los hotspots instalados conservan sus particiones y se actualizan en línea como siempre.
- **Nuevo:** el comando de consola `heap` muestra cómo está dividida la memoria interna, para informes de errores.

## Community Edition, v2026.12.11.7 (diciembre de 2026): audio de la red en radios exigentes

- **Corregido:** las ráfagas de voz que llegan de la red ahora van a la radio con sincronismo de estación móvil (MS), como en MMDVMHost. Radios exigentes como la TYT MD380 ignoraban el sincronismo de repetidor (BS) en un canal símplex y no reproducían el audio de la red.
- **Corregido:** el hotspot lee todos los paquetes de la red en espera en cada pasada, no uno solo, así la cola UDP no se desborda cuando la tarea tarda un instante.
- Correcciones del firmware original de PD2EMC (Einstein), a partir del informe de BI7JTA (issue #22 del upstream).

## Community Edition, v2026.12.11.6 (diciembre de 2026): SMS y GPS por DMR, límite de tiempo de transmisión

- **Nuevo:** [SMS y GPS desde una radio DMR](talkgroups.md#sms-gps) pasan por el hotspot: preámbulos de datos, cabeceras y bloques de datos van a la red y vuelven a la radio, como en Pi-Star. Los SMS de BrandMeister (prueba `help` a 262993) y el GPS a APRS (aprs.fi) ya funcionan a través del hotspot. La pantalla muestra *SMS / datos*, `stats` y `diag` cuentan las llamadas de datos.
- **Nuevo:** [límite de tiempo de transmisión](talkgroups.md#tot): una transmisión de la radio de más de 180 s (configurable, 0 = apagado) deja de ir a la red hasta soltar el PTT, en todos los modos. Página web *Settings → Modem Settings*, consola `set tot`, visible en `status`.
- Las llamadas de datos necesitan pruebas en el aire; los informes son bienvenidos en [Ayuda](help.md).

## Community Edition, v2026.12.11.5 (diciembre de 2026): M17

- **Nuevo:** [M17](m17.md), el modo de voz digital abierto, a través de los reflectores M17 (mrefd): la lista de reflectores de pistar.uk o un host escrito a mano, módulos de la A a la Z, enlazar y desenlazar desde el destino de la radio, una prueba de eco y una prueba de loro sin radio, reenlace automático. En la pantalla, la página web (*Modos → Modo M17*) y la consola (`m17`). Solo en la Community Edition. Probado con un reflector y el eco de ida y vuelta; los informes de quienes tienen radio M17 son bienvenidos.
- **Corregido:** *C4FM > DMR* ya no activa el bit de habilitación de M17 del módem al cambiar de modo.
- **Mejorado:** los iconos de la aplicación web ocupan 18 KB menos de flash, con el mismo aspecto.
- **Corregido:** después de cambiar de modo, la pantalla principal ya no muestra la última llamada del modo anterior con la cabecera del modo nuevo.
- **Créditos:** la pantalla Acerca de nombra a PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (diciembre de 2026): corrección de la calibración de la batería

- **Corregido:** *Batería llena (calibrar)* se quedaba en 62 s mientras el hotspot transmitía (las lecturas solo cuentan con el transmisor apagado). Ahora las llamadas nuevas de la red esperan ese minuto de lecturas, y la pantalla avisa cuando espera al transmisor. La calibración automática tras una carga nunca interrumpe la radio.

## Community Edition, v2026.12.11.3 (diciembre de 2026): cambiar de edición desde el hotspot

- **Nuevo:** en el hotspot de bolsillo con pantalla, *Actualizar firmware* tiene la fila **Edición** bajo el canal: púlsala para elegir la BrandMeister Edition (o, desde la BrandMeister Edition, la Community Edition), elige una versión y el hotspot se reinicia en ella. La configuración se mantiene. También en la página web (Firmware, *Edición*) y en la consola (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (diciembre de 2026): neerlandés, la apertura de aniversario de BrandMeister

- **Nuevo:** neerlandés (Nederlands) en la pantalla, la página web y este sitio: ahora son siete idiomas.
- **Nuevo:** la [BrandMeister Edition](bm-edition.md) arranca con una apertura de aniversario: 12 años de BrandMeister, la red por el mundo y una curiosidad de BrandMeister. Homenaje no oficial de la comunidad.
- **Mejorado:** un texto largo del menú espera 2 s antes de desplazarse, se desplaza un poco más despacio y vuelve a empezar desde el principio cuando regresa a él.
- **Corregido:** la BrandMeister Edition ya no muestra la etiqueta YSF en la pantalla de estado.

## Community Edition, v2026.12.11.1 (diciembre de 2026): letras más grandes en el menú, BrandMeister Edition

- **Mejorado:** el menú, las páginas de Wi-Fi y la página de actualización usan la letra grande, legible al sol y sin gafas. Cuatro filas por página; un texto largo se corta con ".." y se desplaza despacio al seleccionarlo, así no se pierde nada.
- **Nuevo:** [BrandMeister Edition](bm-edition.md), la versión más simple y ligera: solo DMR en BrandMeister, con Wi-Fi, página web, actualización en línea y todos los servicios. Elíjala en el [instalador en línea](web-installer.md) (hotspot de bolsillo con TFT).
- **Mejorado:** antes del reposo por batería vacía los pines de los botones reciben pull-up, así una placa con un botón sin cablear no despierta enseguida.

## Community Edition, v2026.12.11 (diciembre de 2026): apagado con batería vacía, USB por el puerto, motivo del reinicio

- **Nuevo:** con la celda vacía (3,30 V durante 20 s con batería) el hotspot se apaga bien, en sueño profundo y con el módem retenido en reset, en lugar de entrar en una serie de reinicios. Un botón lo despierta.
- **Mejorado:** en un ordenador el USB se detecta por el propio puerto, así que una celda llena en el puerto de un ordenador nunca se toma por batería. Una placa sin celda muestra USB y no da avisos de batería.
- **Nuevo:** el registro dice por qué se reinició el hotspot la última vez ("brownout", "task watchdog"...), también en `status` como `reset`, y anota la memoria libre cada 30 minutos.
- Ideas del código de energía de Meshtastic.

## Community Edition, v2026.12.10.2 (diciembre de 2026): batería retenida en cualquier transmisión

- **Mejorado:** la lectura de la batería ahora se mantiene mientras el módem está en el aire en cualquier modo, incluidas las páginas POCSAG y el CW ID, y 3 s después. Antes solo se descartaban las llamadas de voz que venían de la red. La calibración toma 30 lecturas fuera de las transmisiones. Misma regla que el firmware original, así ambos leen la batería igual.

## Community Edition, v2026.12.10.1 (diciembre de 2026): una sola calibración de batería, junto con el firmware original

- **Mejorado:** la calibración de la batería usa ahora el mismo modelo y el mismo almacenamiento que el firmware original (un factor de corrección en NVS `hwcal`), así un equipo la conserva al pasar de uno a otro. Tres formas de obtenerla: sola tras una carga larga, **Batería llena** (menú de la perilla, página *System* de la web, `set batcal full`) o la lectura de un multímetro (`set batcal 4.07`), que la automática nunca sustituye. La web, la consola y `status` muestran su origen.
- **Mejorado:** las lecturas tomadas al transmitir se descartan, así la carga ya no baja unos % en cada llamada.
- `/api/battery-cal` funciona como en el firmware original, más `action=measured&volts=`. Detalles en [Energía y batería](power.md).

## Community Edition, v2026.12.10 (diciembre de 2026): calibración de la batería

- **Corregido:** un hotspot con la batería llena podía mostrar *86 %*. Ahora cada equipo aprende su propio 100 % tras una carga larga (3 h o más en USB, medido 2 minutos después de desconectar), y `set batcal <voltios>` en la consola corrige el ADC con la lectura de un multímetro. Detalles en [Energía y batería](power.md).

## Community Edition, v2026.12.09.7 (diciembre de 2026): mapa por ciudad, instalaciones y actualizaciones

- **Mejorado:** en el [mapa de la comunidad](map.md) un hotspot anónimo aparece en el centro de la ciudad de su conexión a internet, y las listas muestran las ciudades y los proveedores más usados. La dirección IP sigue sin guardarse. Quien activa *Mostrar en el mapa* sigue apareciendo con su indicativo a unos 10 km.
- **Nuevo:** el mapa muestra cuántas **instalaciones** y **actualizaciones** tuvo el firmware, por versión, por país y por día. Son solo contadores y no dicen de quién.
- **Corregido:** el informe anónimo podía no salir nunca en un hotspot encendido desde hacía horas, porque esperaba 60 KB de memoria interna libre sin avisar. Ahora sale cerca de un minuto después de encender, cuando la memoria todavía está libre, y el comando `telemetry` muestra cuándo está esperando memoria.
- La telemetría sigue **activada de fábrica**, como acordó la comunidad. Detalles en [Telemetría y privacidad](privacy.md).

## Community Edition, v2026.12.09.6 (diciembre de 2026): CE Max, pantalla táctil de 4"

- **Nuevo:** [CE Max](ce-max.md), un hotspot de escritorio sin ninguna placa que fabricar: YD-ESP32-S3 N16R8, pantalla SPI de 4" (480 x 320, ST7796S) con táctil XPT2046 y el módem MMDVM_HS, conectados con cables dupont en una caja impresa en 3D. La interfaz se ve ampliada arriba y abajo queda una barra táctil con `<`, `OK`, `>` y `MENU`. En el instalador: **CE Max (4" touch)**. Todavía es un proyecto: nadie ha montado una.
- **Nuevo:** comandos de consola `touch`, `set touchcal` y `get touchcal` para calibrar el táctil (solo en la CE Max).
- **Nuevo:** la [CE Lite](ce-lite.md) tiene página propia, una caja impresa en 3D que queda de pie en la mesa y un vídeo narrado.
- **Mejorado:** en la página *En vivo*, el mapa se ve más nítido al acercarse a un país. El mapa detallado lo descarga el navegador de quien mira, después de mostrar el mapa incorporado; sin internet queda el de siempre. `?lowres` lo desactiva.

## Community Edition, v2026.12.09.5 (diciembre de 2026): CE Lite, la versión más barata

- **Nuevo:** placa [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite), de 98 x 74 mm y solo con componentes de agujero pasante, que recibe tres módulos ya armados: ESP32-S3 DevKit N16R8, módem MMDVM_HS y pantalla SPI de 1,9" (el mismo panel que la T-Display-S3). Cuesta unos US$ 24 a 45 por hotspot. Todavía es un diseño: aún no se ha fabricado ninguna placa.
- **Nuevo:** firmware `ce-lite` con la pantalla por SPI y particiones de 6 MB desde el inicio. Aparece en el instalador como **CE Lite**.

## Community Edition, v2026.12.09.4 (diciembre de 2026): fronteras y país iluminado en la pantalla

- **Nuevo:** el pequeño mapa de la pantalla del equipo ahora muestra la división de los países, en un tono más oscuro de la tierra (sin línea negra, para que los países pequeños no desaparezcan).
- **Nuevo:** en la pantalla, el país de quien habla se ilumina: naranja por la red, verde por la radio y más apagado cuando la llamada termina. Con el país iluminado, el punto se vuelve un puntito blanco para no taparlo. Los países más pequeños que un píxel de la pantalla mantienen el punto naranja de siempre.
- Costo: 1,7 KB más de firmware y ningún gasto extra de batería; la pantalla solo se redibuja cuando cambia la llamada.

## Community Edition, v2026.12.09.3 (diciembre de 2026): fronteras y país iluminado en En vivo

- **Mejorado:** el zoom de la llamada ahora muestra el país entero de quien habla (Estados Unidos con Alaska, toda Rusia, Canadá hasta el norte). Los pedazos pequeños y lejanos, como Hawái, quedan fuera para que el mapa no se aleje demasiado.
- **Mejorado:** el mapa de la página *En vivo* ahora dibuja la frontera de cada país. Antes era solo el contorno de la tierra, y los países vecinos (sobre todo en Europa) quedaban como una mancha. Gracias por la idea, Einstein.
- **Nuevo:** durante la llamada, el país de quien habla se ilumina con el color de la llamada (naranja por la red, verde por la radio).
- **Corregido:** con `?view=card` (la tarjeta para OBS) la página llenaba la consola del navegador de errores del mapa oculto.

## Community Edition, v2026.12.09.2 (diciembre de 2026): banderas en Windows, botón En vivo

- **Corregido:** en Windows las banderas aparecían como dos letras ("US", "ID"), porque el sistema no tiene banderas en color. La página lo detecta sola y dibuja las banderas con la fuente Twemoji (solo banderas, 78 KB, descargada una vez de jsDelivr y guardada en el navegador). Sin internet quedan las letras.
- **Mejorado:** *En vivo* es ahora un botón rojo a la derecha de la barra, junto al idioma. Antes quedaba debajo de *Inicio* y rompía el menú.

## Community Edition, v2026.12.09.1 (diciembre de 2026): página En vivo con mapamundi

**En vivo**

- **Nuevo:** la página [En vivo](screens.md#live) (`/live`) tiene ahora un mapamundi. Una línea animada sale del país de quien habla y llega a su estación por el camino más corto del globo, y el mapa se acerca a los dos extremos. La idea vino del proyecto original (PD2EMC y PD8JO) y aquí se rehízo más ligera.
- Puntos en el mapa para las últimas estaciones oídas, llamadas y minutos de hoy arriba, distancia aproximada de cada llamada, tiempo de transmisión de cada estación en la lista, pitido opcional al empezar la llamada y *En vivo* en el menú.
- Para transmisiones: `?view=card` muestra solo la tarjeta (fuente de navegador en OBS), `?bg=clear` deja el fondo transparente, `?view=map` quita la lista y `?hideme` quita su posición.
- Su posición aparece solo como el cuadrado del locator (4 caracteres), nunca la coordenada de los ajustes.
- Ligera para el hotspot: mapa y script quedan en la caché del navegador (unos 15 KB), el JSON se arma como mucho cada 0,7 s para todas las pantallas juntas y la página deja de consultar con la pestaña oculta.

## Community Edition, v2026.12.09 (diciembre de 2026): memoria

- **Corregido:** la memoria de ajustes (NVS) se llenaba y los ajustes nuevos dejaban de guardarse. El driver de Wi-Fi guardaba su propia copia de la red, y claves antiguas que ya no se usan seguían allí. Las dos se limpian al encender.
- **Corregido:** con el hotspot encendido durante horas la memoria interna se agotaba, y la página web y la búsqueda de actualizaciones fallaban. Los pedidos de memoria de más de 128 bytes ahora van a la PSRAM.
- La corrección también se envió al proyecto original.

## Community Edition, v2026.12.08.7 (diciembre de 2026): sitio nuevo, mapa de la comunidad, estadísticas anónimas

**Sitio**

- **Nuevo, a pedido de los usuarios:** la documentación pasó a [hotspot.moretes.com](https://hotspot.moretes.com/) con un diseño nuevo: pestañas por tema, página de inicio nueva y una barra con la última versión. La dirección de GitHub Pages sigue funcionando.
- **Nuevo:** el [mapa de la comunidad](map.md): cuántos hotspots están en el aire, en qué países, con qué versiones, placas, modos y redes.

**Estadísticas**

- **Nuevo:** cada 6 horas aproximadamente el hotspot envía un informe anónimo: un ID aleatorio creado en el hotspot, versión, placa, modo de voz, nombre de la red, señal Wi-Fi, memoria libre, motivo del último reinicio y contadores de error. No se guardan indicativo, ID DMR, nombres de Wi-Fi, contraseñas ni dirección IP.
- Viene activo y se apaga con un interruptor: menú del knob *Statistics*, página web *System > Network*, tarjeta *Statistics and map*, o `set telemetry 0` en la consola. Apagarlo borra el registro en el servidor. La pantalla lo avisa una vez, después de la actualización.
- **Show on map** (apagado por defecto) pone tu indicativo en el mapa, en la ubicación de los ajustes redondeada a unos 10 km.
- `telemetry` en la consola muestra exactamente lo que se envía. Todo está en [Telemetría y privacidad](privacy.md).

## Community Edition, v2026.12.08.6 (diciembre de 2026): olvidar una red guardada desde el knob, hotspot del móvil

**Wi-Fi**

- **Nuevo, a pedido de los usuarios:** olvidar una red guardada desde el propio equipo. En la lista de redes, pulsar abre *Conectar*, *Olvidar esta red* y *Volver*; olvidar pide una segunda pulsación y borra nombre y contraseña.
- **Corregido:** el hotspot del móvil, sobre todo iPhone, fallaba porque el equipo se rendía a los 15 s. Ahora espera 30 s en una red nueva y hasta 45 s cuando ya entró y solo falta la IP.
- Cuando no conecta, la pantalla dice por qué: contraseña rechazada, red no encontrada (¿5 GHz?), sin IP o sin respuesta.
- Una red abierta en la lista pide dos pulsaciones, para que un clic de más no lleve el hotspot a la red abierta de otro.

## Community Edition, v2026.12.08.2 (diciembre de 2026): canales estable y beta, volver atrás

**Actualizaciones**

- **Corregido:** *Download failed (HTTP -5)* en la actualización en línea. Ahora se reinicia primero y descarga justo después de arrancar.
- **Nuevo:** canales de actualización **estable** (por defecto) y **beta**. Las betas llevan `-beta` y se publican como pre-release.
- **Nuevo:** elegir e instalar cualquier versión publicada, también las anteriores, desde la perilla, la página web, la consola y el instalador en línea. Vea [Actualización](update.md).

## Community Edition, v2026.12.08.1 (diciembre de 2026): FCS, XLX en DMR, C4FM > DMR

**Nuevas redes**

- **Nuevo, a pedido de los usuarios:** salas FCS en modo YSF, junto a los reflectores YSF. Unas 1400 salas con nombre de la lista de xreflector.net, por servidor o por número (`00450` = FCS004-50), salas favoritas, en la pantalla (*Reflectores YSF → Salas FCS*), la página web (*Modo YSF → Salas FCS*) y la consola (`ysf fcs`). El enlace y la lista de salas se probaron en salas reales. Ver [Salas FCS](networks.md#fcs-rooms).
- **Nuevo, a pedido de los usuarios:** reflectores XLX como red DMR: elige el reflector en una lista de unos 900 (número, país, módulo de arranque) y el módulo de la A a la Z, sin buscar ninguna dirección. La radio habla en el TG 6, time slot 2; las llamadas privadas 4001 a 4026 cambian el módulo. Tu master de BrandMeister (u otro) queda guardado y vuelve con `xlx off`. El login y el enlace del módulo se probaron en un reflector real. Ver [Reflectores XLX](networks.md#xlx).
- **Nuevo, a pedido de los usuarios:** modo cruzado C4FM > DMR, como YSF2DMR en un Pi-Star: una radio Yaesu en DN habla en un talkgroup DMR a través del login DMR del hotspot, sin vocoder y sin pérdida de calidad (los bits de voz se trasladan, no se decodifican). DMR a C4FM se probó en el aire en el TG 91; una radio Yaesu real hablando hacia DMR todavía está por probar. Ver [Radio C4FM en talkgroups DMR](crossmode.md).

**Guías**

- Nueva guía [Primeros pasos](quickstart.md): de un hotspot nuevo a la primera llamada, paso a paso.
- Nueva guía [Modos de voz](voice-modes.md): una sección corta por modo con la programación de la radio y las pantallas.
- Capturas de cada pantalla nueva en inglés y portugués.

**Correcciones**

- La página *Modo* muestra siete modos encima de la línea de ayuda, y el mensaje de cambio ya no cae sobre la lista.
- Los títulos largos de la pantalla (por ejemplo en portugués) usan la letra pequeña en lugar de cortarse.
- La I mayúscula con tilde (Í) ya no se junta con su tilde en la pantalla.
- Los contadores de las listas (salas FCS, reflectores XLX) pasaron al título, lejos de la línea de ayuda.
- C4FM > DMR: una pausa de hasta 3 s en el audio de red ya no parte una llamada en dos, igual que en DMR, P25 y NXDN.
- La pantalla ya no parpadea en blanco al girar la perilla después de una pausa (reportado por un usuario): el panel ya no se reinicia en ese momento y, cuando hace falta, la luz de fondo queda apagada hasta que vuelve la imagen.

## Community Edition, v2026.12.07.4 (diciembre de 2026): DMR, YSF, D-Star, P25 y NXDN

**Nuevos modos de voz**

- **Nuevo, a pedido de los usuarios:** el hotspot también habla YSF (System Fusion), D-Star, P25 y NXDN. Hay un modo de voz activo a la vez: DMR, YSF, D-Star, P25 o NXDN, que se cambia con la perilla (*Menú → Modo*), la página web o la consola (`mode ysf`) sin reiniciar; la elección se guarda. El panel tiene un selector de modo activo, y el panel y las llamadas recientes muestran el modo de cada llamada. Ver [Redes](networks.md#ysf-system-fusion).
- Reflectores YSF: favoritos, por país, por nombre o por número en la pantalla; búsqueda, filtro, favoritos o tu propio host en la página web; `ysf` en la consola.
- D-Star: enlaza reflectores DCS, XLX y XRF y sus módulos desde la pantalla, la página web o la consola (`dstar link XLX123 B`). Desde la radio, el campo UR enlaza (`XLX123BL`), desenlaza (`       U`), dice qué reflector está enlazado (`       I`) y hace una prueba de eco (`       E`); el hotspot responde con un mensaje corto de texto. La pantalla muestra el texto que envía la radio. Los reflectores REF (DPlus) no están soportados: usa el reflector XLX o DCS enlazado a ellos. Ver [D-Star](networks.md#d-star).
- P25 (fase 1) y NXDN: el número del reflector es el talkgroup. Enlázalo desde la pantalla, la página web o la consola (`p25`, `nxdn`), con favoritos y la lista de Pi-Star. NAC de P25 (293 por defecto) y RAN de NXDN (1 por defecto); con *Seguir el talkgroup de la radio*, llamar a un talkgroup desde la radio lo enlaza y el TG 9999 desenlaza. Ver [P25](networks.md#p25) y [NXDN](networks.md#nxdn).
- La pantalla de llamada muestra el indicativo con su nombre de RadioID, el reflector o talkgroup, y RF o NET.

**BrandMeister**

- **Nuevo, a pedido de los usuarios:** página *BM LIVE* en la pantalla, como el Hoseline de BrandMeister: los talkgroups activos ahora mismo en BrandMeister, primero las llamadas en curso, con quien habla, la bandera y hace cuánto. Pulsa para elegir y pulsa sobre una fila para enlazarla; filtro *Mi país* o *Todo BrandMeister* (se guarda). También la tarjeta **Talkgroups activos (BrandMeister)** del panel y `hose` en la consola. La conexión al feed solo está abierta mientras lo miras. Ver [Pantallas](screens.md#bm-live).
- **Nuevo, a pedido de los usuarios:** gestor de BrandMeister y de TGIF: ver, añadir y quitar los talkgroups estáticos del hotspot y soltar los dinámicos desde la página DMR, la perilla (*Talkgroups → Talkgroups estáticos (BM)*) o la consola (`bm static|add|del|drop`). Necesita tu clave de API de BrandMeister o el token de TGIF, que se queda en el hotspot, no se vuelve a mostrar y no se exporta. Aún no probado en el aire. Ver [Talkgroups](talkgroups.md#bm-manager).

**Herramientas**

- **Nuevo, a pedido de los usuarios:** perfiles de configuración. Hasta 5 perfiles con nombre, con la red DMR, el servidor y el de reserva, puerto, contraseña, opciones, ESSID, frecuencias de RX y TX, código de color, potencia de RF, favoritos, "un talkgroup a la vez" y el talkgroup enlazado. Carga uno con la perilla (*Menú → Profiles*), la página DMR o la consola (`profile list|save|load|rename|del`): el hotspot entra en el nuevo servidor y vuelve a sintonizar el módem sin reiniciar. Las contraseñas de los perfiles nunca se muestran en la página web ni en la consola. Ver [Redes](networks.md).
- **Nuevo, a pedido de los usuarios:** *Calibrate* en el menú de la perilla: ajusta el desvío de frecuencia del módem según el BER de las transmisiones de tu radio, en vivo, con un historial por paso. TX sigue el mismo valor; pulsar guarda, mantener cancela. Se aplica entre transmisiones, sin reiniciar. *Modem Settings* muestra el BER de la última llamada de tu radio, y los ajustes de RF se aplican sin reiniciar. Consola: `calib`, `set rxoffset`, `set txoffset`, `caltx`. La calibración por BER aún no se ha probado en el aire. Ver [Pantallas](screens.md#calibrate).
- **Nuevo, a pedido de los usuarios:** comandos remotos desde tu radio (desactivados por defecto). Una llamada privada desde tu propio DMR ID a 999001 reinicia, 999002 carga el siguiente perfil, 999003 vuelve a iniciar sesión, 999004 envía tu indicativo y la dirección IP en CW, 999005 activa o desactiva "un talkgroup a la vez". Nunca se envía a la red; las demás radios se ignoran. Consola `rfcmd`. Aún no probado en el aire. Ver [Talkgroups](talkgroups.md#remote-commands).
- **Nuevo, a pedido de los usuarios:** prueba de jitter de red: 30 pings al servidor DMR dan la latencia, el jitter, los pings perdidos y un veredicto claro ("bueno para voz", "puede sonar robótico", "malo"). En la tarjeta **Diagnóstico** de *Estado del sistema* y con `jitter` en la consola. Ver [Diagnóstico](diagnostics.md).
- **Nuevo, a pedido de los usuarios:** archivo de soporte: un solo archivo de texto con la versión, el estado, el diagnóstico, los contadores, los ajustes y el registro reciente, sin ninguna contraseña, clave ni token. Descárgalo desde la tarjeta **Diagnóstico** o con `support` en la consola; el formulario de reporte de errores lo pide.
- **Nuevo, a pedido de los usuarios:** página *Llamada en vivo* (`/live`): la llamada actual a pantalla completa (indicativo, bandera, nombre, ubicación, talkgroup y su nombre, slot, duración, RF o red, talker alias) y las últimas 10 estaciones oídas, para una tableta o un teléfono. Enlazada desde el panel. Ver [Pantallas](screens.md).
- **Nuevo, a pedido de los usuarios:** informe de posición en APRS-IS (desactivado por defecto): solo por internet, nunca por RF. **Mensajería → Posición APRS** en la página web, `aprs` y `aprs now` en la consola. Ver [Redes](networks.md).

**Correcciones**

- La voz en cualquier modo, no solo en DMR, mantiene la CPU a toda velocidad en los perfiles de energía *balanced* y *saver*.
- Las llamadas P25 y NXDN de reflectores lejanos ya no se parten en muchas llamadas cortas: se toleran hasta 3 s de jitter de red.
- La búsqueda de Wi-Fi no encontraba redes cuando el hotspot no estaba conectado (informado por un usuario): los intentos de reconexión cancelaban la búsqueda. Ahora la búsqueda los pausa, y una búsqueda fallida se repite.
- BM LIVE guarda su pila en PSRAM: unos 9 KB más de RAM interna con la página abierta, junto al DMR y el TLS.

**Qué se probó**

- Probado en un hotspot T-Display-S3: perfiles, las pantallas *Calibrate* y *Profiles*, la prueba de jitter, el archivo de soporte (sin secretos dentro), el estado de APRS-IS, BM LIVE con el filtro de país, YSF (lista y enlace a dos reflectores), D-Star (enlaces DCS y XRF), llamadas P25 y NXDN de la red reproducidas en la radio, y el cambio entre DMR y cada modo sin reiniciar.
- Aún no probado en el aire, porque necesita una radio de ese modo o tu propia clave de API: llamadas desde una radio YSF, D-Star, P25 o NXDN, los comandos UR y la prueba de eco de D-Star, la calibración por BER, los comandos remotos desde la radio y el gestor de BrandMeister / TGIF. Si los usas, cuéntanos cómo fue en [Ayuda](help.md).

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
