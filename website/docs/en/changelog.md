# Changelog

Version numbers follow the original firmware date (`YYYYMMDD`); this edition's releases are tagged
`vYYYY.MM.DD` on GitHub.

## Community Edition, v2026.12.29.1 (December 2026): clear Chinese, fairer pager queue, more free memory

- **New:** Simplified Chinese on the screen uses a 12×12 font, much easier to read (asked by [#75](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/75)). More texts reviewed by [@snjesus](https://github.com/snjesus).
- **New:** pages you send yourself go before the ones from DAPNET, and a newer DAPNET time replaces the old one still waiting. From the original firmware, by PD2EMC.
- **Improved:** clock, LED, DAPNET, Telegram and mesh discovery run from the large extra memory (PSRAM), which leaves more internal memory for Wi-Fi and the web pages. The LED task was almost out of memory. By PD2EMC.
- **Improved:** with two mesh coordinators nearby the hotspot stays with one, and changes only when that one goes silent. By PD2EMC.
- **Changed:** DMR > C4FM fills in the radio fields a Yaesu expects, like YSF2DMR does. Aimed at the callsign on the radio's display ([#76](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/76)); not yet confirmed on a Yaesu.

## Community Edition, v2026.12.28.3 (December 2026): the knob turns with any preset

- **Fixed:** on the T-Display-S3 pocket hotspot, choosing the preset *LilyGO T-Display-S3 + JumboSPOT* in the setup turned the knob off: it clicked but did not turn, and the *Hardware* page said *Rotary encoder: none*. It works again after the update, with nothing to configure. Reported by llbxl.

## Community Edition, v2026.12.28.2 (December 2026): everything in Chinese

- **New:** the screen speaks Simplified Chinese (menu, **Language**, or `set lang zh` on the console). The web pages have it since the previous version.
- **New:** this site and the whole manual in Simplified Chinese. The home page opens in your browser's language on the first visit; English when we do not have yours.

## Community Edition, v2026.12.28.1 (December 2026): restart loop fixed, web pages in Chinese

- **New:** web pages in Simplified Chinese: choose **ZH** in the language menu. Translated by BD4TWO.
- **Fixed:** the hotspot could restart, sometimes boot after boot, when the network came up or changed while a name was being looked up. Reported by M7GLB.
- **Fixed:** after switching itself off with an empty battery, a hotspot with a screen could wake up dark and without modem until power was cut. By PD2EMC.
- **Fixed:** in lists with more than 200 entries the knob jumped ten rows per click. One click is one row again; turn it fast to jump ten. By PD2EMC.
- **Fixed:** Manitoba, Alberta and British Columbia no longer change their clocks. **If you live there, choose your time zone again on the Network page.** By PD2EMC.

## Community Edition, v2026.12.27.2 (December 2026): pager fixes, no more web hang on USB

- **Fixed:** the web page could hang when you sent a page (POCSAG) while the hotspot was plugged into a computer and nothing was reading the USB port.
- **Fixed:** long pages were cut. A page now uses as many blocks as it needs, up to 80 characters; before, some pager numbers had room for only 2.
- **Fixed:** numeric pages could show extra zeros at the end. `U`, `*`, `(` and `)` can now be sent too.
- **Fixed:** the pager number (RIC) goes from 1 to 2097151, and the page now says so. It suggested the 7-digit DMR ID, a number no pager can have. **If you used your DMR ID, enter the number set in your pager.**
- **Fixed:** after a page, the active mode gets its own levels and hang time back. They stayed at the defaults until the next mode change.
- **Fixed:** a page waits for a call to end in every mode: 3 s after a network call, 10 s after your radio. On a talkgroup that never pauses it goes out in the first short pause after 60 s. Idea by PD2EMC.
- **Fixed:** DAPNET notices a connection that died silently and connects again, and a line break in a message no longer breaks the message list.
- **Fixed:** with the setup network on, an unknown address opened over your home network was sent to 192.168.4.1.
- **Changed:** UniversalMesh updated to the version the original firmware uses. It works with hotspots on the previous one.

## Community Edition, v2026.12.27.1 (December 2026): modem at power-on, static talkgroups on simplex

- **Fixed:** on the commercial 1.9" TFT board the screen could say NO MODEM after a power-on. GPIO 15 is both the modem wakeup line and the screen power line, and it floated while the modem was reset. The lines now start before the reset, the configuration is sent only after the modem answers (12 s at most), and a modem that is still silent after 4 s is reset once more. The screen says STARTING meanwhile. Found and fixed by PD2EMC.
- **Fixed:** static talkgroups on a simplex hotspot on BrandMeister. They only carry traffic on slot 0, so the DMR page offers **TS0** first and marks a static on TS1/TS2 as not used, and the knob menu uses TS0. If yours is on TS2, remove it and add it on TS0. Found by PD2EMC.
- **Fixed:** lists (reflectors, talkgroups, servers) could be downloaded in the middle of a call instead of waiting for a quiet radio, because of a timer error.
- **Fixed:** the UniversalMesh task has twice the memory (8 KB), after a crash seen in the original firmware, and waits up to 20 s for Wi-Fi. By PD2EMC.

## Community Edition, v2026.12.22.2 (December 2026): modem found at boot on battery

- **Fixed:** on a battery-powered hotspot the modem was sometimes not recognised at boot (version "Unknown"), mostly when Wi-Fi connected right away. The five version requests to the modem never ran because of a wrong condition, so detection hung on a single try. They run now, Wi-Fi starts only after the modem has finished starting (about 4 s, 10 s at most), and a modem that answers without giving its version is started again a few times. As requested by users (#63).

## Community Edition, v2026.12.22.1 (December 2026): Chinese pagers on POCSAG

- **New:** **Chinese pager encoding (YD/T 1053)** option in the POCSAG configuration card, off by default. When on, every alphanumeric page the hotspot transmits (DAPNET, test message, `/api/send-pocsag`) follows the Chinese pager standard: ASCII runs get SI (0x0F) in front, Chinese runs get SO (0x0E) plus GB2312 with the high bit removed, and `?` replaces anything GB2312 does not have. Messages already encoded (starting with 0x0E or 0x0F) are sent unchanged. Requested and checked on a real pager by BD4TWO (#60).

## Community Edition, v2026.12.20.1 (December 2026): sound in the player, listen in VLC, setup picks the mode

- **New:** the web player has a **Sound** menu: *Flat*, *Radio voice* (300 to 3000 Hz, less hum and hiss), *Clear* (a little more presence, good with earbuds) and *Custom*, four sliders of ±12 dB (Low, Mid, Presence, High) kept in the browser. Under the caller a **waterfall** of 0 to 4 kHz shows what you hear; click it for bars or off. The caller shows as "now playing" on the lock screen, in the notification area and on a car or headset display. By PD2EMC, brought over from the original firmware.
- **New:** **listen in VLC** with `tools/hotspot-listen` (Node.js 18 or newer, nothing to install): it plays the hotspot as a WAV stream at `http://localhost:8000/`, with the caller as the title. In this edition it logs in with the web login and the browser stays logged in. By PD2EMC.
- **New:** the setup asks for **your radio** (DMR, Yaesu C4FM, NXDN, P25, D-Star, M17) and **where you want to talk** (DMR talkgroups or a reflector) and makes that the active mode, cross modes included; pairs that need a vocoder are greyed out. Before, setup always left DMR on BrandMeister. The BrandMeister Edition stays DMR only. By PD2EMC.
- **Improved:** the **Modes** card of the home page shows the active mode with its state on top and the other modes as buttons grouped by radio; the Active mode list is grouped the same way. By PD2EMC.
- **Improved:** a lost DMR network packet is a short pause in the web player, as on the radio, instead of a skip. By PD2EMC.
- **Changed:** UniversalMesh by PD8JO is now **v2.0.0-beta.5**, fetched at build time instead of the old v1 copy. The mesh uses PSRAM and the hotspot registers with its callsign. v1 and v2 do not share one mesh: update every hotspot and receiver of a relay. Port from upstream (PD2EMC).

## Community Edition, v2026.12.18.2 (December 2026): three more cross modes, talk from the player

- **New:** talk from the web player in **M17**. Linked to a reflector, the player shows *Hold to talk*: the browser records your microphone, encodes Codec 2 and the hotspot sends it to the reflector as a call from your callsign, over the network only (nothing on RF). Hold the button, tap to start and stop, the space bar, or the play/pause button of your headset. Browsers open the microphone only on secure pages, so use HTTPS (a reverse proxy) or allow the address in Chrome. The hotspot itself cannot pair a Bluetooth headset (the ESP32-S3 has no Classic Bluetooth); pair it with the phone. DMR waits for the encoder permission. See [Voice modes](voice-modes.md#talk).
- **Fixed:** on boards without the OLED (T-Display-S3 and the other TFT boards) the restart after a firmware update from the web page crashed first (reset reason panic, core dump). The new firmware was already installed; now the restart is clean. Sent to the original firmware too.
- **New:** three cross modes by PD2EMC, brought over from the original firmware: **DMR to YSF** (a DMR radio on a YSF reflector), **NXDN to DMR** (an NXDN radio on a DMR talkgroup) and **DMR to NXDN** (a DMR radio on an NXDN reflector). Like C4FM to DMR they move the AMBE+2 voice bits without a vocoder. Their memory comes from PSRAM when the mode starts the first time. Not in the BrandMeister Edition; not tested on the air in this edition yet. See [Cross mode](crossmode.md).
- **New:** the web menu has a **Cross Modes** submenu with the four cross modes (C4FM to DMR moved there from *Modes*). The dashboard, the screen and the console know the new modes; the screen's mode list scrolls when it is longer than the screen. Port from upstream (PD2EMC).
- **Improved:** the C4FM to DMR page shows *Standby* while the mode is off, what is happening now, and the whole BrandMeister talkgroup list with a *Use* button. Its buffers now live in PSRAM too, and the web player hears both directions. Port from upstream (PD2EMC).
- **Improved:** on a busy frequency the reflector lists could stay at "Loading..." for minutes, because a download waited for 5 s of quiet radio. On boards with PSRAM a download that waited 60 s now runs during the call (memory is still checked). Idea from upstream (PD2EMC).
- **Improved:** the web server's routes are kept in PSRAM, which leaves more internal memory for Wi-Fi and the network audio. Port from upstream (PD2EMC).

## Community Edition, v2026.12.18.1 (December 2026): DMR, YSF DN and NXDN in the web player

- **New:** the web player now plays **DMR**, **YSF normal mode (DN)** and **NXDN** too, so all seven voice modes of the hotspot can be heard in the browser. DMR works from your radio and from the network; encrypted calls are left out. YSF DN and NXDN voice is re-packed as DMR frames on the hotspot (this edition's C4FM to DMR and NXDN code), so one decoder plays all three. By PD2EMC, brought over from the original firmware.
- **New:** the AMBE+2 decoder is **dmr-vocoder** by Junqiang Shi VA3BPF (OpenDMR), used with his written permission for amateur radio, which covers this Community Edition too. Commercial use of his part, also hardware sold with this firmware on it, needs his separate permission; no patent rights are granted (AMBE+2 is DVSI technology). Thank you, Junqiang! Details on the License page and in THIRD_PARTY_NOTICES.md.
- **Improved:** a browser or hotspot that still holds an older decoder (GitHub's cache can serve the old file for hours after a release) skips it and replaces the hotspot's copy with the complete one. The decoder is now about 200 KB. Port from upstream (PD2EMC).

## Community Edition, v2026.12.16.1 (December 2026): web player, P25/NXDN calls in one piece, Hoseline link

- **New:** web player. The 🔊 button in the top bar opens a small window that plays the call going through the hotspot, right in the browser: **M17**, **P25**, **D-Star** and **YSF wide mode (VW)**. The hotspot only hands over the coded voice; the browser decodes it (WebAssembly) about half a second behind. Auto volume evens out soft and loud stations. The decoder (about 170 KB) is kept on the hotspot after the first use; until then it comes from GitHub. DMR and YSF DN (AMBE+2) have no sound yet. By PD2EMC, brought over from the original firmware.
- **Fixed:** P25 and NXDN calls from a reflector were cut into pieces. The network watchdog compared an older time with the time of the packet just read, the difference wrapped around and the call "timed out" after almost every packet. The same pattern was in C4FM to DMR, fixed too. Also radio calls in every mode no longer time out by mistake. Found and fixed by PD2EMC.
- **Fixed:** choosing a saved network on the screen while the hotspot was in setup mode could restart it (the screen's network search and the connect used the Wi-Fi at the same time). Port from upstream (PD2EMC).
- **New:** the Live page shows **Listen on Hoseline** during a BrandMeister group call (TG 91 and up): it opens BrandMeister's Hoseline for that talkgroup. Idea by PD2EMC.
- **Improved:** the home page and the browser tab show which hotspot it is: callsign, ESSID and Location (for example `PU2TQF (02) - Shack`) instead of the host name, which was the same on every hotspot. Port from upstream (PD2EMC).

## Community Edition, v2026.12.13.3 (December 2026): talkgroup names, SD card format, no restart on reconnect

- **Fixed:** the hotspot could restart (reset reason "panic") while it reconnected to the DMR network, when the clock sync was looking up its server at the same moment. The Arduino name lookup cleared the DNS cache from the DMR task without the network stack's lock; the firmware now resolves names in a way that is safe from any task. Found in a core dump of the CE hotspot.
- **Fixed:** the end of a network call could be cut: TX STOP went to the modem while it still had voice queued. It now waits until the modem has played its queue out (5 s at most). The TX stall reset also works when the modem takes nothing from the very start of a call. Port from upstream (PD2EMC).
- **New:** the call list on the home page shows the BrandMeister name of the talkgroup next to its number (full name on hover). Port from upstream (PD2EMC).
- **New:** the callsign in the ON AIR box and in the call list opens its QRZ.com page. Port from upstream (PD2EMC).
- **New:** System > SD Card can format the card as FAT32, also a card the hotspot cannot read (Raspberry Pi or exFAT card). You type FORMAT to confirm; everything on the card is erased. Port from upstream (PD2EMC).

## Community Edition, v2026.12.12.1 (December 2026): steady for hours on busy talkgroups

- **Fixed:** after a long stretch of traffic the modem could keep "transmitting" with no audio and no name until a mode switch. As in MMDVMHost, the modem now goes idle between calls (3 s after a network call, 10 s after one from your radio), so its radio chip is set up again for every call. Should it still stop taking audio, the hotspot notices within 3 s and resets the modem by itself (`[MODEM] TX stalled` in the log). Reported by PD2EMC.
- **Improved:** 2000 callers remembered (was 100), kept in PSRAM instead of the internal memory the Wi-Fi needs. On a busy talkgroup regular callers are looked up once, not again in the middle of their call. Port from upstream (PD2EMC).
- **Improved:** server list downloads wait until the radio has been quiet for 5 s and enough memory is free, so a download never takes the memory the network audio needs. Port from upstream (PD2EMC).
- **Fixed:** the anonymous ping never went out on the T-Display-S3: it waited for 24 KB of free internal memory, more than that board has during normal use. It now uses the same rule as the downloads.
- **New:** when the DMR network stops answering while Wi-Fi still says connected, the hotspot pings the router. No answer: Wi-Fi connects again, and after two tries without result the hotspot restarts (never in the first 10 minutes, and only after the network worked on this boot, so an internet outage does not cause restarts). Port from upstream (PD2EMC).
- **Fixed (CE Lite, CE Max):** every USB upload erased part of the saved settings, because the boot selector was written inside them. `tools/slot.py` now reads where it belongs from the device. Reported by PD2EMC.
- **Fixed:** the modem underrun counter (`stats`) counted one per call after the last frame; it now counts only real gaps in the audio.

## Community Edition, v2026.12.11.16 (December 2026): DMR server list always up to date

- **New:** the DMR page's server list now comes from pistar.uk `DMR_Hosts.txt`, about 340 masters: BrandMeister, TGIF, FreeDMR, ADN, SystemX, DMR+ and other Homebrew, grouped by network. It is kept on the hotspot and refreshed every 7 days, so new servers show up without a new firmware. Without internet the built-in list of 58 masters is used. The setup wizard lists only BrandMeister and TGIF. Port from upstream (PD2EMC).

## Community Edition, v2026.12.11.15 (December 2026): CE recognisable on BrandMeister

- **New:** in the BrandMeister device list the *Hardware* column shows `ESP32_Hotspot_CE (MMDVM)`, so the CE stands apart from the original firmware.

## Community Edition, v2026.12.11.14 (December 2026): real version on BrandMeister

- **Fixed:** the BrandMeister device list (*Firmware* column) showed `20261206_ESP32_BETA` for every CE hotspot, a constant from upstream. It now shows the installed version, for example `20261211_ESP32_CE_13` (BrandMeister Edition: `_CE_BM_`), so you can see who has updated. The version has to start with the date, or BrandMeister refuses the configuration.

## Community Edition, v2026.12.11.13 (December 2026): packet loss column

- **New:** a *Loss* column in the call list for network calls: how many voice packets did not arrive, as MMDVMHost, also in the log when the call ends. RF call BER is now measured from the AMBE errors of every burst, the same as network calls and as what goes to the network. Port from upstream (PD2EMC).

## Community Edition, v2026.12.11.12 (December 2026): modem steady on long calls, self only and BER

- **Fixed:** the MMDVM_HS modem leaves DMR mode after 2 s without a GET_STATUS. The CE only asked during network audio, so long radio calls and idle time hit the watchdog: DMR LED flickering and frames lost mid-call. The hotspot now asks every 250 ms, as MMDVMHost. Port from upstream (PD2EMC), reported by BI7JTA.
- **Fixed:** v2026.12.11.10 and v2026.12.11.11 did not show in *Update firmware*. The version list was the first 12 from GitHub, which orders tags as text, so .9 came before .10. The list is now ordered by publication date.
- **New:** *Only my DMR ID (self only)* on the DMR page (or `set self 1` on the console), as MMDVMHost SelfOnly: only calls from your own ID go from the radio to the network; other radios stay local and show as rejected. Off by default. Port from upstream (PD2EMC).
- **New:** the BER of your voice goes to the network (DMRD byte 53, AMBE bit errors of each burst, as MMDVMHost), and network calls show a BER too, in the call list and the log. Port from upstream (PD2EMC), which uses the CE's AMBE layout.

## Community Edition, v2026.12.11.11 (December 2026): switching networks on the web page applies at once

- **Fixed:** saving the DMR network on the web page only stored it, and the next reconnect went back to the old server. Switching from BrandMeister to TGIF kept you on BrandMeister. Saving now logs out of the old server and into the new one right away, without a restart. Same for `reconnect` on the console.
- **Improved:** when the network refuses the hotspot password, the screen shows *WRONG PASSWORD* in red instead of *connecting...* forever. Most common case: the BrandMeister password on TGIF; each network has its own.

## Community Edition, v2026.12.11.10 (December 2026): network audio without dropouts, and Talker Alias

- **Fixed:** in network calls the audio could drop out and come back while the call stayed up on the radio. The modem switches its transmitter off when its queue runs empty, so one late packet dropped the carrier. Now, as in MMDVMHost, every call starts with a 360 ms cushion, lost packets become silence and a pause without packets keeps the transmitter up for up to 1.4 s. Port from upstream (PD2EMC).
- **New:** *Send name as Talker Alias* (DMR mode, talkgroups card, or `set ta 1` on the console) sends the caller's callsign and name to radios that show Talker Alias, such as AnyTone. Off by default, as in MMDVMHost, and it stops by itself when the caller sends their own alias. Port from upstream (PD2EMC).
- On BrandMeister the hotspot shows as *ESP32_Hotspot (MMDVM)* in the Hardware column. Port from upstream (PD2EMC).
- **Improved:** the *Profiles* card shows the network that will be saved and says that the name does not choose the network. If the name mentions another network (say "TGIF" while BrandMeister is in use), it asks before saving. That was why some profiles "did not switch".

## Community Edition, v2026.12.11.9 (December 2026): easier way back to the complete firmware

- **Improved:** on the BrandMeister Edition, the web page (*System → Firmware*) says this is the DMR-on-BrandMeister-only version and has the button *Install the Community Edition (complete)*, which installs the newest complete version in one go, settings kept. Before, it showed "Community Edition" on the version line even on the BrandMeister Edition.
- **Improved:** in the [web installer](web-installer.md), the Community Edition is shown as the complete, recommended firmware and the BrandMeister Edition as the reduced one, so nobody picks the wrong one by accident.
- The anonymous ping now carries the edition (complete or BrandMeister), so we know how many devices run each.

## Community Edition, v2026.12.11.8 (December 2026): room for new features, steadier online update

- **Fixed:** after many mode changes or hours of traffic, the update check could fail with "Release list unavailable (site -1, GitHub -1)" until a restart. The calls heard (callsign, name, city, country) no longer take small pieces of the internal memory that HTTPS needs, and a check without an answer is tried again before it gives up.
- **Improved:** the firmware is about 300 KB smaller with the same features, so the T-Display-S3 has room for what comes next. Existing hotspots keep their partitions and update online as usual.
- **New:** console command `heap` shows how the internal memory is split, for bug reports.

## Community Edition, v2026.12.11.7 (December 2026): network audio on strict radios

- **Fixed:** voice bursts from the network now reach the radio with mobile station (MS) sync, as MMDVMHost does. Strict radios such as the TYT MD380 ignored repeater (BS) sync on a simplex channel and played no network audio.
- **Fixed:** the hotspot reads every waiting network packet on each pass instead of one, so the UDP queue can't overflow when the task stalls for a moment.
- Fixes from the original firmware by PD2EMC (Einstein), following the report by BI7JTA (upstream issue #22).

## Community Edition, v2026.12.11.6 (December 2026): SMS and GPS over DMR, transmit time limit

- **New:** [SMS and GPS from a DMR radio](talkgroups.md#sms-gps) pass through the hotspot: data preambles, data headers and data blocks go to the network and come back to the radio, as on Pi-Star. BrandMeister SMS (try `help` to 262993) and GPS to APRS (aprs.fi) work through the hotspot now. The screen shows *SMS / data*, `stats` and `diag` count the data calls.
- **New:** [transmit time limit](talkgroups.md#tot): a transmission from the radio longer than 180 s (changeable, 0 = off) stops going to the network until PTT is released, in every mode. Web page *Settings → Modem Settings*, console `set tot`, shown in `status`.
- Data calls need testing on the air; reports are welcome in [Help](help.md).

## Community Edition, v2026.12.11.5 (December 2026): M17

- **New:** [M17](m17.md), the open digital voice mode, through the M17 reflectors (mrefd): the reflector list from pistar.uk or a host typed by hand, modules A to Z, link and unlink from the radio's destination, an echo test and a parrot test without a radio, automatic relinking. On the screen, the web page (*Modes → M17 Mode*) and the console (`m17`). Community Edition only. Tested with a reflector and the parrot round trip; reports from M17 radio owners are welcome.
- **Fixed:** *C4FM > DMR* no longer sets the modem's M17 enable bit when it switches modes.
- **Improved:** the web app icons take 18 KB less flash, with the same look.
- **Fixed:** after a mode change the main screen no longer shows the last call of the previous mode under the new mode's header.
- **Credits:** the about screen names PD2EMC (Einstein).

## Community Edition, v2026.12.11.4 (December 2026): battery calibration fix

- **Fixed:** *Battery is full (calibrate)* stalled at 62 s while the hotspot was transmitting (the readings only count with the transmitter off). Now new network calls wait for that minute of readings, and the screen says when it is waiting for the transmitter. The automatic calibration after a charge never interrupts the radio.

## Community Edition, v2026.12.11.3 (December 2026): switch editions from the hotspot

- **New:** on the pocket hotspot with a screen, *Update firmware* has an **Edition** row under the channel: push it to choose the BrandMeister Edition (or, from the BrandMeister Edition, the Community Edition), pick a version and the hotspot restarts into it. Settings stay. Also on the web page (Firmware, *Edition*) and in the console (`update edition bm|ce`).

## Community Edition, v2026.12.11.2 (December 2026): Dutch, the BrandMeister anniversary intro

- **New:** Dutch (Nederlands) on the screen, the web page and this site: seven languages now.
- **New:** the [BrandMeister Edition](bm-edition.md) starts with an anniversary intro: 12 years of BrandMeister, the network around the world and a BrandMeister fact. An unofficial community tribute.
- **Improved:** a long menu label waits 2 s before it scrolls, scrolls a bit slower, and starts again from the beginning when you come back to it.
- **Fixed:** the BrandMeister Edition no longer shows a YSF chip on the status screen.

## Community Edition, v2026.12.11.1 (December 2026): bigger letters in the menu and Wi-Fi, BrandMeister Edition

- **Improved:** the menu, the Wi-Fi pages and the update page use the large font, readable in the sun and without glasses. Four rows per page; a long label is cut with ".." and scrolls slowly when you select it, so nothing is lost.
- **New:** [BrandMeister Edition](bm-edition.md), the simplest and lightest build: DMR on BrandMeister only, with Wi-Fi, web page, online update and every service. Choose it in the [online installer](web-installer.md) (TFT pocket hotspot).
- **Improved:** before the empty-battery sleep the button pins get their pull-ups, so a board with an unwired button can't wake at once.

## Community Edition, v2026.12.11 (December 2026): battery shutdown, USB from the port, restart reason

- **New:** with the cell empty (3.30 V for 20 s on battery) the hotspot shuts down cleanly into deep sleep, modem held in reset, instead of running into a loop of restarts. A button wakes it.
- **Improved:** on a computer, USB is detected by the port itself, so a full cell on a computer port is never taken for battery. A board with no cell shows USB and gives no battery warnings.
- **New:** the log says why the hotspot last restarted ("brownout", "task watchdog"...), also in `status` as `reset`, and records free memory every 30 minutes.
- Ideas from Meshtastic's power code.

## Community Edition, v2026.12.10.2 (December 2026): battery held during any transmission

- **Improved:** the battery reading is now held while the modem is on the air in any mode, including POCSAG pages and the CW ID, and for 3 s after. Before, only voice calls coming from the network were left out. The calibration takes 30 readings outside transmissions. Same rule as the original firmware, so both read the battery the same way.

## Community Edition, v2026.12.10.1 (December 2026): one battery calibration, together with the original firmware

- **Improved:** the battery calibration now uses the same model and storage as the original firmware (one correction factor in NVS `hwcal`), so a unit keeps it when it moves between the two. Three ways to get it: by itself after a long charge, **Battery is full** (knob menu, web *System* page, `set batcal full`), or a multimeter reading (`set batcal 4.07`), which the automatic one never overrides. The web page, the console and `status` show where it came from.
- **Improved:** readings taken while transmitting are left out, so the charge no longer drops a few % on every call.
- `/api/battery-cal` works as in the original firmware, plus `action=measured&volts=`. Details in [Power and battery](power.md).

## Community Edition, v2026.12.10 (December 2026): battery calibration

- **Fixed:** a fully charged hotspot could show *86 %*. Each unit now learns its own 100 % after a long charge (3 h or more on USB, measured 2 minutes after unplugging), and `set batcal <volts>` in the console corrects the ADC with a multimeter reading. Details in [Power and battery](power.md).

## Community Edition, v2026.12.09.7 (December 2026): map by city, installs and updates

- **Improved:** on the [community map](map.md) an anonymous hotspot appears at the centre of the city of its internet connection, and the lists show the most used cities and internet providers. The IP address is still never stored. Owners who turn on *Show on the map* still appear with their callsign at about 10 km.
- **New:** the map shows how many **installs** and **updates** the firmware has had, by version, by country and by day. These are only counters and say nothing about who.
- **Fixed:** the anonymous report could never go out on a hotspot that had been on for hours, because it waited for 60 KB of free internal memory without saying so. It now goes out about a minute after the hotspot starts, while memory is still free, and the `telemetry` command shows when it is waiting for memory.
- Telemetry stays **on by default**, as agreed with the community. Details in [Telemetry and privacy](privacy.md).

## Community Edition, v2026.12.09.6 (December 2026): CE Max, 4" touch screen

- **New:** [CE Max](ce-max.md), a desk hotspot with no board to order at all: YD-ESP32-S3 N16R8, a 4" SPI screen (480 x 320, ST7796S) with XPT2046 touch and the MMDVM_HS modem, wired with jumpers in a 3D printed case. The interface is shown scaled up on top, with a touch bar below: `<`, `OK`, `>` and `MENU`. In the installer: **CE Max (4" touch)**. Still a design: nobody has built one yet.
- **New:** console commands `touch`, `set touchcal` and `get touchcal` to calibrate the touch screen (CE Max only).
- **New:** the [CE Lite](ce-lite.md) has its own page, a 3D printed case that stands on the desk and a narrated video.
- **Improved:** on the *Live* page the map is sharper when it zooms into a country. The detailed map is fetched by the viewer's browser after the embedded map is on screen; offline, the usual map stays. `?lowres` turns it off.

## Community Edition, v2026.12.09.5 (December 2026): CE Lite, the cheapest build

- **New:** the [CE Lite](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/tree/main/hardware/ce-lite) board, 98 x 74 mm and through hole only, that takes three ready-made modules: an ESP32-S3 DevKit N16R8, an MMDVM_HS modem and a 1.9" SPI screen (the same glass as the T-Display-S3). About US$ 24 to 45 per hotspot. Still a design: no board has been made yet.
- **New:** `ce-lite` firmware with the screen on SPI and 6 MB app slots from the start. Listed in the installer as **CE Lite**.

## Community Edition, v2026.12.09.4 (December 2026): borders and the country lit up on the screen

- **New:** the small map on the device screen now shows the country borders, as a darker shade of the land (no black line, so small countries do not vanish).
- **New:** on the screen, the country of the station on the air lights up: orange from the network, green from the radio, and dimmer once the call has ended. When the country is lit the dot becomes a small white point so it does not cover it. Countries smaller than a screen pixel keep the usual orange dot.
- Cost: 1.7 KB more firmware and no extra battery use; the screen only redraws when the call changes.

## Community Edition, v2026.12.09.3 (December 2026): borders and the country lit up on Live

- **Improved:** the zoom on a call now shows the whole country of the station on the air (the US with Alaska, all of Russia, Canada up to the north). Small far-away pieces such as Hawaii are left out, so the map does not zoom out too far.
- **Improved:** the map on the *Live* page now draws the border of every country. Before it was only the land outline, and neighbours (in Europe above all) became one blob. Thanks for the tip, Einstein.
- **New:** during a call, the country of the station on the air lights up in the call colour (orange from the network, green from the radio).
- **Fixed:** with `?view=card` (the OBS card) the page filled the browser console with errors from the hidden map.

## Community Edition, v2026.12.09.2 (December 2026): flags on Windows, Live button

- **Fixed:** on Windows flags showed as two letters ("US", "ID"), because the system has no colour flags. The page notices it by itself and draws the flags with the Twemoji font (flags only, 78 KB, downloaded once from jsDelivr and kept by the browser). Without internet the letters stay.
- **Improved:** *Live* is now a red button on the right of the bar, next to the language. Before, it sat under *Home* and broke the menu.

## Community Edition, v2026.12.09.1 (December 2026): Live page with a world map

**Live**

- **New:** the [Live](screens.md#live) page (`/live`) now has a world map. An animated line leaves the caller's country and reaches your station along the shortest path over the globe, and the map zooms in on both ends. The idea came from the original project (PD2EMC and PD8JO) and was rebuilt here to be lighter.
- Dots on the map for the last stations heard, today's calls and minutes in the top bar, the approximate distance of each call, each station's transmission time in the list, an optional beep when a call starts, and *Live* in the menu.
- For live streams: `?view=card` shows only the card (browser source in OBS), `?bg=clear` makes the background transparent, `?view=map` drops the list and `?hideme` drops your position.
- Your position is shown only as the locator square (4 characters), never the coordinates from the settings.
- Light on the hotspot: map and script stay in the browser cache (about 15 KB), the JSON is built at most every 0.7 s for all screens together, and the page stops polling while the tab is hidden.

## Community Edition, v2026.12.09 (December 2026): memory

- **Fixed:** the settings memory (NVS) filled up and new settings were no longer saved. The Wi-Fi driver kept its own copy of the network, and old keys no longer used stayed there. Both are cleaned at boot.
- **Fixed:** with the hotspot on for hours the internal memory ran out, and the web page and the update check failed. Memory requests above 128 bytes now go to PSRAM.
- The fix was also sent to the original project.

## Community Edition, v2026.12.08.7 (December 2026): new site, community map, anonymous statistics

**Site**

- **New, at the request of users:** the documentation moved to [hotspot.moretes.com](https://hotspot.moretes.com/) with a new layout: tabs by subject (Get started, Use it, Hardware, Reference, Community), a new home page and a bar that shows the latest version. The GitHub Pages address keeps working.
- **New:** the [community map](map.md): how many hotspots are on the air, in which countries, with which versions, boards, modes and networks.

**Statistics**

- **New:** about every 6 hours the hotspot sends an anonymous report: a random ID made on the hotspot, version, board, voice mode, network name, Wi-Fi signal, free memory, restart reason and error counters. No callsign, DMR ID, Wi-Fi names, passwords or IP addresses are kept. It feeds the map and shows where to work next (crashes, networks that fail, versions still in use).
- On by default, off with one switch: knob menu *Statistics*, web page *System > Network*, card *Statistics and map*, or `set telemetry 0` on the console. Turning it off deletes the record on the server. The screen tells you once, after the update.
- **Show on map** (off by default) adds your callsign to the map, at the location of the settings rounded to about 10 km.
- `telemetry` on the console prints exactly what is sent. Everything is described in [Telemetry and privacy](privacy.md).

## Community Edition, v2026.12.08.6 (December 2026): forget a saved network from the knob, phone hotspots

**Wi-Fi**

- **New, requested by users:** forget a saved network on the hotspot itself. Pushing a network on the list opens *Connect*, *Forget this network* and *Back*; forgetting takes a second push and erases the name and password. See [Screens](screens.md#wi-fi-networks).
- **Fixed:** joining a phone hotspot, an iPhone above all, failed because the hotspot gave up after 15 s. It now waits 30 s on a new network and up to 45 s once it has joined and only the IP address is missing.
- When it does not connect, the screen says why: password refused, network not found (5 GHz?), no IP or no answer. Before it always said *check the password*. The log keeps the failure code.
- An open network (no password) on the list takes two pushes, so one push too many does not put the hotspot on somebody's open network. A push right as the list appears is ignored.

## Community Edition, v2026.12.08.2 (December 2026): stable and beta channels, rollback

**Updates**

- **Fixed:** *Download failed (HTTP -5)* on the online update. A hotspot that had been on the air for a while had too little internal memory left for HTTPS. The update now restarts first and downloads right after starting, then restarts into the new version.
- **New:** update channels. **Stable** (default) gets tested versions; **beta** gets test versions first. Betas are tagged `-beta` and published as pre-releases, so older firmware keeps getting only stable versions.
- **New:** choose and install any published version, older ones too (rollback), on the knob, the web page, the console (`update list`, `update install <version>`) and the online installer (*Version*). See [Updating](update.md).
- `diag` shows how full the settings memory (NVS) is.

## Community Edition, v2026.12.08.1 (December 2026): FCS, XLX on DMR, C4FM > DMR

**New networks**

- **New, at the request of users:** FCS rooms in YSF mode, next to the YSF reflectors. About 1400 named rooms from the xreflector.net list, by server or by number (`00450` = FCS004-50), favourite rooms, on the screen (*YSF reflectors → FCS rooms*), the web page (*YSF Mode → FCS rooms*) and the console (`ysf fcs`). Linking and the room list were tested on live rooms. See [FCS rooms](networks.md#fcs-rooms).
- **New, at the request of users:** XLX reflectors as a DMR network: pick the reflector from a list of about 900 (number, country, startup module) and the module A to Z, no address to look up. The radio talks on TG 6, time slot 2; private calls 4001 to 4026 change the module. Your BrandMeister (or other) master stays saved and comes back with `xlx off`. Login and module link were tested on a live reflector. See [XLX reflectors](networks.md#xlx).
- **New, at the request of users:** C4FM > DMR cross mode, like YSF2DMR on a Pi-Star: a Yaesu radio in DN talks on one DMR talkgroup through the DMR login of the hotspot, with no vocoder and no loss of quality (the voice bits are moved, not decoded). DMR to C4FM was tested on the air on TG 91; a real Yaesu radio talking to DMR is still to be tested. See [C4FM radio on DMR talkgroups](crossmode.md).

**Guides**

- New [First steps](quickstart.md): from a new hotspot to the first call, step by step.
- New [Voice modes](voice-modes.md): one short section per mode with the radio programming and the screens.
- Screenshots of every new screen in English and Portuguese.

**Fixes**

- The *Mode* page fits seven modes above the help line, and the switching message no longer lands on the list.
- Long screen titles (for example in Portuguese) use the small font instead of being cut.
- The accented capital I (Í) no longer merges with its accent on the screen.
- List counters (FCS rooms, XLX reflectors) moved to the title, away from the help line.
- C4FM > DMR: a pause of up to 3 s in the network audio no longer cuts a call in two, as for DMR, P25 and NXDN.
- The screen no longer flashes white when you turn the knob after a pause (reported by a user): the panel is no longer reset then, and when it must be reset the backlight stays off until the picture is back.

## Community Edition, v2026.12.07.4 (December 2026): DMR, YSF, D-Star, P25 and NXDN

**New voice modes**

- **New, at the request of users:** the hotspot also speaks YSF (System Fusion), D-Star, P25 and NXDN. One voice mode is active at a time: DMR, YSF, D-Star, P25 or NXDN, switched from the knob (*Menu → Mode*), the web page or the console (`mode ysf`) with no restart; the choice is saved. The dashboard has an active mode selector, and the dashboard and recent calls show the mode of each call. See [Networks](networks.md#ysf-system-fusion).
- YSF reflectors: favourites, by country, by name or by number on the screen; search, filter, favourites or your own host on the web page; `ysf` on the console.
- D-Star: link DCS, XLX and XRF reflectors and modules from the screen, the web page or the console (`dstar link XLX123 B`). From the radio, the UR field links (`XLX123BL`), unlinks (`       U`), tells which reflector is linked (`       I`) and runs an echo test (`       E`); the hotspot answers with a short text message. The screen shows the text the radio sends. REF (DPlus) reflectors are not supported: use the XLX or DCS reflector linked to them. See [D-Star](networks.md#d-star).
- P25 (phase 1) and NXDN: the reflector number is the talkgroup. Link it from the screen, the web page or the console (`p25`, `nxdn`), with favourites and the Pi-Star list. P25 NAC (293 by default) and NXDN RAN (1 by default); with *Follow the talkgroup of the radio*, calling a talkgroup from the radio links it and TG 9999 unlinks. See [P25](networks.md#p25) and [NXDN](networks.md#nxdn).
- The call screen shows the callsign with its RadioID name, the reflector or talkgroup, and RF or NET.

**BrandMeister**

- **New, at the request of users:** *BM LIVE* screen page, like BrandMeister Hoseline: the talkgroups active right now on BrandMeister, live calls first, with the talker, the flag and how long ago. Push to choose, push on a row to link it; filter *My country* or *All of BrandMeister* (saved). Also the *Active talkgroups (BrandMeister)* card on the dashboard and `hose` on the console. The feed is only open while you are looking at it. See [Screens](screens.md#bm-live).
- **New, at the request of users:** BrandMeister Manager and TGIF Manager: see, add and remove the hotspot's static talkgroups and drop the dynamic ones from the DMR web page, the knob (*Talkgroups → Static talkgroups*) or the console (`bm static|add|del|drop`). It needs your BrandMeister API key or TGIF token, which stays on the hotspot and is never shown again or exported. Not tested on air yet. See [Talkgroups](talkgroups.md#bm-manager).

**Tools**

- **New, at the request of users:** configuration profiles. Up to 5 named profiles with the DMR network, server and fallback, port, password, options, ESSID, RX and TX frequency, colour code, RF power, favourites, "one TG at a time" and the linked talkgroup. Load one from the knob (*Menu → Profiles*), the DMR web page or the console (`profile list|save|load|rename|del`): the hotspot logs in to the new server and retunes the modem without a restart. Profile passwords are never shown on the web page or the console. See [Networks](networks.md).
- **New, at the request of users:** *Calibrate* on the knob menu: tune the modem frequency offset by the BER of your radio's transmissions, live, with a history per step. TX follows by the same amount; push saves, hold cancels. Applied between transmissions, without a restart. *Modem Settings* shows the BER of the last call from your radio, and RF settings are applied without a reboot. Console: `calib`, `set rxoffset`, `set txoffset`, `caltx`. BER calibration is not tested on air yet. See [Screens](screens.md#calibrate).
- **New, at the request of users:** remote commands from your radio (off by default). A private call from your own DMR ID to 999001 restarts, 999002 loads the next profile, 999003 logs in again, 999004 sends your callsign and IP address in CW, 999005 turns "one talkgroup at a time" on or off. Never sent to the network; other radios are ignored. Console `rfcmd`. Not tested on air yet. See [Talkgroups](talkgroups.md#remote-commands).
- **New, at the request of users:** network jitter test: 30 pings to the DMR server give the latency, the jitter, the lost pings and a plain verdict ("good for voice", "may sound robotic", "bad"). On the *Diagnostics* card of *System Status* and `jitter` on the console. See [Diagnostics](diagnostics.md).
- **New, at the request of users:** support file: one text file with the version, status, diagnosis, counters, settings and recent log, with every password, key and token removed. Download it from the *Diagnostics* card or with `support` on the console; the bug report form asks for it.
- **New, at the request of users:** *Live Caller* page (`/live`): the current call in full screen (callsign, flag, name, location, talkgroup and its name, slot, duration, RF or network, talker alias) and the last 10 stations heard, for a tablet or a phone. Linked from the dashboard. See [Screens](screens.md).
- **New, at the request of users:** APRS-IS position report (off by default): over the internet only, never on RF. *Messaging → APRS Position* on the web page, `aprs` and `aprs now` on the console. See [Networks](networks.md).

**Fixes**

- Voice in any mode, not only DMR, keeps the CPU at full speed in the *balanced* and *saver* power profiles.
- P25 and NXDN calls from distant reflectors no longer break into many short calls: up to 3 s of network jitter is tolerated.
- Wi-Fi search found no networks while the hotspot was not connected (reported by a user): the reconnect attempts aborted the scan. A scan now pauses them, and a failed scan is retried.
- BM LIVE keeps its stack in PSRAM: about 9 KB more internal RAM while the page is open, next to DMR and TLS.

**What was tested**

- Tested on a T-Display-S3 hotspot: profiles, the *Calibrate* and *Profiles* screens, the jitter test, the support file (no secrets inside), the APRS-IS status, BM LIVE with the country filter, YSF (list and link to two reflectors), D-Star (DCS and XRF links), P25 and NXDN calls from the network played on the radio, and switching between DMR and every mode without a restart.
- Not tested on air yet, because they need a radio of that mode or your own API key: calls from a YSF, D-Star, P25 or NXDN radio, the D-Star UR commands and echo test, BER calibration, remote commands from the radio, and BrandMeister / TGIF Manager. If you try them, please tell us how it went in [Help](help.md).

## Community Edition, v2026.12.07.3 (December 2026): first official release

- **New, at the request of users:** your own boot screen from the web interface (*Settings → Hardware Settings → Boot screen*): a picture or your callsign, with a live preview; the version and the credits stay at the bottom. See [Screens](screens.md#custom-boot-screen).
- The screen language follows the language of the browser used for the first setup, until you choose one on the knob or the console.
- **New, at the request of users:** *Menu → Talkgroups* reaches any talkgroup: your favourites, every BrandMeister talkgroup by region (the official list, downloaded by the hotspot), or type a number on the screen. See [Talkgroups](talkgroups.md).
- **New, at the request of users:** private call mode. Type a callsign or DMR ID on the screen (looked up on radioid.net) and what you say on the radio goes to that station as a private call, until you cancel it or after 10 minutes without a call. Also `private <call>` on the serial console. Not tested on air yet.
- The version is easy to find, for bug reports: in large type when the hotspot starts, at the bottom of the menus, in *Menu → Credits*, in the footer of the web page and with the console command `version`.
- **Fix:** the screen could go dark at random while the hotspot kept working. The hotspot now refreshes the panel every few seconds and after every call, and the first knob turn after a minute untouched restarts the panel.
- *Menu → Credits*: who made the firmware, and the tribute to Gustavo, [PU4BLA](in-memory.md).

## Community Edition, v2026.12.07.2 (December 2026)

- **New, at the request of users:** the screen in six languages. *Menu → Language* switches between English, Spanish, Portuguese, Italian, French and Japanese (accented letters and Japanese characters drawn on the screen) and keeps the choice; also `set lang` on the serial console. How it works: [Screens](screens.md).
- The modem answers after any restart: the hotspot now resets the modem through its RESET pin at every start. Before, a restart of the ESP32 alone (update, reboot from the knob) could leave the modem silent until the power was switched off and on.
- **New, at the request of users:** the [Build your own](hardware.md) page, with how the hotspot works, the wiring diagram and a shopping list.

## Community Edition, v2026.12.07.1 (December 2026)

- **New, at the request of users:** join a new Wi-Fi network with only the knob. *Wi-Fi networks →
  Search for networks...* lists the networks in reach; push one, type the password on the on-screen
  keyboard and the hotspot connects and saves it in a free slot. A wrong password brings the keyboard
  back with what you typed. How it works: [Screens](screens.md).
- The screen lights up at the first power-on: after a cold start the panel sometimes missed its
  setup and stayed dark until the hotspot was switched off and on again. The panel is now set up
  again a few seconds after power-on, on the first turn or push of the knob and whenever the screen
  wakes up.

## Community Edition, v2026.12.06.9 (December 2026)

- Turning the knob works on every hotspot: the board profile had no knob pins, so a saved setting stored "none" and the knob only clicked. The commercial board's knob pins (A = GPIO 2, B = GPIO 1) are now the default, and hotspots that saved "none" are fixed at boot.

## Community Edition, v2026.12.06.8 (December 2026)

- Clear audio on the radio: the modem transmitted with almost twice the normal deviation (TX level 255 instead of 128), so radios decoded the hotspot badly, with choppy audio and no caller shown. The TX level from Modem Settings (default 128, the same as the factory firmware) is now used.

## Community Edition, v2026.12.06.7 (December 2026)

- Up to date with the original firmware again: the new setup wizard (callsign, DMR ID lookup, location and time zone on one page), a time zone list in the time settings with summer time by itself, the Recent Calls page with bigger rows and the caller's first name, and the fix for call lists with control characters.
- The web interface texts of the setup wizard are translated into the six languages.

## Community Edition, v2026.12.06.6 (December 2026)

- The brightness chosen on the web dashboard is saved too (it was only saved from the knob).
- New [Videos](videos.md) page: what's new, and one short video per feature.
- Every video (what's new, the complete tutorial and the eight short clips) is now narrated in English, Spanish, Portuguese, Italian, French and Japanese, with captions in the same language. The README shows the screens and the web interface.

## Community Edition, v2026.12.06.5 (December 2026)

- The hotspot no longer freezes while it is plugged into a computer with no terminal open (it dropped off the network and from BrandMeister until the serial port was opened). The log on the USB port now skips lines instead of waiting.
- Web firmware page: the update status is translated too.

## Community Edition, v2026.12.06.4 (December 2026)

**Fix**

- *No modem* since the knob update (v2026.12.06.2 and v2026.12.06.3): the dark screen fix kept the
  modem wakeup line from starting, so the radio side did not work. Update to this version.
- The update page no longer cuts the note about the other slot.

## Community Edition, v2026.12.06.3 (December 2026)

**Screen (knob menu)**

- *Link TG n (callsign)*: while a station talks on a talkgroup you are not linked to, one push
  links it.
- *Wi-Fi networks*: signal of each saved network, push to switch.
- *Today*: calls, airtime, longest call and busiest talkgroups since midnight.
- *Radio setup*: frequency, color code, time slot and ID in large type.
- *Firmware update*: checks the latest release and installs it.
- Brightness is saved; *Battery saver* dims the screen on battery.

**Updating**

- Online update from the hotspot (knob, web *Firmware* page, console `update`), with board check
  and progress on the screen. Every build carries its version.

**Battery**

- Time left estimate on battery; warnings at 15 % and 5 % (screen, log, MQTT).

**Web interface**

- In English, Spanish, Portuguese, Italian, French and Japanese: selector at the top right, or the
  browser language.

**Setup**

- Improv Wi-Fi over USB: the online installer asks for the Wi-Fi right after flashing.

**Console**

- `today`, `update [check|install]`, `wifi use <slot>`; the Wi-Fi list is hidden in privacy mode.

## Community Edition, knob update (December 2026)

**Screen**

- Everything works with the knob alone (the pocket hotspot has no other button): turn changes the
  page, push opens the menu, hold goes back.
- Menu: Talkgroups, Disconnect TG, Web page QR code, Brightness, Screen off, Screen timeout,
  Rotate screen, Send CW ID, Restart. It scrolls and remembers the last item.
- QR code with the dashboard address: no IP to type on the phone.
- Page dots at the bottom show where you are.
- Fix: the screen stayed dark after a cold start until the next power cycle (the display power pin
  floated until the modem wakeup serial started).
- Web dashboard: the live screen gets a *hold* (back) button; console `screen hold`.

## Community Edition, first release (December 2026)

Based on the original firmware `20261206_ESP32_BETA`.

**Networks**

- All Homebrew networks: BrandMeister, TGIF, FreeDMR, ADN Systems, DMR+ (IPSC2), SystemX, XLX,
  with port and public password per network.
- RPTO options, fallback master, master address resolved once per login (no DNS lookup per voice
  packet), packets from other addresses ignored.
- Login refusals explained per step; ping round trip time.

**Talkgroups**

- Link and drop talkgroups from the hotspot (screen, web, console).
- Favourites, TALKGROUPS screen, BrandMeister catalogue by country.
- One talkgroup at a time.

**Audio**

- Network audio paced by the modem's queue (GET_STATUS), one network stream at a time.

**System**

- Serial console with `status`, `diag`, `stats`, Wi-Fi and settings.
- Power profiles.
- SQLite only on boards with an SD card (−390 KB on the TFT board).
- The stored network password is no longer sent to the browser.
- Time settings from the web page are used by NTP.

**Tools and project**

- Flash to app1 and switch boot slots, screenshots over USB, host tests, CI, this site.
