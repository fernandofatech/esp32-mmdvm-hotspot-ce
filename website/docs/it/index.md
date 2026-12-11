---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Firmware della comunità per hotspot radioamatoriali</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">Un hotspot DMR, YSF, D-Star, P25 e NXDN su un ESP32-S3 con un piccolo schermo e una manopola. Funziona con tutte le reti DMR Homebrew e si installa dal browser.</p>

[:material-usb-flash-drive: Installa dal browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Primi passi](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Altri modi: [Installa](install.md) · [Prima configurazione](setup.md) · [Registro delle modifiche](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="Lo schermo dell'hotspot durante una chiamata DMR: nominativo, nome, città, talkgroup e una mappa" width="320" height="170"></div>
</div>

</div>

Un hotspot DMR, YSF, D-Star, P25 e NXDN che sta in tasca: un ESP32 con un hat MMDVM_HS (ADF7021), Wi-Fi, una batteria e uno
schermo da 1,9". Questa **community edition** si basa sull'
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) di **PD2EMC & PD8JO** e aggiunge
il supporto a tutte le reti DMR Homebrew, il controllo dei talkgroup dall'hotspot stesso, un audio di rete migliore e una
diagnostica molto più approfondita.

## Cosa ottieni

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Tutte le reti DMR Homebrew**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX e XLX, con la porta, la password e le opzioni giuste per ciascuna, e un master di riserva.

    [:octicons-arrow-right-24: Reti](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF e FCS, D-Star, M17, P25, NXDN**

    ---

    Un modo voce alla volta accanto al DMR, cambiato dalla manopola, dalla pagina web o dalla console senza riavviare: reflector YSF e stanze FCS, D-Star (DCS, XLX, XRF), M17, P25 e NXDN.

    [:octicons-arrow-right-24: Modi voce](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **Radio C4FM sui talkgroup DMR**

    ---

    Modo incrociato C4FM > DMR, come YSF2DMR su un Pi-Star: una radio Yaesu in DN parla su un talkgroup DMR attraverso il login DMR dell'hotspot. I bit della voce vengono spostati, non decodificati.

    [:octicons-arrow-right-24: Modo incrociato](crossmode.md)

-   :material-knob:{ .lg .middle } **Menu sullo schermo, con la manopola**

    ---

    Talkgroup, collegare la stazione che ascolti, reti Wi-Fi, Oggi, Impostazione radio, codice QR della pagina web, luminosità e altro.

    [:octicons-arrow-right-24: Schermate](screens.md)

-   :material-cloud-download:{ .lg .middle } **Aggiornamento online, stabile o beta**

    ---

    L'hotspot installa da solo l'ultima versione, dalla manopola o dalla pagina web, e mantiene le impostazioni. Scegli il canale stabile o quello beta, oppure torna a una versione precedente.

    [:octicons-arrow-right-24: Aggiornare](update.md)

-   :material-translate:{ .lg .middle } **Pagina web in sette lingue**

    ---

    Interfaccia web e documentazione in inglese, spagnolo, portoghese, italiano, francese, giapponese e olandese.

    [:octicons-arrow-right-24: Interfaccia web](screens.md)

-   :material-console:{ .lg .middle } **Console seriale**

    ---

    Configura Wi-Fi, nominativo, frequenze e rete via USB, senza l'interfaccia web. `diag` e `stats` mostrano cosa succede.

    [:octicons-arrow-right-24: Console](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, hardware aperto**

    ---

    Una scheda hotspot aperta fatta da questa comunità: ESP32-S3, modem MMDVM_HS, schermo da 1,9", manopola, batteria e USB-C su una sola scheda di 84 x 40 mm. Ancora un prototipo.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "Novità della v2026.12.08.1, su richiesta degli utenti"
    Stanze FCS, reflector XLX in DMR e una radio C4FM sui talkgroup DMR (C4FM > DMR). Nuove guide: [Primi passi](quickstart.md) da zero alla prima chiamata, e [Modi voce](voice-modes.md) con la programmazione della radio per DMR, C4FM, D-Star, P25 e NXDN. Vedi il [Registro delle modifiche](changelog.md).


## Già in onda

Non è un progetto sulla carta. L'hotspot tascabile già pronto è esaurito su AliExpress, ma molti radioamatori che lo hanno comprato usano questo firmware ogni giorno, in Brasile, in Europa, negli Stati Uniti, in India e altrove, e altri costruiscono il proprio con i componenti o con le schede aperte di questo progetto.

| | |
|---|---|
| ![Un hotspot tascabile con la Community Edition su BrandMeister](assets/uso/uso-mao.jpg) | ![Lo stesso hotspot sul suo supporto stampato, mentre trasmette una chiamata](assets/uso/uso-mesa.jpg) |
| Un hotspot tascabile con la Community Edition su BrandMeister | Lo stesso hotspot sul suo supporto stampato, mentre trasmette una chiamata (i dati di chi chiama sono sfocati) |

Bahia K9 (PY6MCD) usa l'hotspot tascabile con questo firmware ogni giorno. I suoi video:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">In moto, su strada</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">A casa, chiamate da tutto il mondo</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="../assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="../assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menu e test eco con la radio</figcaption></figure></div>

<small>Video di Bahia K9. Altro sul suo Instagram: [in moto, su strada](https://www.instagram.com/reel/DgvMBGiK17c/), [a casa, chiamate da tutto il mondo](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu e test eco con la radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## Come funziona

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Installa dal browser**

Collega l'hotspot a un computer con un cavo USB, apri l'[installer online](web-installer.md) in Chrome o Edge e premi Installa. Ci vuole circa un minuto.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Collegalo al tuo Wi-Fi**

L'installer chiede il tuo Wi-Fi. Oppure collegati con il telefono alla rete `MMDVM-Setup` e aggiungi lì la tua rete.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Nominativo, ID e rete**

Nella pagina web dell'hotspot inserisci nominativo, ID DMR e frequenza, poi scegli una rete. Porta e password sono già compilate.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Programma la radio e parla**

Un canale sulla frequenza dell'hotspot, color code 1, time slot 2. Chiama il Parrot (9990) per ascoltarti.

</div>

</div>

## Video tutorial

<video controls preload="none" poster="../assets/video/tutorial-poster-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../assets/video/tutorial-it.mp4"></video>

Narrato in italiano, con sottotitoli. Anche in inglese, spagnolo, portoghese, francese e giapponese.

Le novità e un breve video per funzione: [Video](videos.md).

## E inoltre

<div class="grid cards" markdown>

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

-   :material-battery-charging: **Risparmio batteria**

    La CPU rallenta e il Wi-Fi va in sleep quando non succede nulla.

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

</div>

## Hardware supportato

| Scheda | Display | Build |
|---|---|---|
| Hotspot tascabile commerciale (**T-Display-S3** di LilyGO all'interno, MMDVM_HS_Hat, batteria) | TFT ST7789 da 1,9" 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | OLED SSD1306 da 0,96" | `eth-elite` |

!!! note "In memoria di PU4BLA"
    Questa edizione è dedicata a Gustavo, PU4BLA (Silent Key, 2024), i cui video hanno insegnato a una generazione di radioamatori brasiliani a costruire hotspot MMDVM e a usare il DMR. [Leggi l'omaggio](in-memory.md).

!!! info "Non è la versione ufficiale"
    Questa edizione è mantenuta dalla comunità (contributore principale: PU2TQF). Tutto il merito del
    software originale va a PD2EMC & PD8JO. Segnala i problemi di questa edizione nelle
    [nostre issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), non agli autori originali.

<div class="ce-community" markdown>

<div class="ce-community__text" markdown>
<p class="ce-community__title">Fatto con la comunità</p>

Segnalazioni di problemi, prove su altre reti, traduzioni e foto di altre schede aiutano tutte. La maggior parte delle novità è nata da richieste degli utenti.

</div>

<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Segnala un problema](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull request](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: Come contribuire](contributing.md){ .md-button }
[:material-map-marker-radius: Mappa della comunità](map.md){ .md-button }

</div>

</div>

## Licenza

Libero per i radioamatori con licenza, per uso non commerciale. **Nessun uso commerciale** (vendita di dispositivi
con questo firmware, installazione o assistenza a pagamento) senza il consenso scritto di PD2EMC
e PD8JO. Vedi [Crediti e licenza](credits.md).
