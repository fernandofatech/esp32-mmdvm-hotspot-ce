# Registro delle modifiche

I numeri di versione seguono la data del firmware originale (`YYYYMMDD`); le release di questa edizione sono
taggate `vYYYY.MM.DD` su GitHub.

## Community Edition, v2026.12.29.1 (dicembre 2026): cinese nitido, coda del pager più equa, più memoria libera

- **Nuovo:** il cinese semplificato sullo schermo usa un font 12×12, molto più leggibile (richiesto in [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). Altri testi rivisti da [@snjesus](https://github.com/snjesus).
- **Nuovo:** i messaggi pager che invii tu passano prima di quelli di DAPNET, e un'ora più recente di DAPNET sostituisce quella vecchia ancora in attesa. Dal firmware originale, di PD2EMC.
- **Migliorato:** orologio, LED, DAPNET, Telegram e ricerca del mesh usano la memoria extra (PSRAM), lasciando più memoria interna al Wi-Fi e alle pagine web. L'attività del LED era quasi senza memoria. Di PD2EMC.
- **Migliorato:** con due coordinatori mesh vicini l'hotspot ne tiene uno solo e cambia solo quando questo tace. Di PD2EMC.
- **Modificato:** DMR > C4FM compila i campi radio che uno Yaesu si aspetta, come fa YSF2DMR. Mira al nominativo sul display della radio ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)); non ancora confermato su uno Yaesu.

## Community Edition, v2026.12.28.3 (dicembre 2026): la manopola gira con qualsiasi preset

- **Corretto:** sull'hotspot tascabile T-Display-S3, scegliere *LilyGO T-Display-S3 + JumboSPOT* nella configurazione disattivava la manopola: si premeva ma non girava, e la pagina *Hardware* indicava *Rotary encoder: none*. Dopo l'aggiornamento funziona di nuovo, senza configurare nulla. Segnalato da llbxl.

## Community Edition, v2026.12.28.2 (dicembre 2026): tutto in cinese

- **Nuovo:** lo schermo parla cinese semplificato (menu, **Lingua**, o `set lang zh` nella console). Le pagine web lo hanno già dalla versione precedente.
- **Nuovo:** questo sito e tutto il manuale in cinese semplificato. Alla prima visita la pagina iniziale si apre nella lingua del browser; in inglese se la tua non c'è.

## Community Edition, v2026.12.28.1 (dicembre 2026): niente più riavvii a catena, pagine in cinese

- **Novità:** pagine web in cinese semplificato: scegli **ZH** nel menu della lingua. Traduzione di BD4TWO.
- **Corretto:** l'hotspot poteva riavviarsi, a volte a ogni avvio, quando la rete saliva o cambiava durante la ricerca di un nome. Segnalato da M7GLB.
- **Corretto:** dopo lo spegnimento per batteria scarica, un hotspot con schermo poteva risvegliarsi al buio e senza modem finché non si toglieva l'alimentazione. Di PD2EMC.
- **Corretto:** negli elenchi con più di 200 voci la manopola saltava dieci righe a scatto. Uno scatto torna a essere una riga; girala veloce per saltarne dieci. Di PD2EMC.
- **Corretto:** Manitoba, Alberta e Columbia Britannica non cambiano più l'ora. **Se vivi lì, scegli di nuovo il fuso orario nella pagina Network.** Di PD2EMC.

## Community Edition, v2026.12.27.2 (dicembre 2026): correzioni al cercapersone, la pagina web non si blocca più con la USB

- **Corretto:** la pagina web poteva bloccarsi inviando un messaggio al cercapersone (POCSAG) con l'hotspot collegato alla USB di un computer e nessun programma in lettura sulla porta.
- **Corretto:** i messaggi lunghi arrivavano tagliati. Ora usano tutti i blocchi necessari, fino a 80 caratteri; prima, con alcuni numeri ce ne stavano solo 2.
- **Corretto:** i messaggi numerici potevano mostrare zeri in più alla fine. Ora si possono inviare anche `U`, `*`, `(` e `)`.
- **Corretto:** il numero del cercapersone (RIC) va da 1 a 2097151, e la pagina ora lo indica. Suggeriva il DMR ID a 7 cifre, un numero che nessun cercapersone può avere. **Se usavi il tuo DMR ID, inserisci il numero impostato nel cercapersone.**
- **Corretto:** dopo un messaggio, la modalità attiva riprende i propri livelli e il tempo di attesa. Restavano ai valori predefiniti fino al cambio di modalità successivo.
- **Corretto:** il messaggio aspetta la fine della chiamata in ogni modalità: 3 s dopo una chiamata dalla rete, 10 s dopo la tua radio. Su un talkgroup che non si ferma mai, parte alla prima pausa breve dopo 60 s. Idea di PD2EMC.
- **Corretto:** DAPNET si accorge di una connessione caduta in silenzio e si ricollega, e un a capo in un messaggio non rovina più l'elenco.
- **Corretto:** con la rete di configurazione accesa, un indirizzo inesistente aperto dalla rete di casa veniva mandato a 192.168.4.1.
- **Modificato:** UniversalMesh aggiornato alla versione del firmware originale. Funziona con gli hotspot sulla versione precedente.

## Community Edition, v2026.12.27.1 (dicembre 2026): modem all'accensione, talkgroup statici in simplex

- **Corretto:** sulla scheda commerciale con TFT da 1,9" lo schermo poteva mostrare NO MODEM all'accensione. Il GPIO 15 serve sia a svegliare il modem sia ad alimentare lo schermo, e restava flottante durante il reset del modem. Ora le linee partono prima del reset, la configurazione viene inviata solo quando il modem risponde (12 s al massimo) e un modem ancora muto dopo 4 s riceve un secondo reset. Nel frattempo lo schermo mostra AVVIO. Trovato e corretto da PD2EMC.
- **Corretto:** talkgroup statici su un hotspot simplex in BrandMeister. Portano traffico solo sullo slot 0, quindi la pagina DMR propone prima **TS0** e segna uno statico su TS1/TS2 come non usato, e il menu della manopola usa TS0. Se il tuo è su TS2, rimuovilo e aggiungilo su TS0. Trovato da PD2EMC.
- **Corretto:** le liste (riflettori, talkgroup, server) potevano essere scaricate durante una chiamata, invece di aspettare che la radio fosse libera, per un errore di temporizzazione.
- **Corretto:** il task di UniversalMesh ha il doppio della memoria (8 KB), dopo un blocco visto nel firmware originale, e aspetta il Wi-Fi fino a 20 s. Di PD2EMC.

## Community Edition, v2026.12.22.2 (dicembre 2026): modem rilevato all'avvio a batteria

