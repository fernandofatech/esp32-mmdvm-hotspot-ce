# Changelog

Version numbers follow the original firmware date (`YYYYMMDD`); this edition's releases are tagged
`vYYYY.MM.DD` on GitHub.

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
