"""Esquema elétrico da CE Lite, gerado da mesma lista de ligações da placa.

Cada peça é o símbolo da biblioteca oficial do KiCad; cada pino ligado ganha um toco
de fio e um rótulo com o nome da rede, e os pinos livres ganham o X de não ligado.
Uso: python3 gerar_esquema.py ce-lite-ligacoes.tsv ce-lite.kicad_sch
(precisa das bibliotecas de símbolos do KiCad em KICAD_SYM).
"""
import math
import os
import sys
import uuid

KICAD_SYM = os.environ.get(
    "KICAD_SYM", os.path.expanduser("~/Applications/KiCad/KiCad.app/Contents/SharedSupport/symbols"))
PROJETO = "ce-lite"
RAIZ_UUID = str(uuid.uuid5(uuid.NAMESPACE_DNS, "ce-lite-v1-raiz"))


# ------------------------------------------------------------------ S-expressions
def tokens(s):
    i, n = 0, len(s)
    while i < n:
        c = s[i]
        if c in " \t\r\n":
            i += 1
        elif c in "()":
            yield c
            i += 1
        elif c == '"':
            j = i + 1
            buf = []
            while s[j] != '"':
                if s[j] == "\\":
                    buf.append(s[j:j + 2]); j += 2
                else:
                    buf.append(s[j]); j += 1
            yield ("str", "".join(buf))
            i = j + 1
        else:
            j = i
            while j < n and s[j] not in ' \t\r\n()"':
                j += 1
            yield s[i:j]
            i = j


def ler(s):
    pilha = [[]]
    for t in tokens(s):
        if t == "(":
            pilha.append([])
        elif t == ")":
            x = pilha.pop()
            pilha[-1].append(x)
        else:
            pilha[-1].append(t)
    return pilha[0][0]


def escrever(x, nivel=0):
    tab = "\t" * nivel
    if isinstance(x, tuple):
        return '"' + x[1] + '"'
    if not isinstance(x, list):
        return str(x)
    simples = all(not isinstance(e, list) for e in x)
    if simples:
        return tab + "(" + " ".join(escrever(e) for e in x) + ")"
    partes = [tab + "(" + " ".join(escrever(e) for e in x if not isinstance(e, list))]
    for e in x:
        if isinstance(e, list):
            partes.append(escrever(e, nivel + 1))
    partes.append(tab + ")")
    return "\n".join(partes)


def s(v):
    return ("str", v)


def nome(x):
    return x[1][1] if isinstance(x[1], tuple) else x[1]


_cache = {}


def simbolo(lib_id):
    lib, nm = lib_id.split(":")
    if lib not in _cache:
        _cache[lib] = ler(open(os.path.join(KICAD_SYM, lib + ".kicad_sym"), encoding="utf-8").read())
    for e in _cache[lib]:
        if isinstance(e, list) and e[0] == "symbol" and nome(e) == nm:
            if any(isinstance(f, list) and f[0] == "extends" for f in e):
                raise SystemExit(f"{lib_id} usa extends; escolha outro símbolo")
            copia = [e[0], s(lib_id)] + e[2:]
            return copia
    raise SystemExit(f"símbolo não encontrado: {lib_id}")


def pinos(sym):
    """[(numero, x, y, angulo)] de todas as unidades."""
    out = []

    def anda(x):
        for e in x:
            if isinstance(e, list):
                if e[0] == "pin":
                    at = next(f for f in e if isinstance(f, list) and f[0] == "at")
                    num = next(f for f in e if isinstance(f, list) and f[0] == "number")
                    out.append((num[1][1], float(at[1]), float(at[2]), float(at[3])))
                else:
                    anda(e)
    anda(sym)
    return out


