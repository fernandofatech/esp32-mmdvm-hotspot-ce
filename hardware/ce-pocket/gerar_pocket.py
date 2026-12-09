"""CE Pocket v0.2: hotspot MMDVM de bolso numa placa só (ESP32-S3 + tela 1,9" + modem + bateria + micro-SD).

v0.2: placa compacta (83 x 40 mm, a tela ocupa a frente, knob à direita, SMA no alto à esquerda),
micro-SD no SPI nativo (GPIO 10-13), bateria no PicoBlade 1,25 mm da T-Display-S3 e os indicativos de
quem fez o projeto embaixo da tela.

O núcleo do modem (ADF7021, STM32F103, TCXO, regulador e passivos) vem da MMDVM_HS_Hat r2.0
(DB9MAT/DF2ET, CC-BY-NC-SA), com a posição das peças e as trilhas de RF mantidas; só é virado
para a face de baixo e girado. O resto é desenhado aqui, na mesma pinagem do LilyGO T-Display-S3
(tela, bateria e botão), para o firmware da Community Edition rodar sem mudança.

Frente: tela 1,9" (QDtech TFT1901 ou equivalente, 8080 8 bits) e knob EC11.
Verso: todas as peças SMD (a fábrica solda um lado só), USB-C, chave e bateria nas bordas.

Uso (Python do KiCad 10):  python3 gerar_pocket.py nucleo.kicad_pcb saida.kicad_pcb
Coordenadas em mm, vista de frente, origem no canto superior esquerdo, y para baixo.
"""
import os
import re
import sys

import pcbnew

KICAD = os.path.expanduser("~/Applications/KiCad/KiCad.app/Contents/SharedSupport")
KICAD_FP = os.environ.get("KICAD_FP", KICAD + "/footprints")
KICAD_SYM = os.environ.get("KICAD_SYM", KICAD + "/symbols")
OX, OY = 100.0, 100.0
LARG, ALT, RAIO = 84.0, 40.0, 3.0
VERSAO = "v0.2"
# quem fez o projeto: vai embaixo da tela (frente, escondido pelo painel); acrescente aqui
COLABORADORES = ("PU2TQF", "PD2EMC", "PD8JO", "CA6JAU", "G4KLX", "M0FXB")
mm = pcbnew.FromMM


def P(x, y):
    return pcbnew.VECTOR2I(mm(OX + x), mm(OY + y))


def em_mm(v):
    return (round(pcbnew.ToMM(v.x) - OX, 3), round(pcbnew.ToMM(v.y) - OY, 3))


board = pcbnew.LoadBoard(sys.argv[1])
board.SetCopperLayerCount(4)

# ---------------------------------------------------------------- núcleo do modem: vira, gira, posiciona
nucleo = list(board.GetFootprints()) + list(board.GetTracks())
cx = pcbnew.BOX2I()
for f in board.GetFootprints():
    cx.Merge(f.GetBoundingBox(False))
c = cx.GetCenter()
for it in nucleo:
    it.Flip(c, pcbnew.FLIP_DIRECTION_LEFT_RIGHT)
    it.Rotate(c, pcbnew.EDA_ANGLE(180, pcbnew.DEGREES_T))
cx = pcbnew.BOX2I()
for f in board.GetFootprints():
    cx.Merge(f.GetBoundingBox(False))
NX, NY = 8.4, 1.5          # canto do núcleo na placa
mv = pcbnew.VECTOR2I(mm(OX + NX) - cx.GetX(), mm(OY + NY) - cx.GetY())
for it in nucleo:
    it.Move(mv)

caixa_nuc = pcbnew.BOX2I()
for f in board.GetFootprints():
    if f.GetReference() != "P3":
        caixa_nuc.Merge(f.GetBoundingBox(False))
caixa_nuc.Inflate(mm(0.8))
for t in [t for t in board.GetTracks() if not (caixa_nuc.Contains(t.GetStart()) and caixa_nuc.Contains(t.GetEnd()))]:
    board.Delete(t)

NUCLEO_REFS = {f.GetReference() for f in board.GetFootprints()}

# o SMA vertical da Hat sai; entra um SMA de borda no alto
for f in list(board.GetFootprints()):
    if f.GetReference() == "P3":
        board.Delete(f)

# ---------------------------------------------------------------- redes
def net(nome):
    n = board.FindNet(nome)
    if n is None:
        n = pcbnew.NETINFO_ITEM(board, nome)
        board.Add(n)
    return n


RENOMEIA = {"VDD": "MODEM_3V3", "+5V": "VSW", "Net-(C27-Pad1)": "RF_ANT", "Net-(PI1-Pad38)": "MODEM_BOOT0",
            "BOOT0": "STM_BOOT0", "NRST": "MODEM_NRST", "TXD": "MODEM_TXD", "RXD": "MODEM_RXD"}
for f in board.GetFootprints():
    for p in f.Pads():
        if p.GetNetname() in RENOMEIA:
            p.SetNet(net(RENOMEIA[p.GetNetname()]))
for t in board.GetTracks():
    if t.GetNetname() in RENOMEIA:
        t.SetNet(net(RENOMEIA[t.GetNetname()]))

# trilhas soltas que sobraram das peças que saíram (repete até não sobrar ponta solta)
for _ in range(20):
    board.BuildConnectivity()
    con = board.GetConnectivity()
    soltas = [t for t in board.GetTracks() if t.Type() == pcbnew.PCB_TRACE_T and con.TestTrackEndpointDangling(t, False)]
    vias = [v for v in board.GetTracks() if v.Type() == pcbnew.PCB_VIA_T and len(con.GetConnectedItems(v)) == 0
            and v.GetNetname() not in ("GND", "MODEM_3V3")]
    if not soltas and not vias:
        break
    for t in soltas + vias:
        board.Delete(t)
for t in board.GetTracks():
    t.SetLocked(True)          # trilhas da Hat ficam como estão; o roteador só completa o resto

