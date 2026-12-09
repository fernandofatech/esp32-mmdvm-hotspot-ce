#!/usr/bin/env python3
"""
Architecture map of the CE Pocket: the top-down renders of the bare board (cena_pocket.py, views
planta-verso and planta-frente, orthographic, 92 mm across 1920 px) with each circuit block marked.

  python3 arquitetura_img.py <render dir> <output dir>

Writes ce-pocket-arquitetura-{verso,frente}-{en,pt}.png. Needs Pillow.
"""
import os
import sys

from PIL import Image, ImageDraw, ImageFont

LARGURA_MM = 92.0             # the orthographic renders show 92 mm across the image width

# block: (kicad x0, y0, x1, y1), colour, English label, Portuguese label
BLOCOS = {
    "verso": [
        ((9.5, 0.0, 17.0, 5.5), (230, 150, 40), "Antenna (SMA)", "Antena (SMA)"),
        ((12.0, 6.0, 35.0, 24.5), (235, 80, 80), "UHF radio: ADF7021, TCXO, RF filter", "Rádio UHF: ADF7021, TCXO, filtro de RF"),
        ((35.5, 1.5, 48.0, 21.0), (170, 110, 230), "Modem: STM32F103 (MMDVM)", "Modem: STM32F103 (MMDVM)"),
        ((55.5, 19.5, 84.0, 40.0), (60, 150, 240), "ESP32-S3: Wi-Fi, network, screen", "ESP32-S3: Wi-Fi, rede, tela"),
        ((4.5, 8.0, 11.0, 28.5), (240, 200, 60), "Screen connector", "Conector da tela"),
        ((13.0, 27.0, 26.0, 40.0), (90, 200, 120), "micro-SD", "micro-SD"),
        ((48.5, 0.0, 60.0, 17.0), (80, 200, 220), "USB-C + protection", "USB-C + proteção"),
        ((62.5, 7.5, 74.5, 19.0), (255, 140, 60), "Qwiic expansion (I2C) + G3/VSYS pads",
         "Expansão Qwiic (I2C) + pads G3/VSYS"),
        ((28.5, 25.0, 37.2, 31.0), (120, 220, 200), "LED expander (TCA9534, I2C 0x24)",
         "Expansor dos LEDs (TCA9534, I2C 0x24)"),
        ((26.5, 32.6, 39.0, 40.0), (200, 160, 255), "Audio: PAM8302A amp + speaker pads",
         "Áudio: amplificador PAM8302A + pads do alto-falante"),
        ((38.0, 27.0, 53.0, 35.5), (250, 120, 180), "Charger + 3.3 V", "Carga + 3,3 V"),
        ((3.0, 33.5, 11.0, 40.0), (200, 200, 200), "Battery plug", "Plugue da bateria"),
        ((78.5, 5.0, 84.0, 14.0), (160, 220, 90), "ON/OFF", "Liga/desliga"),
    ],
    "frente": [
        ((4.8, 7.1, 54.5, 32.9), (60, 150, 240), "1.9\" screen (170 x 320)", "Tela 1,9\" (170 x 320)"),
        ((61.5, 4.0, 75.5, 18.0), (240, 200, 60), "Knob (turn + push)", "Knob (gira e aperta)"),
        ((17.0, 0.0, 48.5, 6.2), (235, 80, 80), "10 LEDs on the top edge (TX RX NET WIFI AUX LEVEL CHG)",
         "10 LEDs na borda de cima (TX RX NET WIFI AUX LEVEL CHG)"),
        ((60.5, 26.0, 76.0, 32.0), (90, 200, 120), "SCREEN and RESET", "SCREEN e RESET"),
        ((79.0, 4.0, 83.8, 16.5), (170, 110, 230), "SWD pads (modem)", "Pads SWD (modem)"),
    ],
}
TITULO = {
    ("verso", "en"): "CE Pocket v0.2: back of the board, where the circuits are",
    ("verso", "pt"): "CE Pocket v0.2: verso da placa, onde ficam os circuitos",
    ("frente", "en"): "CE Pocket v0.2: front of the board",
    ("frente", "pt"): "CE Pocket v0.2: frente da placa",
}