# ------------------------------------------------------------------ peças
PECAS = {
    # ref: (lib_id, valor, footprint, posição no esquema (mm))
    "J1": ("Connector_Generic:Conn_01x22", "DevKit J1",
           "Connector_PinSocket_2.54mm:PinSocket_1x22_P2.54mm_Vertical", (55, 75)),
    "J3": ("Connector_Generic:Conn_01x22", "DevKit J3",
           "Connector_PinSocket_2.54mm:PinSocket_1x22_P2.54mm_Vertical", (55, 150)),
    "J2": ("Connector_Generic:Conn_02x20_Odd_Even", "MMDVM_HS modem",
           "Connector_PinHeader_2.54mm:PinHeader_2x20_P2.54mm_Vertical", (160, 90)),
    "J4": ("Connector_Generic:Conn_01x08", "TFT 1.9in SPI",
           "Connector_PinSocket_2.54mm:PinSocket_1x08_P2.54mm_Vertical", (160, 160)),
    "SW1": ("Device:RotaryEncoder_Switch", "EC11E (knob)",
            "Rotary_Encoder:RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm", (240, 50)),
    "SW2": ("Switch:SW_Push", "NEXT", "Button_Switch_THT:SW_PUSH_6mm", (240, 85)),
    "D1": ("Device:LED", "LED", "LED_THT:LED_D3.0mm", (240, 115)),
    "R1": ("Device:R", "1k", "Resistor_THT:R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal", (220, 115)),
    "C1": ("Device:C_Polarized", "100uF 10V", "Capacitor_THT:CP_Radial_D5.0mm_P2.00mm", (215, 150)),
    "C2": ("Device:C", "100nF", "Capacitor_THT:C_Disc_D5.0mm_W2.5mm_P2.50mm", (230, 150)),
}
FUROS = {f"H{i}": v for i, v in ((1, "M2.5 modem"), (2, "M2.5 modem"), (3, "M2.5 modem"), (4, "M2.5 modem"),
                                  (5, "M3 case"), (6, "M3 case"), (7, "M3 case"))}
FURO_FP = {"M2.5 modem": "MountingHole:MountingHole_2.7mm_M2.5", "M3 case": "MountingHole:MountingHole_3.2mm_M3"}
for i, (ref, v) in enumerate(FUROS.items()):
    PECAS[ref] = ("Mechanical:MountingHole", v, FURO_FP[v], (200 + 11 * (i % 9), 180))

NOTAS = [
    ((20, 22), "ESP32-S3-DevKitC-1 N16R8 (or a clone with the same 2x22 pinout), USB down. J1 pin 1 = 3V3, J3 pin 1 = GND.", 1.8),
    ((20, 26), "J1: 4/5 = knob A/B, 6 = NEXT, 7 = LED, 15-18 = modem RESET/BOOT0/TX/RX, 9-14 = TFT. Knob push = GPIO0 (J3-14).", 1.5),
    ((125, 22), "MMDVM_HS SIMPLEX MODEM (Pi Zero size, plugs in, antenna up). 3V3 + 5V like a Raspberry Pi.", 1.8),
    ((125, 26), "UART 115200: ESP TX(17)->pin 8, pin 10->ESP RX(18). BOOT0 = pin 38 (GPIO16), RESET = pin 40 (GPIO15).", 1.5),
    ((125, 140), "1.9in IPS ST7789 170x320 SPI module, 8 pins: GND VCC SCL SDA RES DC CS BLK (check the order on yours).", 1.5),
    ((200, 30), "Pin map = src/boards/board_ce_lite.h in the firmware (build env ce-lite).", 1.5),
]


def carregar_ligacoes(tsv):
    lig = {}
    for linha in open(tsv, encoding="utf-8"):
        ref, pad, rede = linha.rstrip("\n").split("\t")
        lig.setdefault(ref, {})[pad] = rede
    return lig


def u(*partes):
    return str(uuid.uuid5(uuid.NAMESPACE_DNS, "ce-lite:" + ":".join(map(str, partes))))


def efeitos(tam=1.27, esconder=False, just=None):
    e = ["effects", ["font", ["size", tam, tam]]]
    if just:
        e.append(["justify"] + just)
    if esconder:
        e.append(["hide", "yes"])
    return e


def prop(chave, valor, xy, esconder=False, ang=0):
    return ["property", s(chave), s(valor), ["at", xy[0], xy[1], ang], efeitos(esconder=esconder)]


