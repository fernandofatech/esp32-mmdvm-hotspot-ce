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

## Più autonomia

- Schermo: menu della manopola → *Brightness* (alto, medio, basso; viene salvato), *Battery saver*, *Screen off* (ruota o premi la manopola per riaccenderlo) oppure *Screen timeout* (anche nella dashboard web).
- Servizi che non usi (MQTT, DAPNET, Telegram, WireGuard): lasciali spenti.
- Potenza RF: il valore più basso che raggiunge il tuo ricetrasmettitore è più che sufficiente per un hotspot tascabile.
