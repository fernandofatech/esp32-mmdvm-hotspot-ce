# Registro delle modifiche

I numeri di versione seguono la data del firmware originale (`YYYYMMDD`); le release di questa edizione sono
taggate `vYYYY.MM.DD` su GitHub.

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
