---
description: "Quel mode de voix numérique va avec quelle radio, et ce que fait l'ESP32 MMDVM Hotspot CE dans chacun : DMR, C4FM (YSF et FCS), D-Star, P25, NXDN, M17 et C4FM > DMR."
---

# Quel mode, quelle radio

Ce wiki a une page par mode voix du hotspot. Chaque page raconte l'histoire du mode en quelques lignes,
liste les radios et les réseaux qui le parlent, dit exactement ce que le hotspot fait et ne fait pas dans
ce mode, et vous guide pas à pas sur le hotspot et sur la radio. La version courte de chaque mode est dans
[Modes voix](../voice-modes.md) ; les détails des serveurs sont dans [Réseaux](../networks.md).

## Partez de votre radio

C'est la radio que vous avez qui décide du mode. Cherchez-la dans la première colonne :

| Votre radio | Mode du hotspot | Page |
|---|---|---|
| Une radio DMR : AnyTone, TYT, Retevis, Radioddity, Baofeng DMR, Motorola, Hytera... | DMR | [DMR](dmr.md) |
| Une radio Yaesu System Fusion (FT5D, FT3D, FTM-300D, FT-70D...) | YSF (réflecteurs et salons FCS) | [C4FM / YSF](c4fm.md) |
| La même radio Yaesu, mais vous voulez les talkgroups DMR | C4FM > DMR | [Modes croisés](cross-modes.md) |
| Une radio Icom D-STAR (ID-52, ID-50, IC-705, IC-9700...) | D-STAR | [D-Star](dstar.md) |
| Une radio P25 (souvent une radio de sécurité publique d'occasion) | P25 | [P25](p25.md) |
| Une radio NXDN (Kenwood NXDN, Icom IDAS) | NXDN | [NXDN](nxdn.md) |
| Une radio M17 (CS7000-M17, OpenRTX, Module17) | M17 | [M17](m17.md) |

Certaines radios parlent plus d'un mode. Choisissez celui que vous utiliserez le plus : le hotspot fait
tourner **un seul mode à la fois** et ne passe pas de l'un à l'autre tout seul. Le changement prend environ
une seconde, sans redémarrage.

## Les modes côte à côte

| Mode | Codec voix | Canal | Code d'accès radio | Votre identité sur le réseau | Où vous parlez |
|---|---|---|---|---|---|
| DMR | AMBE+2 | 12,5 kHz, 2 time slots | Code couleur (1 par défaut sur le hotspot), time slot 2 | DMR ID | Talkgroups (BrandMeister, TGIF, FreeDMR...) ou un module XLX |
| C4FM | AMBE+2 (DN) ou IMBE (VW) | 12,5 kHz | DG-ID 00 | Indicatif | Réflecteurs YSF, salons FCS |
| D-STAR | AMBE | environ 6 kHz (GMSK) | aucun (champs RPT1 / RPT2) | Indicatif | Réflecteurs XLX, DCS, XRF |
| P25 phase 1 | IMBE | 12,5 kHz | NAC (293 par défaut sur le hotspot) | DMR ID | Réflecteurs P25 (numéro = talkgroup) |
| NXDN | AMBE+2 | 6,25 kHz (NXDN 4800) | RAN (1 par défaut sur le hotspot) | NXDN ID | Réflecteurs NXDN (numéro = talkgroup) |
| M17 | Codec 2 | 9 kHz | CAN 0 | Indicatif | Réflecteurs M17, modules A à Z |

Le codec compte pour une raison : deux modes ne peuvent être reliés sans puce vocodeur que s'ils utilisent
le même codec. C'est pour cela qu'une radio C4FM en **DN** peut parler en DMR à travers le hotspot, et
qu'en VW elle ne le peut pas. Voir [Modes croisés](cross-modes.md).

## Ce que tous les modes ont en commun sur ce hotspot

* **Simplex, une seule fréquence.** La radio reçoit et émet sur la fréquence du hotspot. La valeur
  d'usine est **434,000 MHz** (`DMR_RX_FREQ` / `DMR_TX_FREQ` dans `include/config.h`) ; changez-la à la
  première configuration pour une fréquence de hotspot autorisée dans votre pays, loin des entrées de
  relais et des satellites. Tous les modes utilisent cette même fréquence.
* **Un seul endroit pour choisir le mode.** Appuyez sur la molette → *Mode : ...*, le sélecteur *Mode
  actif* du tableau de bord web, ou `mode <name>` sur la [console série](../console.md).
* **Le choix est conservé** après un redémarrage, tout comme le réflecteur ou le talkgroup de chaque
  mode.
* **Une faible puissance suffit.** La radio est à côté du hotspot : utilisez son niveau de puissance le
  plus bas.

## Fichiers radio prêts à l'emploi

[Codeplugs prêts](codeplugs.md) contient des fichiers à charger dans le logiciel de programmation (qdmr
pour de nombreuses radios DMR, le CPS OpenGD77), et des tableaux de réglages pour les modes dont les
radios n'importent pas de fichier.
