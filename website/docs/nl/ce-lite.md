---
description: "CE Lite: de goedkoopste DMR-hotspot van de community. Drie kant-en-klare modules (ESP32-S3 DevKit, MMDVM_HS-modem en 1,9\" SPI-scherm) op een eenvoudige through-hole print van 98 x 74 mm, en een 3D-geprinte behuizing die op je bureau staat. Ongeveer US$ 24 tot 45."
image: assets/og/lite-en.jpg
---

# CE Lite: de goedkoopste hotspot

De **CE Lite** is de goedkoopste uitvoering van de hotspot van deze community. In plaats van één print
die de fabriek volledig soldeert, zoals de [CE Pocket](pocket.md), brengt hij **drie kant-en-klare
modules** samen op een eenvoudige print met alleen through-hole onderdelen, die je met een gewone
soldeerbout soldeert. Hij staat op je bureau in een 3D-geprinte behuizing, met het scherm en de knop
naar je toe en de antenne omhoog.

![CE Lite in zijn behuizing, staand op het bureau, antenne omhoog](../assets/lite/hero.jpg)

!!! warning "Alleen een ontwerp: er is nog geen print gemaakt"
    De print doorstaat de automatische controles (DRC en ERC zonder fouten) en de firmware bouwt
    (`ce-lite`), maar **niemand heeft er nog een gebouwd**, en het SPI-scherm heeft nog niet op echte
    hardware gedraaid. Bestel een kleine serie, bouw er een en meld je bevindingen in een
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Video

Ongeveer twee minuten, ingesproken door PU2TQF: wat er op de print zit, wat het kost en hoe je hem
bouwt.

<video controls preload="none" poster="../../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-en.mp4"></video>

## Wat je krijgt

| In de behuizing | Van opzij |
|---|---|
| ![voorkant](../assets/lite/caixa-frente.jpg) | ![zijkant, 15 graden achterover](../assets/lite/caixa-lado.jpg) |
| ![achterkant: ventilatiegaten en kabelgoot](../assets/lite/caixa-tras.jpg) | ![open behuizing: voorkant, print en standaard](../assets/lite/caixa-explodida.jpg) |

