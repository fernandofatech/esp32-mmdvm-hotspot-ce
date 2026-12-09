"""Converte a BOM e a posição do KiCad para os formatos da PCBWay e da JLCPCB.
Só entram as peças SMD que a fábrica solda; conectores e o encoder são de furo e
vão à mão (ou pelo serviço de THT da fábrica, se você pedir)."""
import csv, os, sys
F = sys.argv[1]
SMD = ("R", "C")          # prefixos que a fábrica monta
# Peças básicas da JLCPCB/LCSC (confira no site antes de pedir: estoque muda).
LCSC = {("33R", "R_0603"): "C23140", ("10nF", "C_0603"): "C57112", ("100nF", "C_0603"): "C14663",
        ("10uF", "C_0805"): "C15850", ("47uF", "C_1206"): "C96123"}
MPN = {("33R", "R_0603"): "0603 33R 1%", ("10nF", "C_0603"): "0603 10nF X7R 50V",
       ("100nF", "C_0603"): "0603 100nF X7R 50V", ("10uF", "C_0805"): "0805 10uF X5R 16V",
       ("47uF", "C_1206"): "1206 47uF X5R 10V"}
bom = list(csv.DictReader(open(os.path.join(F, "bom-kicad.csv"), encoding="utf-8")))
pos = list(csv.DictReader(open(os.path.join(F, "posicao-kicad.csv"), encoding="utf-8")))
def chave(valor, fp):
    for (v, f) in LCSC:
        if v == valor and f in fp:
            return (v, f)
smd = [b for b in bom if b["Designator"].split(",")[0].strip()[0] in SMD and chave(b["Value"], b["Footprint"])]
refs_smd = {r.strip() for b in smd for r in b["Designator"].split(",")}
with open(os.path.join(F, "bom-jlcpcb.csv"), "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f); w.writerow(["Comment", "Designator", "Footprint", "LCSC"])
    for b in smd:
        k = chave(b["Value"], b["Footprint"])
        w.writerow([b["Value"], b["Designator"], b["Footprint"].split(":")[-1], LCSC[k]])
with open(os.path.join(F, "bom-pcbway.csv"), "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f)
    w.writerow(["Item #", "Designator", "Qty", "Manufacturer", "Mfg Part #", "Description / Value",
                "Package/Footprint", "Type", "Your Instructions / Notes"])
    for i, b in enumerate(bom, 1):
        k = chave(b["Value"], b["Footprint"])
        tipo = "SMD" if k else "Thru-Hole"
        nota = f"LCSC {LCSC[k]} or equivalent" if k else "hand solder, see hardware/ce-lite/README.md"
        w.writerow([i, b["Designator"], b["Qty"], "any", MPN.get(k, b["Value"]), b["Value"],
                    b["Footprint"].split(":")[-1], tipo, nota])
with open(os.path.join(F, "posicao-jlcpcb.csv"), "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f); w.writerow(["Designator", "Mid X", "Mid Y", "Layer", "Rotation"])
    for p in pos:
        if p["Ref"] in refs_smd:
            w.writerow([p["Ref"], p["PosX"] + "mm", p["PosY"] + "mm",
                        "Top" if p["Side"].lower() == "top" else "Bottom", p["Rot"]])
with open(os.path.join(F, "posicao-pcbway.csv"), "w", newline="", encoding="utf-8") as f:
    w = csv.writer(f); w.writerow(["Designator", "Footprint", "Mid X", "Mid Y", "Layer", "Rotation"])
    for p in pos:
        if p["Ref"] in refs_smd:
            w.writerow([p["Ref"], p["Package"], p["PosX"], p["PosY"],
                        "T" if p["Side"].lower() == "top" else "B", p["Rot"]])
print(f"BOM: {len(bom)} linhas ({len(refs_smd)} peças SMD montadas pela fábrica)")
