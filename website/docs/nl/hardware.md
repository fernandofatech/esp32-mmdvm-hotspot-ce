---
description: "Bouw je eigen ESP32 MMDVM-hotspot: LilyGO T-Display-S3, een MMDVM_HS-hat, antenne, accu en behuizing, of de CE Pocket-print."
---

# Zelf bouwen

!!! tip "Op verzoek van gebruikers"
    Deze pagina is geschreven op verzoek van gebruikers die de hotspot zelf wilden bouwen.

De hotspot bestaat uit twee printen die via een seriële lijn met elkaar praten: een **ESP32-S3 met een kleurenscherm** waarop
deze firmware draait (wifi, netwerk, scherm, webpagina) en een **MMDVM_HS-modem** die het radiogedeelte doet
(dezelfde modem als in Pi-Star-hotspots). Je kunt ze los kopen en met acht draadjes verbinden,
of de kant-en-klare pocket-hotspot kopen waar ze allebei al in zitten.

## Hoe het werkt

![Hoe de hotspot werkt: portofoon, modem, ESP32-S3, wifi en het DMR-netwerk](../assets/diagrams/architecture.svg)

Wat elk onderdeel doet:

| Onderdeel | Taak |
|---|---|
| **DMR-portofoon** | Je portofoon of mobilofoon, geprogrammeerd met de frequentie, colour code, slot en talkgroup van de hotspot ([Instellen](setup.md)). |
| **MMDVM_HS-modem** | Ontvangt en zendt DMR op UHF met heel laag vermogen (een paar milliwatt, voor dezelfde kamer of hetzelfde huis). De STM32 erop draait de open MMDVM_HS-firmware van CA6JAU en zet RF om in DMR-frames en terug. |
| **ESP32-S3** | Draait deze firmware: praat via de seriële lijn met de modem, logt via wifi in op het DMR-netwerk, stuurt de spraakframes in beide richtingen door, tekent het scherm en serveert de webpagina. |
| **Scherm en knop** | Tonen wie er praat, de netwerkstatus en het menu; met de knop bedien je alles zonder telefoon ([Schermen](screens.md)). |
| **Accu** | Optioneel. De T-Display-S3 laadt hem op via USB en meet de spanning ([Voeding](power.md)). |
| **DMR-netwerk** | De hotspot logt in zoals elke Homebrew-repeater ([Netwerken](networks.md)). |

Een verbinding, stap voor stap: je drukt de PTT van de portofoon in → de modem ontvangt het RF-signaal en geeft DMR-frames aan
de ESP32 → de ESP32 stuurt ze via internet naar het netwerk → het netwerk stuurt ze naar
iedereen op de talkgroup. Verbindingen vanaf het netwerk volgen dezelfde weg in omgekeerde richting en
komen via de modem in je portofoon uit.

## Optie 1: de kant-en-klare pocket-hotspot

Een pocket-hotspot met een kleurenscherm van 1,9", een draaiknop en een accu wordt online verkocht, meestal omschreven als
"ESP32 MMDVM hotspot 1.9 inch LCD". Binnenin zit hetzelfde ontwerp als bij optie 2: een ESP32-S3-module
met de pinout van de LilyGO T-Display-S3 (gemarkeerd "JumboSPOT ESP32 V1.0") en een MMDVM_HS-simplexmodem.
Deze firmware draait erop: installeer hem via de pagina [Installeren](install.md).

!!! warning
    Die apparaten worden door derden verkocht met een aangepaste kopie van de firmware van PD2EMC en PD8JO,
    zonder toestemming van de auteurs (zie [Credits](credits.md)). Dit project verkoopt
    niets en heeft geen band met die verkopers. Bouw hem als het kan zelf.


