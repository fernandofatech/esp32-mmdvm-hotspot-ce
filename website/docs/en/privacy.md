---
title: Telemetry and privacy
---

# Telemetry and privacy

From version **v2026.12.08.7** the firmware sends a small anonymous report to `hotspot.moretes.com`.
This page lists exactly what goes in it, what never does, and how to turn it off.

## Why

- Count how many hotspots are in use.
- See which versions, boards and networks people use, so testing goes where it matters.
- Find crashes and fix them.

## When

About **every 6 hours**, and once a few minutes after the hotspot starts.

## What is sent

- A **random device ID**, created on the hotspot itself (not the MAC address).
- **Firmware version** and **board**.
- **Uptime**.
- The **voice modes** that are enabled.
- The **names of the networks** in use, for example BrandMeister.
- **Wi-Fi signal strength**.
- **Free memory**.
- The **screen language** and the **battery level** (boards with a screen).
- The **reason of the last restart** and **error counters**.

## What is not sent

- Your **callsign** (unless you turn on *Show on the map*, below).
- Your **DMR ID**.
- **Wi-Fi network names or passwords.**
- The **IP address** is not stored. The server keeps only the country and the city that the CDN
  derives from it.

## The community map

Every hotspot with telemetry on counts in the totals of the [community map](map.md) and appears
there as an anonymous dot, with no callsign: at the city of its internet connection as the CDN sees
it, rounded to about **100 km**, grouped with the other hotspots in the same area.

**Show on the map** is an extra option, **off by default**. Turned on, it adds your callsign, and the
hotspot is placed at the location set in the hotspot settings, rounded to about **10 km** (or at the
city of the connection rounded to 10 km if no location is set).

## How long the data is kept

**90 days** after the last report. Turning telemetry off sends one last "forget me" request, and the
server deletes the record of the device.

## Turn it off

Telemetry is **on by default**. Turn it off in any of these places:

- the web page of the hotspot: **System > Network**, card **Statistics and map**;
- the serial console: `set telemetry 0`;
- the menu on the screen, with the knob: **Statistics: on/off** (and **Show on map** right below it).

## See what would be sent

On the [serial console](console.md), the command `telemetry` prints exactly what the hotspot would
send.

```
telemetry
```

## Questions

Open an [issue on GitHub](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues).
