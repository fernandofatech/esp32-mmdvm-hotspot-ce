"""Dissipação do carregador (U12, TP4054) e do regulador (U13, ME6217) na placa já roteada.

Uso: python3 termico.py ce-pocket.kicad_pcb
- os pinos de terra deles ligam cheios no plano (sem alívio térmico): o calor sai pelo cobre;
- vias de terra em volta dos dois, ligando o cobre do verso aos planos internos; cada via que
  causar qualquer violação de DRC é retirada, então o resultado continua com DRC limpo.
Roda depois do costura.py e antes do fabricar.sh.
"""
import json
import math
import os
import subprocess
import sys
import tempfile

import pcbnew

PCB = sys.argv[1]
CLI = os.environ.get("KICAD_CLI", "kicad-cli")
PECAS = ("U12", "U13")
mm = pcbnew.FromMM


def drc(caminho):
    rel = os.path.join(tempfile.mkdtemp(), "drc.json")
    subprocess.run([CLI, "pcb", "drc", "--format", "json", "--refill-zones", "--save-board", "-o", rel, caminho],
                   capture_output=True)
    d = json.load(open(rel))
    ruins = set()
    erros = [v for v in d.get("violations", []) if v["severity"] == "error"]
    # avisos que pesam para uma via nova: furo colado em furo, via solta, via embaixo da serigrafia
    avisos = [v for v in d.get("violations", []) if v["type"] in ("hole_to_hole", "via_dangling", "silk_over_copper")]
    for v in erros + avisos + d.get("unconnected_items", []):
        for it in v.get("items", []):
            ruins.add(it.get("uuid"))
    return ruins, len(erros), len(d.get("unconnected_items", []))


b = pcbnew.LoadBoard(PCB)
gnd = b.FindNet("GND")
FOLGA = mm(0.3 + 0.25)          # raio da via + folga mínima de cobre


def livre(p):
    """nenhum cobre de outra rede nem furo por perto (vias de terra existentes também contam: furo a furo)"""
    for f in b.GetFootprints():
        for pd in f.Pads():
            if pd.HitTest(p, FOLGA if pd.GetNetname() != "GND" else mm(0.15)):
                return False
    for t in b.GetTracks():
        if t.Type() == pcbnew.PCB_VIA_T:
            if t.HitTest(p, mm(0.3 + 0.5)):
                return False
        elif t.GetNetname() != "GND" and t.HitTest(p, FOLGA):
            return False
    return True


novas = []
for f in b.GetFootprints():
    if f.GetReference() not in PECAS:
        continue
    for pd in f.Pads():
        if pd.GetNetname() == "GND":
            pd.SetLocalZoneConnection(pcbnew.ZONE_CONNECTION_FULL)
    c = f.GetPosition()
    passo = mm(1.1)
    for i in range(-3, 4):
        for j in range(-3, 4):
            p = pcbnew.VECTOR2I(c.x + i * passo, c.y + j * passo)
            if math.hypot(i, j) > 3.2 or not livre(p):
                continue
            v = pcbnew.PCB_VIA(b)
            v.SetPosition(p); v.SetWidth(mm(0.6)); v.SetDrill(mm(0.3))
            v.SetLayerPair(pcbnew.F_Cu, pcbnew.B_Cu)
            v.SetNet(gnd)
            b.Add(v)
            novas.append(v.m_Uuid.AsString())
b.Save(PCB)
print("candidatas", len(novas))
for rodada in range(8):
    ruins, nv, nu = drc(PCB)
    tirar = ruins & set(novas)
    print(f"rodada {rodada}: {nv} erros, {nu} sem ligação, {len(tirar)} vias novas envolvidas")
    if not tirar:
        break
    b = pcbnew.LoadBoard(PCB)
    for t in list(b.GetTracks()):
        if t.m_Uuid.AsString() in tirar:
            b.Remove(t)
    novas = [u for u in novas if u not in tirar]
    b.Save(PCB)
print("vias térmicas mantidas", len(novas))