# ---------------------------------------------------------------- regras (JLCPCB 4 camadas padrão)
ds = board.GetDesignSettings()
ds.m_TrackMinWidth = mm(0.1)          # JLCPCB 4 camadas aceita 0,09 mm
ds.m_MinClearance = mm(0.15)
ds.m_ViasMinSize = mm(0.45)
ds.m_ViasMinDrill = mm(0.2)
ds.m_MinThroughDrill = mm(0.2)
ds.m_CopperEdgeClearance = mm(0.3)
ds.m_HoleToHoleMin = mm(0.5)
ds.SetBoardThickness(mm(1.6))
nc = ds.m_NetSettings
d = nc.GetDefaultNetclass()
d.SetClearance(mm(0.15)); d.SetTrackWidth(mm(0.2)); d.SetViaDiameter(mm(0.5)); d.SetViaDrill(mm(0.25))
pw = pcbnew.NETCLASS("Power")
pw.SetClearance(mm(0.2)); pw.SetTrackWidth(mm(0.5)); pw.SetViaDiameter(mm(0.7)); pw.SetViaDrill(mm(0.35))
nc.SetNetclass("Power", pw)
for n in ("GND", "VBUS", "VBAT", "VSYS", "VSW", "+3V3", "MODEM_3V3", "LEDA"):
    nc.SetNetclassPatternAssignment(n, "Power")
rf = pcbnew.NETCLASS("RF")
rf.SetClearance(mm(0.3)); rf.SetTrackWidth(mm(0.35)); rf.SetViaDiameter(mm(0.5)); rf.SetViaDrill(mm(0.25))
nc.SetNetclass("RF", rf)
nc.SetNetclassPatternAssignment("RF_ANT", "RF")
for camada in (pcbnew.In1_Cu, pcbnew.In2_Cu):
    board.SetLayerType(camada, pcbnew.LT_POWER)   # planos: o roteador não passa trilha neles

# ---------------------------------------------------------------- footprints novos
LIGACOES = []


def carregar(lib, nome):
    fp = pcbnew.FootprintLoad(os.path.join(KICAD_FP, lib + ".pretty"), nome)
    if fp is None:
        raise SystemExit(f"footprint não encontrado: {lib}:{nome}")
    fp.SetFPID(pcbnew.LIB_ID(lib, nome))
    return fp


def colocar(lib, nome, ref, valor, centro, rot=0.0, redes=None, lado="B"):
    """Peça no verso (padrão) ou na frente. No verso a peça é espelhada em x, então a
    rotação continua valendo como vista de frente (rot 0 = boca do conector para baixo
    quando o footprint da biblioteca abre para +y)."""
    fp = carregar(lib, nome)
    fp.SetReference(ref)
    fp.SetValue(valor)
    board.Add(fp)
    fp.SetOrientationDegrees(rot)
    if lado == "B":
        fp.Flip(fp.GetPosition(), pcbnew.FLIP_DIRECTION_LEFT_RIGHT)
    fp.SetPosition(P(*centro))
    for pad, rede in (redes or {}).items():
        achou = False
        for pd in fp.Pads():
            if pd.GetNumber() == str(pad):
                pd.SetNet(net(rede))
                achou = True
        if not achou:
            raise SystemExit(f"{ref}: pad {pad} não existe em {nome}")
    return fp


def r0402(ref, valor, xy, a, b, rot=0):
    return colocar("Resistor_SMD", "R_0402_1005Metric", ref, valor, xy, rot, {1: a, 2: b})


def c0402(ref, valor, xy, a, b="GND", rot=0):
    return colocar("Capacitor_SMD", "C_0402_1005Metric", ref, valor, xy, rot, {1: a, 2: b})


def c0805(ref, valor, xy, a, b="GND", rot=0):
    return colocar("Capacitor_SMD", "C_0805_2012Metric", ref, valor, xy, rot, {1: a, 2: b})


# ---- ESP32-S3-WROOM-1-N16R8, antena no alto à direita, borda do módulo rente à borda da placa
def pinos_simbolo(lib, nome):
    txt = open(os.path.join(KICAD_SYM, lib + ".kicad_sym"), encoding="utf-8").read()
    i = txt.index(f'(symbol "{nome}"')
    j = txt.find('\n\t(symbol "', i + 10)
    bloco = txt[i:j if j > 0 else None]
    return [(m.group(1), m.group(2)) for m in re.finditer(r'\(pin \w+ \w+.*?\(name "([^"]+)".*?\(number "([^"]+)"', bloco, re.S)]


ESP_PINOS = pinos_simbolo("RF_Module", "ESP32-S3-WROOM-1")   # nome -> número


def esp(gpio):
    apelido = {19: "USB_D-", 20: "USB_D+", 43: "TXD0", 44: "RXD0"}.get(gpio)
    for nome, num in ESP_PINOS:
        if nome == apelido:
            return num
    for nome, num in ESP_PINOS:
        partes = re.split(r"[/ ]", nome)
        if f"IO{gpio}" in partes or nome == f"IO{gpio}" or nome.startswith(f"IO{gpio}/") or \
           (gpio == 43 and "TXD0" in nome) or (gpio == 44 and "RXD0" in nome):
            return num
    raise SystemExit(f"GPIO{gpio} não achado no símbolo: {sorted(n for n, _ in ESP_PINOS)}")


# deitado no canto de baixo à direita, antena para a borda direita
ESPX, ESPY = LARG - 12.75 - 0.5, ALT - 10.3
redes_esp = {
    esp(39): "LCD_D0", esp(40): "LCD_D1", esp(41): "LCD_D2", esp(42): "LCD_D3",
    esp(45): "LCD_D4", esp(46): "LCD_D5", esp(47): "LCD_D6", esp(48): "LCD_D7",
    esp(8): "LCD_WR", esp(9): "LCD_RD", esp(7): "LCD_DC", esp(6): "LCD_CS", esp(5): "LCD_RST",
    esp(38): "LCD_BL", esp(4): "BAT_ADC", esp(0): "ENC_SW", esp(2): "ENC_A", esp(1): "ENC_B",
    esp(14): "BTN_SCREEN",
    esp(43): "ESP_TX", esp(44): "ESP_RX", esp(17): "MODEM_BOOT0", esp(18): "MODEM_NRST",
    esp(19): "USB_DN", esp(20): "USB_DP",
    esp(21): "EXP_SCL", esp(16): "EXP_SDA", esp(3): "EXP_G3", esp(15): "AUD_PWM",
    esp(10): "SD_CS", esp(11): "SD_MOSI", esp(12): "SD_SCK", esp(13): "SD_MISO",
}
for nome, num in ESP_PINOS:
    if nome == "GND":
        redes_esp[num] = "GND"
    elif nome == "3V3":
        redes_esp[num] = "+3V3"
    elif nome == "EN":
        redes_esp[num] = "ESP_EN"
