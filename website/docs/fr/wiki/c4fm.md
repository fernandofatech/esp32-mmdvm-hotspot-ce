---
description: "Yaesu System Fusion (C4FM) sur l'ESP32 MMDVM Hotspot CE : histoire, radios Yaesu compatibles, réflecteurs YSF et salons FCS, ce qui n'est pas pris en charge (Wires-X), et pas à pas pour le hotspot et pour les radios FT5D, FT-70D et FTM."
---

# C4FM / YSF

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/c4fm-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/c4fm-fr.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Réglages rapides</p>
<div class="ce-quick__item"><span>Fréquence</span><strong>434,000 MHz</strong><small>simplex, valeur par défaut du hotspot</small></div>
<div class="ce-quick__item"><span>Accès radio</span><strong>DG-ID 00</strong><small>mode DN (VW marche aussi sur YSF)</small></div>
<div class="ce-quick__item"><span>Votre identité</span><strong>Indicatif</strong><small>réglé dans la radio</small></div>
<div class="ce-quick__item"><span>Où parler</span><strong>YSF · FCS</strong><small>réflecteurs et salles</small></div>
</div>

## Ce que c'est { #what-it-is }

System Fusion est le mode numérique de Yaesu. Il utilise la modulation **C4FM** dans un canal de
12,5 kHz et a plusieurs modes de transmission : **V/D** (affiché **DN** sur la radio : la voix avec le
codec AMBE+2 dans une moitié du canal, les données dans l'autre moitié), **Voice FR** (affiché **VW** :
tout le canal pour la voix, codec IMBE), **Data FR** (données à haut débit) et la FM analogique simple.
Sur un hotspot, « YSF » est le nom du protocole réseau et des réflecteurs.

**Histoire.** Yaesu a lancé System Fusion en septembre 2013 avec le portatif FT1D, le mobile FTM-400D et
le relais DR-1. La liaison internet propre à Yaesu est **WIRES-X**, qui passe par les équipements nœuds
de Yaesu. Les hotspots prennent un autre chemin : les **réflecteurs YSF**, écrits d'abord par Jonathan
Naylor G4KLX en 2016 dans le cadre du logiciel MMDVM, et les salons **FCS**, un second réseau de
réflecteurs (serveurs sur `xreflector.net`). La FAQ de Yaesu elle-même indique que les hotspots se
connectent à des réflecteurs YSF ou FCS, qui ne font pas partie du réseau WIRES-X.

## Compatibilité { #compatibility }

**Radios.** Toute radio Yaesu System Fusion :

| Famille de radios | Exemples | Remarques |
|---|---|---|
| Portatifs | FT5D, FT-70D ; plus anciens FT1D, FT3D | DN et VW fonctionnent tous deux sur les réflecteurs YSF ; seul DN sur C4FM > DMR |
| Mobiles | série FTM-310D, FTM-510D ; plus anciens FTM-400D, FTM-300D | Idem |
| Relais | DR-1, DR-2X, DR-3X | Pas utilisés avec un hotspot |

