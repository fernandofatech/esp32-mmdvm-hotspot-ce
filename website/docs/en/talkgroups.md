# Talkgroups

With a single-channel radio, changing talkgroups used to mean dialling 4000 to drop the old one and
then keying up on the new one. This edition lets the **hotspot** do it.

## Link a talkgroup

| Where | How |
|---|---|
| Screen | Go to **TALKGROUPS** (button 2 / turn the knob), **push** to choose, turn to move, **push** again to link |
| Web page | *DMR Mode → Talkgroups*: press **Link** on a favourite, type a number, or browse the list |
| Console | `tg 91` |

The hotspot sends a short call (about one second, no audio) to the talkgroup, exactly like keying
up on it from the radio, and the network adds it as a dynamic talkgroup. Others on that talkgroup
may see your callsign for a moment.

## Drop all talkgroups (4000)

| Where | How |
|---|---|
| Screen | **Hold button 2** on any screen |
| Web page | **Disconnect talkgroups (4000)** |
| Console | `unlink` |

BrandMeister, TGIF and XLX receive a private call to 4000; FreeDMR, ADN and SystemX a group call to
TG 4000, which is what each of them expects. Static talkgroups (set in BrandMeister SelfCare or with
RPTO options) are not affected.

## One talkgroup at a time

Turn it on with the switch on the web page or `set single 1`. When your radio calls a different
talkgroup, the call goes through as usual; when you release PTT, the hotspot drops the others (4000)
and links the new one again. You always end up on just the talkgroup you last called.

FreeDMR has the same idea built in: `SINGLE=1` in the [options](networks.md#options-rpto).

## Favourites

Up to 16 talkgroups with a name, shown on the TALKGROUPS screen.

- Web page: **★ Add** next to a number or a catalogue entry, **✕** to remove.
- Console: `fav`, `fav add 91 World-wide`, `fav del 91`.

## The BrandMeister catalogue

On the web page, open **Browse BrandMeister talkgroups**: the official list (around 1,850
talkgroups in 155 countries) is loaded by your browser straight from
`api.brandmeister.network`, so the hotspot keeps no copy in memory. Choose a country, or search by
name or number, then **Link** or **★**.

!!! note
    Some regional talkgroups are not in BrandMeister's public list. Type their number instead.
    Other networks have no public list: use numbers and favourites.

## XLX reflectors

On an XLX reflector, a private call to **4001–4026** selects module A–Z and 4000 disconnects;
then talk on TG 9, time slot 2. `tg 4001` links module A from the hotspot.
