#!/bin/bash
# Gera tudo da CE Lite do zero: placa, trilhas, esquema e arquivos de fábrica.
set -euo pipefail
cd "$(dirname "$0")"
PY=~/Applications/KiCad/KiCad.app/Contents/Frameworks/Python.framework/Versions/Current/bin/python3
export KICAD_CLI=~/Applications/KiCad/KiCad.app/Contents/MacOS/kicad-cli
$PY gerar_lite.py ce-lite-semtrilha.kicad_pcb 2>/dev/null
cp ce-lite-semtrilha-ligacoes.tsv ce-lite-ligacoes.tsv
$PY rotear.py ce-lite-semtrilha.kicad_pcb ce-lite.kicad_pcb 40 2>/dev/null | tail -1
python3 gerar_esquema.py ce-lite-ligacoes.tsv ce-lite.kicad_sch
./fabricar.sh 2>/dev/null | tail -2
grep Found fab/drc.txt
