---
description: "CE Max: de DMR-hotspot voor op het bureau met een 4\" touchscreen. Alleen kant-en-klare modules (YD-ESP32-S3, 4\" SPI-touchscreen en MMDVM_HS-modem), verbonden met jumpers, in een 3D-geprinte behuizing. Geen print om te laten maken."
image: assets/og/max-en.jpg
---

# CE Max: groot scherm, geen print om te laten maken

De **CE Max** is de bureauhotspot van deze community: een **4" touchscreen**, makkelijker af te lezen
vanaf de andere kant van de kamer en makkelijk met een vinger te bedienen. Je bouwt hem thuis van
alleen **kant-en-klare modules**, verbonden met insteekdraadjes (jumpers). Er hoeft geen print besteld
te worden en er hoeft niets op een print gesoldeerd te worden: alleen de headers van de modules, die
soms los in het zakje zitten.

![CE Max staand op het bureau, met het 4 inch scherm en de antenne omhoog](../assets/max/hero.jpg)

!!! warning "Alleen een ontwerp: niemand heeft er nog een gebouwd"
    De firmware bouwt (`ce-max`) en de behuizing is rond de afmetingen van de modules getekend, maar
    **er is nog geen CE Max gebouwd**: het 4" scherm en de touch hebben nog nooit op echte hardware
    gedraaid. Bouw je er een, meld je bevindingen dan in een
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Wat je krijgt

| Voorkant | Zijkant |
|---|---|
| ![voorkant, met de touchbalk onderaan](../assets/max/frente.jpg) | ![zijkant, 15 graden achterover in de standaard](../assets/max/lado.jpg) |
| ![achterkant: ventilatiegaten en de schroeven van het deksel](../assets/max/tras.jpg) | ![deksel eraf: modem, ESP32 en de draden](../assets/max/dentro.jpg) |

![alle onderdelen naast elkaar](../assets/max/explodida.jpg)

- **4,0" touchscreen**, 480 x 320, de gangbare rode module (ST7796S met resistieve XPT2046-touch).
  De hotspotinterface vult het bovenste deel, vergroot, en onderaan zit een **touchbalk** met vier
  knoppen: `<`, `OK`, `>` en `MENU`.
- **YD-ESP32-S3 N16R8**: de hotspot zelf, met wifi, netwerken en het webdashboard.
- **MMDVM_HS simplex-modem** in Raspberry Pi Zero-formaat, dezelfde als in commerciële hotspots.
- **Antenne bovenop**, op een SMA-paneelconnector die met een kort kabeltje aan de modem zit.
- Werkt op **USB**, aan de rechterkant: geen accu.
- Behuizing van **122 x 86 x 40 mm** in drie geprinte delen, in een standaard onder 15°.

## Wat het kost

Ongeveer **US$ 40 tot 60**, bijna allemaal voor de modem en het scherm, plus ongeveer US$ 5 voor
plastic en schroeven. Prijzen veranderen elke week: controleer ze voordat je koopt.

| Onderdeel | Aantal | Ca. (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 MB flash, 8 MB PSRAM) | 1 | 6 tot 9 |
| 4,0" SPI-scherm 480x320, **ST7796S met XPT2046-touch** (de rode, met SD-lezer) | 1 | 10 tot 15 |
| MMDVM_HS simplex-modem, Pi Zero-formaat | 1 | 15 tot 30 |
| Kabel U.FL naar SMA-paneel female, ongeveer 10 cm | 1 | 1 tot 2 |
| UHF-antenne met SMA male | 1 | 2 tot 4 |
| Jumpers female-female van 20 cm (een strip van 40) | 1 | 1,50 |
| Schroeven: 4 M3 x 8 (scherm), 4 M3 x 10 (deksel), 4 M2,5 x 6 (modem) | | 1 |
| Ongeveer 110 g PETG | | 2,50 |

## Aansluitingen

Alles met female-female jumpers. Volg de tabel en controleer twee keer voordat je de USB insteekt.

| Signaal | ESP32-GPIO | Gaat naar |
|---|---|---|
| Scherm SCK / SDI (MOSI) | 12 / 11 | scherm |
| Scherm CS / DC / RESET / LED | 10 / 9 / 8 / 14 | scherm |
| Touch T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | scherm (`T_`-pinnen) |
| ESP32 UART TX / RX | 17 / 18 | modempinnen 8 / 10 |
| Modem BOOT0 / RESET | 21 / 47 | modempinnen 38 / 40 |
| 5V | 5V | modempin 2, en VCC van het scherm |
| 3V3 | 3V3 | modempin 1 |
| GND | GND | modempin 6, en GND van het scherm |

De touch heeft zijn eigen draden, los van die van het scherm. De SD-lezer van het scherm wordt niet
gebruikt.

