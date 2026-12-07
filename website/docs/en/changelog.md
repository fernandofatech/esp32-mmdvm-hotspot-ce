# Changelog

Version numbers follow the original firmware date (`YYYYMMDD`); this edition's releases are tagged
`vYYYY.MM.DD` on GitHub.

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
