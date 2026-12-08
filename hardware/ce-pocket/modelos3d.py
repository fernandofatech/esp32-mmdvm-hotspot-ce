#!/usr/bin/env python3
"""
Copy of the board for the 3D export, with every 3D model path made absolute.

The modem core came from MMDVM_HS_Hat with ${KISYS3DMOD} paths and .wrl models, which KiCad 10
does not resolve in kicad-cli, so the ADF7021, the STM32 and the crystals were missing from the
renders. This writes ce-pocket-3d.kicad_pcb with paths into the KiCad 3D library (.step) and lists
the models the library does not have (the scene draws those: USB-C, micro-SD, switch, buttons).

  python3 modelos3d.py /path/to/KiCad/3dmodels
"""
import os
import re
import sys

LIB = os.path.abspath(sys.argv[1])
SUBST = {"User Library-ABM3-1.STEP": "Crystal.3dshapes/Crystal_SMD_5032-2Pin_5.0x3.2mm.step"}

s = open("ce-pocket.kicad_pcb").read()
falta = set()


def troca(m):
    p = m.group(1)
    for nome, novo in SUBST.items():
        if p.endswith(nome):
            p = "${LIB}/" + novo
    p = re.sub(r"^\$\{(KISYS3DMOD|KICAD\d+_3DMODEL_DIR)\}|^\$\{LIB\}", LIB, p)
    if p.endswith(".wrl"):
        p = p[:-4] + ".step"
    if not os.path.exists(p):
        falta.add(p.replace(LIB, "<lib>"))
    return '(model "' + p + '"'


open("ce-pocket-3d.kicad_pcb", "w").write(re.sub(r'\(model "([^"]*)"', troca, s))
print("wrote ce-pocket-3d.kicad_pcb")
for p in sorted(falta):
    print("not in the library:", p)
