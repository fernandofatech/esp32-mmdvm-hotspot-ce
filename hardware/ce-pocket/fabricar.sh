#!/bin/bash
# Gera tudo que a fábrica pede a partir de ce-pocket.kicad_pcb (4 camadas).
# Saída em fab/: gerbers+furação (zip), BOM e posição (PCBWay e JLCPCB), STEP, PDFs e imagens.
set -euo pipefail
K=${KICAD_CLI:-kicad-cli}
PY=${KICAD_PY:-python3}
P=ce-pocket.kicad_pcb; F=fab; G=$F/gerbers; N=ce-pocket
rm -rf "$F"; mkdir -p "$G"
"$K" pcb drc --severity-error --exit-code-violations -o $F/drc.txt "$P" >/dev/null || { echo "DRC com erro: veja $F/drc.txt"; exit 1; }
"$K" pcb export gerbers -o "$G" \
     --layers F.Cu,In1.Cu,In2.Cu,B.Cu,F.Paste,B.Paste,F.Silkscreen,B.Silkscreen,F.Mask,B.Mask,Edge.Cuts \
     --subtract-soldermask --no-x2 --no-netlist "$P" >/dev/null
"$K" pcb export drill -o "$G/" --format excellon --excellon-separate-th --excellon-units mm \
     --generate-map --map-format gerberx2 "$P" >/dev/null
(cd "$G" && zip -q -r ../$N-gerbers.zip .)
"$K" pcb export pos -o $F/posicao-kicad.csv --format csv --units mm --side both --exclude-dnp "$P" >/dev/null
"$PY" fab_pocket.py "$P" $F/posicao-kicad.csv ref/MMDVM_HS_Hat/BOM.csv $F
"$K" pcb export step -o $F/$N.step --subst-models --no-dnp "$P" >/dev/null 2>&1 || echo "aviso: STEP não saiu"
"$K" pcb export pdf -o $F/$N-montagem-frente.pdf --layers F.Fab,F.Silkscreen,Edge.Cuts --mode-single "$P" >/dev/null
"$K" pcb export pdf -o $F/$N-montagem-verso.pdf --layers B.Fab,B.Silkscreen,Edge.Cuts --mirror --mode-single "$P" >/dev/null
for lado in top bottom; do
  "$K" pcb render --side $lado --width 1800 --height 1000 --quality high -o $F/$N-$lado.png "$P" >/dev/null 2>&1
done
"$K" pcb render --rotate '-40,0,25' --zoom 0.9 --width 1600 --height 1200 --quality high --perspective \
     -o $F/$N-3d.png "$P" >/dev/null 2>&1 || true
ls -la $F
