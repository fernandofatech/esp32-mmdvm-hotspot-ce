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

## Più autonomia

- Schermo: menu della manopola → *Brightness* (alto, medio, basso), *Screen off* (ruota o premi la manopola per riaccenderlo) oppure *Screen timeout* (anche nella dashboard web).
- Servizi che non usi (MQTT, DAPNET, Telegram, WireGuard): lasciali spenti.
- Potenza RF: il valore più basso che raggiunge il tuo ricetrasmettitore è più che sufficiente per un hotspot tascabile.
