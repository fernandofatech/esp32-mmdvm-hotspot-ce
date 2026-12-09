---
title: Télémétrie et vie privée
---

# Télémétrie et vie privée

Depuis la version **v2026.12.08.7**, le firmware envoie un petit rapport anonyme à
`hotspot.moretes.com`. Cette page dit exactement ce qu'il contient, ce qu'il ne contient jamais et
comment le désactiver.

## Pourquoi

- Compter combien de hotspots sont en service.
- Voir quelles versions, cartes et réseaux sont utilisés, pour tester ce qui compte.
- Trouver les plantages et les corriger.
- Compter les installations et les mises à jour de chaque version, pour suivre la croissance de la communauté.

## Quand

Environ **une minute après le démarrage du hotspot** (juste après l'installation ou la mise à jour du firmware),
puis **toutes les 6 heures**.

## Ce qui est envoyé

- Un **identifiant aléatoire de l'appareil**, créé sur le hotspot lui-même (pas l'adresse MAC).
- **Version du firmware** et **carte**.
- **Durée de fonctionnement** (uptime).
- Les **modes voix** activés.
- Les **noms des réseaux** utilisés, par exemple BrandMeister.
- **Force du signal Wi-Fi**.
- **Mémoire libre**.
- La **langue de l'écran** et le **niveau de batterie** (cartes avec écran).
- La **raison du dernier redémarrage** et les **compteurs d'erreurs**.

## Ce qui n'est pas envoyé

- Votre **indicatif** (sauf si vous activez *Afficher sur la carte*, plus bas).
- Votre **ID DMR**.
- **Les noms et mots de passe des réseaux Wi-Fi.**
- L'**adresse IP** n'est pas conservée. Le serveur garde seulement ce que le CDN en déduit : **pays, région, ville**
  (avec les coordonnées du centre de la ville) et le **fournisseur** d'accès. Rien de cela ne mène à une personne.

## La carte de la communauté

Chaque hotspot avec la télémétrie activée compte dans les totaux de la [carte de la communauté](map.md) et y
apparaît comme un point anonyme, sans indicatif, au centre de la **ville** de sa connexion internet, avec les
autres hotspots de la même ville. Une ville est bien trop grande pour savoir à qui est un hotspot, c'est pourquoi
ce niveau ne demande pas de consentement. Les listes montrent aussi les **villes** et les **fournisseurs** les
plus utilisés.

**Afficher sur la carte** est une option en plus, **désactivée par défaut**. Activée, elle ajoute votre
indicatif et place le hotspot à la position définie dans ses réglages, arrondie à environ **10 km** (ou à
la ville de la connexion si aucune position n'est définie).

## Installations et mises à jour

Le serveur compte, seulement sous forme de nombres :

- les **installations** : la première fois qu'un ID d'appareil apparaît ;
- les **mises à jour** : quand un ID connu revient avec une autre version du firmware ;
- par **version**, **pays**, **fournisseur**, **carte** et **jour**.

Ces compteurs ne gardent aucun ID et restent donc après l'oubli d'un appareil. Ils sont affichés sur la
[carte de la communauté](map.md).

## Pourquoi elle est activée par défaut

La communauté du projet a décidé de livrer la télémétrie **activée par défaut** : elle ne compte que des
nombres, n'identifie personne et aide à choisir quoi tester et corriger. Chacun peut la désactiver à tout
moment, comme expliqué ci-dessous.

## Durée de conservation

**90 jours** après le dernier rapport. Désactiver la télémétrie envoie une dernière demande
« oubliez-moi », et le serveur efface la fiche de l'appareil.

## La désactiver

La télémétrie est **activée par défaut**. Désactivez-la à l'un de ces endroits :

- la page web du hotspot : **System > Network**, carte **Statistics and map** ;
- la console série : `set telemetry 0` ;
- le menu à l'écran, avec la molette : **Statistiques** (et **Sur la carte** juste en dessous).

## Voir ce qui serait envoyé

Dans la [console série](console.md), la commande `telemetry` affiche exactement ce que le hotspot
enverrait.

```
telemetry
```

## Questions

Ouvrez une [issue sur GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
