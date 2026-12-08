"""Separa o núcleo do modem (ADF7021 + STM32 + TCXO + regulador) da MMDVM_HS_Hat r2.0,
mantendo posição das peças e trilhas internas. O que liga ao Pi, USB, LEDs e conectores sai."""
import sys, pcbnew
b = pcbnew.LoadBoard(sys.argv[1])
TIRAR = {"PI1", "P1", "P2", "P4", "P5", "U4", "AE1", "C28", "R22", "R23", "R24", "R25", "R26"} | \
        {f"D{i}" for i in range(1, 11)} | {f"R{i}" for i in range(11, 21)}
REDES_FORA = {"+5V", "/xUDP", "/xUDN", "USB_DN", "USB_DP", "DISP_TXD", "DISP_RXD", "SCL", "SDA", "TXD", "RXD",
              "SWDIO", "SWCLK", "SERVICE", "COS_LED", "PTT_LED", "DSTAR_LED", "DMR_LED", "YSF_LED", "P25_LED",
              "NXDN_LED", "POCSAG_LED", "Net-(PI1-Pad38)", "Net-(AE1-Pad1)"}
fora = [f for f in b.GetFootprints() if f.GetReference() in TIRAR or f.GetReference().startswith(("REF", "G"))]
ficam = {f.GetReference() for f in b.GetFootprints()} - {f.GetReference() for f in fora}
for f in fora:   # rede que só existe nas peças que saem: as trilhas dela saem também
    for p in f.Pads():
        n = p.GetNetname()
        if n.startswith("Net-("):
            REDES_FORA.add(n)
for f in fora:
    b.Delete(f)
for t in [t for t in b.GetTracks() if t.GetNetname() in REDES_FORA or t.GetNetname() in ("NRST", "BOOT0")]:
    b.Delete(t)
for z in [z for z in b.Zones()]:
    b.Delete(z)
for d in [d for d in b.Drawings()]:
    b.Delete(d)   # contorno e textos da Hat não servem; a Pocket tem os seus
bb = None
for f in b.GetFootprints():
    bb = f.GetBoundingBox(False) if bb is None else (bb.Merge(f.GetBoundingBox(False)) or bb)
print("núcleo:", len(b.GetFootprints()), "peças,", len(b.GetTracks()), "trilhas/vias, caixa",
      round(pcbnew.ToMM(bb.GetWidth()), 1), "x", round(pcbnew.ToMM(bb.GetHeight()), 1), "mm em",
      round(pcbnew.ToMM(bb.GetX()), 1), round(pcbnew.ToMM(bb.GetY()), 1))
print(sorted(f.GetReference() for f in b.GetFootprints()))
b.Save(sys.argv[2])
