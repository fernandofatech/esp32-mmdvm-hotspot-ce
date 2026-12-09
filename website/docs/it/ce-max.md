---
description: "CE Max: l'hotspot DMR da scrivania con schermo touch da 4\". Solo moduli pronti (YD-ESP32-S3, schermo SPI touch da 4\" e modem MMDVM_HS), collegati con jumper, in un case stampato in 3D. Nessuna scheda da far produrre."
image: assets/og/max-en.jpg
---

# CE Max: schermo grande, nessuna scheda da far produrre

La **CE Max** è l'hotspot da scrivania di questa comunità: uno **schermo touch da 4"**, più facile da
leggere da lontano e da usare con il dito. La monti a casa solo con **moduli pronti**, uniti da fili
con connettore (jumper). Non c'è nessuna scheda da far produrre né componenti da saldare su una scheda:
solo i pin dei moduli, che a volte arrivano sciolti.

![CE Max in piedi sulla scrivania, con lo schermo da 4 pollici e l'antenna verso l'alto](../assets/max/hero.jpg)

!!! warning "Progetto: nessuno ne ha ancora montata una"
    Il firmware compila (versione `ce-max`) e il case è stato disegnato sulle misure dei moduli,
    ma **nessuna CE Max è stata ancora montata**: lo schermo da 4" e il touch non hanno mai funzionato su hardware.
    Se ne monti una, racconta il risultato in una
    [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).

## Cosa ottieni

| Di fronte | Di lato |
|---|---|
| ![di fronte, con la barra touch in basso](../assets/max/frente.jpg) | ![di lato, inclinata di 15 gradi nella culla](../assets/max/lado.jpg) |
| ![retro: prese d'aria e le viti del coperchio](../assets/max/tras.jpg) | ![senza coperchio: modem, ESP32 e i fili](../assets/max/dentro.jpg) |

![tutti i pezzi separati](../assets/max/explodida.jpg)

- **Schermo touch da 4,0"**, 480 x 320, il comune modulo rosso (ST7796S con touch resistivo
  XPT2046). L'interfaccia dell'hotspot occupa la parte alta, ingrandita, e in basso c'è una **barra
  touch** con quattro pulsanti: `<`, `OK`, `>` e `MENU`.
- **YD-ESP32-S3 N16R8**: è l'hotspot, con Wi-Fi, reti e il pannello web.
- **Modem MMDVM_HS simplex** in formato Raspberry Pi Zero, lo stesso degli hotspot commerciali.
- **Antenna in alto**, su un connettore SMA da pannello collegato al modem con un cavo corto.
- Funziona via **USB**, dal lato destro: niente batteria.
- Case da **122 x 86 x 40 mm** in tre pezzi stampati, in piedi su una culla inclinata di 15°.

## Quanto costa

Circa **40-60 US$**, quasi tutto per il modem e lo schermo, più circa 5 US$ di plastica e viti. I
prezzi cambiano ogni settimana: controlla prima di comprare.

| Pezzo | Qtà | Circa (US$) |
|---|---|---|
| YD-ESP32-S3 **N16R8** (16 MB di flash, 8 MB di PSRAM) | 1 | 6-9 |
| Schermo 4,0" SPI 480x320 **ST7796S con touch XPT2046** (quello rosso, con lettore SD) | 1 | 10-15 |
| Modem MMDVM_HS simplex, formato Pi Zero | 1 | 15-30 |
| Cavo U.FL a SMA femmina da pannello, circa 10 cm | 1 | 1-2 |
| Antenna UHF con SMA maschio | 1 | 2-4 |
| Jumper femmina-femmina da 20 cm (una fila da 40) | 1 | 1,50 |
| Viti: 4 M3 x 8 (schermo), 4 M3 x 10 (coperchio), 4 M2.5 x 6 (modem) | | 1 |
| Circa 110 g di PETG | | 2,50 |

## Collegamenti

Tutto con jumper femmina-femmina. Segui la tabella e controlla due volte prima di collegare l'USB.

| Segnale | GPIO dell'ESP32 | Va a |
|---|---|---|
| Schermo SCK / SDI (MOSI) | 12 / 11 | schermo |
| Schermo CS / DC / RESET / LED | 10 / 9 / 8 / 14 | schermo |
| Touch T_CLK / T_DIN / T_DO / T_CS / T_IRQ | 5 / 6 / 7 / 15 / 16 | schermo (pin `T_`) |
| UART TX / RX dell'ESP32 | 17 / 18 | modem, pin 8 / 10 |
| BOOT0 / RESET del modem | 21 / 47 | modem, pin 38 / 40 |
| 5V | 5V | modem, pin 2, e VCC dello schermo |
| 3V3 | 3V3 | modem, pin 1 |
| GND | GND | modem, pin 6, e GND dello schermo |

Il touch ha i suoi fili, separati da quelli dello schermo. Il lettore SD dello schermo non viene usato.

