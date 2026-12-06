# Écrans

Le hotspot de poche a un interrupteur d'alimentation et une **molette** : **tournez-la** pour passer d'une des cinq
pages à l'autre, **appuyez** pour ouvrir le menu, **maintenez** pour revenir en arrière. Toutes les images ci-dessous proviennent d'un vrai appareil avec
`tools/screenshot.py`, avec des stations d'exemple (`set privacy 1` et `demo`).

## Pendant un appel

![Call](../assets/screens/tft-call.png){ width="480" }

Qui parle (indicatif, nom, ville, pays et drapeau), le talkgroup et le time slot, la durée
de l'appel, et une ligne sur la carte du monde de votre hotspot jusqu'à la station. **TX** en haut
signifie que le hotspot émet vers votre radio.

## Au repos

![Idle](../assets/screens/tft-idle.png){ width="480" }

La dernière station entendue reste à l'écran avec l'heure à laquelle elle a été entendue.

## Appels récents

![Recent calls](../assets/screens/tft-recent.png){ width="480" }

## Réseau

![Network](../assets/screens/tft-network.png){ width="480" }

État de la connexion et master, modes activés, réseau Wi-Fi, signal et adresse.

## Système

![System](../assets/screens/tft-system.png){ width="480" }

## Talkgroups

| Liste | Choix | Lié |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Molette → menu → *Talkgroups* : tournez pour vous déplacer, **appuyez** pour lier. Le point vert marque le talkgroup
lié. Pour tout délier : menu → *Disconnect TG (4000)*. Voir [Talkgroups](talkgroups.md).

## Menu de la molette

![Menu](../assets/screens/tft-menu.png){ width="480" }

| Élément | Ce qu'il fait |
|---|---|
| Talkgroups | Choisit un favori et le lie |
| Disconnect TG (4000) | Libère les talkgroups dynamiques |
| Brightness | fort, moyen, faible (appuyez encore pour changer) |
| Screen off | Éteint le rétroéclairage ; tournez ou appuyez sur la molette pour le rallumer |
| Rotate screen | Retourne l'image de 180° (enregistré) |
| Send CW ID | Votre indicatif en morse sur la fréquence du hotspot |
| Back | Ferme le menu (ou maintenez la molette) |

## Interface web

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode* : réseau, port, mot de passe (jamais réaffiché une fois enregistré), master de secours, options,
et la carte **Talkgroups** avec les favoris, le catalogue BrandMeister, le bouton de déconnexion et
« un talkgroup à la fois ».

## Vos propres captures d'écran

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