- **Corretto:** con l'hotspot a batteria a volte il modem non veniva riconosciuto all'avvio (versione "Unknown"), soprattutto quando il Wi-Fi si collegava subito. Le cinque richieste di versione al modem non partivano mai per una condizione sbagliata e il rilevamento dipendeva da un solo tentativo. Ora partono, il Wi-Fi si avvia dopo che il modem ha finito di inizializzarsi (circa 4 s, al massimo 10 s) e un modem che risponde senza dare la versione viene inizializzato di nuovo alcune volte. Su richiesta degli utenti (#63).

## Community Edition, v2026.12.22.1 (dicembre 2026): cercapersone cinesi in POCSAG

- **Novità:** opzione **Codifica per cercapersone cinesi (YD/T 1053)** nella scheda di configurazione POCSAG, disattivata per impostazione predefinita. Se attiva, ogni pagina alfanumerica trasmessa dall'hotspot (DAPNET, messaggio di prova, `/api/send-pocsag`) segue lo standard cinese: i tratti ASCII hanno SI (0x0F) davanti, i tratti in cinese SO (0x0E) e GB2312 senza il bit alto, e `?` sostituisce ciò che GB2312 non ha. I messaggi già codificati (che iniziano con 0x0E o 0x0F) partono invariati. Richiesto e verificato su un cercapersone reale da BD4TWO (#60).

## Community Edition, v2026.12.20.1 (dicembre 2026): suono nel player, ascolto in VLC, il setup sceglie la modalità

- **Nuovo:** il player web ha il menu **Suono**: *Piatto*, *Voce radio* (da 300 a 3000 Hz, meno ronzio e fruscio), *Chiara* (un po' più di presenza, buona con gli auricolari) e *Personalizzato*, quattro cursori da ±12 dB (Bassi, Medi, Presenza, Alti) salvati nel browser. Sotto chi parla, una **cascata** da 0 a 4 kHz mostra quello che senti; un clic passa a barre o spento. Chi parla appare come "in riproduzione" nella schermata di blocco, nelle notifiche e sul display dell'auto o delle cuffie. Di PD2EMC, portato dal firmware originale.
- **Nuovo:** **ascolto in VLC** con `tools/hotspot-listen` (Node.js 18 o più recente, niente da installare): riproduce l'hotspot come stream WAV su `http://localhost:8000/`, con chi parla nel titolo. In questa edizione accede con il login web e il browser resta collegato. Di PD2EMC.
- **Nuovo:** il setup chiede **la tua radio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) e **dove vuoi parlare** (talkgroup DMR o un reflector) e la rende la modalità attiva, modalità incrociate incluse; le coppie che richiedono un vocoder sono in grigio. Prima il setup lasciava sempre DMR su BrandMeister. La BrandMeister Edition resta solo DMR. Di PD2EMC.
- **Migliorato:** la scheda **Modalità** della pagina iniziale mostra in alto la modalità attiva con il suo stato e le altre come pulsanti raggruppati per radio; l'elenco Modalità attiva è raggruppato allo stesso modo. Di PD2EMC.
- **Migliorato:** un pacchetto DMR perso in rete è una breve pausa nel player web, come alla radio, invece di un salto. Di PD2EMC.
- **Cambiato:** UniversalMesh di PD8JO ora è la **v2.0.0-beta.5**, scaricata in compilazione al posto della vecchia copia v1. La mesh usa la PSRAM e l'hotspot si registra con il suo nominativo. v1 e v2 non condividono la stessa mesh: aggiorna tutti gli hotspot e i ricevitori di un relay. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (dicembre 2026): altri tre modi incrociati, parlare dal player

- **Nuovo:** parlare dal player web in **M17**. Collegato a un reflector, il player mostra *Tieni premuto per parlare*: il browser registra il microfono, codifica in Codec 2 e l'hotspot lo invia al reflector come chiamata del tuo nominativo, solo in rete (niente in RF). Tieni premuto il pulsante, tocca per iniziare e smettere, la barra spaziatrice o il tasto play/pausa delle cuffie. I browser aprono il microfono solo su pagine sicure: usa HTTPS (un reverse proxy) o consenti l'indirizzo in Chrome. L'hotspot non può abbinare cuffie Bluetooth (l'ESP32-S3 non ha il Bluetooth classico); abbinale al telefono. Il DMR aspetta il permesso dell'encoder. Vedi [Modi voce](voice-modes.md#talk).
- **Corretto:** sulle schede senza OLED (T-Display-S3 e le altre TFT) il riavvio dopo un aggiornamento del firmware dalla pagina web andava prima in crash (motivo panic, core dump). Il nuovo firmware era già installato; ora il riavvio è pulito. Inviato anche al firmware originale.
- **Novità:** tre modi incrociati di PD2EMC, portati dal firmware originale: **DMR verso YSF** (una radio DMR su un riflettore YSF), **NXDN verso DMR** (una radio NXDN su un talkgroup DMR) e **DMR verso NXDN** (una radio DMR su un riflettore NXDN). Come C4FM verso DMR spostano i bit della voce AMBE+2 senza vocoder. La loro memoria viene dalla PSRAM quando il modo parte la prima volta. Non sono nella BrandMeister Edition; in questa edizione non ancora provati in aria. Vedi [Modo incrociato](crossmode.md).
- **Novità:** il menu web ha il sottomenu **Modi incrociati** con i quattro modi incrociati (C4FM verso DMR si è spostato lì da *Modi*). La dashboard, lo schermo e la console conoscono i nuovi modi; l'elenco dei modi sullo schermo scorre quando è più lungo dello schermo. Port dall'upstream (PD2EMC).
- **Migliorato:** la pagina C4FM verso DMR mostra *Standby* a modo spento, cosa succede adesso e l'intero elenco dei talkgroup BrandMeister con un pulsante *Usa*. Anche i suoi buffer ora stanno in PSRAM, e il player web sente entrambi i sensi. Port dall'upstream (PD2EMC).
- **Migliorato:** su una frequenza trafficata gli elenchi dei riflettori potevano restare su "Caricamento..." per minuti, perché il download aspettava 5 s di radio in silenzio. Sulle schede con PSRAM un download che ha aspettato 60 s ora parte durante la chiamata (la memoria viene comunque controllata). Idea dall'upstream (PD2EMC).
- **Migliorato:** le route del server web stanno in PSRAM, così resta più memoria interna per il Wi-Fi e l'audio di rete. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (dicembre 2026): DMR, YSF DN e NXDN nel lettore del browser

- **Nuovo:** il lettore nel browser ora riproduce anche **DMR**, **YSF in modo normale (DN)** e **NXDN**: tutti e sette i modi voce dell'hotspot si ascoltano nel browser. Il DMR funziona dalla tua radio e dalla rete; le chiamate cifrate sono escluse. La voce YSF DN e NXDN viene riconfezionata come trame DMR sull'hotspot (con il codice C4FM verso DMR e NXDN di questa edizione), così un solo decoder riproduce tutti e tre. Di PD2EMC, portato dal firmware originale.
- **Nuovo:** il decoder AMBE+2 è **dmr-vocoder** di Junqiang Shi VA3BPF (OpenDMR), usato con il suo permesso scritto per il radiantismo, che copre anche questa Community Edition. L'uso commerciale di questa parte, anche hardware venduto con questo firmware, richiede un suo permesso separato; nessun diritto di brevetto è concesso (AMBE+2 è tecnologia DVSI). Grazie, Junqiang! Dettagli nella pagina Licenza e in THIRD_PARTY_NOTICES.md.
- **Migliorato:** un browser o un hotspot che ha ancora un decoder vecchio (la cache di GitHub può servire il file vecchio per ore dopo una versione) lo salta e sostituisce la copia dell'hotspot con quella completa. Il decoder ora pesa circa 200 KB. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (dicembre 2026): lettore nel browser, chiamate P25/NXDN intere, link a Hoseline

- **Nuovo:** lettore nel browser. Il pulsante 🔊 nella barra in alto apre una finestrella che riproduce la chiamata che passa dall'hotspot, direttamente nel browser: **M17**, **P25**, **D-Star** e **YSF in modalità larga (VW)**. L'hotspot consegna solo la voce codificata; la decodifica il browser (WebAssembly), con circa mezzo secondo di ritardo. Il volume automatico pareggia stazioni deboli e forti. Il decodificatore (circa 170 KB) resta sull'hotspot dopo il primo uso; fino ad allora arriva da GitHub. DMR e YSF DN (AMBE+2) non hanno ancora audio. Opera di PD2EMC, portata dal firmware originale.
- **Corretto:** le chiamate P25 e NXDN da un riflettore arrivavano a pezzi. Il controllo di rete confrontava un orario più vecchio con quello del pacchetto appena letto, il conto ripartiva da capo e la chiamata "scadeva" quasi a ogni pacchetto. Lo stesso schema c'era in C4FM verso DMR, corretto anche lì. Anche le chiamate radio, in tutti i modi, non scadono più per errore. Trovato e corretto da PD2EMC.
- **Corretto:** scegliere una rete salvata sullo schermo con l'hotspot in modalità configurazione poteva riavviarlo (la ricerca reti e la connessione usavano il Wi-Fi insieme). Port dall'upstream (PD2EMC).
- **Nuovo:** la pagina Live mostra **Ascolta su Hoseline** durante una chiamata di gruppo su BrandMeister (TG 91 in su): apre Hoseline di BrandMeister su quel talkgroup. Idea di PD2EMC.
- **Migliorato:** la pagina iniziale e la scheda del browser mostrano quale hotspot è: nominativo, ESSID e posizione (per esempio `PU2TQF (02) - Shack`) invece del nome di rete, uguale su tutti. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (dicembre 2026): nomi dei talkgroup, formattazione della SD, niente riavvio alla riconnessione

