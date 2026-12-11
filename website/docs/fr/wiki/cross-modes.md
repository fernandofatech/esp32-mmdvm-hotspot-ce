---
description: "Modes croisés sur l'ESP32 MMDVM Hotspot CE : une radio Yaesu C4FM en DN sur un talkgroup DMR (C4FM > DMR), comment ça marche, ce que ça ne peut pas faire, et pas à pas."
---

# Modes croisés

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-fr.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Réglages rapides</p>
<div class="ce-quick__item"><span>Fréquence</span><strong>434,000 MHz</strong><small>simplex, valeur par défaut du hotspot</small></div>
<div class="ce-quick__item"><span>Accès radio</span><strong>DN · DG-ID 00</strong><small>mode DN uniquement, pas VW</small></div>
<div class="ce-quick__item"><span>Votre identité</span><strong>DMR ID</strong><small>celui du hotspot, de DMR Mode</small></div>
<div class="ce-quick__item"><span>Où parler</span><strong>DMR TG</strong><small>un talkgroup DMR, par exemple TG 91</small></div>
</div>

Un mode croisé permet à une radio d'un mode de parler sur le réseau d'un autre. Ce hotspot en a un :
**C4FM > DMR**, une radio Yaesu System Fusion sur un talkgroup DMR. Le guide complet, avec le dépannage
et les compteurs, est [Radio C4FM sur les talkgroups DMR](../crossmode.md) ; cette page en est la vue
d'ensemble.

## Ce que c'est { #what-it-is }

Sur un Pi-Star, ce travail est fait par YSF2DMR, un programme de Jonathan Naylor G4KLX et Andy Uribe
CA6JAU (la collection MMDVM_CM). Il fonctionne parce que le C4FM en mode **DN** (mode V/D 2) et le DMR
portent le même codec voix, AMBE+2, avec une correction d'erreurs et un découpage en trames différents.
Le hotspot déplace les bits de voix d'un format à l'autre : l'audio n'est jamais décodé, il n'y a donc
aucune perte de qualité et aucune puce vocodeur n'est nécessaire. Le code de ce firmware est nouveau ;
MMDVM_CM a servi à vérifier la disposition des bits et à produire les vecteurs de test.

Les modes aux codecs différents ne peuvent pas être reliés de cette façon. Le C4FM **VW** (plein débit,
IMBE) aurait besoin d'une puce vocodeur pour devenir du DMR, donc le hotspot ne le convertit pas, et le
D-STAR (AMBE), le P25 (IMBE) ou le M17 (Codec 2) ne sont pas reliés au DMR non plus.

| Mode croisé | Sur ce hotspot | Remarques |
|---|---|---|
| C4FM (DN) > talkgroup DMR | **Oui** | Un talkgroup à la fois, TS2, appels de groupe, la connexion DMR du hotspot |
| C4FM (VW) > DMR | Non | Codec différent : l'écran vous demande de mettre la radio en DN |
| Radio DMR > réflecteur YSF (DMR2YSF) | Non | Pas dans ce firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 et autres | Non | Pas dans ce firmware |
| D-STAR ou DMR sur un réflecteur XLX | Pas un mode croisé | Chaque radio utilise son propre mode. Certains réflecteurs XLX réunissent de leur côté les utilisateurs D-STAR, DMR et YSF ; c'est le travail du réflecteur, pas du hotspot |

## Compatibilité { #compatibility }

* **Radios :** toute radio Yaesu System Fusion capable d'émettre en **DN**. Voir la liste des radios sur
  la [page C4FM](c4fm.md#compatibility).
* **Réseaux :** le réseau DMR auquel le hotspot se connecte déjà : BrandMeister, TGIF, FreeDMR, ADN,
  SystemX, DMR+ (voir [Réseaux](../networks.md)). Non pris en charge : le *relais ESP-NOW* (un deuxième
  hotspot sans sa propre connexion).
* **Ce qui arrive à la radio :** les appels sur le talkgroup choisi. Les appels sur les autres
  talkgroups et les appels privés ne sont pas transmis à la radio. La radio affiche l'indicatif de la
  station DMR (trouvé dans RadioID), ou son DMR ID tant que le nom n'est pas encore connu.
* **Identité :** vos appels partent avec le DMR ID du hotspot (celui de *Mode DMR*).

!!! warning "Testé en l'air à moitié"
    Le sens DMR vers C4FM a été testé en l'air (TG 91 de BrandMeister vers une radio C4FM). Le sens C4FM
    vers DMR depuis une vraie radio Yaesu n'a pas encore été testé en l'air. Si vous l'essayez,
    dites-le-nous dans [Aide](../help.md).

## L'utiliser sur le hotspot { #using-it-on-the-hotspot }

Faites d'abord fonctionner le DMR : le mode croisé utilise le DMR ID, le réseau, le mot de passe et le
code couleur de *Mode DMR*. L'écran doit indiquer *CONNECTÉ* en DMR avant de continuer.

**À l'écran**

1. Appuyez sur la molette → *Mode : ...* → *C4FM > DMR*.
2. Appuyez sur la molette → *Talkgroup C4FM > DMR* : choisissez l'un de vos favoris DMR ou *Saisir un
   numéro*. La page affiche alors *Talkgroup 91 - radio en DN* (avec votre numéro), et le hotspot lie
   aussitôt le talkgroup.

**Sur la page web**

1. *Modes → C4FM vers DMR* → *Faire de C4FM vers DMR le mode actif*.
2. *Talkgroup DMR* : tapez le numéro et appuyez sur *Utiliser ce talkgroup*, ou sur *Utiliser* à côté
   d'un favori.
3. La carte *État du mode croisé* affiche le talkgroup, le réseau DMR et les compteurs.

**À la console série**

```text
xmode tg 91        talkgroup 91 (saved, linked at once when the mode is active)
mode ysf2dmr       switch to C4FM > DMR (or: xmode on)
xmode              talkgroup, DMR network state and counters
mode dmr           back to DMR, the DMR login stays up
```

Le niveau TX, le temps de maintien et la faible déviation viennent de *Mode YSF → Réglages YSF*, car le
modem fonctionne en C4FM dans ce mode.

## Configurer la radio { #setting-up-the-radio }

N'importe quelle radio Yaesu C4FM, avec cet exemple complet pour les valeurs par défaut du hotspot :

| Réglage | Valeur |
|---|---|
| Fréquence | 434,000 MHz, simplex (sans décalage) |
| Mode | **DN** (appuyez sur la touche D/X ou MODE jusqu'à ce que l'afficheur indique DN ; pas VW, pas FM) |
| DG-ID | 00 en TX et en RX (ou DG-ID désactivé) |
| Puissance | le niveau le plus bas |
| Wires-X | non utilisé |

Puis émettez : l'écran affiche votre indicatif, *TG 91* et RX. Quand vous relâchez le PTT, l'appel DMR se
termine au même moment. Les étapes détaillées pour les FT5D, FT3D et FTM-300D sont sur la
[page C4FM](c4fm.md#setting-up-the-radio).

## Pour aller plus loin { #go-deeper }

* [Radio C4FM sur les talkgroups DMR](../crossmode.md) : le guide complet, le dépannage et les compteurs.
* [MMDVM_CM (YSF2DMR et les autres programmes de mode croisé)](https://github.com/juribeparada/MMDVM_CM)
  de CA6JAU et G4KLX.
* [Modes voix](../voice-modes.md) et [Réseaux](../networks.md) sur ce site.
