# Aiuto e domande frequenti

## Dove chiedere

| Vuoi | Vai a |
|---|---|
| Fare una domanda, condividere un consiglio | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Segnalare qualcosa che non funziona | [Nuovo issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Suggerire una funzione | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Mostrare il tuo progetto | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Segnalare un problema di sicurezza | [Avviso privato](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Qualsiasi lingua è benvenuta. Allegare l'output di `diag` (console USB, oppure **Run diag** nell'
[installer online](web-installer.md)) risponde alla maggior parte delle domande in una volta sola.

Per una segnalazione di bug, allega il file di supporto: **Informazioni → Stato del sistema → Diagnostica → Scarica file di supporto** (o `support` sulla console). Contiene versione, `diag`, `stats`, impostazioni e log recente, senza alcuna password ([Diagnostica](diagnostics.md)).

## Domande frequenti

??? question "Quali reti DMR supporta?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) e riflettori XLX:
    parlano tutti lo stesso protocollo Homebrew. BrandMeister è la più provata in aria finora;
    i report dalle altre reti sono molto graditi. Vedi [Reti](networks.md).

??? question "È il firmware ufficiale?"
    No. È un'edizione della community costruita sul lavoro di PD2EMC e PD8JO, che non ne sono
    responsabili. I problemi di questa edizione vanno ai nostri issue, non a loro.

??? question "Come apro la dashboard senza conoscere l'indirizzo IP?"
    Premi la manopola → *Web page (QR code)* e inquadra lo schermo con la fotocamera del telefono.
    L'indirizzo è anche nella pagina Status (ruota la manopola) e su `http://<hostname>.local/`.

??? question "Lo schermo è buio dopo l'accensione"
    Ruota o premi la manopola: lo schermo potrebbe essere spento (menu → *Screen off*) o in standby (*Screen timeout*).
    Le versioni precedenti all'aggiornamento della manopola potevano restare buie dopo un avvio a freddo
    fino al ciclo di alimentazione successivo: aggiorna il firmware. Se lo schermo diventa nero mentre
    l'hotspot continua a funzionare, vedi [Risoluzione dei problemi](troubleshooting.md) (corretto
    nella v2026.12.07.3).

??? question "Come aggiorno il firmware?"
    Dall'hotspot stesso, senza computer: premi la manopola → *Firmware update*, oppure la pagina
    web *Firmware*, oppure `update install` sulla console. Vedi [Aggiornamento](update.md).

??? question "La pagina web può essere nella mia lingua?"
    Sì: inglese, spagnolo, portoghese, italiano, francese, giapponese, olandese e cinese semplificato. Usa il selettore in alto a
    destra di ogni pagina; di default segue la lingua del browser.

??? question "Come passo dal Wi-Fi di casa a quello del telefono?"
    Salva entrambi (pagina web *WiFi Config*, console `wifi add` o l'installer). In strada l'hotspot
    trova da solo quello nel raggio di ricezione; per forzarne uno, premi la manopola → *Wi-Fi
    networks* e premi la rete.

??? question "Funzionerà con la mia radio?"
    Con qualsiasi radio DMR (Tier II). Programma un canale simplex con la frequenza dell'hotspot,
    lo stesso color code e il **time slot 2**.

??? question "Simplex o duplex? Quale time slot?"
    Le schede supportate sono simplex (MMDVM_HS con un ADF7021), quindi l'hotspot lavora sul time
    slot 2.

??? question "E D-Star, YSF, P25 e NXDN?"
    YSF (System Fusion), D-Star, P25 e NXDN funzionano: scegline uno come modo attivo sullo schermo, nella
    pagina web o dalla console, e scegli un reflector o un talkgroup (vedi
    [YSF](networks.md#ysf-system-fusion), [D-Star](networks.md#d-star), [P25](networks.md#p25) e
    [NXDN](networks.md#nxdn)). È attivo un modo alla volta e il cambio non richiede riavvio.
    La parte di rete dei quattro modi è stata provata; le chiamate da una radio YSF, D-Star, P25 o NXDN
    non sono ancora state provate in aria, quindi le segnalazioni sono benvenute.

??? question "Come cambio i talkgroup senza la radio?"
    Sullo schermo (pagina TALKGROUPS), nella pagina web, oppure con `tg 91` nella console. Per
    rilasciare tutto, premi la manopola → *Disconnect TG (4000)*. Vedi [Talkgroups](talkgroups.md).

??? question "Ho collegato un talkgroup e dopo un po' è rimasto muto"
    I talkgroup dinamici scadono dopo un po' di tempo senza che tu trasmetta su di essi (è la rete
    a decidere quanto). Collegalo di nuovo, oppure rendilo statico nella pagina di self-care della rete.

??? question "Posso tornare al firmware di fabbrica?"
    Sì: [installer online](web-installer.md) → *Factory firmware*. Oppure tieni installati entrambi
    e passa dall'uno all'altro con `tools/slot.py` ([Installazione](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "Perdo le impostazioni quando aggiorno?"
    No, purché tu non scelga *Erase device*. L'aggiornamento web (*Firmware*) e
    `write_flash 0x10000 <board>-app.bin` le mantengono.

??? question "Può usare l'hotspot del mio telefono?"
    Sì: salvalo come una delle sei reti Wi-Fi. Su un iPhone attiva *Maximise Compatibility*
    (2,4 GHz). L'hotspot prova le reti salvate in ordine.

??? question "Ho due hotspot con lo stesso DMR ID"
    Assegna a ciascuno un ESSID diverso (`set essid 1`, `set essid 2`), altrimenti la rete ne
    scollega uno.

??? question "Quale frequenza devo usare?"
    Una consentita per gli hotspot dal piano di banda del tuo paese, lontana dagli ingressi dei
    ripetitori e dai segmenti satellitari. Se hai dubbi, chiedi alla tua associazione nazionale.

??? question "Quanto dura la batteria?"
    Dipende dalla batteria e dall'uso. Il profilo `balanced` (predefinito) e uno schermo meno
    luminoso aiutano; vedi [Alimentazione e batteria](power.md).

??? question "Posso vendere hotspot con questo firmware?"
    Non senza il consenso scritto di PD2EMC e PD8JO: la licenza è non commerciale. Vedi
    [Crediti e licenza](credits.md).

Sei ancora bloccato? Consulta [Risoluzione dei problemi](troubleshooting.md) e [Diagnostica](diagnostics.md), poi
chiedi in [Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
