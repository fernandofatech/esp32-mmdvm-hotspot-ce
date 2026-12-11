# Problemen oplossen

??? question "De portofoon hoort niets van het netwerk"
    - `diag`: staat *Network* op OK? Zo niet, kijk dan naar de loginregel en de [loginproblemen](networks.md#login-problems).
    - Frequentie en color code op de portofoon precies zoals op de hotspot, **timeslot 2**.
    - Is er een talkgroup gekoppeld? BrandMeister stuurt alleen wat je hebt aangevraagd: `tg 91` om te testen.
    - `txtest`: je portofoon hoort je roepnaam en TG 9 te tonen. Zo niet, dan zit het aan de RF-kant
      (frequentie, color code of de RX-lijst van de portofoon).

??? question "Het netwerk hoort mij niet"
    - Het log hoort `RF→Net` te tonen als je de PTT indrukt. Staat daar niets: de hotspot decodeert
      je portofoon niet. Controleer frequentie, color code, slot 2 en probeer een andere frequentie.
    - `RS FAILED` in het log: het signaal is zwak of zit naast de frequentie. Ga dichterbij staan of
      pas de RX-offset van de modem aan (*Modem Settings*).

??? question "De audio hapert of klinkt robotachtig"
    - `diag` → *Audio underruns* en *Latency*. Underruns met een hoge latentie of een zwak
      wifisignaal: ga dichter bij het access point staan of gebruik het energieprofiel `performance`.
    - Underruns met een goede verbinding: open dan een issue met `stats`.

??? question "Haperende audio van mijn portofoon, of een hoge BER"
    De modem zit waarschijnlijk iets naast de frequentie. Kalibreer hem: knopmenu, *Kalibreren*
    ([hoe](screens.md#calibrate)). Druk de PTT in, draai aan de knop tot de BER het laagst is, druk om
    op te slaan. Zonder scherm: `calib` toont de BER van de laatste verbinding, en
    `set rxoffset <Hz>` / `set txoffset <Hz>` passen de offsets direct aan; druk de PTT weer in en
    vergelijk.

??? question "Login geweigerd"
    Zie [loginproblemen](networks.md#login-problems). Het meest voorkomend: BrandMeister of TGIF met
    het wachtwoord van je account in plaats van het **hotspot**wachtwoord, en twee hotspots op
    hetzelfde ID zonder verschillende ESSID's.

??? question "Hij opent steeds MMDVM-Setup"
    Geen van de opgeslagen wifinetwerken antwoordde. `wifi scan` toont wat er binnen bereik is;
    `wifi list` wat er is opgeslagen. Hotspots van telefoons: zet *Maximaliseer compatibiliteit* aan
    (iPhone), alleen 2,4 GHz.

??? question "Het scherm is donker na een update"
    De firmware voor OLED-boards is op een TFT-board gezet. Installeer de build `tdisplay-s3` via
    de [installatiepagina](install.md).

??? question "Het scherm werd zwart terwijl de hotspot gewoon doorwerkte"
    Opgelost in v2026.12.07.3: de hotspot ververst het paneel nu om de paar seconden en na elke
    verbinding, en de eerste draai aan de knop na een minuut zonder aanraken herstart het paneel. Op
    een oudere versie: [update](update.md).

    Gebeurt het nog steeds: draai één keer aan de knop en wacht een seconde. Blijft het scherm zwart,
    [open dan een issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose)
    met de versie (onderaan de webpagina, of `version` op de console) en wat de hotspot op dat moment
    aan het doen was.

??? question "Het scherm staat op zijn kop"
    `set flip 1` op de console, of *Scherm 180° draaien* op het webdashboard.

??? question "Ik ben het webwachtwoord vergeten"
    Gebruik de console: daar kan alles ingesteld worden, zonder weblogin. Als laatste redmiddel druk
    je tijdens het opstartscherm drie keer op de knop en bevestig je met nog drie keer drukken:
    dit **wist alle instellingen** (terug naar admin / pi-star, geen wifi).

??? question "Terug naar de fabrieksfirmware"
    Als je met `tools/flash-app1.sh` hebt geïnstalleerd: `tools/slot.py app0`. Als je het apparaat
    hebt gewist: schrijf je back-up terug (`esptool write_flash 0 backup-16MB.bin`). Zonder back-up,
    zie het [archief met fabrieksfirmware](https://github.com/fernandofatech/esp32-mmdvm-tft-firmware-fabrica).

Noem bij het melden van een probleem de versie: die staat onderaan de menu's, in
*Menu → Credits*, onderaan de webpagina en in het antwoord op `version` op de console.
Voeg ook de uitvoer van `diag` toe.
Of voeg gewoon het [supportbestand](diagnostics.md) bij: daar staat dat allemaal in, met elk wachtwoord verwijderd.
