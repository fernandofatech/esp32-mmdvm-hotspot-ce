# Multi-mode core

The hotspot runs **one voice mode at a time**. DMR is the default; YSF (System Fusion) is the first
alternative. P25, NXDN, D-Star and M17 plug into the same core. This file explains how a mode fits in.

Files:

| File | What it holds |
|---|---|
| `mmdvm_mode_logic.h` | Pure helpers (host tested): mode ids, names, enable bits, SET_CONFIG builder, boot choice, pacing rule |
| `mmdvm_mode.h/.cpp` | The core: registry, mode switch, "Mode Core" task, modem RX dispatch, TX queue and pacing |
| `mmdvm_dmr.cpp` | DMR keeps its own task. It only learned to *park* (see below) |
| `mmdvm_ysf.h/.cpp` | YSF: RF side, YSF reflector protocol, activity, statistics |
| `ysf_codec.h/.cpp` | Pure YSF codec (host tested): FICH, Golay, CRC, CSD/VD2 callsigns, network packets, host list |
| `../system/system_ysfdir.*` | YSF reflector list (HTTPS into PSRAM) and the radioid.net name lookup by callsign |
| `fcs_codec.h/.cpp` | Pure FCS packets (host tested): room numbers, PING / info / CLOSE / 130 byte data, room list lines |
| `../system/system_fcsdir.*` | FCS room names (HTTPS into PSRAM, LittleFS cache) with a built-in server list as fallback |
| `mmdvm_ysf2dmr.h/.cpp` | Cross mode C4FM > DMR: the modem runs YSF, the network is the DMR task's login |
| `ysf2dmr_codec.h/.cpp` | Pure AMBE+2 re-packing between YSF V/D mode 2 and DMR bursts (host tested) |
| `mmdvm_dmr2ysf.h/.cpp` | Cross mode DMR > YSF: the modem runs DMR (the DMR task, with this bridge as its network), the network is the YSF mode's reflector link (by PD2EMC) |
| `mmdvm_nxdn2dmr.h/.cpp` | Cross mode NXDN > DMR: the modem runs NXDN, the network is the DMR task's login (by PD2EMC, built like C4FM > DMR) |
| `mmdvm_dmr2nxdn.h/.cpp` | Cross mode DMR > NXDN: the modem runs DMR (the DMR task, with this bridge as its network), the network is the NXDN mode's reflector link (by PD2EMC) |
| `nxdn2dmr_codec.h/.cpp` | Pure NXDN network records <-> DMR bursts, on top of the `ysf2dmr_codec` streams (by PD2EMC) |
| `mmdvm_m17.h/.cpp` | M17 (`CE_HAS_M17` builds): RF side, mrefd reflector protocol, parrot test, activity, statistics |
| `m17_codec.h/.cpp` | Pure M17 codec (host tested): CRC, base-40 callsigns, LSF / stream / EOT frames, Viterbi, LICH, mrefd packets, host list |
| `../system/system_m17dir.*` | M17 reflector list (pistar.uk `M17_Hosts.txt` into PSRAM, LittleFS cache) |

## Mode ids

