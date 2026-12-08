# Diagnostics

## `diag`: the quick check

```text
--- diagnosis ---
Wi-Fi     OK  HomeWiFi, -48 dBm (good), IP 192.168.1.25
DNS       OK  2001.master.brandmeister.network -> 44.131.4.1 (12 ms)
Network   OK  BrandMeister, state connected
Latency   OK  24 ms (min 22, max 61), 32/33 pings answered
Audio     OK  11 calls, 879 frames, 0 underruns, 0 dropped, 0 overlapping ignored
Modem     OK  MMDVM_HS_Hat-v1.5.2 20201108 14.7456MHz ADF7021 FW by CA6JAU
Memory    OK  63 KB free internal (min 59 KB), 8060 KB PSRAM
-----------------
```

`!!` marks something worth a look. Each line:

| Line | Look at |
|---|---|
| Wi-Fi | Signal: better than −60 dBm is good, below −72 dBm expect audio gaps |
| DNS | Whether the master's name resolves. A failure here is your internet or DNS, not the network |
| Network | Login state, and the step and age of the last refusal (see [Networks](networks.md#login-problems)) |
| Latency | Ping time to the master. Above 250 ms the network is far or the internet is busy |
| Audio | *Underruns*: the modem ran out of voice frames in the middle of a call (choppy audio). *Dropped*: our queue overflowed. *Overlapping*: a second stream arrived while one was playing and was ignored |
| Modem | The MMDVM_HS firmware version. "no answer" means the hat is not talking to the ESP32 |
| Memory | Lowest free internal RAM since boot. Below 20 KB things start to fail |
| Security | Packets from addresses other than the master were ignored |

## `stats`: the counters

`stats` prints JSON with everything since boot:

| Field | Meaning |
|---|---|
| `server`, `master_ip`, `connected_s` | Where, which address, connected for how long |
| `login_attempts`, `connects`, `login_failures`, `reconnects`, `timeouts`, `naks`, `last_nak` | Login history |
| `dns_failures` | Name lookups of the master that failed |
| `pings`, `pongs`, `rtt_ms`, `rtt_min_ms`, `rtt_max_ms` | Keep-alive and round trip time |
| `rx_packets`, `tx_packets`, `tx_errors` | Packets from and to the master |
| `foreign_packets` | Packets from other addresses (ignored) |
| `net_calls`, `net_frames` | Calls and voice frames received from the network |
| `net_queue_drops`, `net_contention` | Frames lost to a full queue, overlapping streams ignored |
| `modem_underruns`, `modem_status_timeouts`, `modem_queue_max` | Audio gaps on the radio, modem status replies that never came, modem queue size |

## Logs

- Console: `log on` for the live log, `logs 100` for the last lines.
- Web page: *Serial Monitor*.
- MQTT: every call and event is published when MQTT is configured.

## Network jitter test

!!! tip "Requested by users"
    Is your internet good enough for DMR? The hotspot pings the DMR master once a second for 30
    seconds and answers in plain words.

Start it on the web page (**Information → System Status**, card **Diagnostics**, *Run jitter test*)
or with `jitter` on the serial console: the result follows after about 30 seconds, and
`jitter result` shows it again later.

```text
--- jitter test, 2001.master.brandmeister.network ---
Round trip  min 22 ms, avg 31 ms, max 64 ms
Jitter      4.2 ms (average change between consecutive pings)
Lost        0 of 30 pings (0.0 %)
Verdict     good for voice
```

| Verdict | When |
|---|---|
| Good for voice | Under 2 % lost, average under 200 ms and jitter under 40 ms |
| May sound robotic | Up to 10 % lost, average up to 400 ms or jitter up to 100 ms |
| Bad | Worse than that, or no answer at all |

*Jitter* is how much the round trip changes from one ping to the next. The hotspot buffers a little
audio, so a steady path matters more than a fast one. Run the test while nobody is talking. It needs
a connection to a Homebrew master (not on an ESP-NOW relay).

## Support file

!!! tip "Requested by users"
    One file with everything needed to help you, safe to share.

**Information → System Status → Diagnostics → Download support file** downloads
`support-<callsign>-<version>-<date>.txt` with the version, board, uptime and reset reason, the
output of `status`, `diag` and `stats`, the last jitter test, the APRS state, every setting and the
recent log. Every password, key and token (Wi-Fi, web, DMR, MQTT, Telegram, DAPNET, WireGuard, OTA)
is replaced by *(set, redacted)*: by name pattern and by a fixed list, so a setting added later is
covered too. The file still holds your callsign, DMR ID, Wi-Fi network names, location and IP
addresses: read it before posting it in public and remove what you prefer. `support` on the console
prints the same text.

## Reporting a problem

Please attach the output of `status`, `diag` and `stats`, and `logs 100` from around the moment it
happened, to the [issue](https://github.com/fernandofatech/esp32-mmdvm-hotspot-ce/issues/new/choose).
They contain no passwords. Remove your IP addresses if you prefer.
The easiest way: attach the [support file](diagnostics.md) described above, it holds all of this.
