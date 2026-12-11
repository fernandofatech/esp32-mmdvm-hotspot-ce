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

### Calibration

La charge est calculée à partir de la tension de la cellule, et chaque appareil la lit un peu
différemment : l'ADC de l'ESP32 et le diviseur de tension ont des tolérances. Un appareil
fraîchement chargé pouvait afficher *86 %*. Chaque appareil garde donc un facteur de correction,
obtenu de trois façons :

- **Tout seul :** après 3 heures ou plus sur USB, la charge est terminée. Quand vous débranchez, le
  hotspot attend 2 minutes, fait la moyenne d'une minute de mesures et la prend comme pleine. Il le refait
  après chaque charge longue et fait la moyenne avec la valeur précédente, ce qui suit le
  vieillissement de la cellule.
- **Batterie pleine :** pour le faire tout de suite, chargez complètement, débranchez l'USB et
  choisissez *Batterie pleine (calibrer)* dans le menu de la molette, le bouton de la page *System*
  du web ou `set batcal full` dans la [console](console.md). Cela prend environ 3 minutes ; gardez l'USB
  débranché.
- **Avec un multimètre (le plus exact) :** sur batterie, mesurez la cellule et tapez
  `set batcal 4.07` (votre mesure) dans la console. La calibration automatique ne la remplace jamais.

Les mesures prises pendant que le hotspot émet sont écartées : la tension baisse avec le courant plus
fort, et la charge perdait quelques % à chaque appel. `get batcal`, la page *System* et `status` →
`battery.cal` / `battery.cal_src` montrent le facteur et son origine. `set batcal default` (ou
*Reset to default* sur la page web) supprime la correction. Le facteur est rangé avec les réglages
matériels (NVS `hwcal`, comme le firmware d'origine), donc une remise à zéro le conserve.

### Batterie vide

Quand l'élément reste à 3,30 V (0 %) pendant 20 secondes sur batterie, le hotspot affiche « Vide, extinction », l'inscrit au journal, envoie `battery_shutdown` en MQTT et passe en sommeil profond, le modem maintenu en reset. Vider l'élément jusqu'au bout ne mènerait qu'à une suite de redémarrages. Pour le relancer, branchez l'USB et appuyez sur l'un des boutons.

Sans élément (carte seule sur USB), le hotspot affiche **USB** et ne donne aucune alerte batterie. Sur le port d'un ordinateur, l'USB est détecté par le port lui-même : un élément plein sur un ordinateur affiche donc toujours USB. Sur un chargeur secteur, c'est toujours la tension qui décide.

## Plus d'autonomie

- Écran : menu de la molette → *Brightness* (fort, moyen, faible ; enregistré), *Battery saver*, *Screen off* (tournez ou appuyez sur la molette pour le rallumer) ou *Screen timeout* (aussi sur le tableau de bord web).
- Services que vous n'utilisez pas (MQTT, DAPNET, Telegram, WireGuard) : laissez-les désactivés.
- Puissance RF : la valeur la plus faible qui atteint votre radio est largement suffisante pour un hotspot de poche.
