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

## Signaler un problème

Merci de joindre à l'[issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) la sortie de `status`, `diag` et `stats`, ainsi que `logs 100` autour du moment où le
problème s'est produit.
Elles ne contiennent aucun mot de passe. Masquez vos adresses IP si vous préférez.
