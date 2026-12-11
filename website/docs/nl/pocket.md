---
description: "CE Pocket: een complete DMR-hotspot op één print van 84 x 40 mm. ESP32-S3, MMDVM_HS-modem (ADF7021 + STM32), 1,9\" kleurenscherm, draaiknop, leds, luidspreker, micro-SD, accu en USB-C. Gerbers, onderdelenlijst en 3D-geprinte behuizing inbegrepen."
image: assets/og/pocket-en.jpg
---

# CE Pocket: bouw de print

De **CE Pocket** is een open hotspotprint, gemaakt door deze community: ESP32-S3, MMDVM_HS-modem, 1,9"
kleurenscherm, een draaiknop, leds, een luidspreker, micro-SD, accu en USB-C, alles op **één print van 84 x 40 mm**. De
fabriek soldeert alle onderdelen. Jij sluit het scherm aan, sluit de 3D-geprinte behuizing en installeert de
firmware vanaf deze site.

![CE Pocket rechtop op het bureau, in zijn 3D-geprinte behuizing](../assets/pocket/hero.jpg)

!!! warning "Prototype: er is nog geen print gebouwd"
    Het ontwerp doorstaat elke automatische controle (DRC: 0 fouten, 0 onverbonden pads), maar **niemand heeft
    er al een gebouwd**. De eerste prints zijn een test. Bestel de kleinste serie (5 prints), bouw er één,
    loop de [testchecklist](#7-testchecklist) door en meld wat je vindt in een
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues). Veel prints bestellen
    voor een groep doe je pas **nadat** een prototype werkt.

**Download de hele handleiding als pdf:**
[English](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-build-guide-en.pdf) ·
[Português](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-guia-de-montagem-pt.pdf)

## Video: het verhaal en het ontwerp

Ongeveer vijf minuten, ingesproken door PU2TQF (in het Engels): waarom de print bestaat, hoe hij van binnen werkt en waarom elk onderdeel zit waar het zit.

<video controls preload="none" poster="../../assets/video/pocket-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/pocket-en.mp4"></video>

## Wat je krijgt

| Voorkant | Achterkant |
|---|---|
| ![voorkant](../assets/pocket/frente.jpg) | ![achterkant, met de ventilatieopeningen eronder](../assets/pocket/verso.jpg) |
| ![draaiknop en de twee ronde knoppen](../assets/pocket/knob.jpg) | ![antenne en USB-C aan de bovenrand](../assets/pocket/portas.jpg) |
| ![zijkant](../assets/pocket/lateral.jpg) | ![Qwiic-uitbreidingspoort aan de achterkant](../assets/pocket/expansao.jpg) |

