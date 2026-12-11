# Eerste configuratie

De hotspot heeft vier dingen nodig: een wifi-netwerk, je roepnaam en DMR ID, een frequentie, en een DMR-netwerk
met het bijbehorende wachtwoord. Kies de manier die jou het beste ligt.

=== "Telefoon (configuratienetwerk)"

    1. Zonder bekend wifi-netwerk binnen bereik opent de hotspot zijn eigen netwerk **`MMDVM-Setup`**
       (wachtwoord `mmdvm1234`).
    2. Maak er met je telefoon verbinding mee: de configuratiepagina opent vanzelf (of ga naar `http://192.168.4.1`).
    3. Log in met **admin / pi-star** en verander dat wachtwoord meteen
       (*Administration*).
    4. Voeg je wifi toe onder *WiFi Config*: tot 6 netwerken, bijvoorbeeld thuis en de hotspot van
       je telefoon. De hotspot probeert ze op volgorde (slot 0 eerst) en opent `MMDVM-Setup` pas weer
       als geen van alle antwoordt.

=== "Computer (USB-console)"

    Open een willekeurige seriële terminal op **115200 baud** (Arduino Serial Monitor, `screen`, PuTTY,
    `tools/console.py`) en typ:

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

    Niets geheims wordt ooit teruggegeven: `get password` zegt alleen of er een is ingesteld.

=== "Webinterface"

    Zodra de hotspot op je wifi zit, open je `http://esp32-mmdvm.local` (of het IP-adres
    dat op het scherm staat) en ga je naar *Hotspot Config* en *DMR Mode*.

## De instellingen, één voor één

| Instelling | Wat je invult |
|---|---|
| Roepnaam | Je officiële roepnaam |
| DMR ID | Je 7-cijferige ID van [radioid.net](https://radioid.net) |
| ESSID | `0` voor geen, of `1`–`99`: het netwerk ziet `ID × 100 + ESSID` (9 cijfers). Gebruik voor elke hotspot die je hebt een andere ESSID. |
| RX-/TX-frequentie | In Hz, bijv. `433050000`. Een simplex-hotspot gebruikt voor beide dezelfde waarde. Kies een hotspotfrequentie die in jouw land is toegestaan, uit de buurt van repeater-ingangen en satellieten. |
| Color code | Meestal `1`. Moet overeenkomen met het kanaal in je portofoon. |
| Server | Een master van je netwerk: zie [Netwerken](networks.md) |
| Wachtwoord | BrandMeister en TGIF: je persoonlijke **hotspot-wachtwoord** van hun selfcare-pagina. Andere netwerken: het openbare wachtwoord, dat de webpagina voor je invult. |

## De portofoon

Programmeer een kanaal in je portofoon met: dezelfde frequentie (simplex), dezelfde color code,
**timeslot 2** en een contact voor de gewenste talkgroup (bijvoorbeeld TG 91, wereldwijd). Voeg een
privé-oproepcontact **4000** toe als je talkgroups ook vanaf de portofoon wilt afkoppelen. Met deze
editie kan dat ook vanaf de hotspot: zie [Talkgroups](talkgroups.md).

## Het scherm staat op zijn kop

Commerciële behuizingen monteren het display in beide richtingen. Draai het via het menu van de draaiknop
(*Rotate screen*), met `set flip 1` op de console of met *Rotate screen 180°* op het webdashboard. Het verandert meteen en blijft na een herstart behouden.

## Schermtaal en versie

Totdat je een taal kiest (menu van de draaiknop → *Language*, of `set lang` op de console), gebruikt het scherm
de taal van de browser waarmee je de eerste configuratie deed. De firmwareversie verschijnt
in grote letters telkens als de hotspot opstart; zie [Bijwerken](update.md#welke-versie-heb-ik) voor
de andere plekken waar je haar vindt.
