# Contribuire

Questa edizione esiste perché i radioamatori hanno condiviso ciò che hanno imparato. Puoi aiutare in molti modi, e nessuno
di questi richiede di essere programmatore.

## Segnalare un problema

[Apri una issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) e
scegli il tipo: bug, nuova rete, traduzione, nuova scheda, idea. Per i bug, l'output di `status`,
`diag`, `stats` e `logs 100` (vedi [Diagnostica](diagnostics.md)) evita molte supposizioni.

## Buoni primi contributi

- **Prova sulla tua rete** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) e facci sapere cosa funziona.
- **Traduzioni**: il sito si trova in `website/docs/<language>/`. Correggi una frase o aggiungi una lingua.
- **Master**: un host mancante o obsoleto in `src/web/include/bm_servers.h`.
- **Schermate e foto** di altre schede e contenitori.
- **Documentazione**: tutto ciò che ti ha confuso merita una riga qui.

## Pull request

1. Fai un fork, crea un branch da `main`, un solo argomento per pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` e `make -C test` devono passare (GitHub Actions lo verifica).
3. Spiega cosa hai provato e su quale hardware.
4. Mantieni l'intestazione della licenza e i riconoscimenti a PD2EMC e PD8JO in ogni file che modifichi.

Le correzioni che valgono anche per il [progetto originale](https://github.com/javastraat/esp32_mmdvm_hotspot)
vengono proposte prima a lui, così ne beneficiano tutti.

## Stile del codice

Segui ciò che ti circonda: 2 spazi, commenti che spiegano il *perché*, inglese nel codice e nei log, nessun segreto
nei log o nella console. Tieni presente la RAM interna: i buffer grandi vanno nella PSRAM.
