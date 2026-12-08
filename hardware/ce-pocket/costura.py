"""Depois do roteamento: liga ao plano os pads de terra que ficaram ilhados.

Para cada pad de GND (ou de outra rede de plano) sem ligação, procura em volta um ponto onde
caiba uma via e um trecho de trilha sem encostar em cobre de outra rede, põe a via e a trilha
e enche as zonas de novo. Uso: python3 costura.py placa.kicad_pcb
"""
import math
import sys

import pcbnew

PLANOS = ("GND",)
mm = pcbnew.FromMM
b = pcbnew.LoadBoard(sys.argv[1])
ds = b.GetDesignSettings()
VIA_D, VIA_F, LARG, FOLGA = mm(0.5), mm(0.25), mm(0.25), mm(0.2)
CAMADAS = [pcbnew.F_Cu, pcbnew.In1_Cu, pcbnew.In2_Cu, pcbnew.B_Cu]
borda = b.GetBoardEdgesBoundingBox()


def conflita(shape, camada, rede, itens):
    for it in itens:
        if it.GetNetCode() == rede or not it.IsOnLayer(camada):
            continue
        try:
            if it.GetEffectiveShape(camada).Collide(shape, FOLGA):
                return True
        except Exception:
            continue
    return False


def solto(pad, con):
    return con.GetConnectedItems(pad).__len__() == 0 or not any(
        i.Type() in (pcbnew.PCB_TRACE_T, pcbnew.PCB_VIA_T, pcbnew.PCB_ZONE_T) for i in con.GetConnectedItems(pad))


pcbnew.ZONE_FILLER(b).Fill(b.Zones())
b.BuildConnectivity()
con = b.GetConnectivity()
itens = [p for f in b.GetFootprints() for p in f.Pads()] + list(b.GetTracks())
zonas_por_rede = {}
for z in b.Zones():
    if not z.GetIsRuleArea():
        zonas_por_rede.setdefault(z.GetNetname(), []).append(z)
feitos, falhas = 0, []
for f in b.GetFootprints():
    for pad in f.Pads():
        if pad.GetNetname() not in PLANOS or pad.HasHole():
            continue
        # o pad toca alguma zona da rede? (preenchida e encostando nele)
        toca = False
        for z in zonas_por_rede.get(pad.GetNetname(), []):
            for cam in CAMADAS:
                if pad.IsOnLayer(cam) and z.IsOnLayer(cam) and z.GetFilledPolysList(cam).Collide(pad.GetPosition(), 1):
                    toca = True
        pendente = not (toca or any(i.Type() in (pcbnew.PCB_TRACE_T, pcbnew.PCB_ARC_T, pcbnew.PCB_VIA_T, pcbnew.PCB_ZONE_T)
                                    for i in con.GetConnectedItems(pad)))
        if not pendente:
            continue
        camada = pcbnew.B_Cu if pad.IsOnLayer(pcbnew.B_Cu) else pcbnew.F_Cu
        rede = pad.GetNetCode()
        c = pad.GetPosition()
        ok = False
        for r in (0.75, 0.9, 1.1, 1.3, 1.6, 2.0, 2.5):
            for k in range(24):
                a = 2 * math.pi * k / 24
                v = pcbnew.VECTOR2I(int(c.x + mm(r) * math.cos(a)), int(c.y + mm(r) * math.sin(a)))
                if not borda.Contains(v):
                    continue
                circ = pcbnew.SHAPE_CIRCLE(v, VIA_D // 2)
                seg = pcbnew.SHAPE_SEGMENT(c, v, LARG)
                if any(conflita(circ, cam, rede, itens) for cam in CAMADAS):
                    continue
                if conflita(seg, camada, rede, itens):
                    continue
                via = pcbnew.PCB_VIA(b)
                via.SetPosition(v); via.SetWidth(VIA_D); via.SetDrill(VIA_F); via.SetNet(pad.GetNet())
                via.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
                b.Add(via)
                t = pcbnew.PCB_TRACK(b)
                t.SetStart(c); t.SetEnd(v); t.SetLayer(camada); t.SetWidth(LARG); t.SetNet(pad.GetNet())
                b.Add(t)
                itens += [via, t]
                ok = True
                break
            if ok:
                break
        if ok:
            feitos += 1
        else:
            falhas.append(f"{f.GetReference()}.{pad.GetNumber()}")
# vias soltas (sinal sem zona, ligada a um item só) e vias em cima de furo de pad
redes_zona = {z.GetNetname() for z in b.Zones() if not z.GetIsRuleArea()}
b.BuildConnectivity(); con = b.GetConnectivity()
furos = [(p.GetPosition(), p.GetNetCode()) for f in b.GetFootprints() for p in f.Pads() if p.HasHole()]
tirar = []
for v in b.GetTracks():
    if v.Type() != pcbnew.PCB_VIA_T:
        continue
    ligados = [i for i in con.GetConnectedItems(v) if i.Type() in (pcbnew.PCB_TRACE_T, pcbnew.PCB_ARC_T, pcbnew.PCB_PAD_T, pcbnew.PCB_VIA_T)]
    perto_furo = any((v.GetPosition() - pp).EuclideanNorm() < mm(0.6) and nn == v.GetNetCode() for pp, nn in furos)
    if perto_furo or (v.GetNetname() != "GND" and len(ligados) == 0) or len(con.GetConnectedItems(v)) == 0:
        tirar.append(v)
vistos = set()
for v in b.GetTracks():
    if v.Type() == pcbnew.PCB_VIA_T:
        k = (round(v.GetPosition().x / 50000), round(v.GetPosition().y / 50000))
        if k in vistos and v not in tirar:
            tirar.append(v)          # via repetida no mesmo ponto
        vistos.add(k)
for v in tirar:
    b.Delete(v)
# via ligada a cobre de uma camada só não faz nada; tira e depois os tocos que sobrarem
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
for _ in range(4):
    b.BuildConnectivity(); con = b.GetConnectivity()
    lixo = []
    for t in b.GetTracks():
        if t.Type() == pcbnew.PCB_VIA_T:
            camadas = set()
            for i in con.GetConnectedItems(t):
                if i.Type() in (pcbnew.PCB_TRACE_T, pcbnew.PCB_ARC_T):
                    camadas.add(i.GetLayer())
                elif i.Type() == pcbnew.PCB_ZONE_T:
                    camadas.update(l for l in i.GetLayerSet().Seq() if i.GetFilledPolysList(l).Collide(t.GetPosition(), 1))
                else:
                    camadas.update(("pad",))
            if len(camadas) < 2:
                lixo.append(t)
        elif con.TestTrackEndpointDangling(t, False):
            lixo.append(t)
    if not lixo:
        break
    for t in lixo:
        b.Delete(t)
    tirar += lixo
print(f"vias soltas removidas: {len(tirar)}")
# vias que o roteador deixou com anel fino (furo da classe Power em via de 0,5 mm)
finas = 0
for v in b.GetTracks():
    if v.Type() == pcbnew.PCB_VIA_T and (v.GetWidth(pcbnew.F_Cu) - v.GetDrillValue()) < mm(0.2):
        v.SetWidth(v.GetDrillValue() + mm(0.25)); finas += 1
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
b.Save(sys.argv[1])
print(f"vias com anel corrigido: {finas}")
print(f"costura: {feitos} pads ligados ao plano" + (f"; sem lugar: {', '.join(falhas)}" if falhas else ""))
