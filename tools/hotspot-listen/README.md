# hotspot-listen: the web player in VLC

Listen to your hotspot in VLC, or in any player that plays a WAV stream over http. This script does on your computer
what the hotspot's web player does in the browser: it asks the hotspot for the voice frames (`/api/voice`, four times
a second), decodes them with the same `voice.js` (`../voice-wasm/dist/voice.js`), and plays them out as
8 kHz 16-bit mono WAV. Between calls it sends silence, so the stream keeps running.

All modes the web player plays: DMR, YSF (DN and VW), D-Star, P25, NXDN, M17.

## Use

You need [Node.js](https://nodejs.org) 18 or newer. There is nothing to install.

```sh
node hotspot-listen.js 192.168.2.112 --user admin --pass yourpassword
```

Then in VLC choose **Media > Open Network Stream** and enter `http://localhost:8000/`.

Or skip the web server and pipe it straight into VLC:

```sh
node hotspot-listen.js 192.168.2.112 --user admin --pass yourpassword --stdout | vlc -
```

| Option | What it does |
|---|---|
| `--port 8000` | The port of the stream |
| `--lan` | Other devices on your network can listen too (a phone with VLC: `http://<this computer>:8000/`) |
| `--user U --pass P` | The web login of the hotspot (Network Config). The CE uses HTTP Basic auth, so your browser stays logged in |
| `--stdout` | Write the WAV to stdout instead of serving it |
| `--decoder file` | Another `voice.js` |

You can also set `HOTSPOT_USER` and `HOTSPOT_PASS` instead, so the password stays out of your shell
history. Several players can listen to one stream at the same time.

**The caller as title:** the caller goes along in the stream as ICY metadata, like internet radio, so VLC shows e.g.
"DL4FCT - Jens · TG 91 · DMR · ON AIR" as Now Playing (in the window and the playlist). The terminal prints each new
caller too. With `--stdout` there is no title (a pipe has no room for it), only the terminal line.

**The browser and the script at the same time:** no problem, each sends the login on its own.

A player that stops reading (VLC paused for a long time) is dropped after about 1 MB of sound waiting; press play
again and it reconnects.

The sound runs about half a second behind the radio, the same as the web player (a cushion against the 250 ms
between polls).

## Credits

Written by Einstein PD2EMC for the original firmware
([javastraat/esp32_mmdvm_hotspot](https://github.com/javastraat/esp32_mmdvm_hotspot), `tools/hotspot-listen`) and
brought to the CE with thanks. CE changes: Basic auth instead of the session cookie, the CE cross mode names, and the
paused listener drop.

## Licence

The AMBE+2 decoder (DMR, YSF DN, NXDN) in `voice.js` is VA3BPF's and may only be used for **amateur radio**. See
[`../voice-wasm`](../voice-wasm) for the other decoders.
