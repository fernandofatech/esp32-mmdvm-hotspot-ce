"""CE Base v1: placa-base do ESP32 MMDVM Hotspot Community Edition.

Recebe, encaixados, uma LilyGO T-Display-S3 (tela para cima) e um modem MMDVM_HS
simplex no formato Raspberry Pi Zero (antena SMA para cima), mais knob EC11, chave
liga/desliga da bateria e pontos de teste. A placa é gerada inteira por este script
(posição, ligações, contorno, serigrafia e planos de terra); as trilhas saem do
Freerouting (ver rotear.sh). Rode com o Python que vem com o KiCad 10:

  .../KiCad.app/Contents/Frameworks/Python.framework/Versions/Current/bin/python3 gerar_placa.py saida.kicad_pcb

Coordenadas em mm, origem no canto superior esquerdo da placa, y para baixo (como o
KiCad). Pinagem, montagem e pedido: README.md.
"""
import math
import os
import sys

import pcbnew

KICAD_FP = os.environ.get(
    "KICAD_FP", os.path.expanduser("~/Applications/KiCad/KiCad.app/Contents/SharedSupport/footprints"))
OX, OY = 100.0, 100.0          # onde a placa fica na folha do KiCad
LARG, ALT, RAIO = 84.0, 68.0, 4.0
VERSAO = "v1.0"

mm = pcbnew.FromMM


def P(x, y):
    return pcbnew.VECTOR2I(mm(OX + x), mm(OY + y))


board = pcbnew.BOARD()
board.SetCopperLayerCount(2)

# ---------------------------------------------------------------- regras (PCBWay/JLCPCB padrão)
ds = board.GetDesignSettings()
ds.m_TrackMinWidth = mm(0.2)
ds.m_MinClearance = mm(0.2)
ds.m_ViasMinSize = mm(0.6)
ds.m_ViasMinDrill = mm(0.3)
ds.m_MinThroughDrill = mm(0.3)
ds.m_CopperEdgeClearance = mm(0.4)
ds.m_HoleToHoleMin = mm(0.5)
ds.SetBoardThickness(mm(1.6))
nc = ds.m_NetSettings
default = nc.GetDefaultNetclass()
default.SetClearance(mm(0.2))
default.SetTrackWidth(mm(0.3))
default.SetViaDiameter(mm(0.7))
default.SetViaDrill(mm(0.35))
power = pcbnew.NETCLASS("Power")
power.SetClearance(mm(0.25))
power.SetTrackWidth(mm(0.6))
power.SetViaDiameter(mm(0.9))
power.SetViaDrill(mm(0.45))
nc.SetNetclass("Power", power)

# ---------------------------------------------------------------- redes
NETS = {}


def net(nome):
    if nome not in NETS:
        n = pcbnew.NETINFO_ITEM(board, nome)
        board.Add(n)
        NETS[nome] = n
    return NETS[nome]


for n in ("+3V3", "GND", "VBUS", "+5V_MODEM", "VBAT_IN", "VBAT_TD"):
    nc.SetNetclassPatternAssignment(n, "Power")

# ---------------------------------------------------------------- footprints
LIGACOES = []   # (ref, pad, rede) para o esquema e a conferência


def carregar(lib, nome):
    fp = pcbnew.FootprintLoad(os.path.join(KICAD_FP, lib + ".pretty"), nome)
    if fp is None:
        raise SystemExit(f"footprint não encontrado: {lib}:{nome}")
    fp.SetFPID(pcbnew.LIB_ID(lib, nome))
    return fp


