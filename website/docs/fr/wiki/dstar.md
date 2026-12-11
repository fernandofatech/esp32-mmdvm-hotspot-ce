---
description: "Le D-STAR sur l'ESP32 MMDVM Hotspot CE : histoire, radios Icom et Kenwood compatibles, réflecteurs XLX, DCS et XRF, commandes UR, et pas à pas pour le hotspot et pour les radios Icom en mode DR."
---

# D-Star

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dstar-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dstar-fr.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Réglages rapides</p>
<div class="ce-quick__item"><span>Fréquence</span><strong>434,000 MHz</strong><small>simplex, valeur par défaut du hotspot</small></div>
<div class="ce-quick__item"><span>Accès radio</span><strong>RPT1 · RPT2</strong><small>votre indicatif + B, votre indicatif + G</small></div>
<div class="ce-quick__item"><span>Votre identité</span><strong>Indicatif</strong><small>celui de Hotspot Config</small></div>
<div class="ce-quick__item"><span>Où parler</span><strong>XLX · DCS · XRF</strong><small>UR = CQCQCQ pour parler</small></div>
</div>

## Ce que c'est { #what-it-is }

Le D-STAR (Digital Smart Technologies for Amateur Radio) est une norme de voix et de données numériques
faite pour le radioamateurisme. La voix est numérique (mode DV, GMSK à 4800 bit/s) avec le codec
**AMBE** de DVSI.

**Histoire.** La Japan Amateur Radio League (JARL) a commencé les recherches en 1998, avec un
financement du ministère japonais des Postes et Télécommunications, et a publié la norme en 2001. C'est
un protocole ouvert : n'importe qui peut fabriquer des radios pour lui. Icom a livré la première radio
D-STAR, l'IC-2200H, en 2004, et en fabrique toujours la plupart. Les relais étaient reliés entre eux par
des réflecteurs (REF, avec le protocole DPlus), rejoints plus tard par DCS, XRF (DExtra) et **XLX**, le
réflecteur de LX3JL et LX1IQ qui porte aussi le DMR, le YSF et d'autres modes. Kenwood fabrique aussi des
portatifs D-STAR : le TH-D74 et le TH-D75.

## Compatibilité { #compatibility }

**Radios.**

| Famille de radios | Exemples | Remarques |
|---|---|---|
| Portatifs Icom | ID-52A / ID-52A PLUS, ID-50A | Mode DR avec la liste des relais, ou champs d'indicatif à la main |
| Mobiles et stations de base Icom | ID-5100A, ID-4100A, IC-705, IC-9700, IC-7100, IC-905 | Même mode DR que les portatifs |
| Kenwood | TH-D75 (et l'ancien TH-D74) | Portatifs D-STAR avec mode DR ; les menus diffèrent de ceux d'Icom |
| Autres | anciens modèles Icom | Tout ce qui émet de la voix D-STAR DV sur 70 cm fonctionne |

**Réseaux.**

| Type de réflecteur | Protocole | Sur ce hotspot |
|---|---|---|
| XLX | DCS (UDP 30051) | Oui, par exemple `XLX123 B` |
| DCS | DCS (UDP 30051) | Oui, par exemple `DCS001 C` |
| XRF | DExtra (UDP 30001) | Oui, par exemple `XRF012 A` |
| REF | DPlus | **Non** : REF n'accepte que les passerelles enregistrées sur le réseau D-STAR. Beaucoup de réflecteurs REF sont aussi joignables par un réflecteur XLX ou DCS |

**Ce que fait ce hotspot en D-STAR**

| Fonction | Prise en charge |
|---|---|
| Voix vers et depuis les réflecteurs XLX, DCS, XRF, modules A à Z | Oui |
| Lier et délier depuis la radio avec les commandes UR | Oui (plus bas) |
| Test d'écho et « quel réflecteur ? » depuis la radio | Oui (`       E`, `       I`) |
| Courte réponse sur la radio après une commande | Oui (peut être désactivée) |
| Texte slow data de la radio affiché à l'écran | Oui |
| Réflecteurs REF (DPlus) | Non |
| Routage par indicatif via ircDDB (UR = un indicatif) | Non |
| GPS / DPRS et données rapides | Non |

!!! warning "Pas encore testé en l'air"
    La partie réseau a été testée (liaisons DCS et XRF, appels venant du réflecteur). Les appels depuis
    une radio D-STAR, les commandes UR et le test d'écho n'ont pas encore été testés en l'air. Si vous les
    essayez, dites-nous comment ça s'est passé dans [Aide](../help.md).

## L'utiliser sur le hotspot { #using-it-on-the-hotspot }

L'identité D-STAR est votre **indicatif** (pas de numéro d'ID). C'est celui de *Configuration du
hotspot*.

**Choisir le mode**

* Écran : appuyez sur la molette → *Mode : ...* → *D-STAR*.
* Page web : *Modes → Mode D-Star* → *Faire de D-Star le mode actif*, ou le sélecteur *Mode actif*.
* Console : `mode dstar`.

**Lier un réflecteur**

* Écran : appuyez sur la molette → *Réflecteurs D-Star* : *Favoris*, *XLX / DCS*, *XRF* ou *Taper un
  numéro XLX*, puis tournez jusqu'à la lettre du module et appuyez. *Ajouter aux favoris* le garde ;
  *Délier* le retire.
* Page web : *Mode D-Star → Réflecteur* : choisissez le module en haut, cherchez, appuyez sur *Lier*.
* Console : `dstar link XLX123 B`, `dstar unlink`, `dstar find <text>`, `dstar fav XLX123 B`.

