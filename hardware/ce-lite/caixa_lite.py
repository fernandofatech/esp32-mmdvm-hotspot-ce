"""Caixa da CE Lite para impressão 3D, no formato "monitorzinho": em pé, inclinada 15° para trás.

Uso: Blender -b --python caixa_lite.py -- saida_dir
Gera, prontos para imprimir e sem suporte:
  frente.stl  moldura da frente: janela da tela, knob, botão NEXT, LED e passagem da antena
  fundo.stl   bandeja de trás: apoios da placa, furos dos parafusos, ventilação
  pe.stl      berço inclinado onde a caixa fechada encaixa, com canal para o cabo USB sair por trás
  botao.stl   haste do botão NEXT (passa pela frente e aperta o tátil)
e *-montada.stl na posição da montagem (para o render).

Coordenadas como no gerar_lite.py, convertidas: X = x - 49, Y = 37 - y (para cima), Z = 0 na face de
baixo da placa, frente para +Z. A placa tem 98 x 74 mm.

Montagem: a placa (com os três módulos encaixados) deita no fundo, sobre os apoios; a frente fecha por
cima e três parafusos M3 x 16 auto-atarraxantes passam por trás, pela placa, até as colunas da frente.
Calços da frente encostam no modem e o seguram no conector. A antena usa um adaptador SMA de 90 graus
(macho-fêmea): ele rosqueia no SMA do modem, que aparece pela abertura do canto de cima, e a antena sobe
reta. O cabo USB entra por baixo, no DevKit: use um cabo USB-C com plugue em L (90 graus), que sai pelo
canal do pé para trás. Imprima em PETG ou ASA.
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
INCL = 15.0                               # inclinação para trás
PAREDE = 2.0
Z_PLACA, Z_TOPO = 0.0, 1.6
Z_FRENTE_INT, Z_FRENTE = 16.6, 18.6       # face de dentro e de fora da frente (modem chega a ~15,6)
Z_FUNDO_INT, Z_FUNDO = -4.0, -6.0         # pernas das peças de furo passam uns 2,5 mm da placa
XI, YI0, YI1 = 50.5, -40.0, 38.5          # vão interno (o USB do DevKit passa 2 mm da borda de baixo)
XO, YO0, YO1 = XI + PAREDE, YI0 - PAREDE, YI1 + PAREDE
RAIO = 4.0


def Q(x, y):
    """coordenada do gerar_lite.py -> caixa"""
    return (x - 49.0, 37.0 - y)


FUROS_M3 = [Q(3.5, 3.5), Q(94.5, 70.5), Q(31.8, 70.5)]
MODEM = [Q(32.0 + 65.0 - hx, 1.5 + hy) for hx, hy in ((3.5, 3.5), (61.5, 3.5), (3.5, 26.5), (61.5, 26.5))]
SMA = Q(32.0 + 65.0 - 11.04, 1.5 + 4.49)
KNOB = Q(90.0, 47.0)
NEXT = Q(88.5, 61.0)
LED = Q(86.0, 70.0)
DX = 3.0 + 22.86 / 2 - 49.0               # eixo do DevKit
TELA_X, TELA_Y = Q(32.0 - 1.8 + 52.3 / 2, 41.1 - 4.0 + 25.8 / 2)
PAINEL_X = TELA_X + (52.3 - 48.0) / 2 - 0.3 + 1.2     # centro da área ativa
AW, AH = 43.2, 23.2                       # janela (área ativa 42,7 x 22,7)


# ------------------------------------------------------------------ geometria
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


def caixa(nome, x0, x1, y0, y1, z0, z1, raio=0.0, chanfro=0.0):
    """caixa com cantos verticais arredondados (raio) e arestas chanfradas (chanfro)"""
    bm = bmesh.new()
    if raio > 0:
        pts = []
        for cx, cy, a0 in ((x1 - raio, y1 - raio, 0), (x0 + raio, y1 - raio, 90), (x0 + raio, y0 + raio, 180),
                           (x1 - raio, y0 + raio, 270)):
            for k in range(9):
                a = math.radians(a0 + 90 * k / 8)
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
        md.segments = 2
        md.limit_method = "ANGLE"
        md.angle_limit = math.radians(60)
        aplicar(o)
    return o


def cilindro(nome, cx, cy, z0, z1, r, r2=None, lados=48):
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=True, segments=lados, radius1=r, radius2=r if r2 is None else r2, depth=z1 - z0)
    bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((cx, cy, (z0 + z1) / 2)))
    return objeto(nome, bm)


def tronco(nome, cx, cy, w0, h0, w1, h1, z0, z1):
    """tronco de pirâmide retangular: w0 x h0 em z0, w1 x h1 em z1"""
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


def texto(t, x, y, tam, z0, z1, rot=0.0):
    bpy.ops.object.text_add(location=(x, y, z0), rotation=(0, 0, rot))
    o = bpy.context.object
    o.data.body = t
    o.data.align_x = "CENTER"
    o.data.align_y = "CENTER"
    o.data.size = tam
    o.data.extrude = (z1 - z0) / 2
    o.location.z = (z0 + z1) / 2
    bpy.ops.object.convert(target="MESH")
    return o


# ------------------------------------------------------------------ frente
frente = caixa("frente", -XO, XO, YO0, YO1, Z_PLACA, Z_FRENTE, RAIO, chanfro=1.2)
booleana(frente, caixa("vao_f", -XI, XI, YI0, YI1, Z_PLACA - 1, Z_FRENTE_INT, RAIO - PAREDE))
# janela da tela, chanfrada para fora (a tela fica uns 3 mm abaixo da face de dentro)
booleana(frente, tronco("janela", PAINEL_X, TELA_Y, AW, AH, AW + 4.4, AH + 4.4, Z_FRENTE_INT - 0.5, Z_FRENTE + 0.3))
booleana(frente, cilindro("f_knob", *KNOB, Z_FRENTE_INT - 1, Z_FRENTE + 1, 8.6))
booleana(frente, cilindro("f_next", *NEXT, Z_FRENTE_INT - 1, Z_FRENTE + 1, 3.3))
booleana(frente, cilindro("f_led", *LED, Z_FRENTE_INT - 1, Z_FRENTE + 1, 1.65, lados=32))
# antena: abertura larga no canto de cima, para a porca do adaptador de 90° descer até o SMA
booleana(frente, cilindro("f_sma", *SMA, Z_FRENTE_INT - 1, Z_FRENTE + 1, 6.0))
# USB do DevKit na borda de baixo (os dois conectores; plugue em L)
booleana(frente, caixa("f_usb", DX - 13.5, DX + 13.5, YO0 - 1, YI0 + 0.5, 9.6, 16.2, 1.5))
# colunas dos parafusos M3 (furo-guia de 2,5 mm) e calços que encostam no modem
for i, (x, y) in enumerate(FUROS_M3):
    col = cilindro(f"coluna{i}", x, y, Z_TOPO + 0.1, Z_FRENTE_INT + 0.5, 3.2)
    booleana(col, cilindro(f"guia{i}", x, y, Z_TOPO, Z_FRENTE_INT - 1.5, 1.25, lados=24))
    juntar(frente, col)
for i, (x, y) in enumerate(MODEM):
    juntar(frente, cilindro(f"calco{i}", x, y, 1.6 + 2.5 + 8.5 + 1.6 + 0.2, Z_FRENTE_INT + 0.5, 2.4, lados=32))
# nome gravado na faixa da esquerda, em cima do DevKit
booleana(frente, texto("CE LITE", DX, -8.0, 7.0, Z_FRENTE - 0.6, Z_FRENTE + 1, rot=math.pi / 2))
booleana(frente, texto("NEXT", NEXT[0], NEXT[1] + 5.2, 2.6, Z_FRENTE - 0.5, Z_FRENTE + 1))
booleana(frente, texto("ANT", SMA[0] - 9.5, SMA[1], 2.6, Z_FRENTE - 0.5, Z_FRENTE + 1))

# ------------------------------------------------------------------ fundo
fundo = caixa("fundo", -XO, XO, YO0, YO1, Z_FUNDO, Z_PLACA, RAIO, chanfro=1.2)
booleana(fundo, caixa("vao_b", -XI, XI, YI0, YI1, Z_FUNDO_INT, Z_PLACA + 1, RAIO - PAREDE))
# ressalto que encaixa por dentro da frente e centra a placa
anel = caixa("anel", -XI + 0.2, XI - 0.2, YI0 + 0.2, YI1 - 0.2, Z_PLACA - 0.1, Z_PLACA + 1.5, RAIO - PAREDE - 0.2)
booleana(anel, caixa("anel_vao", -49.4, 49.4, -38.9, 37.4, Z_PLACA - 1, Z_PLACA + 2))
juntar(fundo, anel)
# apoios da placa: os três dos parafusos (com rebaixo para a cabeça por fora) e mais dois
for i, (x, y) in enumerate(FUROS_M3 + [Q(94.5, 3.5), Q(3.5, 40.0)]):
    juntar(fundo, cilindro(f"apoio{i}", x, y, Z_FUNDO_INT - 0.1, Z_PLACA, 3.5))
for i, (x, y) in enumerate(FUROS_M3):
    booleana(fundo, cilindro(f"passa{i}", x, y, Z_FUNDO - 1, Z_PLACA + 1, 1.7, lados=24))
    booleana(fundo, cilindro(f"cabeca{i}", x, y, Z_FUNDO - 1, Z_FUNDO + 2.2, 3.1, lados=32))
# ventilação atrás do modem e do DevKit
for k in range(7):
    booleana(fundo, caixa(f"vent{k}", -8.0, 40.0, 26.0 - k * 4.2, 27.8 - k * 4.2, Z_FUNDO - 1, Z_FUNDO_INT + 0.5, 0.8))
for k in range(6):
    booleana(fundo, caixa(f"ventdk{k}", -42.0, -27.0, 24.0 - k * 5.0, 25.8 - k * 5.0, Z_FUNDO - 1, Z_FUNDO_INT + 0.5, 0.8))
booleana(fundo, texto("hotspot.moretes.com", 18.0, -28.0, 3.2, Z_FUNDO - 1, Z_FUNDO + 0.5))

# ------------------------------------------------------------------ botão NEXT (tátil 6 x 6 x 5 mm)
Z_TACT = Z_TOPO + 5.0
botao = cilindro("botao", *NEXT, Z_TACT + 0.2, Z_FRENTE + 1.2, 3.0)
juntar(botao, cilindro("aba", *NEXT, Z_FRENTE_INT - 1.4, Z_FRENTE_INT - 0.2, 4.6, r2=3.0))

# ------------------------------------------------------------------ pé (berço inclinado)
F = 0.3                                    # folga da caixa no berço
u = Vector((0.0, math.cos(math.radians(INCL)), math.sin(math.radians(INCL))))   # "para cima" da mesa
FRENTE_BAIXO = Vector((0.0, YO0 - 16.0, Z_FRENTE + 3.0))
pe = caixa("pe", -XO - 3, XO + 3, YO0 - 16.0, YO0 + 8.0, Z_FUNDO - 3, Z_FRENTE + 3, 3.0)
juntar(pe, caixa("sapata", -XO - 3, XO + 3, YO0 - 40.0, YO0 + 6.0, -40.0, Z_FRENTE + 3, 3.0))
booleana(pe, caixa("bolso", -XO - F, XO + F, YO0 - F, YO0 + 30.0, Z_FUNDO - F, Z_FRENTE + F, RAIO + F))
# canal do cabo: desce do USB, passa por baixo e sai por trás
booleana(pe, caixa("canal", DX - 14.0, DX + 14.0, YO0 - 60.0, YO0 + 9.0, -60.0, 14.0, 2.0))
# corta pelo plano da mesa (passa pela aresta da frente embaixo)
c = FRENTE_BAIXO.dot(u)
corte = caixa("mesa", -100, 100, -400, 400, -400, 400)
eixo = Vector((0.0, 0.0, 1.0)).rotation_difference(u).to_matrix().to_4x4()
corte.data.transform(Matrix.Translation(Vector((0, 0, -400))))    # fica todo abaixo de z = 0
corte.data.transform(eixo)
corte.data.transform(Matrix.Translation(u * c))
booleana(pe, corte)
booleana(pe, texto("73", 40.0, YO0 + 3.0, 4.0, Z_FRENTE + 2.4, Z_FRENTE + 4))

# ------------------------------------------------------------------ exportação
PECAS = {"frente": frente, "fundo": fundo, "pe": pe, "botao": botao}


def exportar(o, arquivo):
    bpy.ops.object.select_all(action="DESELECT")
    o.select_set(True)
    bpy.context.view_layer.objects.active = o
    bpy.ops.wm.stl_export(filepath=os.path.join(SAIDA, arquivo), export_selected_objects=True,
                          apply_modifiers=True, ascii_format=False)


def na_mesa(o, rot):
    """cópia girada para a posição de impressão, apoiada em z = 0"""
    c2 = o.copy()
    c2.data = o.data.copy()
    cena.collection.objects.link(c2)
    c2.data.transform(rot)
    zmin = min(v.co.z for v in c2.data.vertices)
    c2.data.transform(Matrix.Translation(Vector((0, 0, -zmin))))
    return c2


IMPRIME = {"frente": Matrix.Rotation(math.pi, 4, "X"),            # face de fora na mesa
           "fundo": Matrix.Identity(4),                              # face de trás na mesa
           "pe": Vector((0, 0, 1)).rotation_difference(u).inverted().to_matrix().to_4x4(),  # base na mesa
           "botao": Matrix.Rotation(math.pi, 4, "X")}               # cabeça na mesa
for nome, o in PECAS.items():
    exportar(o, f"{nome}-montada.stl")
    m = na_mesa(o, IMPRIME[nome])
    exportar(m, f"{nome}.stl")
    d = m.dimensions
    print(f"PECA {nome}: {d.x:.1f} x {d.y:.1f} x {d.z:.1f} mm, {len(m.data.polygons)} faces")
