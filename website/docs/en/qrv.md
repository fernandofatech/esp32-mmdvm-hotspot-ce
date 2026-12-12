---
title: QRV Hotspot for the Raspberry Pi
description: "QRV Hotspot: the sister project of the CE for those who already have a Raspberry Pi with an MMDVM hat. DMR, D-Star, YSF, P25, NXDN, M17, a radio-style web panel and cross-mode C4FM to DMR."
---

# QRV Hotspot for the Raspberry Pi

**Already have a Pi-Star or WPSD hotspot?** QRV is the sister project of the CE for the Raspberry Pi
with an MMDVM hat. Same community, same ideas, same seven languages, on the hardware you already
own. It installs next to Pi-Star / WPSD and one command switches back.

![QRV radio panel](../assets/qrv/panel.jpg){ loading=lazy }

[:material-download: Install QRV](https://fernandofatech.github.io/qrv-hotspot/install/){ .md-button .md-button--primary }
[:material-book-open-variant: Full documentation](https://fernandofatech.github.io/qrv-hotspot/){ .md-button }
[:material-github: Source code](https://github.com/fernandofatech/qrv-hotspot){ .md-button }

## CE or QRV?

| | ESP32 Hotspot CE | QRV Hotspot |
|---|---|---|
| Computer | ESP32-S3 (a few dollars) | Raspberry Pi (Zero 2 W or better) |
| Modem | MMDVM_HS simplex | MMDVM_HS hat simplex or duplex, MMDVM on USB |
| Screen | colour TFT with knob on the hotspot | web panel on phone/PC, optional OLED |
| Install | from the browser, 1 minute | one command over SSH |
| Modes | DMR, YSF, FCS, D-Star, P25, NXDN, M17 | DMR, D-Star, YSF/FCS, P25, NXDN, M17, POCSAG, APRS |
| Best for | a new pocket hotspot | giving new life to a Pi-Star / WPSD hotspot |

## How it works

QRV keeps the radio programs every MMDVM hotspot runs (MMDVM-Host and the G4KLX gateways), official
and unmodified, and replaces everything around them with one small program, `ce-pid`, and a web
panel.

```text
Your radio ⇄ MMDVM hat ⇄ MMDVM-Host ⇄ gateways ⇄ BrandMeister / reflectors
                          │            │
                          └── MQTT ────┴──► ce-pid ──► web panel, OLED
```

- **A radio on the screen.** LCD, keys, RX/TX/Wi-Fi/CPU meters, live map, VFO and MEM with a
  codeplug, a command line (`91`, `ysf brazil`, `dcs001 c`, `m17 m17-m17 c`) and keyboard shortcuts.
  One screen on a phone, a tablet or a computer.
- **Every mode of the modem**, each with a switch, and the networks already filled in.
- **M17**, with the modem firmware updated from the browser (MMDVM_HS 1.6), backup first.
- **Cross-mode C4FM ⇄ DMR** without a vocoder, like on the CE.
- **Callsign announcements** in DMR voice after each network call.
- **BrandMeister talkgroups** from the panel: schedule, one talkgroup at a time, idle drop.
- **Telegram**, browser alerts and Prometheus metrics.

## Install in three steps

1. Log in to the Pi over SSH (Pi-Star, WPSD or Raspberry Pi OS 32-bit).
2. Run:

    ```bash
    curl -fsSL https://github.com/fernandofatech/qrv-hotspot/releases/latest/download/install-qrv.sh | sudo bash
    sudo qrv on
    ```

3. Open `http://<ip-of-the-pi>/`, set a password and check the settings (QRV imports callsign, ID,
   frequency and network from Pi-Star / WPSD).

`sudo qrv off` puts the old image back exactly as it was.

<div class="grid" markdown>

![QRV on a phone](../assets/qrv/phone.jpg){ loading=lazy width=300 }

<div markdown>

## Open, for everyone

QRV is free software (GPL-2.0-or-later). Its own code was written from the public specifications,
with none from Pi-Star or WPSD. The radio programs are G4KLX's and the modem firmware is CA6JAU's,
and every release lists their exact commits.

Issues, translations and pull requests are welcome on
[GitHub](https://github.com/fernandofatech/qrv-hotspot).

</div>
</div>
