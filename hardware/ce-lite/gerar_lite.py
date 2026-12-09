"""CE Lite v1: a versão barata do ESP32 MMDVM Hotspot Community Edition.

Placa de 2 camadas, só peças de furo (solda à mão, sem montagem na fábrica), que recebe
três módulos prontos encaixados:
  - ESP32-S3-DevKitC-1 N16R8 (ou clone com a mesma pinagem 2x22), USB para baixo
  - modem MMDVM_HS simplex no formato Raspberry Pi Zero (antena SMA para cima)
  - tela IPS 1,9" ST7789 170x320 SPI de 8 pinos (GND VCC SCL SDA RES DC CS BLK)
mais knob EC11, botão, LED de status e dois capacitores. Gerada inteira por este script;
as trilhas saem do Freerouting (rotear.py). Rode com o Python do KiCad 10:

  .../KiCad.app/Contents/Frameworks/Python.framework/Versions/Current/bin/python3 gerar_lite.py ce-lite.kicad_pcb

Coordenadas em mm, origem no canto superior esquerdo, y para baixo (como o KiCad).
A pinagem tem de bater com src/boards/board_ce_lite.h do firmware.
"""
import math
import os
import sys

import pcbnew

KICAD_FP = os.environ.get(
    "KICAD_FP", os.path.expanduser("~/Applications/KiCad/KiCad.app/Contents/SharedSupport/footprints"))
OX, OY = 100.0, 100.0          # onde a placa fica na folha do KiCad
LARG, ALT, RAIO = 98.0, 74.0, 3.0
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


for n in ("+3V3", "GND", "+5V"):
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


# ---- ESP32-S3-DevKitC-1 em pé à esquerda, USB para baixo (passa da borda de baixo).
# Vista de cima com a antena em cima: J1 à esquerda, J3 à direita, 22.86 mm entre as fileiras,
# pino 1 (3V3 / GND) em cima. Pinagem: docs da Espressif, ESP32-S3-DevKitC-1 v1.1.
DKX, DKY = 3.0, 17.0            # pino 1 do J1


def dk(fila, n):
    return (DKX + (0.0 if fila == 1 else 22.86), DKY + 2.54 * (n - 1))


j1 = {1: "+3V3", 2: "+3V3", 4: "ENC_A", 5: "ENC_B", 6: "BTN2", 7: "LED",
      8: "MODEM_NRST", 9: "MODEM_BOOT0", 10: "ESP_TX", 11: "ESP_RX",
      15: "TFT_DC", 16: "TFT_CS", 17: "TFT_SDA", 18: "TFT_SCL", 19: "TFT_BLK", 20: "TFT_RES",
      21: "+5V", 22: "GND"}
j3 = {1: "GND", 14: "ENC_SW", 21: "GND", 22: "GND"}
colocar("Connector_PinSocket_2.54mm", "PinSocket_1x22_P2.54mm_Vertical", "J1", "DevKit J1",
        alvo={"1": dk(1, 1), "2": dk(1, 2)}, redes=j1)
colocar("Connector_PinSocket_2.54mm", "PinSocket_1x22_P2.54mm_Vertical", "J3", "DevKit J3",
        alvo={"1": dk(3, 1), "2": dk(3, 2)}, redes=j3)

# ---- modem MMDVM_HS (formato Pi Zero) no alto à direita, girado 180°: conector embaixo,
# SMA no alto à direita. Coordenadas do Pi (origem embaixo à esquerda, y para cima):
# pino n -> x = 8,37 + 2,54*((n-1)//2), y = 25,23 (ímpar) / 27,77 (par).
MX, MY = 32.0, 1.5


def modem(x, y):
    return (MX + 65.0 - x, MY + y)


def pino_modem(n):
    k = (n - 1) // 2
    return modem(8.37 + 2.54 * k, 25.23 if n % 2 else 27.77)


