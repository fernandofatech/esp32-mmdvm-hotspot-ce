# Installazione

Ci sono tre modi per installare. Il primo è il più semplice; il terzo mantiene il firmware di fabbrica
fornito con un hotspot commerciale.

## 1. Dal browser (consigliato)

L'[installer online](web-installer.md) fa questo e imposta anche nominativo, rete e Wi-Fi, oppure ripristina il firmware originale o quello di fabbrica. I pulsanti rapidi:

Usa **Chrome o Edge** su un computer (Web Serial non è disponibile in Firefox o Safari, né sui
telefoni). Collega l'hotspot con un cavo USB **dati** e premi il pulsante per la tua scheda:

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Scheda | |
|---|---|
| Hotspot tascabile commerciale con TFT (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

Questi pulsanti installano la versione **stabile** più recente. Per la **beta** o una versione **precedente**, usa l'[installer online](web-installer.md) e sceglila in *Versione*. Vedi [Aggiornare](update.md#canali-stabile-e-beta).

1. Scegli la porta seriale (su macOS `usbmodem…`, su Windows `COM…`).
2. Scegli **Erase device** alla prima installazione. Questo cancella tutto sull'hotspot, compreso
   il firmware di fabbrica e le sue impostazioni.
3. Attendi circa un minuto. L'hotspot si riavvia con questo firmware.
4. Continua con la [prima configurazione](setup.md).

!!! tip "La porta non compare"
    Usa un cavo che trasporti i dati (molti cavi di ricarica no). Se ancora non compare,
    tieni premuto il pulsante **BOOT** mentre colleghi il cavo. Windows 10 potrebbe richiedere il
    [driver CP210x/CH34x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) su
    alcune schede; la T-Display-S3 usa l'USB nativa dell'ESP32-S3 e non richiede alcun driver.

## 2. Da riga di comando

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

I file `*-factory.bin` si trovano nella [pagina delle release](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
Contengono bootloader, tabella delle partizioni e firmware: scrivili all'indirizzo `0x0`.
Per aggiornare e **mantenere le tue impostazioni**, scrivi solo l'applicazione: `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. Mantenere il firmware di fabbrica (dual boot) { #3-keep-the-factory-firmware-dual-boot }

L'hotspot commerciale con TFT ha due slot applicativi da 3 MB. Il firmware del venditore risiede in **app0**.
Puoi mettere questo firmware in **app1** e passare dall'uno all'altro in qualsiasi momento:

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Entrambi i firmware leggono la stessa area delle impostazioni (NVS), quindi Wi-Fi e nominativo restano.

!!! warning "Fai prima un backup"
    Prima di scrivere qualsiasi cosa su un dispositivo commerciale, salva una volta l'intera flash:
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. Con quel file puoi sempre
    tornare esattamente a ciò che hai acquistato.

## Aggiornamento

Una volta installato, l'hotspot si aggiorna da solo: menu della manopola → *Firmware update*, la
pagina web *Firmware* oppure `update install` sulla console. Vedi [Aggiornamento](update.md).
