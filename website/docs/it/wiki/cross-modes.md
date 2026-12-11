---
description: "Modi incrociati sull'ESP32 MMDVM Hotspot CE: una radio Yaesu C4FM in DN su un talkgroup DMR (C4FM > DMR), come funziona, cosa non può fare, e passo per passo."
---

# Modi incrociati

<!-- video-modo -->
<video controls preload="none" poster="../../../assets/video/modos/xmode-it.jpg" style="width:100%;max-width:960px;border-radius:8px" src="../../../assets/video/modos/xmode-it.mp4"></video>
<!-- /video-modo -->

<div class="ce-quick" role="note">
<p class="ce-quick__title">Impostazioni rapide</p>
<div class="ce-quick__item"><span>Frequenza</span><strong>434,000 MHz</strong><small>simplex, predefinita dell'hotspot</small></div>
<div class="ce-quick__item"><span>Accesso radio</span><strong>DN · DG-ID 00</strong><small>solo modo DN, non VW</small></div>
<div class="ce-quick__item"><span>La tua identità</span><strong>DMR ID</strong><small>quello dell'hotspot, da DMR Mode</small></div>
<div class="ce-quick__item"><span>Dove parlare</span><strong>DMR TG</strong><small>un talkgroup DMR, ad esempio TG 91</small></div>
</div>

Un modo incrociato permette a una radio di un modo di parlare sulla rete di un altro. Questo hotspot ne
ha uno: **C4FM > DMR**, una radio Yaesu System Fusion su un talkgroup DMR. La guida completa, con i
problemi e i contatori, è [Radio C4FM sui talkgroup DMR](../crossmode.md); questa pagina è la
panoramica.

## Cos'è { #what-it-is }

Su un Pi-Star lo stesso lavoro lo fa YSF2DMR, un programma di Jonathan Naylor G4KLX e Andy Uribe CA6JAU
(la raccolta MMDVM_CM). Funziona perché il C4FM in modo **DN** (V/D modo 2) e il DMR portano lo stesso
codec voce, AMBE+2, con correzione d'errore e struttura dei frame diverse. L'hotspot sposta i bit della
voce da un formato all'altro: l'audio non viene mai decodificato, quindi non c'è perdita di qualità e
non serve un chip vocoder. Il codice di questo firmware è nuovo; MMDVM_CM è servito per controllare la
disposizione dei bit e per generare i vettori di test.

I modi con codec diversi non si possono unire in questo modo. Il C4FM **VW** (full rate, IMBE) avrebbe
bisogno di un chip vocoder per diventare DMR, quindi l'hotspot non lo converte, e non vengono uniti al
DMR nemmeno D-STAR (AMBE), P25 (IMBE) o M17 (Codec 2).

| Modo incrociato | Su questo hotspot | Note |
|---|---|---|
| C4FM (DN) > talkgroup DMR | **Sì** | Un talkgroup alla volta, TS2, chiamate di gruppo, il login DMR dell'hotspot |
| C4FM (VW) > DMR | No | Codec diverso: lo schermo ti chiede di mettere la radio in DN |
| Radio DMR > reflector YSF (DMR2YSF) | No | Non c'è in questo firmware |
| DMR > NXDN, YSF > NXDN, DMR > P25 e altri | No | Non ci sono in questo firmware |
| D-STAR o DMR su un reflector XLX | Non è un modo incrociato | Ogni radio usa il suo modo. Alcuni reflector XLX uniscono dalla loro parte utenti D-STAR, DMR e YSF; è il lavoro del reflector, non dell'hotspot |

## Compatibilità { #compatibility }

* **Radio:** qualsiasi radio Yaesu System Fusion che sa trasmettere in **DN**. Vedi l'elenco delle radio
  nella [pagina C4FM](c4fm.md#compatibility).
* **Reti:** la rete DMR in cui l'hotspot entra già: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+
  (vedi [Reti](../networks.md)). Non supportato: il *relay ESP-NOW* (un secondo hotspot senza login
  proprio).
* **Cosa arriva alla radio:** le chiamate sul talkgroup scelto. Le chiamate su altri talkgroup e le
  chiamate private non passano alla radio. La radio mostra il nominativo della stazione DMR (dalla
  ricerca su RadioID), o il suo DMR ID finché il nome non è ancora noto.
* **Identità:** le tue chiamate escono con il DMR ID dell'hotspot (quello di *Modo DMR*).

!!! warning "Provato in aria a metà"
    Da DMR a C4FM è stato provato in aria (TG 91 di BrandMeister verso una radio C4FM). Da C4FM a DMR con
    una vera radio Yaesu non è ancora stato provato in aria. Se lo provi, raccontacelo in
    [Aiuto](../help.md).

## Usarlo sull'hotspot { #using-it-on-the-hotspot }

Prima fai funzionare il DMR: il modo incrociato usa il DMR ID, la rete, la password e il color code di
*Modo DMR*. Lo schermo deve dire *CONNESSO* in DMR prima di andare avanti.

**Sullo schermo**

1. Premi la manopola → *Modo: ...* → *C4FM > DMR*.
2. Premi la manopola → *Talkgroup C4FM > DMR*: scegli uno dei tuoi preferiti DMR o *Digita un numero*.
   La pagina poi dice *Talkgroup 91 - radio in DN* (con il tuo numero), e l'hotspot collega subito il
   talkgroup.

**Nella pagina web**

1. *Modi → C4FM verso DMR* → *Rendi C4FM verso DMR il modo attivo*.
2. *Talkgroup DMR*: scrivi il numero e premi *Usa questo talkgroup*, oppure *Usa* accanto a un
   preferito.
3. La scheda *Stato del modo incrociato* mostra il talkgroup, la rete DMR e i contatori.

**Sulla console seriale**

```text
xmode tg 91        talkgroup 91 (salvato, collegato subito quando il modo è attivo)
mode ysf2dmr       passa a C4FM > DMR (oppure: xmode on)
xmode              talkgroup, stato della rete DMR e contatori
mode dmr           torna al DMR, il login DMR resta attivo
```

Livello TX, tempo di hang e deviazione bassa vengono da *Modo YSF → Impostazioni YSF*, perché in questo
modo il modem lavora in C4FM.

## Configurare la radio { #setting-up-the-radio }

Qualsiasi radio Yaesu C4FM, con questo esempio completo per i valori di default dell'hotspot:

| Impostazione | Valore |
|---|---|
| Frequenza | 434,000 MHz, simplex (senza shift) |
| Modo | **DN** (premi il tasto D/X o MODE finché il display mostra DN; non VW, non FM) |
| DG-ID | 00 in TX e in RX (o DG-ID disattivato) |
| Potenza | il livello più basso |
| Wires-X | non si usa |

Poi trasmetti: lo schermo mostra il tuo nominativo, *TG 91* e RX. Quando rilasci il PTT la chiamata DMR
finisce nello stesso momento. I passi dettagliati per FT5D, FT3D e FTM-300D sono nella
[pagina C4FM](c4fm.md#setting-up-the-radio).

## Per approfondire { #go-deeper }

* [Radio C4FM sui talkgroup DMR](../crossmode.md): la guida completa, i problemi e i contatori.
* [MMDVM_CM (YSF2DMR e gli altri programmi di modo incrociato)](https://github.com/juribeparada/MMDVM_CM)
  di CA6JAU e G4KLX.
* [Modi voce](../voice-modes.md) e [Reti](../networks.md) su questo sito.
