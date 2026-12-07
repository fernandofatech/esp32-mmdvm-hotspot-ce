# Écrans

Le hotspot de poche a un interrupteur d'alimentation et une **molette** : **tournez-la** pour passer d'une des cinq
pages à l'autre, **appuyez** pour ouvrir le menu, **maintenez** pour revenir en arrière. Les points en bas indiquent laquelle des cinq pages est à l'écran. Toutes les images ci-dessous proviennent d'un vrai appareil avec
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

![Menu Talkgroups](../assets/screens/tft-tg-menu.png){ width="480" }

| Liste | Choix | Lié |
|---|---|---|
| ![TG list](../assets/screens/tft-tg-list.png) | ![Choose](../assets/screens/tft-choose-tg.png) | ![Linked](../assets/screens/tft-linked.png) |

Molette → menu → *Talkgroups* ouvre un menu de choix : *Favoris*, *Tous les talkgroups BrandMeister*
(toute la liste officielle, par région), *Taper un talkgroup* et *Appel privé*. Dans une liste,
tournez pour vous déplacer et **appuyez** pour lier ; le point vert marque le talkgroup lié. Pour
tout délier : menu → *Disconnect TG (4000)*. Chaque option, en images :
[Talkgroups](talkgroups.md#a-lecran-le-menu-talkgroups).

## Menu de la molette

| Menu | Pendant ou après un appel |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Élément | Ce qu'il fait |
|---|---|
| Link TG *n* (*callsign*) | Apparaît pendant qu'une station parle (ou vient de parler) sur un talkgroup auquel vous n'êtes pas lié : un appui le lie. Pendant un appel, le menu s'ouvre sur cet élément |
| Talkgroups | Favoris, tous les talkgroups BrandMeister par région, taper un numéro ou un appel privé (voir [Talkgroups](talkgroups.md)) |
| Annuler l'appel privé *indicatif* | N'apparaît que lorsque le mode appel privé est actif : l'arrête |
| Disconnect TG (4000) | Libère les talkgroups dynamiques (affiche celui qui est lié, par ex. *Disconnect TG 724*) |
| Wi-Fi networks | Vos réseaux enregistrés avec leur signal ; appuyez sur l'un d'eux pour basculer dessus, ou cherchez un nouveau réseau et tapez son mot de passe avec le bouton |
| Web page (QR code) | Affiche un QR code : visez-le avec l'appareil photo du téléphone pour ouvrir le tableau de bord |
| Today | Appels, temps d'antenne et talkgroups les plus actifs depuis minuit |
| Radio setup | Ce qu'il faut programmer dans votre radio : fréquence, color code, time slot, ID |
| Brightness | fort, moyen, faible (enregistré) |
| Screen off | Éteint le rétroéclairage ; tournez ou appuyez sur la molette pour le rallumer |
| Screen timeout | jamais, 1, 5, 15 ou 30 minutes sans utilisation (enregistré) |
| Battery saver | Sur batterie, la luminosité *fort* devient *moyen* (enregistré, activé par défaut) |
| Rotate screen | Retourne l'image de 180° (enregistré) |
| Language | La langue de l'écran : English, Español, Português, Italiano, Français, 日本語. Chaque appui passe à la suivante (enregistré) |
| Send CW ID | Votre indicatif en morse sur la fréquence du hotspot |
| Firmware update | Cherche une nouvelle version et l'installe (voir [Mise à jour](update.md)). Affiche *Firmware update: vX ready* quand une version attend |
| Credits | La version, qui a fait le firmware, et l'hommage à Gustavo, PU4BLA (voir [Crédits](#credits)) |
| Restart hotspot | Appuyez deux fois pour confirmer |
| Back | Ferme le menu (ou maintenez la molette) |

Le menu défile ; la barre à droite indique où vous en êtes. Il s'ouvre sur le dernier élément utilisé et
se ferme tout seul après 15 secondes sans utilisation (les pages ci-dessous après 60 secondes).

## Langue de l'écran

!!! tip "À la demande des utilisateurs"
    L'écran parle anglais, espagnol, portugais, italien, français et japonais. Ouvrez le menu, allez
    sur **Language** et appuyez sur le bouton jusqu'à ce que le menu s'affiche dans la langue voulue ;
    le changement est immédiat et conservé après un redémarrage. L'élément se termine toujours par
    *(Language)* en anglais, pour le retrouver même sur un écran que vous ne savez pas lire. Depuis la
    console série : `set lang fr` (`en`, `es`, `pt`, `it`, `fr`, `ja`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

Tant que vous n'avez pas choisi de langue, l'écran suit la langue du navigateur utilisé pour la première configuration (la page web l'indique une fois au hotspot) ; après tout choix au bouton ou à la console, il reste comme vous l'avez réglé.

## Écran de démarrage personnalisé

!!! tip "Demandé par les utilisateurs"
    Mettez votre image ou votre indicatif sur l'écran de démarrage, directement depuis l'interface web :
    **Paramètres → Paramètres matériels**, carte **Écran de démarrage** (cartes avec écran uniquement).

| Sur la page web | Sur le hotspot |
|---|---|
| ![Carte Écran de démarrage](../assets/screens/web/bootlogo.png) | ![Écran de démarrage personnalisé](../assets/screens/tft-bootlogo.png) |

- **Image** : choisissez un fichier PNG, JPG, GIF ou WebP. Elle est ajustée à l'écran sur une couleur de
  fond (prise dans le coin en haut à gauche de l'image, modifiable) ; *recadrer pour remplir* couvre
  toute la zone.
- **Texte** : un indicatif (jusqu'à 16 caractères) et une deuxième ligne facultative plus petite, avec
  les couleurs du texte et du fond. Le texte est aussi grand que possible.

L'aperçu montre exactement ce que l'écran affichera, avec la bande du bas : la version et les crédits
des auteurs y restent toujours. **Enregistrer sur le hotspot** l'enregistre et le hotspot l'affiche
3 secondes tout de suite, puis à chaque démarrage. **Revenir au défaut** la supprime (aussi
`bootlogo reset` sur la console série).

## QR code de la page web

![QR code](../assets/screens/tft-qr.png){ width="480" }

Pas d'adresse IP à saisir : ouvrez le menu, choisissez *Web page (QR code)* et visez l'écran avec
l'appareil photo du téléphone. Si le hotspot est dans son propre point d'accès (première configuration), rejoignez d'abord son Wi-Fi.

## Wi-Fi networks

![Wi-Fi networks](../assets/screens/tft-wifi.png){ width="480" }

Les réseaux enregistrés sur le hotspot (jusqu'à 6), celui en cours d'utilisation en vert, et le signal
de chacun de ceux à portée (*not seen* quand il ne l'est pas). Tournez pour choisir, **appuyez** pour
basculer : le hotspot se connecte à ce réseau et affiche le résultat. S'il ne répond pas, le hotspot
revient à essayer tous les réseaux enregistrés, comme à l'allumage.

### Rejoindre un nouveau réseau avec le bouton

!!! tip "Demandé par les utilisateurs"
    Ajouté dans la v2026.12.07.1 à la demande des utilisateurs : rejoindre un nouveau réseau Wi-Fi avec le
    seul bouton, sans téléphone ni ordinateur.

La dernière ligne de la liste, *Search for networks...*, cherche les réseaux à portée.

| Réseaux à portée | Clavier du mot de passe |
|---|---|
| ![Réseaux à portée](../assets/screens/tft-wifi-scan.png) | ![Clavier du mot de passe](../assets/screens/tft-wifi-keyboard.png) |
| **Connexion** | **Mauvais mot de passe** |
| ![Connexion](../assets/screens/tft-wifi-joining.png) | ![Mauvais mot de passe](../assets/screens/tft-wifi-wrong.png) |

1. Appuyez sur *Search for networks...*. Après quelques secondes la liste montre les réseaux à
   portée, du plus fort au plus faible : celui en service (*in use*), ceux déjà enregistrés (*saved*),
   les réseaux ouverts (*open*), un cadenas sur ceux qui ont un mot de passe et le signal en dBm.
   *Search again*, à la fin, cherche de nouveau.
2. Appuyez sur un réseau. Un réseau enregistré se connecte tout de suite, un réseau ouvert se connecte
   sans mot de passe et, pour les autres, un clavier s'ouvre.
3. Sur le clavier, **tournez** pour passer d'une touche à l'autre (après la dernière on revient à la
   première) et **appuyez** pour la taper. Rangée du bas : `ABC`/`abc` majuscules ou minuscules,
   `#+=` symboles, `space` espace, `del` efface le dernier caractère, `hide`/`show` masque le mot de
   passe, `OK` connecte. Un mot de passe Wi-Fi a au moins 8 caractères.
4. Pendant la connexion l'écran affiche *Connecting to ...*. Si cela marche, le réseau est
   **enregistré** dans un emplacement libre (le même si ce nom est déjà enregistré ; si les 6 sont
   pris, le dernier qui n'est ni celui par défaut ni celui en service est remplacé) et le hotspot
   continue avec lui, réseau DMR compris. Sinon, le clavier revient avec *Did not connect: check the
   password* et ce que vous avez tapé, prêt à corriger.

**Maintenir** revient d'un pas : clavier, liste des réseaux, réseaux enregistrés, menu. Les réseaux
peuvent toujours être ajoutés aussi sur la page web, la console ou l'[installateur](web-installer.md).

## Today

![Today](../assets/screens/tft-today.png){ width="480" }

Depuis minuit (heure locale) : nombre d'appels (et combien viennent de votre radio), temps d'antenne,
l'appel le plus long et les talkgroups les plus actifs. Les mêmes données sur la console : `today`.

## Radio setup

![Radio setup](../assets/screens/tft-radio.png){ width="480" }

Tout ce dont le canal de votre radio a besoin, en gros caractères : fréquence, color code, time slot,
un talkgroup pour commencer et votre DMR ID. Pratique pour programmer une radio loin de chez vous.

## Firmware update

![Firmware update](../assets/screens/tft-update.png){ width="480" }

L'ouverture de la page cherche la dernière version sur GitHub. Quand il y en a une plus récente,
appuyez une fois pour armer et une autre fois pour installer ; la progression s'affiche à l'écran et
le hotspot redémarre tout seul. Voir [Mise à jour](update.md).

## Crédits

![Crédits](../assets/screens/tft-credits.png){ width="480" }

Menu → *Crédits* : la version, le firmware original de PD2EMC & PD8JO, le firmware du modem de
CA6JAU, la Community Edition de PU2TQF, et l'hommage à Gustavo, PU4BLA (Silent Key 2024). Voir
[En mémoire de PU4BLA](in-memory.md).

### Où voir la version

La version (par exemple *v2026.12.07.3*) s'affiche en grand sur l'écran de démarrage, en bas à
gauche des menus et des listes, dans *Crédits*, en pied de la page web et avec `version` sur la
console série. Indiquez-la quand vous signalez un problème.

## Interface web

![Dashboard](../assets/screens/web/dashboard.png)

*Tableau de bord* : l'écran du hotspot en direct avec les mêmes commandes que le bouton rotatif, les derniers appels et l'état de chaque mode et service.

![DMR page](../assets/screens/web/dmr.png)

*DMR Mode* : réseau, port, mot de passe (jamais réaffiché une fois enregistré), master de secours, options,
et la carte **Talkgroups** avec les favoris, le catalogue BrandMeister, le bouton de déconnexion et
« un talkgroup à la fois ».

### Langues

![Firmware page in Japanese](../assets/screens/web/firmware-ja.png)

L'interface web parle anglais, espagnol, portugais, italien, français et japonais. Elle suit la langue
du navigateur ; le sélecteur en haut à droite (EN, ES, PT, IT, FR, JA) la change, et le choix est
conservé dans ce navigateur.

## Vos propres captures d'écran

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
