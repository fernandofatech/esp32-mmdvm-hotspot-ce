---
title: Telemetria e privacy
---

# Telemetria e privacy

Dalla versione **v2026.12.08.7** il firmware invia un piccolo rapporto anonimo a
`hotspot.moretes.com`. Questa pagina dice esattamente cosa contiene, cosa non contiene mai e come
disattivarlo.

## A cosa serve

- Contare quanti hotspot sono in uso.
- Vedere quali versioni, schede e reti si usano, per provare ciò che conta.
- Trovare i crash e correggerli.

## Quando

Circa **ogni 6 ore**, e una volta qualche minuto dopo l'avvio dell'hotspot.

## Cosa viene inviato

- Un **ID casuale del dispositivo**, creato sull'hotspot stesso (non è l'indirizzo MAC).
- **Versione del firmware** e **scheda**.
- **Tempo di accensione** (uptime).
- I **modi voce** attivi.
- I **nomi delle reti** in uso, per esempio BrandMeister.
- **Segnale del Wi-Fi**.
- **Memoria libera**.
- La **lingua dello schermo** e il **livello della batteria** (schede con schermo).
- Il **motivo dell'ultimo riavvio** e i **contatori di errore**.

## Cosa non viene inviato

- Il tuo **nominativo** (a meno che tu non attivi *Mostra sulla mappa*, sotto).
- Il tuo **ID DMR**.
- **Nomi o password delle reti Wi-Fi.**
- L'**indirizzo IP** non viene conservato. Il server tiene solo il paese e la città che la CDN ne
  ricava.

## La mappa della comunità

Ogni hotspot con la telemetria attiva conta nei totali della [mappa della comunità](map.md) e vi
appare come un punto anonimo, senza nominativo: nella città della sua connessione internet come la
vede la CDN, arrotondata a circa **100 km**, insieme agli altri hotspot della stessa zona.

**Mostra sulla mappa** è un'opzione in più, **disattivata di fabbrica**. Se attiva, aggiunge il tuo
nominativo e l'hotspot viene posizionato nel luogo impostato nelle impostazioni dell'hotspot,
arrotondato a circa **10 km** (oppure nella città della connessione arrotondata a 10 km se non è
impostato nessun luogo).

## Per quanto tempo si conservano i dati

**90 giorni** dopo l'ultimo rapporto. Disattivando la telemetria parte un'ultima richiesta di
"dimenticami" e il server cancella il record del dispositivo.

## Disattivarla

La telemetria è **attiva di fabbrica**. Disattivala in uno di questi punti:

- la pagina web dell'hotspot: **System > Network**, scheda **Statistics and map**;
- la console seriale: `set telemetry 0`;
- il menu sullo schermo, con la manopola: **Statistiche** (e **Sulla mappa** subito sotto).

## Vedere cosa verrebbe inviato

Nella [console seriale](console.md), il comando `telemetry` stampa esattamente ciò che l'hotspot
invierebbe.

```
telemetry
```

## Domande

Apri una [issue su GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
