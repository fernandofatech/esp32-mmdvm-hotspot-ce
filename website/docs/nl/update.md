# Bijwerken

De hotspot werkt zichzelf bij vanaf de [releases](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
van dit project: geen computer en geen bestand om te downloaden. Hij heeft wel internet via zijn wifi
nodig.

## Kanalen: stable en beta {#channels-stable-and-beta}

| Kanaal | Wat je krijgt | Versie ziet eruit als |
|---|---|---|
| **Stable** (standaard) | Versies die door meer mensen in de lucht zijn getest. Aanbevolen voor iedereen. | `v2026.12.08.2` |
| **Beta** | Testversies met de nieuwste wijzigingen, gepubliceerd voordat ze stable worden. Nieuwere stable versies verschijnen hier ook. | `v2026.12.09.1-beta` |

Het kanaal bepaalt alleen welke versie de hotspot aanbiedt als *de update*. Je kunt altijd elke
vermelde versie met de hand installeren, uit beide kanalen.

Wissel het kanaal met de draaiknop (bovenste regel van de updatepagina), op de webpagina (*Update
channel*) of in de console (`update channel beta`). Een betabuild start uit zichzelf op het
betakanaal.

!!! tip "Een probleem gevonden in een beta?"
    Open een [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) met de
    versie (bijvoorbeeld *v2026.12.09.1-beta*) en wat er gebeurde. Teruggaan naar de stable versie
    kost een minuut (zie hieronder).

## Met de draaiknop

Menu → **Firmware update**. De pagina toont:

- de versie op de hotspot en de status (*Up to date*, *Update available: vX*, ...);
- **Channel: Stable / Beta**, de eerste regel: druk om hem te wisselen;
- de versies die GitHub voor dit bord heeft, nieuwste eerst, elk met *stable* of *beta* en
  *installed*, *newest* of de datum.

Draai naar een versie en druk: de hint verandert in *PUSH AGAIN TO INSTALL vX*. Druk nog een keer. De
hotspot herstart, downloadt de versie meteen na het opstarten (ongeveer een minuut, *niet
uitschakelen*) en herstart daarna opnieuw met de nieuwe versie.

Staat er een update klaar, dan zegt het menu-item zelf *Firmware update: vX ready*.

## Terug naar een eerdere versie (rollback) {#rollback}

Kies een oudere versie in dezelfde lijst (draaiknop, webpagina of `update install <version>`). Die
wordt precies zo geïnstalleerd als een update. De instellingen blijven bewaard.

!!! note "Versies van vóór v2026.12.08.2"
    Die hebben geen kanalen en geen versielijst. Ga je terug naar een van die versies, dan brengt de
    eigen update je naar de nieuwste **stable** versie; gebruik voor een beta of een andere versie de
    [online installer](web-installer.md) zonder te wissen.

## Vanaf de webpagina

*Menu → System → Firmware*. De kaart **ESP32 firmware** toont de versie, de keuzelijst **Update
channel** en de nieuwste versie van het kanaal (*Check now* vraagt het GitHub opnieuw). *Install the
update and restart* installeert hem. **Choose a version (rollback)** toont elke versie met een knop
*Install*. De pagina volgt de voortgang en laadt opnieuw als de hotspot terug is.

*Other update options* bevat de oudere manieren: een `.bin`-bestand uploaden, de originele firmware
van PD2EMC & PD8JO installeren, of (ETH-Elite) de fabrieksimage.

## Vanuit de console

```text
update                    # state: this build, channel, newest of the channel
update check              # ask GitHub now
update list               # every version for this board, stable and beta
update channel stable     # or: update channel beta
update install            # the newest version of the channel
update install v2026.12.07.4   # exactly this version (newer or older)
```

## Vanuit de browser

De [online installer](web-installer.md) heeft een keuzelijst **Version**: nieuwste stable
(aanbevolen), nieuwste beta, oudere versies en de ontwikkelbuild. Wis niet als je je instellingen
wilt houden.

## Welke versie heb ik?

De versie (bijvoorbeeld *v2026.12.08.2*) staat in grote letters op het scherm telkens als de hotspot
opstart, linksonder in de menu's van de draaiknop, in *Menu → Credits*, in de voettekst van elke
webpagina, en met `version` in de seriële console. Vermeld hem als je een probleem meldt.

## Wat er gebeurt, en wat veilig is

- **Eerst herstart hij.** HTTPS heeft intern geheugen nodig dat een hotspot die al uren draait niet
  meer in één stuk heeft (dat was de fout *Download failed (HTTP -5)*). Daarom bewaart de hotspot het
  verzoek, herstart en downloadt meteen na het opstarten, voordat het DMR-netwerk en de modem dat
  geheugen innemen. Daarna herstart hij in de nieuwe versie.
- De firmware wordt in de **andere** applicatieslot geschreven; de draaiende versie blijft onaangeroerd
  tot de nieuwe compleet en gecontroleerd is. Een mislukte of onderbroken download verandert niets:
  de hotspot start gewoon met de versie die hij had en laat zien waarom. Probeer het opnieuw.
- Een bestand dat voor een ander bord is gebouwd wordt geweigerd voordat er iets wordt geschreven
  (*Wrong firmware*).
- Instellingen (wifi, roepnaam, netwerk, favorieten) blijven bewaard.
- Builds die je zelf uit de broncode maakt heten `dev` en zien elke release als nieuwer.

!!! warning "Dual boot met de fabrieksfirmware"
    Bewaar je de firmware van de verkoper in de eerste slot en draai je deze vanuit de tweede
    ([Installeren → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), dan schrijft een
    update in de eerste slot en **vervangt hij de fabrieksfirmware**. Bewaar je volledige back-up
    (`read_flash 0 ALL`): daarmee kun je de fabrieksfirmware altijd terugzetten, of herstel hem vanuit
    de [online installer](web-installer.md).

## Versienummers

`vJAAR.MAAND.DAG.N`: de datum van de release en het volgnummer op die dag. Een beta krijgt `-beta`
erbij (`-beta.2` voor een tweede). Hetzelfde nummer zonder `-beta` is nieuwer dan de beta: de beta is
stable geworden. Releases worden gemaakt door een tag te pushen; de CI bouwt beide borden, publiceert
beta's als pre-releases en ververst de versielijst van de installer.

## Andere manieren

- **Browserinstaller:** installeer opnieuw en kies ervoor *niet* te wissen: de instellingen blijven
  bewaard.
- **Releasebestanden:** `esptool write_flash 0x10000 <board>-app.bin`.
