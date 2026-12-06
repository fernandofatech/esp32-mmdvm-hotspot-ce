# Registro delle modifiche

I numeri di versione seguono la data del firmware originale (`YYYYMMDD`); le release di questa edizione sono
taggate `vYYYY.MM.DD` su GitHub.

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
