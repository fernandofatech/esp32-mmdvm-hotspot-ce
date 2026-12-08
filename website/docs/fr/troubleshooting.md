# Dépannage

??? question "La radio n'entend rien du réseau"
    - `diag` : *Network* est-il OK ? Sinon, consultez la ligne de connexion et les [problèmes de connexion](networks.md#login-problems).
    - Fréquence et color code sur la radio exactement comme sur le hotspot, **time slot 2**.
    - Un talkgroup est-il lié ? BrandMeister n'envoie que ce à quoi vous êtes abonné : `tg 91` pour tester.
    - `txtest` : votre radio doit afficher votre indicatif et le TG 9. Sinon, le problème est côté RF
      (fréquence, color code, ou liste RX de la radio).

??? question "Le réseau ne m'entend pas"
    - Le journal doit afficher `RF→Net` lorsque vous émettez. Rien : le hotspot ne décode pas
      votre radio. Vérifiez la fréquence, le color code, le slot 2, et essayez une autre fréquence.
    - `RS FAILED` dans le journal : le signal est faible ou hors fréquence. Rapprochez-vous, ou ajustez
      le décalage RX du modem (*Modem Settings*).

??? question "L'audio est haché ou robotique"
    - `diag` → *Audio underruns* et *Latency*. Des underruns avec une latence élevée ou un signal Wi-Fi
      faible : rapprochez-vous du point d'accès ou utilisez le profil d'alimentation `performance`.
    - Des underruns avec une bonne connexion : ouvrez une issue avec `stats`, s'il vous plaît.

??? question "Audio haché depuis ma radio, ou BER élevé"
    Le modem est sans doute un peu décalé en fréquence. Calibrez-le : menu de la molette,
    *Calibrer* ([comment](screens.md#calibrate)). Émettez, tournez la molette jusqu'au BER le plus
    bas et appuyez pour enregistrer. Sans écran : `calib` affiche le BER du dernier appel, et
    `set rxoffset <Hz>` / `set txoffset <Hz>` changent les décalages tout de suite ; émettez de
    nouveau et comparez.

??? question "Connexion refusée"
    Voir les [problèmes de connexion](networks.md#login-problems). Le cas le plus courant : BrandMeister ou TGIF avec
    le mot de passe du compte au lieu du mot de passe du **hotspot**, et deux hotspots sur le même ID
    sans ESSID différents.

??? question "Il rouvre sans cesse MMDVM-Setup"
    Aucun des réseaux Wi-Fi enregistrés n'a répondu. `wifi scan` montre ce qui est à portée ; `wifi list`
    ce qui est enregistré. Partages de connexion de téléphone : activez *Maximise compatibility* (iPhone), 2,4 GHz uniquement.

??? question "L'écran est sombre après une mise à jour"
    Le firmware des cartes OLED a été installé sur une carte TFT. Installez le build `tdisplay-s3`
    depuis la [page d'installation](install.md).

??? question "L'écran est devenu noir alors que le hotspot fonctionnait"
    Corrigé dans la v2026.12.07.3 : le hotspot rafraîchit maintenant l'écran toutes les quelques
    secondes et après chaque appel, et le premier tour de molette après une minute sans y toucher
    redémarre l'écran. Avec une version plus ancienne, [mettez à jour](update.md).

    Si cela arrive encore : tournez la molette une fois et attendez une seconde. Si l'écran reste
    noir, [ouvrez une issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose)
    avec la version (pied de la page web, ou `version` sur la console) et ce que faisait le hotspot
    à ce moment-là.

??? question "L'écran est à l'envers"
    `set flip 1` sur la console, ou *Rotate screen 180°* sur le tableau de bord web.

??? question "J'ai oublié le mot de passe web"
    Utilisez la console : tout peut y être réglé, sans la connexion web. En dernier recours,
    appuyez trois fois sur la molette pendant l'écran de démarrage et confirmez par trois nouvelles pressions :
    cela **efface tous les réglages** (retour à admin / pi-star, sans Wi-Fi).

??? question "Retour au firmware d'origine"
    Si vous avez installé avec `tools/flash-app1.sh` : `tools/slot.py app0`. Si vous avez effacé l'appareil :
    écrivez votre sauvegarde (`esptool write_flash 0 backup-16MB.bin`). Sans sauvegarde, consultez l'
    [archive du firmware d'origine](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).

Quand vous signalez un problème, indiquez la version : elle est en bas des menus, dans
*Menu → Crédits*, en pied de la page web et dans la réponse à `version` sur la console. Ajoutez
aussi la sortie de `diag`.
Ou joignez simplement le [fichier d'assistance](diagnostics.md) : il contient tout cela, sans aucun mot de passe.
