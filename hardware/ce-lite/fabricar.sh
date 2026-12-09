#!/bin/bash
# Gera tudo que a fábrica pede a partir de ce-lite.kicad_pcb e ce-lite.kicad_sch.
# Saída em fab/: gerbers+furação (zip), BOM e posição (PCBWay e JLCPCB), STEP, PDFs e imagens.
set -euo pipefail
K=${KICAD_CLI:-kicad-cli}
P=ce-lite.kicad_pcb; S=ce-lite.kicad_sch; F=fab; G=$F/gerbers
rm -rf "$F"; mkdir -p "$G"
"$K" pcb drc --severity-error --exit-code-violations --schematic-parity -o $F/drc.txt "$P" >/dev/null || { echo "DRC com erro: veja $F/drc.txt"; exit 1; }
"$K" sch erc --severity-error --exit-code-violations -o $F/erc.txt "$S" >/dev/null || { echo "ERC com erro: veja $F/erc.txt"; exit 1; }
"$K" pcb export gerbers -o "$G" --layers F.Cu,B.Cu,F.Paste,B.Paste,F.Silkscreen,B.Silkscreen,F.Mask,B.Mask,Edge.Cuts \
     --subtract-soldermask --no-x2 --no-netlist "$P" >/dev/null
"$K" pcb export drill -o "$G/" --format excellon --excellon-separate-th --excellon-units mm \
     --generate-map --map-format gerberx2 "$P" >/dev/null
(cd "$G" && zip -q -r ../ce-lite-gerbers.zip .)
"$K" pcb export pos -o $F/posicao-kicad.csv --format csv --units mm --side both --exclude-dnp "$P" >/dev/null
"$K" sch export bom -o $F/bom-kicad.csv --fields 'Reference,Value,Footprint,${QUANTITY},LCSC' \
     --labels 'Designator,Value,Footprint,Qty,LCSC' --group-by 'Value,Footprint' --exclude-dnp "$S" >/dev/null
python3 fab_formatos.py $F
"$K" pcb export step -o $F/ce-lite.step --subst-models --no-dnp "$P" >/dev/null 2>&1 || echo "aviso: STEP não saiu"
"$K" sch export pdf -o $F/ce-lite-esquema.pdf "$S" >/dev/null
"$K" pcb export pdf -o $F/ce-lite-montagem-cima.pdf --layers F.Fab,F.Silkscreen,Edge.Cuts --mode-single "$P" >/dev/null
"$K" pcb export pdf -o $F/ce-lite-montagem-baixo.pdf --layers B.Fab,B.Silkscreen,Edge.Cuts --mirror --mode-single "$P" >/dev/null
for lado in top bottom; do
  "$K" pcb render --side $lado --width 1600 --height 1300 --quality high -o $F/ce-lite-$lado.png "$P" >/dev/null 2>&1
done
"$K" pcb render --rotate '-40,0,25' --zoom 0.9 --width 1600 --height 1200 --quality high --perspective \
     -o $F/ce-lite-3d.png "$P" >/dev/null 2>&1 || true
ls -la $F
