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
| `diag` | Contrôle lisible : Wi-Fi, DNS, master, latence, audio, modem, mémoire |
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
| `unlink` | Libérer les talkgroups dynamiques (4000) |
| `fav [list\|add <tg> [name]\|del <tg>]` | Talkgroups favoris |
| `power [performance\|balanced\|saver]` | Profil d'alimentation |
| `today` | Appels du jour, temps d'antenne et talkgroups les plus actifs, en JSON |
| `update [check\|install]` | Mise à jour en ligne : état, interroger GitHub, installer la dernière version ([Mise à jour](update.md)) |
| `txtest` | Émission de test de 2 s (votre ID vers TG 9, TS2) |
| `screen next\|prev\|push\|hold` | Parcourir les pages d'écran comme la molette : tourner à droite, tourner à gauche, appuyer, maintenir |
| `screenshot` | L'écran en RGB565 base64 (`tools/screenshot.py` produit un PNG) |
| `demo [0-3]` | Afficher un exemple d'appel à l'écran (stations fictives), pour les photos |
| `bootlogo reset` | Supprimer votre écran de démarrage et revenir à celui par défaut ([Écrans](screens.md#ecran-de-demarrage-personnalise)) |
| `reboot` | Redémarrer |
| `about` | Projet, auteurs et licence |

### Clés pour `get` et `set`

`callsign`, `id`, `essid`, `rx`, `tx`, `cc`, `power` (puissance RF 0–255), `server`, `server2`, `port`,
`password` (écriture seule), `options`, `single` (0/1), `flip` (0/1), `lang` (en, es, pt, it, fr, ja), `lat`, `lon`, `location`,
`description`, `url`, et `privacy` (0/1 : l'écran affiche un indicatif, un nom de Wi-Fi et des
adresses d'exemple, et uniquement les appels de `demo`, jusqu'au prochain redémarrage). Mettez entre guillemets les valeurs
contenant des espaces : `set location "My Town"`.

Les réglages radio (`rx`, `tx`, `cc`, `power`) s'appliquent après `reboot` ; les réglages réseau après `reconnect`.

## Lignes exploitables par machine

Les lignes qui commencent par `@` sont du JSON (`@status {...}`, `@stats {...}`), faciles à analyser depuis des scripts.
`tools/console.py --json stats` n'affiche que celles-ci.

## Captures d'écran

```bash
python3 tools/screenshot.py screen.png          # current screen
python3 tools/screenshot.py --all shots/        # every page
```
