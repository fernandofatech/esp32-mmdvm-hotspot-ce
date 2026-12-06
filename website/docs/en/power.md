# Power and battery

The hotspot runs a long time on its battery when it is not working hard. Three profiles:

| Profile | CPU | Wi-Fi | Use it when |
|---|---|---|---|
| `performance` | 240 MHz always | never sleeps | Plugged in, lowest latency |
| `balanced` (default) | 240 MHz while busy, 80 MHz idle | light modem sleep | Everyday use |
| `saver` | as balanced | deep sleep while idle | Long battery days. The first packets of a call can arrive late: in our tests network audio had more gaps |

*Busy* means a call on the radio or from the network, someone using the web page or the console,
or an update. After 20 seconds without any of that the hotspot is *idle*.

Change it with `power saver` on the console. `status` shows the profile, the CPU clock and whether
the hotspot is idle.

## More battery

- Screen: knob menu → *Brightness* (high, medium, low), *Screen off* (turn or push the knob to wake it) or *Screen timeout* (also on the web dashboard).
- Services you do not use (MQTT, DAPNET, Telegram, WireGuard): leave them off.
- RF power: the lowest value that reaches your radio is plenty for a pocket hotspot.
