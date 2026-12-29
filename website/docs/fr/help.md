# Aide et FAQ

## Où poser vos questions

| Vous voulez | Allez sur |
|---|---|
| Poser une question, partager une astuce | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Signaler un dysfonctionnement | [Nouveau issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Suggérer une fonctionnalité | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Montrer votre réalisation | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Signaler un problème de sécurité | [Avis privé](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Toutes les langues sont les bienvenues. Joindre la sortie de `diag` (console USB, ou **Run diag** dans l'
[installateur en ligne](web-installer.md)) répond à la plupart des questions d'un coup.

Pour un rapport de bug, joignez le fichier d'assistance : **Informations → État du système → Diagnostic → Télécharger le fichier d'assistance** (ou `support` sur la console). Il contient la version, `diag`, `stats`, les réglages et le journal récent, sans aucun mot de passe ([Diagnostic](diagnostics.md)).

## Questions fréquentes

??? question "Quels réseaux DMR sont pris en charge ?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) et réflecteurs XLX :
    tous parlent le même protocole Homebrew. BrandMeister est le plus testé en conditions réelles
    jusqu'ici ; les retours des autres réseaux sont les bienvenus. Voir [Réseaux](networks.md).

??? question "Est-ce le firmware officiel ?"
    Non. C'est une édition communautaire construite sur le travail de PD2EMC et PD8JO, qui n'en
    sont pas responsables. Les problèmes de cette édition vont dans nos issues, pas chez eux.

??? question "Comment ouvrir le tableau de bord sans connaître l'adresse IP ?"
    Appuyez sur la molette → *Web page (QR code)* et visez l'écran avec l'appareil photo du téléphone.
    L'adresse figure aussi sur la page Status (tournez la molette) et sur `http://<hostname>.local/`.

??? question "L'écran est noir à l'allumage"
    Tournez ou appuyez sur la molette : l'écran est peut-être éteint (menu → *Screen off*) ou en veille (*Screen timeout*).
    Les versions antérieures à la mise à jour de la molette pouvaient aussi rester noires après un démarrage
    à froid jusqu'au cycle d'alimentation suivant : mettez le firmware à jour. Si l'écran devient noir
    alors que le hotspot fonctionne, voir [Dépannage](troubleshooting.md) (corrigé dans la
    v2026.12.07.3).

??? question "Comment mettre à jour le firmware ?"
    Depuis le hotspot lui-même, sans ordinateur : appuyez sur la molette → *Firmware update*, ou la page
    web *Firmware*, ou `update install` sur la console. Voir [Mise à jour](update.md).

??? question "La page web peut-elle être dans ma langue ?"
    Oui : anglais, espagnol, portugais, italien, français, japonais, néerlandais et chinois simplifié. Utilisez le sélecteur en haut à
    droite de chaque page ; par défaut, elle suit la langue du navigateur.

??? question "Comment passer de mon Wi-Fi maison à mon téléphone ?"
    Enregistrez les deux (page web *WiFi Config*, console `wifi add` ou l'installateur). Dans la rue, le
    hotspot trouve tout seul celui qui est à portée ; pour en forcer un, appuyez sur la molette →
    *Wi-Fi networks* et appuyez sur le réseau.

??? question "Fonctionnera-t-il avec ma radio ?"
    Avec toute radio DMR (Tier II). Programmez un canal simplex avec la fréquence du hotspot, le
    même color code et le **time slot 2**.

??? question "Simplex ou duplex ? Quel time slot ?"
    Les cartes prises en charge sont simplex (MMDVM_HS avec un ADF7021), donc le hotspot travaille
    sur le time slot 2.

??? question "Et D-Star, YSF, P25 et NXDN ?"
    YSF (System Fusion), D-Star, P25 et NXDN fonctionnent : choisissez-en un comme mode actif sur
    l'écran, la page web ou la console, puis un réflecteur ou un talkgroup (voir
    [YSF](networks.md#ysf-system-fusion), [D-Star](networks.md#d-star), [P25](networks.md#p25) et
    [NXDN](networks.md#nxdn)). Un seul mode est actif à la fois et le changement ne demande pas de redémarrage.
    La partie réseau des quatre modes a été testée ; les appels depuis une radio YSF, D-Star, P25 ou
    NXDN n'ont pas encore été testés en l'air, vos retours sont donc les bienvenus.

??? question "Comment changer de talkgroups sans la radio ?"
    Sur l'écran (page TALKGROUPS), sur la page web, ou avec `tg 91` dans la console. Pour tout
    libérer, appuyez sur la molette → *Disconnect TG (4000)*. Voir [Talkgroups](talkgroups.md).

??? question "J'ai lié un talkgroup et il est devenu silencieux au bout d'un moment"
    Les talkgroups dynamiques expirent après un certain temps sans que vous y émettiez (c'est le
    réseau qui décide de la durée). Liez-le de nouveau, ou rendez-le statique dans la page de
    self-care du réseau.

??? question "Puis-je revenir au firmware d'usine ?"
    Oui : [installateur en ligne](web-installer.md) → *Factory firmware*. Ou gardez les deux
    installés et basculez avec `tools/slot.py` ([Installation](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "Perds-je mes réglages lors d'une mise à jour ?"
    Non, tant que vous ne choisissez pas *Erase device*. La mise à jour web (*Firmware*) et
    `write_flash 0x10000 <board>-app.bin` les conservent.

??? question "Peut-il utiliser le point d'accès de mon téléphone ?"
    Oui : enregistrez-le comme l'un des six réseaux Wi-Fi. Sur un iPhone, activez *Maximise Compatibility*
    (2,4 GHz). Le hotspot essaie les réseaux enregistrés dans l'ordre.

??? question "J'ai deux hotspots avec le même DMR ID"
    Donnez à chacun un ESSID différent (`set essid 1`, `set essid 2`), sinon le réseau en
    déconnecte un.

??? question "Quelle fréquence dois-je utiliser ?"
    Une fréquence autorisée pour les hotspots par le plan de bandes de votre pays, loin des
    entrées de relais et des segments satellites. Demandez à votre association nationale en cas de doute.

??? question "Combien de temps dure la batterie ?"
    Cela dépend de la batterie et de l'usage. Le profil `balanced` (par défaut) et un écran moins
    lumineux aident ; voir [Alimentation et batterie](power.md).

??? question "Puis-je vendre des hotspots avec ce firmware ?"
    Pas sans l'accord écrit de PD2EMC et PD8JO : la licence est non commerciale. Voir
    [Crédits et licence](credits.md).

Toujours bloqué ? Consultez [Dépannage](troubleshooting.md) et [Diagnostics](diagnostics.md), puis
posez votre question dans [Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