!!! info "Uitverkocht (december 2026)"
    De gebruikelijke AliExpress-aanbieding van dit model is uitverkocht, dus links die je vindt werken misschien niet meer. Veel exemplaren draaien al met deze firmware, en de gemeenschap heeft de verkoper gevraagd hem terug te brengen. Bouw er intussen zelf een (optie 2) of gebruik de open printplaten van dit project ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    Hij werd verkocht door [Selected Tool Store op AliExpress](https://a.aliexpress.com/_Evji2mA). Het is een heel goed apparaat: wil je er een, neem dan contact op met de winkel en vraag of ze hem weer aanbieden. De firmware is gratis en installeer je in een paar minuten vanuit de browser. Dit is een gemeenschapsproject: het gaat ons om de liefde voor de amateurradio, niet om winst.

## Optie 2: bouw hem uit losse onderdelen

### Boodschappenlijst

| Aantal | Onderdeel | Waar je op let | Voorbeeld |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | De **gewone 1,9" LCD**-versie (niet AMOLED, niet Touch, niet Long). ESP32-S3 met 16 MB flash en 8 MB PSRAM. Bestel hem **met gesoldeerde pinnen** als je niet soldeert. | [LILYGO-winkel op AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **MMDVM_HS-modem, simplex** | "MMDVM jumbospot simplex", "MMDVM_HS_Hat" voor Raspberry Pi, **UHF** (430–440 MHz). Eén ADF7021-chip. Alleen de print of de kit met antenne; de Raspberry Pi, de OLED en de behuizing heb je niet nodig. Duplexprinten (twee chips) worden nog niet ondersteund. | [Print](https://www.aliexpress.com/item/4000970674794.html), [kit met antenne](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **UHF-antenne** | Kleine SMA-antenne voor 430–440 MHz. Wordt meestal met de modem meegeleverd. | |
| 1 | **Draaiknop (rotary encoder) met drukknop** | EC11, 5 pinnen (A, B, C en twee voor de schakelaar). Optioneel maar aanbevolen: zonder knop gebruik je de twee knoppen van de T-Display-S3. | [Losse EC11](https://www.aliexpress.us/item/3256805559743740.html), [EC11-module](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Li-ion/LiPo-accu** | Optioneel. 3,7 V, één cel, met een 2-polige **JST 1,25 mm**-stekker (de connector van de T-Display-S3); 500 tot 1500 mAh is ruim voldoende. **Controleer de polariteit** tegen de print voordat je hem aansluit: goedkope accu's worden met omgedraaide polen geleverd. | [Zoeken op AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Jumperdraden** | Dupont-draadjes female-female, of dun draad als je soldeert. | |

De links zijn voorbeelden, geen aanbevelingen van een verkoper: advertenties veranderen vaak, dus controleer
de beschrijving en de foto's voordat je koopt. De prijzen liggen meestal rond 25 USD voor de T-Display-S3 en
10 tot 15 USD voor de modem.

### Bedrading

De modem heeft een 40-polige Raspberry Pi-header. Daarvan worden er maar zes gebruikt. Pin 1 is die met de
vierkante pad (of gemarkeerd met "1"); de oneven pinnen zitten op de ene rij, de even pinnen op de andere.

![Bedrading van de T-Display-S3 naar de MMDVM_HS-modem en de draaiknop](../assets/diagrams/wiring.svg)

| T-Display-S3 | Gaat naar | Opmerkingen |
|---|---|---|
| GPIO 43 | modem pin 8 | ESP32 zendt, modem ontvangt (115200 baud) |
| GPIO 44 | modem pin 10 | Modem zendt, ESP32 ontvangt |
| GPIO 17 | modem pin 38 | BOOT0 van de modem: alleen gebruikt om de modemfirmware bij te werken via de webpagina |
| GPIO 18 | modem pin 40 | RESET van de modem: de hotspot reset de modem bij elke start |
| 3V3 | modem pin 1 | Voedt de modem (die trekt ruim minder dan 100 mA) |
| GND | modem pin 6 | Gemeenschappelijke massa |
| GPIO 2 | encoder A | De firmware zet de interne pull-ups aan, weerstanden zijn niet nodig |
| GPIO 1 | encoder B | Draait de knop de verkeerde kant op, verwissel dan A en B |
| GPIO 0 | schakelaar van de encoder | De andere pin van de schakelaar gaat naar GND. Dezelfde pin als de BOOT-knop |
| GND | encoder C | Gemeenschappelijke pin, de middelste van de drie |

!!! note
    GPIO 0 is ook de BOOT-knop. Is de knop ingedrukt terwijl de print opstart, dan start de ESP32
    in downloadmodus in plaats van als hotspot; laat hem gewoon los en druk op RESET.

Dit zijn de standaardpinnen van de firmware en dezelfde pinnen als bij de kant-en-klare hotspot. Bedraad je het
anders, pas ze dan aan op de webpagina onder **Settings → Hardware Settings**.

### In elkaar zetten

1. **Bedraad en test voordat je iets dichtmaakt.** Sluit de T-Display-S3 via USB-C aan op de computer.
2. **Installeer de firmware** met de [web installer](web-installer.md) (kies de build 1.9" TFT / LilyGO).
3. **Verbind hem met wifi** en stel je roepnaam en DMR ID in ([Instellen](setup.md)).
4. **Controleer de modem.** Het statusscherm mag geen **NO MODEM** tonen; op de webpagina staat de modemfirmware
   als `MMDVM_HS_Hat-v1.x.x`. Staat er NO MODEM, controleer dan eerst pinnen 8 en 10 (TX en RX
   zijn gekruist: TX van de ESP32 gaat naar RX van de modem).
5. **Schroef de antenne erop voordat je ook maar iets uitzendt.** Zenden zonder antenne kan de
   modem beschadigen.
6. **Programmeer je portofoon** met de frequentie, colour code en slot die het scherm
   **Radio setup** van de hotspot toont, en maak een testverbinding op TG 91 of een parrot-talkgroup (echo).
7. **Maak hem dicht.** Een klein projectkastje of een 3D-geprinte behuizing werkt; houd de antenne buiten een
   metalen kast.

!!! warning "Machtiging en frequenties"
    Dit is zendamateurapparatuur: je hebt een zendmachtiging nodig om uit te zenden, en de
    frequentie moet binnen de amateurband en het bandplan voor digitale spraakhotspots van je land liggen.
    De firmware is gratis voor gelicentieerde zendamateurs, alleen voor niet-commercieel gebruik (zie [Credits](credits.md)).

## Optie 3: de CE Pocket-print

Een open print, gemaakt door deze community, met alles hierboven op één print van 84 x 40 mm, door
de fabriek geassembleerd: zie [CE Pocket: bouw de print](pocket.md). Het is nog een prototype.

## De CE Lite-print (de goedkoopste)

Een eenvoudige print van 98 x 74 mm met alleen through-hole-onderdelen (een eenvoudige soldeerbout is genoeg) waarop
drie kant-en-klare modules komen: een ESP32-S3-DevKitC-1 N16R8, dezelfde MMDVM_HS-modem en een 8-polig SPI-scherm van 1,9"
met hetzelfde glas als de T-Display-S3. Hij kost ongeveer US$ 24 tot 45 per hotspot, vooral de
modem en de DevKit, en heeft geen accu (voeding via USB). Kies in de installer **CE Lite**. Bestanden, onderdelenlijst
en montage: [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). Nog een ontwerp: er is nog geen print gemaakt. Volledige pagina, met foto's, behuizing en video: [CE Lite](ce-lite.md).

## De CE Max (4"-touchscreen)

Een bureaumodel zonder print om te bestellen: YD-ESP32-S3 N16R8, een SPI-scherm van 4" (480 x 320) met touch en de
MMDVM_HS-modem, verbonden met jumperdraden in een 3D-geprinte behuizing. Ongeveer US$ 40 tot 60. Kies in de installer
**CE Max (4" touch)**. Nog een ontwerp: nog niemand heeft er een gebouwd. Volledige pagina: [CE Max](ce-max.md).

## Andere printen

De firmware draait ook op de ETH-Elite ESP32-S3-print met een OLED en een optionele ethernetpoort
(build `eth-elite`). Alle GPIO's van beide printen staan in
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
Op een andere print gebouwd? Open een issue met de details zodat hij kan worden toegevoegd
([Bijdragen](contributing.md)).
