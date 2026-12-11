---
description: "Exemples de codeplugs et de réglages pour utiliser une radio DMR, C4FM, D-Star, P25, NXDN ou M17 avec l'ESP32 MMDVM Hotspot CE : YAML qdmr, CSV pour le CPS OpenGD77 et tableaux de réglages."
---

# Codeplugs prêts

!!! warning "Exemples : vérifiez avant d'écrire dans votre radio"
    Ces fichiers sont des points de départ, pas des codeplugs finis. Ouvrez-les dans le logiciel de
    programmation, vérifiez chaque valeur (fréquence, code couleur, votre ID) et seulement ensuite
    écrivez-les dans la radio. Gardez une sauvegarde du codeplug qui est dans votre radio aujourd'hui.

Chaque fichier utilise les **valeurs d'usine** du hotspot : **434,000 MHz** en simplex, **code couleur
1**, **time slot 2**. Si vous avez changé la fréquence ou le code couleur dans la configuration du
hotspot, changez-les aussi dans le fichier (menu de la molette → *Réglage radio* affiche les valeurs dont
la radio a besoin). Remplacez les valeurs d'exemple **1234567** (DMR ID) et **N0CALL** (indicatif) par
les vôtres.

## DMR { #dmr }

Tous les fichiers DMR contiennent les mêmes canaux, tous sur la fréquence du hotspot, TS2, code couleur 1 :

| Canal | Contact d'émission | À quoi il sert |
|---|---|---|
| HS TG91 World | TG 91, appel de groupe | BrandMeister mondial |
| HS TG724 Brazil | TG 724, appel de groupe | BrandMeister Brésil (remplacez-le par le TG de votre pays) |
| HS TG9 Local | TG 9, appel de groupe | Local : reste sur le hotspot |
| HS XLX TG6 | TG 6, appel de groupe | Un [réflecteur XLX](dmr.md#xlx) comme réseau DMR |
| HS Parrot 9990 | 9990, appel privé | Parrot BrandMeister : rejoue ce que vous dites |
| HS Unlink 4000 | 4000, appel privé | Retire les talkgroups dynamiques |

La liste de groupes en réception *Hotspot RX* contient les TG 9, 91, 724 et 6 : vous les entendez donc
tous sur n'importe lequel des canaux. Tous les canaux utilisent le niveau de puissance le plus bas : la
radio est à côté du hotspot.

Vous n'avez pas besoin d'un canal par talkgroup : le hotspot peut lier n'importe quel talkgroup pour vous
depuis le menu de la molette (voir [Talkgroups](../talkgroups.md)), et vous parlez sur un seul canal.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 et d'autres) { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) est un logiciel de programmation gratuit pour Linux, Windows et
macOS qui écrit un même format de codeplug vers de nombreuses radios : AnyTone AT-D878UV, AT-D868UVE,
AT-D578UV, AT-D168UV, TYT MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity
GD-77, GD-73, Baofeng RD-5R et DM-32UV, BTECH DMR-6x2 et les radios avec le firmware OpenGD77 ou
OpenUV380 (la liste complète est dans le README de qdmr).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Ouvrez qdmr, *File → Open*, choisissez le fichier.
2. Dans *Radio IDs*, remplacez `1234567` / `N0CALL` par votre DMR ID et votre indicatif.
3. Vérifiez la fréquence et le code couleur des six canaux.
4. *Device → Write codeplug* : qdmr détecte la radio et ajoute les réglages propres à la radio qui ne
   sont pas dans le fichier.

Le fichier a été vérifié par rapport au manuel de qdmr (format de codeplug, version 0.14.0 du format) et
à ses fichiers d'exemple. Les limites de certaines radios (longueur des noms de canaux, nombre de zones)
sont gérées par qdmr au moment de l'écriture.

### CPS OpenGD77 (CSV) { #opengd77 }

Le CPS OpenGD77 importe et exporte un codeplug sous forme de quatre fichiers CSV. Ces fichiers suivent
les colonnes que lit le CPS (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`) :

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(les quatre fichiers dans un zip), ou un par un :
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Lisez le codeplug de la radio dans le CPS OpenGD77 et enregistrez-le (votre sauvegarde).
2. Décompressez les quatre fichiers dans un dossier vide.
3. Utilisez le menu CSV du CPS. **Import** remplace tous les canaux, contacts, listes de TG et zones par
   ceux du dossier ; **Append** les ajoute à ce que vous avez. Le libellé du menu change selon les
   versions du CPS : cherchez *CSV*.
4. Votre DMR ID et votre indicatif sont dans les réglages généraux du CPS, pas dans les fichiers CSV.
5. Écrivez le codeplug dans la radio.

### CPS AnyTone et CPS TYT

Les dispositions CSV des logiciels de programmation AnyTone et TYT changent selon les versions du CPS et
les modèles de radio, et nous n'avons pas pu confirmer une disposition qui s'importe partout : il n'y a
donc pas de CSV pour eux ici. Utilisez qdmr (il écrit directement dans les radios AnyTone et TYT), ou
tapez les six canaux à la main à partir du tableau ci-dessus : cela prend quelques minutes. Le pas à pas
pour chaque radio est sur la [page DMR](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN et M17 { #other-modes }

Ces radios se configurent en général sur la radio elle-même, ou leur logiciel de programmation n'a pas de
format d'import que nous ayons pu vérifier. Programmez un canal avec ces valeurs :

| Mode | Fréquence | Mode sur la radio | Code d'accès | Autres champs |
|---|---|---|---|---|
| C4FM | 434,000 MHz simplex | DN (numérique bande étroite) | DG-ID 00 (TX et RX) | aucun ; Wires-X non utilisé. Voir [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434,000 MHz simplex (duplex désactivé) | DV, mode DR | aucun | MY = votre indicatif, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. Voir [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434,000 MHz simplex | P25 conventionnel (phase 1) | NAC 293 | Talkgroup = le numéro du réflecteur P25, unit ID = votre DMR ID. Voir [P25](p25.md#setting-up-the-radio) |
| NXDN | 434,000 MHz simplex | NXDN 4800 (6,25 kHz) conventionnel | RAN 1 | Appel de groupe vers le numéro du réflecteur NXDN, votre NXDN ID. Voir [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434,000 MHz simplex | M17 | CAN 0 | Source = votre indicatif, destination `ALL`. Voir [M17](m17.md#setting-up-the-radio) |

`CALL` représente l'indicatif du hotspot, complété par des espaces pour que la lettre du module soit le
8e caractère.

## Vous avez trouvé une erreur ?

Si un fichier ne s'est pas importé dans votre logiciel, ou si une radio a eu besoin d'autre chose,
dites-le-nous dans [Aide](../help.md) avec le modèle de la radio et la version du logiciel. Les
corrections sont les bienvenues.
