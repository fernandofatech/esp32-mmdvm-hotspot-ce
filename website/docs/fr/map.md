---
title: Carte de la communauté
hide:
  - toc
---

# Carte de la communauté

Les hotspots avec cette édition qui se sont manifestés ces derniers jours. Les chiffres viennent de la [télémétrie](privacy.md) anonyme du firmware (version v2026.12.08.7 et suivantes) et se mettent à jour toutes les 5 minutes.

<div id="ce-map-app" data-fw-ce="Community Edition" data-fw-original="Original (javastraat)" data-fw-mod="Copies modifiées" data-loading="Chargement…" data-unavailable="Les statistiques ne sont pas encore disponibles. Réessayez plus tard." data-updated="Mis à jour {t}. Actualisé toutes les 5 minutes." data-hotspot="{n} hotspot" data-hotspots="{n} hotspots" data-installs="{n} installations" data-updates="{n} mises à jour" data-empty="Pas encore de données">
<div class="ce-stats">
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_24h">…</span><span class="ce-stat__label">Actifs ces dernières 24 heures</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="active_7d">…</span><span class="ce-stat__label">Actifs ces 7 derniers jours</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="countries">…</span><span class="ce-stat__label">Pays</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="on_map">…</span><span class="ce-stat__label">Sur la carte</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="installs">…</span><span class="ce-stat__label">Installations depuis le 09/12/2026</span></div>
<div class="ce-stat"><span class="ce-stat__value" data-stat="updates">…</span><span class="ce-stat__label">Mises à jour depuis le 09/12/2026</span></div>
</div>
<div id="ce-map" class="ce-map" role="region" aria-label="Carte du monde des hotspots en service"></div>
<p class="ce-legend"><span class="ce-legend__anon">Anonyme : un point par ville de la connexion internet</span><span class="ce-legend__calls">Avec indicatif (activé par le propriétaire) : environ 10 km</span></p>
<p class="ce-map-status" aria-live="polite">Chargement…</p>
<div class="ce-bars">
<div class="ce-bars__box"><p class="ce-bars__title">Firmware</p><div data-list="firmwares"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Versions du firmware</p><div data-list="versions"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Pays</p><div data-list="countries"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Villes</p><div data-list="cities"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Fournisseurs d'accès</p><div data-list="isps"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Cartes</p><div data-list="boards"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Modes voix</p><div data-list="modes"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Réseaux</p><div data-list="networks"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installations par version</p><div data-list="installs_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Mises à jour par version</p><div data-list="updates_by_version"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installations par pays</p><div data-list="installs_by_country"></div></div>
<div class="ce-bars__box"><p class="ce-bars__title">Installations par fournisseur</p><div data-list="installs_by_isp"></div></div>
<div class="ce-bars__box ce-daily-box"><p class="ce-bars__title">Installations (orange) et mises à jour (vert) par jour, 60 derniers jours</p><div data-daily></div></div>
</div>
</div>

!!! info "Vie privée"
    Un hotspot anonyme apparaît au centre de la **ville** de sa connexion internet, sans indicatif, avec les autres de la même ville. Le serveur garde le pays, la région, la ville et le fournisseur que le CDN déduit de l'adresse IP, mais pas l'IP elle-même, ni l'ID DMR, ni le nom du Wi-Fi. Seuls ceux qui activent *Afficher sur la carte* apparaissent avec leur indicatif, arrondi à environ 10 km. Chaque nouvelle installation et chaque mise à jour du firmware entrent dans les compteurs, qui ne sont que des nombres et ne disent pas qui. Détails et comment la désactiver : [Télémétrie et vie privée](privacy.md).
