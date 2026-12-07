# Prima configurazione

L'hotspot ha bisogno di quattro cose: una rete Wi-Fi, il tuo nominativo e DMR ID, una frequenza e una rete
DMR con la sua password. Scegli il modo che preferisci.

=== "Telefono (rete di setup)"

    1. Senza alcuna rete Wi-Fi nota nel raggio, l'hotspot apre una propria rete **`MMDVM-Setup`**
       (password `mmdvm1234`).
    2. Collegati con il telefono: la pagina di configurazione si apre da sola (oppure vai su `http://192.168.4.1`).
    3. Accedi con **admin / pi-star** e cambia subito quella password
       (*Administration*).
    4. Aggiungi il tuo Wi-Fi in *WiFi Config*: fino a 6 reti, per esempio quella di casa e l'hotspot del telefono.
       L'hotspot le prova in ordine (prima lo slot 0) e riapre `MMDVM-Setup` solo
       quando nessuna risponde.

=== "Computer (console USB)"

    Apri un qualsiasi terminale seriale a **115200 baud** (Arduino Serial Monitor, `screen`, PuTTY,
    `tools/console.py`) e digita:

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    Nulla di segreto viene mai ristampato: `get password` dice solo se ne è impostata una.

=== "Interfaccia web"

    Quando l'hotspot è sul tuo Wi-Fi, apri `http://esp32-mmdvm.local` (oppure il suo indirizzo IP,
    mostrato sullo schermo) e vai su *Hotspot Config* e *DMR Mode*.

## Le impostazioni, una per una

| Impostazione | Cosa inserire |
|---|---|
| Nominativo | Il tuo nominativo con licenza |
| DMR ID | Il tuo ID di 7 cifre da [radioid.net](https://radioid.net) |
| ESSID | `0` per nessuno, oppure `1`–`99`: la rete vede `ID × 100 + ESSID` (9 cifre). Usa un ESSID diverso per ogni hotspot che possiedi. |
| Frequenza RX / TX | In Hz, per esempio `433050000`. Un hotspot simplex usa lo stesso valore per entrambe. Usa una frequenza per hotspot consentita nel tuo paese e lontana dagli ingressi dei ponti ripetitori e dai satelliti. |
| Color code | Di solito `1`. Deve corrispondere al canale sul tuo ricetrasmettitore. |
| Server | Un master della tua rete: vedi [Reti](networks.md) |
| Password | BrandMeister e TGIF: la tua **password hotspot** personale dalla loro pagina self-care. Altre reti: la password pubblica, compilata per te nella pagina web. |

## Il ricetrasmettitore

Programma un canale sul tuo ricetrasmettitore con: la stessa frequenza (simplex), lo stesso color code,
**time slot 2**, e un contatto per il talkgroup che vuoi (per esempio TG 91, mondiale). Aggiungi un
contatto di chiamata privata **4000** se vuoi scollegare i talkgroup anche dal ricetrasmettitore. Con questa
edizione puoi farlo anche dall'hotspot: vedi [Talkgroup](talkgroups.md).

## Lo schermo è capovolto

I contenitori commerciali montano il display in entrambi i versi. Giralo dal menu della manopola
(*Rotate screen*), con `set flip 1` sulla console oppure *Rotate screen 180°* nella dashboard web. Cambia subito e resta dopo un riavvio.

## Lingua dello schermo e versione

Finché non scegli una lingua (menu della manopola → *Language*, oppure `set lang` sulla console),
lo schermo usa la lingua del browser con cui hai fatto la prima configurazione. La versione del
firmware compare in grande a ogni avvio dell'hotspot; gli altri punti dove trovarla sono in
[Aggiornamento](update.md#quale-versione-ho).
