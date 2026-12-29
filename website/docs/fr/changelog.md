# Journal des modifications

Les numéros de version suivent la date du firmware d'origine (`YYYYMMDD`) ; les versions de cette édition sont
étiquetées `vYYYY.MM.DD` sur GitHub.

## Community Edition, v2026.12.29.1 (décembre 2026) : chinois net, file du pager plus juste, plus de mémoire libre

- **Nouveau :** le chinois simplifié à l'écran utilise une police 12×12, bien plus lisible (demandé dans [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). D'autres textes relus par [@snjesus](https://github.com/snjesus).
- **Nouveau :** les messages de pager que vous envoyez passent avant ceux de DAPNET, et une heure plus récente de DAPNET remplace l'ancienne encore en attente. Du firmware d'origine, par PD2EMC.
- **Amélioré :** horloge, LED, DAPNET, Telegram et recherche du mesh utilisent la mémoire supplémentaire (PSRAM), ce qui laisse plus de mémoire interne au Wi-Fi et aux pages web. La tâche de la LED n'avait presque plus de mémoire. Par PD2EMC.
- **Amélioré :** avec deux coordinateurs mesh à proximité, le hotspot en garde un seul et n'en change que s'il ne répond plus. Par PD2EMC.
- **Modifié :** DMR > C4FM remplit les champs radio attendus par un Yaesu, comme YSF2DMR. Vise l'indicatif sur l'écran de la radio ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)) ; pas encore confirmé sur un Yaesu.

## Community Edition, v2026.12.28.3 (décembre 2026) : le bouton tourne avec tous les préréglages

- **Corrigé :** sur le hotspot de poche T-Display-S3, choisir *LilyGO T-Display-S3 + JumboSPOT* dans la configuration désactivait le bouton rotatif : il cliquait mais ne tournait pas, et la page *Hardware* indiquait *Rotary encoder: none*. Il refonctionne après la mise à jour, sans rien configurer. Signalé par llbxl.

## Community Edition, v2026.12.28.2 (décembre 2026) : tout en chinois

- **Nouveau :** l'écran parle chinois simplifié (menu, **Langue**, ou `set lang zh` dans la console). Les pages web l'avaient déjà depuis la version précédente.
- **Nouveau :** ce site et tout le manuel en chinois simplifié. À la première visite, la page d'accueil s'ouvre dans la langue du navigateur ; en anglais si la vôtre n'existe pas.

## Community Edition, v2026.12.28.1 (décembre 2026) : fin des redémarrages en boucle, pages en chinois

- **Nouveau :** pages web en chinois simplifié : choisissez **ZH** dans le menu de langue. Traduction de BD4TWO.
- **Corrigé :** le hotspot pouvait redémarrer, parfois à chaque démarrage, quand le réseau montait ou changeait pendant la recherche d'un nom. Signalé par M7GLB.
- **Corrigé :** après s'être éteint batterie vide, un hotspot avec écran pouvait se réveiller écran noir et sans modem jusqu'à la coupure de l'alimentation. Par PD2EMC.
- **Corrigé :** dans les listes de plus de 200 entrées, le bouton sautait dix lignes par cran. Un cran vaut de nouveau une ligne ; tournez vite pour en sauter dix. Par PD2EMC.
- **Corrigé :** le Manitoba, l'Alberta et la Colombie-Britannique ne changent plus d'heure. **Si vous y habitez, choisissez de nouveau votre fuseau horaire sur la page Network.** Par PD2EMC.

## Community Edition, v2026.12.27.2 (décembre 2026) : corrections du pager, la page web ne se bloque plus en USB

- **Corrigé :** la page web pouvait se bloquer à l'envoi d'un message pager (POCSAG) quand le hotspot était branché en USB à un ordinateur et que rien ne lisait le port.
- **Corrigé :** les messages longs étaient coupés. Un message utilise maintenant autant de blocs que nécessaire, jusqu'à 80 caractères ; avant, certains numéros n'avaient de place que pour 2.
- **Corrigé :** les messages numériques pouvaient afficher des zéros en trop à la fin. On peut aussi envoyer `U`, `*`, `(` et `)`.
- **Corrigé :** le numéro du pager (RIC) va de 1 à 2097151, et la page l'indique maintenant. Elle proposait le DMR ID à 7 chiffres, un numéro qu'aucun pager ne peut avoir. **Si vous utilisiez votre DMR ID, entrez le numéro réglé dans votre pager.**
- **Corrigé :** après un message, le mode actif retrouve ses propres niveaux et son temps de maintien. Ils restaient aux valeurs par défaut jusqu'au changement de mode suivant.
- **Corrigé :** un message attend la fin de l'appel dans tous les modes : 3 s après un appel du réseau, 10 s après votre radio. Sur un talkgroup qui ne s'arrête jamais, il part à la première courte pause après 60 s. Idée de PD2EMC.
- **Corrigé :** DAPNET détecte une connexion morte en silence et se reconnecte, et un saut de ligne dans un message ne casse plus la liste.
- **Corrigé :** avec le réseau de configuration actif, une adresse inconnue ouverte depuis le réseau de la maison était renvoyée vers 192.168.4.1.
- **Modifié :** UniversalMesh mis à jour vers la version du firmware d'origine. Compatible avec les hotspots sur la version précédente.

## Community Edition, v2026.12.27.1 (décembre 2026) : modem à la mise sous tension, talkgroups statiques en simplex

- **Corrigé :** sur la carte commerciale à TFT 1,9", l'écran pouvait afficher SANS MODEM à la mise sous tension. Le GPIO 15 sert à la fois à réveiller le modem et à alimenter l'écran, et il restait flottant pendant le reset du modem. Les lignes démarrent maintenant avant le reset, la configuration n'est envoyée qu'après la réponse du modem (12 s au plus) et un modem encore muet après 4 s reçoit un second reset. L'écran affiche DÉMARRAGE entre-temps. Trouvé et corrigé par PD2EMC.
- **Corrigé :** talkgroups statiques sur un hotspot simplex sur BrandMeister. Ils ne passent du trafic que sur le slot 0 : la page DMR propose donc d'abord **TS0** et signale un statique sur TS1/TS2 comme non utilisé, et le menu du bouton utilise TS0. Si le vôtre est sur TS2, supprimez-le et ajoutez-le sur TS0. Trouvé par PD2EMC.
- **Corrigé :** les listes (réflecteurs, talkgroups, serveurs) pouvaient être téléchargées pendant un appel, au lieu d'attendre que la radio soit libre, à cause d'une erreur de minuterie.
- **Corrigé :** la tâche UniversalMesh a deux fois plus de mémoire (8 Ko), après un plantage vu dans le firmware d'origine, et attend le Wi-Fi jusqu'à 20 s. Par PD2EMC.

## Community Edition, v2026.12.22.2 (décembre 2026) : modem détecté au démarrage sur batterie