u10 = None
for rot in (90.0, 270.0):
    if u10 is not None:
        board.Delete(u10)
    u10 = colocar("RF_Module", "ESP32-S3-WROOM-1", "U10", "ESP32-S3-WROOM-1-N16R8", (ESPX, ESPY), rot, redes_esp)
    # a antena fica do lado oposto aos pinos 15-26 (a fileira da ponta do módulo)
    xs = [pcbnew.ToMM(pd.GetPosition().x) - OX for pd in u10.Pads() if pd.GetNumber() in ("15", "20", "26")]
    if sum(xs) / len(xs) < ESPX:
        break
for pd in u10.Pads():
    if pd.GetNumber() == "41" or (pd.GetNumber() == "" and pd.GetNetname() == ""):
        pd.SetNet(net("GND"))
for z in list(u10.Zones()):
    u10.Remove(z)          # a área livre da antena vem da zona própria lá embaixo
for g in list(u10.GraphicalItems()):
    if g.GetLayer() in (pcbnew.F_CrtYd, pcbnew.B_CrtYd):
        u10.Remove(g)
pat = pcbnew.PCB_SHAPE(u10)
pat.SetShape(pcbnew.SHAPE_T_RECT)
pat.SetStart(P(ESPX - 13.0, ESPY - 9.25)); pat.SetEnd(P(LARG - 0.2, ESPY + 9.25))
pat.SetLayer(pcbnew.B_CrtYd); pat.SetWidth(mm(0.05))
u10.Add(pat)
FX = LARG - 25.6          # faixa de 0402 entre os pinos do knob e o ESP32 (verso)
FY = ESPY - 9.0 - 1.25
r0402("R40", "10k", (FX, FY), "+3V3", "ESP_EN", 0)
c0402("C40", "1uF", (FX + 2.0, FY), "ESP_EN")
c0402("C42", "100nF", (FX + 4.0, FY), "+3V3")
r0402("R41", "10k", (FX + 6.0, FY), "+3V3", "ENC_SW", 0)    # GPIO0 é pino de boot: puxado para cima
c0805("C41", "22uF", (50.0, 35.6), "+3V3")

# ---- ponte ESP <-> modem
r0402("R42", "33R", (39.4, 25.6), "ESP_TX", "MODEM_RXD", 0)
r0402("R43", "33R", (39.4, 26.9), "ESP_RX", "MODEM_TXD", 0)

# ---- antena: SMA de borda no alto, em cima do C27 da Hat
c27 = [f for f in board.GetFootprints() if f.GetReference() == "C27"][0]
pc27 = [p for p in c27.Pads() if p.GetNetname() == "RF_ANT"][0].GetPosition()
ANTX = round(pcbnew.ToMM(pc27.x) - OX, 3)
sma = colocar("Connector_Coaxial", "SMA_Samtec_SMA-J-P-H-ST-EM1_EdgeMount", "J10", "SMA edge",
              (ANTX, 3.0), 90, {1: "RF_ANT", 2: "GND"})
topo = min(min(p.GetBoundingBox().GetY() for p in sma.Pads()), 10 ** 12)
sma.Move(pcbnew.VECTOR2I(0, mm(OY + 0.35) - topo))
psma = sma.FindPadByNumber("1").GetPosition()
tr = pcbnew.PCB_TRACK(board)
tr.SetStart(pcbnew.VECTOR2I(pc27.x, psma.y)); tr.SetEnd(pc27)
tr.SetLayer(pcbnew.B_Cu); tr.SetWidth(mm(0.35)); tr.SetNet(net("RF_ANT"))
board.Add(tr)
if psma.x != pc27.x:
    t2 = pcbnew.PCB_TRACK(board)
    t2.SetStart(psma); t2.SetEnd(pcbnew.VECTOR2I(pc27.x, psma.y))
    t2.SetLayer(pcbnew.B_Cu); t2.SetWidth(mm(0.35)); t2.SetNet(net("RF_ANT"))
    board.Add(t2)

# ---- tela: TFT 1,9" na frente; o flat passa por um rasgo e entra no conector atrás
TELA = (4.8, (ALT - 25.8) / 2, 49.72, 25.8)       # x, y, largura, altura do painel (vista de frente)
FPC = (7.8, TELA[1] + TELA[3] / 2 - 2.0)   # conector de 30 vias, contatos ao longo de y
redes_fpc = {1: "GND", 2: "+3V3", 3: "GND", 4: "GND", 5: "LCD_RST", 6: "LCD_CS", 7: "LCD_DC", 8: "LCD_WR",
             9: "LCD_RD", 10: "GND", 20: "LEDA", 21: "LEDK", 22: "LEDK", 23: "LEDK", 24: "LEDK", 25: "GND", 30: "GND"}
for k in range(8):
    redes_fpc[11 + k] = f"LCD_D{k}"
fpc = colocar("Connector_FFC-FPC", "Hirose_FH12-30S-0.5SH_1x30-1MP_P0.50mm_Horizontal", "J11",
              "FPC 30p 0.5mm (TFT 1.9in)", FPC, 90, redes_fpc)
for pd in fpc.Pads():
    if pd.GetNumber() == "MP":
        pd.SetNet(net("GND"))