def fonte(tam):
    for f in ("/System/Library/Fonts/Helvetica.ttc", "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf"):
        if os.path.exists(f):
            return ImageFont.truetype(f, tam)
    return ImageFont.load_default()


def px(lado, kx, ky, w, h):
    e = w / LARGURA_MM
    x = (42.0 - kx) if lado == "verso" else (kx - 42.0)      # the back is seen from behind
    return w / 2 + x * e, h / 2 - (20.0 - ky) * e


def anotar(lado, lingua, origem, destino):
    img = Image.open(origem).convert("RGB")
    w, h = img.size
    k = w / 1920.0                               # everything scales with the render size
    f = fonte(int(40 * k))
    textos = [(en if lingua == "en" else pt) for _, _, en, pt in BLOCOS[lado]]
    medida = ImageDraw.Draw(Image.new("RGB", (1, 1)))
    topo = int(150 * k)
    legenda = int(max(medida.textlength(t, font=f) for t in textos) + 160 * k)
    tela = Image.new("RGB", (w + legenda, h + topo + int(40 * k)), (245, 246, 248))
    tela.paste(img, (0, topo))
    camada = Image.new("RGBA", tela.size, (0, 0, 0, 0))
    d = ImageDraw.Draw(camada)
    fn, ft = fonte(int(36 * k)), fonte(int(56 * k))
    rb = int(30 * k)
    cantos = []
    for n, ((x0, y0, x1, y1), cor, en, pt) in enumerate(BLOCOS[lado], 1):
        ax, ay = px(lado, x0, y0, w, h)
        bx, by = px(lado, x1, y1, w, h)
        r = [min(ax, bx), min(ay, by) + topo, max(ax, bx), max(ay, by) + topo]
        d.rounded_rectangle(r, radius=int(12 * k), fill=cor + (50,), outline=cor + (255,), width=max(2, int(6 * k)))
        cantos.append(r)
    # the numbers go on top of every block, so a neighbour never covers one
    for n, ((x0, y0, x1, y1), cor, en, pt) in enumerate(BLOCOS[lado], 1):
        r = cantos[n - 1]
        # number badge on the block's corner
        cx, cy = r[0] + rb * 0.2, r[1] + rb * 0.2
        d.ellipse([cx - rb, cy - rb, cx + rb, cy + rb], fill=cor + (255,), outline=(255, 255, 255, 255),
                  width=max(2, int(4 * k)))
        d.text((cx, cy), str(n), font=fn, fill=(15, 15, 15, 255), anchor="mm")
        # legend line
        ly = topo + int(40 * k) + (n - 1) * int(min(110, (h - 80) / len(BLOCOS[lado])) * k / k)
        lx = w + int(60 * k)
        d.ellipse([lx - rb, ly - rb, lx + rb, ly + rb], fill=cor + (255,))
        d.text((lx, ly), str(n), font=fn, fill=(15, 15, 15, 255), anchor="mm")
        d.text((lx + rb + int(22 * k), ly), en if lingua == "en" else pt, font=f, fill=(20, 20, 20, 255), anchor="lm")
    d.text((tela.size[0] / 2, topo / 2), TITULO[(lado, lingua)], font=ft, fill=(25, 25, 25, 255), anchor="mm")
    tela = Image.alpha_composite(tela.convert("RGBA"), camada).convert("RGB")
    tela.save(destino, optimize=True)
    print("wrote", destino)


def main():
    src, out = sys.argv[1], sys.argv[2]
    os.makedirs(out, exist_ok=True)
    for lado in ("verso", "frente"):
        for lingua in ("en", "pt"):
            anotar(lado, lingua, os.path.join(src, f"ce-pocket-impressa-planta-{lado}.png"),
                   os.path.join(out, f"ce-pocket-arquitetura-{lado}-{lingua}.png"))


if __name__ == "__main__":
    main()
