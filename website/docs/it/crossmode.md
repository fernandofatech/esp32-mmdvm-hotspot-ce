# Radio C4FM sui talkgroup DMR

!!! tip "Richiesto dagli utenti"
    Il modo incrociato **C4FM > DMR** permette a una radio Yaesu C4FM (System Fusion) di parlare su un
    talkgroup DMR, come il programma YSF2DMR su un Pi-Star. L'hotspot usa la rete DMR che hai già
    configurato: BrandMeister, TGIF, FreeDMR o qualsiasi altro master di [Reti](networks.md). Non c'è un
    secondo login.

!!! warning "Provato in aria a metà"
    La conversione è stata provata su un computer contro il programma di riferimento, bit per bit, in
    entrambe le direzioni. In aria, **da DMR a C4FM** funziona: le chiamate dal TG 91 su BrandMeister
    sono uscite dall'hotspot in C4FM senza errori di codec. **Da C4FM a DMR** (una radio Yaesu vera che
    parla) non è ancora stato provato in aria. Se lo provi, raccontaci com'è andata in [Aiuto](help.md).

## Come funziona

Il DMR e il C4FM in **DN** (digital narrow, V/D modo 2) usano lo stesso codec voce (AMBE+2). L'hotspot
sposta solo i bit della voce da un formato radio all'altro, quindi l'audio non viene decodificato e
ricodificato e non c'è perdita di qualità.

Il **VW** (voice wide, detto anche FR) usa un codec diverso. Non si può trasformare in DMR senza un chip
vocoder, che l'hotspot non ha. Quando la radio trasmette in VW, alla rete non va niente e lo schermo, il
log e la pagina web dicono: *metti la radio in DN*.

* Le tue chiamate vanno a **un talkgroup** sul **time slot 2** come chiamata di gruppo, con il **DMR ID
  dell'hotspot** (quello di *Modo DMR*).
* Le chiamate su quel talkgroup tornano alla radio. La radio mostra il nominativo della stazione DMR
  (dalla ricerca su RadioID), o il suo DMR ID finché il nome non è ancora noto.
* Un solo talkgroup alla volta. Le chiamate su altri talkgroup e le chiamate private non passano alla
  radio.

## Passo dopo passo

### 1. Configura prima il DMR

Il modo incrociato usa le impostazioni DMR: DMR ID, rete, password e frequenza dell'hotspot. Controlla
che l'hotspot entri nella rete DMR in *Modo DMR* prima di andare avanti (lo schermo dice *CONNESSO*).

!!! note
    Il modo *relay ESP-NOW* (un secondo hotspot senza login proprio) non è supportato: il modo incrociato
    ha bisogno di un suo login alla rete DMR.

### 2. Metti la radio in DN

Sulla radio Yaesu:

* sintonizza un canale sulla **frequenza dell'hotspot** (stessa frequenza in RX e TX, simplex);
* premi il tasto **D/X** o **MODE** finché il display mostra **DN** (non VW, non FM);
* imposta il **DG-ID a 00** (o disattiva il DG-ID).

Il GPS sulla radio va bene. Wires-X non si usa.

### 3. Scegli il modo

* **Schermo:** premi la manopola, scegli *Modo*, poi *C4FM > DMR*.
* **Pagina web:** *Modi, C4FM verso DMR*, poi *Rendi C4FM verso DMR il modo attivo*. Funziona anche il
  selettore *Modo attivo* della dashboard.
* **Console:** `mode ysf2dmr` (o `xmode on`).

La scelta resta dopo un riavvio. Tornando al DMR (`mode dmr`) il login DMR resta; qualsiasi altro modo
esce dalla rete DMR come prima.

### 4. Scegli il talkgroup

* **Schermo:** premi la manopola, scegli *Talkgroup C4FM > DMR*, poi uno dei tuoi talkgroup DMR
  preferiti o *Digita un numero*.
* **Pagina web:** *C4FM verso DMR, Talkgroup DMR*: scrivi il numero e premi *Usa questo talkgroup*,
  oppure *Usa* accanto a uno dei tuoi preferiti.
* **Console:** `xmode tg 91`.

Il talkgroup viene salvato. Quando il modo è attivo l'hotspot collega subito il talkgroup sulla rete
(una breve chiamata, come la voce di menu *Collega TG*), così lo ascolti prima di parlare. Viene
ricollegato dopo ogni nuovo login alla rete.

### 5. Parla

Premi il PTT in DN. Lo schermo mostra il tuo nominativo, *TG 91* e RX. Rilascia il PTT: la chiamata
finisce sul DMR nello stesso momento. Le chiamate dal talkgroup vengono inviate alla radio (TX sullo
schermo).

## Impostazioni

Livello TX, tempo di hang e deviazione bassa sono quelli di *Modo YSF, Impostazioni YSF*: in questo modo
il modem lavora in C4FM. Il color code, il DMR ID e la rete sono quelli di *Modo DMR*.

## Risoluzione dei problemi

| Cosa vedi | Perché, e cosa fare |
|---|---|
| *La radio non è in DN* | La radio trasmette in VW (FR) o in V/D modo 1. Mettila in DN. |
| Alla rete non va niente, nota *nessun talkgroup scelto* | Scegli un talkgroup (passo 4). |
| Nota *rete DMR non connessa* | Il login DMR è caduto: vedi [Problemi di login](networks.md#login-problems). |
| Non senti niente dal talkgroup | Controlla che sul talkgroup ci sia traffico. Su BrandMeister un talkgroup dinamico viene tolto dopo 15 minuti senza chiamate dall'hotspot: sceglilo di nuovo, o rendilo statico in SelfCare. |
| Gli altri sentono la chiamata tagliata all'inizio | Il primo mezzo secondo si può perdere mentre la rete collega il talkgroup. Aspetta un attimo dopo averlo scelto. |

La pagina web *C4FM verso DMR* e il comando di console `xmode` mostrano i contatori: chiamate in ogni
direzione, frame che non erano DN, chiamate su altri talkgroup, scarti della coda.

## Crediti

L'idea e il flusso delle chiamate seguono **YSF2DMR** di Jonathan Naylor G4KLX e Andy Uribe CA6JAU
(MMDVM_CM). Il codice di questo firmware è nuovo; MMDVM_CM è servito a controllare la disposizione dei
bit e a creare i vettori di test.
