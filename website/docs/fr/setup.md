# Première configuration

Le hotspot a besoin de quatre choses : un réseau Wi-Fi, votre indicatif et votre ID DMR, une fréquence, et un réseau
DMR avec son mot de passe. Choisissez la méthode que vous préférez.

=== "Téléphone (réseau de configuration)"

    1. Sans Wi-Fi connu à portée, le hotspot ouvre son propre réseau **`MMDVM-Setup`**
       (mot de passe `mmdvm1234`).
    2. Connectez-vous-y avec votre téléphone : la page de configuration s'ouvre d'elle-même (ou allez sur `http://192.168.4.1`).
    3. Connectez-vous avec **admin / pi-star** et changez aussitôt ce mot de passe
       (*Administration*).
    4. Ajoutez votre Wi-Fi sous *WiFi Config* : jusqu'à 6 réseaux, par exemple celui de la maison et le partage de connexion de votre téléphone.
       Le hotspot les essaie dans l'ordre (emplacement 0 d'abord) et ne rouvre `MMDVM-Setup`
       que si aucun ne répond.

=== "Ordinateur (console USB)"

    Ouvrez n'importe quel terminal série à **115200 bauds** (Arduino Serial Monitor, `screen`, PuTTY,
    `tools/console.py`) et tapez :

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    Rien de secret n'est jamais renvoyé à l'écran : `get password` indique seulement si un mot de passe est défini.

=== "Interface web"

    Une fois le hotspot sur votre Wi-Fi, ouvrez `http://esp32-mmdvm.local` (ou son adresse IP,
    affichée à l'écran) et allez dans *Hotspot Config* et *DMR Mode*.

## Les réglages, un par un

| Réglage | Que saisir |
|---|---|
| Indicatif | Votre indicatif officiel |
| ID DMR | Votre ID à 7 chiffres sur [radioid.net](https://radioid.net) |
| ESSID | `0` pour aucun, ou `1`–`99` : le réseau voit `ID × 100 + ESSID` (9 chiffres). Utilisez un ESSID différent pour chaque hotspot que vous possédez. |
| Fréquence RX / TX | En Hz, par exemple `433050000`. Un hotspot simplex utilise la même valeur pour les deux. Utilisez une fréquence de hotspot autorisée dans votre pays, éloignée des entrées de relais et des satellites. |
| Color code | Généralement `1`. Doit correspondre au canal de votre radio. |
| Serveur | Un master de votre réseau : voir [Réseaux](networks.md) |
| Mot de passe | BrandMeister et TGIF : votre **mot de passe de hotspot** personnel de leur page self-care. Autres réseaux : le mot de passe public, renseigné pour vous sur la page web. |

## La radio

Programmez un canal sur votre radio avec : la même fréquence (simplex), le même color code,
le **time slot 2**, et un contact pour le talkgroup voulu (par exemple TG 91, mondial). Ajoutez un
contact en appel privé **4000** si vous voulez aussi libérer les talkgroups depuis la radio. Avec cette
édition, vous pouvez aussi le faire depuis le hotspot : voir [Talkgroups](talkgroups.md).

## L'écran est à l'envers

Les boîtiers commerciaux montent l'écran dans un sens ou dans l'autre. Retournez-le depuis le menu de la molette
(*Rotate screen*), avec `set flip 1` sur la console ou *Rotate screen 180°* sur le tableau de bord web. Le changement est immédiat et persiste après un redémarrage.

## Langue de l'écran et version

Tant que vous n'avez pas choisi de langue (menu de la molette → *Language*, ou `set lang` sur la
console), l'écran utilise la langue du navigateur avec lequel vous avez fait la première
configuration. La version du firmware s'affiche en grand à chaque démarrage du hotspot ; les autres
endroits où la trouver sont dans [Mise à jour](update.md#quelle-version-ai-je).