## 1. Print de behuizing

Drie delen, **zonder support**, in
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa):

| Bestand | Onderdeel | Printen |
|---|---|---|
| `frente.stl` | rand en wanden: schermvenster, staanders, antennegat, USB-venster | voorkant omlaag |
| `traseira.stl` | achterdeksel: geleiders voor de ESP32, afstandhouders voor de modem, ventilatiegaten | buitenkant omlaag |
| `pe.stl` | standaard onder 15° | voet omlaag |

PETG of ASA, lagen van 0,2 mm, 3 wanden, 20% infill.

!!! tip "Meet eerst je modules op"
    De behuizing volgt de gangbaarste afmetingen: scherm van 105,4 x 68 mm met M3-gaten op 3,2 mm van
    de randen, YD-ESP32-S3 van 64 x 28 mm, modem van 65 x 30 mm. Is jouw module anders, dan staan de
    afmetingen bovenaan in `caixa_max.py`: pas ze aan en maak de STL's opnieuw met Blender.

## 2. In elkaar zetten

1. Zet het **scherm** met M3 x 8-schroeven vast op de vier staanders van de voorkant, met het glas
   naar het venster en de pinnen aan de linkerkant.
2. Steek de **SMA-paneelconnector** van binnen naar buiten door het gat bovenaan en draai de moer vast.
3. Zet de **modem** met M2,5 x 6-schroeven vast op de afstandhouders van het deksel, met de chips naar
   binnen, en steek de U.FL van de antennekabel erin.
4. Schuif de **ESP32** ondersteboven tussen de geleiders van het deksel, met de USB naar het venster.
5. Verbind de **jumpers** volgens de tabel hierboven.
6. Sluit het deksel met vier M3 x 10-schroeven en zet de behuizing in de standaard. Schroef de antenne
   erop: zend nooit zonder.

## 3. Installeer de firmware

1. Open de [webinstaller](web-installer.md) in Chrome of Edge, kies **Community Edition** en het bord
   **CE Max (4" touch)**, en klik op **Connect and install**.
2. De hotspot start zijn eigen wifi-netwerk. Maak er verbinding mee en rond de
   [eerste installatie](setup.md) af.
3. Flash de modemfirmware vanaf de webpagina, onder **System > Firmware > MMDVM Modem Firmware**, als
   je modem zonder firmware of met een oude versie kwam.

## 4. De touch kalibreren

Elk touchscreen komt een beetje anders uit de fabriek. Komt een aanraking op de verkeerde knop
terecht, kalibreer hem dan vanuit de [seriële console](console.md), met de USB-kabel in de computer:

1. Typ `touch`. Vijf seconden lang toont de hotspot de ruwe waarde van elke aanraking en waar die op
   het scherm terechtkomt.
2. Raak het scherm aan bij de vier hoeken en noteer de x- en y-waarden aan de randen.
3. Sla op met `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. De standaard is
   `300 3800 300 3800 1 0 0`. Gebruik `swap` 1 als je vinger zijwaarts bewegen y verandert, en
   `invx`/`invy` 1 als een as omgekeerd is.
4. `get touchcal` toont wat is opgeslagen en `set touchcal default` gaat terug naar de standaard.

Een aanraking op het bovenste deel van het scherm maakt het scherm alleen wakker: de bediening zit in
de balk onderaan, zodat een verdwaalde aanraking niets in het menu kiest. `OK` bijna een seconde
vasthouden doet hetzelfde als de draaiknop vasthouden op de andere versies.

!!! tip "Als het beeld er verkeerd uitziet"
    - **Witte achtergrond of negatieve kleuren:** zet `CE_MAX_TFT_INVERT` op `true` in
      `src/boards/board_ce_max.h` en bouw opnieuw.
    - **Beeld op zijn kop:** `set flip 1` in de console (de touch draait mee).
    - **Beeld hapert of heeft strepen:** maak de draden van het scherm korter. Dat is 40 MHz door
      jumpers.

## Testlijst

Meld het in een issue, met foto's:

- [ ] De installer flasht en het 4" scherm toont beeld, met de juiste kleuren en de goede kant
      omhoog.
- [ ] De touchbalk reageert: `<` en `>` wisselen het scherm, `OK` bevestigt, `MENU` opent het menu.
- [ ] De modem wordt herkend en de portofoon praat met de hotspot.
- [ ] De modules passen in de behuizing en het deksel sluit zonder de draden af te knellen.
- [ ] De USB-kabel gaat door het zijvenster met de behuizing in de standaard.

## Licentie

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) voor de behuizing. Gemaakt door de
radioamateurgemeenschap, ter nagedachtenis aan Gustavo, PU4BLA. De bestanden en de scripts die ze
maken staan in
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