`MMDVM_MODE_NONE 0, DSTAR 1, DMR 2, YSF 3, P25 4, NXDN 5` are the MMDVM `SET_MODE` values.
`MMDVM_MODE_YSF2DMR 6` is a cross mode, never sent to the modem: `mmdvmModemMode()` maps it to the mode
the modem really runs (YSF), and `SET_CONFIG` / `SET_MODE` / the legacy `modeYsfEnabled` flag use that.
`mmdvmModeBit(m)` is the enable bit in `SET_CONFIG` byte 1. `mmdvmModeKey()` gives the lower case key used
in JSON, the web and the console (`off`, `dstar`, `dmr`, `ysf`, `p25`, `nxdn`, `m17`).
`MMDVM_MODE_M17 7` is the MMDVM_HS `STATE_M17`; its `SET_CONFIG` enable bit is `0x40`, but the `GET_STATUS`
reply reports it as `0x80` in byte 3 (`mmdvmStatusModeBit()`). The cross mode uses bit `0x100`, which never
reaches the modem (it used to share `0x40` with M17).
`MMDVM_MODE_DMR2YSF 8` (key `dmr2ysf`, name "DMR > YSF") is the mirror: the modem runs DMR
(`modeDmrEnabled`), bit `0x200`. `MMDVM_MODE_NXDN2DMR 9` (key `nxdn2dmr`, name "NXDN > DMR"): the modem runs
NXDN (`modeNxdnEnabled`), the network is the DMR login as for C4FM > DMR, bit `0x400`.
`MMDVM_MODE_DMR2NXDN 10` (key `dmr2nxdn`, name "DMR > NXDN"): the modem runs DMR (`modeDmrEnabled`), the
network is the NXDN mode's reflector link, as for DMR > YSF, bit `0x800`. The three are by PD2EMC (upstream
edbaef6, bae398a, cf0e119). Pages, menus and the dashboard call them "DMR to YSF", "NXDN to DMR" and
"DMR to NXDN"; the BrandMeister Edition has none of them.

## Who owns what

* `mmdvmActiveMode` (volatile) says which mode owns the modem serial port and the network. Only the core
  task writes it.
* **DMR** keeps its own task. When `mmdvmActiveMode != DMR` the DMR task *parks*: it ends any call,
  sends `RPTCL` to the master, clears its queue, shows "Standby" and sets `dmrParked = true`. It does not
  touch the serial port while parked. When DMR becomes active again it reconnects from scratch.
* **Every other mode** is a table of hooks (`MmdvmModeOps`) run by the "Mode Core" task. All hooks run in
  that one task, so a mode needs no locks for its own state.
* POCSAG and CW ID borrow the serial port with `pocsagTxInProgress`, as before. The core stops reading
  while that flag is set (or while `mmdvmReady` is false, e.g. the modem flasher) and sends `SET_CONFIG`
  and `SET_MODE` again when it clears, because POCSAG leaves the modem in its own configuration.

## Adding a mode

1. Write `mmdvm_<mode>.cpp` with a `const MmdvmModeOps` table and a `<mode>RegisterMode()` that calls
   `mmdvmRegisterMode(&ops)`.
2. Call it from `registerBuiltinModes()` in `mmdvm_mode.cpp`.
3. Fill the hooks:

| Hook | When | What to do |
|---|---|---|
| `implemented()` | anywhere | `true` when the mode works in this build. `false` hides it from the knob menu, the web navigation, the mode selector and the console. This is the capability flag |
| `configure(in)` | before each `SET_CONFIG` | set your TX level / hang / deviation in `MmdvmConfigInput` (optional) |
| `start()` | the mode became active | load settings, open the network (non blocking), reset state |
| `stop()` | before the mode goes | say goodbye to the network (YSF sends `YSFU`), drop sockets, clear activity |
| `loop(now)` | every 5 to 50 ms | network RX/TX, keepalives, timeouts, end of call detection |
| `onModemFrame(cmd, data, len)` | each modem frame | RF frames for your mode (`cmd` is the MMDVM command, `data` the payload after it) |
| `statusJson(out)` | status requests | append `,"key":value` pairs for `/api/mode-core` (optional) |

Table fields:

| Field | Meaning | YSF |
|---|---|---|
| `txCmd` | modem command for frames to transmit; `0` = the command is the first byte of each queued frame (D-Star) | `0x20` |
| `spaceIndex` | byte of the `GET_STATUS` reply with your free TX space (index on the whole frame) | `9` |
| `minSpace` | keep this many frames free in the modem buffer | `2` |
| `prebuffer` | frames to collect before the first one goes out (jitter) | `3` |
| `frameMs` | air time of one frame (fallback pacing without status replies) | `100` |

