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

The charge is read from the cell voltage, and every unit reads it a little differently: the ESP32 ADC
and the voltage divider have tolerances. A freshly charged unit could show *86 %*. Each unit therefore
keeps one correction factor, and there are three ways to get it:

- **By itself:** after 3 hours or more on USB the charge is complete. When you unplug, the hotspot
  waits 2 minutes, averages a minute of readings and takes them as full. It does this after every long
  charge and averages with the previous value, so it follows the cell as it ages.
- **Battery is full:** to do it now, charge it full, unplug USB and choose *Battery is full
  (calibrate)* in the knob menu, the button on the web *System* page, or `set batcal full` in the
  [console](console.md). It takes about 3 minutes; keep USB out.
- **With a multimeter (most exact):** on battery, measure the cell and type `set batcal 4.07` (your
  reading) in the console. The automatic calibration never overrides it.

Readings taken while the hotspot transmits are left out: the voltage drops under the higher current,
and the charge used to fall a few % on every call. `get batcal`, the *System* page and `status` →
`battery.cal` / `battery.cal_src` show the factor and where it came from. `set batcal default` (or
*Reset to default* on the web page) goes back to no correction. The factor is stored with the
hardware settings (NVS `hwcal`, the same as the original firmware), so a factory reset keeps it.

### Empty battery

When the cell reaches 3.30 V (0 %) for 20 seconds on battery, the hotspot shows "Empty, shutting down", logs it, sends `battery_shutdown` over MQTT and goes into deep sleep, with the modem held in reset. Running the cell flat would only end in a loop of restarts. To bring it back, connect USB and press either button.

Without a cell (a bare board on USB) the hotspot shows **USB** and gives no battery warnings. On a computer port, USB is detected by the port itself, so a full cell on a computer always shows USB. On a wall charger the voltage still decides.

## More battery

- Screen: knob menu → *Brightness* (high, medium, low; saved), *Battery saver*, *Screen off* (turn or push the knob to wake it) or *Screen timeout* (also on the web dashboard).
- Services you do not use (MQTT, DAPNET, Telegram, WireGuard): leave them off.
- RF power: the lowest value that reaches your radio is plenty for a pocket hotspot.
