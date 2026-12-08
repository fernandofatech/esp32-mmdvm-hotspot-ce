# Mise à jour

Le hotspot se met à jour tout seul depuis les [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
de ce projet : ni ordinateur ni fichier à télécharger. Il lui faut internet sur son Wi-Fi.

## Canaux : stable et bêta {#canaux-stable-et-beta}

| Canal | Ce que vous recevez | Forme de la version |
|---|---|---|
| **Stable** (par défaut) | Des versions déjà testées en l'air par plus de monde. Recommandé pour tous. | `v2026.12.08.2` |
| **Bêta** | Des versions de test avec les nouveautés, publiées avant de devenir stables. Les versions stables plus récentes apparaissent aussi ici. | `v2026.12.09.1-beta` |

Le canal décide seulement quelle version le hotspot propose comme *la mise à jour*. Vous pouvez
toujours installer à la main n'importe quelle version de la liste, des deux canaux.

Changez de canal avec le bouton rotatif (première ligne de la page de mise à jour), sur la page web
(*Canal de mise à jour*) ou dans la console (`update channel beta`). Un build bêta démarre déjà sur
le canal bêta.

!!! tip "Un problème dans une bêta ?"
    Ouvrez une [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) avec la
    version (par exemple *v2026.12.09.1-beta*) et ce qui s'est passé. Revenir à la stable prend une
    minute (voir plus bas).

## Avec le bouton rotatif

Menu → **Mise à jour firmware**. La page montre :

- la version du hotspot et l'état (*À jour*, *Mise à jour disponible : vX*, ...) ;
- **Canal : Stable / Bêta**, la première ligne : appuyez pour le changer ;
- les versions que GitHub a pour cette carte, de la plus récente à la plus ancienne, chacune avec
  *stable* ou *bêta* et *installée*, *la plus récente* ou sa date.

Tournez jusqu'à une version et appuyez : l'aide devient *APPUYEZ ENCORE POUR INSTALLER vX*.
Appuyez encore. Le hotspot redémarre, télécharge la version juste après le démarrage (environ une
minute, *ne pas éteindre*) et redémarre encore avec elle.

## Revenir à une version précédente (rollback) {#rollback}

Choisissez une version plus ancienne dans la même liste (bouton, page web ou
`update install <version>`). Elle s'installe comme une mise à jour. Les réglages restent.

!!! note "Versions antérieures à v2026.12.08.2"
    Elles n'ont ni canaux ni liste de versions. Si vous revenez à l'une d'elles, sa propre mise à
    jour vous ramène à la version **stable** la plus récente ; pour une bêta ou une autre version,
    utilisez l'[installateur en ligne](web-installer.md) sans effacer.

## Depuis la page web

*Menu → System → Firmware*. La carte **ESP32 firmware** montre la version, le sélecteur **Canal de
mise à jour** et la version la plus récente du canal (*Check now* redemande à GitHub). *Install the
update and restart* l'installe. **Choisir une version (revenir en arrière)** liste toutes les
versions avec un bouton *Install*. La page suit la progression et se recharge au retour du hotspot.

## Depuis la console

```text
update                    # état : ce build, canal, la plus récente du canal
update check              # demander à GitHub maintenant
update list               # toutes les versions pour cette carte, stables et bêta
update channel stable     # ou : update channel beta
update install            # la version la plus récente du canal
update install v2026.12.07.4   # exactement cette version (plus récente ou plus ancienne)
```

## Depuis le navigateur

L'[installateur en ligne](web-installer.md) a un sélecteur **Version** : stable la plus récente
(recommandée), bêta la plus récente, versions précédentes et le build de développement. N'effacez
pas si vous voulez garder vos réglages.

## Quelle version ai-je ?

La version (par exemple *v2026.12.08.2*) s'affiche en grand à chaque démarrage, en bas à gauche des
menus du bouton, dans *Menu → Crédits*, en pied de chaque page web et avec `version` dans la console
série. Indiquez-la quand vous signalez un problème.

## Ce qui se passe, et ce qui est sûr

- **Il redémarre d'abord.** HTTPS a besoin de mémoire interne qu'un hotspot allumé depuis des
  heures n'a plus d'un seul bloc (c'était l'erreur *Download failed (HTTP -5)*). Il enregistre donc
  la demande, redémarre et télécharge juste après le démarrage, avant que le réseau DMR et le modem
  n'occupent cette mémoire. Puis il redémarre sur la nouvelle version.
- Le firmware est écrit dans l'**autre** slot ; celui qui tourne reste intact jusqu'à ce que le
  nouveau soit complet et vérifié. Un téléchargement raté ne change rien : le hotspot démarre
  normalement avec sa version et affiche la raison.
- Un fichier pour une autre carte est refusé avant toute écriture (*Wrong firmware*).
- Les réglages (Wi-Fi, indicatif, réseau, favoris) restent.

!!! warning "Dual boot avec le firmware d'usine"
    Si vous gardez le firmware du vendeur dans le premier slot et utilisez celui-ci dans le second
    ([Installation → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), une mise à jour
    écrit dans le premier slot et **remplace le firmware d'usine**. Gardez la sauvegarde complète
    (`read_flash 0 ALL`).

## Numéros de version

`vANNÉE.MOIS.JOUR.N` : la date de la release et son numéro ce jour-là. Une bêta ajoute `-beta`
(`-beta.2` pour une deuxième). Le même numéro sans `-beta` est plus récent que la bêta : la bêta est
devenue stable.

## Autres moyens

- **Installateur dans le navigateur :** réinstallez sans effacer : les réglages restent.
- **Fichiers de la release :** `esptool write_flash 0x10000 <carte>-app.bin`.
