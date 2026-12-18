# C4FM radio on DMR talkgroups

!!! tip "Requested by users"
    The cross mode **C4FM > DMR** lets a Yaesu C4FM (System Fusion) radio talk on a DMR talkgroup, like
    the YSF2DMR program on a Pi-Star. The hotspot uses the DMR network you already set up: BrandMeister,
    TGIF, FreeDMR or any other master of [Networks](networks.md). There is no second login.

!!! warning "Half tested on the air"
    The conversion was tested on a computer against the reference program, bit for bit, in both
    directions. On the air, **DMR to C4FM** works: calls from TG 91 on BrandMeister came out of the
    hotspot as C4FM with no codec errors. **C4FM to DMR** (a real Yaesu radio talking) has not been
    tested on the air yet. If you try it, please tell us how it went in [Help](help.md).

## How it works

DMR and C4FM in **DN** (digital narrow, V/D mode 2) use the same voice codec (AMBE+2). The hotspot only
moves the voice bits from one radio format to the other, so the audio is not decoded and encoded again
and there is no loss of quality.

**VW** (voice wide, also called FR) uses a different codec. It cannot be turned into DMR without a
vocoder chip, which the hotspot does not have. When the radio sends VW, nothing goes to the network and
the screen, the log and the web page say: *set the radio to DN*.

* Your calls go to **one talkgroup** on **time slot 2** as a group call, with the **DMR ID of the
  hotspot** (the one in *DMR Mode*).
* Calls on that talkgroup come back to the radio. The radio shows the callsign of the DMR station (from
  the RadioID lookup), or its DMR ID while the name is not known yet.
* Only one talkgroup at a time. Calls on other talkgroups and private calls are not passed to the radio.

## Step by step

### 1. Set up DMR first

The cross mode uses the DMR settings: DMR ID, network, password and the hotspot frequency. Check that
the hotspot logs in to the DMR network in *DMR Mode* before you go on (the screen says *CONNECTED*).

!!! note
    The *ESP-NOW relay* mode (a second hotspot without its own login) is not supported: the cross mode
    needs its own DMR network login.

### 2. Set the radio to DN

On the Yaesu radio:

* tune a channel to the **hotspot frequency** (the same RX and TX frequency, simplex);
* press the **D/X** or **MODE** key until the display shows **DN** (not VW, not FM);
* set **DG-ID to 00** (or turn DG-ID off).

GPS on the radio is fine. Wires-X is not used.

### 3. Choose the mode

* **Screen:** push the knob, choose *Mode*, then *C4FM > DMR*.
* **Web page:** *Cross Modes, C4FM to DMR*, then *Make C4FM to DMR the active mode*. The *Active mode*
  selector on the dashboard works too.
* **Console:** `mode ysf2dmr` (or `xmode on`).

The choice is kept after a restart. Going back to DMR (`mode dmr`) keeps the DMR login; any other mode
logs out of the DMR network as before.

### 4. Choose the talkgroup

* **Screen:** push the knob, choose *C4FM > DMR talkgroup*, then one of your DMR favourite talkgroups or
  *Type a talkgroup number*.
* **Web page:** *C4FM to DMR, DMR talkgroup*: type the number and push *Use this talkgroup*, or *Use* next
  to one of your favourites.
* **Console:** `xmode tg 91`.

The talkgroup is saved. When the mode is active the hotspot links the talkgroup on the network right
away (a short call, the same as the *Link TG* menu item), so you hear it before you talk. It is linked
again after each new login to the network.

### 5. Talk

Push PTT in DN. The screen shows your callsign, *TG 91* and RX. Release PTT: the call ends on DMR at the
same time. Calls from the talkgroup are sent to the radio (TX on the screen).

## Settings

TX level, hang time and low deviation are the ones of *YSF Mode, YSF Settings*: the modem runs C4FM in
this mode. The color code, the DMR ID and the network are the ones of *DMR Mode*.

