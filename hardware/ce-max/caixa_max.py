"""Caixa da CE Max para impressão 3D: tela de 4" com toque na frente, módulos atrás, em pé num berço.

Uso: Blender -b --python caixa_max.py -- saida_dir
Gera, prontos para imprimir e sem suporte:
  frente.stl    moldura e paredes: janela da tela, colunas da tela, furo da antena (SMA de painel) no
                topo e janela do USB na lateral direita
  traseira.stl  tampa de trás: trilhos do ESP32, espaçadores do modem, ventilação
  pe.stl        berço inclinado 15 graus
e *-montada.stl na posição da montagem (para o render).

Coordenadas em mm: X para a direita, Y para cima, Z para a frente, com Z = 0 na face de trás da placa da
tela. A Max não tem placa própria: tudo é módulo pronto, ligado por jumpers.

Módulos (confira os seus antes de imprimir, as medidas variam entre vendedores):
  tela 4,0" SPI 480x320 ST7796S com toque XPT2046: placa 105,4 x 68,0 mm, furos M3 a 3,2 mm das bordas,
  área ativa 83,5 x 55,7 mm, conector de 14 pinos na borda esquerda
  YD-ESP32-S3 N16R8: 64 x 28 mm, montado de cabeça para baixo nos trilhos, pinos para a frente, USB à direita
  modem MMDVM_HS simplex (formato Pi Zero, 65 x 30 mm, furos M2.5 em 58 x 23 mm)
Antena: cabo extensor SMA macho para SMA fêmea de painel (10 cm); o conector de painel passa no furo do topo.
"""
import math
import os
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector

args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else ["caixa"]
SAIDA = args[0]
os.makedirs(SAIDA, exist_ok=True)
bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene

# ------------------------------------------------------------------ medidas (mm)
INCL = 15.0
PAREDE = 2.2
TW, TH = 105.4, 68.0                     # placa da tela
FURO_T = 3.2                             # furos da tela, a partir das bordas
AA_W, AA_H, AA_DX = 83.5, 55.7, 3.0      # área ativa e seu deslocamento para a direita (conector à esquerda)
Z_VIDRO = 1.6 + 3.9                      # face do vidro
Z_FRENTE_INT, Z_FRENTE = Z_VIDRO + 0.2, Z_VIDRO + 2.2
Z_TRAS_INT, Z_TRAS = -32.0, -34.2        # face de dentro e de fora da tampa de trás
XI, YI = 59.0, 41.0                      # meio vão interno
XO, YO = XI + PAREDE, YI + PAREDE
RAIO = 10.0                              # cantos no estilo de celular
CANTOS = [(sx * (XI - 4.5), sy * (YI - 4.5)) for sx in (-1, 1) for sy in (-1, 1)]

# ESP32 (de cabeça para baixo, USB na parede direita) e modem, na tampa de trás
ESP_W, ESP_H = 64.0, 28.0
ESP_X, ESP_Y = XI - 1.0 - ESP_W / 2, -YI + 3.0 + ESP_H / 2
Z_TRILHO = Z_TRAS_INT + 4.5              # o WROOM fica para baixo, entre os trilhos
MOD_W, MOD_H = 65.0, 30.0
MOD_X, MOD_Y = XI - 3.0 - MOD_W / 2, YI - 3.0 - MOD_H / 2
Z_MODEM = Z_TRAS_INT + 6.0               # espaçadores M2.5 de 6 mm
SMA_X = MOD_X + 20.0                     # conector de painel no topo, acima do modem
SMA_Z = -14.0


def objeto(nome, bm):
    me = bpy.data.meshes.new(nome)
    bm.to_mesh(me)
    bm.free()
    o = bpy.data.objects.new(nome, me)
    cena.collection.objects.link(o)
    return o


def aplicar(o):
    bpy.context.view_layer.objects.active = o
    for md in list(o.modifiers):
        bpy.ops.object.modifier_apply(modifier=md.name)