def main():
    lig = carregar_ligacoes(sys.argv[1])
    saida = sys.argv[2]
    usados = {}
    corpo = []
    for ref, (lib_id, valor, fp, (X, Y)) in PECAS.items():
        X, Y = round(round(X / 2.54) * 2.54, 2), round(round(Y / 2.54) * 2.54, 2)   # grade de 100 mil
        sym = usados.setdefault(lib_id, simbolo(lib_id))
        redes = lig.get(ref, {})
        mec = lib_id.startswith("Mechanical:") or ref.startswith(("TP", "JP"))   # sem peça para comprar
        inst = ["symbol", ["lib_id", s(lib_id)], ["at", X, Y, 0], ["unit", 1],
                ["exclude_from_sim", "no"], ["in_bom", "no" if mec else "yes"], ["on_board", "yes"],
                ["in_pos_files", "no" if mec else "yes"], ["dnp", "no"],
                ["uuid", s(u(ref))],
                prop("Reference", ref, (X, Y - 4 if lib_id.startswith("Mech") else Y - 3), False),
                prop("Value", valor, (X, Y + (3 if lib_id.startswith("Mech") else 3.5)), lib_id.startswith("Mech")),
                prop("Footprint", fp, (X, Y), True),
                prop("Datasheet", "~", (X, Y), True)]
        for num, px, py, ang in pinos(sym):
            inst.append(["pin", s(num), ["uuid", s(u(ref, "pin", num))]])
            cx, cy = X + px, Y - py
            rad = math.radians(ang)
            dx, dy = round(-math.cos(rad), 6), round(math.sin(rad), 6)   # para fora do corpo
            if num in redes:
                ex, ey = round(cx + 2.54 * dx, 4), round(cy + 2.54 * dy, 4)
                corpo.append(["wire", ["pts", ["xy", round(cx, 4), round(cy, 4)], ["xy", ex, ey]],
                              ["stroke", ["width", 0], ["type", "solid"]], ["uuid", s(u(ref, "w", num))]])
                if dx < -0.5:
                    a, j = 180, ["right", "bottom"]
                elif dx > 0.5:
                    a, j = 0, ["left", "bottom"]
                elif dy < -0.5:
                    a, j = 90, ["left", "bottom"]
                else:
                    a, j = 270, ["right", "bottom"]
                jg = ["right"] if a == 180 else ["left"] if a == 0 else ["right"] if a == 270 else ["left"]
                corpo.append(["global_label", s(redes[num]), ["shape", "passive"], ["at", ex, ey, a],
                              ["fields_autoplaced", "yes"], efeitos(just=jg), ["uuid", s(u(ref, "l", num))],
                              ["property", s("Intersheetrefs"), s("${INTERSHEET_REFS}"), ["at", ex, ey, 0],
                               efeitos(esconder=True)]])
            else:
                corpo.append(["no_connect", ["at", round(cx, 4), round(cy, 4)], ["uuid", s(u(ref, "nc", num))]])
        sobra = set(redes) - {p[0] for p in pinos(sym)}
        if sobra:
            raise SystemExit(f"{ref}: pads {sobra} não existem no símbolo {lib_id}")
        inst.append(["instances", ["project", s(PROJETO), ["path", s("/" + RAIZ_UUID),
                                                          ["reference", s(ref)], ["unit", 1]]]])
        corpo.insert(0, inst)
    for (x, y), t, tam in NOTAS:
        corpo.append(["text", s(t), ["exclude_from_sim", "no"], ["at", x, y, 0],
                      efeitos(tam, just=["left", "bottom"]), ["uuid", s(u("nota", t))]])
    doc = ["kicad_sch", ["version", 20250114], ["generator", s("eeschema")], ["generator_version", s("9.0")],
           ["uuid", s(RAIZ_UUID)], ["paper", s("A4")],
           ["title_block", ["title", s("ESP32 MMDVM Hotspot CE - Base board")], ["date", s("2026-12-08")],
            ["rev", s("v1.0")], ["company", s("ESP32 MMDVM Hotspot Community Edition")],
            ["comment", 1, s("Open hardware: CERN-OHL-S-2.0")],
            ["comment", 2, s("github.com/fernandofatech/esp32-mmdvm-hotspot-ce")]],
           ["lib_symbols"] + list(usados.values())] + corpo + [
        ["sheet_instances", ["path", s("/"), ["page", s("1")]]], ["embedded_fonts", "no"]]
    open(saida, "w", encoding="utf-8").write(escrever(doc) + "\n")
    print(f"esquema salvo em {saida}: {len(PECAS)} símbolos")


main()
