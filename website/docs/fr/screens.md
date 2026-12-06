# Écrans

Le hotspot de poche TFT a cinq pages. Le **bouton 2** (ou un tour de molette) passe à la suivante,
le **bouton 1** change la luminosité. Toutes les images ci-dessous proviennent d'un vrai appareil avec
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

**Appuyez** pour choisir, tournez pour vous déplacer, **appuyez** pour lier. Le point vert marque le talkgroup lié.
**Maintenez le bouton 2** n'importe où pour déconnecter (4000). Voir [Talkgroups](talkgroups.md).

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
