# Réseaux

Tous les réseaux ci-dessous parlent le même protocole **Homebrew (MMDVM)**, le hotspot se connecte donc à chacun
de la même façon : seuls l'hôte, le port, le mot de passe et les options changent. Sur la page web
(*DMR Mode → DMR Network*), choisissez un master dans la liste et le port ainsi que le mot de passe public sont
renseignés pour vous.

| Réseau | Port | Mot de passe | Options (RPTO) | Remarques |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personnel : *SelfCare → Hotspot Security* | Non utilisées : définissez les talkgroups statiques dans SelfCare | Choisissez le master de votre pays (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personnel : *tgif.network → User Security* | Non utilisées | Hôte `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italie : `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Les options sont prises en charge en totalité. |
| **ADN Systems** | 62031 | `passw0rd` | Même syntaxe que FreeDMR | Hôtes `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Les masters sont indiqués par des adresses IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hôtes `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Réflecteurs XLX** | **62030** | `passw0rd` | Non utilisées | Saisissez l'IP du réflecteur comme serveur personnalisé. |

Sources : la [liste d'hôtes DMR de Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), les sites web des
réseaux et le code source de [DMRGateway](https://github.com/g4klx/DMRGateway). Les hôtes changent : si un
master cesse de répondre, consultez la page du réseau lui-même.

## Master de secours

*Fallback server* accepte un second master **du même réseau**. Lorsque les tentatives de connexion échouent sur
le premier, le hotspot passe au second et l'indique dans le journal. Laissez-le vide pour rester sur un seul.

## Options (RPTO) { #options-rpto }

Le champ *Options* est envoyé après la connexion, exactement comme saisi (255 caractères au maximum). C'est ainsi que
FreeDMR, ADN, DMR+ et SystemX définissent les talkgroups statiques, le réflecteur par défaut, la langue des
annonces vocales, etc. BrandMeister et TGIF l'ignorent.

Exemple pour FreeDMR, TG 91 statique sur le slot 2, un seul talkgroup à la fois, minuterie de 10 minutes :

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problèmes de connexion { #login-problems }

Lorsque le master refuse le hotspot, il répond *NAK* ; la console (`diag`) et le journal indiquent à quelle
étape, et ce que cela signifie habituellement :

| Refusé à l'étape | Cause habituelle |
|---|---|
| Login | L'ID DMR (ou ID + ESSID) n'est pas connu ou pas autorisé sur ce réseau |
| Password | Mauvais mot de passe du hotspot. BrandMeister et TGIF utilisent le mot de passe personnel de leur page self-care, pas le mot de passe de votre compte |
| Configuration | Cet ID est déjà connecté depuis un autre hotspot : donnez à chaque hotspot son propre ESSID |
| Running | Le master a coupé la session : souvent le même ID connecté ailleurs |
| No answer | L'hôte est erroné, hors service ou bloqué par votre accès internet : ce n'est pas un problème de mot de passe |
