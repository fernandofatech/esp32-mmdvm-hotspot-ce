# Modes voix

Le hotspot parle **DMR, C4FM (YSF et FCS), D-Star, M17, P25 et NXDN**, et il peut mettre une radio C4FM sur un
talkgroup DMR. Un seul mode est actif à la fois ; le changement prend une seconde, sans redémarrage. Cette
page est la version courte de chaque mode : quoi programmer sur la radio et comment choisir où parler. Les
détails sont dans [Réseaux](networks.md).

!!! info "Wiki des modes"
    Pour l'histoire de chaque mode, les radios qui le parlent, un exemple complet de configuration de la
    radio et des codeplugs prêts, voir le [Wiki des modes](wiki/index.md).

| Votre radio | Mode du hotspot | Où vous parlez | Il vous faut |
|---|---|---|---|
| DMR | DMR | talkgroups BrandMeister, TGIF, FreeDMR, ADN, DMR+, SystemX | DMR ID |
| DMR | DMR avec un réflecteur XLX | un module XLX (A à Z) | DMR ID |
| Yaesu C4FM | YSF | réflecteurs YSF ou salons FCS | indicatif |
| Yaesu C4FM (DN) | C4FM > DMR | un talkgroup DMR | DMR ID |
| D-Star | D-STAR | réflecteurs XLX, DCS et XRF | indicatif |
| M17 | M17 | réflecteurs M17 (mrefd), modules A à Z | indicatif |
| P25 | P25 | réflecteurs P25 (le numéro est le talkgroup) | DMR ID |
| NXDN | NXDN | réflecteurs NXDN (le numéro est le talkgroup) | NXDN ID |

Dans tous les modes, la radio utilise la **fréquence du hotspot** en RX comme en TX (simplex).

## Changer de mode

* **Écran :** appuyez sur la molette → *Mode*, tournez jusqu'au mode et appuyez.
* **Page web :** le sélecteur *Mode actif* du tableau de bord.
* **Console :** `mode dmr`, `mode ysf`, `mode dstar`, `mode m17`, `mode p25`, `mode nxdn`, `mode ysf2dmr`, `mode off`.

Le mode est conservé après un redémarrage. *Arrêt (aucun mode voix)* garde le Wi-Fi et la page web
allumés, avec le modem silencieux.

![Menu de la molette](../assets/screens/tft-mode-menu.png){ width="320" }
![Mode](../assets/screens/tft-mode-page.png){ width="320" }

## DMR

**Radio :** le code couleur du hotspot (1), **time slot 2**, un contact d'appel de groupe vers le
talkgroup (par exemple TG 91), les talkgroups dans la liste de groupes en réception. L'appel privé 4000
déconnecte ; l'appel privé 9990 est le Parrot de BrandMeister.

**Choisir le talkgroup :** émettez dessus depuis la radio, ou appuyez sur la molette → *Talkgroups* et
liez-le depuis le hotspot (aucune programmation de la radio). Voir [Talkgroups](talkgroups.md).

## DMR sur un réflecteur XLX { #xlx }

!!! tip "Nouveau, à la demande des utilisateurs"
    La liste des réflecteurs XLX est dans le hotspot : choisissez le numéro et le module, sans adresse à
    chercher.

**Radio :** le canal DMR ci-dessus, avec le contact **TG 6** (appel de groupe) sur le time slot 2. En
option : les appels privés 4001 à 4026 changent de module (A à Z), 4000 délie.

**Choisir le réflecteur :** sur la page web, *DMR Mode → DMR Network → Server → XLX reflector*. Puis à
l'écran, appuyez sur la molette → *Talkgroups* : *Réflecteurs XLX* (la liste, environ 900), *Taper un
numéro XLX*, *Module* et *Délier*. Console : `xlx link 950 D`, `xlx module E`, `xlx off` pour revenir à
votre master.

![Accueil XLX](../assets/screens/tft-xlx-home.png){ width="320" }
![Menu XLX](../assets/screens/tft-xlx-chooser.png){ width="320" }
![Liste XLX](../assets/screens/tft-xlx-list.png){ width="320" }
![Module XLX](../assets/screens/tft-xlx-module.png){ width="320" }

