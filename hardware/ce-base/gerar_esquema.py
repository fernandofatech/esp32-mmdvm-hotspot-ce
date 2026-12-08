"""Esquema elétrico da CE Base, gerado da mesma lista de ligações da placa.

Cada peça é o símbolo da biblioteca oficial do KiCad; cada pino ligado ganha um toco
de fio e um rótulo com o nome da rede, e os pinos livres ganham o X de não ligado.
Uso: python3 gerar_esquema.py ce-base-ligacoes.tsv ce-base.kicad_sch
(precisa das bibliotecas de símbolos do KiCad em KICAD_SYM).
"""
import math
import os
import sys
import uuid

KICAD_SYM = os.environ.get(
    "KICAD_SYM", os.path.expanduser("~/Applications/KiCad/KiCad.app/Contents/SharedSupport/symbols"))
PROJETO = "ce-base"
RAIZ_UUID = str(uuid.uuid5(uuid.NAMESPACE_DNS, "ce-base-v1-raiz"))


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
    "J2": ("Connector_Generic:Conn_01x12", "T-Display-S3 P1",
           "Connector_PinSocket_2.54mm:PinSocket_1x12_P2.54mm_Vertical", (55, 55)),
    "J3": ("Connector_Generic:Conn_01x12", "T-Display-S3 P2",
           "Connector_PinSocket_2.54mm:PinSocket_1x12_P2.54mm_Vertical", (55, 120)),
    "J1": ("Connector_Generic:Conn_02x20_Odd_Even", "MMDVM_HS modem",
           "Connector_PinHeader_2.54mm:PinHeader_2x20_P2.54mm_Vertical", (160, 90)),
    "R1": ("Device:R", "33R", "Resistor_SMD:R_0603_1608Metric", (110, 40)),
    "R2": ("Device:R", "33R", "Resistor_SMD:R_0603_1608Metric", (120, 40)),
    "C1": ("Device:C", "47uF", "Capacitor_SMD:C_1206_3216Metric", (110, 160)),
    "C2": ("Device:C", "10uF", "Capacitor_SMD:C_0805_2012Metric", (120, 160)),
    "C3": ("Device:C", "100nF", "Capacitor_SMD:C_0603_1608Metric", (130, 160)),
    "JP1": ("Jumper:SolderJumper_2_Open", "5V to modem",
            "Jumper:SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm", (115, 185)),
    "SW2": ("Device:RotaryEncoder_Switch", "EC11E (knob)",
            "Rotary_Encoder:RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm", (240, 50)),
    "C4": ("Device:C", "10nF", "Capacitor_SMD:C_0603_1608Metric", (225, 80)),
    "C5": ("Device:C", "10nF", "Capacitor_SMD:C_0603_1608Metric", (235, 80)),
    "J4": ("Connector_Generic:Conn_01x02", "BATT 3.7V (JST-PH)",
           "Connector_JST:JST_PH_B2B-PH-K_1x02_P2.00mm_Vertical", (215, 115)),
    "SW1": ("Switch:SW_SPDT", "ON/OFF", "Button_Switch_SMD:SW_SPDT_PCM12", (240, 112)),
    "J5": ("Connector_Generic:Conn_01x02", "to T-Display BAT",
           "Connector_Molex:Molex_PicoBlade_53047-0210_1x02_P1.25mm_Vertical", (268, 115)),
    "TP1": ("Connector:TestPoint", "+3V3", "TestPoint:TestPoint_Pad_D1.5mm", (215, 150)),
    "TP2": ("Connector:TestPoint", "GND", "TestPoint:TestPoint_Pad_D1.5mm", (230, 150)),
    "TP3": ("Connector:TestPoint", "ESP_TX", "TestPoint:TestPoint_Pad_D1.5mm", (245, 150)),
    "TP4": ("Connector:TestPoint", "ESP_RX", "TestPoint:TestPoint_Pad_D1.5mm", (260, 150)),
}
FUROS = {f"H{i}": v for i, v in ((1, "M2.5 modem"), (2, "M2.5 modem"), (3, "M2.5 modem"), (4, "M2.5 modem"),
                                  (5, "M2 T-Display"), (6, "M2 T-Display"),
                                  (7, "M3 case"), (8, "M3 case"), (9, "M3 case"))}
FURO_FP = {"M2.5 modem": "MountingHole:MountingHole_2.7mm_M2.5", "M2 T-Display": "MountingHole:MountingHole_2.2mm_M2",
           "M3 case": "MountingHole:MountingHole_3.2mm_M3"}
for i, (ref, v) in enumerate(FUROS.items()):
    PECAS[ref] = ("Mechanical:MountingHole", v, FURO_FP[v], (200 + 11 * (i % 9), 180))

NOTAS = [
    ((20, 22), "T-DISPLAY-S3 (plugs in, screen up). P1: 3V3,GND,GND,NC,16,21,17,18,44,43,GND,GND", 1.8),
    ((20, 26), "P2: 5V(USB),GND,NC,NC,13,12,11,10,3,2,1,3V3. Knob push on GPIO10 (GPIO0 is not on the headers).", 1.5),
    ((125, 22), "MMDVM_HS SIMPLEX MODEM (Pi Zero size, plugs in, antenna up). 3V3 only.", 1.8),
    ((125, 26), "UART 115200: ESP TX(43)->pin 8, pin 10->ESP RX(44). BOOT0 = pin 38 (GPIO17), RESET = pin 40 (GPIO18).", 1.5),
    ((95, 196), "JP1 open by default: bridge it only if your modem clone needs 5V on pins 2/4 (USB power only).", 1.5),
    ((200, 22), "KNOB, BATTERY, TEST POINTS", 1.8),
    ((200, 135), "Battery: JST-PH in -> ON/OFF -> PicoBlade 1.25 cable to the T-Display BAT socket.", 1.5),
    ((200, 139), "Check the polarity of your battery and cable: pin 1 = + on J4 and J5.", 1.5),
]


def carregar_ligacoes(tsv):
    lig = {}
    for linha in open(tsv, encoding="utf-8"):
        ref, pad, rede = linha.rstrip("\n").split("\t")
        lig.setdefault(ref, {})[pad] = rede
    return lig


def u(*partes):
    return str(uuid.uuid5(uuid.NAMESPACE_DNS, "ce-base:" + ":".join(map(str, partes))))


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