redes_modem = {1: "+3V3", 17: "+3V3", 2: "+5V", 4: "+5V",
               6: "GND", 9: "GND", 14: "GND", 20: "GND", 25: "GND", 30: "GND", 34: "GND", 39: "GND",
               8: "ESP_TX", 10: "ESP_RX", 38: "MODEM_BOOT0", 40: "MODEM_NRST"}
jm = colocar("Connector_PinHeader_2.54mm", "PinHeader_2x20_P2.54mm_Vertical", "J2", "MMDVM_HS modem",
             alvo={"1": pino_modem(1), "2": pino_modem(2), "3": pino_modem(3)}, redes=redes_modem)
for pd in jm.Pads():
    if pd.GetNetname() == "GND":
        pd.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)
for i, (hx, hy) in enumerate(((3.5, 3.5), (61.5, 3.5), (3.5, 26.5), (61.5, 26.5))):
    colocar("MountingHole", "MountingHole_2.7mm_M2.5", f"H{i + 1}", "M2.5 modem", centro=modem(hx, hy)).Reference().SetVisible(False)
SMA = modem(11.04, 4.49)

# ---- tela SPI 1,9" deitada embaixo do modem, conector de 8 pinos à esquerda (pino 1 = GND em cima)
TX0, TY0 = 32.0, 41.1           # pino 1
TELA = ("GND", "+3V3", "TFT_SCL", "TFT_SDA", "TFT_RES", "TFT_DC", "TFT_CS", "TFT_BLK")
colocar("Connector_PinSocket_2.54mm", "PinSocket_1x08_P2.54mm_Vertical", "J4", "TFT 1.9in SPI",
        alvo={"1": (TX0, TY0), "2": (TX0, TY0 + 2.54)}, redes={i + 1: n for i, n in enumerate(TELA)})

# ---- knob EC11 à direita da tela
EIXO = (90.0, 47.0)
colocar("Rotary_Encoder", "RotaryEncoder_Alps_EC11E-Switch_Vertical_H20mm", "SW1", "EC11E (knob)",
        alvo={"A": (EIXO[0] + 2.5, EIXO[1] - 7.5), "B": (EIXO[0] - 2.5, EIXO[1] - 7.5)},   # girado: pernas em cima/embaixo,
        redes={"A": "ENC_A", "B": "ENC_B", "C": "GND", "S1": "ENC_SW", "S2": "GND"})       # botão longe da tela e da borda

# ---- botão "próxima tela", LED de status e resistor
bt = colocar("Button_Switch_THT", "SW_PUSH_6mm", "SW2", "NEXT", centro=(88.5, 61.0), rot=0,
             redes={1: "BTN2", 2: "GND"})
colocar("LED_THT", "LED_D3.0mm", "D1", "LED", centro=(86.0, 70.0), rot=0, redes={1: "GND", 2: "LED_A"})
colocar("Resistor_THT", "R_Axial_DIN0207_L6.3mm_D2.5mm_P7.62mm_Horizontal", "R1", "1k",
        centro=(74.0, 70.0), rot=0, redes={1: "LED", 2: "LED_A"})

# ---- capacitores de reserva para o modem (rajadas no TX), na faixa livre embaixo da tela:
# o eletrolítico tem 11 mm de altura e não pode ficar sob a tela encaixada
colocar("Capacitor_THT", "CP_Radial_D5.0mm_P2.00mm", "C1", "100uF 10V", centro=(44.0, 68.5), rot=0,
        redes={1: "+5V", 2: "GND"})
colocar("Capacitor_THT", "C_Disc_D5.0mm_W2.5mm_P2.50mm", "C2", "100nF", centro=(52.0, 68.5), rot=0,
        redes={1: "+3V3", 2: "GND"})

# terra cheio (sem alívio térmico) onde o plano chega por um lado só: o DRC acusava ponte única
for fp in board.GetFootprints():
    if fp.GetReference() in ("C1", "J4"):
        for pd in fp.Pads():
            if pd.GetNetname() == "GND":
                pd.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)

