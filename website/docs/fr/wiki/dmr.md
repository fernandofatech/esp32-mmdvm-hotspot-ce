---
description: "Le DMR sur l'ESP32 MMDVM Hotspot CE : histoire du mode, radios et réseaux compatibles, ce que le hotspot prend en charge, et pas à pas pour le hotspot et pour les radios AnyTone, TYT, Retevis et OpenGD77."
---

# DMR

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/dmr-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/dmr-fr.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Réglages rapides</p>
<div class="ce-quick__item"><span>Fréquence</span><strong>434,000 MHz</strong><small>simplex, valeur par défaut du hotspot</small></div>
<div class="ce-quick__item"><span>Accès radio</span><strong>CC 1 · TS2</strong><small>color code 1, time slot 2</small></div>
<div class="ce-quick__item"><span>Votre identité</span><strong>DMR ID</strong><small>de RadioID</small></div>
<div class="ce-quick__item"><span>Où parler</span><strong>TG 91</strong><small>Monde; Parrot 9990 pour tester</small></div>
</div>

## Ce que c'est { #what-it-is }

Le DMR (Digital Mobile Radio) est une norme ouverte de radio numérique de l'ETSI, l'Institut européen
des normes de télécommunications. Il partage un canal de 12,5 kHz en **deux time slots**, si bien qu'un
relais porte deux appels à la fois, et il utilise le codec voix **AMBE+2** de DVSI.

**Histoire.** L'ETSI a publié la première norme DMR, TS 102 361, en avril 2005, pour la radio
professionnelle et d'entreprise. Les radioamateurs ont commencé à l'utiliser vers 2010, sous l'impulsion
du réseau DMR-MARC, sur des relais conçus pour le marché professionnel. Des portatifs bon marché ont
suivi, et en novembre 2015 **BrandMeister** a démarré : un réseau mondial de masters fait pour les
radioamateurs. Les hotspots comme celui-ci utilisent le protocole et le logiciel MMDVM de Jonathan Naylor
G4KLX, que ce firmware suit.

## Compatibilité { #compatibility }

**Radios.** Presque toutes les radios DMR fonctionnent avec un hotspot simplex : il suffit qu'elles
émettent et reçoivent sur la même fréquence avec un code couleur et le time slot 2.

