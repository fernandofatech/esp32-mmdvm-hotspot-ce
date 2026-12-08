# Primi passi

Da un hotspot nuovo alla prima chiamata, passo dopo passo. Ci vogliono circa 20 minuti. Ogni passo
rimanda alla pagina con tutti i dettagli, se ti servono.

## Cosa ti serve

* L'hotspot: un ESP32 con un hat MMDVM_HS e uno schermo (vedi [Costruiscilo da te](hardware.md)), oppure
  un hotspot tascabile già pronto.
* Una **radio digitale** sulla banda dei 70 cm: DMR (la maggior parte dei portatili economici), Yaesu
  C4FM, D-Star, P25 o NXDN.
* Una **licenza di radioamatore** e il tuo nominativo. Gli hotspot trasmettono, quindi la licenza è
  obbligatoria.
* Un **DMR ID** per DMR, P25 e NXDN: gratuito su [RadioID.net](https://radioid.net). Può arrivare dopo
  un giorno. YSF, FCS e D-Star chiedono solo il nominativo.
* Un computer con Chrome o Edge (per l'installazione) e una rete Wi-Fi (di casa o del telefono).

## 1. Installa il firmware

Collega l'hotspot al computer con un cavo USB e apri l'[Installer online](web-installer.md). Scegli il
firmware, premi **Install** e aspetta circa un minuto. Niente da scaricare né da compilare.

Altri modi (riga di comando, tenere il firmware di fabbrica): [Installazione](install.md).

## 2. Collegalo al Wi-Fi

Se non trova nessuna rete conosciuta, l'hotspot apre un suo Wi-Fi, **`MMDVM-Setup`** (password
`mmdvm1234`). Collegati con il telefono: la pagina di configurazione si apre da sola. Entra con
**admin / pi-star**, **cambia subito quella password**, poi aggiungi il tuo Wi-Fi in *Config. WiFi*.
Puoi salvare fino a 6 reti, per esempio quella di casa e l'hotspot del telefono.

L'installer online può anche inviare il Wi-Fi e le altre impostazioni subito dopo l'installazione: vedi
[Prima configurazione](setup.md).

## 3. Nominativo, ID e frequenza

Nella pagina web dell'hotspot (`http://esp32-mmdvm.local`, o l'indirizzo IP mostrato sullo schermo):

* **Nominativo** e **DMR ID** (*Modo DMR*).
* **Frequenza**: una sola frequenza per RX e TX (simplex), dentro la parte hotspot o digitale del band
  plan dei 70 cm del tuo paese. Stai lontano dagli ingressi dei ripetitori e da 435 a 438 MHz
  (satelliti). Nel dubbio chiedi al tuo radioclub.
* **Color code 1** va bene per cominciare.

## 4. Scegli una rete

Il DMR è il modo predefinito. Scegli un master in *Modo DMR → Rete DMR*: porta e password pubblica
vengono compilate per te.

* **BrandMeister** (la più grande): scegli il master del tuo paese e imposta una password per
  l'hotspot in [SelfCare](https://brandmeister.network) (*Hotspot Security*), poi scrivi la stessa
  password sull'hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** o un **reflector XLX**: vedi [Reti](networks.md).

Salva. Dopo il riavvio lo schermo dice **CONNESSO** e le barre diventano verdi.

## 5. Programma la radio

Per il DMR, crea un canale:

| Campo | Valore |
|---|---|
| Frequenza RX e TX | la frequenza dell'hotspot (la stessa per entrambe) |
| Color code | 1 (quello dell'hotspot) |
| Time slot | **2** |
| Contatto | TG 91 (World-wide) o il talkgroup del tuo paese, come chiamata di gruppo |
| Lista dei gruppi in ricezione | i talkgroup che vuoi ascoltare |

Quasi tutti gli utenti di hotspot aggiungono anche un contatto di chiamata privata **9990** (Parrot, il
test eco di BrandMeister) e una chiamata privata **4000** (scollega).

Per gli altri modi (C4FM, D-Star, P25, NXDN) vedi [Modi voce](voice-modes.md): ognuno ha la sua
tabellina.

## 6. Fai la prima chiamata

1. Scegli il contatto Parrot (chiamata privata 9990) e trasmetti per qualche secondo: di' il tuo
   nominativo.
2. Rilascia. Un attimo dopo la rete ti fa riascoltare la tua voce. Se ti senti, la radio, l'hotspot e
   la rete funzionano tutti.
3. Ora scegli un talkgroup e prima ascolta. Premi il PTT, aspetta mezzo secondo e parla.

Lo schermo mostra chi parla, il nome e il paese da RadioID, e il talkgroup:

![Chiamata](../assets/screens/tft-call.png){ width="480" }

## 7. Usa la manopola

Premi la manopola per aprire il menu; ruotala per spostarti; tienila premuta per tornare indietro.

* **Talkgroup**: preferiti, tutti i talkgroup BrandMeister per regione, o scrivi un numero. Collegarli
  da qui non richiede di programmare la radio.
* **Scollega TG (4000)**: lascia i talkgroup dinamici, senza chiamare il 4000 dalla radio.
* **Modo**: DMR, YSF, P25, NXDN, D-Star, C4FM > DMR o spento.

Tutte le schermate sono in [Schermate](screens.md).

## E poi

* Prova un altro modo: [Modi voce](voice-modes.md).
* Gestisci i tuoi talkgroup su BrandMeister: [Talkgroup](talkgroups.md).
* Qualcosa non va: [Risoluzione dei problemi](troubleshooting.md) e [Aiuto](help.md).