Status reply indexes (protocol 1, MMDVM_HS): D-Star 6, DMR slot 1 7, DMR slot 2 8, YSF 9, P25 10, NXDN 11,
M17 13 (the reply is 14 bytes on MMDVM_HS firmware with M17).

## Frame routing

**Modem to network (RF).** The core reads the serial port, answers `GET_STATUS` itself (free space,
transmitting flag), ignores ACK/NAK, and passes every other frame to the active mode's `onModemFrame()`.
A mode decides itself which commands are its own (YSF: `0x20` data, `0x21` lost).

**Network to modem (NET).** A mode calls `mmdvmTxEnqueue(payload, len)` with the payload of `txCmd`
(YSF: `[0x00, 120 bytes]`). A mode that sends more than one command (D-Star: header `0x10`, data `0x11`,
EOT `0x13`) sets `txCmd = 0` and puts the command in front of each payload (`[0x11, 12 bytes]`, `[0x13]`).
The queue (40 frames, PSRAM) is drained by the core:

* the first frame waits for `prebuffer` frames or 250 ms;
* then a frame goes out whenever the last status reply shows more than `minSpace` free frames, counting
  the frames sent since that reply (`mmdvmPaceAllowed()`);
* while transmitting the core polls status every 40 ms (1 s when idle);
* without status replies it falls back to one frame per `frameMs`.

`mmdvmTxClear()` drops what is queued (end of call, RF took over). `mmdvmModemTransmitting()` is true while
the queue has frames or the modem reports TX.

## Mode selection

* `mmdvmRequestMode(mode, from)`: from the knob menu ("Mode"), the web (dashboard selector,
  `POST /api/mode-select`, `/api/mode-toggle`) and the console (`mode dmr|ysf|off`).
* The switch runs in the core task: `stop()` of the old mode (or DMR parks, up to 3 s), then
  `SET_CONFIG` with **only** the new mode's enable bit (plus POCSAG if on), `SET_MODE`, a status check,
  then the new mode's `start()`. If the modem refuses, the core goes back to DMR and keeps the error in
  `mmdvmCoreStats.lastSwitchError`.
* The choice is saved in NVS (`mmode/active`) and restored at boot (`mmdvmModeBoot()`). The old
  `modeXxxEnabled` flags are set to match, so code that reads them keeps working.
* There is **no automatic mode scanning**. A future option could cycle `SET_CONFIG` through several
  enable bits and lock on the first mode heard, as MMDVMHost does with its mode hang; it would need care
  with the network sessions (only one can be logged in) and is not planned for now.

## Activity (screen, dashboard, status)

A mode reports calls with the same functions DMR uses (`src/system/system_activity.h`):

1. `setModeCallRoute(MMDVM_MODE_YSF, destination, fromNetwork)` at the start: mode tag, destination or
   room, RF/NET.
2. `setDmrTxUserInfo(callsign, id, name, city, state, country)`: who is talking. Call it again when more
   is known (YSF fills the name from radioid.net by callsign, `ysfNameRequest()` / `ysfNameLookup()`).
3. Nothing special at the end: as with DMR, each `setDmrTxUserInfo()` pushes the display timeout forward,
   so refresh it every few frames during the call (YSF: every 5) and the call closes on its own and goes
   into last heard and the history.

The call record keeps `mode` and `dest`. The TFT call screen shows "YSF - reflector" and the destination
instead of TG/slot, recent calls show the mode instead of the talkgroup, the dashboard tags non-DMR calls,
and `/api/dmr-activity` carries `"mode"` and `"dest"`. The status JSON (`/api/status`) has `"activeMode"`.

The DMR busy flags (`dmrTxActive`, `dmrRfRxActive`, `dmrLastNetRxMs/TxMs`) double as "modem busy" for
CW ID, POCSAG, power saving and the screen arrows; the core and YSF keep them up to date.

## YSF notes

* Network: `YSFP` poll every 5 s (1 s for the first three), 155 byte `YSFD` both ways, `YSFU` on leave,
  relink after 60 s of silence. Only packets from the reflector's address are accepted.