Les listes de réflecteurs (DCS et XRF, de Pi-Star) sont téléchargées la première fois et gardées une
semaine. Le réflecteur enregistré est lié à nouveau à chaque démarrage.

**Réglages** (*Mode D-Star → Réglages D-Star*) : le module du hotspot (B par défaut), le suffixe des
réponses (`INFO` par défaut), réponses activées ou non, niveau TX (0 = le niveau global), *Lier le
réflecteur enregistré au démarrage*. Console : `dstar module C`.

## Configurer la radio { #setting-up-the-radio }

**Exemple complet.** Indicatif `PA1ABC` (mettez le vôtre), module B du hotspot (par défaut), fréquence du
hotspot 434,000 MHz :

| Champ | Valeur |
|---|---|
| Fréquence | 434,000 MHz |
| Duplex | Off (simplex) |
| Mode | DV |
| MY | `PA1ABC` (votre indicatif) |
| RPT1 | `PA1ABC B` (l'indicatif du hotspot, la lettre du module en 8e position) |
| RPT2 | `PA1ABC G` (`G` en 8e position : la passerelle) |
| UR | `CQCQCQ` pour parler sur le réflecteur lié |
| Puissance | le niveau le plus bas |

L'indicatif est complété par des espaces jusqu'à 7 caractères pour que la lettre du module tombe en
8e position (`PA1ABC B` a un espace, `PU2ABC B` aussi, `K1AB   B` trois). Le hotspot accepte n'importe
quels RPT1 et RPT2, mais avec ces valeurs la radio se comporte comme avec un Pi-Star.

### Icom ID-52, ID-50, IC-705, IC-9700 (mode DR)

Les radios Icom utilisent le **mode DR** avec une **liste des relais** : le DR ne fonctionne qu'avec les
entrées de la liste.

1. Ajoutez le hotspot à la liste des relais. Sur la radio, la liste se trouve sous *MENU → MEMORY →
   Repeater List* sur l'ID-52 ; dans le logiciel CS d'Icom, c'est la page *Repeater List*. Le nom du
   menu change ; cherchez *Repeater List*.
2. Remplissez l'entrée : un nom (par exemple *Hotspot*), le **call sign** `PA1ABC B` (votre indicatif,
   le module en 8e position), le **gateway call sign** `PA1ABC G`, la fréquence **434,000 MHz**, duplex
   **OFF**. Certaines radios demandent d'abord le type : choisissez le type relais DV, pour que le champ
   de la passerelle s'affiche.
3. Appuyez sur **DR**. Réglez **FROM** (le relais d'accès) sur *Hotspot*.
4. Réglez **TO** sur l'entrée CQ locale / *Use Reflector* (UR = `CQCQCQ`) pour parler sur le réflecteur
   que le hotspot a lié.
5. Émettez. L'écran du hotspot affiche votre indicatif, le réflecteur et RX.

Sur les Kenwood TH-D74 / TH-D75 le principe est le même (liste des relais, FROM, TO) ; les noms sont
ceux de Kenwood.

### Sans mode DR

La plupart des radios D-STAR permettent aussi de taper les quatre champs d'indicatif (MY, UR, RPT1,
RPT2) pour un canal DV. Utilisez le tableau ci-dessus. Le nom du menu change ; cherchez *Call Sign*.

### Commandes depuis la radio (champ UR)

Mettez la commande dans UR, émettez une seconde et relâchez. Le hotspot l'exécute, ne l'envoie jamais au
réflecteur, et répond par une courte émission dont le texte montre le résultat :

| UR | Effet |
|---|---|
| `XLX123BL` | lie XLX123 module B (réflecteur, module, `L`) ; aussi `DCS001CL`, `XRF012AL` |
| `       U` | délie (7 espaces, puis `U`) |
| `       I` | indique quel réflecteur est lié |
| `       E` | test d'écho : ce que vous dites est rejoué quand vous relâchez |

Remettez UR sur `CQCQCQ` pour parler. Sur les radios Icom, la liste TO peut contenir ces commandes comme
entrées *Reflector* (*Link to Reflector*, *Unlink Reflector*, *Echo Test*, *Repeater Information*) ; le
nom du menu change.

## Codeplug prêt { #ready-codeplug }

Les radios Icom importent les listes de relais en CSV, mais les colonnes changent selon les modèles et
nous n'avons pas pu confirmer une seule disposition : il n'y a donc pas encore de fichier ici. Ajoutez
l'entrée du hotspot à la main avec le tableau ci-dessus (voir aussi
[Codeplugs prêts](codeplugs.md#other-modes)).

## Pour aller plus loin { #go-deeper }

* [Norme D-STAR de la JARL](https://www.jarl.org/English/7_dstar/STD7_0_E.pdf) (PDF, en anglais).
* [Icom : D-STAR](https://icomamerica.com/explore/d-star/) : les radios et le fonctionnement du D-STAR.
* [xlxd](https://github.com/LX3JL/xlxd) : le réflecteur XLX.
* [DStarGateway](https://github.com/g4klx/DStarGateway) et [MMDVM-Host](https://github.com/g4klx/MMDVM-Host)
  de G4KLX, la référence que suit ce firmware.
* [Pi-Star](https://www.pistar.uk/) : la source des listes de réflecteurs DCS et XRF utilisées par le
  hotspot.
* Sur ce site : [Réseaux : D-Star](../networks.md#d-star), [Modes voix](../voice-modes.md).
