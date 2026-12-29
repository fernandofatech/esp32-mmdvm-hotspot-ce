---
title: Mappa della comunità
hide:
  - toc
---

# Mappa della comunità

Hotspot con questa edizione che si sono fatti sentire negli ultimi giorni. I numeri vengono dalla [telemetria](privacy.md) anonima del firmware (versione v2026.12.08.7 e successive) e si aggiornano ogni 5 minuti.

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="Originale (javastraat)" data-fw-mod="Copie modificate" data-loading="Caricamento…" data-unavailable="Le statistiche non sono ancora disponibili. Riprova più tardi." data-updated="Aggiornato {t}. Si aggiorna ogni 5 minuti." data-hotspot="{n} hotspot" data-hotspots="{n} hotspot" data-installs="{n} installazioni" data-updates="{n} aggiornamenti" data-empty="Ancora nessun dato">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Attivi nelle ultime 24 ore</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Attivi negli ultimi 7 giorni</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Paesi</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">Sulla mappa</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">Installazioni dal 09/12/2026</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">Aggiornamenti dal 09/12/2026</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Mappa del mondo con gli hotspot in uso"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anonimo: un punto per città della connessione internet</span><span class="ce-legend__calls">Con nominativo (attivato dal proprietario): circa 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Caricamento…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Firmware</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Versioni del firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Paesi</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Città</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Provider internet</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Schede</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modi voce</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Reti</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installazioni per versione</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Aggiornamenti per versione</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installazioni per paese</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installazioni per provider</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">Installazioni (arancione) e aggiornamenti (verde) al giorno, ultimi 60 giorni</p><div data-daily></div></div>
</div>
</div>

!!! info "Privacy"
    Un hotspot anonimo compare al centro della **città** della sua connessione internet, senza nominativo, insieme agli altri della stessa città. Il server conserva paese, regione, città e provider che la CDN ricava dall'indirizzo IP, ma non l'IP, l'ID DMR né il nome Wi-Fi. Solo chi attiva *Mostra sulla mappa* compare con il nominativo, arrotondato a circa 10 km. Ogni nuova installazione e ogni aggiornamento del firmware entrano nei contatori, che sono solo numeri e non dicono di chi. Dettagli e come disattivarla: [Telemetria e privacy](privacy.md).
