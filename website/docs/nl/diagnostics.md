# Diagnose

## `diag`: de snelle controle

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` markeert iets waar je even naar moet kijken. Per regel:

| Regel | Waar je op let |
|---|---|
| Wi-Fi | Signaal: beter dan −60 dBm is goed, onder −72 dBm kun je gaten in de audio verwachten |
| DNS | Of de naam van de master wordt opgelost. Een fout hier ligt aan je internet of DNS, niet aan het netwerk |
| Network | Loginstatus, en de stap en ouderdom van de laatste weigering (zie [Netwerken](networks.md#login-problems)) |
| Latency | Pingtijd naar de master. Boven 250 ms is het netwerk ver weg of is het internet druk |
| Audio | *Underruns*: de modem had midden in een verbinding geen spraakframes meer (haperende audio). *Dropped*: onze wachtrij liep over. *Overlapping*: een tweede stroom kwam binnen terwijl er een speelde en werd genegeerd |
| Modem | De firmwareversie van de MMDVM_HS. "no answer" betekent dat de hat niet met de ESP32 praat |
| Memory | Laagste hoeveelheid vrij intern RAM sinds het opstarten. Onder 20 KB begint er van alles mis te gaan |
| Security | Pakketten van andere adressen dan de master werden genegeerd |

## `stats`: de tellers

`stats` geeft JSON met alles sinds het opstarten:

| Veld | Betekenis |
|---|---|
| `server`, `master_ip`, `connected_s` | Waar, welk adres, hoelang verbonden |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Loginhistorie |
| `dns_failures` | Mislukte naamopzoekingen van de master |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive en round-triptijd |
| `rx_packets`, `tx_packets`, `tx_errors` | Pakketten van en naar de master |
| `foreign_packets` | Pakketten van andere adressen (genegeerd) |
| `net_calls`, `net_frames` | Verbindingen en spraakframes ontvangen van het netwerk |
| `net_queue_drops`, `net_contention` | Frames verloren door een volle wachtrij, overlappende stromen genegeerd |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Audiogaten op de portofoon, statusantwoorden van de modem die nooit kwamen, grootte van de modemwachtrij |

## Logs

- Console: `log on` voor de live log, `logs 100` voor de laatste regels.
- Webpagina: *Serial Monitor*.
- MQTT: elke verbinding en gebeurtenis wordt gepubliceerd als MQTT is ingesteld.

## Netwerk-jittertest

!!! tip "Op verzoek van gebruikers"
    Is je internet goed genoeg voor DMR? De hotspot pingt de DMR-master 30 seconden lang eens per
    seconde en antwoordt in gewone taal.

Start hem op de webpagina (**Information → System Status**, kaart **Diagnostics**, *Run jitter test*)
of met `jitter` op de seriële console: na ongeveer 30 seconden volgt het resultaat, en
`jitter result` laat het later nog eens zien.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Oordeel | Wanneer |
|---|---|
| Good for voice | Minder dan 2 % verloren, gemiddeld onder 200 ms en jitter onder 40 ms |
| May sound robotic | Tot 10 % verloren, gemiddeld tot 400 ms of jitter tot 100 ms |
| Bad | Slechter dan dat, of helemaal geen antwoord |

*Jitter* is hoeveel de round-trip verandert van de ene ping naar de volgende. De hotspot buffert een beetje
audio, dus een stabiele verbinding is belangrijker dan een snelle. Voer de test uit terwijl niemand praat. Er is
een verbinding met een Homebrew-master voor nodig (niet op een ESP-NOW-relay).

## Supportbestand

!!! tip "Op verzoek van gebruikers"
    Eén bestand met alles wat nodig is om je te helpen, veilig om te delen.

**Information → System Status → Diagnostics → Download support file** downloadt
`support-<callsign>-<version>-<date>.txt` met de versie, het board, de uptime en de reden van de reset, de
uitvoer van `status`, `diag` en `stats`, de laatste jittertest, de APRS-status, elke instelling en de
recente log. Elk wachtwoord, elke sleutel en elk token (wifi, web, DMR, MQTT, Telegram, DAPNET, WireGuard, OTA)
wordt vervangen door *(set, redacted)*: op naampatroon en via een vaste lijst, zodat ook een later toegevoegde
instelling wordt afgedekt. Het bestand bevat wel je roepnaam, DMR ID, wifi-netwerknamen, locatie en IP-adressen:
lees het voordat je het openbaar plaatst en haal weg wat je liever niet deelt. `support` op de console
geeft dezelfde tekst.

## Een probleem melden

Voeg de uitvoer van `status`, `diag` en `stats` toe, en `logs 100` van rond het moment dat het
gebeurde, aan de [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
Er staan geen wachtwoorden in. Haal je IP-adressen weg als je dat liever hebt.
De makkelijkste manier: voeg het hierboven beschreven [supportbestand](diagnostics.md) toe, daar staat dit allemaal in.
