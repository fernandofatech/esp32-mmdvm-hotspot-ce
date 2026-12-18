# Radio C4FM sur les talkgroups DMR

!!! tip "À la demande des utilisateurs"
    Le mode croisé **C4FM > DMR** permet à une radio Yaesu C4FM (System Fusion) de parler sur un
    talkgroup DMR, comme le programme YSF2DMR sur un Pi-Star. Le hotspot utilise le réseau DMR que vous
    avez déjà configuré : BrandMeister, TGIF, FreeDMR ou n'importe quel autre master de
    [Réseaux](networks.md). Il n'y a pas de deuxième connexion.

!!! warning "Testé en l'air dans un seul sens"
    La conversion a été testée sur ordinateur face au programme de référence, bit à bit, dans les deux
    sens. En l'air, le sens **DMR vers C4FM** fonctionne : des appels du TG 91 sur BrandMeister sont
    sortis du hotspot en C4FM sans erreur de codec. Le sens **C4FM vers DMR** (une vraie radio Yaesu qui
    parle) n'a pas encore été testé en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans
    [Aide](help.md).

## Comment ça marche

Le DMR et le C4FM en **DN** (numérique bande étroite, mode V/D 2) utilisent le même codec voix (AMBE+2).
Le hotspot ne fait que déplacer les bits de voix d'un format radio à l'autre : l'audio n'est pas décodé
puis réencodé, et il n'y a aucune perte de qualité.

Le **VW** (voix large bande, aussi appelé FR) utilise un autre codec. Il ne peut pas être converti en DMR
sans puce vocodeur, et le hotspot n'en a pas. Quand la radio émet en VW, rien ne part vers le réseau et
l'écran, le journal et la page web indiquent : *Mettez la radio en DN*.

* Vos appels vont vers **un talkgroup** sur le **time slot 2** en appel de groupe, avec le **DMR ID du
  hotspot** (celui de *DMR Mode*).
* Les appels sur ce talkgroup reviennent vers la radio. La radio affiche l'indicatif de la station DMR
  (trouvé dans RadioID), ou son DMR ID tant que le nom n'est pas encore connu.
* Un seul talkgroup à la fois. Les appels sur les autres talkgroups et les appels privés ne sont pas
  transmis à la radio.

## Pas à pas

### 1. Configurez d'abord le DMR

Le mode croisé utilise les réglages DMR : DMR ID, réseau, mot de passe et fréquence du hotspot.
Vérifiez que le hotspot se connecte au réseau DMR dans *DMR Mode* avant de continuer (l'écran affiche
*CONNECTÉ*).

!!! note
    Le mode *relais ESP-NOW* (un deuxième hotspot sans sa propre connexion) n'est pas pris en charge : le
    mode croisé a besoin de sa propre connexion au réseau DMR.

### 2. Mettez la radio en DN

Sur la radio Yaesu :

* réglez un canal sur la **fréquence du hotspot** (la même fréquence en RX et en TX, simplex) ;
* appuyez sur la touche **D/X** ou **MODE** jusqu'à ce que l'afficheur indique **DN** (pas VW, pas FM) ;
* mettez le **DG-ID à 00** (ou désactivez le DG-ID).

Le GPS de la radio ne pose pas de problème. Wires-X n'est pas utilisé.

### 3. Choisissez le mode

* **Écran :** appuyez sur la molette, choisissez *Mode*, puis *C4FM > DMR*.
* **Page web :** *Modes croisés, C4FM vers DMR*, puis *Faire de C4FM vers DMR le mode actif*. Le sélecteur
  *Mode actif* du tableau de bord fonctionne aussi.
* **Console :** `mode ysf2dmr` (ou `xmode on`).

Le choix est conservé après un redémarrage. Revenir au DMR (`mode dmr`) garde la connexion DMR ; tout
autre mode se déconnecte du réseau DMR, comme avant.

### 4. Choisissez le talkgroup

* **Écran :** appuyez sur la molette, choisissez *Talkgroup C4FM > DMR*, puis l'un de vos talkgroups DMR
  favoris ou *Saisir un numéro*.
* **Page web :** *C4FM vers DMR, talkgroup DMR* : tapez le numéro et appuyez sur *Utiliser ce talkgroup*,
  ou sur *Utiliser* à côté de l'un de vos favoris.
* **Console :** `xmode tg 91`.

