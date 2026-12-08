---
title: Mapa de la comunidad
hide:
  - toc
---

# Mapa de la comunidad

Hotspots con esta edición que se reportaron en los últimos días. Los números vienen de la [telemetría](privacy.md) anónima del firmware (versión v2026.12.08.7 o posterior) y se actualizan cada 5 minutos.

<div id="ce-map-app" data-loading="Cargando…" data-unavailable="Las estadísticas todavía no están disponibles. Prueba más tarde." data-updated="Actualizado {t}. Se actualiza cada 5 minutos." data-hotspot="{n} hotspot" data-hotspots="{n} hotspots" data-empty="Sin datos todavía">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Activos en las últimas 24 horas</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Activos en los últimos 7 días</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Países</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">En el mapa</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Mapa del mundo con los hotspots en uso"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anónimo: ciudad de la conexión a internet, unos 100 km</span><span class="ce-legend__calls">Con indicativo (activado por el dueño): unos 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Cargando…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Versiones del firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Países</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Placas</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modos de voz</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Redes</p><div data-list="networks"></div></div>
</div>
</div>

!!! info "Privacidad"
    Cada punto agrupa los hotspots de una zona. Un hotspot aparece sin indicativo, en la ciudad de su conexión a internet redondeada a unos 100 km. Solo los dueños que activan *Mostrar en el mapa* aparecen con su indicativo, redondeado a unos 10 km. No se guarda ninguna dirección IP, ID DMR ni nombre de Wi-Fi. Detalles y cómo desactivarlo: [Telemetría y privacidad](privacy.md).
