# Journal des modifications

Les numéros de version suivent la date du firmware d'origine (`YYYYMMDD`) ; les versions de cette édition sont
étiquetées `vYYYY.MM.DD` sur GitHub.

## Community Edition, v2026.12.07.3 (décembre 2026) : première version officielle

- **Nouveau, à la demande des utilisateurs :** votre propre écran de démarrage depuis l'interface web (*Paramètres → Paramètres matériels → Écran de démarrage*) : une image ou votre indicatif, avec aperçu en direct ; la version et les crédits restent en bas. Voir [Écrans](screens.md).
- La langue de l'écran suit la langue du navigateur utilisé pour la première configuration, jusqu'à ce que vous en choisissiez une au bouton ou à la console.
- **Nouveau, à la demande des utilisateurs :** *Menu → Talkgroups* atteint n'importe quel talkgroup : vos favoris, tous les talkgroups BrandMeister par région (la liste officielle, téléchargée par le hotspot) ou tapez un numéro à l'écran. Voir [Talkgroups](talkgroups.md).
- **Nouveau, à la demande des utilisateurs :** mode appel privé. Tapez un indicatif ou un DMR ID à l'écran (recherché sur radioid.net) et ce que vous dites à la radio part vers cette station en appel privé, jusqu'à l'annulation ou après 10 minutes sans appel. Aussi `private <indicatif>` sur la console série. Pas encore testé sur l'air.
- La version est facile à trouver pour signaler un bug : en grand au démarrage, en bas des menus, dans *Menu → Crédits*, en pied de la page web et avec la commande `version` de la console.
- **Correction :** l'écran pouvait devenir noir au hasard alors que le hotspot fonctionnait. Le hotspot rafraîchit maintenant l'écran toutes les quelques secondes et après chaque appel, et le premier tour de bouton après une minute sans y toucher redémarre l'écran.
- *Menu → Crédits* : qui a fait le firmware, et l'hommage à Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (décembre 2026)

- **Nouveau, à la demande des utilisateurs :** l'écran en six langues. *Menu → Language* passe entre anglais, espagnol, portugais, italien, français et japonais (lettres accentuées et caractères japonais dessinés à l'écran) et garde le choix ; aussi `set lang` sur la console série. Fonctionnement : [Écrans](screens.md).
- Le modem répond après tout redémarrage : le hotspot réinitialise maintenant le modem par sa broche RESET à chaque démarrage. Avant, un redémarrage du seul ESP32 (mise à jour, redémarrage depuis le bouton) pouvait laisser le modem muet jusqu'à une coupure d'alimentation.
- **Nouveau, à la demande des utilisateurs :** la page [Construire le vôtre](hardware.md), avec le fonctionnement du hotspot, le schéma de câblage et la liste d'achats.

## Community Edition, v2026.12.07.1 (décembre 2026)

- **Nouveau, à la demande des utilisateurs :** rejoindre un nouveau réseau Wi-Fi avec le seul bouton.
  *Wi-Fi networks → Search for networks...* liste les réseaux à portée ; appuyez sur l'un d'eux,
  tapez le mot de passe sur le clavier à l'écran et le hotspot se connecte et l'enregistre dans un
  emplacement libre. Avec un mauvais mot de passe le clavier revient avec ce que vous avez tapé.
  Fonctionnement : [Écrans](screens.md).
- L'écran s'allume dès la première mise sous tension : après un démarrage à froid le panneau ratait
  parfois sa configuration et restait noir jusqu'à éteindre et rallumer le hotspot. Le panneau est
  maintenant configuré de nouveau quelques secondes après l'allumage, au premier tour ou appui du
  bouton et à chaque réveil de l'écran.

## Community Edition, v2026.12.06.9 (décembre 2026)

- Tourner le bouton fonctionne sur tous les hotspots : le profil de la carte n'avait pas les broches du bouton, donc l'enregistrement des réglages gardait « aucun » et le bouton ne faisait que cliquer. Les broches de la carte commerciale (A = GPIO 2, B = GPIO 1) sont maintenant la valeur par défaut, et les hotspots qui avaient enregistré « aucun » sont corrigés au démarrage.

## Community Edition, v2026.12.06.8 (décembre 2026)