def colocar(lib, nome, ref, valor, alvo=None, centro=None, rot=0.0, redes=None, lado="F"):
    """Coloca o footprint. alvo = {pad: (x, y)}: escolhe a rotação (0/90/180/270) e a
    posição que levam esses pads exatamente aos pontos pedidos (para conectores que
    têm de casar com a placa de outra pessoa). centro = (x, y) + rot para o resto."""
    fp = carregar(lib, nome)
    fp.SetReference(ref)
    fp.SetValue(valor)
    board.Add(fp)
    if lado == "B":
        fp.Flip(fp.GetPosition(), pcbnew.FLIP_DIRECTION_TOP_BOTTOM)
    if alvo:
        achou = False
        for ang in (0.0, 90.0, 180.0, 270.0):
            fp.SetOrientationDegrees(ang)
            fp.SetPosition(P(0, 0))
            itens = list(alvo.items())
            p0 = fp.FindPadByNumber(itens[0][0]).GetPosition()
            dx = mm(OX + itens[0][1][0]) - p0.x
            dy = mm(OY + itens[0][1][1]) - p0.y
            fp.SetPosition(pcbnew.VECTOR2I(P(0, 0).x + dx, P(0, 0).y + dy))
            ok = all(abs(fp.FindPadByNumber(k).GetPosition().x - mm(OX + v[0])) < mm(0.01) and
                     abs(fp.FindPadByNumber(k).GetPosition().y - mm(OY + v[1])) < mm(0.01) for k, v in itens)
            if ok:
                achou = True
                break
        if not achou:
            raise SystemExit(f"{ref}: nenhuma rotação leva os pads {list(alvo)} aos pontos pedidos")
    else:
        fp.SetOrientationDegrees(rot)
        fp.SetPosition(P(*centro))
    for pad, rede in (redes or {}).items():
        achou = False
        for pd in fp.Pads():
            if pd.GetNumber() == str(pad):
                pd.SetNet(net(rede))
                achou = True
        if not achou:
            raise SystemExit(f"{ref}: pad {pad} não existe")
        LIGACOES.append((ref, str(pad), rede))
    return fp


# ---- modem MMDVM_HS (formato Pi Zero), girado 180°: conector embaixo, SMA no alto à direita.
# Coordenadas do Pi (origem embaixo à esquerda, y para cima, conector no alto em y=26,5):
# pino n -> x = 8,37 + 2,54*((n-1)//2), y = 25,23 (ímpar) / 27,77 (par).
# Girado 180° e posto com o canto em (2, 2): X = 67 - x, Y = 2 + y.
MX, MY = 2.0, 2.0


def modem(x, y):
    return (MX + 65.0 - x, MY + y)


def pino_modem(n):
    k = (n - 1) // 2
    return modem(8.37 + 2.54 * k, 25.23 if n % 2 else 27.77)


redes_modem = {1: "+3V3", 17: "+3V3", 2: "+5V_MODEM", 4: "+5V_MODEM",
               6: "GND", 9: "GND", 14: "GND", 20: "GND", 25: "GND", 30: "GND", 34: "GND", 39: "GND",
               8: "MODEM_RXD", 10: "MODEM_TXD", 38: "MODEM_BOOT0", 40: "MODEM_NRST"}
j1 = colocar("Connector_PinHeader_2.54mm", "PinHeader_2x20_P2.54mm_Vertical", "J1", "MMDVM_HS modem",
             alvo={"1": pino_modem(1), "2": pino_modem(2), "3": pino_modem(3)}, redes=redes_modem)
for pd in j1.Pads():   # terra do modem ligado cheio ao plano (o modem puxa corrente em rajadas no TX)
    if pd.GetNetname() == "GND":
        pd.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)
for i, (hx, hy) in enumerate(((3.5, 3.5), (61.5, 3.5), (3.5, 26.5), (61.5, 26.5))):
    colocar("MountingHole", "MountingHole_2.7mm_M2.5", f"H{i + 1}", "M2.5 modem", centro=modem(hx, hy)).Reference().SetVisible(False)
SMA = modem(11.04, 4.49)

# ---- T-Display-S3, tela para cima, USB-C na borda esquerda.
# Vista de frente (u através da largura, 0..25,49; v a partir da borda do USB): P1 em u=1,33,
# P2 em u=24,19, pino n em v = 24,00 + 2,54*(n-1). Girada 90° (USB para a esquerda):
# X = TX + v, Y = TY + u.
TX, TY = 0.5, 36.0