* RF: the FICH is decoded (Golay, Viterbi, CRC) and repaired from the last good one; header and
  terminator carry the callsigns in CSD1; late entry takes the source from VD2 (FN 1) or VD1/FR (FN 0).
  VD1, VD2 and FR payloads pass through unchanged.
* Not supported: Wires-X commands from the radio. Choose the reflector on the screen, the web page or
  the console (`ysf link`). A C4FM radio on DMR talkgroups is the cross mode below.
* FCS rooms (`ysfSettings.net == YSF_NET_FCS`) share the RF side and the link state machine; only the
  packets change (G4KLX YSFGateway/FCSNetwork.cpp): `PING` + callsign(6) + room(8) every 800 ms, a
  100 byte info packet each time the room answers (7 or 10 bytes), 130 byte data (frame + counter +
  room) without callsigns, `CLOSE` x3 on leave (only when linked). The source of a network call comes
  from the frame (header CSD1, or VD2 / VD1 on late entry); duplicates are dropped by comparing the
  frame with the previous one. Room `FCSsssrr` is kept as `sss * 100 + rr` in `reflId`.

## C4FM > DMR notes (cross mode)

* Why no vocoder: YSF V/D mode 2 (DN) carries the same AMBE+2 3600x2450 speech frames as DMR, only with
  another FEC and interleaving. Each 49 bit frame is decoded on one side and encoded on the other
  (`ysf2dmr_codec.cpp`, five frames per YSF frame, three per DMR burst). VW / FR (IMBE) and V/D mode 1 are
  a different vocoder: they are dropped and the screen, the log and the web page say "set the radio to DN".
* Network: the **DMR task's login**. With the cross mode active `mmdvmDmrNetworkWanted()` is true and
  the DMR task runs network-only (`DMR_RUN_NET_ONLY`): login, keepalive, reconnect, link / unlink and the
  hotspot's short calls, but no modem. Two FreeRTOS queues carry DMRD packets between the tasks; the
  cross mode paces its bursts (one per 60 ms) before handing them over. Switching between DMR and the
  cross mode keeps the login; any other mode logs out as before.
* One talkgroup at a time (`x_tg` in NVS namespace `xmode`), TS2, group calls, source = the hotspot's DMR
  ID. It is linked with a short call when the mode starts, after each new login and when it changes.
  Network calls to other destinations are ignored (`other_tg`).
* RF to network: voice LC header x3, bursts A-F with the embedded LC, the last superframe filled with
  silence, terminator with LC. Network to RF: YSF header, VD2 frames FN 0-6 (DCH: destination, source,
  "TG n"), terminator; the source is the DMR station's callsign from the ID lookup, or its ID.
* The flow follows G4KLX / CA6JAU YSF2DMR (MMDVM_CM); the code is new (MMDVM_CM is GPL-2.0-or-later). Its
  bit layout was checked against MMDVM_CM, whose output gave the test vectors in `test/test_ysf2dmr.cpp`.

## DMR > YSF notes (cross mode)

* The mirror of C4FM > DMR, with the same AMBE+2 streams (`ysf2dmr_codec`):
  `Dmr2YsfDown` turns the radio's bursts into DN frames, `Ysf2DmrUp` the reflector's DN frames into bursts.
* Who owns what: the modem runs DMR and belongs to the **DMR task**, as in the DMR mode (`dmrLocal()` in
  `mmdvm_dmr.cpp`). Its "network" is the bridge: `sendRfToNet()` hands the radio's DMRD packets to
  `dmr2ysfFromRf()`, and `handleDMRNetwork()` takes the reflector's calls from `dmr2ysfToRf()` and runs
  them through `processDMRDPacket()` like packets from a master (jitter cushion, Talker Alias, modem pacing).
  No DMR login while it runs (logged out; a switch back to DMR logs in again).
