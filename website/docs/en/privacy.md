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
- Count how many installs and updates each version had, to follow how the community grows.

## When

About **a minute after the hotspot starts** (right after you install or update the firmware), then
**every 6 hours**.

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
- The **IP address** is not stored. The server keeps only what the CDN derives from it: **country, state, city**
  (with the coordinates of the city centre) and the internet **provider**. None of it leads to a person.

## The community map

Every hotspot with telemetry on counts in the totals of the [community map](map.md) and appears there
as an anonymous dot, with no callsign, at the centre of the **city** of its internet connection, grouped
with the other hotspots of the same city. A city is far too large to tell whose hotspot it is, which is
why this level needs no consent. The lists also show the most used **cities** and **providers**.

**Show on the map** is an extra option, **off by default**. Turned on, it adds your callsign, and the
hotspot is placed at the location set in the hotspot settings, rounded to about **10 km** (or at the
city of the connection if no location is set).

## Installs and updates

The server counts, as plain numbers:

- **installs**: the first time a device ID shows up;
- **updates**: when a known ID comes back with another firmware version;
- per **version**, **country**, **provider**, **board** and **day**.

These counters keep no ID, so they stay after a device is forgotten. They are shown on the
[community map](map.md).

## Why it is on by default

The project community agreed to ship telemetry **on by default**: it only counts numbers, identifies
nobody and helps decide what to test and fix. Anyone can turn it off at any time, as shown below.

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