| Famille de radios | Exemples | Remarques |
|---|---|---|
| AnyTone | AT-D878UV, AT-D878UVII, AT-D578UV, AT-D168UV, AT-D868UVE | CPS du fabricant ou [qdmr](https://dm3mat.de/software/qdmr) |
| TYT et Retevis | MD-380, MD-390, MD-UV380, MD-UV390, MD-2017, Retevis RT3S, RT8, RT82 | CPS du fabricant ou qdmr ; la famille MD-UV380 peut aussi tourner sous OpenGD77 |
| Radioddity et Baofeng | GD-77, GD-73, RD-5R, DM-1801, DM-32UV | CPS du fabricant ou qdmr |
| Firmware libre | OpenGD77 et ses versions pour RD-5R, DM-1801, MD-UV380 et DM-1701 | Firmware libre avec son propre CPS ([OpenGD77](https://www.opengd77.com/)) ; qdmr les programme aussi |
| Radios DMR professionnelles | Motorola, Hytera et d'autres | Il faut un canal avec la fréquence du hotspot, le code couleur et le TS2 ; programmées avec le logiciel du fabricant |

**Réseaux.** Le hotspot parle le protocole Homebrew (MMDVM) : il se connecte donc à BrandMeister, TGIF,
FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX et d'autres masters Homebrew, et il peut utiliser un
**réflecteur XLX** comme réseau DMR. Serveurs, ports et mots de passe : [Réseaux](../networks.md).

**Ce que fait ce hotspot en DMR**

| Fonction | Prise en charge |
|---|---|
| Appels de groupe vers les talkgroups, dans les deux sens | Oui |
| Appels privés (par exemple 9990 Parrot, 4000 pour délier) | Oui |
| Lier des talkgroups depuis le hotspot (molette, web, console), sans programmer la radio | Oui ([Talkgroups](../talkgroups.md)) |
| Mode appel privé (les appels de votre radio vont vers une seule station) | Oui |
| Réflecteur XLX comme réseau, modules A à Z | Oui ([plus bas](#xlx)) |
| Talkgroups statiques sur BrandMeister et TGIF (clé API) | Oui ([Gestionnaire BrandMeister](../talkgroups.md#bm-manager)) |
| Commandes à distance par appel privé depuis votre radio | Oui, désactivées par défaut ([Commandes à distance](../talkgroups.md#remote-commands)) |
| Talker Alias affiché à l'écran | Oui, reçu du réseau |
| Time slot | **TS2** sur un hotspot simplex (la page *Réglage radio* indique le slot à utiliser) |
| SMS DMR, GPS / position et autres données de la radio | **Oui**, dans les deux sens : SMS BrandMeister et GPS vers APRS ([comment](../talkgroups.md#sms-gps)) |
| Late entry (radio entendue après le début d'un appel) | Affiché à l'écran, pas envoyé au réseau : un appel n'est envoyé qu'après un en-tête voix propre |

## L'utiliser sur le hotspot { #using-it-on-the-hotspot }

La première configuration (indicatif, DMR ID, réseau, mot de passe, fréquence, code couleur) est dans
[Première configuration](../setup.md). Ensuite :

**Choisir le mode**

* Écran : appuyez sur la molette → *Mode : ...* → *DMR*.
* Page web : le sélecteur *Mode actif* du tableau de bord.
* Console : `mode dmr`.

**Voir ce dont la radio a besoin.** Appuyez sur la molette → *Réglage radio*. La page affiche la
fréquence, le code couleur, le time slot (2), un talkgroup et votre ID : programmez la radio avec
exactement ces valeurs.

**Choisir le talkgroup**

* Depuis la radio : émettez sur un talkgroup. Le réseau le lie (talkgroup dynamique).
* Écran : appuyez sur la molette → *Talkgroups* → *Favoris*, *Tous les talkgroups BrandMeister*, *Taper
  un talkgroup* ou *Appel privé*. Tournez et appuyez pour lier.
* Page web : *Modes → Mode DMR → Talkgroups* : *Lier* à côté d'un favori, ou tapez un numéro.
* Console : `tg 91` ; `unlink` retire les talkgroups dynamiques ; `fav add 724 Brazil` garde un favori.

Pour tout retirer : appuyez sur la molette → *Déconnecter TG (4000)*, le bouton web *Déconnecter les
talkgroups (4000)*, ou un appel privé vers 4000 depuis la radio.

### Réflecteur XLX au lieu d'un master { #xlx }

Page web : *Mode DMR → Réseau DMR → Serveur → Réflecteur XLX (choisir ci-dessous)*, choisissez le numéro
et le module, *Lier maintenant (sans redémarrage)*. Écran : appuyez sur la molette → *Talkgroups* →
*Réflecteurs XLX*, *Taper un numéro XLX*, *Module*, *Délier*. Console : `xlx link 950 D`,
`xlx module E`, `xlx off`. Sur la radio, parlez sur le **TG 6**, TS2. Détails :
[Réflecteurs XLX](../networks.md#xlx).

## Configurer la radio { #setting-up-the-radio }

**Exemple complet** avec les valeurs par défaut du hotspot (remplacez la fréquence et le code couleur si
vous les avez changés) :

| Champ | Valeur |
|---|---|
| Type de canal | Numérique (DMR) |
| Fréquence RX | 434,000 MHz |
| Fréquence TX | 434,000 MHz (simplex, sans décalage) |
| Code couleur | 1 |
| Time slot | 2 |
| Contact TX | TG 91, appel de groupe |
| Liste de groupes RX | TG 9, TG 91, TG 724 (votre pays), TG 6 si vous utilisez XLX |
| Radio ID | votre DMR ID obtenu sur [RadioID](https://www.radioid.net/), avec votre indicatif |
| Puissance | le niveau le plus bas |
| Contacts en plus | 9990 appel privé (Parrot), 4000 appel privé (délier) |

Quand vous définissez un ESSID, le hotspot se connecte avec votre DMR ID suivi de deux chiffres (par
exemple `123456701`) ; la radio garde votre ID simple à 7 chiffres.

### AnyTone AT-D878UV, AT-D578UV, AT-D168UV

Dans le CPS AnyTone :

1. *Digital Contact List* (*Talk Groups*) : ajoutez TG 91, 9, 724 en appels de groupe ; 9990 et 4000 en
   appels privés.
2. *Receive Group List* : une liste avec TG 9, 91 et 724.
3. *Channel* : un nouveau canal avec *Channel Type* = D-Digital, *Receive Frequency* et *Transmit
   Frequency* = 434.00000, *Color Code* = 1, *Slot* = 2, *Contact* = TG 91, *Receive Group List* = la
   liste ci-dessus, *Radio ID* = votre ID, *Transmit Power* = Low.
4. *Zone* : placez le canal dans une zone, écrivez le codeplug.

Les noms des menus et des champs changent un peu selon les versions du CPS et les modèles. qdmr peut
écrire le même canal à partir de notre [codeplug prêt](codeplugs.md#qdmr).

### TYT MD-380 / MD-UV380 et Retevis RT3S

Dans le CPS TYT : ajoutez les contacts sous *Digital Contacts*, une *Digital RX Group List*, puis un canal
avec *Channel Mode* = Digital, la même fréquence en RX et en TX, *Color Code* = 1, *Repeater Slot* = 2,
*Contact Name* = TG 91 et la liste de groupes. Les libellés changent selon la version du CPS ; cherchez
*slot*, *color code* et *group list*. qdmr prend aussi en charge ces radios.

### Radioddity GD-77 (ou toute radio) avec OpenGD77

Chargez les fichiers CSV de [Codeplugs prêts](codeplugs.md#opengd77) dans le CPS OpenGD77, ou sur la
radio : créez un nouveau canal sur 434,000 MHz, réglez *Colour Code* 1, *Timeslot* 2 et le contact TG 91.
Sous OpenGD77 vous pouvez aussi changer de talkgroup depuis les menus de la radio ; avec ce hotspot vous
pouvez aussi laisser la radio sur un seul canal et lier les talkgroups depuis la molette.

### Tester

1. Sélectionnez le canal et émettez deux secondes sur le TG 91. L'écran du hotspot affiche votre
   indicatif, *TG 91* et RX ; le réseau lie le TG 91.
2. Sélectionnez *HS Parrot 9990* et dites quelques mots : BrandMeister vous les renvoie.
3. Pas de réponse ? Vérifiez d'abord le code couleur et le time slot, puis *Calibrer* dans le menu de la
   molette ([Écrans](../screens.md#calibrate)) si l'écran affiche un taux d'erreur binaire élevé.

## Codeplugs prêts { #ready-codeplugs }

* [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml) : qdmr, pour les radios AnyTone,
  TYT, Retevis, Radioddity, Baofeng DMR et OpenGD77.
* [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip) : import CSV pour
  le CPS OpenGD77.

Ce qu'ils contiennent et comment les charger : [Codeplugs prêts](codeplugs.md#dmr). Ce sont des
exemples : vérifiez-les avant de les écrire dans votre radio.

## Pour aller plus loin { #go-deeper }

* [ETSI TS 102 361-1](https://www.etsi.org/deliver/etsi_ts/102300_102399/10236101/) : la norme de
  l'interface radio DMR (téléchargement gratuit).
* [BrandMeister](https://brandmeister.network/) et le [wiki BrandMeister](https://wiki.brandmeister.network/)
  (le wiki peut afficher une vérification anti-robot avant de s'ouvrir).
* [TGIF](https://tgif.network/) et [FreeDMR](https://www.freedmr.uk/) : d'autres réseaux DMR.
* [RadioID](https://www.radioid.net/) : pour obtenir votre DMR ID.
* [qdmr](https://dm3mat.de/software/qdmr) et son [manuel](https://static.dm3mat.de/qdmr/manual/).
* [OpenGD77](https://www.opengd77.com/) : firmware libre pour de nombreuses radios DMR.
* [DVSI](https://www.dvsinc.com/) : l'entreprise derrière le codec AMBE+2.
* [MMDVM-Host](https://github.com/g4klx/MMDVM-Host) et [DMRGateway](https://github.com/g4klx/DMRGateway)
  de G4KLX, et [xlxd](https://github.com/LX3JL/xlxd), le réflecteur XLX.
* [Pi-Star](https://www.pistar.uk/) et le [manuel WPSD](https://manual.wpsd.radio/) : le logiciel de
  hotspot pour Raspberry Pi auquel beaucoup de guides font référence.
* Sur ce site : [Talkgroups](../talkgroups.md), [Réseaux](../networks.md),
  [Modes voix](../voice-modes.md).
