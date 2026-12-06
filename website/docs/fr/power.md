# Alimentation et batterie

Le hotspot tient longtemps sur sa batterie lorsqu'il ne travaille pas intensément. Trois profils :

| Profil | CPU | Wi-Fi | À utiliser quand |
|---|---|---|---|
| `performance` | 240 MHz en permanence | ne se met jamais en veille | Branché sur secteur, latence la plus faible |
| `balanced` (par défaut) | 240 MHz en activité, 80 MHz au repos | veille légère du modem | Usage quotidien |
| `saver` | comme balanced | veille profonde au repos | Longues journées sur batterie. Les premiers paquets d'un appel peuvent arriver en retard : lors de nos tests, l'audio réseau présentait plus de coupures |

*En activité* signifie un appel sur la radio ou depuis le réseau, quelqu'un qui utilise la page web ou la console,
ou une mise à jour. Après 20 secondes sans rien de tout cela, le hotspot est *au repos*.

Changez-le avec `power saver` sur la console. `status` indique le profil, la fréquence du CPU et si
le hotspot est au repos.

## Batterie

La page *System* affiche la tension, la charge et, après environ 10 minutes sur batterie, une estimation
du temps restant (*~3h20 left*). La console l'a aussi : `status` → `battery.remaining_min`.

- **Battery saver** (menu de la molette, activé par défaut) : sur batterie, la luminosité *fort* devient
  *moyen* ; elle revient à fort quand vous branchez le câble.
- **Avertissements** à 15 % et 5 % : un message à l'écran, une ligne dans le journal et, si MQTT est
  activé, un événement.

## Plus d'autonomie

- Écran : menu de la molette → *Brightness* (fort, moyen, faible ; enregistré), *Battery saver*, *Screen off* (tournez ou appuyez sur la molette pour le rallumer) ou *Screen timeout* (aussi sur le tableau de bord web).
- Services que vous n'utilisez pas (MQTT, DAPNET, Telegram, WireGuard) : laissez-les désactivés.
- Puissance RF : la valeur la plus faible qui atteint votre radio est largement suffisante pour un hotspot de poche.
