# Networks

Every network below speaks the same **Homebrew (MMDVM)** protocol, so the hotspot connects to all
of them the same way: only the host, port, password and options change. On the web page
(*DMR Mode → DMR Network*) pick a master from the list and the port and public password are filled
in for you.

| Network | Port | Password | Options (RPTO) | Notes |
|---|---|---|---|---|
| **BrandMeister** | 62031 | Personal: *SelfCare → Hotspot Security* | Not used: set static talkgroups in SelfCare | Pick the master of your country (`7242.master.brandmeister.network`, `2001.…`, `3102.…`). |
| **TGIF** | 62031 | Personal: *tgif.network → User Security* | Not used | Host `tgif.network`. |
| **FreeDMR** | 62031 | `passw0rd` (Italy: `PASSWORD`) | `TS1=…;TS2=…;DIAL=…;SINGLE=1;TIMER=10` | Options are supported in full. |
| **ADN Systems** | 62031 | `passw0rd` | Same syntax as FreeDMR | Hosts `NNNN.adn.systems`. |
| **DMR+ (IPSC2)** | **55555** | `PASSWORD` | `StartRef=4013;RelinkTime=15;TS1_1=262;…` | Masters are given as IP addresses. |
| **SystemX (FreeSTAR)** | 62031 | `passw0rd` | `TS2=23426,2350;PASS=…` | Hosts `dmr.freestar.network`, `europe.…`, `usa.…`. |
| **XLX reflectors** | **62030** | `passw0rd` | Not used | Enter the reflector's IP as a custom server. |

Sources: the [Pi-Star DMR host list](https://www.pistar.uk/downloads/DMR_Hosts.txt), the network
web sites and the [DMRGateway](https://github.com/g4klx/DMRGateway) source. Hosts change: if a
master stops answering, check the network's own page.

## Fallback master

*Fallback server* takes a second master **of the same network**. After the login retries on the
first one fail, the hotspot moves to the second one and logs it. Leave it empty to stay on one.

## Options (RPTO)

The *Options* field is sent after login, exactly as typed (at most 255 characters). It is how
FreeDMR, ADN, DMR+ and SystemX set static talkgroups, the default reflector, the language of
voice announcements and more. BrandMeister and TGIF ignore it.

Example for FreeDMR, static TG 91 on slot 2, only one talkgroup at a time, 10 minute timer:

```text
TS2=91;SINGLE=1;TIMER=10
```

## Login problems

When the master refuses the hotspot it answers *NAK*; the console (`diag`) and the log say at which
step, and what it usually means:

| Refused at | Usual cause |
|---|---|
| Login | The DMR ID (or ID + ESSID) is not known or not allowed on this network |
| Password | Wrong hotspot password. BrandMeister and TGIF use the personal one from their self-care page, not your account password |
| Configuration | This ID is already connected from another hotspot: give each hotspot its own ESSID |
| Running | The master dropped the session: often the same ID logged in elsewhere |
| No answer | The host is wrong, down, or blocked by your internet: not a password problem |
