# Talkgroups

Avec une radio à canal unique, changer de talkgroup voulait dire composer le 4000 pour libérer l'ancien, puis
émettre sur le nouveau. Cette édition laisse le **hotspot** s'en charger.

## Lier un talkgroup

| Où | Comment |
|---|---|
| Écran | Allez sur **TALKGROUPS** (bouton 2 / tournez la molette), **appuyez** pour choisir, tournez pour vous déplacer, **appuyez** de nouveau pour lier |
| Page web | *DMR Mode → Talkgroups* : appuyez sur **Link** sur un favori, saisissez un numéro, ou parcourez la liste |
| Console | `tg 91` |

Le hotspot envoie un court appel (environ une seconde, sans audio) vers le talkgroup, exactement comme une émission
depuis la radio, et le réseau l'ajoute comme talkgroup dynamique. Les autres stations sur ce talkgroup
peuvent voir votre indicatif un instant.

## Libérer tous les talkgroups (4000)

| Où | Comment |
|---|---|
| Écran | **Maintenez le bouton 2** sur n'importe quel écran |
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
`api.brandmeister.network`, le hotspot n'en garde donc aucune copie en mémoire. Choisissez un pays, ou cherchez par
nom ou par numéro, puis **Link** ou **★**.

!!! note
    Certains talkgroups régionaux ne figurent pas dans la liste publique de BrandMeister. Saisissez plutôt leur numéro.
    Les autres réseaux n'ont pas de liste publique : utilisez les numéros et les favoris.

## Réflecteurs XLX

Sur un réflecteur XLX, un appel privé vers **4001–4026** sélectionne le module A–Z et le 4000 déconnecte ;
parlez ensuite sur le TG 9, time slot 2. `tg 4001` lie le module A depuis le hotspot.
