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

## Battery

The *System* page shows the voltage, the charge and, after about 10 minutes on battery, an estimate
of the time left (*~3h20 left*). The console has it too: `status` → `battery.remaining_min`.

- **Battery saver** (knob menu, on by default): on battery the *high* brightness becomes *medium*;
  it goes back to high when you plug the cable in.
- **Warnings** at 15 % and 5 %: a message on the screen, a line in the log and, when MQTT is on, an
  event.

### Calibration

The charge is read from the cell voltage, and every unit reads it a little differently: the ADC and
the voltage divider have tolerances, and a full cell drops below 4.2 V as soon as the hotspot draws
current from it. So a freshly charged unit could show *86 %*.

- **By itself:** after 3 hours or more on USB the charge is complete. When you unplug, the hotspot
  waits 2 minutes and takes the voltage it settles at as its own 100 %. It learns again after each
  long charge, so it follows the cell as it ages. The log shows *[Battery] Full charge learned*.
- **With a multimeter (optional):** on battery, measure the cell and type `set batcal 4.07` (your
  reading) in the [console](console.md). That corrects the ADC of this board.
- `get batcal` shows both; `status` → `battery.full_v` is the 100 % point in use; `set batcal default`
  forgets the calibration.

## More battery

- Screen: knob menu → *Brightness* (high, medium, low; saved), *Battery saver*, *Screen off* (turn or push the knob to wake it) or *Screen timeout* (also on the web dashboard).
- Services you do not use (MQTT, DAPNET, Telegram, WireGuard): leave them off.
- RF power: the lowest value that reaches your radio is plenty for a pocket hotspot.
