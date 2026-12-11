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
| *Talkgroups statiques (BM)* | Seulement avec une clé API enregistrée : les talkgroups statiques du hotspot sur BrandMeister ou TGIF, voir le [gestionnaire BrandMeister](#bm-manager) |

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

## Gestionnaire BrandMeister et TGIF { #bm-manager }

!!! tip "Demandé par les utilisateurs"
    Comme le BM Manager de Pi-Star et WPSD : voir, ajouter et retirer les talkgroups **statiques** de
    votre hotspot sur BrandMeister ou TGIF, et couper les dynamiques, depuis le hotspot lui-même.

!!! warning "Pas encore testé en l'air"
    Le gestionnaire BrandMeister et TGIF est nouveau et n'a pas encore été testé en l'air (il faut votre
    propre clé d'API). Si vous l'essayez, dites-nous comment ça s'est passé dans [Aide](help.md).

Les talkgroups statiques restent liés sur le réseau en permanence, même après un redémarrage, jusqu'à
ce que vous les retiriez. Les dynamiques (liés en émettant) tombent au bout d'un moment ou avec 4000.

Le gestionnaire apparaît quand le master DMR est BrandMeister (`*.brandmeister.network`) ou TGIF
(`tgif.network`). Il utilise l'ID avec lequel le hotspot se connecte : le DMR ID, ou le DMR ID suivi
des deux chiffres de l'ESSID (`724123401`). La carte de la page web l'affiche.

### La clé API

Les modifications demandent une clé personnelle. Le hotspot la garde dans ses réglages et ne
l'affiche plus jamais : la page web et la console disent seulement si une clé est enregistrée, et elle
est exclue de l'export de la configuration.

**BrandMeister**

1. Connectez-vous à [BrandMeister SelfCare](https://brandmeister.network/).
2. Ouvrez *Profile settings* (votre indicatif, en haut à droite) → *API keys* → *Add*.
3. Donnez-lui un nom, créez-la et **copiez toute la clé** tout de suite : elle est longue et
   BrandMeister ne l'affiche qu'une fois.
4. Collez-la sur le hotspot : *DMR Mode → Gestionnaire BrandMeister → Clé API* → **Enregistrer la
   clé**, ou `set bmkey <clé>` dans la [console](console.md).

Lire la liste fonctionne sans clé ; ajouter, retirer et couper en ont besoin. La clé doit appartenir
au compte titulaire du DMR ID du hotspot.

**TGIF**

1. Connectez-vous à [TGIF Self Care](https://tgif.network/).
2. Ouvrez *Static Talkgroups & API Tokens*, tapez l'ID exact du hotspot (avec l'ESSID, comme la carte
   l'affiche), une étiquette si vous voulez, et créez le jeton.
3. Copiez-le tout de suite : TGIF ne l'affiche qu'une fois et il ne vaut que pour cet ID. Ce n'est pas
   le mot de passe du hotspot.
4. Collez-le sur le hotspot : *DMR Mode → Gestionnaire TGIF → Clé API*, ou `set tgifkey <jeton>`.

TGIF demande aux clients de ne pas l'interroger en boucle : le hotspot lit la liste une fois à
l'ouverture de la page et après chaque modification ; **Refresh** la relit. TGIF n'a pas d'API pour
les talkgroups dynamiques : pour eux, utilisez **Disconnect talkgroups (4000)**. Les timeslots proposés
suivent ce qu'indique TGIF (hotspots simplex : TS2), de même que la limite par timeslot.

### Sur la page web

*DMR Mode*, sous *Talkgroups* : les talkgroups statiques avec **✕** pour en retirer un, un numéro et un
timeslot avec **Ajouter en statique** (TS2 par défaut), les talkgroups dynamiques avec **Couper les
talkgroups dynamiques** (BrandMeister seulement) et **Refresh**. Les problèmes sont expliqués sur la
carte : pas de clé, clé refusée (401), clé non valable pour cet ID (403), le réseau ne connaît pas
encore le hotspot, pas d'internet.

!!! note "Quel timeslot ?"
    Un hotspot simplex travaille sur TS2, d'où TS2 par défaut. D'anciennes configurations BrandMeister
    utilisaient TS0 pour les hotspots simplex : si un talkgroup statique ne passe pas sur TS2, essayez
    TS0. **Couper les talkgroups dynamiques** vide TS0, TS1 et TS2.

### À l'écran

Avec une clé enregistrée pour le réseau actuel, **Appuyez sur la molette** → *Talkgroups* a une option
de plus, *Talkgroups statiques (BM)* (ou *(TGIF)*). Elle lit la liste sur le réseau :

- la première ligne, *+ Rendre le TG 91 statique*, rend statique le talkgroup auquel vous êtes lié
  (TS2). Elle n'apparaît que si ce talkgroup n'est pas encore statique ;
- tournez jusqu'à un talkgroup statique et **appuyez** : *Le retirer des statiques ?* **Appuyez** pour
  le retirer, **maintenez** pour annuler.

La ligne sous la liste affiche *Interrogation du réseau...*, *Fait* ou ce qui n'a pas marché. La clé
elle-même se règle sur la page web ou dans la console.

### Dans la console

| Commande | Ce qu'elle fait |
|---|---|
| `bm static` | Les talkgroups statiques (et, sur BrandMeister, dynamiques) du hotspot |
| `bm add <tg> [slot]` | Ajoute un talkgroup statique (slot 2 par défaut) |
| `bm del <tg> [slot]` | Retire un talkgroup statique |
| `bm drop` | Coupe les talkgroups dynamiques (BrandMeister) |
| `set bmkey <clé>` · `set tgifkey <jeton>` | Enregistre la clé ; la réponse est seulement *saved*. `set bmkey -` la supprime |
| `get bmkey` · `get tgifkey` | *set* ou *not set* (la clé n'est jamais affichée) |


## Un talkgroup à la fois

Activez-le avec l'interrupteur de la page web ou `set single 1`. Lorsque votre radio appelle un autre
talkgroup, l'appel passe normalement ; quand vous relâchez le PTT, le hotspot libère les autres (4000)
et lie de nouveau le nouveau. Vous vous retrouvez toujours uniquement sur le dernier talkgroup que vous avez appelé.

FreeDMR a la même idée intégrée : `SINGLE=1` dans les [options](networks.md#options-rpto).

## Commandes à distance depuis votre radio { #remote-commands }

!!! tip "À la demande des utilisateurs"
    Comme le RemoteCommand de Pi-Star : pilotez le hotspot depuis la radio, pratique quand l'écran et
    la page web sont hors de portée.

!!! warning "Pas encore testé en l'air"
    Les commandes à distance depuis la radio n'ont pas encore été testées en l'air. Si vous les essayez,
    dites-nous comment ça s'est passé dans [Aide](help.md).

Activez-les avec l'interrupteur **Remote commands from my radio** sur la page DMR de l'interface
web, ou avec `set rfcmd 1` sur la console (désactivé par défaut). Ensuite, un **appel privé** de
votre radio vers l'un de ces ID exécute une commande :

| Appel privé vers | Ce qui se passe |
|---|---|
| 999001 | Redémarre le hotspot (3 secondes plus tard) |
| 999002 | Charge le profil enregistré suivant (l'écran indique *Aucun profil* s'il n'y en a pas) |
| 999003 | Se reconnecte au réseau DMR |
| 999004 | Envoie votre indicatif et l'adresse IP du hotspot en CW sur la fréquence du hotspot : écoutez-la sur la radio quand il n'y a pas d'écran |
| 999005 | Active ou désactive « un talkgroup à la fois » |

Programmez dans la radio un contact d'appel privé par commande. Les règles :

- seuls comptent les appels de **votre propre DMR ID** (celui des réglages du hotspot). Les autres
  radios à portée qui appellent le même numéro sont ignorées, tout comme ce qui vient du réseau ;
- l'appel **n'est pas envoyé au réseau**, et il ne lie ni ne libère aucun talkgroup ;
- l'écran affiche *COMMANDE À DISTANCE* avec l'action effectuée, et le journal une ligne `[RFCMD]`.

## SMS et GPS depuis votre radio (BrandMeister) { #sms-gps }

Les messages texte et les positions GPS d'une radio DMR passent maintenant par le hotspot dans les
deux sens, comme sur un hotspot Pi-Star : les préambules de données, l'en-tête de données et ses blocs
vont au réseau, et les messages qui viennent du réseau (un SMS pour vous) sont émis vers la radio. Le
hotspot ne lit pas le texte ; l'écran affiche *SMS / données* avec la source et la destination, et le
journal une ligne `[DMR] SMS/data`. `stats` et `diag` comptent les appels de données dans les deux
sens.

**Envoyez un SMS de test.** Sur BrandMeister, le service SMS **262993** répond aux messages. Sur la
radio, écrivez un message texte avec le mot `help`, envoyez-le en message **privé** à l'ID 262993 sur
le canal du hotspot (TS2) et attendez quelques secondes : la réponse, avec la liste des commandes,
revient en SMS sur la radio. Le format SMS de la radio doit correspondre à la **Brand** choisie dans
BrandMeister SelfCare ; sans réponse, essayez l'autre format SMS de la radio (sur AnyTone : *Motorola*,
*Hytera* ou *DMR standard*). Sur le tableau de bord BrandMeister (*Last Heard*), le message apparaît
comme un appel de données de votre ID vers 262993.

**GPS vers APRS.** Les radios avec GPS envoient leur position en appel de données privé à la
passerelle APRS de BrandMeister, ID **MCC + 999** : les trois premiers chiffres sont le code pays de
votre master BrandMeister (310999 aux États-Unis, 262999 en Allemagne, 724999 au Brésil). Dans la
radio, créez un contact privé vers cet ID, choisissez-le comme destination GPS et réglez un intervalle.
Dans BrandMeister SelfCare, indiquez votre indicatif APRS, le SSID, l'icône et la **Brand**. Quelques
minutes plus tard, la radio apparaît sur [aprs.fi](https://aprs.fi) sous cet indicatif.

!!! note "Services BrandMeister"
    262993 et la passerelle APRS sont des services BrandMeister. Sur d'autres réseaux, les appels de
    données passent par le hotspot de la même façon, mais n'obtiennent une réponse que là où ce réseau
    propose le service.

## Durée maximale d'émission { #tot }

Une émission de votre radio plus longue que la limite (**180 secondes** par défaut) n'est plus envoyée
au réseau jusqu'à ce que vous relâchiez le PTT. C'est le `Timeout` de MMDVMHost : une radio dont le
PTT est bloqué, ou restée allumée touche enfoncée, ne monopolise pas un talkgroup ni un réflecteur
pour tout le monde. Cela vaut pour tous les modes (DMR, YSF, D-Star, P25, NXDN, M17 et C4FM > DMR).
Quand cela arrive, l'écran affiche *Limite d'émission* et le journal le signale ; l'émission suivante
repart de zéro.

Réglage sur la page web (**Settings → Modem Settings**, carte *RF Settings*, champ *TX time limit*)
ou dans la console avec `set tot 300`. `set tot 0` la désactive. `status` l'affiche (`tot_s`) ainsi
que le nombre d'émissions coupées depuis le démarrage (`tot_hits`).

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

Pour voir quels talkgroups sont actifs en ce moment avant d'en lier un, tournez la molette jusqu'à la
page **BM DIRECT** ([Écrans](screens.md#bm-live)) ou cliquez sur **Suivre** dans la carte du tableau
de bord *Talkgroups actifs (BrandMeister)* : appuyez sur une ligne (ou **Lier**) pour le lier.

## Réflecteurs XLX

Sur un réflecteur XLX, un appel privé vers **4001–4026** sélectionne le module A–Z et le 4000 déconnecte ;
parlez ensuite sur le TG 9, time slot 2. `tg 4001` lie le module A depuis le hotspot.
