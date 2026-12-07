# Mise à jour

Le hotspot se met à jour tout seul à partir des [versions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
de ce projet : pas d'ordinateur ni de fichier à télécharger. Il lui faut Internet sur son Wi-Fi.

## Avec la molette

Menu → **Firmware update**. La page affiche la version présente sur le hotspot et la dernière version :

- *Up to date* : rien à faire.
- *Update available* : appuyez une fois (*push again to install*), puis appuyez encore. Le
  téléchargement dure environ une minute ; la progression s'affiche à l'écran et le hotspot redémarre
  avec la nouvelle version.

Quand une version attend, l'élément du menu affiche lui-même *Firmware update: vX ready*.

![Firmware update](../assets/screens/tft-update.png){ width="480" }

## Depuis la page web

*Menu → System → Firmware*. La carte **ESP32 firmware** affiche *Community Edition* avec sa version et
la dernière version (*Check now* redemande). **Install** la télécharge et l'écrit ; la page suit la
progression.

![Firmware page](../assets/screens/web/firmware.png)

*Other update options* conserve les anciennes méthodes : envoyer un fichier `.bin`, installer le
firmware d'origine de PD2EMC et PD8JO, ou (ETH-Elite) l'image d'usine.

## Depuis la console

```text
update            # état : version actuelle, dernière version, progression
update check      # interroger GitHub maintenant
update install    # télécharger et installer la dernière version
```

## Quelle version ai-je ?

La version (par exemple *v2026.12.07.3*) s'affiche en grand à chaque démarrage du hotspot, en bas à
gauche des menus de la molette, dans *Menu → Crédits*, en pied de chaque page web et avec `version`
sur la console série. Indiquez-la quand vous signalez un problème.

## Ce qui se passe, et ce qui est sûr

- Le firmware est écrit dans l'**autre** slot d'application ; celui qui tourne n'est pas touché tant que
  le nouveau n'est pas complet et vérifié. Un téléchargement échoué ou interrompu ne change rien :
  recommencez.
- Un fichier construit pour une autre carte est refusé avant toute écriture (*Wrong firmware*).
- Les réglages (Wi-Fi, indicatif, réseau, favoris) sont conservés.
- Les builds faits à partir de votre propre source affichent `dev` et voient chaque version comme plus
  récente.

!!! warning "Double démarrage avec le firmware d'usine"
    Si vous gardez le firmware du vendeur dans le premier slot et faites tourner celui-ci depuis le
    second ([Installation → double démarrage](install.md#3-keep-the-factory-firmware-dual-boot)), une
    mise à jour écrit dans le premier slot et **remplace le firmware d'usine**. Gardez votre sauvegarde
    complète (`read_flash 0 ALL`) : avec elle, vous pouvez toujours réécrire le firmware d'usine, ou le
    restaurer depuis l'[installateur en ligne](web-installer.md).

## Autres méthodes

- **Installateur du navigateur :** appuyez de nouveau sur le bouton d'installation et choisissez de *ne pas* effacer : les réglages sont conservés.
- **Fichiers de version :** `esptool write_flash 0x10000 <board>-app.bin`.
