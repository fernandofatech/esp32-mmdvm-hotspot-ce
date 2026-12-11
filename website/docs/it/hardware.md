# Costruiscilo da te

!!! tip "Richiesto dagli utenti"
    Questa pagina è stata scritta su richiesta degli utenti che volevano costruire l'hotspot da soli.

L'hotspot è fatto di due schede che dialogano su una linea seriale: un **ESP32-S3 con schermo a colori**
che esegue questo firmware (Wi-Fi, rete, schermo, pagina web) e un **modem MMDVM_HS** che si occupa della
parte radio (lo stesso modem degli hotspot Pi-Star). Puoi comprarle separatamente e collegarle con otto
fili, oppure comprare l'hotspot tascabile già pronto, che le contiene entrambe.

## Come funziona

![Come funziona l'hotspot: radio, modem, ESP32-S3, Wi-Fi e la rete DMR](../assets/diagrams/architecture.svg)

Cosa fa ogni parte:

| Parte | Compito |
|---|---|
| **Radio DMR** | Il tuo portatile o veicolare, programmato con frequenza, color code, slot e talkgroup dell'hotspot ([Configurazione](setup.md)). |
| **Modem MMDVM_HS** | Riceve e trasmette DMR in UHF a potenza bassissima (pochi milliwatt, per la stessa stanza o la stessa casa). Il suo STM32 esegue il firmware aperto MMDVM_HS di CA6JAU e converte la RF in frame DMR e viceversa. |
| **ESP32-S3** | Esegue questo firmware: parla con il modem sulla linea seriale, si collega alla rete DMR via Wi-Fi, instrada i frame voce nei due sensi, disegna lo schermo e serve la pagina web. |
| **Schermo e manopola** | Mostrano chi sta parlando, lo stato della rete e il menu; la manopola comanda tutto senza telefono ([Schermate](screens.md)). |
| **Batteria** | Opzionale. La T-Display-S3 la ricarica via USB e ne misura la tensione ([Alimentazione](power.md)). |
| **Rete DMR** | L'hotspot si collega come un qualsiasi ripetitore Homebrew ([Reti](networks.md)). |

Una chiamata, passo dopo passo: premi il PTT della radio → il modem riceve la RF e passa i frame DMR
all'ESP32 → l'ESP32 li invia via internet alla rete → la rete li inoltra a tutti sul talkgroup. Le
chiamate dalla rete fanno lo stesso percorso al contrario ed escono dal modem verso la tua radio.

## Opzione 1: l'hotspot tascabile già pronto

Online si vende un hotspot tascabile con schermo a colori da 1,9", manopola e batteria, di solito
descritto come "ESP32 MMDVM hotspot 1.9 inch LCD". Dentro c'è lo stesso progetto dell'opzione 2: un
modulo ESP32-S3 con la piedinatura della LilyGO T-Display-S3 (marcato "JumboSPOT ESP32 V1.0") e un modem
MMDVM_HS simplex. Questo firmware funziona su di esso: installalo dalla pagina [Installazione](install.md).

!!! warning
    Questi dispositivi sono venduti da terzi con una copia modificata del firmware di PD2EMC e PD8JO,
    senza il permesso degli autori (vedi [Crediti](credits.md)). Questo progetto non vende nulla e non ha
    legami con quei venditori. Se puoi, costruisci il tuo.

!!! info "Esaurito (dicembre 2026)"
    L'annuncio abituale di questo modello su AliExpress è esaurito, quindi i link che trovi potrebbero non funzionare più. Molti esemplari sono già in uso con questo firmware, e la comunità ha chiesto al venditore di rimetterlo in vendita. Nel frattempo costruisci il tuo (opzione 2) o usa le schede aperte di questo progetto ([CE Pocket](pocket.md), [CE Lite](ce-lite.md)).

    Era venduto da [Selected Tool Store su AliExpress](https://a.aliexpress.com/_Evji2mA). È un apparecchio molto buono: se ne vuoi uno, contatta il negozio e chiedi di rimetterlo in vendita. Il firmware è gratuito e si installa dal browser in pochi minuti. È un progetto della comunità: cerchiamo l'amore per il radiantismo, non il profitto.

## Opzione 2: costruiscilo con i componenti

### Lista della spesa

| Qtà | Componente | Cosa cercare | Esempio |
|---|---|---|---|
| 1 | **LilyGO T-Display-S3** | La versione **LCD 1,9" semplice** (non AMOLED, non Touch, non Long). ESP32-S3 con 16 MB di flash e 8 MB di PSRAM. Ordinala **con i pin saldati** se non saldi. | [Negozio LILYGO su AliExpress](https://www.aliexpress.com/item/1005004898948906.html) |
| 1 | **Modem MMDVM_HS, simplex** | "MMDVM jumbospot simplex", "MMDVM_HS_Hat" per Raspberry Pi, **UHF** (430–440 MHz). Un chip ADF7021. Solo la scheda o il kit con antenna; non servono il Raspberry Pi, l'OLED né il case. Le schede duplex (due chip) non sono ancora supportate. | [Scheda](https://www.aliexpress.com/item/4000970674794.html), [kit con antenna](https://www.aliexpress.us/item/3256806873109180.html) |
| 1 | **Antenna UHF** | Piccola antenna SMA per 430–440 MHz. Di solito è inclusa con il modem. | |
| 1 | **Encoder rotativo con pulsante** | EC11, 5 pin (A, B, C e due per il pulsante). Opzionale ma consigliato: senza, usi i due pulsanti della T-Display-S3. | [EC11 sfuso](https://www.aliexpress.us/item/3256805559743740.html), [modulo EC11](https://www.aliexpress.us/item/2255801055742758.html) |
| 1 | **Batteria Li-ion/LiPo** | Opzionale. 3,7 V a cella singola con spina **JST 1.25 mm** a 2 pin (il connettore della T-Display-S3); da 500 a 1500 mAh bastano e avanzano. **Controlla la polarità** rispetto alla scheda prima di collegarla: le batterie economiche arrivano spesso invertite. | [Cerca su AliExpress](https://www.aliexpress.com/w/wholesale-3.7v-lipo-battery-jst-1.25.html) |
| 8+ | **Cavetti jumper** | Cavetti Dupont femmina-femmina, o filo sottile se saldi. | |

I link sono esempi, non consigli su un venditore: gli annunci cambiano spesso, quindi controlla
descrizione e foto prima di comprare. I prezzi si aggirano di solito sui 25 USD per la T-Display-S3 e
tra 10 e 15 USD per il modem.

### Collegamenti

Il modem ha un connettore Raspberry Pi da 40 pin. Se ne usano solo sei. Il pin 1 è quello con la
piazzola quadrata (o marcato "1"); i pin dispari stanno su una fila, quelli pari sull'altra.

![Collegamento della T-Display-S3 al modem MMDVM_HS e all'encoder rotativo](../assets/diagrams/wiring.svg)

| T-Display-S3 | Va a | Note |
|---|---|---|
| GPIO 43 | pin 8 del modem | L'ESP32 trasmette, il modem riceve (115200 baud) |
| GPIO 44 | pin 10 del modem | Il modem trasmette, l'ESP32 riceve |
| GPIO 17 | pin 38 del modem | BOOT0 del modem: serve solo per aggiornare il firmware del modem dalla pagina web |
| GPIO 18 | pin 40 del modem | RESET del modem: l'hotspot resetta il modem a ogni avvio |
| 3V3 | pin 1 del modem | Alimenta il modem (assorbe ben meno di 100 mA) |
| GND | pin 6 del modem | Massa comune |
| GPIO 2 | encoder A | Il firmware attiva i pull-up interni, niente resistenze |
| GPIO 1 | encoder B | Se la manopola gira al contrario, scambia A e B |
| GPIO 0 | pulsante dell'encoder | L'altro pin del pulsante va a GND. È lo stesso pin del pulsante BOOT |
| GND | encoder C | Pin comune, quello centrale dei tre |

!!! note
    GPIO 0 è anche il pulsante BOOT. Se la manopola è premuta quando la scheda si accende, l'ESP32 parte
    in modalità download invece che come hotspot; basta rilasciarla e premere RESET.

Questi sono i valori predefiniti del firmware e gli stessi pin dell'hotspot già pronto. Se colleghi in
modo diverso, cambiali nella pagina web in **Settings → Hardware Settings**.

### Assemblaggio

1. **Collega e prova prima di chiudere qualsiasi cosa.** Collega la T-Display-S3 al computer via USB-C.
2. **Installa il firmware** dall'[installer online](web-installer.md) (scegli la build TFT 1,9" / LilyGO).
3. **Collegalo al Wi-Fi** e imposta nominativo e DMR ID ([Configurazione](setup.md)).
4. **Controlla il modem.** La schermata di stato non deve mostrare **NO MODEM**; nella pagina web il
   firmware del modem appare come `MMDVM_HS_Hat-v1.x.x`. Se compare NO MODEM, controlla prima i pin 8 e
   10 (TX e RX sono incrociati: il TX dell'ESP32 va all'RX del modem).
5. **Avvita l'antenna prima di qualsiasi trasmissione.** Trasmettere senza antenna può danneggiare il
   modem.
6. **Programma la radio** con frequenza, color code e slot mostrati nella schermata **Radio setup**
   dell'hotspot, e fai una chiamata di prova sul TG 91 o su un talkgroup eco (parrot).
7. **Chiudi tutto.** Va bene una piccola scatola per progetti o un case stampato in 3D; tieni l'antenna
   fuori da qualsiasi scatola metallica.

!!! warning "Licenza e frequenze"
    Si tratta di un apparato radioamatoriale: serve una licenza di radioamatore per trasmettere, e la
    frequenza deve rientrare nella banda radioamatoriale del tuo paese e nel band plan per gli hotspot in
    fonia digitale. Il firmware è gratuito per i radioamatori con licenza, solo per uso non commerciale
    (vedi [Crediti](credits.md)).

## La scheda CE Lite (la più economica)

Una scheda semplice da 98 x 74 mm, solo con componenti a foro passante (basta un saldatore normale), che
ospita tre moduli già pronti: un ESP32-S3-DevKitC-1 N16R8, lo stesso modem MMDVM_HS e uno schermo SPI da
1,9" a 8 pin con lo stesso pannello della T-Display-S3. Costa circa 24-45 US$ per hotspot, quasi tutto
il modem e il DevKit, e non ha batteria (alimentazione USB). Nell'installer scegli **CE Lite**. File,
elenco componenti e montaggio: [hardware/ce-lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite). È ancora un progetto: nessuna scheda è
stata ancora prodotta. Pagina completa, con foto, case e video: [CE Lite](ce-lite.md).

## La CE Max (schermo touch da 4")

Una versione da scrivania senza nessuna scheda da produrre: YD-ESP32-S3 N16R8, uno schermo SPI da 4" (480 x 320)
touch e il modem MMDVM_HS, collegati con cavetti dupont in un case stampato in 3D. Circa 40-60 US$.
Nell'installer scegli **CE Max (4" touch)**. È ancora un progetto: nessuno l'ha ancora montata. Pagina completa: [CE Max](ce-max.md).

## Altre schede

Il firmware funziona anche sulla scheda ETH-Elite ESP32-S3, con OLED e porta Ethernet opzionale (build
`eth-elite`). Tutti i GPIO delle due schede sono in
[HARDWARE.md](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/blob/main/HARDWARE.md).
L'hai costruito su un'altra scheda? Apri una issue con i dettagli perché venga aggiunta
([Contribuire](contributing.md)).