# terra do conector de 0,5 mm: sai de cada pad por um toco e desce por via ao plano,
# antes do roteamento (entre dois sinais não sobra lugar depois)
lado_fora = 1 if pcbnew.ToMM(fpc.FindPadByNumber("1").GetPosition().x) > pcbnew.ToMM(fpc.GetPosition().x) else -1
escalona = 0
for pd in sorted(fpc.Pads(), key=lambda q: q.GetPosition().y):
    if pd.GetNetname() != "GND" or pd.GetNumber() == "MP":
        continue
    c = pd.GetPosition()
    passo = 1.5 + 1.0 * (escalona % 2)
    escalona += 1
    v = pcbnew.VECTOR2I(c.x + lado_fora * mm(passo), c.y)
    t = pcbnew.PCB_TRACK(board); t.SetStart(c); t.SetEnd(v); t.SetLayer(pcbnew.B_Cu)
    t.SetWidth(mm(0.2)); t.SetNet(net("GND")); t.SetLocked(True); board.Add(t)
    via = pcbnew.PCB_VIA(board); via.SetPosition(v); via.SetWidth(mm(0.45)); via.SetDrill(mm(0.2))
    via.SetNet(net("GND")); via.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu); via.SetLocked(True); board.Add(via)
colocar("Package_TO_SOT_SMD", "SOT-23", "Q43", "S8050", (4.6, 31.2), 0, {1: "BL_B", 2: "GND", 3: "LEDK"})
r0402("R45", "1k", (7.6, 31.2), "LCD_BL", "BL_B", 90)
r0402("R44", "10R", (9.0, 31.2), "+3V3", "LEDA", 90)
c0402("C43", "1uF", (10.4, 31.2), "+3V3", rot=90)

# ---- frente, à direita da tela: knob (gira e aperta; apertar = GPIO0, que também é o boot),
# LEDs no alto e dois botões embaixo (tela liga/desliga no GPIO14, como o botão 2 da T-Display, e reset)
EIXO = (LARG - 15.5, 11.0)
colocar("Rotary_Encoder", "RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm", "SW10", "EC11E knob",
        (EIXO[0] - 7.5, EIXO[1] - 2.5), 0, {"A": "ENC_A", "B": "ENC_B", "C": "GND", "S1": "ENC_SW", "S2": "GND"},
        lado="F")
c0402("C44", "10nF", (FX + 8.0, FY), "ENC_A")
c0402("C45", "10nF", (FX + 10.0, FY), "ENC_B")
BOT_Y = 29.0
colocar("Button_Switch_SMD", "SW_Push_1P1T_XKB_TS-1187A", "SW12", "SCREEN", (EIXO[0] - 5.0, BOT_Y), 0,
        {1: "BTN_SCREEN", 2: "GND"}, lado="F")
colocar("Button_Switch_SMD", "SW_Push_1P1T_XKB_TS-1187A", "SW13", "RESET", (EIXO[0] + 4.5, BOT_Y), 0,
        {1: "ESP_EN", 2: "GND"}, lado="F")
r0402("R54", "10k", (FX + 12.0, FY), "+3V3", "BTN_SCREEN", 0)
c0402("C52", "100nF", (FX + 14.0, FY), "BTN_SCREEN")
# ---- LEDs: fileira de LEDs de emissão lateral na borda de cima (frente), longe da tela, acendendo para
# cima, como nos hotspots de bolso. TX/RX vêm do STM32, CHG do carregador; os outros 7 são do firmware,
# por um expansor I2C (TCA9534, endereço 0x24) no mesmo barramento do Qwiic.
LED_Y = 0.95                 # a lente do LED fica rente à borda
LED_X0, LED_P = 18.9, 3.1
LEDS = (("D42", "red", "TX", "STM"), ("D43", "green", "RX", "STM"),
        ("D44", "green", "NET", 0), ("D45", "blue", "WIFI", 1), ("D46", "yellow", "AUX", 2),
        ("D47", "green", "L1", 3), ("D48", "green", "L2", 4), ("D49", "yellow", "L3", 5), ("D50", "red", "L4", 6),
        ("D41", "red", "CHG", "CHG"))
RLED = {"D41": "R55", "D42": "R56", "D43": "R57"}
for k, (ref, cor, nome, fonte) in enumerate(LEDS):
    x = LED_X0 + LED_P * k
    rref = RLED.get(ref, f"R{67 + k - 2}")
    led = lambda cat, an: colocar("LED_SMD", "LED_Kingbright_APA1606_1.6x0.6mm_Horizontal", ref, f"{cor} {nome}",
                                  (x, LED_Y), 0, {1: cat, 2: an}, lado="F")
    res = lambda a, b: colocar("Resistor_SMD", "R_0402_1005Metric", rref, "1k", (x, LED_Y + 3.45), 90, {1: a, 2: b},
                               lado="F")
    if fonte == "CHG":       # VBUS -> R -> LED -> CHRG (dreno aberto do TP4054)
        led("CHRG", "LED_CHG_A"); res("LED_CHG_A", "VBUS")
    elif fonte == "STM":     # STM32 -> R -> LED -> GND
        rede = "PTT_LED" if nome == "TX" else "COS_LED"
        led("GND", f"{rede}_A"); res(f"{rede}_A", rede)
    else:                    # pino do expansor (push-pull) -> R -> LED -> GND: acende em nível alto. Sem trilha de
        led("GND", f"LED_{nome}_A"); res(f"LED_{nome}_A", f"EXP_P{fonte}")   # 3V3 no miolo do modem

# expansor I2C dos LEDs e do liga/desliga do amplificador (verso, onde ficava o USB-C)
exp = {1: "GND", 2: "GND", 3: "+3V3", 8: "GND", 14: "EXP_SCL", 15: "EXP_SDA", 16: "+3V3", 12: "SPK_SD"}
for n, pino in enumerate((4, 5, 6, 7, 9, 10, 11)):
    exp[pino] = f"EXP_P{n}"
colocar("Package_SO", "TSSOP-16_4.4x5mm_P0.65mm", "U14", "TCA9534PWR", (32.0, 28.0), 0, exp)
c0402("C66", "100nF", (36.4, 26.4), "+3V3", rot=90)
r0402("R74", "100k", (36.4, 29.6), "SPK_SD", "GND", 90)       # amplificador desligado até o firmware ligar

# ---- áudio: GPIO15 (PWM/PDM) -> filtro RC -> PAM8302A (classe D, 2,5 W) -> alto-falante no fundo da caixa
colocar("Package_SO", "MSOP-8_3x3mm_P0.65mm", "U15", "PAM8302AASCR", (32.0, 35.9), 0,
        {1: "SPK_SD", 3: "AUD_IN", 4: "AUD_REF", 5: "SPK_P", 6: "VSW", 7: "GND", 8: "SPK_N"})
