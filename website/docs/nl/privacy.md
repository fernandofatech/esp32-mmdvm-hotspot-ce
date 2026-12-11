---
title: Telemetrie en privacy
---

# Telemetrie en privacy

Vanaf versie **v2026.12.08.7** stuurt de firmware een klein anoniem rapport naar `hotspot.moretes.com`.
Deze pagina vertelt precies wat erin staat, wat er nooit in staat en hoe je het uitzet.

## Waarom

- Tellen hoeveel hotspots er in gebruik zijn.
- Zien welke versies, borden en netwerken mensen gebruiken, zodat het testen gebeurt waar het ertoe doet.
- Crashes vinden en oplossen.
- Tellen hoeveel installaties en updates elke versie had, om de groei van de community te volgen.

## Wanneer

Ongeveer **een minuut nadat de hotspot is opgestart** (direct nadat je de firmware installeert of bijwerkt), daarna
**elke 6 uur**.

## Wat er wordt verstuurd

- Een **willekeurige apparaat-ID**, aangemaakt op de hotspot zelf (niet het MAC-adres).
- **Firmwareversie** en **bord**.
- **Uptime**.
- De **voice modes** die aan staan.
- De **namen van de netwerken** in gebruik, bijvoorbeeld BrandMeister.
- **Wifi-signaalsterkte**.
- **Vrij geheugen**.
- De **schermtaal** en het **batterijniveau** (borden met een scherm).
- De **reden van de laatste herstart** en **foutentellers**.

## Wat er niet wordt verstuurd

- Je **roepnaam** (tenzij je hieronder *Op de kaart tonen* aanzet).
- Je **DMR ID**.
- **Namen of wachtwoorden van wifi-netwerken.**
- Het **IP-adres** wordt niet opgeslagen. De server bewaart alleen wat het CDN ervan afleidt: **land, provincie, stad**
  (met de coördinaten van het stadscentrum) en de internet**provider**. Niets daarvan leidt naar een persoon.

## De communitykaart

Elke hotspot met telemetrie aan telt mee in de totalen van de [communitykaart](map.md) en verschijnt daar
als anonieme stip, zonder roepnaam, in het centrum van de **stad** van zijn internetverbinding, samen
met de andere hotspots uit dezelfde stad. Een stad is veel te groot om te zien van wie de hotspot is; daarom
is voor dit niveau geen toestemming nodig. De lijsten tonen ook de meest gebruikte **steden** en **providers**.

**Op de kaart tonen** is een extra optie, **standaard uit**. Als je die aanzet, wordt je roepnaam toegevoegd en
wordt de hotspot geplaatst op de locatie uit de hotspotinstellingen, afgerond op ongeveer **10 km** (of in de
stad van de verbinding als er geen locatie is ingesteld).

## Installaties en updates

De server telt, als gewone getallen:

- **installaties**: de eerste keer dat een apparaat-ID opduikt;
- **updates**: wanneer een bekende ID terugkomt met een andere firmwareversie;
- per **versie**, **land**, **provider**, **bord** en **dag**.

Deze tellers bewaren geen ID, dus ze blijven staan nadat een apparaat is vergeten. Ze staan op de
[communitykaart](map.md).

## Waarom het standaard aan staat

De community van het project heeft afgesproken telemetrie **standaard aan** te leveren: het telt alleen getallen, identificeert
niemand en helpt bepalen wat er getest en gerepareerd moet worden. Iedereen kan het op elk moment uitzetten, zoals hieronder staat.

## Hoe lang de gegevens bewaard blijven

**90 dagen** na het laatste rapport. Als je telemetrie uitzet, wordt er een laatste "vergeet mij"-verzoek gestuurd en
verwijdert de server het record van het apparaat.

## Uitzetten

Telemetrie staat **standaard aan**. Zet het uit op een van deze plekken:

- de webpagina van de hotspot: **System > Network**, kaart **Statistics and map**;
- de seriële console: `set telemetry 0`;
- het menu op het scherm, met de draaiknop: **Statistics: on/off** (en **Show on map** er direct onder).

## Bekijk wat er verstuurd zou worden

Op de [seriële console](console.md) drukt het commando `telemetry` precies af wat de hotspot zou
versturen.

```
telemetry
```

## Vragen

Open een [issue op GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