* The core task runs only the mode's loop for a mode whose modem mode is DMR (`dmrTaskOwnsModem()`): no
  modem reads, no SET_CONFIG of its own. The loop is the bridge plus the **YSF mode's network side**
  (`ysfNetStart/Stop/Loop`): link, polls, FCS, callers, the reflector of the YSF page. The bridge is the
  YSF mode's radio: `ysfRadioFrame()` feeds it frames built from DMR, and `ysfSetRadioOut()` takes the
  reflector's frames instead of the modem.
* Radio -> reflector: YSF header with the caller's callsign (DMR ID lookup, else the hotspot's callsign),
  DN frames FN 0-6, terminator. Data calls (SMS, GPS) are not sent.
* Reflector -> radio: group call on TS2 to the talkgroup the radio called last (NVS `xmode/d_tg`, default 9),
  voice LC header x3, bursts A-F, the last superframe filled with silence, terminator. Source ID = the YSF
  caller's DMR ID when radioid.net knows the callsign (`ysfDmrIdLookup`, from the second call on), else the
  hotspot's; the Talker Alias carries "CALLSIGN Name". Callers in VW / FR or V/D mode 1 are not keyed up
  (`not_dn`, a note on the page).
* Host check (PD2EMC, with his test audio, not in this repository): the 65 test overs, DMR -> DN and DN -> DMR, bit exact (29160 AMBE frames).

## NXDN > DMR notes (cross mode)

* Built as a copy of C4FM > DMR: the modem runs NXDN and belongs to the mode core; the DMR
  task stays logged in and runs network-only (`mmdvmDmrNetworkWanted()`, `netBridgeActive()` in
  `mmdvm_dmr.cpp`). The same two queues of DMRD packets, the same 60 ms pacing, the talkgroup linked with
  `dmrRequestLinkTg()` after each DMR login (NVS `xmode/n_tg`).
* The NXDN network form (33 bytes) already holds the 49-bit AMBE+2 frames without FEC, in the order a, b, c
  of `Ambe49`: no NXDN FEC is touched, only the DMR one is redone (`nxdn2dmr_codec`).
* Radio -> DMR: `NxdnRfCall` (the NXDN mode's), voice records into `Nxdn2DmrUp` (a half stolen by a FACCH1
  becomes two silent frames), DMR bursts A-F from the user's DMR ID to the TG on TS2, voice LC header x3,
  terminator. The radio's group TG is kept as the TG it hears DMR calls on (NVS `xmode/n_rtg`).
