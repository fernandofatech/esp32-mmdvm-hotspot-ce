# Hulp en veelgestelde vragen

## Waar je terechtkunt

| Je wilt | Ga naar |
|---|---|
| Een vraag stellen, een tip delen | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Iets melden dat niet werkt | [Nieuwe issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Een functie voorstellen | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Je bouwwerk laten zien | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Een beveiligingsprobleem melden | [Privé-advisory](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Elke taal is welkom. Voeg de uitvoer van `diag` toe (USB-console, of **Run diag** in de
[online installer](web-installer.md)): dat beantwoordt de meeste vragen in één keer.

Voeg bij een bugmelding het supportbestand toe: **Informatie → Systeemstatus → Diagnose → Supportbestand downloaden** (of `support` in de console). Het bevat de versie, `diag`, `stats`, de instellingen en het recente log, met alle wachtwoorden verwijderd ([Diagnose](diagnostics.md)).

## Veelgestelde vragen

??? question "Welke DMR-netwerken worden ondersteund?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) en XLX-reflectors:
    ze spreken allemaal hetzelfde Homebrew-protocol. BrandMeister is tot nu toe het meest in de lucht
    getest; meldingen van de andere netwerken zijn van harte welkom. Zie [Netwerken](networks.md).

??? question "Is dit de officiële firmware?"
    Nee. Het is een community-editie gebouwd op het werk van PD2EMC & PD8JO, die er niet
    verantwoordelijk voor zijn. Problemen met deze editie horen in onze issues, niet bij hen.

??? question "Hoe open ik het dashboard zonder het IP-adres te kennen?"
    Druk de draaiknop in → *Web page (QR code)* en richt de camera van je telefoon op het scherm. Het
    adres staat ook op de statuspagina (draai aan de knop) en op `http://<hostname>.local/`.

??? question "Het scherm blijft donker na het inschakelen"
    Draai aan de knop of druk hem in: het scherm kan uit staan (menu → *Screen off*) of slapen
    (*Screen timeout*). Versies van vóór de update van de draaiknop konden na een koude start ook
    donker blijven tot de volgende keer uit- en aanzetten: werk de firmware bij. Wordt het scherm zwart
    terwijl de hotspot gewoon doorwerkt, zie dan [Problemen oplossen](troubleshooting.md) (opgelost in
    v2026.12.07.3).

??? question "Hoe werk ik de firmware bij?"
    Vanaf de hotspot zelf, geen computer nodig: druk de draaiknop in → *Firmware update*, of gebruik
    de webpagina *Firmware*, of `update install` in de console. Zie [Bijwerken](update.md).

??? question "Kan de webpagina in mijn taal?"
    Ja: Engels, Spaans, Portugees, Italiaans, Frans, Japans, Nederlands en vereenvoudigd Chinees. Gebruik de keuzelijst
    rechtsboven op elke pagina; standaard volgt hij de taal van de browser.

??? question "Hoe wissel ik tussen mijn wifi thuis en mijn telefoon?"
    Sla beide op (web *WiFi Config*, console `wifi add` of de installer). Onderweg vindt de hotspot
    zelf het netwerk dat binnen bereik is; om er een te forceren druk je de draaiknop in → *Wi-Fi
    networks* en druk je op het netwerk.

??? question "Werkt het met mijn portofoon?"
    Met elke DMR-portofoon (Tier II). Programmeer een simplexkanaal met de frequentie van de hotspot,
    dezelfde colour code en **tijdslot 2**.

??? question "Simplex of duplex? Welk tijdslot?"
    De ondersteunde hats zijn simplex (MMDVM_HS met één ADF7021), dus de hotspot werkt op tijdslot 2.

??? question "En D-Star, YSF, P25 en NXDN?"
    YSF (System Fusion), D-Star, P25 en NXDN werken: kies er een als actieve modus op het scherm, de
    webpagina of de console, en kies een reflector of talkgroup (zie [YSF](networks.md#ysf-system-fusion),
    [D-Star](networks.md#d-star), [P25](networks.md#p25) en [NXDN](networks.md#nxdn)). Er is steeds één
    modus actief en wisselen vraagt geen herstart.
    De netwerkkant van de vier modi is getest; oproepen vanaf een YSF-, D-Star-, P25- of NXDN-portofoon
    zijn nog niet in de lucht getest, dus meldingen zijn welkom.

??? question "Hoe wissel ik van talkgroup zonder de portofoon?"
    Op het scherm (pagina TALKGROUPS), op de webpagina, of met `tg 91` in de console. Om alles los te
    koppelen: druk de draaiknop in → *Disconnect TG (4000)*. Zie [Talkgroups](talkgroups.md).

??? question "Ik koppelde een talkgroup en na een tijdje werd het stil"
    Dynamische talkgroups verlopen na een tijd zonder dat jij erop uitzendt (het netwerk bepaalt hoe
    lang). Koppel hem opnieuw, of maak hem statisch in de selfcare-pagina van het netwerk.

??? question "Kan ik terug naar de fabrieksfirmware?"
    Ja: [online installer](web-installer.md) → *Factory firmware*. Of houd beide geïnstalleerd en
    wissel met `tools/slot.py` ([Installeren](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "Raak ik mijn instellingen kwijt als ik bijwerk?"
    Nee, zolang je niet voor *Erase device* kiest. De webupdate (*Firmware*) en
    `write_flash 0x10000 <board>-app.bin` bewaren ze.

??? question "Kan hij de hotspot van mijn telefoon gebruiken?"
    Ja: sla hem op als een van de zes wifi-netwerken. Zet op een iPhone *Maximaliseer compatibiliteit*
    aan (2,4 GHz). De hotspot probeert de opgeslagen netwerken op volgorde.

??? question "Ik heb twee hotspots op hetzelfde DMR ID"
    Geef elk een eigen ESSID (`set essid 1`, `set essid 2`), anders gooit het netwerk er een van af.

??? question "Welke frequentie moet ik gebruiken?"
    Een die het bandplan van je land voor hotspots toestaat, uit de buurt van repeateringangen en
    satellietsegmenten. Twijfel je, vraag het dan aan je landelijke vereniging (in Nederland de VERON, in België de UBA).

??? question "Hoe lang gaat de accu mee?"
    Dat hangt af van de accu en het gebruik. Het profiel `balanced` (standaard) en een minder fel
    scherm helpen; zie [Voeding en accu](power.md).

??? question "Mag ik hotspots met deze firmware verkopen?"
    Niet zonder schriftelijke toestemming van PD2EMC & PD8JO: de licentie is niet-commercieel. Zie
    [Credits en licentie](credits.md).

Kom je er nog steeds niet uit? Zie [Problemen oplossen](troubleshooting.md) en
[Diagnose](diagnostics.md), en stel daarna je vraag in
[Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
