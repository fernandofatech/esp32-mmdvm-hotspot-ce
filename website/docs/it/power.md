# Alimentazione e batteria

L'hotspot funziona a lungo con la batteria quando non lavora intensamente. Tre profili:

| Profilo | CPU | Wi-Fi | Quando usarlo |
|---|---|---|---|
| `performance` | sempre 240 MHz | non va mai in sleep | Collegato all'alimentazione, latenza minima |
| `balanced` (predefinito) | 240 MHz quando occupato, 80 MHz a riposo | modem sleep leggero | Uso quotidiano |
| `saver` | come balanced | deep sleep a riposo | Giornate lunghe a batteria. I primi pacchetti di una chiamata possono arrivare in ritardo: nei nostri test l'audio di rete aveva più interruzioni |

*Occupato* significa una chiamata sulla radio o dalla rete, qualcuno che usa la pagina web o la console,
oppure un aggiornamento. Dopo 20 secondi senza nulla di tutto ciò l'hotspot è *a riposo*.

Lo cambi con `power saver` sulla console. `status` mostra il profilo, la frequenza della CPU e se
l'hotspot è a riposo.

## Batteria

La pagina *System* mostra la tensione, la carica e, dopo circa 10 minuti a batteria, una stima del
tempo rimanente (*~3h20 left*). Anche la console la ha: `status` → `battery.remaining_min`.

- **Battery saver** (menu della manopola, attivo di default): a batteria la luminosità *alta*
  diventa *media*; torna alta quando colleghi il cavo.
- **Avvisi** al 15 % e al 5 %: un messaggio sullo schermo, una riga nel log e, con MQTT attivo,
  un evento.

### Calibrazione

La carica si calcola dalla tensione della cella, e ogni apparecchio la legge un po' diversamente:
l'ADC dell'ESP32 e il partitore hanno tolleranze. Un apparecchio appena caricato poteva mostrare
*86 %*. Per questo ogni apparecchio conserva un fattore di correzione, ottenuto in tre modi:

- **Da solo:** dopo 3 ore o più su USB la carica è completa. Quando scolleghi, l'hotspot aspetta
  2 minuti, fa la media di un minuto di letture e la prende come piena. Lo rifà dopo ogni carica lunga e
  fa la media con il valore precedente, così segue l'invecchiamento della cella.
- **Batteria carica:** per farlo subito, carica del tutto, scollega l'USB e scegli *Batteria carica
  (calibra)* nel menu della manopola, il pulsante della pagina *System* del web o `set batcal full`
  nella [console](console.md). Ci vogliono circa 3 minuti; lascia l'USB scollegato.
- **Con un multimetro (il più esatto):** a batteria, misura la cella e scrivi `set batcal 4.07` (la
  tua lettura) nella console. La calibrazione automatica non la sostituisce mai.

Le letture fatte mentre l'hotspot trasmette vengono escluse: la tensione scende con la corrente più
alta, e la carica calava di qualche % a ogni chiamata. `get batcal`, la pagina *System* e `status` →
`battery.cal` / `battery.cal_src` mostrano il fattore e la sua origine. `set batcal default` (o
*Reset to default* sulla pagina web) toglie la correzione. Il fattore è salvato con le impostazioni
hardware (NVS `hwcal`, come il firmware originale), quindi il reset di fabbrica lo conserva.

### Batteria scarica

Quando la cella resta a 3,30 V (0 %) per 20 secondi a batteria, l'hotspot mostra "Scarica, spegnimento", lo registra nel log, invia `battery_shutdown` via MQTT ed entra in deep sleep, con il modem tenuto in reset. Scaricare la cella fino in fondo finirebbe solo in una serie di riavvii. Per riaccenderlo, collega l'USB e premi uno dei tasti.

Senza cella (scheda da sola su USB) l'hotspot mostra **USB** e non dà avvisi di batteria. Sulla porta di un computer l'USB viene rilevato dalla porta stessa, quindi una cella carica sul computer mostra sempre USB. Con un caricatore da muro decide ancora la tensione.

## Più autonomia

- Schermo: menu della manopola → *Brightness* (alto, medio, basso; viene salvato), *Battery saver*, *Screen off* (ruota o premi la manopola per riaccenderlo) oppure *Screen timeout* (anche nella dashboard web).
- Servizi che non usi (MQTT, DAPNET, Telegram, WireGuard): lasciali spenti.
- Potenza RF: il valore più basso che raggiunge il tuo ricetrasmettitore è più che sufficiente per un hotspot tascabile.
