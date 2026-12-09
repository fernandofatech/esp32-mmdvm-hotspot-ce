---
description: "CE Lite: l'hotspot DMR più economico della comunità. Tre moduli pronti (ESP32-S3 DevKit, modem MMDVM_HS e schermo SPI da 1,9\") su una scheda semplice da 98 x 74 mm, solo con componenti a foro passante, e un case stampato in 3D che sta in piedi sulla scrivania. Circa 24-45 US$."
image: assets/og/lite-en.jpg
---

# CE Lite: l'hotspot più economico

La **CE Lite** è la versione più economica dell'hotspot di questa comunità. Invece di una scheda che la fabbrica
salda per intero, come la [CE Pocket](pocket.md), riunisce **tre moduli pronti** su una scheda semplice,
solo con componenti a foro passante, che si saldano con un normale saldatore. Sta in piedi sulla scrivania
in un case stampato in 3D, con lo schermo e la manopola rivolti verso di te e l'antenna verso l'alto.

![CE Lite nel suo case, in piedi sulla scrivania, antenna verso l'alto](../assets/lite/hero.jpg)

!!! warning "Solo progetto: nessuna scheda è stata ancora prodotta"
    La scheda supera i controlli automatici (DRC ed ERC senza errori) e il firmware compila
    (`ce-lite`), ma **nessuno ne ha ancora montata una**, e lo schermo SPI non ha ancora funzionato su hardware.
    Ordina un piccolo lotto, montane una e racconta il risultato in una
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Video

Circa due minuti, narrato da PU2TQF: cosa c'è sulla scheda, quanto costa e come montarla.

<video controls preload="none" poster="../../assets/video/lite-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../assets/video/lite-en.mp4"></video>

La narrazione è in inglese.

## Cosa ottieni

| Nel case | Di lato |
|---|---|
| ![di fronte](../assets/lite/caixa-frente.jpg) | ![di lato, inclinato indietro di 15 gradi](../assets/lite/caixa-lado.jpg) |
| ![retro: prese d'aria e canale del cavo](../assets/lite/caixa-tras.jpg) | ![case aperto: frontale, scheda e piede](../assets/lite/caixa-explodida.jpg) |

| Scheda montata | I moduli |
|---|---|
| ![scheda con i tre moduli](../assets/lite/placa-hero.jpg) | ![moduli fuori dagli zoccoli](../assets/lite/explodida.jpg) |
| ![vista dall'alto](../assets/lite/frente.jpg) | ![retro della scheda](../assets/lite/verso.jpg) |

- **ESP32-S3-DevKitC-1 N16R8** (o un clone con la stessa piedinatura 2 x 22): è l'hotspot vero e proprio, con
  Wi-Fi, reti e il pannello web. USB in basso.
- **Modem MMDVM_HS simplex** in formato Raspberry Pi Zero, lo stesso degli hotspot commerciali, con
  l'antenna in alto.
- **Schermo IPS da 1,9", 170 x 320**, modulo SPI a 8 pin. Stesso vetro del T-Display-S3, quindi tutte le schermate
  del firmware appaiono uguali.
- **Manopola** EC11 che gira e si preme, un pulsante **NEXT** e un **LED** di stato.
- Funziona via **USB**: niente batteria.
- Scheda da **98 x 74 mm**, due strati, sotto i 10 x 10 cm (la misura più economica presso i produttori), con
  **solo componenti a foro passante**: nessun assemblaggio in fabbrica.

## Quanto costa

Circa **24-45 US$ per hotspot**, quasi tutto per il modem e il DevKit, più circa 5 US$ per
il case. I moduli arrivano da negozi i cui prezzi cambiano ogni settimana: controlla prima di comprare. La tabella
completa, con i codici LCSC dei componenti piccoli, è nel
[README della scheda](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite#parts-and-cost).

| Componente | Q.tà | Circa (US$) |
|---|---|---|
| Scheda da 98 x 74 mm, 2 strati (lotto da 5) | 1 | 0,40 + spedizione |
| ESP32-S3-DevKitC-1 N16R8 o clone | 1 | da 4,50 a 13 |
| Modem MMDVM_HS simplex, formato Pi Zero | 1 | da 15 a 25 |
| Schermo IPS 1,9" ST7789 170x320 SPI, 8 pin | 1 | da 3 a 5 |
| Strip di pin: 2 femmina 1x22, 1 maschio 2x20, 1 femmina 1x8 | | 0,60 |
| Encoder EC11 con pulsante, albero da 20 mm, e cappuccio della manopola | 1 | da 0,50 a 2,30 |
| Pulsante 6 x 6 mm (alto 5 mm), LED 3 mm, resistenza 1k, 100 µF, 100 nF | | 0,15 |
| **Case:** adattatore SMA a 90°, maschio-femmina | 1 | 1 |
| **Case:** cavo USB-C con spina a L (90°) | 1 | 2 |
| **Case:** 3 viti autofilettanti M3 x 16 e circa 70 g di PETG | | 1,60 |

## Collegamenti

| Segnale | GPIO del DevKit | Va a |
|---|---|---|
| UART TX / RX dell'ESP32 | 17 / 18 | modem, pin 8 / 10 |
| BOOT0 / RESET del modem | 16 / 15 | modem, pin 38 / 40 |
| Schermo SCL / SDA | 12 / 11 | schermo |
| Schermo CS / DC / RES / BLK | 10 / 9 / 14 / 13 | schermo |
| Manopola A / B | 4 / 5 | EC11 |
| Pressione della manopola | 0 (BOOT) | EC11 |
| Pulsante NEXT | 6 | SW2 |
| LED di stato | 7 | D1, tramite R1 |

!!! tip "Controlla l'ordine dei pin dello schermo prima di saldare"
    La maggior parte dei moduli SPI da 1,9" usa `GND VCC SCL SDA RES DC CS BLK`, ma alcuni venditori
    scambiano dei pin. Se il tuo è diverso, collegalo con ponticelli corti.

## 1. Ordina la scheda

Carica [`ce-lite-gerbers.zip`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/raw/main/hardware/ce-lite/fab/ce-lite-gerbers.zip)
su [JLCPCB](https://jlcpcb.com) o [PCBWay](https://www.pcbway.com): **2 strati, 1,6 mm**, qualsiasi colore,
finitura HASL, 5 schede. **Nessun assemblaggio**: non ci sono componenti SMD. Lo schema e i disegni di montaggio
sono in [`hardware/ce-lite/fab`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/fab).

## 2. Salda

![la scheda, lato frontale](../assets/lite/placa-top.png)

1. Prima i componenti più bassi: R1, C2, il pulsante NEXT.
2. Le due strip femmina 1x22 del DevKit, la strip maschio 2x20 del modem, la femmina 1x8
   dello schermo, C1 (il terminale lungo va al `+`) e la manopola.
3. Il **LED**: se userai il case, lascia i **terminali lunghi**, con la cima del LED a circa 15 mm
   dalla scheda, così si vede dal forellino sul frontale.
4. Inserisci il DevKit con l'USB sul bordo inferiore, il modem con l'SMA in alto e lo schermo
   rivolto verso l'alto.

## 3. Stampa il case

Quattro pezzi, **senza supporti**, in
[`hardware/ce-lite/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite/caixa):

| File | Pezzo | Stampa |
|---|---|---|
| `frente.stl` | frontale: finestra dello schermo, manopola, NEXT, LED e apertura dell'antenna | faccia in giù |
| `fundo.stl` | retro: appoggi della scheda, fori delle viti, prese d'aria | retro in giù |
| `pe.stl` | piede: culla inclinata di 15°, canale del cavo | base in giù |
| `botao.stl` | astina del pulsante NEXT | testa in giù |

PETG o ASA, strati da 0,2 mm, 3 pareti, riempimento 20%. Chiuso, il case misura 105 x 82,5 x 25 mm.

## 4. Monta tutto

1. Appoggia la scheda, con i moduli, sugli appoggi del retro.
2. Inserisci l'astina del NEXT nel suo foro sul frontale, dall'interno, e chiudi il frontale sulla scheda.
   Tre viti **M3 x 16** entrano dal retro, attraversano la scheda e si avvitano nelle colonnine del frontale. Gli spessori
   del frontale tengono il modem sul suo connettore.
3. Inserisci il cappuccio sulla manopola dell'encoder.
4. Avvita l'**adattatore SMA a 90°** sull'SMA del modem, attraverso l'apertura nell'angolo in alto,
   giralo verso l'alto e avvita l'antenna. Non trasmettere mai senza antenna.
5. Collega un cavo USB-C con **spina a L** alla porta del DevKit marcata **USB** (in basso), appoggia il
   case sul piede e fai passare il cavo all'indietro nel canale.

## 5. Installa il firmware

1. Apri l'[installer web](web-installer.md) in Chrome o Edge, scegli **Community Edition** e la
   scheda **CE Lite (DevKit + SPI TFT)**, poi clicca su **Connect and install**.
2. L'hotspot crea la sua rete Wi-Fi. Collegati e completa la [prima configurazione](setup.md).
3. Scrivi il firmware del modem dalla pagina web, in **System > Firmware > MMDVM Modem Firmware**, se
   il tuo modem è arrivato senza o con una versione vecchia.
4. Se l'immagine è capovolta, digita `set flip 1` nella [console seriale](console.md).

## Lista dei test

Segnalalo in una issue, con foto:

- [ ] Prima di alimentare, nessun corto tra **3V3** e **GND**.
- [ ] L'installer web scrive il firmware e lo schermo mostra l'immagine (lo schermo SPI è la parte nuova).
- [ ] Manopola: girando cambia schermata, premendo si apre il menu. NEXT e il LED funzionano.
- [ ] Il modem viene rilevato e la radio parla con l'hotspot.
- [ ] Nel case: lo schermo si vede tutto dalla finestra, la manopola e NEXT non sfregano, il LED
      si vede.
- [ ] L'antenna sull'adattatore a 90° è salda e il cavo USB entra nel canale del piede.

## Licenza

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt). Realizzata dalla comunità dei radioamatori, in memoria
di Gustavo, PU4BLA. I file, gli script che li generano e le note complete sono in
[`hardware/ce-lite`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite).
