# Écrans

Le hotspot de poche a un interrupteur d'alimentation et une **molette** : **tournez-la** pour passer d'une des six
pages à l'autre, **appuyez** pour ouvrir le menu, **maintenez** pour revenir en arrière. Les points en bas indiquent laquelle des six pages est à l'écran. Toutes les images ci-dessous proviennent d'un vrai appareil avec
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

## BrandMeister en direct { #bm-live }

!!! tip "À la demande des utilisateurs"
    La sixième page, **BM DIRECT**, montre quels talkgroups BrandMeister sont actifs en ce moment,
    comme [Hoseline](https://hose.brandmeister.network) : numéro et nom du talkgroup, qui parle (avec le
    drapeau du pays de l'indicatif) et **en cours** tant que l'appel est à l'antenne, ou depuis combien
    de temps le dernier appel est terminé. Les appels en cours d'abord, puis les plus récents ; six
    lignes tiennent à l'écran.

- **Filtre** : *Mon pays* (par défaut) affiche les talkgroups du pays de votre ID DMR, d'après ses
  trois premiers chiffres (724 Brésil : 724, 7240, 72411, ...). *Tout BrandMeister* affiche tout, y
  compris les talkgroups mondiaux comme le 91. Si votre ID DMR n'a pas d'indicatif de pays, la page
  affiche tout.
- **Appuyez** sur la molette pour choisir : la liste s'arrête, **tournez** pour vous déplacer et
  **appuyez** sur une ligne pour lier ce talkgroup (comme depuis le menu Talkgroups). Appuyez sur la
  ligne *Filtre* pour passer de *Mon pays* à *Tout BrandMeister* (enregistré). **Maintenez** pour
  sortir sans lier.
- La page reste à l'écran jusqu'à 10 minutes sans toucher la molette. Un appel sur votre hotspot
  prend toujours l'écran, et la page revient ensuite.
- Le hotspot se connecte au flux Last Heard de BrandMeister **uniquement tant que cette page est à
  l'écran** (ou que la carte du tableau de bord est sur *Suivre*, ou que la commande console `hose`
  tourne) et se déconnecte quelques secondes après que vous l'avez quittée : il ne gêne jamais votre
  audio DMR. Il ne se connecte pas pendant que l'écran est en veille.
- Sur les autres réseaux (TGIF, FreeDMR, ...) la page indique seulement *BrandMeister seul*. Si le
  flux ne répond pas, elle affiche *Flux absent* et réessaie.
