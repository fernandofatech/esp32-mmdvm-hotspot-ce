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
- Contare quante installazioni e aggiornamenti ha avuto ogni versione, per seguire la crescita della comunità.

## Quando

Circa **un minuto dopo l'avvio dell'hotspot** (subito dopo aver installato o aggiornato il firmware), poi
**ogni 6 ore**.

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
- L'**indirizzo IP** non viene conservato. Il server tiene solo ciò che la CDN ne ricava: **paese, regione, città**
  (con le coordinate del centro città) e il **provider** internet. Niente di questo porta alla persona.

## La mappa della comunità

Ogni hotspot con la telemetria attiva conta nei totali della [mappa della comunità](map.md) e vi compare come
un punto anonimo, senza nominativo, al centro della **città** della sua connessione internet, insieme agli altri
hotspot della stessa città. Una città è troppo grande per capire di chi sia un hotspot, ed è per questo che a
questo livello non serve il consenso. Le liste mostrano anche le **città** e i **provider** più usati.

**Mostra sulla mappa** è un'opzione in più, **disattivata di fabbrica**. Attivandola si aggiunge il tuo
nominativo e l'hotspot passa alla posizione impostata nelle sue impostazioni, arrotondata a circa **10 km**
(o alla città della connessione se non c'è una posizione impostata).

## Installazioni e aggiornamenti

Il server conta, solo come numeri:

- le **installazioni**: la prima volta che compare un ID di dispositivo;
- gli **aggiornamenti**: quando un ID già noto ritorna con un'altra versione del firmware;
- per **versione**, **paese**, **provider**, **scheda** e **giorno**.

Questi contatori non conservano l'ID, quindi restano anche dopo che un dispositivo è stato dimenticato.
Sono mostrati sulla [mappa della comunità](map.md).

## Perché è attiva di fabbrica

La comunità del progetto ha deciso di lasciare la telemetria **attiva di fabbrica**: conta solo numeri, non
identifica nessuno e aiuta a decidere cosa provare e correggere. Chi preferisce può disattivarla in qualsiasi
momento, come spiegato sotto.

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
