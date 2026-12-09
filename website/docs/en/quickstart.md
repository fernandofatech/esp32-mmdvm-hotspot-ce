---
description: "Put an ESP32 MMDVM hotspot on the air in a few minutes: install the firmware from the browser, connect to Wi-Fi, enter your callsign and DMR ID and pick a network."
---

# First steps

From a new hotspot to your first call, step by step. It takes about 20 minutes. Every step links to the
page with all the details, in case you need them.

## What you need

* The hotspot: an ESP32 with an MMDVM_HS hat and a screen (see [Build your own](hardware.md)), or a
  ready-made pocket hotspot.
* A **digital radio** on the 70 cm band: DMR (most cheap handhelds), Yaesu C4FM, D-Star, P25 or NXDN.
* An **amateur radio licence** and your callsign. Hotspots transmit, so the licence is required.
* A **DMR ID** for DMR, P25 and NXDN: free from [RadioID.net](https://radioid.net). It can take a day to
  arrive. YSF, FCS and D-Star only need your callsign.
* A computer with Chrome or Edge (to install), and a Wi-Fi network (home or your phone).

## 1. Install the firmware

Plug the hotspot into the computer with a USB cable and open the
[Online installer](web-installer.md). Choose the firmware, push **Install** and wait about a minute.
Nothing to download or compile.

Other ways (command line, keep the factory firmware): [Install](install.md).

## 2. Connect it to Wi-Fi

With no known network in reach, the hotspot opens its own Wi-Fi, **`MMDVM-Setup`** (password
`mmdvm1234`). Join it with your phone: the setup page opens by itself. Log in with **admin / pi-star**,
**change that password at once**, then add your Wi-Fi under *WiFi Config*. You can keep up to 6
networks, for example home and your phone's hotspot.

The online installer can also send the Wi-Fi and the other settings right after installing: see
[First setup](setup.md).

## 3. Your callsign, ID and frequency

On the web page of the hotspot (`http://esp32-mmdvm.local`, or the IP address shown on the screen):

* **Callsign** and **DMR ID** (*DMR Mode*).
* **Frequency**: one frequency for RX and TX (simplex), inside the hotspot or digital part of the 70 cm
  band plan of your country. Stay away from repeater inputs and from 435 to 438 MHz (satellites).
  Ask your local club when in doubt.
* **Colour code 1** is fine to start.

## 4. Choose a network

DMR is the default mode. Pick a master in *DMR Mode → DMR Network*: port and public password are
filled in for you.

* **BrandMeister** (the biggest): choose the master of your country and set a hotspot password in
  [SelfCare](https://brandmeister.network) (*Hotspot Security*), then type the same password on the
  hotspot.
* **TGIF, FreeDMR, ADN, DMR+, SystemX** or an **XLX reflector**: see [Networks](networks.md).

Save. After the restart the screen says **CONNECTED** and the bars turn green.

## 5. Program your radio

For DMR, make one channel:

| Field | Set to |
|---|---|
| RX and TX frequency | the hotspot frequency (the same for both) |
| Colour code | 1 (the one of the hotspot) |
| Time slot | **2** |
| Contact | TG 91 (World-wide) or your country's talkgroup, as a group call |
| Receive group list | the talkgroups you want to hear |

Most hotspot users also add a private call contact **9990** (Parrot, the echo test of BrandMeister) and
a private call **4000** (disconnect).

For the other modes (C4FM, D-Star, P25, NXDN) see [Voice modes](voice-modes.md): each one has its own
short table.

## 6. Make your first call

1. Select the Parrot contact (private call 9990) and key up for a few seconds: say your callsign.
2. Release. A moment later the network plays your voice back. If you hear yourself, the radio, the
   hotspot and the network all work.
3. Now select a talkgroup and listen first. Key up, wait half a second and talk.

The screen shows who is talking, the name and country from RadioID, and the talkgroup:

![Call](../assets/screens/tft-call.png){ width="480" }

## 7. Use the knob

Push the knob to open the menu; turn to move; hold to go back.

* **Talkgroups**: favourites, every BrandMeister talkgroup by region, or type a number. Linking from
  here needs no radio programming.
* **Disconnect TG (4000)**: drops the dynamic talkgroups, without dialling 4000 on the radio.
* **Mode**: DMR, YSF, P25, NXDN, D-Star, C4FM > DMR or off.

All the screens are in [Screens](screens.md).

## Next

* Try another mode: [Voice modes](voice-modes.md).
* Keep your talkgroups on BrandMeister: [Talkgroups](talkgroups.md).
* Something does not work: [Troubleshooting](troubleshooting.md) and [Help](help.md).
