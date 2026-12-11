# Construire le vôtre

!!! tip "Demandé par les utilisateurs"
    Cette page a été écrite à la demande d'utilisateurs qui voulaient construire le hotspot eux-mêmes.

Le hotspot, ce sont deux cartes qui dialoguent par une liaison série : un **ESP32-S3 avec écran couleur**
qui fait tourner ce firmware (Wi-Fi, réseau, écran, page web) et un **modem MMDVM_HS** qui s'occupe de la
partie radio (le même modem que les hotspots Pi-Star). Vous pouvez les acheter séparément et les relier
avec huit fils, ou acheter le hotspot de poche tout prêt, qui contient déjà les deux.

## Comment ça marche

![Fonctionnement du hotspot : radio, modem, ESP32-S3, Wi-Fi et réseau DMR](../assets/diagrams/architecture.svg)

Le rôle de chaque élément :

| Élément | Rôle |
|---|---|
| **Radio DMR** | Votre portatif ou mobile, programmé avec la fréquence, le color code, le slot et le talkgroup du hotspot ([Configuration](setup.md)). |
| **Modem MMDVM_HS** | Reçoit et émet en DMR sur UHF à très faible puissance (quelques milliwatts, pour la même pièce ou la même maison). Son STM32 fait tourner le firmware libre MMDVM_HS de CA6JAU et convertit la RF en trames DMR et inversement. |
| **ESP32-S3** | Fait tourner ce firmware : dialogue avec le modem par la liaison série, se connecte au réseau DMR en Wi-Fi, achemine les trames voix dans les deux sens, dessine l'écran et sert la page web. |
| **Écran et molette** | Affichent qui parle, l'état du réseau et le menu ; la molette pilote tout sans téléphone ([Écrans](screens.md)). |
| **Batterie** | Facultative. La T-Display-S3 la recharge par USB et mesure sa tension ([Alimentation](power.md)). |
| **Réseau DMR** | Le hotspot se connecte comme n'importe quel relais Homebrew ([Réseaux](networks.md)). |

Un appel, étape par étape : vous appuyez sur le PTT de la radio → le modem reçoit la RF et transmet des
trames DMR à l'ESP32 → l'ESP32 les envoie au réseau par internet → le réseau les diffuse à tous ceux
du talkgroup. Les appels venant du réseau suivent le même chemin en sens inverse et sortent du modem
vers votre radio.

## Option 1 : le hotspot de poche tout prêt

Un hotspot de poche avec écran couleur 1,9", molette et batterie se vend en ligne, généralement sous le
nom « ESP32 MMDVM hotspot 1.9 inch LCD ». À l'intérieur, c'est la même conception que l'option 2 : un
module ESP32-S3 avec le brochage de la LilyGO T-Display-S3 (marqué « JumboSPOT ESP32 V1.0 ») et un modem
MMDVM_HS simplex. Ce firmware fonctionne dessus : installez-le depuis la page [Installation](install.md).

!!! warning
    Ces appareils sont vendus par des tiers avec une copie modifiée du firmware de PD2EMC et PD8JO, sans
    l'autorisation des auteurs (voir [Crédits](credits.md)). Ce projet ne vend rien et n'a aucun lien
    avec ces vendeurs. Si vous le pouvez, construisez le vôtre.