**Réseaux.** Les réflecteurs YSF (la liste d'hôtes YSF de Pi-Star, par numéro, nom ou pays) et les
salons FCS (`FCSsss-rr`). Une radio C4FM peut aussi parler sur un **talkgroup DMR** grâce au
[mode croisé C4FM > DMR](cross-modes.md).

**Ce que fait ce hotspot en C4FM**

| Fonction | Prise en charge |
|---|---|
| Voix vers et depuis les réflecteurs YSF et les salons FCS | Oui, DN et VW passent sans changement |
| Indicatif et nom de l'appelant à l'écran | Oui (nom tiré de RadioID par l'indicatif) |
| Choix du réflecteur ou du salon à l'écran, sur la page web ou à la console | Oui |
| Commandes **Wires-X** depuis la radio (touche Wires-X, recherche de salon, changement de salon depuis la radio) | **Non** : choisissez le réflecteur sur le hotspot |
| Routage par DG-ID (DGIdGateway : des DG-ID différents vers des réflecteurs différents) | Non : un réflecteur à la fois |
| Radio C4FM sur un talkgroup DMR | Oui, [C4FM > DMR](cross-modes.md), DN uniquement |

!!! warning "Pas encore testé en l'air"
    La partie réseau a été testée (liste des réflecteurs, liaison, appels du réflecteur vers la radio),
    mais les appels depuis une radio C4FM n'ont pas encore été testés en l'air. La liaison FCS a été
    testée sur des salons réels ; l'audio reste à confirmer. Si vous l'essayez, dites-nous comment ça
    s'est passé dans [Aide](../help.md).

## L'utiliser sur le hotspot { #using-it-on-the-hotspot }

L'identité C4FM est votre **indicatif**.

**Choisir le mode**

* Écran : appuyez sur la molette → *Mode : ...* → *YSF*.
* Page web : *Modes → Mode YSF* → *Passer en mode YSF*, ou le sélecteur *Mode actif*.
* Console : `mode ysf`.

**Lier un réflecteur YSF**

* Écran : appuyez sur la molette → *Réflecteurs YSF* : *Favoris*, *Par pays*, *Tous (par nom)*,
  *Saisir un numéro*. *Ajouter aux favoris* garde celui qui est lié ; *Délier* le retire.
* Page web : *Mode YSF → Réflecteur* : cherchez par nom, description ou numéro, filtrez par pays,
  appuyez sur *Lier*. Un réflecteur absent de la liste peut être saisi avec son hôte et son port.
* Console : `ysf link 21080`, `ysf link <name>`, `ysf link host:port`, `ysf unlink`, `ysf find <text>`.

**Ou un salon FCS**

* Écran : appuyez sur la molette → *Réflecteurs YSF* → *Salons FCS* : salons favoris, saisissez un numéro
  de salon (`00450` correspond à FCS004-50), ou un serveur puis un salon.
* Page web : *Mode YSF → Salons FCS*.
* Console : `ysf fcs 00450` (ou `FCS004-50`), `ysf fcs list 4`, `ysf fcs find <text>`.

Lier un salon délie le réflecteur YSF, et inversement. Celui qui est enregistré est lié à nouveau à
chaque démarrage. Détails : [Réseaux : YSF](../networks.md#ysf-system-fusion) et
[Salons FCS](../networks.md#fcs-rooms).

**Réglages** (*Mode YSF → Réglages YSF*) : suffixe de l'indicatif (laissez-le vide sauf si le réflecteur
en demande un), temps de maintien, niveau TX (0 = le niveau global), faible déviation, *Lier le réflecteur
enregistré au démarrage*.

## Configurer la radio { #setting-up-the-radio }

**Exemple complet** avec les valeurs par défaut du hotspot :

| Réglage | Valeur |
|---|---|
| Fréquence | 434,000 MHz |
| Décalage | aucun (simplex) |
| Mode | **DN** (VW fonctionne aussi sur les réflecteurs YSF ; DN est obligatoire pour C4FM > DMR) |
| DG-ID | **00** en TX et en RX (ou DG-ID désactivé) |
| Puissance | le niveau le plus bas |
| Indicatif | votre indicatif, réglé dans la radio |

### Yaesu FT5D, FT3D, FT-70D (portatifs)

1. Réglez le VFO (ou une mémoire) sur **434,000 MHz**, en simplex : vérifiez que la radio n'ajoute pas de
   décalage relais sur cette fréquence.
2. Appuyez sur la touche **D/X** (MODE sur certains modèles) jusqu'à ce que l'afficheur indique **DN**.
3. Réglez le **DG-ID** sur 00 en émission et en réception. Le nom du menu change selon le modèle ;
   cherchez *DG-ID*.
4. Mettez la puissance au niveau le plus bas et enregistrez la fréquence dans une mémoire.
5. Émettez : l'écran du hotspot affiche votre indicatif et le réflecteur.

### Yaesu FTM-310D, FTM-510D, FTM-300D, FTM-400D (mobiles)

Les mêmes étapes sur la bande que vous utilisez : fréquence 434,000 MHz sans décalage, **D/X** sur
**DN**, DG-ID 00, faible puissance.

### À propos de Wires-X

La touche **Wires-X** de la radio parle aux nœuds WIRES-X de Yaesu. Le hotspot n'y répond pas : la liste
des salons et la recherche de salon de la radio ne font donc rien ici. Changez de réflecteur ou de salon
sur le hotspot : molette, page web ou console.

## Codeplug prêt { #ready-codeplug }

Les radios Yaesu se configurent sur la radio elle-même ; le tableau ci-dessus contient tout ce dont la
radio a besoin. Voir [Codeplugs prêts](codeplugs.md#other-modes).

## Pour aller plus loin { #go-deeper }

* [Yaesu](https://www.yaesu.com/) : radios System Fusion et manuels.
* [Page Yaesu du FT-70DR](https://www.yaesu.com/product-detail.aspx?Model=FT-70DR&CatName=VHF/UHF%20Handhelds),
  dont la FAQ explique le DG-ID et la différence entre WIRES-X et les réflecteurs YSF / FCS.
* [YSFClients](https://github.com/g4klx/YSFClients) de G4KLX : YSFGateway, la référence pour ce mode.
* [xreflector.net](http://xreflector.net/) : serveurs FCS (en http simple).
* [Pi-Star](https://www.pistar.uk/) : la source des listes YSF et FCS utilisées par le hotspot.
* Sur ce site : [Réseaux : YSF](../networks.md#ysf-system-fusion), [Modes croisés](cross-modes.md),
  [Modes voix](../voice-modes.md).
