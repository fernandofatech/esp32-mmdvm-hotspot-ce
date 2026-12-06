# Reti

Tutte le reti qui sotto parlano lo stesso protocollo **Homebrew (MMDVM)**, quindi l'hotspot si collega a tutte
allo stesso modo: cambiano solo host, porta, password e opzioni. Nella pagina web
(*DMR Mode → DMR Network*) scegli un master dall'elenco e la porta e la password pubblica vengono
compilate per te.

| Rete | Porta | Password | Opzioni (RPTO) | Note |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personale: *SelfCare → Hotspot Security* | Non usate: imposta i talkgroup statici in SelfCare | Scegli il master del tuo paese (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personale: *tgif.network → User Security* | Non usate | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italia: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Le opzioni sono supportate per intero. |
| **ADN Systems** | 62031 | `passw0rd` | Stessa sintassi di FreeDMR | Host `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | I master si indicano con indirizzi IP. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Host `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **Riflettori XLX** | **62030** | `passw0rd` | Non usate | Inserisci l'IP del riflettore come server personalizzato. |

Fonti: l'[elenco host DMR di Pi-Star](https://www.pistar.uk/downloads/DMR_Hosts.txt), i siti web delle
reti e i sorgenti di [DMRGateway](https://github.com/g4klx/DMRGateway). Gli host cambiano: se un
master smette di rispondere, controlla la pagina della rete.

## Master di riserva

*Fallback server* accetta un secondo master **della stessa rete**. Dopo che i tentativi di login sul
primo falliscono, l'hotspot passa al secondo e lo registra nel log. Lascialo vuoto per restare su uno solo.

## Opzioni (RPTO) { #options-rpto }

Il campo *Options* viene inviato dopo il login, esattamente come digitato (al massimo 255 caratteri). È il modo in cui
FreeDMR, ADN, DMR+ e SystemX impostano i talkgroup statici, il riflettore predefinito, la lingua degli
annunci vocali e altro. BrandMeister e TGIF lo ignorano.

Esempio per FreeDMR, TG 91 statico sullo slot 2, un solo talkgroup alla volta, timer di 10 minuti:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Problemi di login { #login-problems }

Quando il master rifiuta l'hotspot risponde con un *NAK*; la console (`diag`) e il log indicano a quale
passo e che cosa significa di solito:

| Rifiutato a | Causa abituale |
|---|---|
| Login | Il DMR ID (o ID + ESSID) non è noto o non è consentito su questa rete |
| Password | Password dell'hotspot errata. BrandMeister e TGIF usano quella personale della loro pagina self-care, non la password del tuo account |
| Configuration | Questo ID è già collegato da un altro hotspot: dai a ogni hotspot il suo ESSID |
| Running | Il master ha chiuso la sessione: spesso lo stesso ID è connesso altrove |
| No answer | L'host è sbagliato, spento o bloccato dalla tua connessione internet: non è un problema di password |