- **Corrigé :** sur un hotspot alimenté par batterie, le modem n'était parfois pas reconnu au démarrage (version « Unknown »), surtout quand le Wi-Fi se connectait tout de suite. Les cinq demandes de version au modem ne s'exécutaient jamais à cause d'une condition erronée, la détection reposait sur un seul essai. Elles s'exécutent maintenant, le Wi-Fi démarre une fois le modem prêt (environ 4 s, 10 s au plus) et un modem qui répond sans donner sa version est réinitialisé quelques fois. À la demande des utilisateurs (#63).

## Community Edition, v2026.12.22.1 (décembre 2026) : pagers chinois en POCSAG

- **Nouveau :** option **Encodage pour pagers chinois (YD/T 1053)** dans la carte de configuration POCSAG, désactivée par défaut. Activée, chaque page alphanumérique émise par le hotspot (DAPNET, message de test, `/api/send-pocsag`) suit la norme chinoise : les segments ASCII sont précédés de SI (0x0F), les segments chinois de SO (0x0E) avec le GB2312 sans le bit de poids fort, et `?` remplace ce que le GB2312 ne contient pas. Les messages déjà encodés (commençant par 0x0E ou 0x0F) partent tels quels. Demandé et vérifié sur un vrai pager par BD4TWO (#60).

## Community Edition, v2026.12.20.1 (décembre 2026) : son dans le lecteur, écoute dans VLC, le setup choisit le mode

- **Nouveau :** le lecteur web a un menu **Son** : *Plat*, *Voix radio* (300 à 3000 Hz, moins de ronflement et de souffle), *Clair* (un peu plus de présence, bien avec des écouteurs) et *Personnalisé*, quatre curseurs de ±12 dB (Graves, Médiums, Présence, Aigus) gardés dans le navigateur. Sous l'appelant, une **cascade** de 0 à 4 kHz montre ce que vous entendez ; un clic passe aux barres ou à l'arrêt. L'appelant s'affiche en "lecture en cours" sur l'écran de verrouillage, dans les notifications et sur l'écran de la voiture ou du casque. De PD2EMC, repris du firmware original.
- **Nouveau :** **écouter dans VLC** avec `tools/hotspot-listen` (Node.js 18 ou plus récent, rien à installer) : il diffuse le hotspot en flux WAV sur `http://localhost:8000/`, avec l'appelant en titre. Dans cette édition il se connecte avec le login web et le navigateur reste connecté. De PD2EMC.
- **Nouveau :** le setup demande **votre radio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) et **où vous voulez parler** (talkgroups DMR ou un réflecteur) et en fait le mode actif, modes croisés compris ; les paires qui demandent un vocodeur sont grisées. Avant, le setup laissait toujours DMR sur BrandMeister. La BrandMeister Edition reste en DMR seul. De PD2EMC.
- **Amélioré :** la carte **Modes** de la page d'accueil montre en haut le mode actif avec son état et les autres modes en boutons groupés par radio ; la liste Mode actif est groupée de la même façon. De PD2EMC.
- **Amélioré :** un paquet DMR perdu sur le réseau devient une courte pause dans le lecteur web, comme sur la radio, au lieu d'un saut. De PD2EMC.
- **Changé :** UniversalMesh de PD8JO passe en **v2.0.0-beta.5**, téléchargée à la compilation au lieu de l'ancienne copie v1. Le maillage utilise la PSRAM et le hotspot s'enregistre avec son indicatif. v1 et v2 ne partagent pas le même maillage : mettez à jour tous les hotspots et récepteurs d'un relais. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (décembre 2026) : trois modes croisés de plus, parler depuis le lecteur

- **Nouveau :** parler depuis le lecteur web en **M17**. Relié à un réflecteur, le lecteur affiche *Maintenir pour parler* : le navigateur enregistre votre micro, encode en Codec 2 et le hotspot l'envoie au réflecteur comme appel de votre indicatif, par le réseau seulement (rien en RF). Maintenez le bouton, touchez pour commencer et arrêter, la barre d'espace ou le bouton lecture/pause du casque. Les navigateurs n'ouvrent le micro que sur une page sûre : utilisez HTTPS (un proxy inverse) ou autorisez l'adresse dans Chrome. Le hotspot ne peut pas appairer un casque Bluetooth (l'ESP32-S3 n'a pas de Bluetooth classique) ; appairez-le au téléphone. Le DMR attend l'autorisation de l'encodeur. Voir [Modes vocaux](voice-modes.md#talk).
- **Corrigé :** sur les cartes sans OLED (T-Display-S3 et les autres TFT), le redémarrage après une mise à jour du firmware par la page web plantait d'abord (raison panic, core dump). Le nouveau firmware était déjà installé ; le redémarrage est maintenant propre. Envoyé aussi au firmware d'origine.
- **Nouveau :** trois modes croisés de PD2EMC, repris du firmware original : **DMR vers YSF** (une radio DMR sur un réflecteur YSF), **NXDN vers DMR** (une radio NXDN sur un talkgroup DMR) et **DMR vers NXDN** (une radio DMR sur un réflecteur NXDN). Comme C4FM vers DMR, ils déplacent les bits de voix AMBE+2 sans vocodeur. Leur mémoire vient de la PSRAM au premier démarrage du mode. Absents de la BrandMeister Edition ; pas encore essayés sur l'air dans cette édition. Voir [Mode croisé](crossmode.md).
- **Nouveau :** le menu web a un sous-menu **Modes croisés** avec les quatre modes croisés (C4FM vers DMR y passe depuis *Modes*). Le tableau de bord, l'écran et la console connaissent les nouveaux modes ; la liste des modes de l'écran défile quand elle est plus longue que l'écran. Port de l'upstream (PD2EMC).
- **Amélioré :** la page C4FM vers DMR affiche *Standby* quand le mode est éteint, ce qui se passe maintenant et toute la liste des talkgroups BrandMeister avec un bouton *Utiliser*. Ses tampons sont maintenant aussi en PSRAM, et le lecteur web entend les deux sens. Port de l'upstream (PD2EMC).
- **Amélioré :** sur une fréquence chargée, les listes de réflecteurs pouvaient rester sur « Chargement... » pendant des minutes, car le téléchargement attendait 5 s de radio calme. Sur les cartes avec PSRAM, un téléchargement qui a attendu 60 s se fait maintenant pendant l'appel (la mémoire est toujours vérifiée). Idée de l'upstream (PD2EMC).
- **Amélioré :** les routes du serveur web sont gardées en PSRAM, ce qui laisse plus de mémoire interne au Wi-Fi et à l'audio réseau. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (décembre 2026) : DMR, YSF DN et NXDN dans le lecteur du navigateur

- **Nouveau :** le lecteur du navigateur joue maintenant aussi le **DMR**, le **YSF en mode normal (DN)** et le **NXDN** : les sept modes vocaux du hotspot s'écoutent dans le navigateur. Le DMR fonctionne depuis votre radio et depuis le réseau ; les appels chiffrés sont ignorés. La voix YSF DN et NXDN est remise en trames DMR sur le hotspot (avec le code C4FM vers DMR et NXDN de cette édition), un seul décodeur joue donc les trois. Par PD2EMC, repris du firmware d'origine.
- **Nouveau :** le décodeur AMBE+2 est **dmr-vocoder** de Junqiang Shi VA3BPF (OpenDMR), utilisé avec son autorisation écrite pour le radioamateurisme, qui couvre aussi cette Community Edition. Un usage commercial de cette partie, y compris du matériel vendu avec ce firmware, demande son autorisation séparée ; aucun droit de brevet n'est accordé (AMBE+2 est une technologie DVSI). Merci, Junqiang ! Détails sur la page Licence et dans THIRD_PARTY_NOTICES.md.
- **Amélioré :** un navigateur ou un hotspot qui garde un ancien décodeur (le cache de GitHub peut servir l'ancien fichier pendant des heures après une version) le saute et remplace la copie du hotspot par la version complète. Le décodeur fait maintenant environ 200 Ko. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (décembre 2026) : lecteur dans le navigateur, appels P25/NXDN d'un seul tenant, lien Hoseline

- **Nouveau :** lecteur dans le navigateur. Le bouton 🔊 de la barre du haut ouvre une petite fenêtre qui joue l'appel qui passe par le hotspot, directement dans le navigateur : **M17**, **P25**, **D-Star** et **YSF en mode large (VW)**. Le hotspot ne fournit que la voix codée ; le navigateur la décode (WebAssembly), avec environ une demi-seconde de retard. Le volume automatique égalise les stations faibles et fortes. Le décodeur (environ 170 Ko) reste sur le hotspot après la première utilisation ; d'ici là il vient de GitHub. DMR et YSF DN (AMBE+2) n'ont pas encore de son. Par PD2EMC, repris du firmware d'origine.
- **Corrigé :** les appels P25 et NXDN venant d'un réflecteur arrivaient hachés. La surveillance réseau comparait une heure plus ancienne à celle du paquet qui venait d'être lu, le calcul repartait à zéro et l'appel « expirait » presque à chaque paquet. Le même schéma existait en C4FM vers DMR, corrigé aussi. Les appels radio, dans tous les modes, n'expirent plus par erreur. Trouvé et corrigé par PD2EMC.
- **Corrigé :** choisir un réseau enregistré à l'écran pendant que le hotspot est en mode configuration pouvait le redémarrer (la recherche de réseaux et la connexion utilisaient le Wi-Fi en même temps). Port de l'upstream (PD2EMC).
- **Nouveau :** la page Live affiche **Écouter sur Hoseline** pendant un appel de groupe BrandMeister (TG 91 et au-delà) : elle ouvre Hoseline de BrandMeister sur ce talkgroup. Idée de PD2EMC.
- **Amélioré :** la page d'accueil et l'onglet du navigateur indiquent de quel hotspot il s'agit : indicatif, ESSID et emplacement (par exemple `PU2TQF (02) - Shack`) au lieu du nom réseau, identique partout. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (décembre 2026) : noms des talkgroups, formatage de la SD, plus de redémarrage à la reconnexion

- **Corrigé :** le hotspot pouvait redémarrer (raison « panic ») en se reconnectant au réseau DMR, si la synchronisation de l'horloge cherchait son serveur au même moment. La résolution de noms d'Arduino vidait le cache DNS depuis la tâche DMR sans le verrou de la pile réseau ; le firmware résout maintenant les noms d'une façon sûre depuis n'importe quelle tâche. Trouvé dans un core dump du hotspot CE.
- **Corrigé :** la fin d'un appel du réseau pouvait être coupée : le TX STOP arrivait au modem alors qu'il avait encore de la voix en file. Il attend maintenant que le modem ait joué toute sa file (5 s au plus). La réinitialisation du modem bloqué fonctionne aussi quand le modem ne prend rien dès le début d'un appel. Portage depuis l'upstream (PD2EMC).
- **Nouveau :** la liste des appels de la page d'accueil affiche le nom BrandMeister du talkgroup à côté de son numéro (nom complet au survol). Portage depuis l'upstream (PD2EMC).
- **Nouveau :** l'indicatif dans le cadre ON AIR et dans la liste des appels ouvre sa page QRZ.com. Portage depuis l'upstream (PD2EMC).
- **Nouveau :** System > SD Card formate la carte en FAT32, y compris une carte que le hotspot ne sait pas lire (carte de Raspberry Pi ou exFAT). Il faut taper FORMAT pour confirmer ; tout le contenu de la carte est effacé. Portage depuis l'upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (décembre 2026) : stable pendant des heures sur les talkgroups chargés

- **Corrigé :** après beaucoup de trafic d'affilée, le modem pouvait continuer à « émettre » sans audio ni nom jusqu'à un changement de mode. Désormais, comme dans MMDVMHost, le modem repasse au repos entre les appels (3 s après un appel du réseau, 10 s après un appel de votre radio) et sa puce radio est reconfigurée à chaque appel. S'il cesse quand même d'accepter l'audio, le hotspot le voit en 3 s et réinitialise le modem tout seul (`[MODEM] TX stalled` dans le journal). Signalé par PD2EMC.
- **Amélioré :** 2000 appelants mémorisés (au lieu de 100), en PSRAM plutôt que dans la mémoire interne dont le Wi-Fi a besoin. Sur un talkgroup chargé, les habitués sont recherchés une seule fois, plus au milieu de leur appel. Port de l'upstream (PD2EMC).
- **Amélioré :** les téléchargements des listes de serveurs attendent que la radio soit silencieuse depuis 5 s et qu'il y ait assez de mémoire libre : ils ne prennent jamais la mémoire de l'audio réseau. Port de l'upstream (PD2EMC).
- **Corrigé :** le ping anonyme ne partait jamais sur la T-Display-S3 : il attendait 24 Ko de mémoire interne libre, plus que cette carte n'en a en usage normal. Il suit maintenant la même règle que les téléchargements.
- **Nouveau :** quand le réseau DMR ne répond plus alors que le Wi-Fi se dit connecté, le hotspot envoie un ping au routeur. Pas de réponse : le Wi-Fi se reconnecte, et après deux essais sans résultat le hotspot redémarre (jamais dans les 10 premières minutes, et seulement si le réseau a fonctionné depuis le démarrage, pour qu'une panne d'internet ne provoque pas de redémarrages). Port de l'upstream (PD2EMC).
- **Corrigé (CE Lite, CE Max) :** chaque téléversement USB effaçait une partie des réglages, car le sélecteur de démarrage était écrit par-dessus. `tools/slot.py` lit maintenant son emplacement sur l'appareil. Signalé par PD2EMC.
- **Corrigé :** le compteur de vidages de la file du modem (`stats`) en comptait un par appel après la dernière trame ; il ne compte plus que les vrais trous dans l'audio.

## Community Edition, v2026.12.11.16 (décembre 2026) : liste des serveurs DMR toujours à jour

- **Nouveau :** la liste des serveurs de la page DMR vient maintenant du `DMR_Hosts.txt` de pistar.uk, environ 340 serveurs : BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ et autres Homebrew, groupés par réseau. Elle est gardée sur le hotspot et rafraîchie tous les 7 jours : les nouveaux serveurs apparaissent sans nouveau firmware. Sans internet, la liste intégrée de 58 serveurs est utilisée. L'assistant de configuration ne montre que BrandMeister et TGIF. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (décembre 2026) : la CE reconnaissable sur BrandMeister

- **Nouveau :** dans la liste des appareils BrandMeister, la colonne *Hardware* affiche `ESP32_Hotspot_CE (MMDVM)` : la CE se distingue du firmware d'origine.

## Community Edition, v2026.12.11.14 (décembre 2026) : vraie version sur BrandMeister

- **Corrigé :** la liste des appareils BrandMeister (colonne *Firmware*) affichait `20261206_ESP32_BETA` pour tous les hotspots CE, une constante venue de l'upstream. Elle affiche maintenant la version installée, par exemple `20261211_ESP32_CE_13` (BrandMeister Edition : `_CE_BM_`). La version doit commencer par la date, sinon BrandMeister refuse la configuration.

## Community Edition, v2026.12.11.13 (décembre 2026) : colonne de perte de paquets

- **Nouveau :** une colonne *Perte* dans la liste des appels pour les appels réseau : combien de paquets de voix ne sont pas arrivés, comme MMDVMHost, aussi dans le journal en fin d'appel. Le BER des appels radio est maintenant mesuré sur les erreurs AMBE de chaque burst, comme pour le réseau. Port de l'upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (décembre 2026) : modem stable sur les longs appels, mon ID seul et BER

- **Corrigé :** le modem MMDVM_HS quitte le mode DMR après 2 s sans GET_STATUS. La CE ne le demandait que pendant l'audio réseau, donc les longs appels radio et les périodes calmes déclenchaient le watchdog : LED DMR qui clignote et trames perdues en plein appel. Le hotspot le demande maintenant toutes les 250 ms, comme MMDVMHost. Port de l'upstream (PD2EMC), signalé par BI7JTA.
- **Corrigé :** les versions v2026.12.11.10 et v2026.12.11.11 n'apparaissaient pas dans *Mise à jour du firmware*. La liste reprenait les 12 premières de GitHub, qui trie les tags comme du texte, et la .9 passait avant la .10. Elle est maintenant triée par date de publication.
- **Nouveau :** *Seulement mon ID DMR (self only)* sur la page DMR (ou `set self 1` dans la console), comme SelfOnly de MMDVMHost : seuls les appels de votre propre ID passent de la radio au réseau ; les autres radios restent locales et apparaissent comme refusées. Désactivé par défaut. Port de l'upstream (PD2EMC).
- **Nouveau :** le BER de votre voix part vers le réseau (octet 53 du DMRD, erreurs de bits AMBE de chaque burst, comme MMDVMHost), et les appels réseau affichent aussi un BER dans la liste des appels et le journal. Port de l'upstream (PD2EMC), qui utilise le format AMBE de la CE.

## Community Edition, v2026.12.11.11 (décembre 2026) : changer de réseau sur la page web s'applique tout de suite

- **Corrigé :** enregistrer le réseau DMR sur la page web ne faisait que le stocker, et la reconnexion suivante revenait à l'ancien serveur. Passer de BrandMeister à TGIF laissait sur BrandMeister. Désormais l'enregistrement quitte l'ancien serveur et se connecte au nouveau tout de suite, sans redémarrage. Pareil pour `reconnect` dans la console.
- **Amélioré :** quand le réseau refuse le mot de passe du hotspot, l'écran affiche *MOT DE PASSE* en rouge au lieu de *connexion...* sans fin. Cas le plus courant : le mot de passe BrandMeister sur TGIF ; chaque réseau a le sien.

## Community Edition, v2026.12.11.10 (décembre 2026) : audio réseau sans coupures et Talker Alias

- **Corrigé :** pendant les appels du réseau, l'audio pouvait se couper puis revenir alors que l'appel restait ouvert sur la radio. Le modem coupe son émetteur quand sa file se vide, donc un paquet en retard faisait tomber la porteuse. Désormais, comme dans MMDVMHost, chaque appel commence avec 360 ms de marge, les paquets perdus deviennent du silence et une pause sans paquet garde l'émetteur jusqu'à 1,4 s. Port de l'upstream (PD2EMC).
- **Nouveau :** *Envoyer le nom en Talker Alias* (mode DMR, carte des talkgroups, ou `set ta 1` dans la console) envoie l'indicatif et le nom de l'appelant aux radios qui affichent le Talker Alias, comme AnyTone. Désactivé par défaut, comme dans MMDVMHost, et il s'arrête seul quand l'appelant envoie son propre alias. Port de l'upstream (PD2EMC).
- Sur BrandMeister, le hotspot apparaît comme *ESP32_Hotspot (MMDVM)* dans la colonne Hardware. Port de l'upstream (PD2EMC).
- **Amélioré :** la carte *Profils* montre le réseau qui sera enregistré et précise que le nom ne choisit pas le réseau. Si le nom cite un autre réseau (par exemple "TGIF" alors que BrandMeister est utilisé), elle demande avant d'enregistrer. C'est pour cela que certains profils "ne changeaient pas".

## Community Edition, v2026.12.11.9 (décembre 2026) : retour plus simple au firmware complet

- **Amélioré :** sur la BrandMeister Edition, la page web (*System → Firmware*) indique qu'il s'agit de la version uniquement DMR sur BrandMeister et propose le bouton *Install the Community Edition (complete)*, qui installe d'un coup la version complète la plus récente, réglages conservés. Avant, elle affichait "Community Edition" sur la ligne de version même sur la BrandMeister Edition.
- **Amélioré :** dans l'[installateur web](web-installer.md), la Community Edition apparaît comme le firmware complet et recommandé, et la BrandMeister Edition comme la version réduite, pour que personne ne choisisse la mauvaise par erreur.
- Le ping anonyme indique maintenant l'édition (complète ou BrandMeister), pour savoir combien d'appareils utilisent chacune.

## Community Edition, v2026.12.11.8 (décembre 2026) : de la place pour la suite, mise à jour en ligne plus fiable

- **Corrigé :** après de nombreux changements de mode ou des heures de trafic, la recherche de mises à jour pouvait échouer avec « Release list unavailable (site -1, GitHub -1) » jusqu'au redémarrage. Les appels entendus (indicatif, nom, ville, pays) n'occupent plus de petits morceaux de la mémoire interne dont HTTPS a besoin, et une vérification sans réponse est relancée avant d'abandonner.
- **Amélioré :** le firmware est environ 300 Ko plus petit, avec les mêmes fonctions : le T-Display-S3 a de la place pour la suite. Les hotspots déjà installés gardent leurs partitions et se mettent à jour en ligne comme d'habitude.
- **Nouveau :** la commande console `heap` montre comment la mémoire interne est découpée, pour les rapports de bug.

## Community Edition, v2026.12.11.7 (décembre 2026) : audio du réseau sur les radios exigeantes

- **Corrigé :** les salves de voix venant du réseau arrivent maintenant à la radio avec la synchro de station mobile (MS), comme dans MMDVMHost. Les radios exigeantes comme la TYT MD380 ignoraient la synchro de relais (BS) sur un canal simplex et ne jouaient pas l'audio du réseau.
- **Corrigé :** le hotspot lit tous les paquets réseau en attente à chaque passage, et pas un seul, pour que la file UDP ne déborde pas quand la tâche prend un instant de retard.
- Corrections du firmware original de PD2EMC (Einstein), suite au rapport de BI7JTA (issue #22 en amont).

## Community Edition, v2026.12.11.6 (décembre 2026) : SMS et GPS en DMR, durée maximale d'émission

- **Nouveau :** [SMS et GPS depuis une radio DMR](talkgroups.md#sms-gps) passent par le hotspot : préambules de données, en-têtes et blocs de données vont au réseau et reviennent à la radio, comme sur Pi-Star. Les SMS BrandMeister (essayez `help` vers 262993) et le GPS vers APRS (aprs.fi) fonctionnent désormais à travers le hotspot. L'écran affiche *SMS / données*, `stats` et `diag` comptent les appels de données.
- **Nouveau :** [durée maximale d'émission](talkgroups.md#tot) : une émission de la radio de plus de 180 s (réglable, 0 = désactivé) n'est plus envoyée au réseau jusqu'au relâchement du PTT, dans tous les modes. Page web *Settings → Modem Settings*, console `set tot`, visible dans `status`.
- Les appels de données doivent encore être testés en l'air ; vos retours sont bienvenus dans [Aide](help.md).

## Community Edition, v2026.12.11.5 (décembre 2026) : M17

- **Nouveau :** [M17](m17.md), le mode voix numérique ouvert, à travers les réflecteurs M17 (mrefd) : la liste des réflecteurs de pistar.uk ou un hôte saisi à la main, modules A à Z, liaison et déliaison depuis la destination de la radio, un test d'écho et un test perroquet sans radio, reliaison automatique. Sur l'écran, la page web (*Modes → Mode M17*) et la console (`m17`). Community Edition uniquement. Testé avec un réflecteur et l'aller-retour de l'écho ; les retours des possesseurs de radio M17 sont bienvenus.
- **Corrigé :** *C4FM > DMR* n'active plus le bit d'activation M17 du modem quand il change de mode.
- **Amélioré :** les icônes de l'application web prennent 18 Ko de flash en moins, avec le même aspect.
- **Corrigé :** après un changement de mode, l'écran principal n'affiche plus le dernier appel du mode précédent sous l'en-tête du nouveau mode.
- **Crédits :** l'écran À propos cite PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (décembre 2026) : correction du calibrage de la batterie

- **Corrigé :** *Batterie pleine (calibrer)* restait bloqué à 62 s pendant que le hotspot émettait (les mesures ne comptent qu'émetteur coupé). Désormais les nouveaux appels du réseau attendent cette minute de mesures, et l'écran indique quand il attend l'émetteur. Le calibrage automatique après une charge n'interrompt jamais la radio.

## Community Edition, v2026.12.11.3 (décembre 2026) : changer d'édition depuis le hotspot

- **Nouveau :** sur le hotspot de poche avec écran, *Mettre à jour le firmware* a une ligne **Édition** sous le canal : appuyez pour choisir la BrandMeister Edition (ou, depuis la BrandMeister Edition, la Community Edition), choisissez une version et le hotspot redémarre dessus. Les réglages restent. Aussi sur la page web (Firmware, *Édition*) et dans la console (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (décembre 2026) : néerlandais, l'ouverture anniversaire BrandMeister

- **Nouveau :** le néerlandais (Nederlands) à l'écran, sur la page web et sur ce site : sept langues désormais.
- **Nouveau :** la [BrandMeister Edition](bm-edition.md) démarre avec une ouverture anniversaire : 12 ans de BrandMeister, le réseau autour du monde et une anecdote BrandMeister. Hommage non officiel de la communauté.
- **Amélioré :** un long libellé du menu attend 2 s avant de défiler, défile un peu plus lentement et repart du début quand on y revient.
- **Corrigé :** la BrandMeister Edition n'affiche plus l'étiquette YSF sur l'écran d'état.

## Community Edition, v2026.12.11.1 (décembre 2026) : lettres plus grandes dans le menu, BrandMeister Edition

- **Amélioré :** le menu, les pages Wi-Fi et la page de mise à jour utilisent la grande police, lisible au soleil et sans lunettes. Quatre lignes par page ; un texte long est coupé par « .. » et défile lentement quand on le sélectionne, rien ne se perd.
- **Nouveau :** [BrandMeister Edition](bm-edition.md), la version la plus simple et la plus légère : uniquement DMR sur BrandMeister, avec Wi-Fi, page web, mise à jour en ligne et tous les services. À choisir dans l'[installateur en ligne](web-installer.md) (hotspot de poche TFT).
- **Amélioré :** avant la mise en veille batterie vide, les broches des boutons reçoivent leur pull-up : une carte avec un bouton non câblé ne se réveille pas aussitôt.

## Community Edition, v2026.12.11 (décembre 2026) : extinction batterie vide, USB par le port, cause du redémarrage

- **Nouveau :** élément vide (3,30 V pendant 20 s sur batterie), le hotspot s'éteint proprement en sommeil profond, modem maintenu en reset, au lieu d'enchaîner les redémarrages. Un bouton le réveille.
- **Amélioré :** sur un ordinateur, l'USB est détecté par le port lui-même : un élément plein sur le port d'un ordinateur n'est jamais pris pour la batterie. Une carte sans élément affiche USB et ne donne aucune alerte batterie.
- **Nouveau :** le journal indique pourquoi le hotspot a redémarré la dernière fois (« brownout », « task watchdog »...), aussi dans `status` sous `reset`, et note la mémoire libre toutes les 30 minutes.
- Idées tirées du code d'alimentation de Meshtastic.

## Community Edition, v2026.12.10.2 (décembre 2026) : batterie figée pendant toute émission

- **Amélioré :** la mesure de la batterie est maintenant figée pendant que le modem émet, dans tous les modes, y compris les pages POCSAG et le CW ID, et 3 s après. Avant, seuls les appels vocaux venant du réseau étaient écartés. La calibration prend 30 mesures hors émission. Même règle que le firmware d'origine, les deux lisent donc la batterie de la même façon.

## Community Edition, v2026.12.10.1 (décembre 2026) : une seule calibration de batterie, avec le firmware d'origine

- **Amélioré :** la calibration de la batterie utilise maintenant le même modèle et le même stockage que le firmware d'origine (un facteur de correction dans la NVS `hwcal`), donc un appareil la garde en passant de l'un à l'autre. Trois façons de l'obtenir : toute seule après une charge longue, **Batterie pleine** (menu de la molette, page *System* du web, `set batcal full`) ou la mesure d'un multimètre (`set batcal 4.07`), que l'automatique ne remplace jamais. La page web, la console et `status` montrent son origine.
- **Amélioré :** les mesures prises pendant l'émission sont écartées, la charge ne perd plus quelques % à chaque appel.
- `/api/battery-cal` fonctionne comme dans le firmware d'origine, plus `action=measured&volts=`. Détails dans [Énergie et batterie](power.md).

## Community Edition, v2026.12.10 (décembre 2026) : calibration de la batterie

- **Corrigé :** un hotspot complètement chargé pouvait afficher *86 %*. Chaque appareil apprend maintenant son propre 100 % après une charge longue (3 h ou plus sur USB, mesuré 2 minutes après le débranchement), et `set batcal <volts>` dans la console corrige l'ADC avec la mesure d'un multimètre. Détails dans [Énergie et batterie](power.md).

## Community Edition, v2026.12.09.7 (décembre 2026) : carte par ville, installations et mises à jour

- **Amélioré :** sur la [carte de la communauté](map.md), un hotspot anonyme apparaît au centre de la ville de sa connexion internet, et les listes montrent les villes et les fournisseurs d'accès les plus utilisés. L'adresse IP n'est toujours pas conservée. Ceux qui activent *Afficher sur la carte* apparaissent toujours avec leur indicatif à environ 10 km.
- **Nouveau :** la carte montre combien d'**installations** et de **mises à jour** le firmware a eues, par version, par pays et par jour. Ce ne sont que des compteurs, qui ne disent pas qui.
- **Corrigé :** le rapport anonyme pouvait ne jamais partir sur un hotspot allumé depuis des heures, car il attendait 60 Ko de mémoire interne libre sans le dire. Il part maintenant environ une minute après le démarrage, quand la mémoire est encore libre, et la commande `telemetry` indique quand il attend de la mémoire.
- La télémétrie reste **activée par défaut**, comme convenu avec la communauté. Détails dans [Télémétrie et vie privée](privacy.md).

## Community Edition, v2026.12.09.6 (décembre 2026) : CE Max, écran tactile de 4"

- **Nouveau :** [CE Max](ce-max.md), un hotspot de bureau sans aucune carte à fabriquer : YD-ESP32-S3 N16R8, un écran SPI de 4" (480 x 320, ST7796S) tactile XPT2046 et le modem MMDVM_HS, reliés par des fils dupont dans un boîtier imprimé en 3D. L'interface s'affiche agrandie en haut, avec une barre tactile en bas : `<`, `OK`, `>` et `MENU`. Dans l'installateur : **CE Max (4" touch)**. C'est encore un projet : personne n'en a monté.
- **Nouveau :** commandes de console `touch`, `set touchcal` et `get touchcal` pour calibrer le tactile (CE Max uniquement).
- **Nouveau :** la [CE Lite](ce-lite.md) a sa propre page, un boîtier imprimé en 3D qui tient debout sur le bureau et une vidéo commentée.
- **Amélioré :** sur la page *En direct*, la carte est plus nette quand elle zoome sur un pays. La carte détaillée est téléchargée par le navigateur de celui qui regarde, une fois la carte intégrée affichée ; hors ligne, la carte habituelle reste. `?lowres` la désactive.

## Community Edition, v2026.12.09.5 (décembre 2026) : CE Lite, la version la moins chère

- **Nouveau :** la carte [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite), 98 x 74 mm et uniquement en composants traversants, qui reçoit trois modules tout faits : un ESP32-S3 DevKit N16R8, un modem MMDVM_HS et un écran SPI 1,9" (la même dalle que la T-Display-S3). Environ 24 à 45 US$ par hotspot. C'est encore un projet : aucune carte n'a été fabriquée.
- **Nouveau :** firmware `ce-lite` avec l'écran en SPI et des partitions de 6 Mo dès le départ. Proposé dans l'installateur sous le nom **CE Lite**.

## Community Edition, v2026.12.09.4 (décembre 2026) : frontières et pays allumé sur l'écran

- **Nouveau :** la petite carte de l'écran de l'appareil montre maintenant les frontières, dans un ton plus sombre de la terre (pas de ligne noire, pour que les petits pays ne disparaissent pas).
- **Nouveau :** sur l'écran, le pays de la station qui parle s'allume : orange par le réseau, vert par la radio, et plus terne une fois l'appel terminé. Quand le pays est allumé, le point devient un petit point blanc pour ne pas le cacher. Les pays plus petits qu'un pixel de l'écran gardent le point orange habituel.
- Coût : 1,7 Ko de firmware en plus et aucune consommation de batterie supplémentaire ; l'écran ne se redessine que quand l'appel change.

## Community Edition, v2026.12.09.3 (décembre 2026) : frontières et pays allumé dans En direct

- **Amélioré :** le zoom de l'appel montre maintenant le pays entier de la station qui parle (les États-Unis avec l'Alaska, toute la Russie, le Canada jusqu'au nord). Les petits morceaux lointains, comme Hawaï, sont laissés de côté pour que la carte ne s'éloigne pas trop.
- **Amélioré :** la carte de la page *En direct* dessine maintenant la frontière de chaque pays. Avant, ce n'était que le contour des terres, et les pays voisins (surtout en Europe) formaient une seule tache. Merci pour l'idée, Einstein.
- **Nouveau :** pendant l'appel, le pays de la station qui parle s'allume dans la couleur de l'appel (orange par le réseau, vert par la radio).
- **Corrigé :** avec `?view=card` (la carte pour OBS) la page remplissait la console du navigateur d'erreurs de la carte cachée.

## Community Edition, v2026.12.09.2 (décembre 2026) : drapeaux sous Windows, bouton En direct

- **Corrigé :** sous Windows les drapeaux s'affichaient en deux lettres ("US", "ID"), car le système n'a pas de drapeaux en couleur. La page s'en rend compte seule et dessine les drapeaux avec la police Twemoji (drapeaux seulement, 78 Ko, téléchargée une fois depuis jsDelivr et gardée par le navigateur). Sans internet les lettres restent.
- **Amélioré :** *En direct* est maintenant un bouton rouge à droite de la barre, près de la langue. Avant, il était sous *Accueil* et cassait le menu.

## Community Edition, v2026.12.09.1 (décembre 2026) : page En direct avec carte du monde

**En direct**

- **Nouveau :** la page [En direct](screens.md#live) (`/live`) a maintenant une carte du monde. Une ligne animée part du pays de celui qui parle et rejoint votre station par le plus court chemin sur le globe, et la carte zoome sur les deux extrémités. L'idée vient du projet original (PD2EMC et PD8JO) et a été refaite ici plus légère.
- Points sur la carte pour les dernières stations entendues, appels et minutes du jour en haut, distance approximative de chaque appel, temps d'émission de chaque station dans la liste, bip optionnel au début d'un appel et *En direct* dans le menu.
- Pour les directs : `?view=card` affiche seulement la fiche (source navigateur dans OBS), `?bg=clear` rend le fond transparent, `?view=map` enlève la liste et `?hideme` enlève votre position.
- Votre position n'apparaît que sous forme de carré locator (4 caractères), jamais les coordonnées des réglages.
- Légère pour le hotspot : carte et script restent dans le cache du navigateur (environ 15 Ko), le JSON est construit au plus toutes les 0,7 s pour tous les écrans ensemble, et la page arrête d'interroger quand l'onglet est caché.

## Community Edition, v2026.12.09 (décembre 2026) : mémoire

- **Corrigé :** la mémoire des réglages (NVS) se remplissait et les nouveaux réglages n'étaient plus enregistrés. Le pilote Wi-Fi gardait sa propre copie du réseau, et d'anciennes clés inutilisées restaient là. Les deux sont nettoyées au démarrage.
- **Corrigé :** après des heures de fonctionnement la mémoire interne s'épuisait, et la page web et la recherche de mises à jour échouaient. Les demandes de mémoire de plus de 128 octets vont maintenant en PSRAM.
- La correction a aussi été envoyée au projet original.

## Community Edition, v2026.12.08.7 (décembre 2026) : nouveau site, carte de la communauté, statistiques anonymes

**Site**

- **Nouveau, à la demande des utilisateurs :** la documentation passe sur [hotspot.moretes.com](https://hotspot.moretes.com/) avec une nouvelle mise en page : onglets par sujet, nouvelle page d'accueil et une barre avec la dernière version. L'adresse GitHub Pages fonctionne toujours.
- **Nouveau :** la [carte de la communauté](map.md) : combien de hotspots sont en service, dans quels pays, avec quelles versions, cartes, modes et réseaux.

**Statistiques**

- **Nouveau :** environ toutes les 6 heures, le hotspot envoie un rapport anonyme : un ID aléatoire créé sur le hotspot, version, carte, mode voix, nom du réseau, signal Wi-Fi, mémoire libre, raison du dernier redémarrage et compteurs d'erreurs. Indicatif, ID DMR, noms Wi-Fi, mots de passe et adresse IP ne sont pas conservés.
- Actif par défaut, coupé d'un seul interrupteur : menu de la molette *Statistics*, page web *System > Network*, carte *Statistics and map*, ou `set telemetry 0` sur la console. Le couper efface l'enregistrement sur le serveur. L'écran le signale une fois, après la mise à jour.
- **Show on map** (coupé par défaut) ajoute votre indicatif à la carte, à la position des réglages arrondie à environ 10 km.
- `telemetry` sur la console affiche exactement ce qui est envoyé. Tout est décrit dans [Télémétrie et vie privée](privacy.md).

## Community Edition, v2026.12.08.6 (décembre 2026) : oublier un réseau enregistré au bouton, partage de connexion du téléphone

**Wi-Fi**

- **Nouveau, à la demande des utilisateurs :** oublier un réseau enregistré depuis l'appareil. Dans la liste des réseaux, un appui ouvre *Connecter*, *Oublier ce réseau* et *Retour* ; oublier demande un second appui et efface le nom et le mot de passe.
- **Corrigé :** le partage de connexion du téléphone, surtout iPhone, échouait car l'appareil abandonnait après 15 s. Il attend maintenant 30 s sur un nouveau réseau et jusqu'à 45 s une fois associé, quand seule l'adresse IP manque.
- Quand il ne se connecte pas, l'écran dit pourquoi : mot de passe refusé, réseau introuvable (5 GHz ?), pas d'IP ou pas de réponse.
- Un réseau ouvert dans la liste demande deux appuis, pour qu'un appui de trop n'envoie pas le hotspot sur le réseau ouvert de quelqu'un.

## Community Edition, v2026.12.08.2 (décembre 2026) : canaux stable et bêta, retour arrière

**Mises à jour**

- **Corrigé :** *Download failed (HTTP -5)* lors de la mise à jour en ligne. Il redémarre d'abord et télécharge juste après le démarrage.
- **Nouveau :** canaux de mise à jour **stable** (par défaut) et **bêta**. Les bêtas portent `-beta` et sont publiées en pré-release.
- **Nouveau :** choisir et installer n'importe quelle version publiée, même ancienne, depuis le bouton, la page web, la console et l'installateur en ligne. Voir [Mise à jour](update.md).

## Community Edition, v2026.12.08.1 (décembre 2026) : FCS, XLX en DMR, C4FM > DMR

**Nouveaux réseaux**

- **Nouveau, à la demande des utilisateurs :** salons FCS en mode YSF, à côté des réflecteurs YSF. Environ 1400 salons nommés de la liste de xreflector.net, par serveur ou par numéro (`00450` = FCS004-50), salons favoris, à l'écran (*Réflecteurs YSF → Salons FCS*), sur la page web (*Mode YSF → Salons FCS*) et dans la console (`ysf fcs`). La liaison et la liste des salons ont été testées sur des salons réels. Voir [Salons FCS](networks.md#fcs-rooms).
- **Nouveau, à la demande des utilisateurs :** réflecteurs XLX comme réseau DMR : choisissez le réflecteur dans une liste d'environ 900 (numéro, pays, module de démarrage) et le module de A à Z, sans adresse à chercher. La radio parle sur le TG 6, time slot 2 ; les appels privés 4001 à 4026 changent de module. Votre master BrandMeister (ou autre) reste enregistré et revient avec `xlx off`. La connexion et la liaison du module ont été testées sur un réflecteur réel. Voir [Réflecteurs XLX](networks.md#xlx).
- **Nouveau, à la demande des utilisateurs :** mode croisé C4FM > DMR, comme YSF2DMR sur un Pi-Star : une radio Yaesu en DN parle sur un talkgroup DMR par la connexion DMR du hotspot, sans vocodeur et sans perte de qualité (les bits de voix sont déplacés, pas décodés). Le sens DMR vers C4FM a été testé en l'air sur le TG 91 ; une vraie radio Yaesu qui parle vers le DMR reste à tester. Voir [Radio C4FM sur les talkgroups DMR](crossmode.md).

**Guides**

- Nouveau [Premiers pas](quickstart.md) : d'un hotspot neuf au premier appel, pas à pas.
- Nouveau [Modes voix](voice-modes.md) : une courte section par mode avec la programmation de la radio et les écrans.
- Captures de chaque nouvel écran en anglais et en portugais.

**Corrections**

- La page *Mode* affiche sept modes au-dessus de la ligne d'aide, et le message de changement ne tombe plus sur la liste.
- Les titres d'écran longs (par exemple en portugais) utilisent la petite police au lieu d'être coupés.
- Le I majuscule accentué (Í) ne se confond plus avec son accent à l'écran.
- Les compteurs des listes (salons FCS, réflecteurs XLX) sont passés dans le titre, loin de la ligne d'aide.
- C4FM > DMR : une pause jusqu'à 3 s dans l'audio du réseau ne coupe plus un appel en deux, comme pour le DMR, le P25 et le NXDN.
- L'écran ne clignote plus en blanc quand on tourne le bouton après une pause (signalé par un utilisateur) : l'écran n'est plus réinitialisé à ce moment-là et, quand il doit l'être, le rétroéclairage reste éteint jusqu'au retour de l'image.

## Community Edition, v2026.12.07.4 (décembre 2026) : DMR, YSF, D-Star, P25 et NXDN

**Nouveaux modes voix**

- **Nouveau, à la demande des utilisateurs :** le hotspot parle aussi YSF (System Fusion), D-Star, P25 et NXDN. Un seul mode voix est actif à la fois : DMR, YSF, D-Star, P25 ou NXDN, à changer depuis la molette (*Menu → Mode*), la page web ou la console (`mode ysf`) sans redémarrage ; le choix est enregistré. Le tableau de bord a un sélecteur de mode actif, et le tableau de bord et les appels récents indiquent le mode de chaque appel. Voir [Réseaux](networks.md#ysf-system-fusion).
- Réflecteurs YSF : favoris, par pays, par nom ou par numéro à l'écran ; recherche, filtre, favoris ou votre propre hôte sur la page web ; `ysf` sur la console.
- D-Star : liez des réflecteurs DCS, XLX et XRF et leurs modules depuis l'écran, la page web ou la console (`dstar link XLX123 B`). Depuis la radio, le champ UR lie (`XLX123BL`), délie (`       U`), indique le réflecteur lié (`       I`) et lance un test d'écho (`       E`) ; le hotspot répond par un court message texte. L'écran affiche le texte envoyé par la radio. Les réflecteurs REF (DPlus) ne sont pas pris en charge : utilisez le réflecteur XLX ou DCS qui leur est relié. Voir [D-Star](networks.md#d-star).
- P25 (phase 1) et NXDN : le numéro du réflecteur est le talkgroup. Liez-le depuis l'écran, la page web ou la console (`p25`, `nxdn`), avec les favoris et la liste de Pi-Star. NAC P25 (293 par défaut) et RAN NXDN (1 par défaut) ; avec *Suivre le talkgroup de la radio*, appeler un talkgroup depuis la radio le lie et le TG 9999 délie. Voir [P25](networks.md#p25) et [NXDN](networks.md#nxdn).
- L'écran d'appel affiche l'indicatif avec son nom RadioID, le réflecteur ou le talkgroup, et RF ou NET.

**BrandMeister**

- **Nouveau, à la demande des utilisateurs :** page *BM LIVE* à l'écran, comme le Hoseline de BrandMeister : les talkgroups actifs en ce moment sur BrandMeister, les appels en cours d'abord, avec qui parle, le drapeau et depuis quand. Appuyez pour choisir et appuyez sur une ligne pour la lier ; filtre *Mon pays* ou *Tout BrandMeister* (enregistré). Aussi la carte **Talkgroups actifs (BrandMeister)** du tableau de bord et `hose` sur la console. La connexion au flux n'est ouverte que pendant que vous le regardez. Voir [Écrans](screens.md#bm-live).
- **Nouveau, à la demande des utilisateurs :** gestionnaire BrandMeister et TGIF : voir, ajouter et retirer les talkgroups statiques du hotspot et couper les dynamiques depuis la page DMR, la molette (*Talkgroups → Talkgroups statiques (BM)*) ou la console (`bm static|add|del|drop`). Il faut votre clé d'API BrandMeister ou votre jeton TGIF, qui reste sur le hotspot, n'est plus jamais affiché et n'est pas exporté. Pas encore testé sur l'air. Voir [Talkgroups](talkgroups.md#bm-manager).

**Outils**

- **Nouveau, à la demande des utilisateurs :** profils de configuration. Jusqu'à 5 profils nommés, avec le réseau DMR, le serveur et celui de secours, le port, le mot de passe, les options, l'ESSID, les fréquences RX et TX, le color code, la puissance RF, les favoris, « un talkgroup à la fois » et le talkgroup lié. Chargez-en un depuis la molette (*Menu → Profiles*), la page DMR ou la console (`profile list|save|load|rename|del`) : le hotspot se connecte au nouveau serveur et recale le modem sans redémarrage. Les mots de passe des profils ne sont jamais affichés sur la page web ni sur la console. Voir [Réseaux](networks.md).
- **Nouveau, à la demande des utilisateurs :** *Calibrate* dans le menu de la molette : réglez le décalage de fréquence du modem d'après le BER des émissions de votre radio, en direct, avec un historique par pas. Le TX suit du même écart ; un appui enregistre, un appui long annule. Appliqué entre deux émissions, sans redémarrage. *Modem Settings* affiche le BER du dernier appel de votre radio, et les réglages RF s'appliquent sans redémarrage. Console : `calib`, `set rxoffset`, `set txoffset`, `caltx`. L'étalonnage par le BER n'a pas encore été testé sur l'air. Voir [Écrans](screens.md#calibrate).
- **Nouveau, à la demande des utilisateurs :** commandes à distance depuis votre radio (désactivées par défaut). Un appel privé depuis votre propre DMR ID vers 999001 redémarre, 999002 charge le profil suivant, 999003 se reconnecte, 999004 envoie votre indicatif et l'adresse IP en CW, 999005 active ou désactive « un talkgroup à la fois ». Jamais envoyé au réseau ; les autres radios sont ignorées. Console `rfcmd`. Pas encore testé sur l'air. Voir [Talkgroups](talkgroups.md#remote-commands).
- **Nouveau, à la demande des utilisateurs :** test de gigue réseau : 30 pings vers le serveur DMR donnent la latence, la gigue, les pings perdus et un verdict clair (« bon pour la voix », « peut sonner robotique », « mauvais »). Dans la carte **Diagnostics** de *État du système* et avec `jitter` sur la console. Voir [Diagnostics](diagnostics.md).
- **Nouveau, à la demande des utilisateurs :** fichier d'assistance : un seul fichier texte avec la version, l'état, le diagnostic, les compteurs, les réglages et le journal récent, sans aucun mot de passe, clé ni jeton. Téléchargez-le depuis la carte **Diagnostics** ou avec `support` sur la console ; le formulaire de signalement de bug le demande.
- **Nouveau, à la demande des utilisateurs :** page *Appel en direct* (`/live`) : l'appel en cours en plein écran (indicatif, drapeau, nom, lieu, talkgroup et son nom, slot, durée, RF ou réseau, talker alias) et les 10 dernières stations entendues, pour une tablette ou un téléphone. Lien depuis le tableau de bord. Voir [Écrans](screens.md).
- **Nouveau, à la demande des utilisateurs :** rapport de position APRS-IS (désactivé par défaut) : uniquement par internet, jamais en RF. **Messagerie → Position APRS** sur la page web, `aprs` et `aprs now` sur la console. Voir [Réseaux](networks.md).

**Corrections**

- La voix dans n'importe quel mode, pas seulement en DMR, garde le CPU à pleine vitesse dans les profils d'énergie *balanced* et *saver*.
- Les appels P25 et NXDN venant de réflecteurs lointains ne se coupent plus en plein de petits appels : jusqu'à 3 s de gigue réseau sont tolérées.
- La recherche Wi-Fi ne trouvait aucun réseau quand le hotspot n'était pas connecté (signalé par un utilisateur) : les tentatives de reconnexion interrompaient la recherche. La recherche les met maintenant en pause, et une recherche ratée est relancée.
- BM LIVE garde sa pile en PSRAM : environ 9 Ko de RAM interne en plus quand la page est ouverte, à côté du DMR et du TLS.

**Ce qui a été testé**

- Testé sur un hotspot T-Display-S3 : les profils, les écrans *Calibrate* et *Profiles*, le test de gigue, le fichier d'assistance (aucun secret dedans), l'état APRS-IS, BM LIVE avec le filtre par pays, YSF (liste et liaison à deux réflecteurs), D-Star (liaisons DCS et XRF), des appels P25 et NXDN du réseau joués sur la radio, et le passage entre DMR et chaque mode sans redémarrage.
- Pas encore testé sur l'air, faute de radio de ce mode ou de clé d'API personnelle : les appels depuis une radio YSF, D-Star, P25 ou NXDN, les commandes UR et le test d'écho D-Star, l'étalonnage par le BER, les commandes à distance depuis la radio et le gestionnaire BrandMeister / TGIF. Si vous les essayez, dites-nous comment ça s'est passé dans [Aide](help.md).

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