def tdisp(u, v):
    return (TX + v, TY + u)


def pino_td(fila, n):
    return tdisp(1.33 if fila == 1 else 24.19, 24.00 + 2.54 * (n - 1))


p1 = {1: "+3V3", 2: "GND", 3: "GND", 7: "MODEM_BOOT0", 8: "MODEM_NRST", 9: "ESP_RX", 10: "ESP_TX",
      11: "GND", 12: "GND"}   # 5=GPIO16, 6=GPIO21 livres
p2 = {1: "VBUS", 2: "GND", 8: "ENC_SW", 10: "ENC_A", 11: "ENC_B", 12: "+3V3"}   # 8 = GPIO10
colocar("Connector_PinSocket_2.54mm", "PinSocket_1x12_P2.54mm_Vertical", "J2", "T-Display-S3 P1",
        alvo={"1": pino_td(1, 1), "2": pino_td(1, 2)}, redes=p1)
colocar("Connector_PinSocket_2.54mm", "PinSocket_1x12_P2.54mm_Vertical", "J3", "T-Display-S3 P2",
        alvo={"1": pino_td(2, 1), "2": pino_td(2, 2)}, redes=p2)
for ref, u in (("H5", 25.49 - 2.65), ("H6", 25.49 - 22.66)):
    colocar("MountingHole", "MountingHole_2.2mm_M2", ref, "M2 T-Display", centro=tdisp(u, 57.66)).Reference().SetVisible(False)

# ---- knob EC11 (eixo à direita da tela)
EIXO = (73.0, TY + 12.745)
colocar("Rotary_Encoder", "RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm", "SW2", "EC11E (knob)",
        alvo={"A": (EIXO[0] - 7.5, EIXO[1] - 2.5), "B": (EIXO[0] - 7.5, EIXO[1] + 2.5)},
        redes={"A": "ENC_A", "B": "ENC_B", "C": "GND", "S1": "ENC_SW", "S2": "GND"})

# ---- bateria: JST-PH de entrada -> chave -> PicoBlade 1,25 até a T-Display
colocar("Connector_JST", "JST_PH_B2B-PH-K_1x02_P2.00mm_Vertical", "J4", "BATT 3.7V (JST-PH)",
        centro=(72.0, 11.0), rot=0, redes={1: "VBAT_IN", 2: "GND"})
colocar("Button_Switch_SMD", "SW_SPDT_PCM12", "SW1", "ON/OFF", centro=(LARG - 3.0, 21.0), rot=90,
        redes={2: "VBAT_IN", 1: "VBAT_TD"})
colocar("Connector_Molex", "Molex_PicoBlade_53047-0210_1x02_P1.25mm_Vertical", "J5", "to T-Display BAT",
        centro=(12.0, TY + 12.0), rot=0, redes={1: "VBAT_TD", 2: "GND"})

# ---- passivos
colocar("Capacitor_SMD", "C_1206_3216Metric", "C1", "47uF", centro=(58.0, 23.5), rot=0,
        redes={1: "+3V3", 2: "GND"})
colocar("Capacitor_SMD", "C_0805_2012Metric", "C2", "10uF", centro=(36.0, 24.0), rot=0,
        redes={1: "+3V3", 2: "GND"})
colocar("Capacitor_SMD", "C_0603_1608Metric", "C3", "100nF", centro=(40.5, 24.0), rot=0,
        redes={1: "+3V3", 2: "GND"})
colocar("Resistor_SMD", "R_0603_1608Metric", "R1", "33R", centro=(50.0, 33.4), rot=90,
        redes={1: "MODEM_RXD", 2: "ESP_TX"})
colocar("Resistor_SMD", "R_0603_1608Metric", "R2", "33R", centro=(46.0, 33.4), rot=90,
        redes={1: "MODEM_TXD", 2: "ESP_RX"})
