---
description: "Le NXDN sur l'ESP32 MMDVM Hotspot CE : histoire, radios Kenwood NEXEDGE et Icom IDAS, réflecteurs NXDN, RAN 1, ce que le hotspot prend en charge, et pas à pas pour le hotspot et la radio."
---

# NXDN

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/nxdn-fr.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/nxdn-fr.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Réglages rapides</p>
<div class="ce-quick__item"><span>Fréquence</span><strong>434,000 MHz</strong><small>simplex, valeur par défaut du hotspot</small></div>
<div class="ce-quick__item"><span>Accès radio</span><strong>RAN 1</strong><small>NXDN 4800, 6,25 kHz</small></div>
<div class="ce-quick__item"><span>Votre identité</span><strong>NXDN ID</strong><small>de RadioID</small></div>
<div class="ce-quick__item"><span>Où parler</span><strong>TG 65000</strong><small>numéro du réflecteur = talkgroup</small></div>
</div>

## Ce que c'est { #what-it-is }

Le NXDN est un protocole de radio numérique à bande étroite pour la radio professionnelle. Il utilise le
FDMA avec une FSK à 4 niveaux dans un canal de **6,25 kHz** (4800 bit/s, « NXDN 4800 ») ou de 12,5 kHz,
et le codec voix **AMBE+2**. Kenwood le vend sous le nom **NEXEDGE** et Icom sous le nom **IDAS**. Le
**RAN** (Radio Access Number) sépare les radios sur une même fréquence, comme le code couleur du DMR.

**Histoire.** Icom et Kenwood ont commencé à développer le NXDN ensemble en 2003, l'ont annoncé en 2005
et ont livré les premiers produits en 2006. En radioamateur, c'est un mode de niche, utilisé avec des
radios professionnelles. Les radioamateurs parlent à travers des **réflecteurs NXDN**, numérotés comme
des talkgroups, écrits par Jonathan Naylor G4KLX dans le cadre de NXDNClients, dont la passerelle choisit
le réflecteur d'après le talkgroup que la radio appelle.

## Compatibilité { #compatibility }

**Radios.** Les radios Kenwood NEXEDGE et Icom IDAS, et les autres radios NXDN, qui peuvent être
programmées avec un canal **NXDN 4800 (6,25 kHz) conventionnel** sur la fréquence du hotspot (70 cm).
Vérifiez la plage de fréquences du modèle et que vous pouvez vous procurer son logiciel de programmation.

**Réseaux.** Les réflecteurs NXDN de la liste d'hôtes NXDN de Pi-Star. Le numéro du réflecteur **est** le
talkgroup : le TG 65000 est le réflecteur 65000.

**Ce que fait ce hotspot en NXDN**

| Fonction | Prise en charge |
|---|---|
| Voix NXDN 4800 (6,25 kHz) vers et depuis les réflecteurs NXDN | Oui |
| Lier depuis la radio : appeler un autre talkgroup de la liste le lie | Oui (*Suivre le talkgroup de la radio*, activé par défaut) |
| Délier depuis la radio | Oui, un appel de groupe vers le TG 9999 |
| Contrôle du RAN | Oui : RAN 1 par défaut (0 à 63) |
| Indicatif de l'appelant à l'écran | Oui, tiré de la base NXDN de RadioID |
| NXDN 9600 (12,5 kHz), trunking, appels de données | Non |

!!! warning "Pas encore testé en l'air"
    Les appels du réseau vers la radio ont été testés ; les appels depuis une radio NXDN n'ont pas encore
    été testés en l'air. Si vous l'essayez, dites-nous comment ça s'est passé dans [Aide](../help.md).

## L'utiliser sur le hotspot { #using-it-on-the-hotspot }

**Choisir le mode**

* Écran : appuyez sur la molette → *Mode : ...* → *NXDN*.
* Page web : *Modes → Mode NXDN* → *Faire de NXDN le mode actif*.
* Console : `mode nxdn`.

**Lier un talkgroup**

* Écran : appuyez sur la molette → *Talkgroups NXDN* : *Favoris*, *Tous les talkgroups*, *Saisir un
  numéro*. *Ajouter aux favoris* garde celui qui est lié ; *Délier* le retire.
* Page web : *Mode NXDN → Talkgroup*.
* Console : `nxdn link 65000`, `nxdn unlink`, `nxdn find <text>`, `nxdn fav`.
* Radio : appelez un autre talkgroup de la liste pour le lier ; le TG 9999 délie.

Le talkgroup enregistré est lié à nouveau à chaque démarrage.

**Réglages** (*Mode NXDN → Réglages NXDN*) : RAN (0 à 63), temps de maintien, niveau TX (0 = le niveau
global), liaison au démarrage, suivre la radio. Console : `nxdn ran 1`, `nxdn follow off`.

## Configurer la radio { #setting-up-the-radio }

**Exemple complet** avec les valeurs par défaut du hotspot :

| Champ | Valeur |
|---|---|
| Type de canal | Conventionnel, numérique NXDN |
| Largeur de bande / débit | 6,25 kHz, NXDN 4800 (pas 9600) |
| Fréquence RX et TX | 434,000 MHz (simplex, sans décalage) |
| RAN | 1 (RX et TX) |
| Appel | appel de groupe vers le talkgroup 65000 (ou le réflecteur que vous voulez) |
| Unit ID | votre NXDN ID obtenu sur [RadioID](https://www.radioid.net/) |
| Puissance | le niveau le plus bas |
| En option | un second groupe 9999 pour délier depuis la radio |

Les logiciels de programmation Kenwood et Icom nomment ces champs différemment. Les noms changent ;
cherchez *conventional channel*, *NXDN*, *6.25 kHz* ou *narrow*, *RAN*, *talk group* et *unit ID*.

Quand vous émettez sur 65000, l'écran du hotspot affiche votre indicatif, *TG 65000* et RX. Si rien ne
s'affiche, vérifiez le RAN : le journal indique *Ignored a frame with another RAN* quand il ne correspond
pas.

## Codeplug prêt { #ready-codeplug }

Il n'y a pas de format de fichier commun pour les radios NXDN : utilisez le tableau ci-dessus. Voir
[Codeplugs prêts](codeplugs.md#other-modes).

## Pour aller plus loin { #go-deeper }

* [NXDN Forum](https://www.nxdn-forum.com/) : le groupement industriel derrière le NXDN, avec les normes
  ouvertes NXDN à télécharger.
* [NXDNClients](https://github.com/g4klx/NXDNClients) de G4KLX : NXDNGateway, la référence pour ce mode.
* [RadioID](https://www.radioid.net/) : les NXDN ID.
* [DVSI](https://www.dvsinc.com/) : le codec AMBE+2.
* Sur ce site : [Réseaux : NXDN](../networks.md#nxdn), [Modes voix](../voice-modes.md).