r0402("R75", "1k", (27.8, 33.4), "AUD_PWM", "AUD_F", 0)
c0402("C67", "10nF", (27.8, 34.6), "AUD_F")
colocar("Capacitor_SMD", "C_0402_1005Metric", "C68", "1uF", (27.8, 35.8), 0, {1: "AUD_F", 2: "AUD_IN"})
c0402("C69", "1uF", (27.8, 37.0), "AUD_REF")
c0805("C70", "10uF", (36.4, 34.4), "VSW", rot=90)
c0402("C71", "100nF", (38.0, 36.6), "VSW", rot=90)
for ref, rede, xy in (("TP22", "SPK_P", (29.0, 38.8)), ("TP23", "SPK_N", (35.0, 38.8))):
    colocar("TestPoint", "TestPoint_Pad_1.5x1.5mm", ref, rede, xy, 0, {1: rede})

# ---- energia: USB-C na borda de cima, do lado oposto ao SMA (o aparelho carrega em pé na mesa),
# entre o modem e o knob; carregador e reguladores continuam no meio do verso
J_USB = (54.0, 3.9)
usb = colocar("Connector_USB", "USB_C_Receptacle_HRO_TYPE-C-31-M-12", "J12", "USB-C",
        J_USB, 180, {"A4": "VBUS", "A9": "VBUS", "B4": "VBUS", "B9": "VBUS", "A1": "GND", "A12": "GND",
                   "B1": "GND", "B12": "GND", "SH": "GND", "A5": "CC1", "B5": "CC2",
                   "A6": "USB_DP_C", "B6": "USB_DP_C", "A7": "USB_DN_C", "B7": "USB_DN_C"})
bb = usb.GetBoundingBox(False)
if pcbnew.ToMM(bb.GetTop()) - OY > 0:              # a boca tem de sair pela borda de cima
    usb.SetOrientationDegrees(usb.GetOrientationDegrees() + 180)
r0402("R46", "5k1", (50.4, 11.6), "CC1", "GND", 90)
r0402("R47", "5k1", (57.8, 11.6), "CC2", "GND", 90)
colocar("Package_TO_SOT_SMD", "SOT-23-6", "U11", "USBLC6-2SC6", (54.0, 12.2), 0,
        {1: "USB_DN_C", 2: "GND", 3: "USB_DP_C", 4: "USB_DP", 5: "VBUS", 6: "USB_DN"})
c0805("C46", "10uF", (51.4, 15.6), "VBUS", rot=90)
colocar("Package_TO_SOT_SMD", "SOT-23", "Q40", "AO3401A", (43.0, 26.7), 0, {1: "VBUS", 2: "VSYS", 3: "VBAT"})
r0402("R50", "100k", (45.5, 26.7), "VBUS", "GND", 90)
colocar("Package_TO_SOT_SMD", "SOT-23", "Q41", "AO3401A", (48.3, 26.7), 0, {1: "PWR_G", 2: "VSYS", 3: "VSW"})
r0402("R51", "100k", (50.8, 26.7), "VSYS", "PWR_G", 90)
c0805("C48", "10uF", (52.6, 26.7), "VSW", rot=90)
colocar("Package_TO_SOT_SMD", "SOT-23-5", "U12", "TP4054", (40.4, 31.0), 0,
        {1: "CHRG", 2: "GND", 3: "VBAT", 4: "VBUS", 5: "PROG"})
c0805("C47", "4.7uF", (43.6, 31.0), "VBAT", rot=90)
r0402("R48", "3k3", (45.4, 31.0), "PROG", "GND", 90)   # 300 mA: o TP4054 fica embaixo da bateria, menos calor
colocar("Package_TO_SOT_SMD", "SOT-23-5", "U13", "ME6217C33M5G", (48.5, 31.0), 0,
        {1: "VSW", 2: "GND", 3: "VSW", 5: "+3V3"})
c0805("C50", "10uF", (51.6, 31.0), "VSW", rot=90)
colocar("Diode_SMD", "D_SOD-123", "D40", "B5819W", (41.4, 35.6), 0, {1: "VSYS", 2: "VBUS"})
c0805("C49", "10uF", (46.0, 35.6), "+3V3")
# bateria no GPIO4, divisor 1:2 como na T-Display
r0402("R52", "100k", (54.6, 26.7), "VBAT", "BAT_ADC", 90)
r0402("R53", "100k", (54.6, 30.0), "BAT_ADC", "GND", 90)
c0402("C51", "10nF", (53.4, 33.4), "BAT_ADC", rot=90)
# chave liga/desliga na borda direita, ao lado do knob (como num rádio)
sw = colocar("Button_Switch_SMD", "SW_SPDT_Shouhan_MSK12C02", "SW11", "ON/OFF", (LARG - 3.0, 9.5), 90,
             {1: "PWR_G", 2: "PWR_OFF", 3: "GND"})
bb = sw.GetBoundingBox(False)
if pcbnew.ToMM(bb.GetRight()) - OX < LARG:          # a alavanca tem de sair pela borda
    sw.SetOrientationDegrees(sw.GetOrientationDegrees() + 180)
    bb = sw.GetBoundingBox(False)
sw.Move(pcbnew.VECTOR2I(mm(OX + LARG + 0.45) - bb.GetRight(), 0))
# bateria: PicoBlade 1,25 mm, o mesmo cabo da T-Display-S3
colocar("Connector_Molex", "Molex_PicoBlade_53261-0271_1x02-1MP_P1.25mm_Horizontal", "J13", "LiPo 3.7V PicoBlade",
        (6.6, ALT - 3.4), 0, {1: "VBAT", 2: "GND"})

# ---- micro-SD no SPI nativo do ESP32-S3 (GPIO 10 CS, 11 MOSI, 12 CLK, 13 MISO), cartão entra pela borda de baixo
SD = (19.4, ALT - 6.7)
sd = colocar("Connector_Card", "microSD_HC_Molex_104031-0811", "J14", "microSD push-push", SD, 0,
             {1: "SD_DAT2", 2: "SD_CS", 3: "SD_MOSI", 4: "+3V3", 5: "SD_SCK", 6: "GND", 7: "SD_MISO", 8: "SD_DAT1"})
