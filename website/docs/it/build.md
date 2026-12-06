# Compilare dai sorgenti

## Con PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

I risultati si trovano in `.pio/build/<env>/`: `firmware.bin` (applicazione, per gli aggiornamenti a `0x10000`)
e `firmware.factory.bin` (immagine completa, a `0x0`).

Scrittura sul dispositivo: `pio run -e tdisplay-s3 -t upload` (sostituisce app0), oppure
`tools/flash-app1.sh` per mantenere il firmware di fabbrica (vedi [Installazione](install.md#3-keep-the-factory-firmware-dual-boot)).

## Dal browser (GitHub Codespaces)

Apri il repository su GitHub → **Code → Codespaces → Create codespace**, poi
`pip install platformio && pio run -e tdisplay-s3`. Scarica
`.pio/build/tdisplay-s3/firmware.factory.bin` e scrivilo con la pagina
[ESP Web Tools](https://web.esphome.io) oppure con `esptool`.

## I tuoi valori predefiniti

Ogni valore predefinito (nominativo, Wi-Fi, frequenze, rete, preferiti) è un `#define` in
`include/config.h` protetto da `#ifndef`, quindi puoi impostarlo senza modificare il file:

```ini
; platformio_override.ini (not committed)
[env:tdisplay-s3]
build_flags =
    ${env.build_flags}
    -DBOARD_TDISPLAY_S3
    -DDMR_CALLSIGN=\"N0CALL\"
    -DDMR_ID=1234567
    -DDMR_FAVORITES=\"91=World-wide;3100=USA\"
```

Opzioni utili in `include/config.h`: `DMR_TX_FLOW_CONTROL` (audio cadenzato dal modem, attivo di default),
`HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Test

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions compila entrambe le schede, esegue i test e pubblica questo sito insieme al firmware a
ogni modifica. I tag `v*` diventano release.

## Struttura

| Percorso | Contenuto |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Setup, impostazioni (NVS), ciclo principale |
| `src/mmdvm/` | Modem, DMR (rete, RF, talkgroup), POCSAG e altri modi |
| `src/system/` | Wi-Fi, console, alimentazione, logger, server web, OTA |
| `src/display/` | Schermate TFT e OLED |
| `src/web/` | Pagine web e gestori API |
| `src/boards/` | Profili delle schede (pin, display) |
| `tools/` | Console, schermate, flashing, slot di avvio |
| `test/` | Test sull'host |
| `website/` | Questo sito (MkDocs) |