colocar("Capacitor_SMD", "C_0603_1608Metric", "C4", "10nF", centro=(64.5, 59.2), rot=0,
        redes={1: "ENC_A", 2: "GND"})
colocar("Capacitor_SMD", "C_0603_1608Metric", "C5", "10nF", centro=(68.5, 59.2), rot=0,
        redes={1: "ENC_B", 2: "GND"})
colocar("Jumper", "SolderJumper-2_P1.3mm_Open_RoundedPad1.0x1.5mm", "JP1", "5V to modem",
        centro=(67.5, 35.0), rot=0, redes={1: "VBUS", 2: "+5V_MODEM"})
for i, (nome, xy) in enumerate((("+3V3", (71.0, 63.5)), ("GND", (74.5, 63.5)),
                                 ("ESP_TX", (64.0, 63.5)), ("ESP_RX", (67.5, 63.5)))):
    colocar("TestPoint", "TestPoint_Pad_D1.5mm", f"TP{i + 1}", nome, centro=xy, redes={1: nome})
for i, xy in enumerate(((LARG - 4.0, 4.0), (LARG - 4.0, ALT - 4.0), (4.0, ALT - 3.5))):
    colocar("MountingHole", "MountingHole_3.2mm_M3", f"H{7 + i}", "M3 case", centro=xy).Reference().SetVisible(False)

# ---------------------------------------------------------------- contorno (retângulo arredondado)
def linha(a, b, camada=pcbnew.Edge_Cuts, larg=0.1):
    s = pcbnew.PCB_SHAPE(board)
    s.SetShape(pcbnew.SHAPE_T_SEGMENT)
    s.SetStart(P(*a)); s.SetEnd(P(*b))
    s.SetLayer(camada); s.SetWidth(mm(larg))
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

# ---------------------------------------------------------------- serigrafia
def texto(t, xy, tam=1.0, camada=pcbnew.F_SilkS, negrito=False, ang=0.0, just=0):
    tx = pcbnew.PCB_TEXT(board)
    tx.SetText(t)
    tx.SetPosition(P(*xy))
    tx.SetLayer(camada)
    tx.SetTextSize(pcbnew.VECTOR2I(mm(tam), mm(tam)))
    tx.SetTextThickness(mm(tam * (0.2 if negrito else 0.15)))
    tx.SetTextAngleDegrees(ang)
    if just < 0:
        tx.SetHorizJustify(pcbnew.GR_TEXT_H_ALIGN_LEFT)
    elif just > 0:
        tx.SetHorizJustify(pcbnew.GR_TEXT_H_ALIGN_RIGHT)
    if camada in (pcbnew.B_SilkS, pcbnew.B_Cu):
        tx.SetMirrored(True)
    board.Add(tx)


S = pcbnew.F_SilkS
# contornos das placas que encaixam (guia de montagem)
ret_arred(MX, MY, MX + 65.0, MY + 30.0, 3.0, S, 0.15)
ret_arred(TX, TY, TX + 60.78, TY + 25.49, 1.0, S, 0.15)
texto("MMDVM_HS MODEM (Pi Zero size)", (MX + 32.5, MY + 13.0), 1.2, S, True)
texto("antenna up  /  pins down", (MX + 32.5, MY + 15.4), 0.9, S)
texto("ANT", (SMA[0], SMA[1] + 4.2), 0.9, S)
texto("T-DISPLAY-S3  (screen up)", (TX + 38.0, TY + 8.0), 1.2, S, True)
texto("USB-C", (TX + 4.5, TY + 16.5), 0.9, S)
texto("power + firmware", (TX + 6.6, TY + 18.3), 0.7 + 0.1, S)
texto("<", (TX + 1.2, TY + 12.9), 1.2, S, True)
texto("GPIO 43 TX / 44 RX / 17 BOOT0 / 18 RESET", (TX + 38.0, TY + 10.3), 0.8, S)
texto("knob: A=GPIO2  B=GPIO1  push=GPIO10", (TX + 38.0, TY + 15.2), 0.8, S)
texto("KNOB", (EIXO[0] + 6.5, EIXO[1] + 10.4), 1.0, S, True)
texto("BATT", (73.0, 6.6), 1.0, S, True)
texto("+  -", (73.0, 14.8), 0.9, S)
texto("ON", (LARG - 7.4, 18.4), 0.9, S)
texto("OFF", (LARG - 7.6, 23.6), 0.9, S)
texto("+ -", (16.0, TY + 12.0), 0.8, S)
texto("5V>modem", (67.5, 37.4), 0.8, S)
texto("3V3  GND", (72.8, 65.6), 0.8, S)
texto("TX   RX", (65.8, 65.6), 0.8, S)

