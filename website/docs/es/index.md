---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Firmware comunitario para hotspots de radioaficionado</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">Un hotspot DMR, YSF, D-Star, P25 y NXDN en un ESP32-S3 con una pantalla pequeña y una perilla. Funciona con todas las redes DMR Homebrew y se instala desde el navegador.</p>

[:material-usb-flash-drive: Instalar desde el navegador](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primeros pasos](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Otras formas: [Instalar](install.md) · [Primera configuración](setup.md) · [Registro de cambios](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="La pantalla del hotspot durante una llamada DMR: indicativo, nombre, ciudad, talkgroup y un mapa" width="320" height="170"></div>
</div>

</div>

Un hotspot DMR, YSF, D-Star, P25 y NXDN que cabe en el bolsillo: un ESP32 con un hat MMDVM_HS (ADF7021), Wi-Fi, batería y una
pantalla de 1,9". Esta **edición comunitaria** se basa en el
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** y agrega
soporte para todas las redes DMR Homebrew, control de talkgroups desde el propio hotspot, mejor audio
de red y diagnóstico mucho más profundo.

## Qué obtienes

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Todas las redes DMR Homebrew**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX y XLX, con el puerto, la contraseña y las opciones correctas para cada una, y un master de respaldo.

    [:octicons-arrow-right-24: Redes](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF y FCS, D-Star, M17, P25, NXDN**

    ---

    Un modo de voz a la vez junto a DMR, cambiado desde la perilla, la página web o la consola sin reiniciar: reflectores YSF y salas FCS, D-Star (DCS, XLX, XRF), M17, P25 y NXDN.

    [:octicons-arrow-right-24: Modos de voz](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **Radio C4FM en talkgroups DMR**

    ---

    Modo cruzado C4FM > DMR, como YSF2DMR en un Pi-Star: una radio Yaesu en DN habla en un talkgroup DMR a través del login DMR del hotspot. Los bits de voz se trasladan, no se decodifican.

    [:octicons-arrow-right-24: Modo cruzado](crossmode.md)

-   :material-knob:{ .lg .middle } **Menús en la pantalla, con la perilla**

    ---

    Talkgroups, enlazar la estación que escuchas, redes Wi-Fi, Hoy, Ajuste de radio, código QR de la página web, brillo y más.

    [:octicons-arrow-right-24: Pantallas](screens.md)

-   :material-cloud-download:{ .lg .middle } **Actualización en línea, estable o beta**

    ---

    El hotspot instala la última versión por sí mismo, desde la perilla o la página web, y conserva tu configuración. Elige el canal estable o el beta, o vuelve a una versión anterior.

    [:octicons-arrow-right-24: Actualizar](update.md)

-   :material-translate:{ .lg .middle } **Página web en siete idiomas**

    ---

    Interfaz web y documentación en inglés, español, portugués, italiano, francés, japonés y neerlandés.

    [:octicons-arrow-right-24: Interfaz web](screens.md)

-   :material-console:{ .lg .middle } **Consola serie**

    ---

    Configura Wi-Fi, indicativo, frecuencias y red por USB, sin la interfaz web. `diag` y `stats` muestran lo que pasa.

    [:octicons-arrow-right-24: Consola](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, hardware abierto**

    ---

    Una placa de hotspot abierta hecha por esta comunidad: ESP32-S3, módem MMDVM_HS, pantalla de 1,9", perilla, batería y USB-C en una sola placa de 84 x 40 mm. Todavía es un prototipo.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "Nuevo en v2026.12.08.1, a pedido de los usuarios"
    Salas FCS, reflectores XLX en DMR y una radio C4FM en talkgroups DMR (C4FM > DMR). Guías nuevas: [Primeros pasos](quickstart.md), de cero a la primera llamada, y [Modos de voz](voice-modes.md), con la programación de la radio para DMR, C4FM, D-Star, P25 y NXDN. Ver el [Registro de cambios](changelog.md).


## Ya en el aire

No es un proyecto en papel. El hotspot de bolsillo ya armado se agotó en AliExpress, pero muchos radioaficionados que lo compraron usan este firmware a diario, en Brasil, en Europa, en Estados Unidos, en India y en otros lugares, y otros arman el suyo con piezas sueltas o con las placas abiertas de este proyecto.

| | |
|---|---|
| ![Un hotspot de bolsillo con la Community Edition en BrandMeister](assets/uso/uso-mao.jpg) | ![El mismo hotspot en su soporte impreso, transmitiendo una llamada](assets/uso/uso-mesa.jpg) |
| Un hotspot de bolsillo con la Community Edition en BrandMeister | El mismo hotspot en su soporte impreso, transmitiendo una llamada (los datos de quien llamó están difuminados) |

Bahia K9 (PY6MCD) usa el hotspot de bolsillo con este firmware a diario. Sus videos:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">En la moto, en la carretera</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">En casa, llamadas de todo el mundo</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menú y prueba de eco con la radio</figcaption></figure></div>

<small>Videos de Bahia K9. Más en su Instagram: [en la moto, en la carretera](https://www.instagram.com/reel/DgvMBGiK17c/), [en casa, llamadas de todo el mundo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menú y prueba de eco con la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## Cómo funciona

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Instala desde el navegador**

Conecta el hotspot a una computadora con un cable USB, abre el [instalador en línea](web-installer.md) en Chrome o Edge y pulsa Instalar. Tarda alrededor de un minuto.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Conéctalo a tu Wi-Fi**

El instalador pide tu Wi-Fi. O conéctate con el teléfono a la red `MMDVM-Setup` y agrega tu red ahí.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Indicativo, ID y red**

En la página web del hotspot, pon tu indicativo, tu ID DMR y la frecuencia, y elige una red. El puerto y la contraseña se completan solos.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Programa la radio y habla**

Un canal en la frecuencia del hotspot, código de color 1, time slot 2. Llama al Parrot (9990) para escucharte.

</div>

</div>

## Video tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-es.mp4"></video>

Narrado en español, con subtítulos. También en inglés, portugués, italiano, francés y japonés.

Las novedades y un video corto por función: [Videos](videos.md).

## Y además

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE y gestor de BrandMeister**

    Los talkgroups activos ahora mismo en BrandMeister, pulsa para enlazar. Talkgroups estáticos en
    BrandMeister y TGIF desde el hotspot, con tu propia clave de API (pedido por los usuarios).

-   :material-swap-horizontal: **Talkgroups sin la radio**

    Enlaza y suelta talkgroups desde el hotspot: favoritos y la lista completa de BrandMeister en la
    pantalla, escribir un talkgroup con la perilla, el modo llamada privada, la lista por país en la
    página web, y "un talkgroup a la vez".

-   :material-waveform: **Audio de red limpio**

    Las tramas de voz llegan a la radio al ritmo propio del módem, y solo un flujo de red a la vez:
    se acabó el habla entrecortada y robótica.

-   :material-stethoscope: **Diagnóstico**

    Tiempo de ping al master, el motivo de cada inicio de sesión rechazado, underruns de audio, calidad del Wi-Fi,
    memoria: en la consola serie con `diag` y `stats`.
    Prueba de jitter de red con un veredicto claro, y un archivo de soporte sin ninguna contraseña
    (pedido por los usuarios).

-   :material-battery-charging: **Cuida la batería**

    La CPU baja su velocidad y el Wi-Fi entra en reposo mientras no pasa nada.

-   :material-image-edit: **Tu propia pantalla de arranque**

    Tu indicativo o una imagen al encender el hotspot, desde la página web (pedido por los usuarios).

-   :material-folder-account: **Perfiles**

    Hasta 5 perfiles con los ajustes de red y radio de cada lugar, que se cargan con la perilla sin
    reiniciar (pedido por los usuarios).

-   :material-tune-vertical: **Calibración y comandos remotos**

    Ajusta el módem según el BER de tu radio con la perilla, y controla el hotspot con llamadas
    privadas desde tu radio (pedido por los usuarios).

-   :material-account-voice: **Llamada en vivo y APRS-IS**

    Una página a pantalla completa con quien habla, para una tableta o un teléfono, y tu posición en
    el mapa APRS por internet (pedido por los usuarios).

</div>

## Hardware compatible

| Placa | Pantalla | Compilación |
|---|---|---|
| Hotspot de bolsillo comercial (**T-Display-S3** de LilyGO en su interior, MMDVM_HS_Hat, batería) | TFT ST7789 de 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 de 0,96" | `eth-elite` |

!!! note "En memoria de PU4BLA"
    Esta edición está dedicada a Gustavo, PU4BLA (Silent Key, 2024), cuyos videos enseñaron a una generación de radioaficionados de Brasil a armar hotspots MMDVM y usar DMR. [Leer el homenaje](in-memory.md).

!!! info "No es la versión oficial"
    Esta edición la mantiene la comunidad (colaborador principal: PU2TQF). Todo el crédito por el
    software original es de PD2EMC & PD8JO. Reporta los problemas de esta edición en
    [nuestros issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), no a los autores originales.

<div class="ce-community" markdown>

<div class="ce-community__text" markdown>
<p class="ce-community__title">Hecho con la comunidad</p>

Los reportes de errores, las pruebas en otras redes, las traducciones y las fotos de otras placas ayudan. La mayoría de las novedades vinieron de pedidos de usuarios.

</div>

<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Reportar un problema](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Cómo contribuir](contributing.md){ .md-button }
[:material-map-marker-radius: Mapa de la comunidad](map.md){ .md-button }

</div>

</div>

## Licencia

Libre para radioaficionados con licencia, para uso no comercial. **Sin uso comercial** (vender dispositivos
con este firmware, cobrar por instalación o soporte) sin el consentimiento por escrito de PD2EMC
y PD8JO. Ver [Créditos y licencia](credits.md).
