"""Exporta a placa para o Freerouting, roteia e importa as trilhas de volta.
Uso: python3 (do KiCad) rotear.py entrada.kicad_pcb saida.kicad_pcb [passadas]"""
import os, subprocess, sys
import pcbnew
ent, sai = sys.argv[1], sys.argv[2]
passadas = sys.argv[3] if len(sys.argv) > 3 else "40"
jar = os.environ.get("FREEROUTING_JAR", os.path.expanduser("~/pcb-tools/freerouting.jar"))
java = os.environ.get("JAVA", "java")
b = pcbnew.LoadBoard(ent)
base = os.path.splitext(sai)[0]
dsn, ses = base + ".dsn", base + ".ses"
if not pcbnew.ExportSpecctraDSN(b, dsn):
    raise SystemExit("falha ao exportar DSN")
r = subprocess.run([java, "-jar", jar, "-de", dsn, "-do", ses, "-mp", passadas, "--gui.enabled=false",
                    "-host", "KiCad"], capture_output=True, text=True, timeout=3600)
print(r.stdout[-1500:], r.stderr[-1500:])
if not os.path.exists(ses):
    raise SystemExit("o Freerouting não gerou o SES")
if not pcbnew.ImportSpecctraSES(b, ses):
    raise SystemExit("falha ao importar SES")
pcbnew.ZONE_FILLER(b).Fill(b.Zones())
b.Save(sai)
print("roteada:", sai, "trilhas", len(b.GetTracks()))
