# Help and FAQ

## Where to ask

| You want to | Go to |
|---|---|
| Ask a question, share a tip | [Q&A in Discussions](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a) |
| Report something broken | [New issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose) |
| Suggest a feature | [Ideas](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/ideas) |
| Show your build | [Show and tell](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/show-and-tell) |
| Report a security problem | [Private advisory](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/security/advisories/new) |

Any language is welcome. Attaching the output of `diag` (USB console, or **Run diag** in the
[online installer](web-installer.md)) answers most questions at once.

For a bug report, attach the support file: **Information → System Status → Diagnostics → Download support file** (or `support` on the console). It holds the version, `diag`, `stats`, the settings and the recent log, with every password removed ([Diagnostics](diagnostics.md)).

## Frequently asked questions

??? question "Which DMR networks does it support?"
    BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX (FreeSTAR) and XLX
    reflectors: all of them speak the same Homebrew protocol. BrandMeister is the one tested on
    the air the most so far; reports from the other networks are very welcome. See [Networks](networks.md).

??? question "Is this the official firmware?"
    No. It is a community edition built on the work of PD2EMC & PD8JO, who are not responsible for
    it. Problems with this edition go to our issues, not to them.

??? question "How do I open the dashboard without knowing the IP address?"
    Push the knob → *Web page (QR code)* and point the phone camera at the screen. The address is
    also on the Status page (turn the knob) and at `http://<hostname>.local/`.

??? question "The screen is dark after switching on"
    Turn or push the knob: the screen may be off (menu → *Screen off*) or asleep (*Screen timeout*).
    Versions before the knob update could also stay dark after a cold start until the next power
    cycle: update the firmware. If the screen goes black while the hotspot keeps working, see
    [Troubleshooting](troubleshooting.md) (fixed in v2026.12.07.3).

??? question "How do I update the firmware?"
    From the hotspot itself, no computer needed: push the knob → *Firmware update*, or the web
    *Firmware* page, or `update install` on the console. See [Updating](update.md).

??? question "Can the web page be in my language?"
    Yes: English, Spanish, Portuguese, Italian, French, Japanese, Dutch and Simplified Chinese. Use the selector at the top
    right of every page; by default it follows the browser language.

??? question "How do I switch between my home Wi-Fi and my phone?"
    Save both (web *WiFi Config*, console `wifi add` or the installer). On the street the hotspot
    finds the one in reach by itself; to force one, push the knob → *Wi-Fi networks* and push the
    network.

??? question "Will it work with my radio?"
    Any DMR (Tier II) radio. Program a simplex channel with the hotspot's frequency, the same
    color code and **time slot 2**.

??? question "Simplex or duplex? Which time slot?"
    The supported hats are simplex (MMDVM_HS with one ADF7021), so the hotspot works on time slot 2.

??? question "What about D-Star, YSF, P25 and NXDN?"
    YSF (System Fusion), D-Star, P25 and NXDN work: choose one as the active mode on the screen, the
    web page or the console, and pick a reflector or talkgroup (see [YSF](networks.md#ysf-system-fusion),
    [D-Star](networks.md#d-star), [P25](networks.md#p25) and [NXDN](networks.md#nxdn)). One mode is
    active at a time and switching needs no restart.
    The network side of the four modes was tested; calls from a YSF, D-Star, P25 or NXDN radio have
    not been tested on the air yet, so reports are welcome.

??? question "How do I change talkgroups without the radio?"
    On the screen (TALKGROUPS page), on the web page, or with `tg 91` on the console. To drop
    everything: push the knob → *Disconnect TG (4000)*. See [Talkgroups](talkgroups.md).

??? question "I linked a talkgroup and it went quiet after a while"
    Dynamic talkgroups expire after some time without you transmitting on them (the network
    decides how long). Link it again, or make it static in the network's self-care page.

??? question "Can I go back to the factory firmware?"
    Yes: [online installer](web-installer.md) → *Factory firmware*. Or keep both installed and
    switch with `tools/slot.py` ([Install](install.md#3-keep-the-factory-firmware-dual-boot)).

??? question "Do I lose my settings when I update?"
    No, as long as you do not choose *Erase device*. The web update (*Firmware*) and
    `write_flash 0x10000 <board>-app.bin` keep them.

??? question "Can it use my phone's hotspot?"
    Yes: save it as one of the six Wi-Fi networks. On an iPhone turn on *Maximise Compatibility*
    (2.4 GHz). The hotspot tries the saved networks in order.

??? question "I have two hotspots on the same DMR ID"
    Give each one a different ESSID (`set essid 1`, `set essid 2`), otherwise the network drops one
    of them.

??? question "Which frequency should I use?"
    One allowed for hotspots by your country's band plan, away from repeater inputs and
    satellite segments. Ask your national society if unsure.

??? question "How long does the battery last?"
    It depends on the battery and use. The `balanced` profile (default) and a dimmer screen help;
    see [Power and battery](power.md).

??? question "Can I sell hotspots with this firmware?"
    Not without the written consent of PD2EMC & PD8JO: the license is non-commercial. See
    [Credits and license](credits.md).

Still stuck? See [Troubleshooting](troubleshooting.md) and [Diagnostics](diagnostics.md), then ask in
[Q&A](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/discussions/categories/q-a).