for i, xy in enumerate(((3.5, 3.5), (LARG - 3.5, ALT - 3.5), (31.8, ALT - 3.5))):
    colocar("MountingHole", "MountingHole_3.2mm_M3", f"H{5 + i}", "M3 case", centro=xy).Reference().SetVisible(False)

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
ret_arred(MX, MY, MX + 65.0, MY + 30.0, 3.0, S, 0.15)
texto("MMDVM_HS MODEM (Pi Zero size)", (MX + 32.5, MY + 13.0), 1.2, S, True)
texto("antenna up  /  pins down", (MX + 32.5, MY + 15.4), 0.9, S)
texto("ANT", (SMA[0], SMA[1] + 4.2), 0.9, S)
# DevKit: o desenho segue a placa da Espressif (25,4 mm de largura); o USB sai pela borda de baixo
ret_arred(DKX - 2.27, DKY - 9.5, DKX + 25.13, ALT + 0.5, 1.0, S, 0.15)
texto("ESP32-S3", (DKX + 11.43, DKY + 6.0), 1.3, S, True)
texto("DevKitC-1", (DKX + 11.43, DKY + 8.2), 1.1, S, True)
texto("N16R8", (DKX + 11.43, DKY + 10.2), 1.0, S)
texto("antenna", (DKX + 11.43, DKY - 5.5), 0.9, S)
texto("USB", (DKX + 11.43, ALT - 3.0), 1.0, S, True)
texto("J1", (DKX + 2.4, DKY - 1.0), 0.8, S)
texto("J3", (DKX + 20.5, DKY - 1.0), 0.8, S)
# tela
ret_arred(TX0 - 1.8, TY0 - 4.0, TX0 + 50.5, TY0 + 21.8, 1.0, S, 0.15)
texto("1.9in IPS 170x320 SPI", (TX0 + 25.0, TY0 + 7.0), 1.2, S, True)
texto("ST7789  (screen up)", (TX0 + 25.0, TY0 + 9.4), 0.9, S)
texto("GND VCC SCL SDA RES DC CS BLK", (TX0 + 25.0, TY0 + 12.4), 0.8, S)
texto("KNOB", (EIXO[0] - 6.0, EIXO[1] - 10.6), 1.0, S, True)
texto("NEXT", (88.5, 56.4), 0.9, S, True)
texto("LED", (81.4, 67.4), 0.8, S)
texto("+5V", (45.0, 72.6), 0.8, S)
texto("3V3", (53.2, 71.4), 0.8, S)

B = pcbnew.B_SilkS
texto("ESP32 MMDVM HOTSPOT", (57.5, 40.0), 2.2, B, True)
texto("COMMUNITY EDITION", (57.5, 43.6), 1.8, B, True)
texto(f"CE Lite {VERSAO}  -  DevKit + SPI TFT + MMDVM_HS", (57.5, 46.8), 1.0, B, True)
texto("Made by the amateur radio community", (57.5, 49.6), 1.0, B)
texto("github.com/fernandofatech/esp32-mmdvm-hotspot-ce", (57.5, 51.8), 0.9, B)
texto("Open hardware: CERN-OHL-S-2.0", (57.5, 53.8), 0.9, B)
texto("Ham radio only. Licence required to transmit.", (57.5, 55.8), 0.9, B)
texto("IN MEMORY OF GUSTAVO, PU4BLA", (57.5, 60.4), 1.3, B, True)
texto("Silent Key, 2024", (57.5, 62.6), 0.9, B)
texto("Em memória do Gustavo. 73, amigo.", (57.5, 64.8), 0.9, B, True)
texto("73!", (80.0, 14.0), 3.0, B, True)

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
saida = sys.argv[1] if len(sys.argv) > 1 else "ce-lite.kicad_pcb"
board.Save(saida)
with open(os.path.splitext(saida)[0] + "-ligacoes.tsv", "w") as f:
    for ref, pad, rede in LIGACOES:
        f.write(f"{ref}\t{pad}\t{rede}\n")
print(f"placa salva em {saida}: {len(list(board.GetFootprints()))} peças, {len(NETS)} redes")
