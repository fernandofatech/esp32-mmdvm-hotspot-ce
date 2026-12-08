# Risoluzione dei problemi

??? question "Il ricetrasmettitore non sente nulla dalla rete"
    - `diag`: *Network* è OK? In caso contrario, guarda la riga del login e i [problemi di login](networks.md#login-problems).
    - Frequenza e color code sul ricetrasmettitore esattamente come sull'hotspot, **time slot 2**.
    - C'è un talkgroup collegato? BrandMeister invia solo ciò a cui sei iscritto: `tg 91` per provare.
    - `txtest`: il tuo ricetrasmettitore dovrebbe mostrare il tuo nominativo e TG 9. In caso contrario, è il lato RF
      (frequenza, color code o la lista RX del ricetrasmettitore).

??? question "La rete non mi sente"
    - Il log dovrebbe mostrare `RF→Net` quando trasmetti. Se non c'è nulla: l'hotspot non decodifica
      il tuo ricetrasmettitore. Controlla frequenza, color code, slot 2 e prova un'altra frequenza.
    - `RS FAILED` nel log: il segnale è debole o fuori frequenza. Avvicinati, oppure regola
      l'offset RX del modem (*Modem Settings*).

??? question "L'audio è a scatti o robotico"
    - `diag` → *Audio underruns* e *Latency*. Underrun con latenza alta o segnale Wi-Fi debole:
      avvicinati al punto di accesso oppure usa il profilo di alimentazione `performance`.
    - Underrun con una buona connessione: apri una issue con `stats`.

??? question "Audio a scatti dalla mia radio, o BER alto"
    Probabilmente il modem è un po' fuori frequenza. Calibralo: menu della manopola, *Calibra*
    ([come](screens.md#calibrate)). Trasmetti, ruota la manopola finché il BER è al minimo e premi
    per salvare. Senza schermo: `calib` mostra il BER dell'ultima chiamata, e `set rxoffset <Hz>` /
    `set txoffset <Hz>` cambiano subito gli offset; trasmetti di nuovo e confronta.

??? question "Login rifiutato"
    Vedi i [problemi di login](networks.md#login-problems). Il caso più comune: BrandMeister o TGIF con
    la password dell'account invece della password **hotspot**, e due hotspot con lo stesso ID
    senza ESSID diversi.

??? question "Continua ad aprire MMDVM-Setup"
    Nessuna delle reti Wi-Fi salvate ha risposto. `wifi scan` mostra cosa c'è nel raggio; `wifi list`
    cosa è salvato. Hotspot dei telefoni: attiva *Maximise compatibility* (iPhone), solo 2,4 GHz.

??? question "Lo schermo è scuro dopo un aggiornamento"
    Il firmware per le schede OLED è stato installato su una scheda TFT. Installa la build `tdisplay-s3`
    dalla [pagina di installazione](install.md).

??? question "Lo schermo è diventato nero mentre l'hotspot continuava a funzionare"
    Corretto nella v2026.12.07.3: ora l'hotspot aggiorna il pannello ogni pochi secondi e dopo ogni
    chiamata, e la prima rotazione della manopola dopo un minuto senza toccarla riavvia il pannello.
    Con una versione precedente, [aggiorna](update.md).

    Se succede ancora: ruota la manopola una volta e aspetta un secondo. Se lo schermo resta nero,
    [apri una issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) con
    la versione (piè di pagina della pagina web, oppure `version` sulla console) e cosa stava facendo
    l'hotspot in quel momento.

??? question "Lo schermo è capovolto"
    `set flip 1` sulla console, oppure *Rotate screen 180°* nella dashboard web.

??? question "Ho dimenticato la password web"
    Usa la console: tutto si può impostare da lì, senza il login web. Come ultima risorsa,
    premi tre volte la manopola durante la schermata di avvio e conferma con altre tre pressioni:
    questo **cancella tutte le impostazioni** (si torna a admin / pi-star, senza Wi-Fi).

??? question "Tornare al firmware di fabbrica"
    Se hai installato con `tools/flash-app1.sh`: `tools/slot.py app0`. Se hai cancellato il dispositivo:
    scrivi il tuo backup (`esptool write_flash 0 backup-16MB.bin`). Senza backup, vedi
    l'[archivio del firmware di fabbrica](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).

Quando segnali un problema, indica la versione: è in basso nei menu, in *Menu → Crediti*, nel piè
di pagina della pagina web e nella risposta a `version` sulla console. Aggiungi anche l'output di
`diag`.
Oppure allega semplicemente il [file di supporto](diagnostics.md): contiene tutto questo, senza alcuna password.