ys = [pcbnew.ToMM(p.GetPosition().y) for p in sd.Pads() if p.GetNumber() in "12345678" and p.GetNumber()]
if sum(ys) / len(ys) > pcbnew.ToMM(sd.GetPosition().y):    # contatos para dentro, boca na borda
    sd.SetOrientationDegrees(sd.GetOrientationDegrees() + 180)
for pd in sd.Pads():
    if not pd.GetNetname():
        pd.SetNet(net("GND"))          # carcaça
bb = sd.GetBoundingBox(False)
sd.Move(pcbnew.VECTOR2I(0, mm(OY + ALT - 0.1) - bb.GetBottom()))
for k, (rede, ref) in enumerate((("SD_CS", "R60"), ("SD_MOSI", "R61"), ("SD_MISO", "R62"), ("SD_DAT1", "R63"),
                                 ("SD_DAT2", "R64"))):
    r0402(ref, "10k", (13.4 + 2.0 * k, 25.6), "+3V3", rede, 0)
c0402("C60", "100nF", (23.4, 25.6), "+3V3")

# ---- expansão: conector Qwiic / STEMMA QT (JST SH 1 mm, I2C a 3,3 V) no verso, embaixo do knob, saindo
# pela face de trás da caixa. Pinagem Qwiic: 1 GND, 2 3V3, 3 SDA, 4 SCL; GPIO16 = SDA, GPIO21 = SCL.
# Grove/M5Stack entram com o cabo adaptador Qwiic-Grove. Mais dois pads para quem quiser crescer a placa:
# GPIO3 (livre) e VSYS (bateria ou USB, antes da chave).
QWIIC = (68.5, 11.0)
qw = colocar("Connector_JST", "JST_SH_BM04B-SRSS-TB_1x04-1MP_P1.00mm_Vertical", "J15", "Qwiic I2C (JST SH 4P)",
             QWIIC, 0, {1: "GND", 2: "+3V3", 3: "EXP_SDA", 4: "EXP_SCL"})
for pd in qw.Pads():
    if not pd.GetNetname():
        pd.SetNet(net("GND"))
r0402("R65", "4k7", (64.0, 11.0), "+3V3", "EXP_SDA", 90)
r0402("R66", "4k7", (73.0, 11.0), "+3V3", "EXP_SCL", 90)
for k, (rede, ref) in enumerate((("EXP_G3", "TP20"), ("VSYS", "TP21"))):
    colocar("TestPoint", "TestPoint_Pad_1.5x1.5mm", ref, rede, (64.0 + 9.0 * k, 15.6), 0, {1: rede})

# ---- SWD do STM32 (socorro: o ESP regrava o modem pela serial, mas modem novo ou travado entra por aqui)
for k, rede in enumerate(("MODEM_3V3", "SWDIO", "SWCLK", "MODEM_NRST", "GND")):
    colocar("TestPoint", "TestPoint_Pad_1.0x1.0mm", f"TP{10 + k}", rede, (LARG - 5.6, 5.4 + 2.0 * k), 0, {1: rede},
            lado="F")      # na frente, à direita do knob

# ---- furos de fixação M2
for i, xy in enumerate(((2.6, 2.6), (LARG - 2.6, 2.6))):
    h = colocar("MountingHole", "MountingHole_2.2mm_M2", f"H{10 + i}", "M2", xy, lado="F")
    h.Reference().SetVisible(False)

# ---------------------------------------------------------------- contorno, rasgo do flat
def linha(a, b, camada=pcbnew.Edge_Cuts, larg=0.1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(P(*a)); s.SetEnd(P(*b)); s.SetLayer(camada); s.SetWidth(mm(larg))
    board.Add(s)


def arco(centro, ini, ang, camada=pcbnew.Edge_Cuts, larg=0.1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_ARC)
    s.SetCenter(P(*centro)); s.SetStart(P(*ini))
    s.SetArcAngleAndEnd(pcbnew.EDA_ANGLE(ang, pcbnew.DEGREES_T), True)
    s.SetLayer(camada); s.SetWidth(mm(larg))
    board.Add(s)


def ret_arred(x0, y0, x1, y1, r, camada=pcbnew.Edge_Cuts, larg=0.1):
    linha((x0 + r, y0), (x1 - r, y0), camada, larg)
    linha((x1, y0 + r), (x1, y1 - r), camada, larg)
    linha((x1 - r, y1), (x0 + r, y1), camada, larg)
    linha((x0, y1 - r), (x0, y0 + r), camada, larg)
    arco((x1 - r, y0 + r), (x1 - r, y0), 90, camada, larg)
    arco((x1 - r, y1 - r), (x1, y1 - r), 90, camada, larg)
    arco((x0 + r, y1 - r), (x0 + r, y1), 90, camada, larg)
    arco((x0 + r, y0 + r), (x0, y0 + r), 90, camada, larg)


ret_arred(0, 0, LARG, ALT, RAIO)
RASGO = (2.0, FPC[1] - 8.25, 3.2, FPC[1] + 8.25)
RAIO_RASGO = 0.5      # 16,5 x 1,2 mm para o flat de 15,5 mm
ret_arred(*RASGO, RAIO_RASGO)

# ---------------------------------------------------------------- zonas
def zona(camada, rede, pts, prioridade=0, keepout=False):
    z = pcbnew.ZONE(board)
    z.SetLayer(camada)
    if keepout:
        z.SetIsRuleArea(True)
        z.SetDoNotAllowTracks(True); z.SetDoNotAllowVias(True); z.SetDoNotAllowZoneFills(True)
        z.SetDoNotAllowPads(False); z.SetDoNotAllowFootprints(False)
        z.SetLayerSet(pcbnew.LSET.AllCuMask())
    else:
        z.SetNet(net(rede))
        z.SetLocalClearance(mm(0.25))
        z.SetMinThickness(mm(0.2))
        z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
        z.SetThermalReliefGap(mm(0.25))
        z.SetThermalReliefSpokeWidth(mm(0.35))
        z.SetAssignedPriority(prioridade)
    o = z.Outline()
    o.NewOutline()
    for x, y in pts:
        o.Append(mm(OX + x), mm(OY + y))
    board.Add(z)


for f in board.GetFootprints():
    for pd in f.Pads():
        # furo de terra e o terra do carregador e do regulador ligam cheios no plano: o calor sai pelo cobre
        if pd.GetNetname() == "GND" and (pd.HasHole() or f.GetReference() in ("U12", "U13")):
            pd.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)