def caixa(nome, x0, x1, y0, y1, z0, z1, raio=0.0, chanfro=0.0, seg=2):
    bm = bmesh.new()
    if raio > 0:
        pts = []
        for cx, cy, a0 in ((x1 - raio, y1 - raio, 0), (x0 + raio, y1 - raio, 90), (x0 + raio, y0 + raio, 180),
                           (x1 - raio, y0 + raio, 270)):
            for k in range(13):
                a = math.radians(a0 + 90 * k / 12)
                pts.append((cx + raio * math.cos(a), cy + raio * math.sin(a)))
        base = [bm.verts.new((x, y, z0)) for x, y in pts]
        topo = [bm.verts.new((x, y, z1)) for x, y in pts]
        n = len(pts)
        for i in range(n):
            j = (i + 1) % n
            bm.faces.new((base[i], base[j], topo[j], topo[i]))
        bm.faces.new(list(reversed(base)))
        bm.faces.new(topo)
    else:
        bmesh.ops.create_cube(bm, size=1.0)
        for v in bm.verts:
            v.co = Vector(((x0 + x1) / 2 + v.co.x * (x1 - x0), (y0 + y1) / 2 + v.co.y * (y1 - y0),
                           (z0 + z1) / 2 + v.co.z * (z1 - z0)))
    o = objeto(nome, bm)
    if chanfro:
        md = o.modifiers.new("ch", "BEVEL")
        md.width = chanfro
        md.segments = seg
        md.limit_method = "ANGLE"
        md.angle_limit = math.radians(60)
        aplicar(o)
    return o


def cilindro(nome, cx, cy, z0, z1, r, r2=None, lados=48, eixo="z"):
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=True, segments=lados, radius1=r, radius2=r if r2 is None else r2, depth=z1 - z0)
    if eixo == "y":
        bmesh.ops.rotate(bm, verts=bm.verts, cent=(0, 0, 0), matrix=Matrix.Rotation(math.pi / 2, 3, "X"))
        bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((cx, (z0 + z1) / 2, cy)))
    else:
        bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((cx, cy, (z0 + z1) / 2)))
    return objeto(nome, bm)