Détails : [Réflecteurs XLX](networks.md#xlx).

## C4FM : réflecteurs YSF

**Radio (Yaesu) :** un canal sur la fréquence du hotspot, mode numérique **DN** ou **VW**, DG-ID **00**
(ou désactivé). Wires-X n'est pas utilisé.

**Choisir le réflecteur :** appuyez sur la molette → *Réflecteurs YSF* : favoris, par pays, tous par nom,
ou tapez le numéro. Console : `ysf link 21080`, `ysf unlink`.

![Accueil YSF](../assets/screens/tft-ysf-home.png){ width="320" }
![Réflecteurs YSF](../assets/screens/tft-ysf-chooser.png){ width="320" }
![Par pays](../assets/screens/tft-ysf-groups.png){ width="320" }
![Liste des réflecteurs](../assets/screens/tft-ysf-list.png){ width="320" }

## C4FM : salons FCS { #fcs }

!!! tip "Nouveau, à la demande des utilisateurs"
    FCS est l'autre réseau C4FM. En mode YSF, le hotspot lie un réflecteur YSF **ou** un salon FCS.

**Radio :** le même canal C4FM que pour YSF.

**Choisir le salon :** appuyez sur la molette → *Réflecteurs YSF* → *Salons FCS* : salons favoris,
*Saisir un salon* (par exemple `00450` pour FCS004-50), ou un serveur puis un salon. Console :
`ysf fcs 00450`, `ysf fcs list 4`.

![Entrée Salons FCS](../assets/screens/tft-ysf-fcs.png){ width="320" }
![Serveurs FCS](../assets/screens/tft-fcs-servers.png){ width="320" }
![Salons FCS](../assets/screens/tft-fcs-rooms.png){ width="320" }

Détails : [Salons FCS](networks.md#fcs-rooms).

## Radio C4FM sur un talkgroup DMR { #c4fm-dmr }

!!! tip "Nouveau, à la demande des utilisateurs"
    Comme YSF2DMR sur un Pi-Star : votre Yaesu parle sur un talkgroup DMR par la connexion DMR que vous
    avez déjà.

**Radio :** le canal C4FM, mais **DN uniquement** (le VW ne peut pas être converti ; l'écran vous le
dit).

**Choisir le talkgroup :** configurez d'abord le DMR (il utilise la même connexion). Puis appuyez sur la
molette → *Mode* → *C4FM > DMR*, et dans le menu *Talkgroup C4FM > DMR* : l'un de vos favoris DMR ou tapez
un numéro. Console : `xmode tg 91`, `mode ysf2dmr`.

![C4FM > DMR pendant un appel](../assets/screens/tft-x2d-home.png){ width="320" }
![Menu](../assets/screens/tft-x2d-menu.png){ width="320" }
![Talkgroup](../assets/screens/tft-x2d-tg.png){ width="320" }

Détails : [Radio C4FM sur les talkgroups DMR](crossmode.md).

## D-Star

**Radio :** un canal en mode DR sur la fréquence du hotspot :

| Champ | Valeur |
|---|---|
| MY | votre indicatif |
| RPT1 | indicatif du hotspot, lettre du module en 8e position (`PA1ABC B`) |
| RPT2 | indicatif du hotspot, `G` en 8e position (`PA1ABC G`) |
| UR | `CQCQCQ` |

**Choisir le réflecteur :** appuyez sur la molette → *Réflecteurs D-Star* : favoris, XLX / DCS, XRF ou
tapez un numéro XLX, puis le module. Depuis la radio : UR `XLX123BL` lie, `       U` délie. Console :
`dstar link XLX123 B`. Les réflecteurs REF (DPlus) ne sont pas pris en charge.

![Accueil D-Star](../assets/screens/tft-ds-home.png){ width="320" }
![Réflecteurs D-Star](../assets/screens/tft-ds-chooser.png){ width="320" }
![Liste des réflecteurs](../assets/screens/tft-ds-list.png){ width="320" }

## M17

**Radio :** un canal M17 sur la fréquence du hotspot, source = votre indicatif, CAN 0. La destination
peut être n'importe laquelle : les appels vont au réflecteur lié.

**Choisir le réflecteur :** appuyez sur la molette → *Réflecteurs M17* → *Liste des réflecteurs*, puis
le module. Depuis la radio : destination `M17-XOR C` lie, `UNLINK` délie, `ECHO` est le test d'écho.
Console : `m17 link M17-XOR C`.

Détails : [M17](m17.md).

## P25

**Radio :** un canal P25 conventionnel sur la fréquence du hotspot, **NAC 293**, le talkgroup du
réflecteur (par exemple 10200). L'ID de votre radio est votre DMR ID.

**Choisir le talkgroup :** appuyez sur la molette → *Talkgroups P25*, ou appelez un autre talkgroup de la
liste depuis la radio (le TG 9999 délie). Console : `p25 link 10200`.

![Accueil P25](../assets/screens/tft-p25-home.png){ width="320" }
![Talkgroups P25](../assets/screens/tft-p25-chooser.png){ width="320" }
![Liste P25](../assets/screens/tft-p25-list.png){ width="320" }

## NXDN

**Radio :** un canal NXDN conventionnel sur la fréquence du hotspot, **NXDN 4800 (6,25 kHz)**, **RAN 1**,
un appel de groupe vers le talkgroup du réflecteur (par exemple 65000).

**Choisir le talkgroup :** appuyez sur la molette → *Talkgroups NXDN*, ou appelez-le depuis la radio (le
TG 9999 délie). Console : `nxdn link 65000`.

![Accueil NXDN](../assets/screens/tft-nxdn-home.png){ width="320" }
![Talkgroups NXDN](../assets/screens/tft-nxdn-chooser.png){ width="320" }

## Écouter dans le navigateur { #player }

Le bouton 🔊 de la barre du haut de la page web ouvre le **lecteur** : une petite fenêtre qui joue l'appel
qui passe par le hotspot, dans le navigateur, avec environ une demi-seconde de retard. Il joue les sept modes vocaux :
**DMR**, **M17**, **P25**, **D-Star**, **NXDN** et **YSF** en mode large (VW) et normal (DN), depuis le
réflecteur et depuis votre radio. Les appels chiffrés restent muets. Pour un talkgroup BrandMeister, la page
Live propose aussi le lien **Écouter sur Hoseline**.

La première fois, le navigateur charge le décodeur (environ 200 Ko) depuis GitHub et en remet une copie
au hotspot, qui la garde dans LittleFS. Le lecteur et ses décodeurs sont l'œuvre de PD2EMC dans le
firmware d'origine ; les décodeurs sont Codec 2 et les décodeurs IMBE et D-Star de RadioFoundry
et le dmr-vocoder de VA3BPF pour l'AMBE+2, utilisé avec son autorisation pour le radioamateurisme (crédits sur la page License).

### Parler depuis le lecteur (M17) { #talk }

En mode **M17**, relié à un réflecteur, le lecteur affiche aussi un bouton **Maintenir pour parler**.
Maintenez-le (ou la barre d'espace) et parlez ; relâchez pour arrêter. Avec **Toucher pour commencer, toucher
pour arrêter** coché, une touche commence et la suivante arrête, et le bouton lecture/pause d'un casque fait de
même pendant que le lecteur joue. Le navigateur enregistre le micro et encode lui-même le Codec 2 ; le hotspot
l'envoie au réflecteur comme un appel de votre indicatif, uniquement par le réseau (il ne l'émet pas en RF).
Pendant un appel en cours le bouton répond « occupé », et l'émission s'arrête après 3 minutes.

- **Le micro demande HTTPS.** Les navigateurs n'ouvrent le micro que sur une page sécurisée, et le hotspot
  sert du HTTP. Placez-le derrière un proxy inverse en HTTPS sur votre réseau (Traefik, Caddy, nginx) ou, dans
  Chrome ou Edge (Android aussi), ajoutez l'adresse du hotspot dans
  `chrome://flags/#unsafely-treat-insecure-origin-as-secure`. Sur iPhone ou iPad, seul HTTPS fonctionne.
- **Casque Bluetooth :** appairez-le avec le téléphone ou l'ordinateur. L'ESP32-S3 n'a que le Bluetooth LE,
  sans les profils Classic qu'utilise un casque (A2DP, HFP) : le hotspot ne peut pas l'appairer lui-même.
- Seulement M17 pour l'instant. Les autres modes demandent un encodeur vocal dans le navigateur ; le DMR attend
  l'accord de l'auteur pour utiliser son encodeur.

## Ce qui a été testé en l'air

La partie réseau de chaque mode a été testée sur des réflecteurs et des talkgroups réels. Les appels
depuis une vraie radio ont été testés en DMR. Pour les autres modes, la partie radio suit le logiciel de
référence (MMDVMHost et les passerelles de G4KLX) et les vecteurs de test, mais n'a pas encore été essayée
avec une vraie radio. Si vous utilisez l'un de ces modes, dites-nous comment ça s'est passé dans
[Aide](help.md) : cela aide tout le monde.