tudo = ((0.2, 0.2), (LARG - 0.2, 0.2), (LARG - 0.2, ALT - 0.2), (0.2, ALT - 0.2))
for cam in (pcbnew.F_Cu, pcbnew.B_Cu, pcbnew.In2_Cu):
    zona(cam, "GND", tudo)
NUC = ((NX - 0.5, 0.2), (NX + 44.6, 0.2), (NX + 44.6, 24.9), (NX - 0.5, 24.9))
zona(pcbnew.In1_Cu, "MODEM_3V3", NUC, prioridade=2)
zona(pcbnew.In1_Cu, "+3V3", tudo, prioridade=1)
# antena do ESP32: nada de cobre embaixo (módulo rente à borda de cima)
# o rasgo do flat é borda também: trilha nenhuma encostada nele (o roteador não enxerga o rasgo)
zona(pcbnew.F_Cu, None, ((RASGO[0] - 0.5, RASGO[1] - 0.5), (RASGO[2] + 0.5, RASGO[1] - 0.5),
                         (RASGO[2] + 0.5, RASGO[3] + 0.5), (RASGO[0] - 0.5, RASGO[3] + 0.5)), keepout=True)
zona(pcbnew.F_Cu, None, ((ESPX + 6.3, ESPY - 10.5), (LARG, ESPY - 10.5), (LARG, ALT), (ESPX + 6.3, ALT)), keepout=True)

# ---------------------------------------------------------------- serigrafia
def texto(t, xy, tam=1.0, camada=pcbnew.F_SilkS, negrito=False, ang=0.0):
    tx = pcbnew.PCB_TEXT(board)
    tx.SetText(t); tx.SetPosition(P(*xy)); tx.SetLayer(camada)
    tx.SetTextSize(pcbnew.VECTOR2I(mm(tam), mm(tam)))
    tx.SetTextThickness(mm(tam * (0.2 if negrito else 0.15)))
    tx.SetTextAngleDegrees(ang)
    if camada in (pcbnew.B_SilkS, pcbnew.B_Cu):
        tx.SetMirrored(True)
    board.Add(tx)


S, B = pcbnew.F_SilkS, pcbnew.B_SilkS
x0, y0, w, h = TELA
cxt = x0 + w / 2
ret_arred(x0, y0, x0 + w, y0 + h, 0.8, S, 0.15)
# embaixo da tela (o painel cobre; aparece na placa antes de montar e em toda foto da placa nua)
texto("1.9in TFT 170x320  -  tape here, flex through the slot", (cxt, y0 + 1.6), 0.7, S)
texto("THIS HOTSPOT EXISTS THANKS TO", (cxt, y0 + 6.2), 1.0, S, True)
texto("  ".join(COLABORADORES), (cxt, y0 + 9.6), 1.05, S, True)
texto("and to every radio amateur who tested, translated, reported and helped.", (cxt, y0 + 13.4), 0.75, S)
texto("E a todos os radioamadores que testaram, traduziram e ajudaram.  73!", (cxt, y0 + 15.0), 0.75, S)
texto("Built by the open source ham radio community", (cxt, y0 + 18.6), 0.8, S, True)
texto(f"ESP32 MMDVM HOTSPOT  -  COMMUNITY EDITION  -  CE POCKET {VERSAO}", (cxt + 3.0, y0 - 2.6), 0.85, S, True)
texto("ANT", (ANTX + 4.4, 2.0), 0.8, S, True)
for k, (_, _, nome, _) in enumerate(LEDS):
    texto(nome, (LED_X0 + LED_P * k, LED_Y + 5.3), 0.55, S, True)
texto("SCREEN", (EIXO[0] - 5.0, BOT_Y + 3.6), 0.75, S, True)
texto("RESET", (EIXO[0] + 4.5, BOT_Y + 3.6), 0.75, S, True)
# homenagem: frente, embaixo da tela, visível
texto("IN MEMORY OF GUSTAVO, PU4BLA  -  SILENT KEY 2024", (cxt, y0 + h + 1.6), 0.85, S, True)
texto("His videos taught a generation of hams to build hotspots and use DMR.", (cxt, y0 + h + 3.0), 0.7, S)
texto("Em memória do Gustavo. 73, amigo.", (cxt, y0 + h + 4.4), 0.7, S, True)
QX = EIXO[0] + 0.5
texto("Modem: MMDVM_HS_Hat r2.0", (QX, ALT - 4.6), 0.7, S)
texto("CC-BY-NC-SA 3.0, non-profit", (QX, ALT - 3.3), 0.7, S)
texto("Licence required to TX", (QX, ALT - 2.0), 0.7, S, True)

# verso: lugar da bateria e o que é cada bloco
BAT = (6.0, 3.0, 56.0, 37.0)       # 50 x 34 mm (LiPo 603450, ~1000 mAh)
for cx, cy, dx, dy in ((BAT[0], BAT[1], 1, 1), (BAT[2], BAT[1], -1, 1), (BAT[0], BAT[3], 1, -1), (BAT[2], BAT[3], -1, -1)):
    linha((cx, cy), (cx + 4.0 * dx, cy), B, 0.25)       # só os cantos: o contorno inteiro cruzaria as peças
    linha((cx, cy), (cx, cy + 4.0 * dy), B, 0.25)
texto("BATTERY LiPo 603450 here, on 3.5 mm foam", (31.0, 3.6), 0.7, B, True)
texto("ESP32-S3", (ESPX, ESPY), 0.9, B, True)
texto("microSD", (SD[0], ALT - 1.4), 0.8, B, True)
texto("QWIIC I2C", (QWIIC[0], QWIIC[1] - 3.8), 0.7, B, True)
texto("SPK+", (26.6, 38.8), 0.6, B, True)
texto("SPK-", (37.6, 38.8), 0.6, B, True)
texto("G3", (64.0, 17.4), 0.6, B, True)
texto("VSYS", (73.0, 17.4), 0.6, B, True)
j13 = [f for f in board.GetFootprints() if f.GetReference() == "J13"][0]
p1 = j13.FindPadByNumber("1").GetPosition()
texto("+", (pcbnew.ToMM(p1.x) - OX, pcbnew.ToMM(p1.y) - OY - 4.6), 1.2, B, True)   # pino 1 = positivo
texto("ON/OFF", (LARG - 3.0, 16.2), 0.8, B, True)
texto("SWD", (LARG - 5.6, 15.6), 0.7, S, True)
texto("1=3V3", (LARG - 3.0, 7.2), 0.55, S)

