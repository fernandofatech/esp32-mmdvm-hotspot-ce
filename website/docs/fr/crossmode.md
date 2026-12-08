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
* **Page web :** *Modes, C4FM vers DMR*, puis *Faire de C4FM vers DMR le mode actif*. Le sélecteur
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

## Crédits

L'idée et le déroulement des appels suivent **YSF2DMR** de Jonathan Naylor G4KLX et Andy Uribe CA6JAU
(MMDVM_CM). Le code de ce firmware est nouveau ; MMDVM_CM a servi à vérifier la disposition des bits et à
produire les vecteurs de test.