- **Corretto:** l'hotspot poteva riavviarsi (motivo "panic") mentre si riconnetteva alla rete DMR, se la sincronizzazione dell'orologio cercava il suo server nello stesso momento. La risoluzione dei nomi di Arduino svuotava la cache DNS dal task DMR senza il blocco dello stack di rete; ora il firmware risolve i nomi in modo sicuro da qualsiasi task. Trovato in un core dump dell'hotspot CE.
- **Corretto:** la fine di una chiamata dalla rete poteva essere tagliata: il TX STOP arrivava al modem con voce ancora in coda. Ora aspetta che il modem abbia riprodotto tutta la coda (al massimo 5 s). Il reset del modem bloccato funziona anche quando il modem non accetta nulla fin dall'inizio della chiamata. Port dall'upstream (PD2EMC).
- **Nuovo:** l'elenco delle chiamate nella pagina iniziale mostra il nome BrandMeister del talkgroup accanto al numero (nome completo al passaggio del mouse). Port dall'upstream (PD2EMC).
- **Nuovo:** il nominativo nel riquadro ON AIR e nell'elenco delle chiamate apre la sua pagina su QRZ.com. Port dall'upstream (PD2EMC).
- **Nuovo:** System > SD Card formatta la scheda in FAT32, anche una scheda che l'hotspot non riesce a leggere (scheda di Raspberry Pi o exFAT). Bisogna scrivere FORMAT per confermare; tutto il contenuto della scheda viene cancellato. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (dicembre 2026): stabile per ore sui talkgroup affollati

