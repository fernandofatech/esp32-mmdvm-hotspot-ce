#!/usr/bin/env python3
"""
Part map of the CE Pocket: two SVG drawings (front and back) with the parts a builder looks for,
placed from the factory position file, so they always match the board.

  python3 mapa_pecas.py            -> img/ce-pocket-mapa-frente.svg, img/ce-pocket-mapa-verso.svg

Standard library only.
"""
import csv
import os

HERE = os.path.dirname(os.path.abspath(__file__))
X0, X1, Y0, Y1 = 100.0, 184.0, 100.0, 140.0          # board outline (Edge.Cuts), mm
S = 9.0                                             # px per mm
PAD = 110                                           # top/bottom margin
SIDE = 500                                          # label columns left and right

# ref: (label, width mm, height mm, label side)
PARTS = {
    "top": {
        "SW10": ("Knob (EC11E, push = menu)", 12.5, 13.5, "up"),
        "D42-D41": ("10 LEDs: TX RX NET WIFI AUX L1-L4 CHG", 31.0, 1.6, "down"),
        "SW12": ("SCREEN button", 5.4, 5.4, "down"),
        "SW13": ("RESET button", 5.4, 5.4, "down"),
    },
    "bottom": {
        "J10": ("SMA antenna (UHF)", 6.5, 9.5, "up"),
        "J11": ("Screen flex connector (FPC 30p)", 4.5, 20.0, "up"),
        "U1": ("ADF7021 radio", 7.0, 7.0, "up"),
        "U2": ("STM32 modem", 9.0, 9.0, "up"),
        "U10": ("ESP32-S3 module", 25.5, 18.0, "up"),
        "U12": ("Charger TP4054", 3.0, 3.0, "down"),
        "U13": ("3.3 V regulator", 3.0, 3.0, "down"),
        "J12": ("USB-C", 9.0, 7.5, "down"),
        "J13": ("Battery plug (PicoBlade 1.25)", 6.0, 4.5, "down"),
        "J14": ("micro-SD", 12.0, 11.5, "down"),
        "SW11": ("ON/OFF switch", 3.5, 7.0, "up"),
        "J15": ("Qwiic I2C (expansion)", 6.0, 4.5, "up"),
        "U14": ("LED expander TCA9534 (0x24)", 5.0, 6.4, "down"),
        "U15": ("Audio amp PAM8302A (SPK+/SPK-)", 3.0, 3.0, "down"),
    },
}

COLORS = {"top": "#1f6f43", "bottom": "#1f4f6f"}


def load():
    pos = {}
    with open(os.path.join(HERE, "fab", "posicao-kicad.csv")) as f:
        for r in csv.DictReader(f):
            pos[r["Ref"]] = (float(r["PosX"]), -float(r["PosY"]), float(r["Rot"]), r["Side"])
    return pos


