# Aggiornamento

L'hotspot si aggiorna da solo dalle [release](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/releases)
di questo progetto: niente computer e nessun file da scaricare. Serve internet sul suo Wi-Fi.

## Canali: stabile e beta {#canali-stabile-e-beta}

| Canale | Cosa ricevi | Forma della versione |
|---|---|---|
| **Stabile** (predefinito) | Versioni già provate in aria da più persone. Consigliato a tutti. | `v2026.12.08.2` |
| **Beta** | Versioni di prova con le novità, pubblicate prima di diventare stabili. Anche le versioni stabili più recenti compaiono qui. | `v2026.12.09.1-beta` |

Il canale decide solo quale versione l'hotspot propone come *l'aggiornamento*. Puoi sempre
installare a mano qualsiasi versione dell'elenco, di entrambi i canali.

Cambia il canale con la manopola (prima riga della pagina di aggiornamento), nella pagina web
(*Canale di aggiornamento*) o nella console (`update channel beta`). Una build beta parte già sul
canale beta.

!!! tip "Hai trovato un problema in una beta?"
    Apri una [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues) con la
    versione (per esempio *v2026.12.09.1-beta*) e cosa è successo. Tornare alla stabile richiede un
    minuto (vedi sotto).

## Dalla manopola

Menu → **Aggiorna firmware**. La pagina mostra:

- la versione dell'hotspot e lo stato (*Aggiornato*, *Aggiornamento disponibile: vX*, ...);
- **Canale: Stabile / Beta**, la prima riga: premi per cambiarlo;
- le versioni che GitHub ha per questa scheda, dalla più recente, ognuna con *stabile* o *beta* e
  *installata*, *la più recente* o la data.

Ruota fino a una versione e premi: l'aiuto diventa *PREMI ANCORA PER INSTALLARE vX*. Premi ancora.
L'hotspot si riavvia, scarica la versione subito dopo l'avvio (circa un minuto, *non spegnere*) e
si riavvia di nuovo con essa.

## Tornare a una versione precedente (rollback) {#rollback}

Scegli una versione più vecchia nello stesso elenco (manopola, pagina web o
`update install <versione>`). Si installa come un aggiornamento. Le impostazioni restano.

!!! note "Versioni precedenti alla v2026.12.08.2"
    Non hanno canali né elenco delle versioni. Se torni a una di esse, il suo aggiornamento ti porta
    alla versione **stabile** più recente; per una beta o un'altra versione usa
    l'[installer online](web-installer.md) senza cancellare.

## Dalla pagina web

*Menu → System → Firmware*. La scheda **ESP32 firmware** mostra la versione, il selettore **Canale
di aggiornamento** e la versione più recente del canale (*Check now* chiede di nuovo a GitHub).
*Install the update and restart* la installa. **Scegli una versione (tornare indietro)** elenca
tutte le versioni con un pulsante *Install*. La pagina segue l'avanzamento e si ricarica quando
l'hotspot torna.

## Dalla console

```text
update                    # stato: questa build, canale, la più recente del canale
update check              # chiedi a GitHub adesso
update list               # tutte le versioni per questa scheda, stabili e beta
update channel stable     # oppure: update channel beta
update install            # la versione più recente del canale
update install v2026.12.07.4   # esattamente questa versione (più nuova o più vecchia)
```

## Dal browser

L'[installer online](web-installer.md) ha un selettore **Versione**: stabile più recente
(consigliata), beta più recente, versioni precedenti e la build di sviluppo. Non cancellare se vuoi
mantenere le impostazioni.

## Che versione ho?

La versione (per esempio *v2026.12.08.2*) appare in grande a ogni avvio, in basso a sinistra nei
menu della manopola, in *Menu → Crediti*, nel piè di pagina di ogni pagina web e con `version` sulla
console seriale. Indicala quando segnali un problema.

## Cosa succede, e cosa è sicuro

- **Prima si riavvia.** HTTPS ha bisogno di memoria interna che un hotspot acceso da ore non ha più
  in un solo blocco (era l'errore *Download failed (HTTP -5)*). Quindi salva la richiesta, si
  riavvia e scarica subito dopo l'avvio, prima che la rete DMR e il modem occupino quella memoria.
  Poi si riavvia nella nuova versione.
- Il firmware viene scritto nell'**altro** slot; quello in uso resta intatto finché il nuovo non è
  completo e verificato. Un download fallito non cambia nulla: l'hotspot si avvia normalmente con la
  versione che aveva e mostra il motivo.
- Un file per un'altra scheda viene rifiutato prima di scrivere (*Wrong firmware*).
- Le impostazioni (Wi-Fi, nominativo, rete, preferiti) restano.

!!! warning "Dual boot con il firmware di fabbrica"
    Se tieni il firmware del venditore nel primo slot e usi questo nel secondo
    ([Installazione → dual boot](install.md#3-keep-the-factory-firmware-dual-boot)), un
    aggiornamento scrive nel primo slot e **sostituisce il firmware di fabbrica**. Conserva il
    backup completo (`read_flash 0 ALL`).

## Numeri di versione

`vANNO.MESE.GIORNO.N`: la data della release e il suo numero in quel giorno. Una beta aggiunge
`-beta` (`-beta.2` per la seconda). Lo stesso numero senza `-beta` è più recente della beta: la beta
è diventata stabile.

## Altri modi

- **Installer nel browser:** installa di nuovo e scegli di *non* cancellare: le impostazioni restano.
- **File della release:** `esptool write_flash 0x10000 <scheda>-app.bin`.