- Audio propre sur la radio : le modem émettait avec presque le double de la déviation normale (niveau TX 255 au lieu de 128), donc les radios décodaient mal le hotspot, avec un son haché et sans afficher qui parle. Le niveau TX des réglages du modem (128 par défaut, comme le firmware d'usine) est maintenant utilisé.

## Community Edition, v2026.12.06.7 (décembre 2026)

- De nouveau à jour avec le firmware d'origine : le nouvel assistant de configuration (indicatif, recherche du DMR ID, lieu et fuseau horaire sur une seule page), une liste de fuseaux horaires dans les réglages de l'heure avec l'heure d'été automatique, la page des appels récents avec des lignes plus grandes et le prénom de l'appelant, et la correction des listes d'appels contenant des caractères de contrôle.
- Les textes de l'assistant de configuration sont traduits dans les six langues.

## Community Edition, v2026.12.06.6 (décembre 2026)

- La luminosité choisie dans le tableau de bord web est aussi enregistrée (avant, seulement depuis le bouton rotatif).
- Nouvelle page [Vidéos](videos.md) : nouveautés et une courte vidéo par fonction.
- Toutes les vidéos (nouveautés, tutoriel complet et les huit clips) sont désormais commentées en anglais, espagnol, portugais, italien, français et japonais, avec des sous-titres dans la même langue. Le README montre les écrans et l'interface web.

## Community Edition, v2026.12.06.5 (décembre 2026)

- Le hotspot ne se fige plus lorsqu'il est branché sur un ordinateur sans terminal ouvert (il quittait le réseau et BrandMeister jusqu'à l'ouverture du port série). Le journal sur le port USB saute désormais des lignes au lieu d'attendre.
- Page web du firmware : l'état de la mise à jour est aussi traduit.

## Community Edition, v2026.12.06.4 (décembre 2026)

**Correction**

- *No modem* depuis la mise à jour de la molette (v2026.12.06.2 et v2026.12.06.3) : la correction de
  l'écran noir empêchait la ligne de réveil du modem de démarrer, et le côté radio ne fonctionnait pas.
  Mettez à jour vers cette version.
- La page de mise à jour ne coupe plus la note sur l'autre slot.

## Community Edition, v2026.12.06.3 (décembre 2026)

**Écran (menu de la molette)**

- *Link TG n (callsign)* : pendant qu'une station parle sur un talkgroup auquel vous n'êtes pas lié, un
  appui le lie.
- *Wi-Fi networks* : signal de chaque réseau enregistré, appuyez pour basculer.
- *Today* : appels, temps d'antenne, appel le plus long et talkgroups les plus actifs depuis minuit.
- *Radio setup* : fréquence, color code, time slot et ID en gros caractères.
- *Firmware update* : cherche la dernière version et l'installe.
- La luminosité est enregistrée ; *Battery saver* atténue l'écran sur batterie.

**Mise à jour**

- Mise à jour en ligne depuis le hotspot (molette, page web *Firmware*, commande `update` de la console),
  avec contrôle de la carte et progression à l'écran. Chaque build porte sa version.

**Batterie**

- Estimation du temps restant sur batterie ; avertissements à 15 % et 5 % (écran, journal, MQTT).

**Interface web**

- En anglais, espagnol, portugais, italien, français et japonais : sélecteur en haut à droite, ou langue
  du navigateur.

**Configuration**

- Improv Wi-Fi par USB : l'installateur en ligne demande le Wi-Fi juste après l'écriture.

**Console**

- `today`, `update [check|install]`, `wifi use <slot>` ; la liste Wi-Fi est masquée en mode confidentialité.

## Community Edition, mise à jour de la molette (décembre 2026)

**Écran**

- Tout fonctionne avec la seule molette (le hotspot de poche n'a pas d'autre bouton) : tourner change
  de page, appuyer ouvre le menu, maintenir revient en arrière.
- Menu : Talkgroups, Disconnect TG, Web page QR code, Brightness, Screen off, Screen timeout,
  Rotate screen, Send CW ID, Restart. Il défile et retient le dernier élément.
- QR code avec l'adresse du tableau de bord : plus d'IP à saisir sur le téléphone.
- Des points en bas montrent la page où vous êtes.
- Correctif : l'écran restait noir après un démarrage à froid jusqu'au cycle d'alimentation suivant
  (la broche d'alimentation de l'afficheur restait flottante tant que la série de réveil du modem
  n'avait pas démarré).
- Tableau de bord web : l'écran en direct reçoit un bouton *hold* (retour) ; console `screen hold`.

## Community Edition, première version (décembre 2026)

Basée sur le firmware d'origine `20261206_ESP32_BETA`.

**Réseaux**

- Tous les réseaux Homebrew : BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  avec port et mot de passe public pour chaque réseau.
- Options RPTO, master de secours, adresse du master résolue une seule fois par connexion (pas de requête DNS par paquet
  de voix), paquets provenant d'autres adresses ignorés.
- Refus de connexion expliqués à chaque étape ; temps d'aller-retour du ping.

**Talkgroups**

- Lier et libérer des talkgroups depuis le hotspot (écran, web, console).
- Favoris, écran TALKGROUPS, catalogue BrandMeister par pays.
- Un seul talkgroup à la fois.

**Audio**

- Audio réseau cadencé par la file d'attente du modem (GET_STATUS), un seul flux réseau à la fois.

**Système**

- Console série avec `status`, `diag`, `stats`, Wi-Fi et paramètres.
- Profils d'alimentation.
- SQLite uniquement sur les cartes avec carte SD (−390 Ko sur la carte TFT).
- Le mot de passe réseau enregistré n'est plus envoyé au navigateur.
- Les réglages d'heure de la page web sont utilisés par le NTP.

**Outils et projet**

- Flashage vers app1 et changement d'emplacement de démarrage, captures d'écran par USB, tests sur l'hôte, CI, ce site.
