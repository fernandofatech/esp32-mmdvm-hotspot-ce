# First setup

The hotspot needs four things: a Wi-Fi network, your callsign and DMR ID, a frequency, and a DMR
network with its password. Choose the way you like best.

=== "Phone (setup network)"

    1. With no known Wi-Fi in reach, the hotspot opens its own network **`MMDVM-Setup`**
       (password `mmdvm1234`).
    2. Join it with your phone: the setup page opens by itself (or go to `http://192.168.4.1`).
    3. Log in with **admin / pi-star** and change that password at once
       (*Administration*).
    4. Add your Wi-Fi under *WiFi Config*: up to 6 networks, for example home and your phone's
       hotspot. The hotspot tries them in order (slot 0 first) and opens `MMDVM-Setup` again only
       when none of them answers.

=== "Computer (USB console)"

    Open any serial terminal at **115200 baud** (Arduino Serial Monitor, `screen`, PuTTY,
    `tools/console.py`) and type:

    ```text
    wifi add "Home WiFi" homepassword
    wifi add "My Phone" phonepassword
    set callsign N0CALL
    set id 1234567
    set essid 1
    set rx 433050000
    set tx 433050000
    set cc 1
    set server 2001.master.brandmeister.network
    set password your-hotspot-password
    reboot
    ```

    Nothing secret is ever printed back: `get password` only says whether one is set.

=== "Web interface"

    Once the hotspot is on your Wi-Fi, open `http://esp32-mmdvm.local` (or its IP address,
    shown on the screen) and go to *Hotspot Config* and *DMR Mode*.

## The settings, one by one

| Setting | What to enter |
|---|---|
| Callsign | Your licensed callsign |
| DMR ID | Your 7-digit ID from [radioid.net](https://radioid.net) |
| ESSID | `0` for none, or `1`–`99`: the network sees `ID × 100 + ESSID` (9 digits). Use a different ESSID for every hotspot you own. |
| RX / TX frequency | In Hz, e.g. `433050000`. A simplex hotspot uses the same value for both. Use a hotspot frequency allowed in your country and away from repeater inputs and satellites. |
| Color code | Usually `1`. Must match the channel on your radio. |
| Server | A master of your network: see [Networks](networks.md) |
| Password | BrandMeister and TGIF: your personal **hotspot password** from their self-care page. Other networks: the public password, filled in for you on the web page. |

## The radio

Program a channel on your radio with: the same frequency (simplex), the same color code,
**time slot 2**, and a contact for the talkgroup you want (for example TG 91, worldwide). Add a
private-call contact **4000** if you want to drop talkgroups from the radio as well. With this
edition you can also do that from the hotspot: see [Talkgroups](talkgroups.md).

## The screen is upside down

Commercial cases mount the display both ways. Turn it from the knob menu
(*Rotate screen*), with `set flip 1` on the console or *Rotate screen 180°* on the web dashboard. It changes at once and stays after a reboot.

## Screen language and version

Until you choose a language (knob menu → *Language*, or `set lang` on the console), the screen
uses the language of the browser you used for the first setup. The version of the firmware shows
in large type every time the hotspot starts; see [Updating](update.md#which-version-do-i-have) for
the other places to find it.