def tronco(nome, cx, cy, w0, h0, w1, h1, z0, z1):
    bm = bmesh.new()
    a = [bm.verts.new((cx + sx * w0 / 2, cy + sy * h0 / 2, z0)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    b = [bm.verts.new((cx + sx * w1 / 2, cy + sy * h1 / 2, z1)) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    for i in range(4):
        j = (i + 1) % 4
        bm.faces.new((a[i], a[j], b[j], b[i]))
    bm.faces.new(list(reversed(a)))
    bm.faces.new(b)
    return objeto(nome, bm)


def booleana(alvo, corte, op="DIFFERENCE"):
    md = alvo.modifiers.new("b", "BOOLEAN")
    md.operation = op
    md.object = corte
    md.solver = "EXACT"
    aplicar(alvo)
    bpy.data.objects.remove(corte, do_unlink=True)


def juntar(alvo, *partes):
    for p in partes:
        booleana(alvo, p, "UNION")


def texto(t, x, y, tam, z0, z1, rot=0.0, verso=False):
    bpy.ops.object.text_add(location=(x, y, z0), rotation=(0, math.pi if verso else 0, rot))
    o = bpy.context.object
    o.data.body = t
    o.data.align_x = "CENTER"
    o.data.align_y = "CENTER"
    o.data.size = tam
    o.data.extrude = (z1 - z0) / 2
    o.location.z = (z0 + z1) / 2
    bpy.ops.object.convert(target="MESH")
    return o


# ------------------------------------------------------------------ frente (moldura + paredes)
frente = caixa("frente", -XO, XO, -YO, YO, Z_TRAS_INT, Z_FRENTE, RAIO, chanfro=2.0, seg=4)
booleana(frente, caixa("vao", -XI, XI, -YI, YI, Z_TRAS_INT - 1, Z_FRENTE_INT, RAIO - PAREDE))
booleana(frente, tronco("janela", AA_DX, 0, AA_W + 1.0, AA_H + 1.0, AA_W + 4.2, AA_H + 4.2,
                        Z_FRENTE_INT - 0.3, Z_FRENTE + 0.3))
# colunas da tela (parafusos M3 x 8 por trás, pela placa da tela)
for i, (sx, sy) in enumerate((sx, sy) for sx in (-1, 1) for sy in (-1, 1)):
    x, y = sx * (TW / 2 - FURO_T), sy * (TH / 2 - FURO_T)
    col = cilindro(f"col_t{i}", x, y, 1.7, Z_FRENTE_INT + 0.3, 2.8)
    booleana(col, cilindro(f"guia_t{i}", x, y, 1.0, Z_FRENTE_INT - 1.0, 1.25, lados=24))
    juntar(frente, col)
# colunas dos cantos, para os parafusos da tampa de trás (M3 x 10)
for i, (x, y) in enumerate(CANTOS):
    col = cilindro(f"col_c{i}", x, y, Z_TRAS_INT + 0.2, Z_FRENTE_INT + 0.3, 3.6)
    booleana(col, cilindro(f"guia_c{i}", x, y, Z_TRAS_INT - 1, Z_TRAS_INT + 9.0, 1.25, lados=24))
    juntar(frente, col)
# antena: SMA fêmea de painel no topo (furo de 6,5 mm com chato da rosca)
furo = cilindro("f_sma", SMA_X, SMA_Z, YI - 1.0, YO + 1.0, 3.25, eixo="y")
booleana(furo, caixa("chato", SMA_X - 4, SMA_X + 4, YI - 2, YO + 2, SMA_Z + 2.9, SMA_Z + 5))
booleana(frente, furo)
# USB do ESP32 na parede direita (o conector fica embaixo da placa, que está de cabeça para baixo)
Z_USB = Z_TRILHO - 1.6
booleana(frente, caixa("f_usb", XI - 1.0, XO + 1.0, ESP_Y - 11.5, ESP_Y + 11.5, Z_USB - 4.2, Z_USB + 4.2, 2.0))
booleana(frente, texto("CE Max", AA_DX, -(AA_H / 2 + (YI - AA_H / 2) / 2) - 0.8, 4.2, Z_FRENTE - 0.5, Z_FRENTE + 1))

# ------------------------------------------------------------------ tampa de trás
tras = caixa("traseira", -XI + 0.25, XI - 0.25, -YI + 0.25, YI - 0.25, Z_TRAS, Z_TRAS_INT, RAIO - PAREDE - 0.25)
aba = caixa("aba", -XO, XO, -YO, YO, Z_TRAS, Z_TRAS + 1.2, RAIO, chanfro=0.6)
juntar(tras, aba)
for i, (x, y) in enumerate(CANTOS):
    booleana(tras, cilindro(f"passa{i}", x, y, Z_TRAS - 1, Z_TRAS_INT + 1, 1.7, lados=24))
    booleana(tras, cilindro(f"cab{i}", x, y, Z_TRAS - 1, Z_TRAS + 1.6, 3.1, lados=32))
# trilhos do ESP32: duas réguas nas bordas longas, com degrau que segura a placa
for i, sy in enumerate((-1, 1)):
    y = ESP_Y + sy * (ESP_H / 2 - 1.0)
    trilho = caixa(f"trilho{i}", ESP_X - ESP_W / 2 + 2, ESP_X + ESP_W / 2 - 4, y - 1.6, y + 1.6, Z_TRAS_INT - 0.1, Z_TRILHO)
    juntar(tras, trilho)
    juntar(tras, caixa(f"degrau{i}", ESP_X - ESP_W / 2 + 2, ESP_X + ESP_W / 2 - 4, y + sy * 1.6 - (1.2 if sy > 0 else 0),
                       y + sy * 1.6 + (0 if sy > 0 else 1.2), Z_TRAS_INT - 0.1, Z_TRILHO + 2.4))
juntar(tras, caixa("batente", ESP_X - ESP_W / 2 - 1.8, ESP_X - ESP_W / 2, ESP_Y - 8, ESP_Y + 8, Z_TRAS_INT - 0.1, Z_TRILHO + 3.0))
# espaçadores do modem (M2.5, furo-guia de 2,1 mm)
for i, (dx, dy) in enumerate((dx, dy) for dx in (-29.0, 29.0) for dy in (-11.5, 11.5)):
    esp = cilindro(f"esp{i}", MOD_X + dx, MOD_Y + dy, Z_TRAS_INT - 0.1, Z_MODEM, 2.8)
    booleana(esp, cilindro(f"guia_m{i}", MOD_X + dx, MOD_Y + dy, Z_TRAS_INT + 1.0, Z_MODEM + 1, 1.05, lados=24))
    juntar(tras, esp)
# ventilação
for k in range(8):
    y = 12.0 - k * 5.0
    booleana(tras, caixa(f"vent{k}", -46.0, -6.0, y, y + 2.0, Z_TRAS - 1, Z_TRAS_INT + 1, 0.9))
booleana(tras, texto("hotspot.moretes.com", -26.0, -30.0, 3.4, Z_TRAS - 1, Z_TRAS + 0.5, verso=True))

# ------------------------------------------------------------------ pé (berço inclinado)
F = 0.3
u = Vector((0.0, math.cos(math.radians(INCL)), math.sin(math.radians(INCL))))
FRENTE_BAIXO = Vector((0.0, -YO - 14.0, Z_FRENTE + 3.0))
pe = caixa("pe", -XO - 3, XO + 3, -YO - 14.0, -YO + 9.0, Z_TRAS - 3, Z_FRENTE + 3, 4.0)
juntar(pe, caixa("sapata", -XO - 3, XO + 3, -YO - 50.0, -YO + 4.0, -70.0, Z_FRENTE + 3, 4.0))
booleana(pe, caixa("bolso", -XO - F, XO + F, -YO - F, YO, Z_TRAS - F, Z_FRENTE + F, RAIO + F))
c = FRENTE_BAIXO.dot(u)
corte = caixa("mesa", -150, 150, -500, 500, -500, 500)
corte.data.transform(Matrix.Translation(Vector((0, 0, -500))))
corte.data.transform(Vector((0.0, 0.0, 1.0)).rotation_difference(u).to_matrix().to_4x4())
corte.data.transform(Matrix.Translation(u * c))
booleana(pe, corte)
# alivia o meio da sapata (menos plástico, e o cabo USB pode passar por baixo)
booleana(pe, caixa("alivio", -XO + 12, XO - 12, -YO - 60, -YO - 8, -80, Z_TRAS - 6, 6.0))

# ------------------------------------------------------------------ exportação
PECAS = {"frente": frente, "traseira": tras, "pe": pe}


def exportar(o, arquivo):
    bpy.ops.object.select_all(action="DESELECT")
    o.select_set(True)
    bpy.context.view_layer.objects.active = o
    bpy.ops.wm.stl_export(filepath=os.path.join(SAIDA, arquivo), export_selected_objects=True,
                          apply_modifiers=True, ascii_format=False)


def na_mesa(o, rot):
    c2 = o.copy()
    c2.data = o.data.copy()
    cena.collection.objects.link(c2)
    c2.data.transform(rot)
    zmin = min(v.co.z for v in c2.data.vertices)
    c2.data.transform(Matrix.Translation(Vector((0, 0, -zmin))))
    return c2


IMPRIME = {"frente": Matrix.Rotation(math.pi, 4, "X"),
           "traseira": Matrix.Identity(4),
           "pe": Vector((0, 0, 1)).rotation_difference(u).inverted().to_matrix().to_4x4()}
for nome, o in PECAS.items():
    exportar(o, f"{nome}-montada.stl")
    m = na_mesa(o, IMPRIME[nome])
    exportar(m, f"{nome}.stl")
    d = m.dimensions
    print(f"PECA {nome}: {d.x:.1f} x {d.y:.1f} x {d.z:.1f} mm, {len(m.data.polygons)} faces")
