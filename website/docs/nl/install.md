# Installeren

Er zijn drie manieren om te installeren. De eerste is de makkelijkste; de derde behoudt de
fabrieksfirmware die op een commerciële hotspot stond.

## 1. Vanuit de browser (aanbevolen)

De [online installer](web-installer.md) doet dit en stelt meteen ook roepnaam, netwerk en wifi in,
of zet de originele firmware of de fabrieksfirmware terug. De snelle knoppen:

Gebruik **Chrome of Edge** op een computer (Web Serial bestaat niet in Firefox of Safari, en ook niet
op telefoons). Sluit de hotspot aan met een USB-kabel **voor data** en druk op de knop van jouw board:

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Board | |
|---|---|
| Commerciële TFT-zakhotspot (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

Deze knoppen installeren de nieuwste **stabiele** versie. Voor de **bèta** of een **oudere** versie gebruik je de [online installer](web-installer.md) en kies je die onder *Versie*. Zie [Updaten](update.md#channels-stable-and-beta).

1. Kies de seriële poort (op macOS `usbmodem…`, op Windows `COM…`).
2. Kies bij een eerste installatie **Erase device**. Dat wist alles op de hotspot, ook de
   fabrieksfirmware en de instellingen daarvan.
3. Wacht ongeveer een minuut. De hotspot start opnieuw op met deze firmware.
4. Ga verder met de [eerste configuratie](setup.md).

!!! tip "De poort verschijnt niet"
    Gebruik een kabel die data doorgeeft (veel oplaadkabels doen dat niet). Verschijnt hij nog steeds
    niet, houd dan de **BOOT**-knop ingedrukt terwijl je de kabel insteekt. Windows 10 heeft bij
    sommige boards de [CP210x/CH34x-driver](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers)
    nodig; de T-Display-S3 gebruikt de ingebouwde USB van de ESP32-S3 en heeft geen driver nodig.

## 2. Vanaf de opdrachtregel

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

De `*-factory.bin`-bestanden staan op de [releasepagina](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
Ze bevatten de bootloader, de partitietabel en de firmware: schrijf ze op adres `0x0`.
Om te updaten en **je instellingen te behouden** schrijf je alleen de applicatie: `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. De fabrieksfirmware behouden (dual boot) { #3-keep-the-factory-firmware-dual-boot }

De commerciële TFT-hotspot heeft twee applicatieslots van 3 MB. De firmware van de verkoper staat in
**app0**. Je kunt deze firmware in **app1** zetten en op elk moment tussen de twee wisselen:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Beide firmwares lezen hetzelfde instellingengebied (NVS), dus wifi en roepnaam gaan mee.

!!! warning "Maak eerst een back-up"
    Sla, voordat je iets naar een commercieel apparaat schrijft, één keer de hele flash op:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. Met dat bestand kun je altijd
    precies terug naar wat je gekocht hebt.

## Updaten

Eenmaal geïnstalleerd werkt de hotspot zichzelf bij: knopmenu → *Firmware-update*, de webpagina
*Firmware* of `update install` op de console. Zie [Updaten](update.md).
