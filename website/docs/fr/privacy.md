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

## Quand

Environ **toutes les 6 heures**, et une fois quelques minutes après le démarrage du hotspot.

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
- L'**adresse IP** n'est pas conservée. Le serveur ne garde que le pays et la ville que le CDN en
  déduit.

## La carte de la communauté

Chaque hotspot avec la télémétrie activée compte dans les totaux de la
[carte de la communauté](map.md) et y apparaît comme un point anonyme, sans indicatif : à la ville de
sa connexion internet telle que la voit le CDN, arrondie à environ **100 km**, regroupé avec les
autres hotspots de la même zone.

**Afficher sur la carte** est une option en plus, **désactivée par défaut**. Activée, elle ajoute
votre indicatif, et le hotspot est placé à la position définie dans les réglages du hotspot, arrondie
à environ **10 km** (ou à la ville de la connexion arrondie à 10 km si aucune position n'est
définie).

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
