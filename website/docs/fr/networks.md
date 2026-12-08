# Réseaux

Tous les réseaux ci-dessous parlent le même protocole **Homebrew (MMDVM)**, le hotspot se connecte donc à chacun
de la même façon : seuls l'hôte, le port, le mot de passe et les options changent. Sur la page web
(*DMR Mode → DMR Network*), choisissez un master dans la liste et le port ainsi que le mot de passe public sont
renseignés pour vous.

| Réseau | Port | Mot de passe | Options (RPTO) | Remarques |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personnel : *SelfCare → Hotspot Security* | Non utilisées : définissez les talkgroups statiques dans SelfCare | Choisissez le master de votre pays (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personnel : *tgif.network → User Security* | Non utilisées | Hôte `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italie : `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Les options sont prises en charge en totalité. |
| **ADN Systems** | 62031 | `passw0rd` | Même syntaxe que FreeDMR | Hôtes `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Les masters sont indiqués par des adresses IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hôtes `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Réflecteurs XLX** | **62030** | N'importe lequel (`passw0rd`) | Non utilisées | Choisissez *XLX reflector* dans la liste, puis le réflecteur et le module : voir [Réflecteurs XLX](#xlx). |

Les talkgroups statiques de BrandMeister et TGIF peuvent aussi être gérés depuis le hotspot, avec une
clé API : voir le [gestionnaire BrandMeister](talkgroups.md#bm-manager).

Sources : la [liste d'hôtes DMR de Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), les sites web des
réseaux et le code source de [DMRGateway](https://github.com/g4klx/DMRGateway). Les hôtes changent : si un
master cesse de répondre, consultez la page du réseau lui-même.

## Réflecteurs XLX { #xlx }

!!! tip "À la demande des utilisateurs"
    Un réflecteur XLX peut être le réseau DMR du hotspot : choisissez le réflecteur dans la liste XLX et
    un module (A à Z), sans adresse à chercher. Votre master BrandMeister (ou autre), le mot de passe et
    les options restent enregistrés et reviennent quand vous choisissez de nouveau un master.

!!! warning "Partiellement testé en l'air"
    Construit à partir du code source des réflecteurs XLX (xlxd) et de la façon dont DMRGateway
    (Pi-Star, WPSD) leur parle. La connexion, la liaison du module et le retour vers BrandMeister ont été
    testés sur un vrai réflecteur (XLX062, module D). L'audio dans les deux sens n'a pas encore été
    vérifié : vos retours sont les bienvenus.

Comment ça marche :

* Le hotspot se connecte au réflecteur en UDP **62030** avec votre **DMR ID** (les réflecteurs XLX
  n'acceptent que les ID qu'ils connaissent, le suffixe ESSID n'est donc pas envoyé). Le mot de passe
  n'est pas vérifié, `passw0rd` est envoyé.
* Après chaque connexion (aussi après une reconnexion), il lie le module par un court **appel privé**
  sur TS2 : 4001 pour le module A, 4002 pour B, jusqu'à 4026 pour Z. Pour changer de module, il envoie
  d'abord 4000, puis le nouveau.
* L'audio du réflecteur arrive à votre radio comme un **appel de groupe vers le TG 6 sur TS2** (le
  réflecteur envoie le TG 9 ; le hotspot le donne à la radio comme TG 6, comme Pi-Star). Tout ce que
  vous émettez en appel de groupe sur TS2 va au module lié.
* L'écran affiche le réflecteur et le module (`XLX950 D`) à la place du talkgroup.

Pas à pas :

1. Programmez un canal sur votre radio : fréquence du hotspot, code couleur du hotspot, **TS2**,
   contact **TG 6** (appel de groupe), et le TG 6 dans la liste de groupes en réception. En option :
   des contacts d'appel privé 4001 à 4026 pour changer de module depuis la radio, et 4000 pour délier.
2. Web : **DMR Mode → DMR Network → Server**, choisissez **XLX reflector (choose below)** en bas de la
   liste.
3. Tapez le numéro du réflecteur dans *XLX reflector* (par exemple `950`) ou choisissez-le dans les
   suggestions : le nom ou le pays et le module de démarrage du réflecteur s'affichent en dessous.
   Choisissez le **module**.
4. **Link now (no restart)** connecte tout de suite. **Save** le garde pour le prochain démarrage (et
   redémarre).
5. Émettez sur le TG 6. Le journal affiche `Connected to XLX950` et `linking module D`.

Sur l'écran du hotspot : appuyez sur la molette → **Talkgroups**. Avec XLX comme réseau, ce menu
propose *Réflecteurs XLX* (la liste), *Taper un numéro XLX*, *Module* (tournez pour choisir de A à Z,
appuyez pour lier) et *Délier*.

Console : `xlx` (état), `xlx list [texte]`, `xlx link 950 D`, `xlx module E`, `xlx off` (retour au
master).

Depuis la radio : un appel privé vers 4001 à 4026 lie ce module quand aucun n'est lié (envoyez d'abord
4000 pour changer), un appel privé vers 4000 délie.

La liste des réflecteurs (environ 900) est téléchargée au besoin depuis
[pistar.uk XLXHosts.txt](https://www.pistar.uk/downloads/XLXHosts.txt) (numéro, adresse, module de
démarrage), avec le [registre XLX](http://xlxapi.rlx.lu/api.php?do=GetXLXDMRMaster) en secours, et les
noms et pays viennent de la liste des réflecteurs du registre. Elle est gardée 7 jours. L'adresse du
réflecteur choisi est aussi enregistrée : le hotspot se connecte au démarrage sans la liste.

Les profils gardent aussi le choix XLX : un profil enregistré sur XLX recharge le même réflecteur et le
même module.

| Problème | Cause habituelle |
|---|---|
| *Waiting for the XLX list* (en attente de la liste XLX) | Pas encore d'internet, ou les serveurs de la liste n'ont pas répondu : le hotspot continue d'essayer |
| Pas de réponse à la connexion | Le réflecteur est arrêté ou n'a pas le DMR, ou votre DMR ID n'est pas encore dans sa base (les nouveaux ID mettent un jour) |
| Connecté, mais rien n'est entendu | Le module est calme, ou la radio n'est pas sur TG 6 / TS2 (vérifiez la liste de groupes en réception) |

## Master de secours

*Fallback server* accepte un second master **du même réseau**. Lorsque les tentatives de connexion échouent sur
le premier, le hotspot passe au second et l'indique dans le journal. Laissez-le vide pour rester sur un seul.

## Options (RPTO) { #options-rpto }

Le champ *Options* est envoyé après la connexion, exactement comme saisi (255 caractères au maximum). C'est ainsi que
FreeDMR, ADN, DMR+ et SystemX définissent les talkgroups statiques, le réflecteur par défaut, la langue des
annonces vocales, etc. BrandMeister et TGIF l'ignorent.

Exemple pour FreeDMR, TG 91 statique sur le slot 2, un seul talkgroup à la fois, minuterie de 10 minutes :

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problèmes de connexion { #login-problems }

Lorsque le master refuse le hotspot, il répond *NAK* ; la console (`diag`) et le journal indiquent à quelle
étape, et ce que cela signifie habituellement :

| Refusé à l'étape | Cause habituelle |
|---|---|
| Login | L'ID DMR (ou ID + ESSID) n'est pas connu ou pas autorisé sur ce réseau |
| Password | Mauvais mot de passe du hotspot. BrandMeister et TGIF utilisent le mot de passe personnel de leur page self-care, pas le mot de passe de votre compte |
| Configuration | Cet ID est déjà connecté depuis un autre hotspot : donnez à chaque hotspot son propre ESSID |
| Running | Le master a coupé la session : souvent le même ID connecté ailleurs |
| No answer | L'hôte est erroné, hors service ou bloqué par votre accès internet : ce n'est pas un problème de mot de passe |

## Profils

!!! tip "Demandé par les utilisateurs"
    Un hotspot de poche change de lieu : la maison, le radio-club, un voyage. Les **profils** gardent les
    réglages réseau et radio de chaque lieu et les changent tous d'un coup, comme le gestionnaire de profils de WPSD.

Un profil contient exactement les réglages réseau et radio : la source DMR (réseau ou relais ESP-NOW),
master et master de secours, port, mot de passe, options (RPTO), le suffixe de l'ID du hotspot (ESSID),
fréquences RX et TX, color code, puissance RF, les talkgroups favoris, *un talkgroup à la fois* et le
talkgroup lié depuis le hotspot au moment de l'enregistrement. Les réseaux Wi-Fi, l'accès web, l'écran,
la langue et les services (Telegram, MQTT, DAPNET...) ne font **pas** partie d'un profil : ils restent tels quels.

Jusqu'à **5 profils**, chacun avec un nom de 16 caractères au plus.

- **Page web** : *DMR Mode*, carte **Profils**. Choisissez un numéro, tapez un nom et enregistrez les
  réglages actuels ; chaque profil enregistré montre son réseau, son serveur, sa fréquence, son color code
  et son talkgroup, avec *Charger*, *Renommer* et *Supprimer*. Le mot de passe n'est jamais affiché : la
  page sait seulement qu'il y en a un.
- **Sur le hotspot** : appuyez sur le bouton, **Profiles**. Le profil actif a un point vert ; appuyez sur
  un profil pour le charger. La dernière ligne, *Enregistrer l'actuel comme profil*, enregistre les
  réglages en cours comme *Profile N*.
- **Console** : `profile list`, `profile save 2 Club`, `profile load 2`, `profile rename 2 Club`,
  `profile del 2` (voir [Console](console.md)).

Charger un profil applique ses réglages, les enregistre comme réglages actuels et se reconnecte à son
réseau **sans redémarrage** : le hotspot ferme la session avec l'ancien master, se connecte au nouveau,
envoie la nouvelle fréquence et le color code au modem et, après la connexion, lie le talkgroup du profil.
Seul un profil qui passe d'un réseau au relais ESP-NOW (ou l'inverse) redémarre le hotspot.

Les profils sont dans la flash interne (`/profiles/<n>.json`, sans mot de passe) et leurs mots de passe
dans la mémoire des réglages (NVS), comme les réglages principaux. Ils ne font **pas** partie de *Export
configuration* ni des instantanés de configuration : après *Reset all settings* les fichiers restent mais
pas leurs mots de passe, et charger un profil garde le mot de passe en cours (réenregistrez-le avec le bon).
## Rapport de position APRS

!!! tip "Demandé par les utilisateurs"
    Comme avec Pi-Star, le hotspot peut apparaître sur la carte APRS (aprs.fi et d'autres).

Dans l'interface web : **Messagerie → Position APRS**. Désactivé par défaut.

| Réglage | Par défaut | Remarques |
|---|---|---|
| Activer | Non | |
| SSID | 10 | Envoyé comme `INDICATIF-10` ; 0 signifie pas de SSID |
| Intervalle | 30 min | 10 min minimum |
| Symbole | `/r` | Table et code, deux caractères |
| Commentaire | `ESP32 MMDVM Hotspot <fréquence> MHz CC<color code>` | Jusqu'à 60 caractères |
| Latitude, longitude | L'emplacement de Configuration du hotspot | Degrés décimaux. *Utiliser la position de ce téléphone* les remplit depuis le navigateur |

Le hotspot se connecte à `rotate.aprs2.net:14580`, s'identifie avec votre indicatif et le passcode
APRS-IS standard (calculé à partir de l'indicatif, rien à saisir), envoie un rapport de position et
se déconnecte. Le premier part une minute après le démarrage, ou tout de suite quand vous activez
l'option, puis un par intervalle. Il tourne dans sa propre tâche de fond, donc un serveur lent ne
touche jamais l'audio DMR. Chaque rapport figure dans le journal (`[APRS]`). Console : `aprs` affiche
l'état et le dernier résultat, `aprs now` en envoie un immédiatement.

!!! note "Internet uniquement"
    Cela transmet seulement la position au réseau internet APRS-IS. Le hotspot n'émet pas d'APRS en
    RF et rien n'est envoyé par le DMR.

*Utiliser la position de ce téléphone* demande un navigateur qui donne la position à la page. La
plupart ne le font que sur des pages sécurisées (https) et la page du hotspot est en http : vous
devrez peut-être saisir les coordonnées vous-même (n'importe quelle application de cartes les
affiche).
## YSF (System Fusion)

!!! tip "À la demande des utilisateurs"
    Le hotspot parle aussi **Yaesu System Fusion (C4FM)** via les réflecteurs YSF. Un seul mode est
    actif à la fois : DMR ou YSF. Le changement prend une seconde, sans redémarrage.

!!! warning "Pas encore testé en l'air"
    La partie réseau a été testée (liste des réflecteurs, liaison, appels du réflecteur vers la radio),
    mais les appels depuis une radio YSF n'ont pas encore été testés en l'air. Si vous l'essayez,
    dites-nous comment ça s'est passé dans [Aide](help.md).

**Choisir le mode.** Sur l'écran : appuyez sur la molette → *Mode* → *YSF*. Sur la page web : le
sélecteur *Mode actif* du tableau de bord, ou *Mode YSF → Passer en mode YSF*. Sur la console :
`mode ysf` (et `mode dmr` pour revenir). Le choix est conservé après un redémarrage. Le hotspot ne
balaie pas les modes tout seul : seul le mode actif fonctionne.

**Choisir le réflecteur.** La liste des réflecteurs YSF (la
[liste des hôtes YSF de Pi-Star](https://www.pistar.uk/downloads/YSF_Hosts.txt)) est téléchargée à la
première ouverture et gardée une semaine.

* Écran : appuyez sur la molette → *Réflecteurs YSF* : favoris, par pays, tous par nom, ou saisissez le
  numéro du réflecteur. *Ajouter aux favoris* garde celui qui est lié dans votre liste.
* Page web : *Mode YSF → Réflecteur* : cherchez par nom, description ou numéro, filtrez par pays,
  marquez vos favoris d'une étoile, ou saisissez un hôte et un port absents de la liste.
* Console : `ysf link 21080`, `ysf link <nom>`, `ysf link hôte:port`, `ysf unlink`, `ysf find <texte>`.

Le réflecteur enregistré est lié de nouveau à chaque démarrage (réglage *Lier le réflecteur enregistré
au démarrage*).

**La radio.** Programmez un canal C4FM sur la fréquence du hotspot, mode numérique *DN* ou *VW*, sans
DG-ID (ou 00). L'écran montre qui parle, le réflecteur et si l'appel vient de votre radio (RF) ou du
réflecteur (NET) ; le nom vient de RadioID par l'indicatif, quand la station y est inscrite.

**Réglages** (*Mode YSF → Réglages YSF*) : suffixe d'indicatif (envoyé sous la forme
*INDICATIF-SUFFIXE*, laissez vide sauf si le réflecteur le demande), temps de maintien, niveau TX (0 =
le niveau global) et faible déviation.

Non pris en charge : les commandes Wires-X depuis la radio (le réflecteur se choisit sur le hotspot).
Pour utiliser une radio C4FM sur des talkgroups DMR, voir
[Radio C4FM sur les talkgroups DMR](crossmode.md).

### Salons FCS { #fcs-rooms }

!!! tip "À la demande des utilisateurs"
    FCS est l'autre réseau de réflecteurs System Fusion, à côté de YSF. En mode YSF, le hotspot lie
    **soit** un réflecteur YSF, **soit** un salon FCS, un à la fois. En lier un délie l'autre.

Un salon s'écrit *FCSsss-rr* : serveur *sss* et salon *rr*, par exemple *FCS004-50* (numéro `00450`).
Chaque serveur répond sur `fcssss.xreflector.net`, port UDP 62500. Le protocole suit YSFGateway de
G4KLX : le hotspot envoie un *PING* avec les six premiers caractères de votre indicatif toutes les
0,8 s, envoie vos fréquences, votre locator (calculé à partir de la latitude et de la longitude du
hotspot) et votre DMR ID quand le salon répond, et *CLOSE* quand vous déliez. Le suffixe d'indicatif
des réglages YSF n'est pas utilisé en FCS.

Les noms des salons viennent de la
[liste des hôtes FCS de Pi-Star](https://www.pistar.uk/downloads/FCS_Hosts.txt) (la liste de
xreflector.net), téléchargée la première fois que vous ouvrez les salons FCS et gardée une semaine. Les
salons sans nom (*nn*) ne sont pas listés mais peuvent toujours être liés par leur numéro. Quand la
liste ne peut pas être téléchargée, la liste des serveurs intégrée au firmware est utilisée : chaque
salon peut toujours être saisi.

* Écran : appuyez sur la molette → *Réflecteurs YSF* → *Salons FCS* : salons favoris, *Saisir un salon*
  (`00450`), ou un serveur puis l'un de ses salons. *Ajouter aux favoris* sur la page YSF garde le salon
  lié dans vos salons favoris.
* Page web : *Mode YSF → Salons FCS* : saisissez un numéro de salon, ou cherchez par nom ou numéro,
  filtrez par serveur, marquez vos favoris d'une étoile.
* Console : `ysf fcs 00450` (aussi `FCS00450` ou `FCS004-50`), `ysf fcs list`, `ysf fcs list 4`,
  `ysf fcs find <texte>`, `ysf fcs fav [<salon>]` ; `ysf unlink` quitte le salon.

!!! warning "Partiellement testé en l'air"
    La liaison FCS suit le code source de YSFGateway. La liste des salons (environ 1400 salons) et la
    liaison ont été testées sur des salons réels (FCS001-00, -01 et -06 ont répondu à chaque
    interrogation). Aucune voix n'est passée pendant le test, l'audio reste donc à confirmer : si vous
    l'essayez, dites-nous comment ça s'est passé dans [Aide](help.md).

## D-Star { #d-star }

!!! tip "À la demande des utilisateurs"
    Le hotspot parle aussi **D-Star** par les réflecteurs DCS, XLX et XRF. Un seul mode est actif à la
    fois : DMR, YSF ou D-Star. Le changement prend une seconde et ne demande pas de redémarrage.

!!! warning "Pas encore testé en l'air"
    La partie réseau a été testée (liaisons DCS et XRF, appels du réflecteur), mais les appels depuis
    une radio D-Star, les commandes UR et le test d'écho n'ont pas encore été testés en l'air. Si vous
    les essayez, dites-nous comment ça s'est passé dans [Aide](help.md).

**Choisir le mode.** Sur l'écran : appuyez sur le bouton → *Mode* → *D-STAR*. Sur la page web : le
sélecteur *Mode actif* du tableau de bord, ou *Mode D-Star → Faire de D-Star le mode actif*. Sur la
console : `mode dstar`. Le choix est conservé après un redémarrage.

**Réflecteurs pris en charge.**

| Type | Protocole | Exemple |
|---|---|---|
| XLX | DCS (UDP 30051) | `XLX123 B` |
| DCS | DCS (UDP 30051) | `DCS001 C` |
| XRF | DExtra (UDP 30001) | `XRF012 A` |
| REF | DPlus | non pris en charge |

Les réflecteurs REF (DPlus) n'acceptent que les passerelles enregistrées sur le réseau D-Star : le
hotspot ne peut donc pas s'y lier. La plupart sont aussi joignables par un réflecteur XLX ou DCS :
utilisez celui-là. Les listes de réflecteurs ([DCS](https://www.pistar.uk/downloads/DCS_Hosts.txt) et
[XRF](https://www.pistar.uk/downloads/DExtra_Hosts.txt), de Pi-Star) sont téléchargées à la première
ouverture et gardées une semaine.

* Écran : appuyez sur le bouton → *Réflecteurs D-Star* : favoris, XLX / DCS, XRF, ou saisir un numéro
  XLX ; puis tournez jusqu'à la lettre du module et appuyez pour lier. *Ajouter aux favoris* garde le
  réflecteur et le module liés dans votre liste.
* Page web : *Mode D-Star → Réflecteur* : cherchez par nom ou hôte, filtrez par type, mettez une étoile
  à vos favoris ou saisissez un nom. Les boutons *Lier* utilisent le module choisi en haut.
* Console : `dstar link XLX123 B`, `dstar unlink`, `dstar find <texte>`, `dstar fav XLX123 B`.

Le réflecteur enregistré est lié à nouveau à chaque démarrage (réglage *Lier le réflecteur enregistré
au démarrage*).

**La radio.** Programmez un canal D-Star (mode DR) sur la fréquence du hotspot :

| Champ | Valeur |
|---|---|
| MY | votre indicatif |
| RPT1 | l'indicatif du hotspot avec la lettre du module en 8e position, par exemple `PA1ABC B` |
| RPT2 | l'indicatif du hotspot avec `G` en 8e position, par exemple `PA1ABC G` |
| UR | `CQCQCQ` pour parler sur le réflecteur |

La lettre du module est celle de *Réglages D-Star* (B par défaut). Le hotspot accepte n'importe quels
RPT1 et RPT2, mais avec ces valeurs la radio se comporte comme avec Pi-Star.

**Commandes depuis la radio (champ UR).** Mettez la commande dans UR, émettez une seconde et relâchez.
Le hotspot l'exécute, ne l'envoie jamais au réflecteur, et répond par une courte émission dont le
texte affiche le résultat sur la radio :

| UR | Effet |
|---|---|
| `XLX123BL` | lie XLX123 module B (réflecteur, module, `L`) ; aussi `DCS001CL`, `XRF012AL` |
| `       U` | délier (7 espaces puis `U`) |
| `       I` | indique le réflecteur lié |
| `       E` | test d'écho : ce que vous dites est rejoué quand vous relâchez |

Remettez `CQCQCQ` dans UR pour parler. Les réponses se désactivent dans *Réglages D-Star*.

**L'écran** affiche qui parle, le nom (de RadioID par indicatif, si la station en a un), le réflecteur
et le module, si l'appel vient de votre radio (RF) ou du réflecteur (NET), et le texte envoyé par la
radio (données lentes).

**Réglages** (*Mode D-Star → Réglages D-Star*) : module du hotspot, suffixe des réponses du hotspot,
réponse à la radio après les commandes UR, niveau TX (0 = le niveau global) et *Lier le réflecteur
enregistré au démarrage*.

Non pris en charge : réflecteurs REF (DPlus), routage par indicatif via ircDDB (UR = un indicatif),
GPS / DPRS et données rapides.

## P25

!!! tip "À la demande des utilisateurs"
    Le hotspot parle aussi **APCO P25 (phase 1)** via les réflecteurs P25. C'est un mode actif de plus,
    comme YSF : le changement prend une seconde, sans redémarrage.

!!! warning "Pas encore testé en l'air"
    Les appels du réseau vers la radio ont été testés, mais les appels depuis une radio P25 n'ont pas
    encore été testés en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans
    [Aide](help.md).

**Choisir le mode.** Sur l'écran : appuyez sur le bouton → *Mode* → *P25*. Sur la page web : *P25 Mode
→ Faire de P25 le mode actif*. Dans la console : `mode p25` (et `mode dmr` pour revenir).

**Choisir le talkgroup.** En P25, le numéro du réflecteur est le talkgroup (par exemple 10200). La liste
des réflecteurs (la [liste des hôtes P25 de Pi-Star](https://www.pistar.uk/downloads/P25_Hosts.txt)) est
téléchargée au démarrage du mode et gardée une semaine.

* Écran : appuyez sur le bouton → *Talkgroups P25* : favoris, tous, ou saisissez le numéro. *Ajouter aux
  favoris* garde celui qui est lié dans votre liste.
* Page web : *P25 Mode → Talkgroup* : cherchez par numéro ou hôte, marquez vos favoris d'une étoile, ou
  saisissez un numéro, un hôte et un port absents de la liste.
* Console : `p25 link 10200`, `p25 link 12345 hôte:port`, `p25 unlink`, `p25 find <texte>`, `p25 fav`.
* Radio : avec *Suivre le talkgroup de la radio* activé (par défaut), un appel vers un autre talkgroup de
  la liste lie celui-ci, comme le fait P25Gateway. Le TG 9999 délie.

Les appels de votre radio vont toujours au talkgroup lié. Le talkgroup enregistré est relié à chaque
démarrage (réglage *Lier le talkgroup enregistré au démarrage*).

**La radio.** Programmez un canal P25 conventionnel sur la fréquence du hotspot avec le NAC 293 et le
talkgroup du réflecteur. L'ID de votre radio est votre ID DMR : l'écran affiche qui parle avec le nom
venant de RadioID.

**Réglages** (*P25 Mode → Réglages P25*) : NAC (3 chiffres hexadécimaux ; F7E accepte n'importe quel
NAC), temps de maintien, niveau TX (0 = le niveau global), liaison au démarrage et suivi de la radio.
Console : `p25 nac 293`, `p25 follow off`.

Non pris en charge : la phase 2 (TDMA), le trunking et les données (TSDU, PDU).

## NXDN

!!! tip "À la demande des utilisateurs"
    Le hotspot parle aussi **NXDN** (Kenwood NXDN, Icom IDAS) via les réflecteurs NXDN. C'est un mode
    actif de plus, comme YSF : le changement prend une seconde, sans redémarrage.

!!! warning "Pas encore testé en l'air"
    Les appels du réseau vers la radio ont été testés, mais les appels depuis une radio NXDN n'ont pas
    encore été testés en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans
    [Aide](help.md).

**Choisir le mode.** Sur l'écran : appuyez sur le bouton → *Mode* → *NXDN*. Sur la page web : *NXDN Mode
→ Faire de NXDN le mode actif*. Dans la console : `mode nxdn`.

**Choisir le talkgroup.** Comme en P25, le numéro du réflecteur est le talkgroup (par exemple 65000). La
liste (la [liste des hôtes NXDN de Pi-Star](https://www.pistar.uk/downloads/NXDN_Hosts.txt)) est
téléchargée au démarrage du mode et gardée une semaine. L'écran (*Talkgroups NXDN*), la page web (*NXDN
Mode → Talkgroup*) et la console (`nxdn link 65000`, `nxdn unlink`, `nxdn find <texte>`, `nxdn fav`)
fonctionnent comme en P25, de même que *Suivre le talkgroup de la radio* (le TG 9999 délie).

**La radio.** Programmez un canal NXDN conventionnel sur la fréquence du hotspot : NXDN 4800 (6,25 kHz),
RAN 1, appel de groupe vers le talkgroup du réflecteur. Votre ID NXDN vient de RadioID : l'écran affiche
qui parle avec l'indicatif de la base NXDN de RadioID.

**Réglages** (*NXDN Mode → Réglages NXDN*) : RAN (de 0 à 63), temps de maintien, niveau TX, liaison au
démarrage et suivi de la radio. Console : `nxdn ran 1`.

Non pris en charge : NXDN 9600 (12,5 kHz), le trunking et les appels de données.