def svg(side, pos):
    bw, bh = (X1 - X0) * S, (Y1 - Y0) * S
    w, h = bw + 2 * SIDE, bh + 2 * PAD
    mirror = side == "bottom"                         # the back is seen from behind

    def px(x, y):
        bx = (X1 - x) if mirror else (x - X0)
        return SIDE + bx * S, PAD + (y - Y0) * S

    out = [f'<svg xmlns="http://www.w3.org/2000/svg" width="{w:.0f}" height="{h:.0f}" '
           f'viewBox="0 0 {w:.0f} {h:.0f}" font-family="Helvetica, Arial, sans-serif">',
           '<rect width="100%" height="100%" fill="#ffffff"/>',
           f'<rect x="{SIDE}" y="{PAD}" width="{bw:.0f}" height="{bh:.0f}" rx="18" '
           f'fill="{COLORS[side]}" stroke="#0b2b1b" stroke-width="3"/>',
           f'<text x="{w/2:.0f}" y="50" text-anchor="middle" font-size="30" font-weight="bold" fill="#222">'
           f'CE Pocket v0.2: {"front (screen side)" if side == "top" else "back (seen from behind)"}</text>',
           f'<text x="{w/2:.0f}" y="{h-34:.0f}" text-anchor="middle" font-size="20" fill="#555">'
           '84 x 40 mm. Positions from the factory position file (fab/posicao-kicad.csv).</text>']
    if side == "top":
        sx0, sy0 = px(104.8, 107.1)                   # TELA in gerar_pocket.py
        sx1, sy1 = px(154.52, 132.9)
        out.append(f'<rect x="{sx0:.0f}" y="{sy0:.0f}" width="{sx1-sx0:.0f}" height="{sy1-sy0:.0f}" rx="8" '
                   'fill="#111" fill-opacity="0.55" stroke="#ddd" stroke-dasharray="10 8" stroke-width="2"/>')
        out.append(f'<text x="{(sx0+sx1)/2:.0f}" y="{(sy0+sy1)/2-6:.0f}" text-anchor="middle" font-size="24" '
                   'fill="#eee">1.9" screen</text>')
        out.append(f'<text x="{(sx0+sx1)/2:.0f}" y="{(sy0+sy1)/2+24:.0f}" text-anchor="middle" font-size="18" '
                   'fill="#ccc">taped on; its flex goes to J11 on the back</text>')
    boxes = []
    for ref, (label, pw, ph, _) in PARTS[side].items():
        if "-" in ref:                                # a row of parts: "first-last", drawn as one box
            a, b = (pos[r] for r in ref.split("-"))
            x, y, rot = (a[0] + b[0]) / 2, (a[1] + b[1]) / 2, a[2]
        else:
            x, y, rot, _s = pos[ref]
        if int(round(rot)) % 180 != 0:
            pw, ph = ph, pw
        cx, cy = px(x, y)
        boxes.append((ref, label, cx, cy, pw * S, ph * S))
        out.append(f'<rect x="{cx-pw*S/2:.0f}" y="{cy-ph*S/2:.0f}" width="{pw*S:.0f}" height="{ph*S:.0f}" '
                   'rx="4" fill="#f4c542" fill-opacity="0.85" stroke="#7a5a00" stroke-width="2"/>')
    mid = SIDE + bw / 2
    if side == "top":                                 # every front part is on the right
        cols = {"R": boxes, "L": []}
    else:
        cols = {"L": [b for b in boxes if b[2] < mid], "R": [b for b in boxes if b[2] >= mid]}
    for col, items in cols.items():
        items.sort(key=lambda b: b[3])
        n = len(items)
        if not n:
            continue
        step = min(56, (bh + 40) / max(n, 1))
        y0 = PAD + bh / 2 - step * (n - 1) / 2
        for k, (ref, label, cx, cy, pw, ph) in enumerate(items):
            ty = y0 + k * step
            if col == "R":
                ex = cx + pw / 2
                tx = SIDE + bw + 24
                anchor = "start"
            else:
                ex = cx - pw / 2
                tx = SIDE - 24
                anchor = "end"
            out.append(f'<polyline points="{ex:.0f},{cy:.0f} {tx + (-8 if col == "R" else 8):.0f},{ty:.0f}" '
                       'fill="none" stroke="#333" stroke-width="1.8"/>')
            out.append(f'<circle cx="{ex:.0f}" cy="{cy:.0f}" r="4" fill="#333"/>')
            out.append(f'<text x="{tx:.0f}" y="{ty+6:.0f}" text-anchor="{anchor}" font-size="19" fill="#111">'
                       f'<tspan font-weight="bold">{ref}</tspan> {label}</text>')
    out.append("</svg>")
    return "\n".join(out)


def main():
    pos = load()
    for side, name in (("top", "frente"), ("bottom", "verso")):
        path = os.path.join(HERE, "img", f"ce-pocket-mapa-{name}.svg")
        with open(path, "w") as f:
            f.write(svg(side, pos))
        print("wrote", path)


if __name__ == "__main__":
    main()
