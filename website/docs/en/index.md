---
title: ESP32 MMDVM Hotspot CE
hide:
  - navigation
  - toc
---

<div class="ce-hero" markdown>

<div class="ce-hero__text" markdown>

<p class="ce-hero__eyebrow">Community firmware for amateur radio hotspots</p>

# ESP32 MMDVM Hotspot CE

<p class="ce-hero__pitch">A DMR, YSF, D-Star, P25 and NXDN hotspot on an ESP32-S3 with a small screen and a knob. It works with every Homebrew DMR network and installs from your browser.</p>

[:material-usb-flash-drive: Install in the browser](web-installer.md){ .md-button .md-button--primary }
[:material-rocket-launch: Quick start](quickstart.md){ .md-button }

<ul class="ce-chips"><li>DMR</li><li>YSF</li><li>FCS</li><li>D-Star</li><li>M17</li><li>P25</li><li>NXDN</li><li>C4FM &gt; DMR</li></ul>

<p class="ce-hero__more" markdown>Other ways: [Install](install.md) · [First setup](setup.md) · [Changelog](changelog.md)</p>

</div>

<div class="ce-hero__media">
<div class="ce-device"><img src="../assets/screens/tft-call.png" alt="The hotspot screen during a DMR call: callsign, name, city, talkgroup and a map" width="320" height="170"></div>
</div>

</div>

A DMR, YSF, D-Star, P25 and NXDN hotspot that fits in a pocket: an ESP32 with an MMDVM_HS hat (ADF7021), Wi-Fi, a battery and a
1.9" screen. This **community edition** builds on the
[ESP32 MMDVM Hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot) by **PD2EMC & PD8JO** and adds
support for every Homebrew DMR network, talkgroup control from the hotspot itself, better network
audio and much deeper diagnostics.

## What you get

<div class="grid cards ce-features" markdown>

-   :material-access-point-network:{ .lg .middle } **Every Homebrew DMR network**

    ---

    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX and XLX, with the right port, password and options for each one, and a fallback master.

    [:octicons-arrow-right-24: Networks](networks.md)

-   :material-radio-handheld:{ .lg .middle } **YSF and FCS, D-Star, M17, P25, NXDN**

    ---

    One voice mode at a time next to DMR, switched from the knob, the web page or the console with no restart: YSF reflectors and FCS rooms, D-Star (DCS, XLX, XRF), M17, P25 and NXDN.

    [:octicons-arrow-right-24: Voice modes](voice-modes.md)

-   :material-transit-connection-variant:{ .lg .middle } **C4FM radio on DMR talkgroups**

    ---

    C4FM > DMR cross mode, like YSF2DMR on a Pi-Star: a Yaesu radio in DN talks on one DMR talkgroup through the DMR login of the hotspot. The voice bits are moved, not decoded.

    [:octicons-arrow-right-24: Cross mode](crossmode.md)

-   :material-knob:{ .lg .middle } **Menus on the screen, with the knob**

    ---

    Talkgroups, link the station you hear, Wi-Fi networks, Today, Radio setup, QR code of the web page, brightness and more.

    [:octicons-arrow-right-24: Screens](screens.md)

-   :material-cloud-download:{ .lg .middle } **Online updates, stable or beta**

    ---

    The hotspot installs the latest release by itself, from the knob or the web page, and keeps your settings. Pick the stable or the beta channel, or go back to an earlier version.

    [:octicons-arrow-right-24: Updating](update.md)

-   :material-translate:{ .lg .middle } **Web page in seven languages**

    ---

    Web interface and docs in English, Spanish, Portuguese, Italian, French, Japanese and Dutch.

    [:octicons-arrow-right-24: Web interface](screens.md)

-   :material-console:{ .lg .middle } **Serial console**

    ---

    Set up Wi-Fi, callsign, frequencies and network over USB, without the web interface. `diag` and `stats` show what is going on.

    [:octicons-arrow-right-24: Console](console.md)

-   :material-chip:{ .lg .middle } **CE Pocket, open hardware**

    ---

    An open hotspot board made by this community: ESP32-S3, MMDVM_HS modem, 1.9" screen, knob, battery and USB-C on one board of 84 x 40 mm. Still a prototype.

    [:octicons-arrow-right-24: CE Pocket](pocket.md)

</div>

!!! tip "New in v2026.12.08.1, requested by users"
    FCS rooms, XLX reflectors on DMR and a C4FM radio on DMR talkgroups (C4FM > DMR). New guides: [First steps](quickstart.md) from zero to the first call, and [Voice modes](voice-modes.md) with the radio programming for DMR, C4FM, D-Star, P25 and NXDN. See the [Changelog](changelog.md).


## Already on the air

This is not a project on paper. The ready-made pocket hotspot sold out on AliExpress, but many hams who bought it now run this firmware every day, in Brazil, in Europe, in the United States, in India and elsewhere, and others build their own from parts or with the open boards of this project.

