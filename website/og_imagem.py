"""Gera as imagens de compartilhamento (Open Graph, 1200x630) do site.

Uso: python3 website/og_imagem.py   (precisa de Pillow; fontes do macOS)
Saída: website/docs/assets/og/*.jpg
"""
from pathlib import Path
from PIL import Image, ImageDraw, ImageFilter, ImageFont

AQUI = Path(__file__).parent
SAIDA = AQUI / "docs/assets/og"
FOTO = AQUI / "docs/assets/pocket/hero.jpg"
LOGO = AQUI / "docs/assets/logo.png"
FONTE = "/System/Library/Fonts/Avenir Next.ttc"
W, H = 1200, 630
NAVY_ESCURO, NAVY = (6, 20, 38), (19, 49, 92)
LARANJA, CINZA = (255, 180, 84), (196, 210, 228)

TEXTOS = {
    "hotspot-en": dict(
        sobre="COMMUNITY FIRMWARE FOR AMATEUR RADIO",
        titulo=["ESP32 MMDVM", "Hotspot CE"],
        linhas=["DMR, YSF, D-Star, P25 and NXDN on an ESP32-S3.",
                "Every Homebrew network. Installs from the browser."],
        chips=["DMR", "YSF", "D-Star", "P25", "NXDN"]),
    "hotspot-pt": dict(
        sobre="FIRMWARE COMUNITÁRIO PARA RADIOAMADOR",
        titulo=["ESP32 MMDVM", "Hotspot CE"],
        linhas=["DMR, YSF, D-Star, P25 e NXDN num ESP32-S3.",
                "Todas as redes Homebrew. Instala pelo navegador."],
        chips=["DMR", "YSF", "D-Star", "P25", "NXDN"]),
    "pocket-en": dict(
        sobre="A COMMUNITY HARDWARE PROJECT",
        titulo=["CE Pocket"],
        linhas=["A whole DMR hotspot on one 84 x 40 mm board:",
                "ESP32-S3, MMDVM modem, 1.9\" screen, battery."],
        chips=["4 layers", "USB-C", "Qwiic", "micro-SD"]),
    "pocket-pt": dict(
        sobre="UM PROJETO DE HARDWARE DA COMUNIDADE",
        titulo=["CE Pocket"],
        linhas=["Um hotspot DMR inteiro numa placa de 84 x 40 mm:",
                "ESP32-S3, modem MMDVM, tela de 1,9\", bateria."],
        chips=["4 camadas", "USB-C", "Qwiic", "micro-SD"]),
    "lite-en": dict(
        foto="docs/assets/lite/hero.jpg",
        sobre="A COMMUNITY HARDWARE PROJECT",
        titulo=["CE Lite"],
        linhas=["The lowest cost hotspot: three ready-made modules",
                "on a simple board, in a case that stands on the desk."],
        chips=["US$ 24-45", "through hole", "3D printed case"]),
    "lite-pt": dict(
        foto="docs/assets/lite/hero.jpg",
        sobre="UM PROJETO DE HARDWARE DA COMUNIDADE",
        titulo=["CE Lite"],
        linhas=["O hotspot mais barato: três módulos prontos numa",
                "placa simples, numa caixa que fica em pé na mesa."],
        chips=["US$ 24-45", "peças de furo", "caixa 3D"]),
    "max-en": dict(
        foto="docs/assets/max/hero.jpg",
        sobre="A COMMUNITY HARDWARE PROJECT",
        titulo=["CE Max"],
        linhas=["The desk hotspot with a 4\" touch screen:",
                "ready-made modules, no board to order."],
        chips=["4\" touch", "no custom PCB", "3D printed case"]),
    "max-pt": dict(
        foto="docs/assets/max/hero.jpg",
        sobre="UM PROJETO DE HARDWARE DA COMUNIDADE",
        titulo=["CE Max"],
        linhas=["O hotspot de mesa com tela de 4\" e toque:",
                "só módulos prontos, sem placa para fabricar."],
        chips=["toque 4\"", "sem placa", "caixa 3D"]),
}


def fonte(tam, peso=0):
    return ImageFont.truetype(FONTE, tam, index=peso)  # 0 Bold, 5 Medium, 7 Regular, 2 Demi


def fundo(foto_arq=FOTO):
    base = Image.new("RGB", (W, H), NAVY_ESCURO)
    g = Image.linear_gradient("L").rotate(90).resize((W, H))  # escuro à esquerda
    base = Image.composite(Image.new("RGB", (W, H), NAVY), base, g)
    # foto do aparelho à direita, com a borda esquerda dissolvida no azul
    foto = Image.open(foto_arq).convert("RGB")
    alt = 650
    foto = foto.resize((round(foto.width * alt / foto.height), alt), Image.LANCZOS)
    foto = foto.crop((250, 10, 250 + 600, 10 + H))
    mascara = Image.new("L", foto.size, 255)
    d = ImageDraw.Draw(mascara)
    for x in range(150):
        d.line([(x, 0), (x, H)], fill=int(255 * (x / 150) ** 1.4))
    base.paste(foto, (W - foto.width, 0), mascara)
    return base


def desenhar(nome, t):
    im = fundo(AQUI / t["foto"] if "foto" in t else FOTO)
    d = ImageDraw.Draw(im)
    x, y = 64, 70
    d.text((x, y), t["sobre"], font=fonte(22, 2), fill=LARANJA)
    y += 48
    tam = 70 if len(t["titulo"]) > 1 else 92
    for linha in t["titulo"]:
        d.text((x, y), linha, font=fonte(tam, 0), fill="white")
        y += int(tam * 1.08)
    y += 18
    for linha in t["linhas"]:
        d.text((x, y), linha, font=fonte(23, 5), fill=CINZA)
        y += 33
    y += 26
    cx = x
    for c in t["chips"]:
        f = fonte(21, 2)
        w = d.textlength(c, font=f) + 30
        d.rounded_rectangle([cx, y, cx + w, y + 40], 20, outline=(70, 110, 160), width=2,
                            fill=(11, 37, 69))
        d.text((cx + 15, y + 6), c, font=f, fill="white")
        cx += w + 10
    # rodapé: logo + domínio
    if LOGO.exists():
        lg = Image.open(LOGO).convert("RGBA")
        lg.thumbnail((44, 44))
        im.paste(lg, (x, H - 76), lg)
        d.text((x + 56, H - 70), "hotspot.moretes.com", font=fonte(24, 2), fill="white")
    else:
        d.text((x, H - 70), "hotspot.moretes.com", font=fonte(24, 2), fill="white")
    SAIDA.mkdir(parents=True, exist_ok=True)
    im.save(SAIDA / f"{nome}.jpg", quality=88, optimize=True, progressive=True)


if __name__ == "__main__":
    for nome, t in TEXTOS.items():
        desenhar(nome, t)
        print(SAIDA / f"{nome}.jpg")
