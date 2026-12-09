"""BOM e posição da CE Pocket nos formatos da JLCPCB e da PCBWay, lidos da própria placa.

A fábrica monta o verso (lado B): modem, ESP32, carregador, regulador, conectores SMD.
Por padrão a fábrica monta os dois lados (frente: knob, botões, LEDs). Só a tela não
é soldada: o flat encaixa no J11 e trava. Com --so-verso a frente sai da montagem. Os códigos LCSC abaixo são de peças
comuns: confira no casamento de BOM da JLCPCB antes de pagar, o estoque muda.
Uso: python3 fab_pocket.py placa.kicad_pcb posicao-kicad.csv BOM_da_Hat.csv saida/
"""
import collections
import csv
import os
import sys

import pcbnew

placa, pos_csv, hat_bom, F = [a for a in sys.argv[1:] if not a.startswith("--")][:4]

LCSC = {
    "ADF7021": "C578990", "STM32F103C8T6": "C8734", "TCXO": "C253719",
    "TLV70233_SOT23-5": "C26833", "ESP32-S3-WROOM-1-N16R8": "C2913202",
    "TP4054": "C32574", "ME6217C33M5G": "C427602", "USB-C": "C165948",
    "AO3401A": "C15127", "B5819W": "C8598", "USBLC6-2SC6": "C7519", "S8050": "C2146",
    "SMA edge": "C496549", "EC11E knob": "C470743",
    "PAM8302AASCR": "C113367",
    "SCREEN": "C318884", "RESET": "C318884",
}
LCSC_PAC = {("1k", "R_0805_2012Metric"): "C17513"}
MPN = {
    "ESP32-S3-WROOM-1-N16R8": ("Espressif", "ESP32-S3-WROOM-1-N16R8"),
    "TP4054": ("any", "TP4054 (SOT-23-5 Li-ion charger)"),
    "ME6217C33M5G": ("MICRONE", "ME6217C33M5G"),
    "USB-C": ("Korean Hroparts", "TYPE-C-31-M-12"),
    "AO3401A": ("AOS", "AO3401A"), "B5819W": ("any", "B5819W SOD-123"),
    "USBLC6-2SC6": ("ST", "USBLC6-2SC6"), "S8050": ("any", "S8050 SOT-23"),
    "SMA edge": ("any", "SMA female edge mount, 1.6 mm board"),
    "EC11E knob": ("Alps", "EC11E with push switch, 20 mm shaft"),
    "ON/OFF": ("SHOU HAN", "MSK12C02"), "LiPo 3.7V": ("JST", "S2B-PH-SM4-TB"),
    "LiPo 3.7V PicoBlade": ("Molex", "53261-0271 (PicoBlade 1.25 mm, 2 pins, right angle SMD)"),
    "microSD push-push": ("Molex", "104031-0811 (microSD, push-push, 1.28 mm)"),
    "FPC 30p 0.5mm (TFT 1.9in)": ("Hirose", "FH12-30S-0.5SH"),
    "SCREEN": ("XKB", "TS-1187A-B-A-B"), "RESET": ("XKB", "TS-1187A-B-A-B"),
    "Qwiic I2C (JST SH 4P)": ("JST", "BM04B-SRSS-TB"),
    "TCA9534PWR": ("TI", "TCA9534PWR (or PCA9534PW, same pinout)"),
    "PAM8302AASCR": ("Diodes", "PAM8302AASCR"),
}
# LEDs de emissão lateral (borda de cima): 1,6 x 0,6 mm, ângulo reto, a cor está no valor
for _cor in ("red", "green", "blue", "yellow"):
    for _nome in ("TX", "RX", "NET", "WIFI", "AUX", "L1", "L2", "L3", "L4", "CHG"):
        MPN[f"{_cor} {_nome}"] = ("Kingbright or equivalent", f"APA1606 series right-angle SMD LED, {_cor}")
MAO = {"F"} if "--so-verso" in sys.argv else set()