## 1. Stampa il case

Tre pezzi, **senza supporti**, in
[`hardware/ce-max/caixa/`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max/caixa):

| File | Pezzo | Stampa |
|---|---|---|
| `frente.stl` | cornice e pareti: finestra dello schermo, colonnine, foro dell'antenna, finestra dell'USB | faccia in giù |
| `traseira.stl` | coperchio posteriore: guide dell'ESP32, distanziali del modem, prese d'aria | lato esterno in giù |
| `pe.stl` | culla inclinata di 15° | base in giù |

PETG o ASA, strati da 0,2 mm, 3 pareti, riempimento 20%.

!!! tip "Misura prima i tuoi moduli"
    Il case segue le misure più comuni: schermo da 105,4 x 68 mm con fori M3 a 3,2 mm dai bordi,
    YD-ESP32-S3 da 64 x 28 mm, modem da 65 x 30 mm. Se il tuo modulo è diverso, le misure sono
    in cima a `caixa_max.py`: cambiale e rigenera gli STL con Blender.

## 2. Monta tutto

1. Fissa lo **schermo** sulle quattro colonnine del frontale con viti M3 x 8, il vetro rivolto verso la finestra
   e i pin sul lato sinistro.
2. Fai passare il **connettore SMA da pannello** nel foro in alto, dall'interno verso l'esterno, e stringi il dado.
3. Fissa il **modem** sui distanziali del coperchio con viti M2.5 x 6, i chip rivolti verso l'interno, e collega
   l'U.FL del cavo dell'antenna.
4. Inserisci l'**ESP32** capovolto tra le guide del coperchio, con l'USB dal lato della finestra.
5. Collega i **jumper** seguendo la tabella sopra.
6. Chiudi il coperchio con quattro M3 x 10 e appoggia il case sulla culla. Avvita l'antenna: non trasmettere mai
   senza.

## 3. Installa il firmware

1. Apri l'[installer web](web-installer.md) in Chrome o Edge, scegli **Community Edition** e la
   scheda **CE Max (4" touch)**, poi clicca su **Connect and install**.
2. L'hotspot crea la sua rete Wi-Fi. Collegati e completa la [prima configurazione](setup.md).
3. Scrivi il firmware del modem dalla pagina web, in **System > Firmware > MMDVM Modem Firmware**, se
   il tuo modem è arrivato senza o con una versione vecchia.

## 4. Calibra il touch

Ogni schermo touch esce dalla fabbrica un po' diverso. Se il tocco finisce sul pulsante sbagliato, calibralo
dalla [console seriale](console.md), con il cavo USB collegato al computer:

1. Digita `touch`. Per 5 secondi l'hotspot mostra il valore grezzo di ogni tocco e dove cade sullo schermo.
2. Tocca vicino ai quattro angoli e annota i valori di x e di y ai bordi.
3. Salva con `set touchcal <xmin> <xmax> <ymin> <ymax> [swap] [invx] [invy]`. Il valore predefinito è
   `300 3800 300 3800 1 0 0`. Usa `swap` 1 se muovendo il dito in orizzontale cambia la y, e `invx`/`invy`
   1 se un asse è invertito.
4. `get touchcal` mostra cosa è salvato e `set touchcal default` torna al valore predefinito.

Un tocco nella parte alta dello schermo lo risveglia soltanto: i comandi sono nella barra in basso, così un
tocco involontario non sceglie niente nel menu. Tenere premuto `OK` per quasi un secondo fa lo stesso che
tenere premuta la manopola nelle altre versioni.

!!! tip "Se l'immagine è strana"
    - **Sfondo bianco o colori in negativo:** cambia `CE_MAX_TFT_INVERT` in `true` in
      `src/boards/board_ce_max.h` e compila di nuovo.
    - **Immagine capovolta:** `set flip 1` nella console (il touch gira insieme).
    - **Immagine disturbata o con righe:** accorcia i fili dello schermo. Sono 40 MHz che passano per dei jumper.

## Lista dei test

Segnalalo in una issue, con foto:

- [ ] L'installer scrive il firmware e lo schermo da 4" mostra l'immagine, con i colori giusti e nel verso giusto.
- [ ] La barra touch risponde: `<` e `>` cambiano schermata, `OK` conferma, `MENU` apre il menu.
- [ ] Il modem viene rilevato e la radio parla con l'hotspot.
- [ ] I moduli entrano nel case e il coperchio si chiude senza schiacciare i fili.
- [ ] Il cavo USB entra dalla finestra laterale con il case sulla culla.

## Licenza

[CERN-OHL-S-2.0](https://ohwr.org/cern_ohl_s_v2.txt) per il case. Realizzata dalla comunità dei
radioamatori, in memoria di Gustavo, PU4BLA. I file e gli script che li generano sono in
[`hardware/ce-max`](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-max).
