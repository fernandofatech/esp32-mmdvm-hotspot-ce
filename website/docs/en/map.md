---
title: Community map
hide:
  - toc
---

# Community map

Hotspots running this edition that reported in the last days. The numbers come from the anonymous [telemetry](privacy.md) of the firmware (version v2026.12.08.7 and later) and refresh every 5 minutes.

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="Original (javastraat)" data-fw-mod="Modified copies" data-loading="Loading…" data-unavailable="Stats not available yet. Try again later." data-updated="Updated {t}. Refreshes every 5 minutes." data-hotspot="{n} hotspot" data-hotspots="{n} hotspots" data-installs="{n} installs" data-updates="{n} updates" data-empty="No data yet">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Active in the last 24 hours</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Active in the last 7 days</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Countries</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">On the map</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">Installs since 2026-12-09</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">Updates since 2026-12-09</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="World map of hotspots in use"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anonymous: one dot per city of the internet connection</span><span class="ce-legend__calls">With callsign (opted in): about 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Loading…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Firmware</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Firmware versions</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Countries</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Cities</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Internet providers</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Boards</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Voice modes</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Networks</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installs by version</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Updates by version</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installs by country</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installs by provider</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">Installs (orange) and updates (green) per day, last 60 days</p><div data-daily></div></div>
</div>
</div>

!!! info "Privacy"
    An anonymous hotspot appears at the centre of the **city** of its internet connection, with no callsign, grouped with the others in the same city. The server keeps the country, state, city and provider that the CDN derives from the IP address, but not the IP itself, the DMR ID or the Wi-Fi name. Only owners who turn on *Show on the map* appear with their callsign, rounded to about 10 km. Every new install and every firmware update goes into the counters, which are just numbers and say nothing about who. Details and how to turn it off: [Telemetry and privacy](privacy.md).