* DMR -> radio: `Dmr2NxdnDown` builds voice records with the VCALL spread over the SACCH (late entry finds
  the caller), a VCALL header and a TX_REL trailer, through `NxdnNetCall` to the modem as the NXDN mode does.
  NXDN source ID = the DMR ID when it fits (1-65519), else 65519 (DefaultID of G4KLX's DMR2NXDN).
* Host check (PD2EMC, with his test audio, not in this repository): the 65 test overs (`test-audio/nxdn` and `test-audio/dmr`, the same AMBE frames), NXDN -> DMR
  and DMR -> NXDN bit exact (28716 / 29160 AMBE frames), and the records pass `NxdnNetCall`.

## DMR > NXDN notes (cross mode)

* Built like DMR > YSF: the modem runs DMR and belongs to the **DMR task** (`dmrLocal()` covers both modes).
  `sendRfToNet()` hands the radio's DMRD packets to `dmr2nxdnFromRf()`, `handleDMRNetwork()` takes the
  reflector's calls from `dmr2nxdnToRf()` and runs them through `processDMRDPacket()`. No DMR login.
* The core loop is the bridge plus the **NXDN mode's network side** (`nxdnNetStart/Stop/Loop`): link, polls,
  callers, the reflector of the NXDN page. The bridge is the NXDN mode's radio: `nxdnRadioStart/Record/End()`
  send its records as if they came from the modem, and `nxdnSetRadioOut()` takes the reflector's records
  instead of the modem (still through `NxdnNetCall`, for the call start, late entry and the end).
* Radio -> reflector: `Dmr2NxdnDown` (the streams of NXDN > DMR), a VCALL header and a TX_REL trailer, from
  the user's NXDN ID (NVS `xmode/dn_id`; default the DMR ID when it fits, else 65519) to the linked TG.
* Reflector -> radio: `Nxdn2DmrUp`, group call on TS2 to the talkgroup the radio called last (NVS
  `xmode/dn_tg`, default 9). Source ID = the caller's DMR ID when radioid.net knows the callsign of their
  NXDN ID (`nxdnCallName` -> `ysfDmrIdLookup`), else the hotspot's.
* Buffers and queues in PSRAM, made at the first start (no internal RAM while the mode is off). In the CE the
  same holds for DMR > YSF and C4FM > DMR.
* Host check: the same streams and test overs as NXDN > DMR.

## D-Star notes

* Protocols: DExtra (XRF, UDP 30001) and DCS (DCS and XLX, UDP 30051; an XLX name is linked over DCS as
  `DCSnnn`, like ircDDBGateway). REF (DPlus) needs a registered gateway: refused with a message.
* Reflector list: pistar.uk `DCS_Hosts.txt` + `DExtra_Hosts.txt`, cached in LittleFS
  (`/dstar_hosts.bin`, 7 days), sorted by name in PSRAM (`system_dstardir`).
* RF: header CRC checked (bad CRC = ignored), any RPT1/RPT2 accepted. UR commands (`       U`,
  `XLX123BL`, `       I`, `       E`) run when the radio unkeys and are never forwarded. The hotspot
  answers with a short TX (null AMBE, the text in the slow data) unless replies are off.
* Network to RF: header rewritten to RPT1 = `CALL   G`, RPT2 = `CALL   <module>`, UR `CQCQCQ`; sync
  regenerated on frame 0, lost frames filled with silence, duplicates dropped, EOT on the last frame or
  after 1.5 s without frames.
* Codec helpers (CRC, header, slow data, DExtra / DCS packets, UR parsing) are pure C++ in
  `dstar_codec.cpp` and tested on the host (`test/test_dstar.cpp`).

## M17 notes

* Only in builds with `CE_HAS_M17` (all but the BrandMeister Edition, which refuses it at compile time).
* Modem: `STATE_M17 7`, frames `0x45` LSF, `0x46` stream, `0x48` lost, `0x49` EOT. The host sends
  `[cmd, 0x00, 48 bytes]` (txCmd `0`): MMDVM_HS skips the first data byte. 40 ms per frame, TX level in
  `SET_CONFIG` byte 21.
* Frames: 2 sync bytes + 46 bytes; K=5 convolutional code with P1 (LSF) / P2 (stream) puncturing, QPP
  interleaver, randomizer; the stream LICH is a sixth of the LSF in four Golay(24,12) words, so a
  receiver that misses the LSF rebuilds it from six frames (late entry).
* Network (mrefd): `CONN` every second until `ACKN`, `PONG` for each `PING`, 30 s silence = lost and
  relink, `NACK` = refused, a 10 byte `DISC` from the reflector = dropped. Stream packets are 54 bytes
  (`M17 `, stream id, LSD 28, FN, payload 16, CRC). The hotspot name is the callsign padded to 8 + the
  suffix (`PU2TQF  H`).
* RF to network: destination `M17-XXX M` (another reflector) links, `UNLINK` unlinks, `ECHO` / `*PARROT*`
  goes to `#PARROT`; anything else is sent with the linked reflector as destination. Network to RF: the
  LSD is played as received (the radio shows the real talker), FN as received, EOT on the last bit or
  after 1.5 s without packets.
* Parrot test: 75 frames of silence (3 s) to `#PARROT`; a network stream within 20 s counts as returned.
* Codec helpers are pure C++ in `m17_codec.cpp`, tested on the host against MMDVMHost vectors
  (`test/test_m17.cpp`).
