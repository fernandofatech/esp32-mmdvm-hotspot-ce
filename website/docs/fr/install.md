# Installation

Il y a trois façons d'installer. La première est la plus simple ; la troisième conserve le firmware d'origine
livré avec un hotspot commercial.

## 1. Depuis le navigateur (recommandé)

L'[installateur en ligne](web-installer.md) fait cela et configure aussi l'indicatif, le réseau et le Wi-Fi, ou remet le firmware original ou celui d'usine. Les boutons rapides :

Utilisez **Chrome ou Edge** sur un ordinateur (Web Serial n'est pas disponible dans Firefox ni Safari, ni sur
téléphone). Branchez le hotspot avec un câble USB **de données** et appuyez sur le bouton correspondant à votre carte :

<script type="module" src="https://unpkg.com/esp-web-tools@10/dist/web/install-button.js?module"></script>

| Carte | |
|---|---|
| Hotspot de poche commercial TFT (T-Display-S3) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-tdisplay-s3.json"></esp-web-install-button> |
| ETH-Elite (OLED) | <esp-web-install-button manifest="/esp32-mmdvm-hotspot-ce/firmware/manifest-stable-eth-elite.json"></esp-web-install-button> |

Ces boutons installent la version **stable** la plus récente. Pour la **bêta** ou une version **plus ancienne**, utilisez l'[installateur en ligne](web-installer.md) et choisissez-la dans *Version*. Voir [Mettre à jour](update.md#canaux-stable-et-beta).

1. Choisissez le port série (sous macOS `usbmodem…`, sous Windows `COM…`).
2. Choisissez **Erase device** lors d'une première installation. Cela supprime tout ce qui se trouve sur le hotspot, y compris
   le firmware d'origine et ses réglages.
3. Patientez environ une minute. Le hotspot redémarre avec ce firmware.
4. Continuez avec la [première configuration](setup.md).

!!! tip "Le port n'apparaît pas"
    Utilisez un câble qui transmet les données (beaucoup de câbles de charge ne le font pas). S'il n'apparaît toujours pas,
    maintenez le bouton **BOOT** enfoncé en branchant le câble. Windows 10 peut avoir besoin du
    [pilote CP210x/CH34x](https://www.silabs.com/developers/usb-to-uart-bridge-vcp-drivers) sur
    certaines cartes ; le T-Display-S3 utilise l'USB natif de l'ESP32-S3 et n'a besoin d'aucun pilote.

## 2. En ligne de commande

```bash
pip install esptool
esptool --chip esp32s3 --baud 921600 write_flash 0x0 tdisplay-s3-factory.bin
```

Les fichiers `*-factory.bin` se trouvent sur la [page des versions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases).
Ils contiennent le bootloader, la table de partitions et le firmware : écrivez-les à l'adresse `0x0`.
Pour mettre à jour en **conservant vos réglages**, n'écrivez que l'application : `write_flash 0x10000 tdisplay-s3-app.bin`.

## 3. Conserver le firmware d'origine (double démarrage) { #3-keep-the-factory-firmware-dual-boot }

Le hotspot TFT commercial dispose de deux emplacements d'application de 3 Mo. Le firmware du vendeur se trouve dans **app0**.
Vous pouvez placer ce firmware dans **app1** et basculer de l'un à l'autre à tout moment :

```bash
git clone https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce
cd esp32-mmdvm-hotspot-ce
pip install platformio esptool
tools/flash-app1.sh          # build and write to app1, then boot from it
tools/slot.py app0           # back to the factory firmware
tools/slot.py app1           # and back to this one
tools/slot.py show           # which one is active
```

Les deux firmwares lisent la même zone de réglages (NVS), donc le Wi-Fi et l'indicatif sont conservés.

!!! warning "Faites d'abord une sauvegarde"
    Avant d'écrire quoi que ce soit sur un appareil commercial, sauvegardez une fois toute la flash :
    `esptool --chip esp32s3 read_flash 0 ALL backup-16MB.bin`. Avec ce fichier, vous pouvez toujours revenir
    exactement à ce que vous avez acheté.

## Mise à jour

Une fois installé, le hotspot se met à jour tout seul : menu de la molette → *Firmware update*, la page
web *Firmware* ou `update install` sur la console. Voir [Mise à jour](update.md).