Le talkgroup est enregistré. Quand le mode est actif, le hotspot lie aussitôt le talkgroup sur le réseau
(un court appel, comme l'entrée de menu *Lier le TG*), pour que vous l'entendiez avant de parler. Il est
lié de nouveau après chaque nouvelle connexion au réseau.

### 5. Parlez

Appuyez sur le PTT en DN. L'écran affiche votre indicatif, *TG 91* et RX. Relâchez le PTT : l'appel se
termine en même temps côté DMR. Les appels du talkgroup sont envoyés à la radio (TX à l'écran).

## Réglages

Le niveau TX, le temps de maintien et la faible déviation sont ceux de *Mode YSF, Réglages YSF* : le
modem fonctionne en C4FM dans ce mode. Le code couleur, le DMR ID et le réseau sont ceux de *DMR Mode*.

## Dépannage

| Ce que vous voyez | Pourquoi, et que faire |
|---|---|
| *La radio n'est pas en DN* | La radio émet en VW (FR) ou en mode V/D 1. Passez-la en DN. |
| Rien ne part vers le réseau, avec la note *aucun talkgroup choisi* | Choisissez un talkgroup (étape 4). |
| Note *réseau DMR non connecté* | La connexion DMR est coupée : voir [Problèmes de connexion](networks.md#login-problems). |
| Vous n'entendez rien du talkgroup | Vérifiez qu'il y a du trafic sur le talkgroup. Sur BrandMeister, un talkgroup dynamique est retiré après 15 minutes sans appel du hotspot : choisissez-le de nouveau, ou rendez-le statique dans SelfCare. |
| Les autres stations entendent le début de l'appel coupé | La première demi-seconde peut se perdre pendant que le réseau lie le talkgroup. Attendez un instant après l'avoir choisi. |

La page web *C4FM vers DMR* et la commande console `xmode` affichent les compteurs : appels dans chaque
sens, trames qui n'étaient pas en DN, appels sur d'autres talkgroups, pertes dans la file d'attente.

## Trois modes croisés de plus : DMR vers YSF, NXDN vers DMR et DMR vers NXDN

!!! tip "Par PD2EMC"
    Ces trois modes croisés ont été écrits par Einstein **PD2EMC** pour le firmware original, sur le code
    C4FM vers DMR de cette édition, et repris dans la Community Edition avec nos remerciements. Ils ne sont
    pas dans la BrandMeister Edition. Ils ont été vérifiés bit à bit sur un ordinateur avec 65 passages
    enregistrés ; dans cette édition ils n'ont pas encore été essayés sur l'air. Si vous en essayez un,
    dites-le-nous dans [Aide](help.md).

Les trois fonctionnent comme C4FM vers DMR : les bits de voix passent d'un format à l'autre (DMR, YSF DN et
NXDN utilisent tous AMBE+2), sans vocodeur et sans perte de qualité. Choisissez-les dans le menu web *Modes
croisés*, à l'écran avec *Mode*, ou dans la console (`mode dmr2ysf`, `mode nxdn2dmr`, `mode dmr2nxdn`). Leur
mémoire vient de la PSRAM au premier démarrage du mode ; éteints, ils ne prennent pas de mémoire interne.

| Mode croisé | Votre radio | Réseau | Ce que vous réglez |
|---|---|---|---|
| **DMR vers YSF** | DMR, slot 2 | Le réflecteur YSF de *Mode YSF* | Le réflecteur (la même liste que la page YSF) |
| **NXDN vers DMR** | NXDN | Votre connexion au réseau DMR (comme C4FM vers DMR) | Le talkgroup DMR (liste des talkgroups BrandMeister avec *Utiliser*) |
| **DMR vers NXDN** | DMR, slot 2 | Le réflecteur NXDN de *Mode NXDN* | Le réflecteur et votre ID NXDN |

**DMR vers YSF.** Appelez n'importe quel talkgroup sur le slot 2 : l'appel part vers le réflecteur YSF avec
votre indicatif. Les appels du réflecteur reviennent sur votre radio en appel de groupe sur le dernier
talkgroup appelé (TG 9 jusque-là). Le hotspot ne se connecte pas au réseau DMR pendant ce mode. Les stations
du réflecteur en VW (FR) ne peuvent pas être relayées : la page les compte comme *Trames du réflecteur hors
DN*.

**NXDN vers DMR.** La radio NXDN parle sur le talkgroup DMR choisi sur la page, avec votre ID DMR, sur le
slot 2. Le talkgroup qu'appelle votre radio NXDN est celui sur lequel elle entend les appels DMR. Les
stations DMR arrivent sur la radio avec leur ID DMR comme ID NXDN quand il tient (1 à 65519), sinon 65519. Il
faut une connexion directe au réseau DMR : cela ne marche pas sur un hotspot qui reçoit le DMR par
l'UniversalMesh.

**DMR vers NXDN.** Choisissez le réflecteur NXDN sur la page et appelez n'importe quel talkgroup sur le
slot 2 : l'appel part vers le réflecteur avec votre ID NXDN (par défaut votre ID DMR quand il tient, sinon
65519 ; modifiable sur la page). Le réflecteur revient sur le dernier talkgroup appelé (TG 9 jusque-là). Pas
de connexion DMR pendant ce mode.

Le lecteur web les joue tous, dans les deux sens.

## Crédits

L'idée et le déroulement des appels suivent **YSF2DMR** de Jonathan Naylor G4KLX et Andy Uribe CA6JAU
(MMDVM_CM). Le code de ce firmware est nouveau ; MMDVM_CM a servi à vérifier la disposition des bits et à
produire les vecteurs de test.

DMR vers YSF, NXDN vers DMR et DMR vers NXDN sont d'Einstein **PD2EMC** (upstream edbaef6, bae398a et cf0e119).
