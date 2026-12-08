---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
---

# ESP32 MMDVM Hotspot: Community Edition

Un hotspot DMR, YSF, D-Star, P25 e NXDN che sta in tasca: un ESP32 con un hat MMDVM_HS (ADF7021), Wi-Fi, una batteria e uno
schermo da 1,9". Questa **community edition** si basa sull'
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) di **PD2EMC & PD8JO** e aggiunge
il supporto a tutte le reti DMR Homebrew, il controllo dei talkgroup dall'hotspot stesso, un audio di rete migliore e una
diagnostica molto più approfondita.

!!! note "In memoria di PU4BLA"
    Questa edizione è dedicata a Gustavo, PU4BLA (Silent Key, 2024), i cui video hanno insegnato a una generazione di radioamatori brasiliani a costruire hotspot MMDVM e a usare il DMR. [Leggi l'omaggio](in-memory.md).

!!! info "Non è la versione ufficiale"
    Questa edizione è mantenuta dalla comunità (contributore principale: PU2TQF). Tutto il merito del
    software originale va a PD2EMC & PD8JO. Segnala i problemi di questa edizione nelle
    [nostre issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), non agli autori originali.

!!! tip "Novità della v2026.12.07.4, su richiesta degli utenti"
    YSF, D-Star, P25 e NXDN accanto al DMR, un modo alla volta: vedi [Reti](networks.md#ysf-system-fusion). BM LIVE e la gestione BrandMeister / TGIF: vedi [Schermate](screens.md#bm-live) e [Talkgroup](talkgroups.md#bm-manager). Profili, calibrazione con il BER, comandi remoti dalla radio, test del jitter, file di supporto, pagina della chiamata in diretta e APRS-IS: vedi il [Registro delle modifiche](changelog.md). La parte radio dei nuovi modi, la calibrazione con il BER, i comandi remoti e la gestione BrandMeister / TGIF non sono ancora stati provati in aria.

[Installer online](web-installer.md){ .md-button .md-button--primary }
[Installa](install.md){ .md-button }
[Prima configurazione](setup.md){ .md-button }


## Video tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-it.mp4"></video>

Narrato in italiano, con sottotitoli. Anche in inglese, spagnolo, portoghese, francese e giapponese.

Le novità e un breve video per funzione: [Video](videos.md).

## Cosa ottieni

<div class="grid cards" markdown>

-   :material-access-point-network: **Tutte le reti Homebrew**

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX e XLX, con la porta, la
    password e le opzioni giuste per ciascuna, e un master di riserva.

-   :material-radio-handheld: **DMR, YSF, D-Star, P25 e NXDN**

    Un modo voce alla volta, da cambiare con la manopola, la pagina web o la console senza riavvio:
    reflector YSF, D-Star (DCS, XLX, XRF), P25 e NXDN accanto al DMR (richiesto dagli utenti).

-   :material-broadcast: **BM LIVE e gestione BrandMeister**

    I talkgroup attivi in questo momento su BrandMeister, premi per collegarti. Talkgroup statici su
    BrandMeister e TGIF dall'hotspot, con la tua chiave API (richiesto dagli utenti).

-   :material-swap-horizontal: **Talkgroup senza il ricetrasmettitore**

    Collega e scollega i talkgroup dall'hotspot: preferiti e l'elenco completo di BrandMeister sullo
    schermo, scrivere un talkgroup con la manopola, la modalità chiamata privata, l'elenco per paese
    nella pagina web, e "un talkgroup alla volta".

-   :material-waveform: **Audio di rete pulito**

    I frame voce arrivano al ricetrasmettitore al ritmo del modem stesso, e un solo flusso di rete alla volta:
    niente più voce a scatti e robotica.

-   :material-stethoscope: **Diagnostica**

    Tempo di ping verso il master, il motivo di ogni login rifiutato, underrun audio, qualità del Wi-Fi,
    memoria: sulla console seriale con `diag` e `stats`.
    Test del jitter di rete con un verdetto chiaro, e un file di supporto senza alcuna password
    (richiesto dagli utenti).

-   :material-console: **Console seriale**

    Configura Wi-Fi, nominativo, frequenze e rete via USB, senza l'interfaccia web.

-   :material-battery-charging: **Risparmio batteria**

    La CPU rallenta e il Wi-Fi va in sleep quando non succede nulla.

-   :material-knob: **Tutto dalla manopola**

    Talkgroup, collegare la stazione che ascolti, reti Wi-Fi, Oggi, Impostazione radio, codice QR del pannello, luminosità e altro.

-   :material-image-edit: **La tua schermata di avvio**

    Il tuo nominativo o un'immagine all'accensione dell'hotspot, dalla pagina web (richiesto dagli utenti).

-   :material-folder-account: **Profili**

    Fino a 5 profili con le impostazioni di rete e radio di ogni luogo, caricati dalla manopola senza
    riavvio (richiesto dagli utenti).

-   :material-tune-vertical: **Calibrazione e comandi remoti**

    Regola il modem in base al BER della tua radio con la manopola, e comanda l'hotspot con chiamate
    private dalla tua radio (richiesto dagli utenti).

-   :material-account-voice: **Chiamata in diretta e APRS-IS**

    Una pagina a schermo intero con chi sta parlando, per un tablet o un telefono, e la tua posizione
    sulla mappa APRS via internet (richiesto dagli utenti).

-   :material-cloud-download: **Aggiornamento online**

    L'hotspot installa da solo l'ultima versione, dalla manopola o dal web, e mantiene le impostazioni.

-   :material-translate: **Sei lingue**

    Interfaccia web e documentazione in inglese, spagnolo, portoghese, italiano, francese e giapponese.

</div>

## Hardware supportato

| Scheda | Display | Build |
|---|---|---|
| Hotspot tascabile commerciale (**T-Display-S3** di LilyGO all'interno, MMDVM_HS_Hat, batteria) | TFT ST7789 da 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 da 0,96" | `eth-elite` |

## Licenza

Libero per i radioamatori con licenza, per uso non commerciale. **Nessun uso commerciale** (vendita di dispositivi
con questo firmware, installazione o assistenza a pagamento) senza il consenso scritto di PD2EMC
e PD8JO. Vedi [Crediti e licenza](credits.md).
