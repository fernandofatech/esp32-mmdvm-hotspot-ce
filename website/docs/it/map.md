---
title: Mappa della comunità
hide:
  - toc
---

# Mappa della comunità

Hotspot con questa edizione che si sono fatti sentire negli ultimi giorni. I numeri vengono dalla [telemetria](privacy.md) anonima del firmware (versione v2026.12.08.7 e successive) e si aggiornano ogni 5 minuti.

<div id="ce-map-app" data-loading="Caricamento…" data-unavailable="Le statistiche non sono ancora disponibili. Riprova più tardi." data-updated="Aggiornato {t}. Si aggiorna ogni 5 minuti." data-hotspot="{n} hotspot" data-hotspots="{n} hotspot" data-empty="Ancora nessun dato">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Attivi nelle ultime 24 ore</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Attivi negli ultimi 7 giorni</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Paesi</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">Sulla mappa</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Mappa del mondo con gli hotspot in uso"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anonimo: città della connessione internet, circa 100 km</span><span class="ce-legend__calls">Con nominativo (attivato dal proprietario): circa 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Caricamento…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Versioni del firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Paesi</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Schede</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modi voce</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Reti</p><div data-list="networks"></div></div>
</div>
</div>

!!! info "Privacy"
    Ogni punto raggruppa gli hotspot di una zona. Un hotspot appare senza nominativo, nella città della sua connessione internet arrotondata a circa 100 km. Solo chi attiva *Mostra sulla mappa* appare con il nominativo, arrotondato a circa 10 km. Non viene conservato nessun indirizzo IP, ID DMR o nome Wi-Fi. Dettagli e come disattivarla: [Telemetria e privacy](privacy.md).
