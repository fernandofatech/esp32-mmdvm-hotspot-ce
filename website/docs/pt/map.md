---
title: Mapa da comunidade
hide:
  - toc
---

# Mapa da comunidade

Hotspots com esta edição que se reportaram nos últimos dias. Os números vêm da [telemetria](privacy.md) anônima do firmware (versão v2026.12.08.7 em diante) e se atualizam a cada 5 minutos.

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="Original (javastraat)" data-fw-mod="Cópias modificadas" data-loading="Carregando…" data-unavailable="As estatísticas ainda não estão disponíveis. Tente de novo mais tarde." data-updated="Atualizado em {t}. Atualiza a cada 5 minutos." data-hotspot="{n} hotspot" data-hotspots="{n} hotspots" data-installs="{n} instalações" data-updates="{n} atualizações" data-empty="Sem dados ainda">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Ativos nas últimas 24 horas</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Ativos nos últimos 7 dias</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Países</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">No mapa</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">Instalações desde 09/12/2026</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">Atualizações desde 09/12/2026</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Mapa do mundo com os hotspots em uso"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anônimo: um ponto por cidade da conexão de internet</span><span class="ce-legend__calls">Com indicativo (ligado pelo dono): cerca de 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Carregando…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Firmware</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Versões do firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Países</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Cidades</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Operadoras</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Placas</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modos de voz</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Redes</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalações por versão</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Atualizações por versão</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalações por país</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Instalações por operadora</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">Instalações (laranja) e atualizações (verde) por dia, últimos 60 dias</p><div data-daily></div></div>
</div>
</div>

!!! info "Privacidade"
    Hotspot anônimo aparece no centro da **cidade** da conexão de internet, sem indicativo, junto com os outros da mesma cidade. O servidor guarda país, estado, cidade e operadora, que a CDN deduz do endereço IP, mas não guarda o IP, o ID DMR nem o nome do Wi-Fi. Só quem liga *Mostrar no mapa* aparece com o indicativo, arredondado para cerca de 10 km. Toda instalação nova e toda atualização de firmware entram nos contadores, que são só números, sem dizer de quem. Detalhes e como desligar: [Telemetria e privacidade](privacy.md).