!!! info "Épuisé (décembre 2026)"
    L'annonce habituelle de ce modèle sur AliExpress est épuisée : les liens que vous trouverez peuvent ne plus fonctionner. Beaucoup d'appareils tournent déjà avec ce firmware, et la communauté a demandé au vendeur de le remettre en vente. En attendant, construisez le vôtre (option 2) ou utilisez les cartes ouvertes de ce projet ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    Il était vendu par [Selected Tool Store sur AliExpress](https://a.aliexpress.com/_Evji2mA). C'est un très bon appareil : si vous en voulez un, contactez la boutique et demandez-lui de le remettre en vente. Le firmware est gratuit et s'installe depuis le navigateur en quelques minutes. C'est un projet communautaire : nous cherchons l'amour du radioamateurisme, pas le profit.

## Option 2 : le construire à partir de composants

### Liste d'achats

| Qté | Composant | Ce qu'il faut chercher | Exemple |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | La version **LCD 1,9" simple** (ni AMOLED, ni Touch, ni Long). ESP32-S3 avec 16 Mo de flash et 8 Mo de PSRAM. Commandez-la **avec les broches soudées** si vous ne soudez pas. | [Boutique LILYGO sur AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **Modem MMDVM_HS, simplex** | « MMDVM jumbospot simplex », « MMDVM_HS_Hat » pour Raspberry Pi, **UHF** (430–440 MHz). Une seule puce ADF7021. La carte seule ou le kit avec antenne ; inutile de prendre le Raspberry Pi, l'OLED ou le boîtier. Les cartes duplex (deux puces) ne sont pas encore prises en charge. | [Carte](https://www.aliexpress.com/item/4000970674794.html), [kit avec antenne](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **Antenne UHF** | Petite antenne SMA pour 430–440 MHz. Généralement fournie avec le modem. | |
| 1 | **Encodeur rotatif avec bouton-poussoir** | EC11, 5 broches (A, B, C et deux pour le bouton). Facultatif mais recommandé : sans lui, vous utilisez les deux boutons de la T-Display-S3. | [EC11 nu](https://www.aliexpress.us/item/3256805559743740.html), [module EC11](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Batterie Li-ion/LiPo** | Facultative. 3,7 V monocellule avec fiche **JST 1.25 mm** 2 broches (le connecteur de la T-Display-S3) ; 500 à 1500 mAh suffisent largement. **Vérifiez la polarité** par rapport à la carte avant de brancher : les batteries bon marché l'ont souvent inversée. | [Rechercher sur AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Fils de liaison** | Fils Dupont femelle-femelle, ou fil fin si vous soudez. | |

Les liens sont des exemples, pas des recommandations de vendeur : les annonces changent souvent, vérifiez
donc la description et les photos avant d'acheter. Comptez en général environ 25 USD pour la
T-Display-S3 et 10 à 15 USD pour le modem.

### Câblage

Le modem a un connecteur Raspberry Pi de 40 broches. Seules six sont utilisées. La broche 1 est celle à
la pastille carrée (ou marquée « 1 ») ; les broches impaires sont sur une rangée, les paires sur l'autre.

![Câblage de la T-Display-S3 vers le modem MMDVM_HS et l'encodeur rotatif](../assets/diagrams/wiring.svg)

| T-Display-S3 | Va vers | Remarques |
|---|---|---|
| GPIO 43 | broche 8 du modem | L'ESP32 émet, le modem reçoit (115200 bauds) |
| GPIO 44 | broche 10 du modem | Le modem émet, l'ESP32 reçoit |
| GPIO 17 | broche 38 du modem | BOOT0 du modem : sert uniquement à mettre à jour le firmware du modem depuis la page web |
| GPIO 18 | broche 40 du modem | RESET du modem : le hotspot réinitialise le modem à chaque démarrage |
| 3V3 | broche 1 du modem | Alimente le modem (il consomme bien moins de 100 mA) |
| GND | broche 6 du modem | Masse commune |
| GPIO 2 | encodeur A | Le firmware active les pull-ups internes, pas besoin de résistances |
| GPIO 1 | encodeur B | Si la molette tourne à l'envers, inversez A et B |
| GPIO 0 | bouton de l'encodeur | L'autre broche du bouton va à GND. Même broche que le bouton BOOT |
| GND | encodeur C | Broche commune, celle du milieu des trois |

!!! note
    GPIO 0 est aussi le bouton BOOT. Si la molette est enfoncée au moment où la carte s'allume, l'ESP32
    démarre en mode téléchargement au lieu du hotspot ; relâchez-la simplement et appuyez sur RESET.

Ce sont les valeurs par défaut du firmware et les mêmes broches que le hotspot tout prêt. Si vous câblez
autrement, modifiez-les dans la page web sous **Settings → Hardware Settings**.

### Assemblage

1. **Câblez et testez avant de fermer quoi que ce soit.** Branchez la T-Display-S3 à l'ordinateur en USB-C.
2. **Installez le firmware** avec l'[installateur en ligne](web-installer.md) (choisissez la version TFT 1,9" / LilyGO).
3. **Connectez-le au Wi-Fi** et réglez votre indicatif et votre DMR ID ([Configuration](setup.md)).
4. **Vérifiez le modem.** L'écran d'état ne doit pas afficher **NO MODEM** ; dans la page web, le
   firmware du modem apparaît comme `MMDVM_HS_Hat-v1.x.x`. S'il affiche NO MODEM, vérifiez d'abord les
   broches 8 et 10 (TX et RX sont croisés : le TX de l'ESP32 va au RX du modem).
5. **Vissez l'antenne avant toute émission.** Émettre sans antenne peut endommager le modem.
6. **Programmez votre radio** avec la fréquence, le color code et le slot affichés sur l'écran
   **Radio setup** du hotspot, puis faites un appel d'essai sur le TG 91 ou un talkgroup écho (parrot).
7. **Refermez le tout.** Un petit boîtier de projet ou un boîtier imprimé en 3D convient ; gardez
   l'antenne hors de tout boîtier métallique.

!!! warning "Licence et fréquences"
    C'est un équipement radioamateur : il faut une licence de radioamateur pour émettre, et la fréquence
    doit se trouver dans la bande amateur de votre pays et dans son plan de bande pour les hotspots en
    phonie numérique. Le firmware est gratuit pour les radioamateurs licenciés, pour un usage non
    commercial uniquement (voir [Crédits](credits.md)).

## La carte CE Lite (la moins chère)

Une carte simple de 98 x 74 mm, uniquement en composants traversants (un fer à souder ordinaire suffit),
qui reçoit trois modules tout faits : un ESP32-S3-DevKitC-1 N16R8, le même modem MMDVM_HS et un écran SPI
1,9" à 8 broches avec la même dalle que la T-Display-S3. Comptez environ 24 à 45 US$ par hotspot,
surtout le modem et le DevKit, sans batterie (alimentation USB). Dans l'installateur, choisissez
**CE Lite**. Fichiers, liste des pièces et montage : [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). C'est encore un
projet : aucune carte n'a été fabriquée. Page complète, avec photos, boîtier et vidéo : [CE Lite](ce-lite.md).

## La CE Max (écran tactile de 4")

Une version de bureau sans aucune carte à fabriquer : YD-ESP32-S3 N16R8, un écran SPI de 4" (480 x 320)
tactile et le modem MMDVM_HS, reliés par des fils dupont dans un boîtier imprimé en 3D. Environ 40 à 60 US$.
Dans l'installateur, choisissez **CE Max (4" touch)**. C'est encore un projet : personne n'en a monté. Page complète : [CE Max](ce-max.md).

## Autres cartes

Le firmware tourne aussi sur la carte ETH-Elite ESP32-S3, avec OLED et port Ethernet en option (version
`eth-elite`). Tous les GPIO des deux cartes sont dans
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
Vous l'avez construit sur une autre carte ? Ouvrez une issue avec les détails pour qu'elle soit ajoutée
([Contribuer](contributing.md)).