- Le tableau de bord web a la même liste dans la carte **Talkgroups actifs (BrandMeister)** :
  cliquez sur **Suivre** (connexion seulement tant que *Suivre* est actif et l'onglet visible),
  choisissez le filtre et **liez** un talkgroup.

## Menu de la molette

| Menu | Pendant ou après un appel |
|---|---|
| ![Menu](../assets/screens/tft-menu.png) | ![Menu with Link TG](../assets/screens/tft-menu-heard.png) |

| Élément | Ce qu'il fait |
|---|---|
| Mode : *DMR* | Le mode voix actif : DMR, YSF, D-Star, P25, NXDN ou Arrêt. Appuyez sur l'un d'eux pour changer tout de suite, sans redémarrage (voir [Réseaux](networks.md#ysf-system-fusion)). Seuls les modes pris en charge par ce firmware sont listés |
| Réflecteurs YSF | Seulement quand YSF est le mode actif (il vient alors en premier) : favoris, par pays, tous par nom, saisir un numéro, ajouter ou retirer des favoris celui qui est lié, délier. En mode YSF, les entrées des talkgroups sont masquées |
| Réflecteurs D-Star | Seulement quand D-Star est le mode actif (il vient alors en premier) : favoris, XLX / DCS, XRF, saisir un numéro XLX, puis tourner jusqu'à la lettre du module et appuyer ; ajouter ou retirer des favoris celui qui est lié, délier. En mode D-Star, les entrées des talkgroups sont masquées |
| Talkgroups P25 / Talkgroups NXDN | Seulement quand P25 ou NXDN est le mode actif (il vient alors en premier) : favoris, tous les talkgroups, saisir un numéro, ajouter ou retirer des favoris celui qui est lié, délier. Le numéro du réflecteur est le talkgroup (voir [Réseaux](networks.md#p25)) |
| Link TG *n* (*callsign*) | Apparaît pendant qu'une station parle (ou vient de parler) sur un talkgroup auquel vous n'êtes pas lié : un appui le lie. Pendant un appel, le menu s'ouvre sur cet élément |
| Talkgroups | Favoris, tous les talkgroups BrandMeister par région, taper un numéro ou un appel privé (voir [Talkgroups](talkgroups.md)) |
| Annuler l'appel privé *indicatif* | N'apparaît que lorsque le mode appel privé est actif : l'arrête |
| Disconnect TG (4000) | Libère les talkgroups dynamiques (affiche celui qui est lié, par ex. *Disconnect TG 724*) |
| Wi-Fi networks | Vos réseaux enregistrés avec leur signal ; appuyez sur l'un d'eux pour basculer dessus, ou cherchez un nouveau réseau et tapez son mot de passe avec le bouton |
| Web page (QR code) | Affiche un QR code : visez-le avec l'appareil photo du téléphone pour ouvrir le tableau de bord |
| Today | Appels, temps d'antenne et talkgroups les plus actifs depuis minuit |
| Radio setup | Ce qu'il faut programmer dans votre radio : fréquence, color code, time slot, ID |
| Profiles | Vos profils réseau et radio enregistrés, l'actif avec un point vert : appuyez sur un profil pour le charger et vous reconnecter sans redémarrage ; la dernière ligne enregistre les réglages actuels comme nouveau profil. Sans profil, l'écran explique comment en créer un (voir [Réseaux](networks.md#profils)) |
| Calibrate | Ajuste la fréquence du modem d'après le BER des émissions de votre radio (voir [Calibrate](#calibrate)) |
| Brightness | fort, moyen, faible (enregistré) |
| Screen off | Éteint le rétroéclairage ; tournez ou appuyez sur la molette pour le rallumer |
| Screen timeout | jamais, 1, 5, 15 ou 30 minutes sans utilisation (enregistré) |
| Battery saver | Sur batterie, la luminosité *fort* devient *moyen* (enregistré, activé par défaut) |
| Statistics | Active ou coupe le ping anonyme d'usage (par défaut : actif). Le couper efface l'enregistrement de ce hotspot sur le serveur. Voir [Télémétrie et vie privée](privacy.md) |
| Show on map | Seulement avec Statistics actif : votre indicatif sur la [carte de la communauté](map.md), position arrondie à environ 10 km (par défaut : coupé) |
| Rotate screen | Retourne l'image de 180° (enregistré) |
| Language | La langue de l'écran : English, Español, Português, Italiano, Français, 日本語, Nederlands, 中文. Chaque appui passe à la suivante (enregistré) |
| Send CW ID | Votre indicatif en morse sur la fréquence du hotspot |
| Firmware update | Cherche une nouvelle version et l'installe (voir [Mise à jour](update.md)). Affiche *Firmware update: vX ready* quand une version attend |
| Credits | La version, qui a fait le firmware, et l'hommage à Gustavo, PU4BLA (voir [Crédits](#credits)) |
| Restart hotspot | Appuyez deux fois pour confirmer |
| Back | Ferme le menu (ou maintenez la molette) |

Le menu défile ; la barre à droite indique où vous en êtes. Il s'ouvre sur le dernier élément utilisé et
se ferme tout seul après 15 secondes sans utilisation (les pages ci-dessous après 60 secondes).

## Langue de l'écran

!!! tip "À la demande des utilisateurs"
    L'écran parle anglais, espagnol, portugais, italien, français, japonais, néerlandais et chinois simplifié. Ouvrez le menu, allez
    sur **Language** et appuyez sur le bouton jusqu'à ce que le menu s'affiche dans la langue voulue ;
    le changement est immédiat et conservé après un redémarrage. L'élément se termine toujours par
    *(Language)* en anglais, pour le retrouver même sur un écran que vous ne savez pas lire. Depuis la
    console série : `set lang fr` (`en`, `es`, `pt`, `it`, `fr`, `ja`, `nl`, `zh`).

| English | Español | Português |
|---|---|---|
| ![en](../assets/screens/tft-lang-en.png) | ![es](../assets/screens/tft-lang-es.png) | ![pt](../assets/screens/tft-lang-pt.png) |

| Italiano | Français | 日本語 |
|---|---|---|
| ![it](../assets/screens/tft-lang-it.png) | ![fr](../assets/screens/tft-lang-fr.png) | ![ja](../assets/screens/tft-lang-ja.png) |

| Nederlands | 简体中文 |
|---|---|
| ![nl](../assets/screens/tft-lang-nl.png) | ![zh](../assets/screens/tft-lang-zh.png) |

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

## Calibrate { #calibrate }

!!! tip "À la demande des utilisateurs"
    Comme la calibration de Pi-Star (MMDVMCal), mais à la molette, sans ordinateur.

!!! warning "Pas encore testé en l'air"
    L'écran Calibrate fonctionne, mais l'étalonnage par le BER d'une vraie radio n'a pas encore été
    testé en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans [Aide](help.md).

Un modem MMDVM_HS bon marché est souvent décalé de quelques centaines de Hz. Le hotspot décode encore
votre radio, mais avec des erreurs : audio haché ou robotique sur le réseau, `RS FAILED` dans le
journal. **Appuyez sur la molette** et choisissez *Calibrer* :

- le grand nombre à gauche est le **décalage RX** en Hz ; à droite, le **BER** (taux d'erreur
  binaire) de l'émission de votre radio, en direct pendant que vous parlez et conservé ensuite :
  vert sous 1 %, jaune sous 3 %, rouge au-delà ;
- **émettez avec votre radio** et parlez quelques secondes. N'importe quel talkgroup convient :
  tant que cet écran est ouvert, rien n'est envoyé au réseau ;
- **tournez** la molette pour déplacer le décalage de 25 Hz (un tour rapide le déplace de 100 Hz).
  Le modem reçoit la nouvelle valeur dès que vous relâchez le PTT, sans redémarrage (*appliqué
  après l'appel...* s'affiche entre-temps) ;
- émettez de nouveau et comparez. Chaque émission ajoute une ligne à l'historique en bas (décalage
  et BER, la plus récente d'abord) ;
- **appuyer** enregistre le décalage au BER le plus bas ; **appui long** quitte et remet les
  anciennes valeurs.

Le décalage TX bouge d'autant (*(suit RX)* à l'écran), car RX et TX partagent le même quartz sur ces
modems. Pour ne calibrer que le RX : `set caltx 0` sur la console. Les décalages sont aussi sur la
page web (*Modem Settings*, *RF Settings*, avec le BER du dernier appel) et sur la console :
`calib`, `set rxoffset -150`.

Un bon résultat, c'est un BER sous 1 %. S'il ne descend jamais sous 3 %, vérifiez la distance, le
color code et l'antenne avant d'aller au-delà d'environ 2 kHz d'un côté ou de l'autre.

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

L'interface web parle anglais, espagnol, portugais, italien, français, japonais, néerlandais et chinois simplifié. Elle suit la langue
du navigateur ; le sélecteur en haut à droite (EN, ES, PT, IT, FR, JA, NL, ZH) la change, et le choix est
conservé dans ce navigateur.

### En direct { #live }

!!! tip "Demandé par les utilisateurs"
    Une page plein écran qui montre qui parle sur une carte du monde. Pour une tablette ou un
    téléphone à côté de la radio, une TV au mur ou un direct (OBS).

![En direct pendant un appel](../assets/screens/web/live-call.png)

Ouvrez `http://<hotspot>/live`, *En direct* dans le menu, ou *⛶ Live* sur la carte *On Air* du
tableau de bord. Pendant un appel :

- une ligne part du pays de celui qui parle et rejoint votre station par le plus court chemin sur le
  globe, et la carte zoome pour montrer les deux extrémités ;
- la carte affiche l'indicatif avec le drapeau, le nom, la ville, l'état et le pays, le talkgroup et
  son nom, le slot, la durée, la distance approximative jusqu'à vous (du centre du pays du correspondant à
  votre carré locator, écrite aussi sur l'arc) et le talker alias quand la radio l'envoie ;
- un appel de votre propre radio (*RF*) est en vert, et la carte zoome sur votre région.

Quand personne ne parle, la carte montre le monde centré sur votre station, un point par pays des
dernières stations entendues et la liste à droite, avec le temps d'émission de chacune (⏱). En haut : votre indicatif, le carré locator, le
mode, le réseau et le nombre d'appels et de minutes d'audio du jour.

![En direct au repos](../assets/screens/web/live-idle.png)

**Vie privée :** la page ne montre jamais votre position exacte, seulement le carré locator de 4
caractères (environ 100 × 200 km). Les correspondants apparaissent au centre de leur pays. Pour cacher
même le carré, ajoutez `?hideme`.

**Légère :** la carte, le script et le style restent dans le cache du navigateur (environ 15 Ko
compressés, téléchargés une fois). Ensuite la page ne demande qu'un JSON de moins de 1 Ko : toutes les
1,5 s pendant un appel, toutes les 3 s au repos, et rien quand l'onglet est caché. Le hotspot construit
ce JSON au plus toutes les 0,7 s, donc plusieurs écrans ouverts coûtent autant qu'un seul. Les
animations n'utilisent que ce que le navigateur accélère et s'arrêtent si le système a *réduire les
animations* activé.

| Adresse | Usage |
|---|---|
| `/live` | Carte, fiche et liste (TV, tablette) |
| `/live?view=map` | Sans la liste |
| `/live?view=card` | Seulement la fiche de celui qui parle, sur toute la fenêtre (source navigateur dans OBS) |
| `/live?view=card&bg=clear` | La même avec un fond transparent, par-dessus la caméra |
| `/live?hideme` | Sans votre position sur la carte |

Le bouton ♫ joue deux bips courts au début d'un appel (désactivé par défaut ; le choix est gardé dans
le navigateur). ⛶ passe en plein écran, et l'écran reste allumé tant que la page est ouverte, quand le
navigateur le permet. En portrait, la carte occupe une bande en haut et la liste est en dessous. Même
identifiant que les autres pages.

<img src="../../assets/screens/web/live-phone.png" alt="En direct sur un téléphone" width="260">

!!! tip "Dans un direct avec OBS"
    Ajoutez une *Source navigateur* avec `http://<hotspot>/live?view=card&bg=clear`, largeur 1280 et
    hauteur 320, et placez-la dans un coin de la scène. Le texte suit la taille de la source. Avec la
    connexion de l'interface activée, connectez-vous une fois par le bouton *Interagir* de la source.

![Fiche pour OBS](../assets/screens/web/live-obs.png)

## Vos propres captures d'écran

```bash
python3 tools/screenshot.py screen.png
python3 tools/console.py "set privacy 1" "demo 0"     # sample identity and call, until reboot
```
