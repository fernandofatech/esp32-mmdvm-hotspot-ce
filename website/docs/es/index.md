---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

Un hotspot DMR, YSF, D-Star, P25 y NXDN que cabe en el bolsillo: un ESP32 con un hat MMDVM_HS (ADF7021), Wi-Fi, batería y una
pantalla de 1,9". Esta **edición comunitaria** se basa en el
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) de **PD2EMC & PD8JO** y agrega
soporte para todas las redes DMR Homebrew, control de talkgroups desde el propio hotspot, mejor audio
de red y diagnóstico mucho más profundo.

!!! note "En memoria de PU4BLA"
    Esta edición está dedicada a Gustavo, PU4BLA (Silent Key, 2024), cuyos videos enseñaron a una generación de radioaficionados de Brasil a armar hotspots MMDVM y usar DMR. [Leer el homenaje](in-memory.md).

!!! info "No es la versión oficial"
    Esta edición la mantiene la comunidad (colaborador principal: PU2TQF). Todo el crédito por el
    software original es de PD2EMC & PD8JO. Reporta los problemas de esta edición en
    [nuestros issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), no a los autores originales.

!!! tip "Nuevo en v2026.12.07.4, a pedido de los usuarios"
    YSF, D-Star, P25 y NXDN junto a DMR, un modo a la vez: ver [Redes](networks.md#ysf-system-fusion). BM LIVE y el gestor de BrandMeister / TGIF: ver [Pantallas](screens.md#bm-live) y [Talkgroups](talkgroups.md#bm-manager). Perfiles, calibración por BER, comandos remotos desde la radio, prueba de jitter, archivo de soporte, página de llamada en vivo y APRS-IS: ver el [Registro de cambios](changelog.md). La parte de radio de los nuevos modos, la calibración por BER, los comandos remotos y el gestor de BrandMeister / TGIF aún no se han probado en el aire.

[Instalador en línea](web-installer.md){ .md-button .md-button--primary }
[Instalar](install.md){ .md-button }
[Primera configuración](setup.md){ .md-button }


## Video tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-es.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-es.mp4"></video>

Narrado en español, con subtítulos. También en inglés, portugués, italiano, francés y japonés.

Las novedades y un video corto por función: [Videos](videos.md).

## Qué obtienes

<div class="grid cards" markdown>

-   :material-access-point-network: **Todas las redes Homebrew**

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX y XLX, con el puerto, la
    contraseña y las opciones correctas para cada una, y un master de respaldo.

-   :material-radio-handheld: **DMR, YSF, D-Star, P25 y NXDN**

    Un modo de voz a la vez, que se cambia con la perilla, la página web o la consola sin reiniciar:
    reflectores YSF, D-Star (DCS, XLX, XRF), P25 y NXDN junto a DMR (pedido por los usuarios).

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

-   :material-console: **Consola serie**

    Configura Wi-Fi, indicativo, frecuencias y red por USB, sin la interfaz web.

-   :material-battery-charging: **Cuida la batería**

    La CPU baja su velocidad y el Wi-Fi entra en reposo mientras no pasa nada.

-   :material-knob: **Todo desde la perilla**

    Talkgroups, enlazar la estación que escucha, redes Wi-Fi, Hoy, Configurar radio, código QR del panel, brillo y más.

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

-   :material-cloud-download: **Actualización en línea**

    El hotspot instala solo la última versión, desde la perilla o la web, y mantiene su configuración.

-   :material-translate: **Seis idiomas**

    Panel web y documentación en inglés, español, portugués, italiano, francés y japonés.

</div>

## Hardware compatible

| Placa | Pantalla | Compilación |
|---|---|---|
| Hotspot de bolsillo comercial (**T-Display-S3** de LilyGO en su interior, MMDVM_HS_Hat, batería) | TFT ST7789 de 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 de 0,96" | `eth-elite` |

## Licencia

Libre para radioaficionados con licencia, para uso no comercial. **Sin uso comercial** (vender dispositivos
con este firmware, cobrar por instalación o soporte) sin el consentimiento por escrito de PD2EMC
y PD8JO. Ver [Créditos y licencia](credits.md).
