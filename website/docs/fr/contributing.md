# Contribuer

Cette édition existe parce que des radioamateurs ont partagé ce qu'ils ont appris. Vous pouvez aider de nombreuses façons, et aucune
ne demande d'être programmeur.

## Signaler un problème

[Ouvrez une issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) et
choisissez le type : bug, nouveau réseau, traduction, nouvelle carte, idée. Pour les bugs, la sortie de `status`,
`diag`, `stats` et `logs 100` (voir [Diagnostics](diagnostics.md)) évite beaucoup de tâtonnements.

## Bonnes premières contributions

- **Tester sur votre réseau** (TGIF, FreeDMR, ADN, DMR+, SystemX, XLX) et nous dire ce qui fonctionne.
- **Traductions** : le site se trouve dans `website/docs/<language>/`. Corrigez une phrase ou ajoutez une langue.
- **Masters** : un hôte manquant ou obsolète dans `src/web/include/bm_servers.h`.
- **Captures d'écran et photos** d'autres cartes et boîtiers.
- **Documentation** : tout ce qui vous a troublé mérite une ligne ici.

## Pull requests

1. Faites un fork, créez une branche à partir de `main`, un seul sujet par pull request.
2. `pio run -e tdisplay-s3 -e eth-elite` et `make -C test` doivent passer (GitHub Actions le vérifie).
3. Expliquez ce que vous avez testé et sur quel matériel.
4. Conservez l'en-tête de licence et les crédits à PD2EMC & PD8JO dans chaque fichier que vous modifiez.

Les correctifs qui s'appliquent aussi au [projet d'origine](https://github.com/javastraat/esp32_mmdvm_hotspot)
lui sont proposés en premier, pour que tout le monde en profite.

## Style de code

Suivez ce qui vous entoure : 2 espaces, des commentaires qui disent *pourquoi*, anglais dans le code et les journaux, aucun secret
dans les journaux ni sur la console. Gardez à l'esprit la RAM interne : les gros tampons vont en PSRAM.
