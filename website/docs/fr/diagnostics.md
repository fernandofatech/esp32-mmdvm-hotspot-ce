# Diagnostics

## `diag` : le contrôle rapide

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` signale quelque chose qui mérite un coup d'œil. Chaque ligne :

| Ligne | À regarder |
|---|---|
| Wi-Fi | Signal : mieux que −60 dBm est bon, en dessous de −72 dBm attendez-vous à des coupures audio |
| DNS | Si le nom du master est résolu. Un échec ici vient de votre internet ou du DNS, pas du réseau |
| Network | État de connexion, ainsi que l'étape et l'ancienneté du dernier refus (voir [Réseaux](networks.md#login-problems)) |
| Latency | Temps de ping vers le master. Au-delà de 250 ms, le réseau est loin ou internet est chargé |
| Audio | *Underruns* : le modem a manqué de trames de voix au milieu d'un appel (audio haché). *Dropped* : notre file d'attente a débordé. *Overlapping* : un second flux est arrivé pendant la lecture d'un autre et a été ignoré |
| Modem | La version du firmware MMDVM_HS. « no answer » signifie que la carte ne dialogue pas avec l'ESP32 |
| Memory | La RAM interne libre la plus basse depuis le démarrage. En dessous de 20 Ko, les problèmes commencent |
| Security | Des paquets provenant d'adresses autres que celle du master ont été ignorés |

## `stats` : les compteurs

`stats` affiche du JSON avec tout ce qui s'est passé depuis le démarrage :

| Champ | Signification |
|---|---|
| `server`, `master_ip`, `connected_s` | Où, quelle adresse, connecté depuis combien de temps |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Historique des connexions |
| `dns_failures` | Résolutions du nom du master qui ont échoué |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive et temps d'aller-retour |
| `rx_packets`, `tx_packets`, `tx_errors` | Paquets provenant du master et envoyés vers lui |
| `foreign_packets` | Paquets provenant d'autres adresses (ignorés) |
| `net_calls`, `net_frames` | Appels et trames de voix reçus du réseau |
| `net_queue_drops`, `net_contention` | Trames perdues à cause d'une file pleine, flux superposés ignorés |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Coupures audio côté radio, réponses d'état du modem jamais reçues, taille de la file du modem |

## Journaux

- Console : `log on` pour le journal en direct, `logs 100` pour les dernières lignes.
- Page web : *Serial Monitor*.
- MQTT : chaque appel et chaque événement est publié lorsque MQTT est configuré.

## Test de gigue réseau

!!! tip "Demandé par les utilisateurs"
    Votre connexion internet suffit-elle pour le DMR ? Le hotspot envoie un ping au master DMR une
    fois par seconde pendant 30 secondes et répond en termes simples.

Lancez-le depuis la page web (**Informations → État du système**, carte **Diagnostic**, *Lancer le
test de gigue*) ou avec `jitter` sur la console série : le résultat arrive après une trentaine de
secondes, et `jitter result` l'affiche de nouveau plus tard.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Verdict | Quand |
|---|---|
| Bon pour la voix | Moins de 2 % perdus, moyenne sous 200 ms et gigue sous 40 ms |
| Peut sonner robotique | Jusqu'à 10 % perdus, moyenne jusqu'à 400 ms ou gigue jusqu'à 100 ms |
| Mauvais | Pire que cela, ou aucune réponse |

La *gigue* (jitter) mesure combien le temps d'aller-retour change d'un ping au suivant. Le hotspot
garde un peu d'audio en mémoire tampon, donc un chemin stable compte plus qu'un chemin rapide. Lancez
le test quand personne ne parle. Il faut une connexion à un master Homebrew (pas sur un relais
ESP-NOW).

## Fichier d'assistance

!!! tip "Demandé par les utilisateurs"
    Un seul fichier avec tout ce qu'il faut pour vous aider, sans danger à partager.

**Informations → État du système → Diagnostic → Télécharger le fichier d'assistance** télécharge
`support-<indicatif>-<version>-<date>.txt` avec la version, la carte, la durée de fonctionnement et la
raison du dernier redémarrage, la sortie de `status`, `diag` et `stats`, le dernier test de gigue,
l'état APRS, tous les réglages et le journal récent. Chaque mot de passe, clé et jeton (Wi-Fi, web,
DMR, MQTT, Telegram, DAPNET, WireGuard, OTA) est remplacé par *(set, redacted)* : selon le nom et
selon une liste fixe, de sorte qu'un réglage ajouté plus tard est aussi couvert. Le fichier contient
encore votre indicatif, votre ID DMR, les noms des réseaux Wi-Fi, la position et les adresses IP :
relisez-le avant de le publier et retirez ce que vous voulez. `support` sur la console affiche le
même texte.

## Signaler un problème

Merci de joindre à l'[issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) la sortie de `status`, `diag` et `stats`, ainsi que `logs 100` autour du moment où le
problème s'est produit.
Elles ne contiennent aucun mot de passe. Masquez vos adresses IP si vous préférez.
Le plus simple : joignez le [fichier d'assistance](diagnostics.md) décrit plus haut, il contient tout cela.