- **Corretto:** dopo molto traffico di seguito il modem poteva continuare a "trasmettere" senza audio e senza nome fino a un cambio di modo. Ora, come in MMDVMHost, il modem torna a riposo tra le chiamate (3 s dopo una chiamata dalla rete, 10 s dopo una dalla tua radio), così il chip radio viene configurato di nuovo a ogni chiamata. Se smette comunque di accettare audio, l'hotspot se ne accorge in 3 s e reimposta il modem da solo (`[MODEM] TX stalled` nel log). Segnalato da PD2EMC.
- **Migliorato:** 2000 chiamanti ricordati (erano 100), in PSRAM invece della memoria interna che serve al Wi-Fi. Su un talkgroup affollato chi parla spesso viene cercato una volta sola, non di nuovo durante la chiamata. Port dall'upstream (PD2EMC).
- **Migliorato:** i download degli elenchi dei server aspettano che la radio sia in silenzio da 5 s e che ci sia memoria libera, così non tolgono mai memoria all'audio di rete. Port dall'upstream (PD2EMC).
- **Corretto:** il ping anonimo non partiva mai sulla T-Display-S3: aspettava 24 KB di memoria interna libera, più di quanta la scheda ne abbia nell'uso normale. Ora segue la stessa regola dei download.
- **Nuovo:** quando la rete DMR smette di rispondere mentre il Wi-Fi risulta ancora connesso, l'hotspot fa un ping al router. Nessuna risposta: il Wi-Fi si riconnette e dopo due tentativi senza esito l'hotspot si riavvia (mai nei primi 10 minuti, e solo se la rete ha funzionato dall'accensione, così un guasto di internet non provoca riavvii). Port dall'upstream (PD2EMC).
- **Corretto (CE Lite, CE Max):** ogni caricamento via USB cancellava parte delle impostazioni salvate, perché il selettore di avvio veniva scritto sopra. `tools/slot.py` ora legge dal dispositivo dove va. Segnalato da PD2EMC.
- **Corretto:** il contatore degli svuotamenti della coda del modem (`stats`) ne contava uno per chiamata dopo l'ultimo frame; ora conta solo i veri vuoti nell'audio.

## Community Edition, v2026.12.11.16 (dicembre 2026): elenco server DMR sempre aggiornato

- **Nuovo:** l'elenco dei server della pagina DMR ora arriva dal `DMR_Hosts.txt` di pistar.uk, circa 340 server: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ e altri Homebrew, raggruppati per rete. Resta salvato sull'hotspot e si aggiorna ogni 7 giorni, così i nuovi server compaiono senza un nuovo firmware. Senza internet vale l'elenco integrato di 58 server. La configurazione guidata mostra solo BrandMeister e TGIF. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (dicembre 2026): la CE riconoscibile su BrandMeister

- **Nuovo:** nell'elenco dispositivi di BrandMeister la colonna *Hardware* mostra `ESP32_Hotspot_CE (MMDVM)`, così la CE si distingue dal firmware originale.

## Community Edition, v2026.12.11.14 (dicembre 2026): versione reale su BrandMeister

- **Corretto:** l'elenco dispositivi di BrandMeister (colonna *Firmware*) mostrava `20261206_ESP32_BETA` per ogni hotspot CE, una costante ereditata dall'upstream. Ora mostra la versione installata, per esempio `20261211_ESP32_CE_13` (BrandMeister Edition: `_CE_BM_`). La versione deve iniziare con la data, altrimenti BrandMeister rifiuta la configurazione.

## Community Edition, v2026.12.11.13 (dicembre 2026): colonna della perdita di pacchetti

- **Nuovo:** colonna *Perdita* nella lista chiamate per le chiamate dalla rete: quanti pacchetti voce non sono arrivati, come MMDVMHost, anche nel log a fine chiamata. Il BER delle chiamate dalla radio ora si misura sugli errori AMBE di ogni burst, come per la rete. Port dall'upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (dicembre 2026): modem stabile nelle chiamate lunghe, solo il mio ID e BER

- **Corretto:** il modem MMDVM_HS esce dal modo DMR dopo 2 s senza GET_STATUS. La CE lo chiedeva solo durante l'audio dalla rete, quindi le chiamate lunghe dalla radio e i periodi di inattività facevano scattare il watchdog: LED DMR lampeggiante e frame persi a metà chiamata. Ora l'hotspot lo chiede ogni 250 ms, come MMDVMHost. Port dall'upstream (PD2EMC), segnalato da BI7JTA.
- **Corretto:** le versioni v2026.12.11.10 e v2026.12.11.11 non comparivano in *Aggiorna firmware*. La lista prendeva le prime 12 da GitHub, che ordina i tag come testo, e la .9 veniva prima della .10. Ora è ordinata per data di pubblicazione.
- **Nuovo:** *Solo il mio ID DMR (self only)* nella pagina DMR (o `set self 1` nella console), come SelfOnly di MMDVMHost: solo le chiamate del tuo ID passano dalla radio alla rete; le altre radio restano locali e risultano rifiutate. Spento di default. Port dall'upstream (PD2EMC).
- **Nuovo:** il BER della tua voce va alla rete (byte 53 del DMRD, errori di bit AMBE di ogni burst, come MMDVMHost), e anche le chiamate dalla rete mostrano il BER nella lista chiamate e nel log. Port dall'upstream (PD2EMC), che usa il formato AMBE della CE.

## Community Edition, v2026.12.11.11 (dicembre 2026): cambiare rete dalla pagina web vale subito

- **Corretto:** salvare la rete DMR nella pagina web la memorizzava soltanto, e la riconnessione successiva tornava al server vecchio. Chi passava da BrandMeister a TGIF restava su BrandMeister. Ora salvare esce dal server vecchio ed entra nel nuovo subito, senza riavvio. Lo stesso per `reconnect` nella console.
- **Migliorato:** quando la rete rifiuta la password dell'hotspot, lo schermo mostra *PASSWORD ERRATA* in rosso invece di restare su *connessione...*. Il caso più comune è la password di BrandMeister su TGIF: ogni rete ha la sua.

## Community Edition, v2026.12.11.10 (dicembre 2026): audio dalla rete senza interruzioni e Talker Alias

- **Corretto:** nelle chiamate dalla rete l'audio poteva interrompersi e tornare mentre la chiamata restava aperta sulla radio. Il modem spegne il trasmettitore quando la coda si svuota, quindi un pacchetto in ritardo faceva cadere la portante. Ora, come in MMDVMHost, ogni chiamata parte con 360 ms di margine, i pacchetti persi diventano silenzio e una pausa senza pacchetti tiene su il trasmettitore fino a 1,4 s. Port dall'upstream (PD2EMC).
- **Nuovo:** *Invia il nome come Talker Alias* (modo DMR, scheda talkgroup, o `set ta 1` nella console) manda nominativo e nome di chi parla alle radio che mostrano il Talker Alias, come AnyTone. Spento di default, come in MMDVMHost, e si ferma da solo quando chi parla manda il proprio alias. Port dall'upstream (PD2EMC).
- Su BrandMeister l'hotspot appare come *ESP32_Hotspot (MMDVM)* nella colonna Hardware. Port dall'upstream (PD2EMC).
- **Migliorato:** la scheda *Profili* mostra la rete che verrà salvata e spiega che il nome non sceglie la rete. Se il nome cita un'altra rete (per esempio "TGIF" con BrandMeister in uso), chiede prima di salvare. Era il motivo dei profili che "non cambiavano".

## Community Edition, v2026.12.11.9 (dicembre 2026): tornare al firmware completo è più facile

- **Migliorato:** nella BrandMeister Edition, la pagina web (*System → Firmware*) avvisa che è la versione solo DMR su BrandMeister e ha il pulsante *Install the Community Edition (complete)*, che installa in una volta la versione completa più recente, mantenendo le impostazioni. Prima mostrava "Community Edition" nella riga della versione anche nella BrandMeister Edition.
- **Migliorato:** nell'[installer web](web-installer.md), la Community Edition appare come il firmware completo e consigliato, e la BrandMeister Edition come quella ridotta, così nessuno sceglie quella sbagliata per errore.
- Il ping anonimo ora indica l'edizione (completa o BrandMeister), per sapere quanti dispositivi usano ciascuna.

## Community Edition, v2026.12.11.8 (dicembre 2026): spazio per le novità, aggiornamento online più stabile

- **Corretto:** dopo molti cambi di modo o ore di traffico, il controllo degli aggiornamenti poteva fallire con "Release list unavailable (site -1, GitHub -1)" fino al riavvio. Le chiamate ascoltate (nominativo, nome, città, paese) non occupano più piccoli pezzi della memoria interna che serve a HTTPS, e un controllo senza risposta viene ripetuto prima di arrendersi.
- **Migliorato:** il firmware è circa 300 KB più piccolo con le stesse funzioni, così il T-Display-S3 ha spazio per ciò che arriva. Gli hotspot già installati mantengono le partizioni e si aggiornano online come sempre.
- **Nuovo:** il comando console `heap` mostra come è suddivisa la memoria interna, per le segnalazioni di bug.

## Community Edition, v2026.12.11.7 (dicembre 2026): audio dalla rete sulle radio esigenti

- **Corretto:** i burst di voce dalla rete ora arrivano alla radio con il sync di stazione mobile (MS), come in MMDVMHost. Le radio esigenti come la TYT MD380 ignoravano il sync di ripetitore (BS) su un canale simplex e non riproducevano l'audio dalla rete.
- **Corretto:** l'hotspot legge tutti i pacchetti di rete in attesa a ogni passaggio, non uno solo, così la coda UDP non trabocca quando il task rallenta un attimo.
- Correzioni del firmware originale di PD2EMC (Einstein), dalla segnalazione di BI7JTA (issue #22 dell'upstream).

## Community Edition, v2026.12.11.6 (dicembre 2026): SMS e GPS su DMR, limite di tempo di trasmissione

- **Nuovo:** [SMS e GPS da una radio DMR](talkgroups.md#sms-gps) passano dall'hotspot: preamboli dati, intestazioni e blocchi dati vanno in rete e tornano alla radio, come su Pi-Star. Gli SMS di BrandMeister (prova `help` a 262993) e il GPS verso APRS (aprs.fi) ora funzionano attraverso l'hotspot. Lo schermo mostra *SMS / dati*, `stats` e `diag` contano le chiamate dati.
- **Nuovo:** [limite di tempo di trasmissione](talkgroups.md#tot): una trasmissione della radio più lunga di 180 s (modificabile, 0 = spento) smette di andare in rete fino al rilascio del PTT, in tutti i modi. Pagina web *Settings → Modem Settings*, console `set tot`, visibile in `status`.
- Le chiamate dati vanno provate in aria; le segnalazioni sono benvenute in [Aiuto](help.md).

## Community Edition, v2026.12.11.5 (dicembre 2026): M17

- **Nuovo:** [M17](m17.md), il modo voce digitale aperto, attraverso i reflector M17 (mrefd): l'elenco dei reflector da pistar.uk o un host scritto a mano, moduli da A a Z, collegamento e scollegamento dalla destinazione della radio, un test eco e un test pappagallo senza radio, ricollegamento automatico. Sullo schermo, nella pagina web (*Modi → Modo M17*) e dalla console (`m17`). Solo nella Community Edition. Provato con un riflettore e l'andata e ritorno dell'eco; le segnalazioni di chi ha una radio M17 sono benvenute.
- **Corretto:** *C4FM > DMR* non imposta più il bit di abilitazione M17 del modem quando cambia modo.
- **Migliorato:** le icone della web app occupano 18 KB di flash in meno, con lo stesso aspetto.
- **Corretto:** dopo un cambio di modo la schermata principale non mostra più l'ultima chiamata del modo precedente sotto l'intestazione del nuovo modo.
- **Crediti:** la schermata Informazioni cita PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (dicembre 2026): correzione della calibrazione della batteria

- **Corretto:** *Batteria carica (calibra)* restava fermo a 62 s mentre l'hotspot trasmetteva (le letture contano solo a trasmettitore spento). Ora le nuove chiamate dalla rete aspettano quel minuto di letture, e lo schermo dice quando sta aspettando il trasmettitore. La calibrazione automatica dopo una carica non interrompe mai la radio.

## Community Edition, v2026.12.11.3 (dicembre 2026): cambiare edizione dall'hotspot

- **Nuovo:** sull'hotspot tascabile con schermo, *Aggiorna firmware* ha la riga **Edizione** sotto il canale: premila per scegliere la BrandMeister Edition (o, dalla BrandMeister Edition, la Community Edition), scegli una versione e l'hotspot si riavvia con quella. Le impostazioni restano. Anche sulla pagina web (Firmware, *Edizione*) e nella console (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (dicembre 2026): olandese, l'apertura per l'anniversario di BrandMeister

- **Nuovo:** l'olandese (Nederlands) sullo schermo, sulla pagina web e su questo sito: ora le lingue sono sette.
- **Nuovo:** la [BrandMeister Edition](bm-edition.md) si avvia con un'apertura per l'anniversario: 12 anni di BrandMeister, la rete nel mondo e una curiosità su BrandMeister. Omaggio non ufficiale della comunità.
- **Migliorato:** un testo lungo del menu aspetta 2 s prima di scorrere, scorre un po' più piano e ricomincia dall'inizio quando ci torni.
- **Corretto:** la BrandMeister Edition non mostra più l'etichetta YSF nella schermata di stato.

## Community Edition, v2026.12.11.1 (dicembre 2026): lettere più grandi nel menu, BrandMeister Edition

- **Migliorato:** il menu, le pagine Wi-Fi e la pagina di aggiornamento usano il carattere grande, leggibile al sole e senza occhiali. Quattro righe per pagina; un testo lungo è tagliato con ".." e scorre piano quando lo selezioni, così non si perde nulla.
- **Nuovo:** [BrandMeister Edition](bm-edition.md), la versione più semplice e leggera: solo DMR su BrandMeister, con Wi-Fi, pagina web, aggiornamento online e tutti i servizi. Si sceglie nell'[installer online](web-installer.md) (hotspot tascabile con TFT).
- **Migliorato:** prima del sonno a batteria scarica i pin dei pulsanti ricevono il pull-up, così una scheda con un pulsante non collegato non si risveglia subito.

## Community Edition, v2026.12.11 (dicembre 2026): spegnimento a batteria scarica, USB dalla porta, motivo del riavvio

- **Nuovo:** con la cella scarica (3,30 V per 20 s a batteria) l'hotspot si spegne in modo pulito in deep sleep, con il modem tenuto in reset, invece di entrare in una serie di riavvii. Un tasto lo risveglia.
- **Migliorato:** su un computer l'USB viene rilevato dalla porta stessa, quindi una cella carica sulla porta di un computer non viene mai scambiata per batteria. Una scheda senza cella mostra USB e non dà avvisi di batteria.
- **Nuovo:** il log dice perché l'hotspot si è riavviato l'ultima volta ("brownout", "task watchdog"...), anche in `status` come `reset`, e registra la memoria libera ogni 30 minuti.
- Idee dal codice di alimentazione di Meshtastic.

## Community Edition, v2026.12.10.2 (dicembre 2026): batteria ferma durante ogni trasmissione

- **Migliorato:** la lettura della batteria ora resta ferma mentre il modem trasmette in qualsiasi modo, comprese le pagine POCSAG e il CW ID, e per 3 s dopo. Prima venivano escluse solo le chiamate vocali dalla rete. La calibrazione prende 30 letture fuori dalle trasmissioni. Stessa regola del firmware originale, così entrambi leggono la batteria allo stesso modo.

## Community Edition, v2026.12.10.1 (dicembre 2026): una sola calibrazione della batteria, insieme al firmware originale

- **Migliorato:** la calibrazione della batteria usa ora lo stesso modello e la stessa memoria del firmware originale (un fattore di correzione in NVS `hwcal`), così un apparecchio la conserva passando dall'uno all'altro. Tre modi per ottenerla: da sola dopo una carica lunga, **Batteria carica** (menu della manopola, pagina *System* del web, `set batcal full`) o la lettura di un multimetro (`set batcal 4.07`), che quella automatica non sostituisce mai. Web, console e `status` mostrano l'origine.
- **Migliorato:** le letture fatte durante la trasmissione vengono escluse, così la carica non cala più di qualche % a ogni chiamata.
- `/api/battery-cal` funziona come nel firmware originale, più `action=measured&volts=`. Dettagli in [Energia e batteria](power.md).

## Community Edition, v2026.12.10 (dicembre 2026): calibrazione della batteria

- **Corretto:** un hotspot carico poteva mostrare *86 %*. Ora ogni apparecchio impara il proprio 100 % dopo una carica lunga (3 h o più su USB, misurato 2 minuti dopo aver scollegato), e `set batcal <volt>` nella console corregge l'ADC con la lettura di un multimetro. Dettagli in [Energia e batteria](power.md).

## Community Edition, v2026.12.09.7 (dicembre 2026): mappa per città, installazioni e aggiornamenti

- **Migliorato:** sulla [mappa della comunità](map.md) un hotspot anonimo compare al centro della città della sua connessione internet, e le liste mostrano le città e i provider più usati. L'indirizzo IP continua a non essere conservato. Chi attiva *Mostra sulla mappa* compare ancora con il nominativo a circa 10 km.
- **Nuovo:** la mappa mostra quante **installazioni** e quanti **aggiornamenti** ha avuto il firmware, per versione, per paese e per giorno. Sono solo contatori e non dicono di chi.
- **Corretto:** il rapporto anonimo poteva non partire mai su un hotspot acceso da ore, perché aspettava 60 KB di memoria interna libera senza dirlo. Ora parte circa un minuto dopo l'avvio, quando la memoria è ancora libera, e il comando `telemetry` mostra quando sta aspettando memoria.
- La telemetria resta **attiva di fabbrica**, come concordato con la comunità. Dettagli in [Telemetria e privacy](privacy.md).

## Community Edition, v2026.12.09.6 (dicembre 2026): CE Max, schermo touch da 4"

- **Novità:** [CE Max](ce-max.md), un hotspot da scrivania senza nessuna scheda da produrre: YD-ESP32-S3 N16R8, uno schermo SPI da 4" (480 x 320, ST7796S) con touch XPT2046 e il modem MMDVM_HS, collegati con cavetti dupont in un case stampato in 3D. L'interfaccia appare ingrandita in alto e sotto c'è una barra touch con `<`, `OK`, `>` e `MENU`. Nell'installer: **CE Max (4" touch)**. È ancora un progetto: nessuno l'ha ancora montata.
- **Novità:** comandi di console `touch`, `set touchcal` e `get touchcal` per calibrare il touch (solo CE Max).
- **Novità:** la [CE Lite](ce-lite.md) ha una pagina tutta sua, un case stampato in 3D che sta in piedi sulla scrivania e un video narrato.
- **Migliorato:** nella pagina *Dal vivo* la mappa è più nitida quando si avvicina a un paese. La mappa dettagliata la scarica il browser di chi guarda, dopo che la mappa integrata è già visibile; senza internet resta quella di sempre. `?lowres` la disattiva.

## Community Edition, v2026.12.09.5 (dicembre 2026): CE Lite, la versione più economica

- **Novità:** la scheda [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite), 98 x 74 mm e solo componenti a foro passante, che ospita tre moduli già pronti: ESP32-S3 DevKit N16R8, modem MMDVM_HS e schermo SPI da 1,9" (lo stesso pannello della T-Display-S3). Circa 24-45 US$ per hotspot. È ancora un progetto: nessuna scheda è stata ancora prodotta.
- **Novità:** firmware `ce-lite` con lo schermo su SPI e partizioni da 6 MB fin dall'inizio. Nell'installer compare come **CE Lite**.

## Community Edition, v2026.12.09.4 (dicembre 2026): confini e paese acceso sullo schermo

- **Nuovo:** la piccola mappa sullo schermo del dispositivo ora mostra i confini dei paesi, in un tono più scuro della terra (niente linea nera, così i paesi piccoli non spariscono).
- **Nuovo:** sullo schermo il paese della stazione in aria si accende: arancione dalla rete, verde dalla radio e più spento a chiamata finita. Con il paese acceso il punto diventa un puntino bianco per non coprirlo. I paesi più piccoli di un pixel dello schermo tengono il solito punto arancione.
- Costo: 1,7 KB in più di firmware e nessun consumo di batteria in più; lo schermo si ridisegna solo quando cambia la chiamata.

## Community Edition, v2026.12.09.3 (dicembre 2026): confini e paese acceso in Dal vivo

- **Migliorato:** lo zoom della chiamata ora mostra il paese intero della stazione in aria (gli Stati Uniti con l'Alaska, tutta la Russia, il Canada fino al nord). I pezzi piccoli e lontani, come le Hawaii, restano fuori perché la mappa non si allontani troppo.
- **Migliorato:** la mappa della pagina *Dal vivo* ora disegna il confine di ogni paese. Prima c'era solo il contorno delle terre, e i paesi vicini (soprattutto in Europa) diventavano una macchia sola. Grazie per il suggerimento, Einstein.
- **Nuovo:** durante la chiamata, il paese della stazione in aria si accende nel colore della chiamata (arancione dalla rete, verde dalla radio).
- **Corretto:** con `?view=card` (la scheda per OBS) la pagina riempiva la console del browser di errori della mappa nascosta.

## Community Edition, v2026.12.09.2 (dicembre 2026): bandiere su Windows, pulsante Dal vivo

- **Corretto:** su Windows le bandiere apparivano come due lettere ("US", "ID"), perché il sistema non ha bandiere a colori. La pagina se ne accorge da sola e disegna le bandiere con il font Twemoji (solo bandiere, 78 KB, scaricato una volta da jsDelivr e tenuto dal browser). Senza internet restano le lettere.
- **Migliorato:** *Dal vivo* ora è un pulsante rosso a destra della barra, vicino alla lingua. Prima stava sotto *Home* e rompeva il menu.

## Community Edition, v2026.12.09.1 (dicembre 2026): pagina In diretta con mappa del mondo

**In diretta**

- **Nuovo:** la pagina [In diretta](screens.md#live) (`/live`) ora ha una mappa del mondo. Una linea animata parte dal paese di chi parla e arriva alla tua stazione lungo il percorso più breve sul globo, e la mappa si avvicina ai due estremi. L'idea viene dal progetto originale (PD2EMC e PD8JO) ed è stata rifatta qui più leggera.
- Punti sulla mappa per le ultime stazioni ascoltate, chiamate e minuti di oggi in alto, distanza approssimativa di ogni chiamata, tempo di trasmissione di ogni stazione nell'elenco, bip opzionale all'inizio della chiamata e *Dal vivo* nel menu.
- Per le dirette: `?view=card` mostra solo la scheda (sorgente browser in OBS), `?bg=clear` rende lo sfondo trasparente, `?view=map` toglie l'elenco e `?hideme` toglie la tua posizione.
- La tua posizione appare solo come quadrato locator (4 caratteri), mai le coordinate delle impostazioni.
- Leggera per l'hotspot: mappa e script restano nella cache del browser (circa 15 KB), il JSON viene costruito al massimo ogni 0,7 s per tutti gli schermi insieme e la pagina smette di interrogare con la scheda nascosta.

## Community Edition, v2026.12.09 (dicembre 2026): memoria

- **Corretto:** la memoria delle impostazioni (NVS) si riempiva e le nuove impostazioni non venivano più salvate. Il driver Wi-Fi teneva una propria copia della rete, e vecchie chiavi non più usate restavano lì. Entrambe vengono pulite all'avvio.
- **Corretto:** con l'hotspot acceso per ore la memoria interna finiva, e la pagina web e il controllo degli aggiornamenti fallivano. Le richieste di memoria sopra i 128 byte ora vanno in PSRAM.
- La correzione è stata inviata anche al progetto originale.

## Community Edition, v2026.12.08.7 (dicembre 2026): nuovo sito, mappa della comunità, statistiche anonime

**Sito**

- **Nuovo, su richiesta degli utenti:** la documentazione è passata a [hotspot.moretes.com](https://hotspot.moretes.com/) con un nuovo layout: schede per argomento, nuova pagina iniziale e una barra con l'ultima versione. L'indirizzo GitHub Pages continua a funzionare.
- **Nuovo:** la [mappa della comunità](map.md): quanti hotspot sono in onda, in quali paesi, con quali versioni, schede, modi e reti.

**Statistiche**

- **Nuovo:** circa ogni 6 ore l'hotspot invia un rapporto anonimo: un ID casuale creato sull'hotspot, versione, scheda, modo voce, nome della rete, segnale Wi-Fi, memoria libera, motivo dell'ultimo riavvio e contatori di errore. Nominativo, ID DMR, nomi Wi-Fi, password e indirizzo IP non vengono conservati.
- Attivo di default, si spegne con un interruttore: menu della manopola *Statistics*, pagina web *System > Network*, scheda *Statistics and map*, o `set telemetry 0` dalla console. Spegnerlo cancella il record sul server. Lo schermo lo segnala una volta, dopo l'aggiornamento.
- **Show on map** (spento di default) aggiunge il tuo nominativo alla mappa, alla posizione delle impostazioni arrotondata a circa 10 km.
- `telemetry` dalla console mostra esattamente cosa viene inviato. Tutto è descritto in [Telemetria e privacy](privacy.md).

## Community Edition, v2026.12.08.6 (dicembre 2026): dimenticare una rete salvata dal knob, hotspot del telefono

**Wi-Fi**

- **Nuovo, su richiesta degli utenti:** dimenticare una rete salvata dall'apparecchio stesso. Nella lista delle reti, premere apre *Collega*, *Dimentica questa rete* e *Indietro*; dimenticare chiede una seconda pressione e cancella nome e password.
- **Corretto:** l'hotspot del telefono, soprattutto iPhone, falliva perché l'apparecchio rinunciava dopo 15 s. Ora aspetta 30 s su una rete nuova e fino a 45 s quando è già collegato e manca solo l'IP.
- Quando non si collega, lo schermo dice perché: password rifiutata, rete non trovata (5 GHz?), nessun IP o nessuna risposta.
- Una rete aperta nella lista chiede due pressioni, così un clic di troppo non porta l'hotspot sulla rete aperta di un altro.

## Community Edition, v2026.12.08.2 (dicembre 2026): canali stabile e beta, tornare indietro

**Aggiornamenti**

- **Corretto:** *Download failed (HTTP -5)* nell'aggiornamento online. Ora si riavvia prima e scarica subito dopo l'avvio.
- **Nuovo:** canali di aggiornamento **stabile** (predefinito) e **beta**. Le beta hanno `-beta` e sono pubblicate come pre-release.
- **Nuovo:** scegli e installa qualsiasi versione pubblicata, anche precedente, da manopola, pagina web, console e installer online. Vedi [Aggiornamento](update.md).

## Community Edition, v2026.12.08.1 (dicembre 2026): FCS, XLX in DMR, C4FM > DMR

**Nuove reti**

- **Novità, su richiesta degli utenti:** stanze FCS in modo YSF, accanto ai reflector YSF. Circa 1400 stanze con nome dall'elenco di xreflector.net, per server o per numero (`00450` = FCS004-50), stanze preferite, sullo schermo (*Reflector YSF → Stanze FCS*), nella pagina web (*Modo YSF → Stanze FCS*) e dalla console (`ysf fcs`). Il collegamento e l'elenco delle stanze sono stati provati su stanze reali. Vedi [Stanze FCS](networks.md#fcs-rooms).
- **Novità, su richiesta degli utenti:** reflector XLX come rete DMR: scegli il reflector da un elenco di circa 900 (numero, paese, modulo iniziale) e il modulo da A a Z, nessun indirizzo da cercare. La radio parla sul TG 6, time slot 2; le chiamate private da 4001 a 4026 cambiano modulo. Il tuo master BrandMeister (o un altro) resta salvato e torna con `xlx off`. Il login e il collegamento al modulo sono stati provati su un reflector reale. Vedi [Reflector XLX](networks.md#xlx).
- **Novità, su richiesta degli utenti:** modo incrociato C4FM > DMR, come YSF2DMR su un Pi-Star: una radio Yaesu in DN parla su un talkgroup DMR attraverso il login DMR dell'hotspot, senza vocoder e senza perdita di qualità (i bit della voce vengono spostati, non decodificati). Da DMR a C4FM è stato provato in aria sul TG 91; una radio Yaesu vera che parla verso il DMR è ancora da provare. Vedi [Radio C4FM sui talkgroup DMR](crossmode.md).

**Guide**

- Nuova [Primi passi](quickstart.md): da un hotspot nuovo alla prima chiamata, passo dopo passo.
- Nuova [Modi voce](voice-modes.md): una breve sezione per modo con la programmazione della radio e le schermate.
- Immagini di ogni schermata nuova in inglese e portoghese.

**Correzioni**

- La pagina *Modo* fa stare sette modi sopra la riga di aiuto, e il messaggio di cambio modo non finisce più sopra l'elenco.
- I titoli lunghi sullo schermo (per esempio in portoghese) usano il carattere piccolo invece di essere tagliati.
- La I maiuscola accentata (Í) non si fonde più con il suo accento sullo schermo.
- I contatori degli elenchi (stanze FCS, reflector XLX) sono passati nel titolo, lontano dalla riga di aiuto.
- C4FM > DMR: una pausa fino a 3 s nell'audio di rete non taglia più una chiamata in due, come per DMR, P25 e NXDN.
- Lo schermo non lampeggia più di bianco quando giri la manopola dopo una pausa (segnalato da un utente): il pannello non viene più riavviato in quel momento e, quando serve, la retroilluminazione resta spenta finché l'immagine non torna.

## Community Edition, v2026.12.07.4 (dicembre 2026): DMR, YSF, D-Star, P25 e NXDN

**Nuovi modi voce**

- **Novità, su richiesta degli utenti:** l'hotspot parla anche YSF (System Fusion), D-Star, P25 e NXDN. È attivo un modo voce alla volta: DMR, YSF, D-Star, P25 o NXDN, che si cambia dalla manopola (*Menu → Modo*), dalla pagina web o dalla console (`mode ysf`) senza riavvio; la scelta viene salvata. La dashboard ha un selettore del modo attivo, e la dashboard e le chiamate recenti mostrano il modo di ogni chiamata. Vedi [Reti](networks.md#ysf-system-fusion).
- Reflector YSF: preferiti, per paese, per nome o per numero sullo schermo; ricerca, filtro, preferiti o un tuo host nella pagina web; `ysf` dalla console.
- D-Star: collega reflector DCS, XLX e XRF e i loro moduli dallo schermo, dalla pagina web o dalla console (`dstar link XLX123 B`). Dalla radio, il campo UR collega (`XLX123BL`), scollega (`       U`), dice quale reflector è collegato (`       I`) e fa un test eco (`       E`); l'hotspot risponde con un breve messaggio di testo. Lo schermo mostra il testo che invia la radio. I reflector REF (DPlus) non sono supportati: usa il reflector XLX o DCS collegato a loro. Vedi [D-Star](networks.md#d-star).
- P25 (fase 1) e NXDN: il numero del reflector è il talkgroup. Collegalo dallo schermo, dalla pagina web o dalla console (`p25`, `nxdn`), con i preferiti e l'elenco di Pi-Star. NAC P25 (293 predefinito) e RAN NXDN (1 predefinito); con *Segui il talkgroup della radio*, chiamare un talkgroup dalla radio lo collega e il TG 9999 scollega. Vedi [P25](networks.md#p25) e [NXDN](networks.md#nxdn).
- La schermata di chiamata mostra il nominativo con il nome di RadioID, il reflector o il talkgroup, e RF o NET.

**BrandMeister**

- **Novità, su richiesta degli utenti:** pagina *BM LIVE* sullo schermo, come l'Hoseline di BrandMeister: i talkgroup attivi in questo momento su BrandMeister, prima le chiamate in corso, con chi parla, la bandiera e da quanto. Premi per scegliere e premi su una riga per collegarla; filtro *Il mio paese* o *Tutto BrandMeister* (salvato). Anche la scheda **Talkgroup attivi (BrandMeister)** della dashboard e `hose` dalla console. Il collegamento al feed resta aperto solo mentre lo guardi. Vedi [Schermate](screens.md#bm-live).
- **Novità, su richiesta degli utenti:** gestione BrandMeister e TGIF: vedere, aggiungere e rimuovere i talkgroup statici dell'hotspot e scollegare quelli dinamici dalla pagina DMR, dalla manopola (*Talkgroups → Talkgroup statici (BM)*) o dalla console (`bm static|add|del|drop`). Serve la tua chiave API di BrandMeister o il token TGIF, che resta sull'hotspot, non viene più mostrato e non viene esportato. Non ancora provata in aria. Vedi [Talkgroup](talkgroups.md#bm-manager).

**Strumenti**

- **Novità, su richiesta degli utenti:** profili di configurazione. Fino a 5 profili con nome, con la rete DMR, il server e quello di riserva, porta, password, opzioni, ESSID, frequenze RX e TX, color code, potenza RF, preferiti, "un talkgroup alla volta" e il talkgroup collegato. Caricane uno dalla manopola (*Menu → Profiles*), dalla pagina DMR o dalla console (`profile list|save|load|rename|del`): l'hotspot accede al nuovo server e risintonizza il modem senza riavvio. Le password dei profili non vengono mai mostrate nella pagina web né sulla console. Vedi [Reti](networks.md).
- **Novità, su richiesta degli utenti:** *Calibrate* nel menu della manopola: regola lo scostamento di frequenza del modem in base al BER delle trasmissioni della tua radio, dal vivo, con uno storico per ogni passo. Il TX segue dello stesso valore; premere salva, tenere premuto annulla. Applicato tra una trasmissione e l'altra, senza riavvio. *Modem Settings* mostra il BER dell'ultima chiamata della tua radio, e le impostazioni RF si applicano senza riavvio. Console: `calib`, `set rxoffset`, `set txoffset`, `caltx`. La calibrazione con il BER non è ancora stata provata in aria. Vedi [Schermate](screens.md#calibrate).
- **Novità, su richiesta degli utenti:** comandi remoti dalla tua radio (spenti per impostazione predefinita). Una chiamata privata dal tuo DMR ID a 999001 riavvia, 999002 carica il profilo successivo, 999003 accede di nuovo alla rete, 999004 invia il tuo nominativo e l'indirizzo IP in CW, 999005 attiva o disattiva "un talkgroup alla volta". Mai inviati alla rete; le altre radio vengono ignorate. Console `rfcmd`. Non ancora provati in aria. Vedi [Talkgroup](talkgroups.md#remote-commands).
- **Novità, su richiesta degli utenti:** test del jitter di rete: 30 ping al server DMR danno la latenza, il jitter, i ping persi e un verdetto chiaro ("buono per la voce", "può suonare robotico", "pessimo"). Nella scheda **Diagnostica** di *Stato del sistema* e con `jitter` dalla console. Vedi [Diagnostica](diagnostics.md).
- **Novità, su richiesta degli utenti:** file di supporto: un unico file di testo con la versione, lo stato, la diagnosi, i contatori, le impostazioni e il log recente, senza alcuna password, chiave o token. Scaricalo dalla scheda **Diagnostica** o con `support` dalla console; il modulo di segnalazione dei bug lo chiede.
- **Novità, su richiesta degli utenti:** pagina *Chiamata in diretta* (`/live`): la chiamata in corso a schermo intero (nominativo, bandiera, nome, località, talkgroup e il suo nome, slot, durata, RF o rete, talker alias) e le ultime 10 stazioni ascoltate, per un tablet o un telefono. Collegata dalla dashboard. Vedi [Schermate](screens.md).
- **Novità, su richiesta degli utenti:** rapporto di posizione su APRS-IS (spento per impostazione predefinita): solo via internet, mai in RF. **Messaggistica → Posizione APRS** nella pagina web, `aprs` e `aprs now` dalla console. Vedi [Reti](networks.md).

**Correzioni**

- La voce in qualsiasi modo, non solo in DMR, mantiene la CPU alla massima velocità nei profili di alimentazione *balanced* e *saver*.
- Le chiamate P25 e NXDN da reflector lontani non si spezzano più in tante chiamate brevi: si tollerano fino a 3 s di jitter di rete.
- La ricerca Wi-Fi non trovava reti quando l'hotspot non era connesso (segnalato da un utente): i tentativi di riconnessione interrompevano la ricerca. Ora la ricerca li mette in pausa, e una ricerca fallita viene ripetuta.
- BM LIVE tiene il suo stack in PSRAM: circa 9 KB di RAM interna in più con la pagina aperta, insieme a DMR e TLS.

**Cosa è stato provato**

- Provato su un hotspot T-Display-S3: profili, le schermate *Calibrate* e *Profiles*, il test del jitter, il file di supporto (nessun segreto dentro), lo stato di APRS-IS, BM LIVE con il filtro per paese, YSF (elenco e collegamento a due reflector), D-Star (collegamenti DCS e XRF), chiamate P25 e NXDN dalla rete riprodotte sulla radio, e il passaggio tra DMR e ogni modo senza riavvio.
- Non ancora provato in aria, perché serve una radio di quel modo o la tua chiave API: chiamate da una radio YSF, D-Star, P25 o NXDN, i comandi UR e il test eco di D-Star, la calibrazione con il BER, i comandi remoti dalla radio e la gestione BrandMeister / TGIF. Se li provi, raccontaci com'è andata in [Aiuto](help.md).

## Community Edition, v2026.12.07.3 (dicembre 2026): prima versione ufficiale

- **Novità, su richiesta degli utenti:** la tua schermata di avvio dall'interfaccia web (*Impostazioni → Impostazioni hardware → Schermata di avvio*): un'immagine o il tuo nominativo, con anteprima dal vivo; la versione e i crediti restano in basso. Vedi [Schermate](screens.md).
- La lingua dello schermo segue la lingua del browser usato per la prima configurazione, finché non ne scegli una con la manopola o la console.
- **Novità, su richiesta degli utenti:** *Menu → Talkgroups* raggiunge qualsiasi talkgroup: i tuoi preferiti, tutti i talkgroup BrandMeister per regione (l'elenco ufficiale, scaricato dall'hotspot) o digita un numero sullo schermo. Vedi [Talkgroup](talkgroups.md).
- **Novità, su richiesta degli utenti:** modalità chiamata privata. Digita un nominativo o un DMR ID sullo schermo (cercato su radioid.net) e ciò che dici alla radio va a quella stazione come chiamata privata, finché non la annulli o dopo 10 minuti senza chiamate. Anche `private <nominativo>` sulla console seriale. Non ancora provata in aria.
- La versione è facile da trovare per segnalare un bug: in grande all'accensione, in fondo ai menu, in *Menu → Crediti*, nel piè di pagina web e con il comando `version` della console.
- **Correzione:** lo schermo poteva diventare nero a caso mentre l'hotspot continuava a funzionare. Ora l'hotspot rinfresca il pannello ogni pochi secondi e dopo ogni chiamata, e il primo giro della manopola dopo un minuto di inattività riavvia il pannello.
- *Menu → Crediti*: chi ha fatto il firmware e l'omaggio a Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (dicembre 2026)

- **Novità, su richiesta degli utenti:** lo schermo in sei lingue. *Menu → Language* passa tra inglese, spagnolo, portoghese, italiano, francese e giapponese (lettere accentate e caratteri giapponesi disegnati sullo schermo) e salva la scelta; anche `set lang` dalla console seriale. Come funziona: [Schermate](screens.md).
- Il modem risponde dopo ogni riavvio: ora l'hotspot resetta il modem dal suo pin RESET a ogni avvio. Prima, un riavvio del solo ESP32 (aggiornamento, riavvio dalla manopola) poteva lasciare il modem muto fino a spegnere e riaccendere.
- **Novità, su richiesta degli utenti:** la pagina [Costruiscilo da te](hardware.md), con come funziona l'hotspot, lo schema dei collegamenti e la lista della spesa.

## Community Edition, v2026.12.07.1 (dicembre 2026)

- **Novità, su richiesta degli utenti:** collegarsi a una nuova rete Wi-Fi solo con la manopola.
  *Wi-Fi networks → Search for networks...* elenca le reti a portata; premi una rete, scrivi la
  password sulla tastiera a schermo e l'hotspot si collega e la salva in uno slot libero. Con una
  password sbagliata la tastiera torna con quello che hai scritto. Come funziona: [Schermate](screens.md).
- Lo schermo si accende alla prima accensione: dopo un avvio a freddo il pannello a volte perdeva la
  configurazione e restava scuro finché l'hotspot non veniva spento e riacceso. Ora il pannello viene
  configurato di nuovo pochi secondi dopo l'accensione, alla prima rotazione o pressione della
  manopola e ogni volta che lo schermo si risveglia.

## Community Edition, v2026.12.06.9 (dicembre 2026)

- La rotazione della manopola funziona su ogni hotspot: il profilo della scheda non aveva i pin della manopola, quindi salvando le impostazioni restava "nessuno" e la manopola faceva solo clic. I pin della scheda commerciale (A = GPIO 2, B = GPIO 1) sono ora il valore predefinito, e gli hotspot che avevano salvato "nessuno" vengono corretti all'avvio.

## Community Edition, v2026.12.06.8 (dicembre 2026)

- Audio pulito sulla radio: il modem trasmetteva con quasi il doppio della deviazione normale (livello TX 255 invece di 128), quindi le radio decodificavano male l'hotspot, con audio a scatti e senza mostrare chi parla. Ora viene usato il livello TX delle impostazioni del modem (128 di default, come il firmware di fabbrica).

## Community Edition, v2026.12.06.7 (dicembre 2026)

- Di nuovo allineata al firmware originale: la nuova configurazione guidata (nominativo, ricerca del DMR ID, posizione e fuso orario in una sola pagina), un elenco di fusi orari nelle impostazioni dell'ora con l'ora legale automatica, la pagina delle chiamate recenti con righe più grandi e il nome di chi parla, e la correzione degli elenchi di chiamate con caratteri di controllo.
- I testi della configurazione guidata sono tradotti nelle sei lingue.

## Community Edition, v2026.12.06.6 (dicembre 2026)

- Anche la luminosità scelta nel pannello web viene salvata (prima solo dalla manopola).
- Nuova pagina [Video](videos.md): novità e un breve video per funzione.
- Tutti i video (novità, tutorial completo e gli otto clip) ora sono narrati in inglese, spagnolo, portoghese, italiano, francese e giapponese, con sottotitoli nella stessa lingua. Il README mostra le schermate e il pannello web.

## Community Edition, v2026.12.06.5 (dicembre 2026)

- L'hotspot non si blocca più quando è collegato a un computer senza terminale aperto (usciva dalla rete e da BrandMeister finché non si apriva la porta seriale). Il log sulla porta USB ora salta righe invece di aspettare.
- Pagina web del firmware: anche lo stato dell'aggiornamento è tradotto.

## Community Edition, v2026.12.06.4 (dicembre 2026)

**Correzioni**

- *No modem* dall'aggiornamento della manopola (v2026.12.06.2 e v2026.12.06.3): la correzione dello
  schermo buio impediva alla linea di risveglio del modem di partire, quindi la parte radio non
  funzionava. Aggiorna a questa versione.
- La pagina di aggiornamento non taglia più la nota sull'altro slot.

## Community Edition, v2026.12.06.3 (dicembre 2026)

**Schermo (menu della manopola)**

- *Link TG n (callsign)*: mentre una stazione parla su un talkgroup a cui non sei collegato, una
  pressione lo collega.
- *Wi-Fi networks*: segnale di ogni rete salvata, premi per passare.
- *Today*: chiamate, tempo in aria, chiamata più lunga e talkgroup più attivi da mezzanotte.
- *Radio setup*: frequenza, color code, time slot e ID a caratteri grandi.
- *Firmware update*: cerca l'ultima release e la installa.
- La luminosità viene salvata; *Battery saver* abbassa lo schermo a batteria.

**Aggiornamento**

- Aggiornamento online dall'hotspot (manopola, pagina web *Firmware*, comando `update` della
  console), con controllo della scheda e avanzamento sullo schermo. Ogni build porta la sua versione.

**Batteria**

- Stima del tempo rimanente a batteria; avvisi al 15 % e al 5 % (schermo, log, MQTT).

**Interfaccia web**

- In inglese, spagnolo, portoghese, italiano, francese e giapponese: selettore in alto a destra,
  oppure la lingua del browser.

**Configurazione**

- Improv Wi-Fi via USB: l'installer online chiede il Wi-Fi subito dopo la scrittura.

**Console**

- `today`, `update [check|install]`, `wifi use <slot>`; l'elenco Wi-Fi è nascosto in modalità privacy.

## Community Edition, aggiornamento della manopola (dicembre 2026)

**Schermo**

- Tutto funziona con la sola manopola (l'hotspot tascabile non ha altri pulsanti): ruotare cambia
  pagina, premere apre il menu, tenere premuto torna indietro.
- Menu: Talkgroups, Disconnect TG, Web page QR code, Brightness, Screen off, Screen timeout,
  Rotate screen, Send CW ID, Restart. Scorre e ricorda l'ultima voce.
- Codice QR con l'indirizzo della dashboard: nessun IP da digitare sul telefono.
- I puntini in basso mostrano a che pagina sei.
- Correzione: lo schermo restava buio dopo un avvio a freddo fino al ciclo di alimentazione
  successivo (il pin di alimentazione del display restava fluttuante finché non partiva la seriale
  di risveglio del modem).
- Dashboard web: lo schermo in diretta ha un pulsante *hold* (indietro); console `screen hold`.

## Community Edition, prima release (dicembre 2026)

Basata sul firmware originale `20261206_ESP32_BETA`.

**Reti**

- Tutte le reti Homebrew: BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  con porta e password pubblica per ogni rete.
- Opzioni RPTO, master di riserva, indirizzo del master risolto una sola volta per login (nessuna richiesta DNS per ogni
  pacchetto voce), pacchetti da altri indirizzi ignorati.
- Rifiuti del login spiegati passo per passo; tempo di andata e ritorno del ping.

**Talkgroup**

- Collegare e scollegare i talkgroup dall'hotspot (schermo, web, console).
- Preferiti, schermata TALKGROUPS, catalogo BrandMeister per paese.
- Un talkgroup alla volta.

**Audio**

- Audio di rete cadenzato dalla coda del modem (GET_STATUS), un solo flusso di rete alla volta.

**Sistema**

- Console seriale con `status`, `diag`, `stats`, Wi-Fi e impostazioni.
- Profili di alimentazione.
- SQLite solo sulle schede con scheda SD (−390 KB sulla scheda TFT).
- La password di rete salvata non viene più inviata al browser.
- Le impostazioni dell'ora dalla pagina web sono usate dall'NTP.

**Strumenti e progetto**

- Flash su app1 e cambio degli slot di avvio, schermate via USB, test sull'host, CI, questo sito.