## Troubleshooting

| What you see | Why, and what to do |
|---|---|
| *The radio is not in DN* | The radio sends VW (FR) or V/D mode 1. Set it to DN. |
| Nothing goes to the network, note *no talkgroup chosen* | Choose a talkgroup (step 4). |
| Note *DMR network not connected* | The DMR login is down: see [Login problems](networks.md#login-problems). |
| You hear nothing from the talkgroup | Check that the talkgroup has traffic. On BrandMeister a dynamic talkgroup is dropped after 15 minutes without a call from the hotspot: choose it again, or make it static in SelfCare. |
| The other stations hear the call cut at the start | The first half second can be lost while the network links the talkgroup. Wait a moment after choosing it. |

The web page *C4FM to DMR* and the console command `xmode` show the counters: calls each way, frames
that were not DN, calls on other talkgroups, queue drops.

## Three more cross modes: DMR to YSF, NXDN to DMR and DMR to NXDN

!!! tip "By PD2EMC"
    These three cross modes were written by Einstein **PD2EMC** for the original firmware, on top of the
    C4FM to DMR code of this edition, and brought over to the Community Edition with thanks. They are not in
    the BrandMeister Edition. They were checked bit for bit on a computer with 65 recorded overs; in this
    edition they have not been tested on the air yet. If you try one, please tell us in [Help](help.md).

All three work like C4FM to DMR: the voice bits are moved from one format to the other (DMR, YSF DN and
NXDN all use AMBE+2), without a vocoder and without loss of quality. Choose them in the web menu
*Cross Modes*, on the screen with *Mode*, or in the console (`mode dmr2ysf`, `mode nxdn2dmr`,
`mode dmr2nxdn`). Their memory comes from PSRAM the first time the mode starts; while they are off they take
no internal memory.

| Cross mode | Your radio | Network | What you set |
|---|---|---|---|
| **DMR to YSF** | DMR, time slot 2 | The YSF reflector of *YSF Mode* | The reflector (same list as the YSF page) |
| **NXDN to DMR** | NXDN | Your DMR network login (as C4FM to DMR) | The DMR talkgroup (list of BrandMeister talkgroups with *Use*) |
| **DMR to NXDN** | DMR, time slot 2 | The NXDN reflector of *NXDN Mode* | The reflector and your NXDN ID |

**DMR to YSF.** Call any talkgroup on time slot 2: the call goes to the YSF reflector with your callsign.
Calls from the reflector come back to your radio as a group call on the talkgroup you called last (TG 9
until then). The hotspot does not log in to the DMR network while this mode runs. Callers on the reflector
in VW (FR) cannot be passed on: the page counts them as *Reflector frames not in DN*.

**NXDN to DMR.** The NXDN radio talks on the DMR talkgroup chosen on the page, with your DMR ID, on time
slot 2. The talkgroup your NXDN radio calls is the one it hears the DMR calls on. DMR stations reach the
radio with their DMR ID as NXDN ID when it fits (1 to 65519), otherwise 65519. It needs a direct DMR network
login: it does not work on a hotspot that gets DMR from the UniversalMesh.

**DMR to NXDN.** Pick the NXDN reflector on the page and call any talkgroup on time slot 2: the call goes to
the reflector with your NXDN ID (by default your DMR ID when it fits, otherwise 65519; you can change it on
the page). The reflector comes back on the talkgroup you called last (TG 9 until then). No DMR login while
it runs.

The web player plays all of them, in both directions.

## Credits

The idea and the call flow follow **YSF2DMR** by Jonathan Naylor G4KLX and Andy Uribe CA6JAU (MMDVM_CM).
The code in this firmware is new; MMDVM_CM was used to check the bit layout and to make the test
vectors.

DMR to YSF, NXDN to DMR and DMR to NXDN are by Einstein **PD2EMC** (upstream edbaef6, bae398a and cf0e119).
