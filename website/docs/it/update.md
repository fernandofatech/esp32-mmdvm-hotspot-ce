# Aggiornamento

L'hotspot si aggiorna da solo dalle [release](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
di questo progetto: nessun computer e nessun file da scaricare. Serve internet sul suo Wi-Fi.

## Dalla manopola

Menu → **Firmware update**. La pagina mostra la versione presente nell'hotspot e l'ultima release:

- *Up to date*: niente da fare.
- *Update available*: premi una volta (*push again to install*), poi premi di nuovo. Il download dura
  circa un minuto; l'avanzamento compare sullo schermo e l'hotspot si riavvia con la nuova versione.

Quando c'è una release in attesa, la voce di menu stessa dice *Firmware update: vX ready*.

![Firmware update](../assets/screens/tft-update.png){ width="480" }

## Dalla pagina web

*Menu → System → Firmware*. La scheda **ESP32 firmware** mostra *Community Edition* con la sua
versione e l'ultima release (*Check now* interroga di nuovo). **Install** la scarica e la scrive; la
pagina segue l'avanzamento.

![Firmware page](../assets/screens/web/firmware.png)

*Other update options* mantiene i percorsi precedenti: caricare un file `.bin`, installare il
firmware originale di PD2EMC e PD8JO oppure (ETH-Elite) l'immagine di fabbrica.

## Dalla console

```text
update            # state: current, latest, progress
update check      # ask GitHub now
update install    # download and install the latest release
```

## Quale versione ho?

La versione (per esempio *v2026.12.07.3*) compare in grande a ogni avvio dell'hotspot, in basso a
sinistra nei menu della manopola, in *Menu → Crediti*, nel piè di pagina di ogni pagina web e con
`version` sulla console seriale. Indicala quando segnali un problema.

## Cosa succede e cosa è sicuro

- Il firmware viene scritto nell'**altro** slot applicativo; quello in esecuzione non viene toccato
  finché il nuovo non è completo e verificato. Un download fallito o interrotto non cambia nulla:
  riprova.
- Un file costruito per un'altra scheda viene rifiutato prima di scrivere qualsiasi cosa (*Wrong
  firmware*).
- Le impostazioni (Wi-Fi, nominativo, rete, preferiti) restano.
- Le build fatte dal tuo sorgente riportano `dev` e vedono ogni release come più recente.

!!! warning "Dual boot con il firmware di fabbrica"
    Se tieni il firmware del venditore nel primo slot e usi questo dal secondo
    ([Installazione → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), un
    aggiornamento scrive nel primo slot e **sostituisce il firmware di fabbrica**. Conserva il
    backup completo (`read_flash 0 ALL`): con quello puoi sempre riscrivere il firmware di fabbrica,
    oppure ripristinarlo dall'[installer online](web-installer.md).

## Altri modi

- **Installer da browser:** premi di nuovo il pulsante di installazione e scegli di *non* cancellare: le impostazioni restano.
- **File delle release:** `esptool write_flash 0x10000 <board>-app.bin`.
