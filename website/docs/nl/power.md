# Voeding en accu

De hotspot gaat lang mee op zijn accu als hij niet hard hoeft te werken. Drie profielen:

| Profiel | CPU | Wifi | Gebruik het als |
|---|---|---|---|
| `performance` | altijd 240 MHz | slaapt nooit | Aan de lader, laagste latentie |
| `balanced` (standaard) | 240 MHz als hij bezig is, 80 MHz in rust | lichte modemslaap | Dagelijks gebruik |
| `saver` | als balanced | diepe slaap in rust | Lange dagen op de accu. De eerste pakketten van een verbinding kunnen te laat komen: in onze tests had de netwerkaudio meer gaten |

*Bezig* betekent een verbinding via de portofoon of uit het netwerk, iemand die de webpagina of de
console gebruikt, of een update. Na 20 seconden zonder dat alles is de hotspot *in rust*.

Wijzig het met `power saver` op de console. `status` toont het profiel, de CPU-klok en of de hotspot
in rust is.

## Accu { #battery }

De pagina *Systeem* toont de spanning, de lading en, na ongeveer 10 minuten op de accu, een schatting
van de resterende tijd (*~3h20 left*). De console heeft het ook: `status` → `battery.remaining_min`.

- **Accubesparing** (knopmenu, standaard aan): op de accu wordt de helderheid *hoog* teruggezet naar
  *middel*; hij gaat terug naar hoog zodra je de kabel insteekt.
- **Waarschuwingen** bij 15 % en 5 %: een melding op het scherm, een regel in het log en, als MQTT aan
  staat, een event.

### Kalibratie { #calibration }

De lading wordt afgeleid uit de celspanning, en elk exemplaar meet die net iets anders: de ADC van de
ESP32 en de spanningsdeler hebben toleranties. Een net opgeladen exemplaar kan *86 %* aangeven. Elk
exemplaar bewaart daarom één correctiefactor, en er zijn drie manieren om die te krijgen:

- **Vanzelf:** na 3 uur of langer aan USB is de lading compleet. Als je de kabel lostrekt, wacht de
  hotspot 2 minuten, middelt een minuut aan metingen en neemt die als vol. Dat doet hij na elke lange
  laadbeurt en hij middelt met de vorige waarde, zodat hij de cel volgt terwijl die ouder wordt.
- **Accu is vol:** om het nu te doen laad je hem vol, trek je USB eruit en kies je *Accu is vol
  (kalibreren)* in het knopmenu, de knop op de webpagina *Systeem*, of `set batcal full` op de
  [console](console.md). Het duurt ongeveer 3 minuten; laat USB eruit.
- **Met een multimeter (het nauwkeurigst):** meet op de accu de cel en typ `set batcal 4.07` (jouw
  meting) op de console. De automatische kalibratie overschrijft die nooit.

Metingen terwijl de hotspot zendt, worden overgeslagen: de spanning zakt onder de hogere stroom, en
de lading viel vroeger bij elke verbinding een paar % terug. `get batcal`, de pagina *Systeem* en
`status` → `battery.cal` / `battery.cal_src` tonen de factor en waar die vandaan komt.
`set batcal default` (of *Terug naar standaard* op de webpagina) gaat terug naar geen correctie. De
factor wordt bij de hardware-instellingen bewaard (NVS `hwcal`, net als bij de originele firmware),
dus een fabrieksreset laat hem staan.

### Lege accu { #empty-battery }

Als de cel op de accu 20 seconden lang 3,30 V (0 %) haalt, toont de hotspot "Leeg, uitschakelen", zet het in het log, stuurt `battery_shutdown` via MQTT en gaat in diepe slaap, met de modem in reset. De cel helemaal leeg laten lopen zou alleen eindigen in een lus van herstarts. Om hem terug te halen sluit je USB aan en druk je op een van beide knoppen.

Zonder cel (een kaal board aan USB) toont de hotspot **USB** en geeft hij geen accuwaarschuwingen. Aan een computerpoort wordt USB door de poort zelf herkend, dus een volle cel aan een computer toont altijd USB. Aan een netlader beslist nog steeds de spanning.

## Langer op de accu { #more-battery }

- Scherm: knopmenu → *Helderheid* (hoog, middel, laag; wordt bewaard), *Accubesparing*, *Scherm uit* (draai of druk op de knop om het te wekken) of *Schermtime-out* (ook op het webdashboard).
- Diensten die je niet gebruikt (MQTT, DAPNET, Telegram, WireGuard): laat ze uit.
- RF-vermogen: de laagste waarde waarmee je portofoon nog bereikt wordt, is ruim genoeg voor een zakhotspot.
