---
description: "Codeplug di esempio e impostazioni per usare una radio DMR, C4FM, D-Star, P25, NXDN o M17 con l'ESP32 MMDVM Hotspot CE: YAML per qdmr, CSV per il CPS di OpenGD77 e tabelle di impostazioni."
---

# Codeplug pronti

!!! warning "Esempi: controllali prima di scriverli nella radio"
    Questi file sono punti di partenza, non codeplug finiti. Aprili nel software di programmazione,
    controlla ogni valore (frequenza, color code, il tuo ID) e solo dopo scrivili nella radio. Tieni una
    copia di sicurezza del codeplug che hai ora nella radio.

Ogni file usa i **valori di fabbrica** dell'hotspot: **434,000 MHz** simplex, **color code 1**, **time
slot 2**. Se hai cambiato la frequenza o il color code nella configurazione dell'hotspot, cambiali anche
nel file (menu della manopola → *Impostazioni radio* mostra i valori che servono alla radio). Sostituisci
i segnaposto **1234567** (DMR ID) e **N0CALL** (nominativo) con i tuoi.

## DMR { #dmr }

Tutti i file DMR contengono gli stessi canali, tutti sulla frequenza dell'hotspot, TS2, color code 1:

| Canale | Contatto di trasmissione | A cosa serve |
|---|---|---|
| HS TG91 World | TG 91, chiamata di gruppo | BrandMeister mondiale |
| HS TG724 Brazil | TG 724, chiamata di gruppo | BrandMeister Brasile (sostituiscilo con il TG del tuo paese) |
| HS TG9 Local | TG 9, chiamata di gruppo | Locale: resta sull'hotspot |
| HS XLX TG6 | TG 6, chiamata di gruppo | Un [reflector XLX](dmr.md#xlx) come rete DMR |
| HS Parrot 9990 | 9990, chiamata privata | Parrot di BrandMeister: ti ripete quello che dici |
| HS Unlink 4000 | 4000, chiamata privata | Lascia i talkgroup dinamici |

La lista dei gruppi in ricezione *Hotspot RX* contiene i TG 9, 91, 724 e 6, così li senti tutti su
qualsiasi canale. Tutti i canali usano il livello di potenza più basso: la radio è accanto all'hotspot.

Non ti serve un canale per ogni talkgroup: l'hotspot può collegare per te qualsiasi talkgroup dal menu
della manopola (vedi [Talkgroup](../talkgroups.md)), e tu parli sull'unico canale.

### qdmr (AnyTone, TYT, Retevis, Radioddity, OpenGD77 e altre) { #qdmr }

[qdmr](https://dm3mat.de/software/qdmr) è un programma di programmazione gratuito per Linux, Windows e
macOS che scrive un unico formato di codeplug su molte radio: AnyTone AT-D878UV, AT-D868UVE, AT-D578UV,
AT-D168UV, TYT MD-UV380 / MD-UV390, MD-390, MD-2017, Retevis RT3S / RT8 / RT82, Radioddity GD-77, GD-73,
Baofeng RD-5R e DM-32UV, BTECH DMR-6x2 e le radio con il firmware OpenGD77 o OpenUV380 (l'elenco
completo è nel README di qdmr).

:material-download: [hotspot-dmr-qdmr.yaml](../../assets/codeplugs/hotspot-dmr-qdmr.yaml)

1. Apri qdmr, *File → Open*, scegli il file.
2. In *Radio IDs*, cambia `1234567` / `N0CALL` con il tuo DMR ID e il tuo nominativo.
3. Controlla la frequenza e il color code dei sei canali.
4. *Device → Write codeplug*: qdmr riconosce la radio e aggiunge le impostazioni specifiche della radio
   che non sono nel file.

Il file è stato controllato con il manuale di qdmr (formato del codeplug, versione 0.14.0 del formato) e
i suoi file di esempio. Delle radio con limiti (lunghezza del nome del canale, numero di zone) si occupa
qdmr quando scrive.

### CPS di OpenGD77 (CSV) { #opengd77 }

Il CPS di OpenGD77 importa ed esporta un codeplug come quattro file CSV. Questi file seguono le colonne
che il CPS legge (`Channels.csv`, `Contacts.csv`, `TG_Lists.csv`, `Zones.csv`):

:material-download: [hotspot-dmr-opengd77-csv.zip](../../assets/codeplugs/hotspot-dmr-opengd77-csv.zip)
(i quattro file in un solo zip), oppure uno per uno:
[Channels.csv](../../assets/codeplugs/opengd77/Channels.csv),
[Contacts.csv](../../assets/codeplugs/opengd77/Contacts.csv),
[TG_Lists.csv](../../assets/codeplugs/opengd77/TG_Lists.csv),
[Zones.csv](../../assets/codeplugs/opengd77/Zones.csv).

1. Leggi il codeplug dalla radio nel CPS di OpenGD77 e salvalo (la tua copia di sicurezza).
2. Estrai i quattro file in una cartella vuota.
3. Usa il menu CSV del CPS. **Import** sostituisce tutti i canali, i contatti, le liste TG e le zone con
   quelli della cartella; **Append** li aggiunge a quelli che hai. Le parole del menu cambiano tra
   versioni del CPS: cerca *CSV*.
4. Il tuo DMR ID e il tuo nominativo sono nelle impostazioni generali del CPS, non nei file CSV.
5. Scrivi il codeplug nella radio.

### CPS AnyTone e CPS TYT

I formati CSV dei software di programmazione AnyTone e TYT cambiano tra versioni del CPS e modelli di
radio, e non abbiamo potuto confermare un formato che si importi ovunque, quindi qui non c'è un CSV per
loro. Usa qdmr (scrive direttamente sulle radio AnyTone e TYT), oppure scrivi a mano i sei canali dalla
tabella qui sopra: ci vogliono pochi minuti. Il passo per passo per ogni radio è nella
[pagina DMR](dmr.md#setting-up-the-radio).

## C4FM, D-Star, P25, NXDN e M17 { #other-modes }

Queste radio di solito si configurano sulla radio stessa, oppure il loro software di programmazione non
ha un formato di importazione che abbiamo potuto controllare. Programma un canale con questi valori:

| Modo | Frequenza | Modo sulla radio | Codice di accesso | Altri campi |
|---|---|---|---|---|
| C4FM | 434,000 MHz simplex | DN (digital narrow) | DG-ID 00 (TX e RX) | nessuno; Wires-X non si usa. Vedi [C4FM](c4fm.md#setting-up-the-radio) |
| D-STAR | 434,000 MHz simplex (duplex off) | DV, modo DR | nessuno | MY = il tuo nominativo, RPT1 = `CALL   B`, RPT2 = `CALL   G`, UR = `CQCQCQ`. Vedi [D-Star](dstar.md#setting-up-the-radio) |
| P25 | 434,000 MHz simplex | P25 convenzionale (fase 1) | NAC 293 | Talkgroup = il numero del reflector P25, unit ID = il tuo DMR ID. Vedi [P25](p25.md#setting-up-the-radio) |
| NXDN | 434,000 MHz simplex | NXDN 4800 (6,25 kHz) convenzionale | RAN 1 | Chiamata di gruppo al numero del reflector NXDN, il tuo NXDN ID. Vedi [NXDN](nxdn.md#setting-up-the-radio) |
| M17 | 434,000 MHz simplex | M17 | CAN 0 | Sorgente = il tuo nominativo, destinazione `ALL`. Vedi [M17](m17.md#setting-up-the-radio) |

`CALL` sta per il nominativo dell'hotspot, completato con spazi così che la lettera del modulo sia l'8°
carattere.

## Hai trovato un errore?

Se un file non si è importato nel tuo software, o una radio aveva bisogno di altro, diccelo in
[Aiuto](../help.md) con il modello della radio e la versione del software. Le correzioni sono
benvenute.