| | |
|---|---|
| ![A pocket hotspot running the Community Edition on BrandMeister](assets/uso/uso-mao.jpg) | ![The same hotspot on its printed stand, transmitting a call](assets/uso/uso-mesa.jpg) |
| A pocket hotspot running the Community Edition on BrandMeister | The same hotspot on its printed stand, transmitting a call (the caller's details are blurred) |

Bahia K9 (PY6MCD) uses the pocket hotspot with this firmware every day. His videos:

<div style="display:flex;gap:12px;flex-wrap:wrap"><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="assets/uso/bahia-DgvMBGiK17c.jpg" style="width:100%;border-radius:8px"><source src="assets/uso/bahia-DgvMBGiK17c.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">On the motorcycle, on the road</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="assets/uso/bahia-Dgu53ZMKkiJ.jpg" style="width:100%;border-radius:8px"><source src="assets/uso/bahia-Dgu53ZMKkiJ.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">At home, calls from around the world</figcaption></figure><figure style="margin:0;flex:1 1 180px;max-width:240px"><video controls playsinline preload="none" poster="assets/uso/bahia-Dgq2TM8OKRO.jpg" style="width:100%;border-radius:8px"><source src="assets/uso/bahia-Dgq2TM8OKRO.mp4" type="video/mp4"></video><figcaption style="font-size:.8em">Menu and echo test with the radio</figcaption></figure></div>

<small>Videos by Bahia K9. More on his Instagram: [on the motorcycle, on the road](https://www.instagram.com/reel/DgvMBGiK17c/), [at home, calls from around the world](https://www.instagram.com/reel/Dgu53ZMKkiJ/), [menu and echo test with the radio](https://www.instagram.com/reel/Dgq2TM8OKRO/).</small>

## How it works

<div class="ce-steps" markdown>

<div class="ce-step" markdown>
<span class="ce-step__n">1</span>

**Install from the browser**

Plug the hotspot into a computer with a USB cable, open the [online installer](web-installer.md) in Chrome or Edge and push Install. It takes about a minute.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">2</span>

**Join your Wi-Fi**

The installer asks for your Wi-Fi. Or join the `MMDVM-Setup` network with your phone and add your network there.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">3</span>

**Callsign, ID and network**

On the web page of the hotspot, set your callsign, DMR ID and frequency, then pick a network. Port and password are filled in for you.

</div>

<div class="ce-step" markdown>
<span class="ce-step__n">4</span>

**Program the radio and talk**

One channel on the hotspot frequency, colour code 1, time slot 2. Call the Parrot (9990) to hear yourself.

</div>

</div>

## Video tutorial

<video controls preload="none" poster="assets/video/tutorial-poster-en.jpg" style="width:100%;max-width:960px;border-radius:8px" src="assets/video/tutorial-en.mp4"></video>

Narrated in English, with captions. Also in Spanish, Portuguese, Italian, French and Japanese.

The new features, and one short video per feature: [Videos](videos.md).

## And also

<div class="grid cards" markdown>

-   :material-broadcast: **BM LIVE and BrandMeister Manager**

    The talkgroups active right now on BrandMeister, push to link. Static talkgroups on BrandMeister
    and TGIF from the hotspot, with your own API key (requested by users).

-   :material-swap-horizontal: **Talkgroups without the radio**

    Link and drop talkgroups from the hotspot: favourites and the whole BrandMeister list on the
    screen, type a talkgroup with the knob, private call mode, the list by country on the web page,
    and "one talkgroup at a time".

-   :material-waveform: **Clean network audio**

    Voice frames go to the radio at the modem's own pace, and only one network stream at a time:
    no more choppy, robotic speech.

-   :material-stethoscope: **Diagnostics**

    Ping time to the master, the reason for every refused login, audio underruns, Wi-Fi quality,
    memory: on the serial console with `diag` and `stats`.
    Network jitter test with a plain verdict, and a support file with every password removed
    (requested by users).

-   :material-battery-charging: **Battery friendly**

    The CPU slows down and Wi-Fi sleeps while nothing happens.

-   :material-image-edit: **Your own boot screen**

    Your callsign or a picture when the hotspot starts, set from the web page (requested by users).

-   :material-folder-account: **Profiles**

    Up to 5 profiles with the network and radio settings of each place, loaded from the knob without
    a restart (requested by users).

-   :material-tune-vertical: **Calibration and remote commands**

    Tune the modem by the BER of your radio on the knob, and control the hotspot with private calls
    from your radio (requested by users).

-   :material-account-voice: **Live Caller and APRS-IS**

    A full-screen page of who is talking, for a tablet or a phone, and your position on the APRS map
    over the internet (requested by users).

</div>

## Supported hardware

| Board | Display | Build |
|---|---|---|
| Commercial pocket hotspot (LilyGO **T-Display-S3** inside, MMDVM_HS_Hat, battery) | 1.9" ST7789 TFT 320×170 | `tdisplay-s3` |
| ETH-Elite ESP32-S3 + JumboSPOT (MMDVM_HS) | 0.96" SSD1306 OLED | `eth-elite` |
| [CE Pocket](pocket.md) (open board made by this community, **prototype**) | 1.9" ST7789 TFT 320×170 | `tdisplay-s3` |

!!! note "In memory of PU4BLA"
    This edition is dedicated to Gustavo, PU4BLA (Silent Key, 2024), whose YouTube videos taught a generation of Brazilian hams to build MMDVM hotspots and use DMR. [Read the tribute](in-memory.md).

!!! info "Not the official version"
    This edition is maintained by the community (main contributor: PU2TQF). All credit for the
    original software goes to PD2EMC & PD8JO. Report problems with this edition in
    [our issues](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues), not to the original authors.

<div class="ce-community" markdown>

<div class="ce-community__text" markdown>
<p class="ce-community__title">Made with the community</p>

Bug reports, tests on other networks, translations and photos of other boards all help. Most of the new features came from requests by users.

</div>

<div class="ce-community__links" markdown>

[:fontawesome-brands-github: Report a problem](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose){ .md-button }
[:material-source-pull: Pull requests](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/pulls){ .md-button }
[:material-hand-heart: How to contribute](contributing.md){ .md-button }
[:material-map-marker-radius: Community map](map.md){ .md-button }

</div>

</div>

## License

Free for licensed radio amateurs, for non-commercial use. **No commercial use** (selling devices
with this firmware, charging for installation or support) without the written consent of PD2EMC
and PD8JO. See [Credits and license](credits.md).
