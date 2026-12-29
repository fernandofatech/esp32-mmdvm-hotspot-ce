# Console série

Connectez le hotspot par USB et ouvrez n'importe quel terminal série à **115200 bauds**. Tapez `help`. La console
n'exige aucun mot de passe : l'accès physique au port USB vaut autorisation. Les secrets ne sont jamais affichés.

```bash
# Linux / macOS, no extra software
screen /dev/ttyACM0 115200          # macOS: /dev/cu.usbmodem*
# or the helper from this repository (sends commands and prints the answers)
pip install pyserial
python3 tools/console.py status diag
```

## Commandes

| Commande | Ce qu'elle fait |
|---|---|
| `help` | Liste des commandes |
| `version` | La version Community Edition de ce firmware (à indiquer dans un rapport de bug) |
| `status` | Une ligne de JSON : firmware, mémoire, Wi-Fi, réseau, fréquences, batterie |
| `stats` | Compteurs réseau et audio en JSON (voir [Diagnostics](diagnostics.md)) |
| `telemetry` · `telemetry send` | Affiche exactement ce que le ping anonyme envoie et le dernier résultat ; `send` l'envoie tout de suite. `set telemetry 0` le coupe, `set map 1` montre votre indicatif sur la carte ([Télémétrie et vie privée](privacy.md)) |
| `diag` | Contrôle lisible : Wi-Fi, DNS, master, latence, audio, modem, mémoire |
| `jitter` · `jitter result` | Test de ping de 30 s vers le master DMR : latence, gigue, pings perdus et un verdict ([Diagnostic](diagnostics.md)) |
| `support` | Le fichier d'assistance pour les rapports de bug, sans aucun secret ([Diagnostic](diagnostics.md)) |
| `aprs` · `aprs now` | Rapport de position APRS-IS : état et dernier résultat, ou en envoyer un maintenant ([Réseaux](networks.md)) |
| `log on` / `log off` | Afficher ou masquer le journal en direct sur ce port |
| `logs [n]` | Les *n* dernières lignes du journal (40 par défaut) |
| `wifi list` | Réseaux enregistrés (sans mots de passe) ; `*` marque celui en cours d'utilisation |
| `wifi use <slot>` | Se connecter tout de suite au réseau enregistré dans cet emplacement |
| `wifi scan` | Réseaux à portée, avec signal et canal |
| `wifi add <ssid> [password]` | Enregistrer un réseau dans le premier emplacement libre. Mettez les noms contenant des espaces entre guillemets |
| `wifi del <slot>` | Effacer l'emplacement 0–5 |
| `get <key>` / `set <key> <value>` | Lire ou modifier un paramètre (enregistré immédiatement) |
| `reconnect` | Se reconnecter au réseau DMR |
| `tg <number>` | Lier un talkgroup |
| `private <call>` · `private <id>` · `private off` | Mode appel privé : les appels de votre radio vont à cette station ([Talkgroups](talkgroups.md)) |
| `bm static` | Talkgroups statiques (et dynamiques) du hotspot sur BrandMeister ou TGIF ([gestionnaire BrandMeister](talkgroups.md#bm-manager)) |
| `bm add <tg> [slot]` · `bm del <tg> [slot]` | Ajoute ou retire un talkgroup statique (slot 2 par défaut) |
| `bm drop` | Coupe les talkgroups dynamiques par l'API BrandMeister |
| `unlink` | Libérer les talkgroups dynamiques (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoris |
| `profile [list]` | Profils enregistrés (réseau, serveur, fréquences, talkgroup) ; `*` marque le profil actif. Mots de passe seulement *set* / *not set* ([Réseaux](networks.md#profils)) |
| `profile save <n> [nom]` | Enregistre les réglages réseau et radio actuels comme profil 1–5 |
| `profile load <n>` | Applique le profil *n*, l'enregistre comme réglages actuels et se reconnecte (sans redémarrage) |
| `profile rename <n> <nom>` · `profile del <n>` | Renomme ou supprime un profil |
| `hose [all\|country]` | Talkgroups BrandMeister actifs en ce moment (la page BM DIRECT), appels en cours d'abord ; `all` / `country` changent le filtre. Se connecte au flux environ 15 s ([Écrans](screens.md#bm-live)) |
| `power [performance\|balanced\|saver]` | Profil d'alimentation |
| `today` | Appels du jour, temps d'antenne et talkgroups les plus actifs, en JSON |
| `mode [dmr\|ysf\|dstar\|m17\|p25\|nxdn\|off]` | Affiche ou change le mode voix actif (sans redémarrage), avec les compteurs du modem |
| `ysf [link <n\|nom\|hôte:port>\|unlink\|find <texte>\|fav [<n>]]` | YSF : réflecteur, état de la liaison, derniers appelants et paquets reçus/envoyés ; lier, délier, chercher dans la liste, favoris ([Réseaux](networks.md#ysf-system-fusion)) |
| `dstar [link <réfl> <module>\|unlink\|find <texte>\|fav [<réfl> <module>]\|module <A-Z>]` | D-Star : réflecteur, état de la liaison, compteurs et derniers appelants ; lier (`dstar link XLX123 B`), délier, chercher dans la liste, favoris, module de ce hotspot ([Réseaux](networks.md#d-star)) |
| `m17 [link <réfl> <module>\|host <réfl> <hôte> [port] <module>\|unlink\|parrot\|find <texte>\|suffix <lettre>\|txl <n>]` | M17 : réflecteur, état de la liaison, compteurs et derniers appelants ; lier (`m17 link M17-XOR C`), lier un réflecteur absent de la liste, délier, test perroquet, chercher dans la liste, suffixe du hotspot, niveau TX ([M17](m17.md)) |
| `p25` / `nxdn [link <tg> [hôte:port]\|unlink\|find <texte>\|fav [<tg>]\|follow on\|off]` | P25 / NXDN : talkgroup, état de la liaison, derniers appelants et paquets reçus/envoyés ; lier, délier, chercher dans la liste, favoris, suivre la radio. `p25 nac <hex>` et `nxdn ran <n>` règlent le code d'accès de votre radio ([Réseaux](networks.md#p25)) |
| `update [check\|install]` | Mise à jour en ligne : état, interroger GitHub, installer la dernière version ([Mise à jour](update.md)) |
| `txtest` | Émission de test de 2 s (votre ID vers TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Parcourir les pages d'écran comme la molette : tourner à droite, tourner à gauche, appuyer, maintenir |
| `screenshot` | L'écran en RGB565 base64 (`tools/screenshot.py` produit un PNG) |
| `demo [0-3]` | Afficher un exemple d'appel à l'écran (stations fictives), pour les photos |
| `bootlogo reset` | Supprimer votre écran de démarrage et revenir à celui par défaut ([Écrans](screens.md#ecran-de-demarrage-personnalise)) |
| `calib` | Décalages RX et TX et BER du dernier appel de votre radio ([Calibrate](screens.md#calibrate)) |
| `reboot` | Redémarrer |
| `about` | Projet, auteurs et licence |

### Clés pour `get` et `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (puissance RF 0–255), `server`, `server2`, `port`,
`password` (écriture seule), `options`, `single` (0/1), `flip` (0/1), `batcal` ([calibration de la batterie](power.md)), `lang` (en, es, pt, it, fr, ja, nl, zh), `lat`, `lon`, `location`,
`description`, `url`, et `privacy` (0/1 : l'écran affiche un indicatif, un nom de Wi-Fi et des
adresses d'exemple, et uniquement les appels de `demo`, jusqu'au prochain redémarrage). Mettez entre guillemets les valeurs
contenant des espaces : `set location "My Town"`.

`bmkey` et `tgifkey` sont les clés API du [gestionnaire BrandMeister et TGIF](talkgroups.md#bm-manager) :
`set bmkey <clé>` répond seulement *saved*, `get bmkey` dit *set* ou *not set* et `set bmkey -` la supprime.

Les réglages radio (`rx`, `tx`, `cc`, `power`) s'appliquent après `reboot` ; les réglages réseau après `reconnect`.

`rxoffset` et `txoffset` (correction de fréquence en Hz, de -100000 à 100000) partent tout de
suite vers le modem, entre deux émissions, sans redémarrage. `caltx` (0/1, 1 par défaut) : sur
l'écran *Calibrer*, le décalage TX suit le décalage RX. `rfcmd` (0/1, 0 par défaut) : [commandes à
distance depuis votre radio](talkgroups.md#remote-commands). `tot` (secondes, de 0 à 3600, 180 par défaut, 0 = désactivé) : [durée maximale
d'émission](talkgroups.md#tot) des appels de votre radio, dans tous les modes, appliquée tout de suite.

## Lignes exploitables par machine

Les lignes qui commencent par `@` sont du JSON (`@status {...}`, `@stats {...}`), faciles à analyser depuis des scripts.
`tools/console.py --json stats` n'affiche que celles-ci.

## Captures d'écran

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