Er is ook het **Field-thema**, geïnspireerd op draagbare veldradio's: geribbelde grepen aan de zijkanten,
stootranden op de hoeken, een naamplaatje en een luidsprekerrooster aan de achterkant. Het is er in één kleur of
meerkleurig (olijfgroen, zwart en zand), zie [Field-thema](#field-thema):

| Field-thema | Field-thema, achterkant |
|---|---|
| ![field-thema](../assets/pocket/campo-hero.jpg) | ![field-thema, achterkant](../assets/pocket/campo-verso.jpg) |

Geprint in transparant PETG laat de behuizing de print zien, zoals de acryl behuizingen van de commerciële hotspots:

| Transparant PETG | Transparant PETG, achterkant |
|---|---|
| ![transparante behuizing](../assets/pocket/clara-hero.jpg) | ![transparante behuizing, achterkant](../assets/pocket/clara-verso.jpg) |

- **ESP32-S3-WROOM-1 N16R8** (16 MB flash, 8 MB PSRAM): draait deze firmware.
- **MMDVM_HS-modem**: ADF7021 + STM32F103 + 14,7456 MHz TCXO. Het RF-deel is het beproefde koper van de
  MMDVM_HS_Hat r2.0, niet opnieuw getekend. UHF, simplex.
- **1,9" kleurenscherm van 170 x 320**, hetzelfde paneel als op de LilyGO T-Display-S3.
- **Draaiknop** die draait en indrukt, knoppen **SCREEN** en **RESET**.
- **10 leds aan de bovenrand**, die naar boven schijnen, weg van het scherm: **TX** en **RX** (van de
  modem), **NET** (verbonden met het netwerk, BrandMeister of een ander), **WIFI**, **AUX**, een balk
  **LEVEL** van 4 punten (signaal, BER of accu) en **CHG** (laden), naast de USB-C.
- **Luidspreker** achter het rooster, met een versterker van 2,5 W: piepjes, gesproken meldingen en, later, het netwerk
  beluisteren als een portofoon (zie [Geluid](#geluid)).
- **USB-C** aan de bovenrand, tegenover de antenne: hij laadt terwijl hij rechtop op het bureau staat. Ook gebruikt voor
  de firmware en de seriële console.
- **LiPo-accu** binnenin (603450, ongeveer 1000 mAh), geladen met 300 mA, met een **aan/uit-schakelaar**.
- **micro-SD** in de behuizing, voor logs, lijsten en de gebruikersdatabase.
- **Qwiic/STEMMA QT-uitbreidingspoort** (I2C) aan de achterkant, plus GPIO-pads, zodat de community de
  print kan uitbreiden. Zie [Uitbreiding](#uitbreiding-qwiic-en-gpio).
- Dezelfde pinindeling als de T-Display-S3, dus **de Community Edition-firmware draait er ongewijzigd op**.

![opengewerkte weergave: deksel, knopkap, print, accu, bodem](../assets/pocket/explodida.jpg)

## Waar alles zit

![voorkant van de print](../assets/pocket/mapa-frente.svg)

![achterkant van de print](../assets/pocket/mapa-verso.svg)


## Een kijkje binnenin

Alles wat het werk doet zit op de achterkant van de print. Elk blok is genummerd:

![architectuur van de achterkant van de print](../assets/pocket/arquitetura-verso-en.jpg)

![architectuur van de voorkant van de print](../assets/pocket/arquitetura-frente-en.jpg)

| | |
|---|---|
| ![UHF-radio en modem: ADF7021, STM32, TCXO](../assets/pocket/zoom-radio.jpg) | ![ESP32-S3-module](../assets/pocket/zoom-esp32.jpg) |
| ![USB-C, lader, 3,3 V en micro-SD](../assets/pocket/zoom-energia.jpg) | ![voorkant: draaiknop, leds, knoppen](../assets/pocket/zoom-frente.jpg) |
| ![de hele print, voorkant](../assets/pocket/placa-frente.jpg) | ![de hele print, achterkant](../assets/pocket/placa-verso.jpg) |

## Uitbreiding: Qwiic en GPIO

De print is gemaakt om te groeien. Aan de achterkant, onder de draaiknop, zit een **Qwiic / STEMMA QT**-connector
(JST SH 1 mm, 4 pinnen, I2C op 3,3 V), de standaard van SparkFun en Adafruit, met een venster in de behuizing.
Modules van **Grove** en **M5Stack** (Port A) sluit je aan met een Qwiic-naar-Grove-kabel. Ernaast zitten twee
soldeerpads voor wie verder wil gaan.

| Waar | Signaal | ESP32-S3 GPIO |
|---|---|---|
| Qwiic, pin 1 | GND | |
| Qwiic, pin 2 | 3,3 V (tot ongeveer 200 mA) | |
| Qwiic, pin 3 | SDA (4,7k pull-up op de print) | GPIO 16 |
| Qwiic, pin 4 | SCL (4,7k pull-up op de print) | GPIO 21 |
| pad **G3** | vrije in-/uitgang (ook ADC) | GPIO 3 |
| pad **VSYS** | accu of USB, 3,5 tot 5 V, vóór de schakelaar | |

![Qwiic-uitbreidingspoort aan de achterkant van de behuizing](../assets/pocket/expansao.jpg)

Dezelfde I2C-bus voert ook de led-expander van de print, op adres **0x24**: vermijd modules op dat
adres. De firmware gebruikt de poort nog niet: hij is er voor de community. **Ideeën** voor wat je kunt aansluiten:

- **Temperatuur- en vochtigheidssensor** (SHT31, BME280): het weer op het scherm, en een waarschuwing als de
  hotspot in een auto te warm wordt.
- **GPS** (Qwiic u-blox-modules): de juiste tijd zonder internet, en een positie om via DMR/APRS te versturen.
- **RTC-klok** (DS3231): houdt de tijd bij terwijl de hotspot uit staat.
- **Tweede oled-scherm** (SSD1306 Qwiic): last heard op een extra klein scherm, of een signaalpaneel.
- **Stroommeter** (INA219): het echte verbruik van de accu en een eerlijke resterende tijd.
- **Versnellingsmeter** (LIS3DH, MPU6050): draait het scherm vanzelf, afhankelijk van hoe het apparaat ligt.
- **Poortuitbreiding** (PCF8574, MCP23017): meer knoppen, leds of een relais.
- **I2C-toetsenbord** (de CardKB van M5Stack): roepnamen en talkgroups intypen zonder telefoon.
- **Zoemer of led op G3**: een piepje als iemand roept, of een fel "on air"-lampje.
- **Extra knop op G3**: een snelkoppeling naar je favoriete talkgroup.

Heb je iets werkend gekregen? Stuur een [pull request](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls)
of vertel het ons in een [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues): het idee
is er een firmware-optie voor iedereen van te maken.

## De leds

| Led | Kleur | Wat hij laat zien |
|---|---|---|
| TX | rood | de hotspot zendt naar je portofoon |
| RX | groen | de hotspot ontvangt je portofoon |
| NET | groen | verbonden met de netwerkserver (BrandMeister, TGIF, XLX...) |
| WIFI | blauw | verbonden met wifi |
| AUX | geel | vrij voor de firmware (privé-oproep, mode, alarm) |
| LEVEL 1 t/m 4 | groen, groen, geel, rood | niveaubalk: radiosignaal, BER of accu |
| CHG | rood | accu wordt geladen |

TX, RX en CHG werken zelfstandig (ze zijn verbonden met de modem en de lader). NET, WIFI, AUX en
LEVEL lopen via een I2C-expander (TCA9534, adres 0x24) en hebben ondersteuning in de firmware nodig: die staat gepland
voor de volgende release. Ze schijnen allemaal naar boven door kleine venstertjes in de bovenrand van de behuizing, zodat
je ze van de andere kant van de kamer ziet zonder dat ze voor het scherm knipperen.

## Geluid

Achter het rooster aan de achterkant is plaats voor een **rechthoekige luidspreker van 20 x 15 mm** (tot 4 mm
hoog, 8 Ω), aangestuurd door een **PAM8302A**-versterker van 2,5 W. De ESP32 stuurt het geluid via GPIO 15, en de
expander zet de versterker alleen aan als er geluid is, om de accu te sparen.

- **Meteen haalbaar in de firmware:** een piepje als iemand roept, een waarschuwing als het netwerk wegvalt,
  en opgenomen gesproken meldingen ("connected", "talkgroup 724").
- **Het netwerk beluisteren als een portofoon**, bijvoorbeeld de talkgroup van je groep zonder de handheld
  aan te zetten: dan moet de ESP32 de digitale spraak decoderen. **M17** gebruikt Codec2, dat open is,
  en is de eenvoudigste weg. **DMR, YSF, D-Star en NXDN** gebruiken de AMBE-vocoder, die
  gepatenteerd en gesloten is: die in software decoderen roept vragen op over licenties en patenten, en ieder moet
  dat voor zijn eigen land afwegen. De hardware is klaar voor wie wil experimenteren.

Hoe de onderdelen in elkaar passen, en een volledige draai:

<video src="../../assets/pocket/montagem.mp4" controls muted loop playsinline width="100%"></video>

<video src="../../assets/pocket/giro.mp4" controls muted loop playsinline width="100%"></video>

## Wat je nodig hebt

### Van de fabriek (één bestelling)

De kale print met alle onderdelen aan beide kanten gesoldeerd. De bestanden staan in de repository:

| Bestand | Waarvoor het dient |
|---|---|
| [`ce-pocket-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-gerbers.zip) | de print zelf (upload deze eerst) |
| [`bom-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-jlcpcb.csv) + [`posicao-jlcpcb.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-jlcpcb.csv) | onderdelenlijst en posities voor **JLCPCB** |
| [`bom-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/bom-pcbway.csv) + [`posicao-pcbway.csv`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/posicao-pcbway.csv) | onderdelenlijst (met onderdeelnummers van de fabrikant) en posities voor **PCBWay** |
| [`ce-pocket-montagem-frente.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-frente.pdf), [`-verso.pdf`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/fab/ce-pocket-montagem-verso.pdf) | montagetekeningen, om de oriëntatie van de onderdelen te controleren |

Of download alles in één keer:
[`ce-pocket-v0.2-kit.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-pocket/guia/ce-pocket-v0.2-kit.zip)
(fabrieksbestanden, STL-bestanden van de behuizing en deze handleiding als pdf).

### Onderdelen die je los koopt

| Aantal | Onderdeel | Waar je op let |
|---|---|---|
| 1 | **1,9" TFT-scherm** | 170 x 320, ST7789, **8-bit parallel**, **30-pins flatcable van 0,5 mm**: het paneel van de T-Display-S3. PCBWay kan het voor je inkopen (het is de laatste regel van hun BOM). Zoek op: "1.9 inch TFT ST7789 170x320 30 pin". |
| 1 | **LiPo-accu** | 3,7 V, **603450** (50 x 34 x 6 mm) of kleiner, **met beveiligingscircuit**, stekker **Molex PicoBlade 1,25 mm, 2 pinnen** (de accustekker van de T-Display-S3). Zoek op: "603450 lipo 1.25mm". |
| 1 | **UHF-antenne** | SMA **male**, 430-440 MHz, **recht, 4 tot 5 cm, zonder scharnier** (een "stubby" voor pockethotspots en handhelds). Hij staat recht omhoog als de hotspot op het bureau staat. |
| 1 | **micro-SD-kaart** | Optioneel. Tot 32 GB, geformatteerd als FAT32. Hij blijft in de behuizing. |
| 1 | **Luidspreker** | Optioneel. Rechthoekig 20 x 15 mm, tot 4 mm hoog, 8 Ω, 0,5 tot 1 W, met draadjes. |
| 1 | **Qwiic-kabel** | Optioneel, alleen voor de uitbreidingspoort. Qwiic-naar-Qwiic, of Qwiic-naar-Grove voor Grove/M5Stack-modules. |
| 2 | **Zelftappende schroeven M2 x 12** | Daarmee sluit je de behuizing. |
| 1 | **Schuimpad, 3,5 mm** | Onder de accu. Dubbelzijdig schuimtape werkt ook. |
| 1 | **Dun dubbelzijdig tape** | Om het scherm op de print vast te zetten. |
| 4 | **Siliconen voetjes, 5 mm** | Optioneel. |
| ongeveer 30 g | **PETG- of ASA-filament** | Voor de behuizing. Geen PLA: dat wordt zacht in een warme auto. |

Gereedschap: een multimeter (om de polariteit van de accu te controleren), een kleine kruiskopschroevendraaier, een 3D-printer
(of een vriend met een, of een printservice), een computer met Chrome of Edge en een **USB-C-datakabel**.

## Alles kopen, stap voor stap

Alles hieronder is in één keer veel goedkoper. De links zijn zoekopdrachten, zodat je zelf de verkoper kiest met
goede reviews en verzending naar jouw land. Controleer de details in [Wat je nodig hebt](#wat-je-nodig-hebt)
voordat je betaalt.

1. **De print, geassembleerd** (één bestelling, ongeveer 2 tot 4 weken inclusief verzending):
   [offerte bij JLCPCB](https://cart.jlcpcb.com/quote) of
   [assemblage bij PCBWay](https://www.pcbway.com/pcb-assembly.html). Stap voor stap in
   [1. Bestel de print](#1-bestel-de-print).
2. **Het scherm**, als de fabriek het niet meestuurt:
   [1,9" TFT ST7789 170x320, 30 pinnen](https://www.aliexpress.com/w/wholesale-1.9-inch-tft-st7789-170x320-30pin.html).
   Het moet de 8-bit parallelle versie met de 30-pins flatcable zijn, niet de SPI-versie met 8 pinnen.
3. **De accu**: [603450 LiPo met een stekker van 1,25 mm](https://www.aliexpress.com/w/wholesale-603450-lipo-battery-1.25mm.html).
   Met beveiligingscircuit. Kleinere (502540, 503035) passen ook.
4. **De antenne**: [rechte SMA male UHF stubby](https://www.aliexpress.com/w/wholesale-sma-male-433mhz-stubby-antenna.html).
   SMA **male** (pin in het midden), 433 MHz, 4 tot 5 cm, zonder scharnier.
5. **Schroeven en voetjes**: [zelftappende schroeven M2 x 12](https://www.aliexpress.com/w/wholesale-m2x12-self-tapping-screw.html),
   [siliconen voetjes van 5 mm](https://www.aliexpress.com/w/wholesale-silicone-bumper-feet-5mm.html).
6. **Tape**: [dubbelzijdig schuimtape van 3 mm](https://www.aliexpress.com/w/wholesale-double-sided-foam-tape-3mm.html) voor de accu
   en [dun dubbelzijdig tape](https://www.aliexpress.com/w/wholesale-double-sided-tape-thin-strong.html) voor het scherm.
7. **micro-SD** (optioneel): elke [micro-SD-kaart](https://www.aliexpress.com/w/wholesale-micro-sd-card-32gb.html) tot 32 GB.
8. **De behuizing**: print hem zelf in [PETG](https://www.aliexpress.com/w/wholesale-petg-filament-1.75mm.html) (donkergrijs of transparant; voor het
   Field-thema olijfgroen, zwart en zand), of bestel de STL-bestanden bij een printservice, bijvoorbeeld
   [JLC3DP](https://jlcpcb.com/3d-printing) in nylon (MJF), in hetzelfde winkelwagentje als de print.
9. **Luidspreker** (optioneel): [luidspreker 2015 8 ohm](https://www.aliexpress.com/w/wholesale-speaker-2015-8ohm.html)
   (20 x 15 mm, tot 4 mm hoog, met draadjes).
10. **Uitbreiding** (optioneel): een [Qwiic-kabel](https://www.aliexpress.com/w/wholesale-qwiic-cable.html) of een
   [Qwiic-naar-Grove-kabel](https://www.aliexpress.com/w/wholesale-qwiic-to-grove-cable.html), en de module die je wilt.
11. **Gereedschap dat je misschien niet hebt**: een [USB-C-datakabel](https://www.aliexpress.com/w/wholesale-usb-c-data-cable.html), een goedkope
   [multimeter](https://www.aliexpress.com/w/wholesale-digital-multimeter.html) voor de polariteit van de accu en, alleen als de modem
   niet vanaf de webpagina te flashen is, een [ST-Link V2](https://www.aliexpress.com/w/wholesale-st-link-v2.html).

## 1. Bestel de print

Je bestelt online, uploadt de bestanden hierboven en betaalt aan het eind. Bij beide fabrieken heb je een account nodig.

### JLCPCB

1. Op [jlcpcb.com](https://jlcpcb.com): **Order now** en upload `ce-pocket-gerbers.zip`.
2. Opties voor de print:
    - **Layers: 4**, dikte **1,6 mm**.
    - Oppervlakteafwerking: **ENIG** (de QFN-radiochip en de schermconnector met 0,5 mm steek solderen daarop veel
      beter).
    - Aantal: **5** voor het eerste prototype.
    - Laat de andere opties op hun standaardwaarde staan.
3. Zet **PCB Assembly** aan:
    - Type: **Standard**.
    - Zijde: **Both sides** (draaiknop, knoppen en leds zitten op de voorkant, al het andere op de
      achterkant). Accepteer de through-hole-soldeerstap voor de draaiknop.
    - Aantal te assembleren: 2 is genoeg voor een eerste test.
4. Upload `bom-jlcpcb.csv` en `posicao-jlcpcb.csv`.
5. Controleer op het onderdelenscherm elke regel. De LCSC-nummers zijn gangbare onderdelen, maar de voorraad wisselt.
   **Regels zonder LCSC-nummer moeten handmatig gekoppeld worden**: de kleine RF-condensatoren en spoelen van de
   modem, de schermconnector, de accuconnector en de micro-SD-houder. Gebruik de waarde en de
   behuizing van de regel, en het onderdeelnummer van de fabrikant uit `bom-pcbway.csv`.
6. Controleer in de plaatsingsvoorbeeldweergave de rotatie van **U1** (ADF7021), **U2** (STM32), **U10**
   (ESP32), **J11**, **J12** en de drie leds aan de hand van de [montagetekeningen](#van-de-fabriek-een-bestelling).
   Rotaties aan de onderkant en de polariteit van leds zijn de gebruikelijke fouten.

### PCBWay

1. Op [pcbway.com](https://www.pcbway.com): **PCB Instant Quote** → **PCB Assembly**, upload
   `ce-pocket-gerbers.zip`: 4 lagen, 1,6 mm, ENIG.
2. Stuur `bom-pcbway.csv` en `posicao-pcbway.csv`. Deze BOM heeft op elke regel een onderdeelnummer
   van de fabrikant.
3. Schrijf in de opmerkingen: *"Assemble both sides. LCD1 (last BOM line) is not soldered: please source
   it and ship it loose with the boards."*
4. PCBWay controleert de bestanden en stuurt je een offerte voordat je betaalt.

## 2. Print de behuizing

Vier onderdelen (print de knop twee keer), **zonder support**, bestanden in
[`hardware/ce-pocket/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa):

![de onderdelen op het printbed](../assets/pocket/mesa.jpg)

| Bestand | Onderdeel | Zo leggen |
|---|---|---|
| `tampa.stl` | deksel: schermvenster, knopgaten, ledvensters aan de bovenrand, namen van de leds | met de voorkant naar beneden |
| `fundo.stl` | bodem: houders voor accu en luidspreker, schroefbussen, ventilatierooster en het Qwiic-venster | bodem op het bed |
| `capa-knob.stl` | knopkap | ondersteboven |
| `botao.stl` | knop SCREEN/RESET, **print er 2** | flens op het bed, bovenkant omhoog |

- **PETG of ASA**, lagen van 0,2 mm, 3 tot 4 wanden, 20% infill, nozzle van 0,4 mm.
- De knoppen zijn klein: print ze samen, of met een ander onderdeel, zodat elke laag tijd heeft om af te koelen.
- Is een opening te krap, maak haar dan ruimer met een boortje. Forceer de print nooit naar binnen.

Gesloten meet de behuizing **88 x 44 x 17 mm** (21 mm bij de draaiknop). De enige openingen zijn de openingen die
gebruikt worden: SMA, USB-C en de ledvensters bovenaan, de schakelaar aan de rechterkant, draaiknop en knoppen aan de voorkant, en de
ventilatieopeningen en de Qwiic-poort aan de achterkant. De micro-SD blijft binnenin: open de behuizing om de kaart te wisselen.

### Field-thema

Dezelfde behuizing in de stijl van een draagbare veldradio, in
[`hardware/ce-pocket/caixa-campo/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket/caixa-campo).
Dezelfde onderdelen, dezelfde montage.

| Field-thema | Achterkant | Bediening |
|---|---|---|
| ![field-thema](../assets/pocket/campo-hero.jpg) | ![rooster en stootranden op de hoeken](../assets/pocket/campo-verso.jpg) | ![zwart bedieningspaneel](../assets/pocket/campo-knob.jpg) |

- **Eén kleur:** print `tampa.stl`, `fundo.stl`, `capa-knob.stl` en `botao.stl` uit die map,
  net als bij de gewone behuizing. Olijfgroen staat goed.
- **Meerkleurig** (AMS, MMU of filamentwissel): open `ce-pocket-campo-multicor.3mf`. Als de slicer
  vraagt of de onderdelen als één object geladen moeten worden, kies je **ja**, en daarna kies je het filament per onderdeel:
  **corpo** (behuizing) in olijfgroen, **preto** (zwart) voor de stootranden, grepen, het bedieningspaneel, de schermrand
  en het achterrooster, **areia** (zand) voor het naamplaatje. Knopkap en knoppen in zwart.
- De gekleurde delen van het deksel zijn in de voorkant ingelegd (0,6 mm): met het deksel met de voorkant naar beneden gebeuren de kleurwissels
  alleen in de eerste lagen. De onderdelen zijn er ook als losse STL-bestanden
  (`tampa-corpo`, `tampa-preto`, `tampa-areia`, `fundo-corpo`, `fundo-preto`).

## 3. In elkaar zetten

| Accu in de bodem | Print erop | Deksel dicht |
|---|---|---|
| ![accu op zijn schuimpad in de bodem](../assets/pocket/passo1.jpg) | ![print erop, accu aangesloten](../assets/pocket/passo2.jpg) | ![deksel dicht, draaiknop erop](../assets/pocket/passo3.jpg) |

1. **Scherm.** Steek de flatcable van het scherm door de sleuf aan de linkerrand van de print. Til aan de
   achterkant de vergrendeling van **J11** op, schuif de kabel erin met de **contacten naar de print toe**, en
   druk de vergrendeling weer omlaag. Zet het paneel aan de voorkant vast met dun dubbelzijdig tape, binnen de getekende
   omtrek. Daaronder staan de roepnamen gedrukt van de mensen die het project hebben gemaakt.
2. **Polariteit van de accu. Sla dit niet over.** Controleer de accustekker met een multimeter: **pin 1, gemarkeerd
   met `+` naast J13, moet de plus zijn.** Veel goedkope accu's hebben de draden andersom,
   en een verkeerd aangesloten accu vernielt de lader. Zit die van jou andersom, verwissel dan de twee krimpcontacten
   in de stekker (til de kleine plastic lipjes op met een naald).
3. **Accu in de bodem.** Plak het schuimpad in de houder van de bodem en leg de accu erop,
   met de draden naar de stekker. Zet de schakelaar aan de rechterrand op **OFF**.
4. **Luidspreker** (optioneel): soldeer de draadjes aan de pads **SPK+** en **SPK-** op de achterkant van de
   print, bij de micro-SD, en leg de luidspreker in zijn houder in de bodem, met de stoffen kant naar het
   rooster. Leid de draadjes langs de onderrand, naast de accu.
5. **Print erop**, scherm naar boven, en sluit de accu aan op **J13**.
6. **Knoppen.** Laat de twee knoppen van binnenuit in de gaten van het deksel vallen, met de flens naar beneden. Houd ze
   met een vinger vast terwijl je het deksel omdraait.
7. **Deksel.** Druk het erop: het klikt in de rand van de bodem. Draai de twee schroeven **M2 x 12** er van
   onderaf in, door de print heen, in het deksel. Aangedraaid, niet vastgeklemd.
8. **Draaiknop.** Zet de knopkap over de encoder, zet hem vast met het eigen M7-moertje en de ring van de encoder, en
   druk de draaiknop erop.
9. Schroef de **antenne** erop. Zend nooit zonder antenne.

## 4. Installeer de firmware

1. Sluit **USB-C** aan (de schakelaar mag op OFF blijven: USB voedt de print en laadt de accu). De
   led **CHG** brandt zolang de accu laadt.
2. Open de [webinstaller](web-installer.md) in Chrome of Edge, kies **Community Edition** en
   **TFT pocket hotspot (T-Display-S3)**, en klik op **Connect and install**. De print verschijnt als een
   seriële USB-poort.
3. De hotspot start zijn eigen wifi-netwerk. Maak er verbinding mee en rond de [eerste configuratie](setup.md) af:
   roepnaam, DMR ID, netwerk, frequentie en je wifi thuis.
4. Kies in de configuratie als **bord** **1.9" TFT hotspot (commercial board)**: dat gebruikt dezelfde pinnen voor de draaiknop
   als de Pocket (A = GPIO 2, B = GPIO 1).
5. Staat het beeld op zijn kop, typ dan `set flip 1` (of `set flip 0`) in de
   [seriële console](console.md). Het draait meteen en wordt opgeslagen.

## 5. Installeer de modemfirmware

De STM32 van de modem komt leeg uit de fabriek. De hotspot kan hem zelf programmeren, via
de lijnen BOOT0 en NRST die met de ESP32 verbonden zijn. Geen programmer nodig.

1. Open op de webpagina van de hotspot **System > Firmware**.
2. Kies onder **MMDVM Modem Firmware** de optie **Single MMDVM Modem v1.6.1** (dat is
   `mmdvm_hs_hat_fw.bin` van CA6JAU, gebouwd voor de MMDVM_HS_Hat met de TCXO van 14,7456 MHz, en dat is
   wat de Pocket heeft).
3. Klik op **Download & Flash**, wacht tot 100% en herstart dan.
4. **System > Modem** hoort nu de versie van de modem te tonen.

Mislukt het flashen via het web op een lege chip, gebruik dan een ST-Link op de **SWD-pads** aan de voorkant, rechts van
de draaiknop (1 = 3V3, SWDIO, SWCLK, NRST, GND), en schrijf dezelfde `mmdvm_hs_hat_fw.bin` naar adres
`0x08000000`. Meld het daarna in een issue: het betekent dat de automatische weg een reparatie nodig heeft.

## 6. Laatste instellingen

- **micro-SD:** staat **standaard uit**. Zet hem aan in **System > Hardware > SD Card** en sla op.
  De houder zit op de achterkant van de print, aan de onderrand: steek de kaart erin voordat je de behuizing sluit
  (duwen tot hij klikt, en nog eens om hem los te laten).
- **Frequentie-offset:** kalibreer zoals bij elke MMDVM_HS-hotspot. Kijk naar de BER op de
  [diagnosepagina](diagnostics.md) terwijl je met de portofoon dichtbij praat, en verschuif de RX-offset
  tot die zo laag mogelijk is.
- **Accu:** laden duurt ongeveer 4 uur. Laad hem niet in de zon of in een afgesloten auto. Hangt hij de hele dag aan
  USB, laat de accu er dan uit.

## 7. Testchecklist

Controleer deze punten op de eerste prints en zet de resultaten in een issue, met foto's:

- [ ] Vóór de eerste keer aanzetten geen kortsluiting tussen **3V3** en **GND** (multimeter, doorgangstest).
- [ ] Met USB: 3,3 V op SWD-pad 1, led CHG brandt met een accu, uit of flikkerend zonder.
- [ ] De print verschijnt op USB en de webinstaller flasht hem.
- [ ] Het scherm toont het beeld, de goede kant op (of na `set flip`).
- [ ] Draaiknop: draaien wisselt het scherm, indrukken opent het menu. SCREEN en RESET werken.
- [ ] Wifi maakt verbinding en de webpagina opent.
- [ ] De modemfirmware flasht vanaf de webpagina en de versie van de modem verschijnt.
- [ ] De leds TX en RX branden; je portofoon hoort de hotspot en de hotspot hoort je portofoon.
- [ ] Het licht van de leds is te zien door de kleine venstertjes aan de bovenrand.
- [ ] BER onder 1% na kalibratie.
- [ ] Accu: hij werkt op de accu zonder USB, de schakelaar zet hem uit, en hij laadt.
- [ ] De micro-SD wordt gekoppeld nadat je hem aanzet.
- [ ] De losse knoppen veren terug en blijven niet hangen.
- [ ] Qwiic: 3,3 V tussen pin 2 en 1 van de connector, met de print aan.
- [ ] Na 30 minuten in de lucht wordt niets te heet om aan te raken.

## Problemen oplossen

| Wat je ziet | Controleer |
|---|---|
| Niets brandt, geen USB | USB-C-kabel alleen om te laden (gebruik een datakabel); soldeerbruggen op de USB-C (J12) of de ESP32 (U10). |
| Scherm wit of zwart | Flatcable niet helemaal in J11, vergrendeling open, of contacten de verkeerde kant op. |
| Beeld op zijn kop | `set flip 1` in de seriële console. |
| Draaiknop doet niets | Het bord in de configuratie moet **1.9" TFT hotspot (commercial board)** zijn. |
| "Modem not detected" | Flash de modemfirmware (stap 5). Controleer daarna U2 en de TCXO van 14,7456 MHz (X1). |
| Portofoon hoort hem niet | Antenne erop? Frequentie en color code aan beide kanten gelijk? Dan de RX/TX-offset. |
| Led CHG uit met accu | Polariteit van de accu, beveiligingscircuit aangesproken (laad hem één keer via USB), de stand van de schakelaar maakt voor het laden niet uit. |

Iets anders: [open een issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues)
met foto's van beide kanten van de print.

## Licentie

Het modemdeel komt van de MMDVM_HS_Hat r2.0 van Mathis Schmieder en bijdragers, onder
[CC BY-NC-SA 3.0](https://creativecommons.org/licenses/by-nc-sa/3.0/). De CE Pocket is een afgeleid
werk onder **dezelfde licentie**: bouw hem voor jezelf en je vrienden, deel hem en pas hem aan,
maar **verkoop hem niet met winst**.

De ontwerpbestanden, de scripts die ze maken en de volledige technische notities staan in
[`hardware/ce-pocket`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-pocket).
