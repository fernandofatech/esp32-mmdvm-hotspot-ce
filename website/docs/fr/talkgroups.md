# Talkgroups

Avec une radio à canal unique, changer de talkgroup voulait dire composer le 4000 pour libérer l'ancien, puis
émettre sur le nouveau. Cette édition laisse le **hotspot** s'en charger.

## Lier un talkgroup

| Où | Comment |
|---|---|
| Écran | **Appuyez sur la molette** → *Talkgroups* → *Favoris* (ou une autre option, [plus bas](#a-lecran-le-menu-talkgroups)), tournez jusqu'à celui voulu, **appuyez** pour lier |
| Page web | *DMR Mode → Talkgroups* : appuyez sur **Link** sur un favori, saisissez un numéro, ou parcourez la liste |
| Console | `tg 91` |

Le hotspot envoie un court appel (environ une seconde, sans audio) vers le talkgroup, exactement comme une émission
depuis la radio, et le réseau l'ajoute comme talkgroup dynamique. Les autres stations sur ce talkgroup
peuvent voir votre indicatif un instant.

## À l'écran : le menu Talkgroups

*Demandé par les utilisateurs.* **Appuyez sur la molette** → *Talkgroups* ouvre un petit menu de choix :

| Option | Ce qu'elle fait |
|---|---|
| *Favoris* | Vos favoris, comme avant : tournez, **appuyez** pour lier |
| *Tous les talkgroups BrandMeister* | Toute la liste BrandMeister par région : d'abord votre pays (les trois premiers chiffres de votre DMR ID), puis *Monde* (numéros inférieurs à 1000), puis tous les autres pays. Ouvrez-en un, tournez jusqu'au talkgroup, **appuyez** pour le lier |
| *Taper un talkgroup* | Un clavier numérique (jusqu'à 7 chiffres). Le nom s'affiche quand le numéro est dans la liste BrandMeister ; **OK** le lie |
| *Appel privé* | Tapez un indicatif ou un DMR ID : voir le [mode appel privé](#mode-appel-prive-nouveau) plus bas |

**Maintenez** la molette pour revenir d'un pas. En tournant vite dans une longue liste, la sélection avance de cinq lignes à la fois.

Le hotspot télécharge la liste BrandMeister (environ 45 Ko) la première fois que vous l'ouvrez, la
garde en mémoire et en enregistre une copie dans sa flash, elle est donc encore là après un
redémarrage ; au bout de sept jours elle est téléchargée à nouveau. Sans internet, l'écran le dit :
**appuyez** pour réessayer.

| Menu Talkgroups | Tous les talkgroups BrandMeister | Liste d'une région |
|---|---|---|
| ![Menu Talkgroups](../assets/screens/tft-tg-menu.png) | ![Régions BrandMeister](../assets/screens/tft-tg-bm-regions.png) | ![Liste BrandMeister](../assets/screens/tft-tg-bm-list.png) |

À l'écran, le menu affiche *Favoris (3)* (le nombre de favoris enregistrés), *Tous les talkgroups
BrandMeister*, *Taper un talkgroup* et *Appel privé*. Les régions indiquent combien de talkgroups
chacune contient ; dans une région, la ligne du bas dit *appui : lier   maintien : retour*.

![Taper un talkgroup](../assets/screens/tft-tg-type.png){ width="480" }

*Taper un talkgroup* : tournez jusqu'à un chiffre et **appuyez** pour le taper, *del* efface,
**OK** lie. Le nom s'affiche au-dessus du numéro dès qu'il correspond à la liste BrandMeister (ici
724, *Brazil Nacional*).

## Mode appel privé (nouveau)

!!! warning "Pas encore testé en l'air"
    *Demandé par les utilisateurs.* Le mode appel privé est nouveau dans la v2026.12.07.3 et n'a pas
    encore été testé en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans
    [Aide](help.md).

Appelez une station en privé depuis une radio qui n'a que des canaux de talkgroup. **Appuyez sur la
molette** → *Talkgroups* → *Appel privé*, tapez l'indicatif (ou le DMR ID) et choisissez **OK** : le
hotspot le cherche sur radioid.net et affiche le nom, la ville et l'ID. **Appuyez** pour l'activer,
**maintenez** pour annuler.

| Indicatif ou DMR ID | PRIV à l'écran | Annuler l'appel privé |
|---|---|---|
| ![Clavier d'appel privé](../assets/screens/tft-tg-private.png) | ![Marque PRIV](../assets/screens/tft-tg-priv-marker.png) | ![Annuler l'appel privé](../assets/screens/tft-tg-menu-priv.png) |

Le clavier indique *Indicatif ou DMR ID, OK le cherche* : tournez jusqu'à une touche, **appuyez**
pour la taper, *del* efface, **OK** cherche la station.

Tant qu'il est actif :

- chaque appel de votre radio part sur le réseau comme **appel privé vers cette station**, quel que
  soit le talkgroup de la radio. Les appels vers 4000 (déconnexion) et 9990 (perroquet) ne changent pas ;
- l'écran affiche **PRIV** et l'indicatif en haut ;
- il s'arrête tout seul après **10 minutes** sans appel de votre radio, ou avec
  *Annuler l'appel privé …* dans le menu de la molette.

Console : `private PU2XYZ`, `private 7241234`, `private off`, et `private` pour voir l'état.

!!! note
    Votre radio affiche toujours le talkgroup appelé : le hotspot change la destination en chemin
    vers le réseau. La réponse revient comme un appel privé vers votre propre DMR ID.

## Libérer tous les talkgroups (4000)

| Où | Comment |
|---|---|
| Écran | **Appuyez sur la molette** → *Disconnect TG (4000)* → **appuyez** |
| Page web | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF et XLX reçoivent un appel privé vers le 4000 ; FreeDMR, ADN et SystemX un appel de groupe vers
le TG 4000, ce que chacun d'eux attend. Les talkgroups statiques (définis dans BrandMeister SelfCare ou avec
les options RPTO) ne sont pas affectés.

## Un talkgroup à la fois

Activez-le avec l'interrupteur de la page web ou `set single 1`. Lorsque votre radio appelle un autre
talkgroup, l'appel passe normalement ; quand vous relâchez le PTT, le hotspot libère les autres (4000)
et lie de nouveau le nouveau. Vous vous retrouvez toujours uniquement sur le dernier talkgroup que vous avez appelé.

FreeDMR a la même idée intégrée : `SINGLE=1` dans les [options](networks.md#options-rpto).

## Favoris

Jusqu'à 16 talkgroups avec un nom, affichés sur l'écran TALKGROUPS.

- Page web : **★ Add** à côté d'un numéro ou d'une entrée du catalogue, **✕** pour supprimer.
- Console : `fav`, `fav add 91 World-wide`, `fav del 91`.

## Le catalogue BrandMeister

Sur la page web, ouvrez **Browse BrandMeister talkgroups** : la liste officielle (environ 1 850
talkgroups dans 155 pays) est chargée par votre navigateur directement depuis
`api.brandmeister.network` (l'écran a sa propre copie, voir plus haut). Choisissez un pays, ou cherchez par
nom ou par numéro, puis **Link** ou **★**.

!!! note
    Certains talkgroups régionaux ne figurent pas dans la liste publique de BrandMeister. Saisissez plutôt leur numéro.
    Les autres réseaux n'ont pas de liste publique : utilisez les numéros et les favoris.

## Réflecteurs XLX

Sur un réflecteur XLX, un appel privé vers **4001–4026** sélectionne le module A–Z et le 4000 déconnecte ;
parlez ensuite sur le TG 9, time slot 2. `tg 4001` lie le module A depuis le hotspot.
