# Journal des modifications

Les numéros de version suivent la date du firmware d'origine (`YYYYMMDD`) ; les versions de cette édition sont
étiquetées `vYYYY.MM.DD` sur GitHub.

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