B = pcbnew.B_SilkS
texto("ESP32 MMDVM HOTSPOT", (38.0, 5.0), 2.2, B, True)
texto("COMMUNITY EDITION", (38.0, 8.6), 1.8, B, True)
texto(f"CE Base {VERSAO}  -  carrier for T-Display-S3 + MMDVM_HS modem", (38.0, 11.8), 1.0, B, True)
texto("Built by the open source amateur radio community", (38.0, 14.6), 1.0, B)
texto("github.com/fernandofatech/esp32-mmdvm-hotspot-ce", (38.0, 16.8), 0.9, B)
texto("Open hardware: CERN-OHL-S-2.0", (38.0, 18.8), 0.9, B)
texto("Ham radio only. Licence required to transmit.", (38.0, 20.8), 0.9, B)
# homenagem (a mesma do README e da tela de créditos do firmware)
texto("IN MEMORY OF GUSTAVO, PU4BLA", (38.0, 41.2), 1.3, B, True)
texto("Silent Key, 2024", (38.0, 43.4), 0.9, B)
texto("His videos taught a generation of hams", (38.0, 45.4), 0.9, B)
texto("to build hotspots and use DMR.", (38.0, 47.2), 0.9, B)
texto("Em memória do Gustavo. 73, amigo.", (38.0, 49.4), 0.9, B, True)
logo = carregar("Symbol", "OSHW-Logo2_9.8x8mm_SilkScreen")
logo.SetReference("LOGO1"); logo.SetValue("OSHW")
logo.Reference().SetVisible(False); logo.Value().SetVisible(False)
logo.SetBoardOnly(True); logo.SetExcludedFromBOM(True); logo.SetExcludedFromPosFiles(True)
board.Add(logo)
logo.SetPosition(P(26.0, 54.6))
logo.Flip(logo.GetPosition(), pcbnew.FLIP_DIRECTION_LEFT_RIGHT)
texto("73!", (50.0, 54.6), 2.5, B, True)

# ---------------------------------------------------------------- planos de terra nas duas faces
for camada in (pcbnew.F_Cu, pcbnew.B_Cu):
    z = pcbnew.ZONE(board)
    z.SetLayer(camada)
    z.SetNet(net("GND"))
    z.SetLocalClearance(mm(0.3))
    z.SetMinThickness(mm(0.25))
    z.SetPadConnection(pcbnew.ZONE_CONNECTION_THERMAL)
    z.SetThermalReliefGap(mm(0.3))
    z.SetThermalReliefSpokeWidth(mm(0.4))
    o = z.Outline()
    o.NewOutline()
    for x, y in ((0.3, 0.3), (LARG - 0.3, 0.3), (LARG - 0.3, ALT - 0.3), (0.3, ALT - 0.3)):
        o.Append(mm(OX + x), mm(OY + y))
    board.Add(z)

# ---------------------------------------------------------------- saída
saida = sys.argv[1] if len(sys.argv) > 1 else "ce-base.kicad_pcb"
board.Save(saida)
with open(os.path.splitext(saida)[0] + "-ligacoes.tsv", "w") as f:
    for ref, pad, rede in LIGACOES:
        f.write(f"{ref}\t{pad}\t{rede}\n")
print(f"placa salva em {saida}: {len(list(board.GetFootprints()))} peças, {len(NETS)} redes")