# fabricante e código da BOM original do MMDVM_HS_Hat, para as peças do modem
hat = {}
for r in csv.DictReader(open(hat_bom, encoding="utf-8")):
    for ref in r["Refs"].replace(",", ";").split(";"):
        hat[ref.strip()] = (r.get("MFR", "").strip(), r.get("MPN", "").strip())

b = pcbnew.LoadBoard(placa)
grupos = collections.OrderedDict()
lado = {}
for f in sorted(b.GetFootprints(), key=lambda f: f.GetReference()):
    ref = f.GetReference()
    if ref.startswith(("H", "TP")):
        continue
    s = "B" if f.IsFlipped() else "F"
    lado[ref] = s
    pac = f.GetFPIDAsString().split(":")[-1]
    grupos.setdefault((f.GetValue(), pac, s), []).append(ref)

montadas = set()
with open(os.path.join(F, "bom-jlcpcb.csv"), "w", newline="", encoding="utf-8") as fj, \
     open(os.path.join(F, "bom-pcbway.csv"), "w", newline="", encoding="utf-8") as fp:
    wj, wp = csv.writer(fj), csv.writer(fp)
    wj.writerow(["Comment", "Designator", "Footprint", "LCSC"])
    wp.writerow(["Item #", "Designator", "Qty", "Manufacturer", "Mfg Part #", "Description / Value",
                 "Package/Footprint", "Type", "Your Instructions / Notes"])
    for i, ((val, pac, s), refs) in enumerate(grupos.items(), 1):
        fab, mpn = MPN.get(val) or hat.get(refs[0]) or ("any", val)
        if s in MAO:
            nota = "hand solder (front side), see hardware/ce-pocket/README.md"
        else:
            lc = LCSC.get(val) or LCSC_PAC.get((val, pac), "")
            face = "top side" if s == "F" else "bottom side"
            nota = f"LCSC {lc} or equivalent, {face}" if lc else f"assemble ({face})"
            montadas.update(refs)
            wj.writerow([val, ",".join(refs), pac, lc])
        tipo = "Thru-Hole" if val in ("EC11E knob",) else "SMD"
        wp.writerow([i, ",".join(refs), len(refs), fab or "any", mpn or val, val, pac, tipo, nota])
    wp.writerow([len(grupos) + 1, "LCD1", 1, "any", "1.9in IPS TFT 170x320, ST7789, 8-bit parallel, 30-pin 0.5 mm FPC",
                 "1.9in TFT", "FPC to J11", "Manual",
                 "NOT soldered: insert the flex through the slot into J11 (back) and close the latch; "
                 "fix the panel on the front with double-sided tape inside the silkscreen outline. "
                 "If you cannot, ship the panel loose."])

pos = list(csv.DictReader(open(pos_csv, encoding="utf-8")))
with open(os.path.join(F, "posicao-jlcpcb.csv"), "w", newline="", encoding="utf-8") as fj, \
     open(os.path.join(F, "posicao-pcbway.csv"), "w", newline="", encoding="utf-8") as fp:
    wj, wp = csv.writer(fj), csv.writer(fp)
    wj.writerow(["Designator", "Mid X", "Mid Y", "Layer", "Rotation"])
    wp.writerow(["Designator", "Footprint", "Mid X", "Mid Y", "Layer", "Rotation"])
    for p in pos:
        if p["Ref"] not in montadas:
            continue
        cima = p["Side"].lower() == "top"
        wj.writerow([p["Ref"], p["PosX"] + "mm", p["PosY"] + "mm", "Top" if cima else "Bottom", p["Rot"]])
        wp.writerow([p["Ref"], p["Package"], p["PosX"], p["PosY"], "T" if cima else "B", p["Rot"]])
mao = sorted(r for r, s in lado.items() if s in MAO)
print(f"BOM: {len(grupos)} linhas; fábrica monta {len(montadas)} peças; à mão: {' '.join(mao) or 'nada'}; tela só encaixa")