# ---------------------------------------------------------------- vias de terra das peças novas (antes de rotear)
import math
NOVAS = {f.GetReference() for f in board.GetFootprints()} - NUCLEO_REFS - {"U10", "J11"}
FOLGA = mm(0.2)
borda_int = pcbnew.BOX2I(P(0.6, 0.6), pcbnew.VECTOR2I(mm(LARG - 1.2), mm(ALT - 1.2)))
obst = [p for f in board.GetFootprints() for p in f.Pads()] + list(board.GetTracks())
proibido = [z for z in board.Zones() if z.GetIsRuleArea()]


def bate(shape, camada, rede):
    for it in obst:
        if it.GetNetCode() == rede or not it.IsOnLayer(camada):
            continue
        if it.GetEffectiveShape(camada).Collide(shape, FOLGA):
            return True
    return False


furos_ocupados = [q.GetPosition() for q in obst if q.Type() == pcbnew.PCB_VIA_T or
                  (q.Type() == pcbnew.PCB_PAD_T and q.HasHole())]
sem_via = []
for f in board.GetFootprints():
    if f.GetReference() not in NOVAS:
        continue
    for pd in f.Pads():
        if pd.GetNetname() != "GND" or pd.HasHole() or not pd.GetNumber():
            continue
        c = pd.GetPosition()
        fc = f.GetPosition()
        base = math.atan2(c.y - fc.y, c.x - fc.x) if (c.x, c.y) != (fc.x, fc.y) else 0.0
        camada = pcbnew.B_Cu if pd.IsOnLayer(pcbnew.B_Cu) else pcbnew.F_Cu
        feito = False
        for r in (0.8, 1.0, 1.2, 1.5, 1.8, 2.2):
            for k in range(16):
                a = base + (math.pi / 8) * ((k + 1) // 2) * (1 if k % 2 else -1)
                v = pcbnew.VECTOR2I(int(c.x + mm(r) * math.cos(a)), int(c.y + mm(r) * math.sin(a)))
                if not borda_int.Contains(v) or any(z.Outline().Contains(v) for z in proibido):
                    continue
                if any((v - q).EuclideanNorm() < mm(0.7) for q in furos_ocupados):
                    continue
                circ = pcbnew.SHAPE_CIRCLE(v, mm(0.225))
                if any(bate(circ, cam, pd.GetNetCode()) for cam in (pcbnew.F_Cu, pcbnew.B_Cu)):
                    continue
                if bate(pcbnew.SHAPE_SEGMENT(c, v, mm(0.25)), camada, pd.GetNetCode()):
                    continue
                t = pcbnew.PCB_TRACK(board); t.SetStart(c); t.SetEnd(v); t.SetLayer(camada)
                t.SetWidth(mm(0.25)); t.SetNet(net("GND")); t.SetLocked(True); board.Add(t)
                via = pcbnew.PCB_VIA(board); via.SetPosition(v); via.SetWidth(mm(0.45)); via.SetDrill(mm(0.2))
                via.SetNet(net("GND")); via.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu); via.SetLocked(True); board.Add(via)
                obst += [t, via]
                furos_ocupados.append(v)
                feito = True
                break
            if feito:
                break
        if not feito:
            sem_via.append(f"{f.GetReference()}.{pd.GetNumber()}")
print("terra sem via própria:", ", ".join(sem_via) or "nenhum")

# serigrafia de peça que passa da borda (ESP32, USB-C) sai: a fábrica cortaria mesmo
cx0, cy0, cx1, cy1 = mm(OX + 0.4), mm(OY + 0.4), mm(OX + LARG - 0.4), mm(OY + ALT - 0.4)
for f in board.GetFootprints():
    try:
        graf = list(f.GraphicalItems())
    except TypeError:          # o swig às vezes devolve a lista vazia como objeto cru
        continue
    for g in graf:
        if g.GetLayer() in (pcbnew.F_SilkS, pcbnew.B_SilkS) and g.Type() != pcbnew.PCB_FIELD_T:
            try:
                bb = g.GetBoundingBox()
            except Exception:
                continue
            if bb.GetX() < cx0 or bb.GetY() < cy0 or bb.GetRight() > cx1 or bb.GetBottom() > cy1:
                f.Remove(g)

# referências só na camada de montagem (Fab): a serigrafia fica limpa e sem sobreposição
for f in board.GetFootprints():
    f.Reference().SetVisible(False)

# ---------------------------------------------------------------- saída
saida = sys.argv[2]
board.Save(saida)
# regra extra: uma ponte térmica basta (pads pequenos e cercados de trilha)
with open(os.path.splitext(saida)[0] + ".kicad_dru", "w") as f:
    f.write('(version 1)\n(rule "uma ponte termica basta"\n  (constraint min_resolved_spokes 1))\n'
            '(rule "trilha fina perto de pad (JLCPCB 0,09 mm)"\n  (constraint track_width (min 0.1mm)))\n')
with open(os.path.splitext(saida)[0] + "-ligacoes.tsv", "w") as f:
    for fp in sorted(board.GetFootprints(), key=lambda x: x.GetReference()):
        for p in fp.Pads():
            if p.GetNetname() and p.GetNumber():
                f.write(f"{fp.GetReference()}\t{p.GetNumber()}\t{p.GetNetname()}\t{fp.GetValue()}\t{fp.GetFPIDAsString()}\n")
print(f"placa salva em {saida}: {len(list(board.GetFootprints()))} peças, {board.GetNetCount()} redes, "
      f"{len(list(board.GetTracks()))} trilhas/vias do núcleo, antena em x={ANTX}")
