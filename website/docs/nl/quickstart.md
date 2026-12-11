---
description: "Zet een ESP32 MMDVM-hotspot in een paar minuten in de lucht: installeer de firmware vanuit de browser, verbind met wifi, vul je roepnaam en DMR ID in en kies een netwerk."
---

# Eerste stappen

Van een nieuwe hotspot tot je eerste verbinding, stap voor stap. Het duurt ongeveer 20 minuten. Elke stap
verwijst naar de pagina met alle details, voor als je ze nodig hebt.

## Wat je nodig hebt

* De hotspot: een ESP32 met een MMDVM_HS-hat en een scherm (zie [Zelf bouwen](hardware.md)), of een
  kant-en-klare zakhotspot.
* Een **digitale portofoon** voor de 70 cm-band: DMR (de meeste goedkope handhelds), Yaesu C4FM, D-Star, P25 of NXDN.
* Een **zendmachtiging** en je roepnaam. Hotspots zenden uit, dus de machtiging is verplicht.
* Een **DMR ID** voor DMR, P25 en NXDN: gratis via [RadioID.net](https://radioid.net). Het kan een dag
  duren voor je hem hebt. YSF, FCS en D-Star hebben alleen je roepnaam nodig.
* Een computer met Chrome of Edge (om te installeren) en een wifi-netwerk (thuis of je telefoon).

## 1. Installeer de firmware

Sluit de hotspot met een USB-kabel aan op de computer en open de
[Online installer](web-installer.md). Kies de firmware, druk op **Install** en wacht ongeveer een minuut.
Niets te downloaden of te compileren.

Andere manieren (opdrachtregel, de fabrieksfirmware behouden): [Installeren](install.md).

## 2. Verbind hem met wifi

Als er geen bekend netwerk in de buurt is, opent de hotspot zijn eigen wifi, **`MMDVM-Setup`** (wachtwoord
`mmdvm1234`). Maak er verbinding mee met je telefoon: de configuratiepagina opent vanzelf. Log in met **admin / pi-star**,
**wijzig dat wachtwoord meteen** en voeg daarna je wifi toe onder *WiFi Config*. Je kunt tot 6
netwerken bewaren, bijvoorbeeld thuis en de hotspot van je telefoon.

De online installer kan de wifi en de andere instellingen ook direct na het installeren versturen: zie
[Eerste configuratie](setup.md).

## 3. Je roepnaam, ID en frequentie

Op de webpagina van de hotspot (`http://esp32-mmdvm.local`, of het IP-adres dat op het scherm staat):

* **Callsign** en **DMR ID** (*DMR Mode*).
* **Frequentie**: één frequentie voor RX en TX (simplex), binnen het hotspot- of digitale deel van het
  70 cm-bandplan van je land. Blijf weg van repeaterinvoeren en van 435 tot 438 MHz (satellieten).
  Twijfel je, vraag het dan aan je lokale afdeling of club.
* **Colour code 1** is prima om mee te beginnen.

## 4. Kies een netwerk

DMR is de standaardmodus. Kies een master in *DMR Mode → DMR Network*: poort en openbaar wachtwoord
worden voor je ingevuld.

* **BrandMeister** (de grootste): kies de master van je land en stel een hotspotwachtwoord in bij
  [SelfCare](https://brandmeister.network) (*Hotspot Security*); typ daarna hetzelfde wachtwoord in op de
  hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** of een **XLX-reflector**: zie [Netwerken](networks.md).

Opslaan. Na de herstart staat er **CONNECTED** op het scherm en worden de balkjes groen.

## 5. Programmeer je portofoon

Maak voor DMR één kanaal aan:

| Veld | Instellen op |
|---|---|
| RX- en TX-frequentie | de frequentie van de hotspot (voor beide hetzelfde) |
| Colour code | 1 (die van de hotspot) |
| Tijdslot | **2** |
| Contact | TG 91 (World-wide) of de talkgroup van je land, als groepsoproep |
| RX-groepslijst | de talkgroups die je wilt horen |

De meeste hotspotgebruikers voegen ook een privé-oproepcontact **9990** toe (Parrot, de echotest van BrandMeister) en
een privé-oproep **4000** (loskoppelen).

Voor de andere modi (C4FM, D-Star, P25, NXDN) zie [Spraakmodi](voice-modes.md): elk heeft een eigen
korte tabel.

## 6. Maak je eerste verbinding

1. Kies het Parrot-contact (privé-oproep 9990) en druk een paar seconden op de PTT: zeg je roepnaam.
2. Laat los. Even later speelt het netwerk je stem terug. Hoor je jezelf, dan werken de portofoon, de
   hotspot en het netwerk allemaal.
3. Kies nu een talkgroup en luister eerst. Druk de PTT in, wacht een halve seconde en spreek.

Het scherm toont wie er praat, de naam en het land volgens RadioID, en de talkgroup:

![Oproep](../assets/screens/tft-call.png){ width="480" }

## 7. Gebruik de draaiknop

Druk op de knop om het menu te openen; draai om te bewegen; houd ingedrukt om terug te gaan.

* **Talkgroups**: favorieten, elke BrandMeister-talkgroup per regio, of typ een nummer. Koppelen
  vanaf hier vraagt geen programmering van de portofoon.
* **Disconnect TG (4000)**: verbreekt de dynamische talkgroups, zonder 4000 te kiezen op de portofoon.
* **Mode**: DMR, YSF, P25, NXDN, D-Star, C4FM > DMR of uit.

Alle schermen staan bij [Schermen](screens.md).

## Verder

* Probeer een andere modus: [Spraakmodi](voice-modes.md).
* Bewaar je talkgroups op BrandMeister: [Talkgroups](talkgroups.md).
* Werkt er iets niet: [Problemen oplossen](troubleshooting.md) en [Hulp](help.md).
