# Compiler depuis les sources

## Avec PlatformIO

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio            # Python 3.10 to 3.14
pio run -e tdisplay-s3            # or: eth-elite
```

Les résultats se trouvent dans `.pio/build/<env>/` : `firmware.bin` (application, pour les mises à jour à `0x10000`)
et `firmware.factory.bin` (image complète, à `0x0`).

Écrire sur l'appareil : `pio run -e tdisplay-s3 -t upload` (remplace app0), ou
`tools/flash-app1.sh` pour conserver le firmware d'origine (voir [Installation](install.md#3-keep-the-factory-firmware-dual-boot)).

## Dans le navigateur (GitHub Codespaces)

Ouvrez le dépôt sur GitHub → **Code → Codespaces → Create codespace**, puis
`pip install platformio && pio run -e tdisplay-s3`. Téléchargez
`.pio/build/tdisplay-s3/firmware.factory.bin` et écrivez-le avec la page
[ESP Web Tools](https://web.esphome.io) ou avec `esptool`.

## Vos propres valeurs par défaut

Chaque valeur par défaut (indicatif, Wi-Fi, fréquences, réseau, favoris) est un `#define` dans
`include/config.h` protégé par `#ifndef`, vous pouvez donc la définir sans modifier le fichier :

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

Options pratiques dans `include/config.h` : `DMR_TX_FLOW_CONTROL` (audio cadencé par le modem, activé par défaut),
`HEAP_DEBUG`, `DEBUG_DMR_LOOKUP`.

## Tests

```bash
make -C test        # DMR encoder/decoder tests on your computer, no hardware
```

GitHub Actions compile les deux cartes, exécute les tests et publie ce site avec le firmware à
chaque modification. Les tags `v*` deviennent des versions publiées (releases).

## Organisation

| Chemin | Contenu |
|---|---|
| `esp32_mmdvm_hotspot.ino` | Initialisation, paramètres (NVS), boucle principale |
| `src/mmdvm/` | Modem, DMR (réseau, RF, talkgroups), POCSAG et autres modes |
| `src/system/` | Wi-Fi, console, alimentation, journal, serveur web, OTA |
| `src/display/` | Écrans TFT et OLED |
| `src/web/` | Pages web et gestionnaires d'API |
| `src/boards/` | Profils de cartes (broches, écran) |
| `tools/` | Console, captures d'écran, flashage, emplacements de démarrage |
| `test/` | Tests sur l'hôte |
| `website/` | Ce site (MkDocs) |
