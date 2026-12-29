---
title: Mapa de la comunidad
hide:
  - toc
---

# Mapa de la comunidad

Hotspots con esta edición que se reportaron en los últimos días. Los números vienen de la [telemetría](privacy.md) anónima del firmware (versión v2026.12.08.7 o posterior) y se actualizan cada 5 minutos.

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="Original (javastraat)" data-fw-mod="Copias modificadas" data-loading="Cargando…" data-unavailable="Las estadísticas todavía no están disponibles. Prueba más tarde." data-updated="Actualizado {t}. Se actualiza cada 5 minutos." data-hotspot="{n} hotspot" data-hotspots="{n} hotspots" data-installs="{n} instalaciones" data-updates="{n} actualizaciones" data-empty="Sin datos todavía">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Activos en las últimas 24 horas</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Activos en los últimos 7 días</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Países</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">En el mapa</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">Instalaciones desde el 09/12/2026</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">Actualizaciones desde el 09/12/2026</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Mapa del mundo con los hotspots en uso"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anónimo: un punto por ciudad de la conexión a internet</span><span class="ce-legend__calls">Con indicativo (activado por el dueño): unos 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Cargando…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Firmware</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Versiones del firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Países</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Ciudades</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Proveedores de internet</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Placas</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modos de voz</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Redes</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalaciones por versión</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Actualizaciones por versión</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalaciones por país</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalaciones por proveedor</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">Instalaciones (naranja) y actualizaciones (verde) por día, últimos 60 días</p><div data-daily></div></div>
</div>
</div>

!!! info "Privacidad"
    Un hotspot anónimo aparece en el centro de la **ciudad** de su conexión a internet, sin indicativo, junto con los demás de la misma ciudad. El servidor guarda el país, el estado, la ciudad y el proveedor que la CDN deduce de la dirección IP, pero no guarda la IP, el ID DMR ni el nombre del Wi-Fi. Solo los dueños que activan *Mostrar en el mapa* aparecen con su indicativo, redondeado a unos 10 km. Cada instalación nueva y cada actualización de firmware entran en los contadores, que son solo números y no dicen de quién. Detalles y cómo desactivarlo: [Telemetría y privacidad](privacy.md).
