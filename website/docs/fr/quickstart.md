# Premiers pas

D'un hotspot neuf à votre premier appel, pas à pas. Comptez environ 20 minutes. Chaque étape renvoie à la
page qui donne tous les détails, au cas où vous en auriez besoin.

## Ce qu'il vous faut

* Le hotspot : un ESP32 avec une carte MMDVM_HS et un écran (voir [Construire le vôtre](hardware.md)), ou un
  hotspot de poche tout prêt.
* Une **radio numérique** sur la bande des 70 cm : DMR (la plupart des portatifs bon marché), Yaesu C4FM,
  D-Star, P25 ou NXDN.
* Une **licence de radioamateur** et votre indicatif. Un hotspot émet, la licence est donc obligatoire.
* Un **DMR ID** pour le DMR, le P25 et le NXDN : gratuit sur [RadioID.net](https://radioid.net). Il peut
  mettre un jour à arriver. YSF, FCS et D-Star n'ont besoin que de votre indicatif.
* Un ordinateur avec Chrome ou Edge (pour l'installation), et un réseau Wi-Fi (celui de la maison ou de
  votre téléphone).

## 1. Installer le firmware

Branchez le hotspot à l'ordinateur avec un câble USB et ouvrez
l'[installateur en ligne](web-installer.md). Choisissez le firmware, appuyez sur **Install** et attendez
environ une minute. Rien à télécharger ni à compiler.

Autres méthodes (ligne de commande, garder le firmware d'usine) : [Installation](install.md).

## 2. Le connecter au Wi-Fi

Quand aucun réseau connu n'est à portée, le hotspot ouvre son propre Wi-Fi, **`MMDVM-Setup`** (mot de
passe `mmdvm1234`). Connectez-vous-y avec votre téléphone : la page de configuration s'ouvre toute seule.
Identifiez-vous avec **admin / pi-star**, **changez ce mot de passe tout de suite**, puis ajoutez votre
Wi-Fi dans *WiFi Config*. Vous pouvez garder jusqu'à 6 réseaux, par exemple celui de la maison et le
partage de connexion de votre téléphone.

L'installateur en ligne peut aussi envoyer le Wi-Fi et les autres réglages juste après l'installation :
voir [Première configuration](setup.md).

## 3. Votre indicatif, votre ID et la fréquence

Sur la page web du hotspot (`http://esp32-mmdvm.local`, ou l'adresse IP affichée à l'écran) :

* **Indicatif** et **DMR ID** (*DMR Mode*).
* **Fréquence** : une seule fréquence pour RX et TX (simplex), dans la partie hotspot ou numérique du plan
  de bande des 70 cm de votre pays. Évitez les entrées des relais et la plage de 435 à 438 MHz
  (satellites). Demandez à votre radio-club en cas de doute.
* Le **code couleur 1** convient pour commencer.

## 4. Choisir un réseau

Le DMR est le mode par défaut. Choisissez un master dans *DMR Mode → DMR Network* : le port et le mot de
passe public sont renseignés pour vous.

* **BrandMeister** (le plus grand) : choisissez le master de votre pays et définissez un mot de passe de
  hotspot dans [SelfCare](https://brandmeister.network) (*Hotspot Security*), puis tapez le même mot de
  passe sur le hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** ou un **réflecteur XLX** : voir [Réseaux](networks.md).

Enregistrez. Après le redémarrage, l'écran affiche **CONNECTÉ** et les barres passent au vert.

## 5. Programmer votre radio

Pour le DMR, créez un canal :

| Champ | Valeur |
|---|---|
| Fréquence RX et TX | la fréquence du hotspot (la même pour les deux) |
| Code couleur | 1 (celui du hotspot) |
| Time slot | **2** |
| Contact | TG 91 (mondial) ou le talkgroup de votre pays, en appel de groupe |
| Liste de groupes en réception | les talkgroups que vous voulez entendre |

La plupart des utilisateurs de hotspot ajoutent aussi un contact d'appel privé **9990** (Parrot, le test
d'écho de BrandMeister) et un appel privé **4000** (déconnexion).

Pour les autres modes (C4FM, D-Star, P25, NXDN), voir [Modes voix](voice-modes.md) : chacun a son petit
tableau.

## 6. Faire votre premier appel

1. Choisissez le contact Parrot (appel privé 9990) et passez en émission quelques secondes : dites votre
   indicatif.
2. Relâchez. Un instant plus tard, le réseau vous fait réentendre votre voix. Si vous vous entendez, la
   radio, le hotspot et le réseau fonctionnent tous.
3. Choisissez maintenant un talkgroup et écoutez d'abord. Appuyez sur le PTT, attendez une demi-seconde
   et parlez.

L'écran montre qui parle, le nom et le pays venant de RadioID, et le talkgroup :

![Appel](../assets/screens/tft-call.png){ width="480" }

## 7. Utiliser la molette

Appuyez sur la molette pour ouvrir le menu ; tournez pour vous déplacer ; maintenez-la pour revenir.

* **Talkgroups** : favoris, tous les talkgroups BrandMeister par région, ou tapez un numéro. Lier un
  talkgroup d'ici ne demande aucune programmation de la radio.
* **Déconnecter TG (4000)** : coupe les talkgroups dynamiques, sans composer 4000 sur la radio.
* **Mode** : DMR, YSF, P25, NXDN, D-Star, C4FM > DMR ou arrêt.

Tous les écrans sont dans [Écrans](screens.md).

## Et ensuite

* Essayez un autre mode : [Modes voix](voice-modes.md).
* Gardez vos talkgroups sur BrandMeister : [Talkgroups](talkgroups.md).
* Quelque chose ne marche pas : [Dépannage](troubleshooting.md) et [Aide](help.md).
