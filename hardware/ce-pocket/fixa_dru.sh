#!/bin/bash
# copia a regra extra para o nome da placa roteada
cp -f "${1%.kicad_pcb}.kicad_dru" "${2%.kicad_pcb}.kicad_dru"
