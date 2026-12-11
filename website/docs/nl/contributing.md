# Bijdragen

Deze editie bestaat omdat zendamateurs deelden wat ze geleerd hadden. Je kunt op veel manieren
helpen, en voor geen ervan hoef je programmeur te zijn.

## Een probleem melden

[Open een issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) en
kies het soort: bug, nieuw netwerk, vertaling, nieuw board, idee. Bij bugs scheelt de uitvoer van
`status`, `diag`, `stats` en `logs 100` (zie [Diagnose](diagnostics.md)) een hoop giswerk.

## Goede eerste bijdragen

- **Test op jouw netwerk** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) en laat ons weten wat werkt.
- **Vertalingen**: de site staat in `website/docs/<taal>/`. Verbeter een zin of voeg een taal toe.
- **Masters**: een host die ontbreekt of verouderd is in `src/web/include/bm_servers.h`.
- **Schermafbeeldingen en foto's** van andere boards en behuizingen.
- **Documentatie**: alles waar je over struikelde, is hier een regel waard.

## Pull requests

1. Fork, maak een branch vanaf `main`, één onderwerp per pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` en `make -C test` moeten slagen (GitHub Actions controleert dat).
3. Leg uit wat je getest hebt en op welke hardware.
4. Laat de licentiekop en de credits aan PD2EMC & PD8JO staan in elk bestand dat je aanraakt.

Fixes die ook voor het [oorspronkelijke project](https://github.com/javastraat/esp32_mmdvm_hotspot)
gelden, bieden we eerst daar aan, zodat iedereen er iets aan heeft.

## Codestijl

Volg wat er al staat: 2 spaties, commentaar dat zegt *waarom*, Engels in code en logs, geen
geheimen in logs of op de console. Denk aan het interne RAM: grote buffers gaan naar PSRAM.