| Opgebouwde print | De modules |
|---|---|
| ![print met de drie modules](../assets/lite/placa-hero.jpg) | ![modules uit hun voetjes](../assets/lite/explodida.jpg) |
| ![bovenaanzicht](../assets/lite/frente.jpg) | ![achterkant van de print](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (of een kloon met dezelfde 2 x 22 pinout): de hotspot zelf, met
  wifi, netwerken en het webdashboard. USB aan de onderkant.
- **MMDVM_HS simplex-modem** in Raspberry Pi Zero-formaat, dezelfde als in commerciële hotspots, met
  de antenne bovenop.
- **1,9" IPS-scherm, 170 x 320**, SPI-module met 8 pinnen. Hetzelfde glas als de T-Display-S3, dus
  elk scherm van de firmware ziet er hetzelfde uit.
- EC11-**draaiknop** die je kunt draaien en indrukken, een **NEXT**-knop en een status-**LED**.
- Werkt op **USB**: geen accu.
- Print van **98 x 74 mm**, twee lagen, kleiner dan 10 x 10 cm (het goedkoopste formaat bij
  printfabrikanten), met **alleen through-hole onderdelen**: geen assemblage in de fabriek.

## Wat het kost

Ongeveer **US$ 24 tot 45 per hotspot**, bijna allemaal voor de modem en de DevKit, plus ongeveer US$ 5
voor de behuizing. De modules komen van winkels waarvan de prijzen elke week veranderen: controleer
ze voordat je koopt. De volledige tabel, met LCSC-codes voor de kleine onderdelen, staat in de
[README van de print](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Onderdeel | Aantal | Ca. (US$) |
|---|---|---|
| Print 98 x 74 mm, 2 lagen (serie van 5) | 1 | 0,40 + verzending |
| ESP32-S3-DevKitC-1 N16R8 of kloon | 1 | 4,50 tot 13 |
| MMDVM_HS simplex-modem, Pi Zero-formaat | 1 | 15 tot 25 |
| 1,9" IPS ST7789 170x320 SPI-scherm, 8 pinnen | 1 | 3 tot 5 |
| Headers: 2 female 1x22, 1 male 2x20, 1 female 1x8 | | 0,60 |
| EC11-encoder met drukknop, as van 20 mm, en een knopkap | 1 | 0,50 tot 2,30 |
| Tactile switch 6 x 6 mm (5 mm hoog), LED 3 mm, weerstand 1k, 100 µF, 100 nF | | 0,15 |
| **Behuizing:** haakse SMA-adapter, male naar female | 1 | 1 |
| **Behuizing:** USB-C-kabel met haakse (90°) stekker | 1 | 2 |
| **Behuizing:** 3 zelftappende schroeven M3 x 16 en ongeveer 70 g PETG | | 1,60 |

## Aansluitingen

| Signaal | DevKit-GPIO | Gaat naar |
|---|---|---|
| ESP32 UART TX / RX | 17 / 18 | modempinnen 8 / 10 |
| Modem BOOT0 / RESET | 16 / 15 | modempinnen 38 / 40 |
| Scherm SCL / SDA | 12 / 11 | scherm |
| Scherm CS / DC / RES / BLK | 10 / 9 / 14 / 13 | scherm |
| Knop A / B | 4 / 5 | EC11 |
| Knop indrukken | 0 (BOOT) | EC11 |
| NEXT-knop | 6 | SW2 |
| Status-LED | 7 | D1, via R1 |

!!! tip "Controleer de pinvolgorde van het scherm voordat je soldeert"
    De meeste 1,9" SPI-modules gebruiken `GND VCC SCL SDA RES DC CS BLK`, maar sommige verkopers
    wisselen pinnen om. Is de jouwe anders, verbind hem dan met korte jumpers.

## 1. Bestel de print

Upload [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
naar [JLCPCB](https://jlcpcb.com) of [PCBWay](https://www.pcbway.com): **2 lagen, 1,6 mm**, elke kleur,
HASL-afwerking, 5 prints. **Geen assemblage**: er zijn geen SMD-onderdelen. Het schema en de
montagetekeningen staan in [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Solderen

![de print, voorkant](../assets/lite/placa-top.png)

1. De laagste onderdelen eerst: R1, C2, de NEXT-knop.
2. De twee female headers 1x22 voor de DevKit, de male header 2x20 voor de modem, de female header
   1x8 voor het scherm, C1 (het lange pootje gaat naar `+`) en de draaiknop.
3. De **LED**: gebruik je de behuizing, houd de **pootjes dan lang**, met de bovenkant van de LED
   ongeveer 15 mm boven de print, zodat hij door het gaatje in de voorkant zichtbaar is.
4. Steek de DevKit erin met de USB aan de onderrand, de modem met de SMA bovenaan en het scherm met de
   beeldkant naar boven.

## 3. Print de behuizing

Vier delen, **zonder support**, in
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa):

| Bestand | Onderdeel | Printen |
|---|---|---|
| `frente.stl` | voorkant: schermvenster, draaiknop, NEXT, LED en antenneopening | voorkant omlaag |
| `fundo.stl` | achterkant: steunen voor de print, schroefgaten, ventilatiegaten | achterkant omlaag |
| `pe.stl` | standaard: wieg onder 15°, kabelgoot | voet omlaag |
| `botao.stl` | drukstift van de NEXT-knop | kop omlaag |

PETG of ASA, lagen van 0,2 mm, 3 wanden, 20% infill. Gesloten is de behuizing 105 x 82,5 x 25 mm.

## 4. In elkaar zetten

1. Leg de print, met de modules, op de steunen van de achterkant.
2. Laat de NEXT-drukstift van binnenuit in zijn gat in de voorkant vallen en sluit de voorkant over
   de print. Drie schroeven **M3 x 16** gaan er van achteren in, door de print, in de staanders van
   de voorkant. Nokjes aan de voorkant houden de modem op zijn header.
3. Zet de knopkap op de as van de encoder.
4. Schroef de **haakse SMA-adapter** op de SMA van de modem, door de opening in de bovenhoek, draai
   hem naar boven en schroef de antenne erop. Zend nooit zonder antenne.
5. Steek een USB-C-kabel met **haakse stekker** in de poort van de DevKit met het opschrift **USB**
   (aan de onderkant), zet de behuizing in de standaard en leid de kabel naar achteren door de goot.

## 5. Installeer de firmware

1. Open de [webinstaller](web-installer.md) in Chrome of Edge, kies **Community Edition** en het bord
   **CE Lite (DevKit + SPI TFT)**, en klik op **Connect and install**.
2. De hotspot start zijn eigen wifi-netwerk. Maak er verbinding mee en rond de
   [eerste installatie](setup.md) af.
3. Flash de modemfirmware vanaf de webpagina, onder **System > Firmware > MMDVM Modem Firmware**, als
   je modem zonder firmware of met een oude versie kwam.
4. Staat het beeld op zijn kop, typ dan `set flip 1` in de [seriële console](console.md).

## Testlijst

Meld het in een issue, met foto's:

- [ ] Vóór het inschakelen geen kortsluiting tussen **3V3** en **GND**.
- [ ] De webinstaller flasht en het scherm toont beeld (het SPI-scherm is het nieuwe onderdeel).
- [ ] Draaiknop: draaien wisselt het scherm, indrukken opent het menu. NEXT en de LED werken.
- [ ] De modem wordt herkend en de portofoon praat met de hotspot.
- [ ] In de behuizing: het hele scherm is zichtbaar door het venster, de draaiknop en NEXT lopen niet
      aan, de LED is zichtbaar.
- [ ] De antenne op de haakse adapter zit stevig en de USB-kabel past in de goot van de standaard.

## Licentie

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Gemaakt door de radioamateurgemeenschap, ter
nagedachtenis aan Gustavo, PU4BLA. De bestanden, de scripts die ze maken en de volledige notities staan
in [`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
