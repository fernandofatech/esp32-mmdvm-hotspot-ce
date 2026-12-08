"""Caixa da CE Pocket v0.2 para impressão 3D: tampa e fundo, em STL.

Uso: Blender -b --python caixa_pocket.py -- saida_dir
Gera tampa.stl, fundo.stl e capa-knob.stl prontos para imprimir, todos sem suporte (tampa de
face para baixo, fundo de pé, capa de cabeça para baixo), e *-montada.stl na posição da montagem
(para o render e o teste de colisão).

Medidas em mm. Coordenadas da placa como no gerar_pocket.py: x 0..84 para a direita, y 0..40
para baixo, vista de frente. No espaço da caixa: X = x - 42, Y = 20 - y, Z = 0 na face de baixo da
placa, frente para +Z.

Montagem: a placa entra no fundo, a bateria (603450 sobre espuma de 3,5 mm) fica no berço, a
tampa encaixa no ressalto e dois parafusos M2 x 12 auto-atarraxantes passam por baixo, pelos
furos da placa, até a tampa. O corpo do encoder passa por uma janela da tampa; a capa do knob vai
por cima e fica presa pela própria porca do encoder (M7), como num rádio. Os botões SCREEN e RESET
são discos flexíveis da própria tampa (recorte em C).
Imprima em PETG ou ASA (PLA amolece a uns 55 °C, e um hotspot no carro ao sol passa disso).
"""
import math
import os
import sys

import bmesh
import bpy
from mathutils import Matrix, Vector

args = sys.argv[sys.argv.index("--") + 1:] if "--" in sys.argv else ["caixa"]
SAIDA = args[0]

# ------------------------------------------------------------------ medidas
LARG, ALT = 84.0, 40.0                  # placa
FOLGA, PAREDE = 0.3, 1.8                # folga em volta da placa, espessura das laterais
PLACA_T = 1.6
CEU_IN, TOPO = 3.7, 5.3                 # teto interno (vidro da tela a 3,4) e face de cima
CHAO_IN, BASE = -10.0, -11.6            # chão interno (bateria até -9,6) e face de baixo
RAIO_EXT = 4.2
SPLIT = PLACA_T                          # tampa e fundo se separam no topo da placa
FUROS_PLACA = ((2.6, 2.6), (81.4, 2.6))
KNOB = (68.5, 11.0)
ENC = (12.0, 13.2, 6.5)                 # corpo do EC11E (largura, altura, sobe da placa)
TORRE_H = PLACA_T + ENC[2] + 1.4        # topo da torre do knob
LEDS = ((63.5, "CHG"), (68.5, "TX"), (73.5, "RX"))
LED_Y = 20.6
BOTOES = ((63.5, "SCREEN"), (73.0, "RESET"))
BOT_Y = 29.0
TELA_ATIVA = (29.66 + 1.4, 20.0, 42.7, 22.7)   # centro x, y e tamanho da área visível do painel 1,9"
SMA_X, SMA_Z = 12.595, -0.585
USB_X, SD_X, CHAVE_Y = 32.0, 19.4, 9.5
BAT = (6.0, 3.0, 56.0, 37.0)

XI, YI = LARG / 2 + FOLGA, ALT / 2 + FOLGA        # meia largura interna
XE, YE = XI + PAREDE, YI + PAREDE                 # meia largura externa


def Q(x, y):
    return (x - LARG / 2, ALT / 2 - y)


# ------------------------------------------------------------------ geometria
bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene
cena.unit_settings.system = "METRIC"
cena.unit_settings.scale_length = 0.001


def objeto(nome, bm):
    me = bpy.data.meshes.new(nome)
    bm.to_mesh(me)
    bm.free()
    o = bpy.data.objects.new(nome, me)
    cena.collection.objects.link(o)
    return o


def ret_arred(cx, cy, mx, my, r, seg=10):
    pts = []
    for qx, qy, a0 in ((1, 1, 0), (-1, 1, 90), (-1, -1, 180), (1, -1, 270)):
        ox, oy = cx + qx * (mx - r), cy + qy * (my - r)
        for k in range(seg + 1):
            a = math.radians(a0 + 90 * k / seg)
            pts.append((ox + r * math.cos(a), oy + r * math.sin(a)))
    return pts


def prisma(nome, pts, z0, z1):
    bm = bmesh.new()
    baixo = [bm.verts.new((x, y, z0)) for x, y in pts]
    cima = [bm.verts.new((x, y, z1)) for x, y in pts]
    bm.faces.new(list(reversed(baixo)))
    bm.faces.new(cima)
    n = len(pts)
    for i in range(n):
        j = (i + 1) % n
        bm.faces.new((baixo[i], baixo[j], cima[j], cima[i]))
    return objeto(nome, bm)


def tronco(nome, c, b0, b1, z0, z1):
    """Bloco retangular com a base b0=(w,h) em z0 e o topo b1 em z1 (janela chanfrada)."""
    pts0 = [(c[0] + sx * b0[0] / 2, c[1] + sy * b0[1] / 2) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    pts1 = [(c[0] + sx * b1[0] / 2, c[1] + sy * b1[1] / 2) for sx, sy in ((-1, -1), (1, -1), (1, 1), (-1, 1))]
    bm = bmesh.new()
    a = [bm.verts.new((x, y, z0)) for x, y in pts0]
    b = [bm.verts.new((x, y, z1)) for x, y in pts1]
    bm.faces.new(list(reversed(a)))
    bm.faces.new(b)
    for i in range(4):
        j = (i + 1) % 4
        bm.faces.new((a[i], a[j], b[j], b[i]))
    return objeto(nome, bm)


def furo_y(nome, cx, cz, mx, mz, r, y0, y1):
    """Abertura de cantos arredondados numa parede de frente (atravessa ao longo de y)."""
    bm = bmesh.new()
    pts = ret_arred(cx, cz, mx, mz, min(r, mx, mz) - 0.01)
    a = [bm.verts.new((x, y0, z)) for x, z in pts]
    b = [bm.verts.new((x, y1, z)) for x, z in pts]
    bm.faces.new(a)
    bm.faces.new(list(reversed(b)))
    n = len(pts)
    for i in range(n):
        j = (i + 1) % n
        bm.faces.new((a[j], a[i], b[i], b[j]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    return objeto(nome, bm)


def furo_x(nome, cy, cz, my, mz, r, x0, x1):
    """Abertura de cantos arredondados numa parede lateral (atravessa ao longo de x)."""
    bm = bmesh.new()
    pts = ret_arred(cy, cz, my, mz, min(r, my, mz) - 0.01)
    a = [bm.verts.new((x0, y, z)) for y, z in pts]
    b = [bm.verts.new((x1, y, z)) for y, z in pts]
    bm.faces.new(a)
    bm.faces.new(list(reversed(b)))
    n = len(pts)
    for i in range(n):
        j = (i + 1) % n
        bm.faces.new((a[j], a[i], b[i], b[j]))
    bmesh.ops.recalc_face_normals(bm, faces=bm.faces)
    return objeto(nome, bm)


def caixa(nome, cx, cy, cz, sx, sy, sz):
    pts = [(cx - sx / 2, cy - sy / 2), (cx + sx / 2, cy - sy / 2), (cx + sx / 2, cy + sy / 2), (cx - sx / 2, cy + sy / 2)]
    return prisma(nome, pts, cz - sz / 2, cz + sz / 2)


def cilindro(nome, cx, cy, z0, z1, r, eixo="z", lados=48):
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=True, segments=lados, radius1=r, radius2=r, depth=z1 - z0)
    if eixo == "y":
        bmesh.ops.rotate(bm, verts=bm.verts, cent=(0, 0, 0), matrix=Matrix.Rotation(math.pi / 2, 3, "X"))
        bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((cx, (z0 + z1) / 2, cy)))
    else:
        bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((cx, cy, (z0 + z1) / 2)))
    return objeto(nome, bm)


def booleana(alvo, corte, op="DIFFERENCE", exato=False):
    md = alvo.modifiers.new("b", "BOOLEAN")
    md.operation = op
    md.object = corte
    md.solver = "EXACT" if exato else "MANIFOLD"      # letras não são malha fechada: só o exato corta
    bpy.context.view_layer.objects.active = alvo
    bpy.ops.object.modifier_apply(modifier=md.name)
    bpy.data.objects.remove(corte, do_unlink=True)


def texto(t, x, y, tam, z0, z1, alinha="CENTER"):
    cu = bpy.data.curves.new("t", "FONT")
    cu.body = t
    cu.size = tam
    cu.align_x = alinha
    cu.align_y = "CENTER"
    cu.extrude = (z1 - z0) / 2
    o = bpy.data.objects.new("texto", cu)
    cena.collection.objects.link(o)
    o.location = (x, y, (z0 + z1) / 2)
    bpy.context.view_layer.objects.active = o
    o.select_set(True)
    bpy.ops.object.convert(target="MESH")
    o.select_set(False)
    return o


# casca: externo menos o vão, cantos de cima e de baixo levemente chanfrados
casca = prisma("casca", ret_arred(0, 0, XE, YE, RAIO_EXT), BASE, TOPO)
md = casca.modifiers.new("chanfro", "BEVEL")
md.width = 0.8
md.segments = 3
md.limit_method = "ANGLE"
md.angle_limit = math.radians(60)
bpy.context.view_layer.objects.active = casca
bpy.ops.object.modifier_apply(modifier=md.name)
booleana(casca, prisma("vao", ret_arred(0, 0, XI, YI, 2.4), CHAO_IN, CEU_IN))

# ---- texto em baixo-relevo na tampa
for t, x, y, tam in (("CE POCKET", 30.0, 3.4, 3.0),
                     ("CHG    TX    RX", 68.5, 23.2, 1.7),
                     ("SCREEN", 63.5, 35.0, 1.6), ("RESET", 73.0, 35.0, 1.6)):
    booleana(casca, texto(t, *Q(x, y), tam, TOPO - 0.4, TOPO + 0.5), exato=True)

# ---- janela do encoder: o corpo do EC11E sobe 6,5 mm, mais que a tampa; a capa do knob cobre
kx, ky = Q(*KNOB)
booleana(casca, caixa("vao_enc", kx, ky, (CEU_IN + TOPO) / 2, ENC[0] + 0.6, ENC[1] + 0.6, TOPO - CEU_IN + 2))

# ---- furos que atravessam a tampa (feitos antes de dividir)
tx, ty, tw, th = TELA_ATIVA
booleana(casca, tronco("janela", Q(tx, ty), (tw + 1.2, th + 1.2), (tw + 4.6, th + 4.6), CEU_IN - 0.2, TOPO + 0.2))
for x, _ in LEDS:
    booleana(casca, cilindro("f_led", *Q(x, LED_Y), CEU_IN - 1, TOPO + 1, 1.1))
# botões: disco redondo recortado em C, preso por uma ponte embaixo, afinado por dentro para flexionar
for x, _ in BOTOES:
    bx, by = Q(x, BOT_Y)
    anel = cilindro("anel", bx, by, CEU_IN - 1, TOPO + 1, 3.6, lados=64)
    booleana(anel, cilindro("miolo", bx, by, CEU_IN - 2, TOPO + 2, 3.0, lados=64))
    booleana(anel, caixa("ponte", bx, by - 3.3, (CEU_IN + TOPO) / 2, 1.8, 1.6, 6.0))
    booleana(casca, anel)
    booleana(casca, cilindro("afina", bx, by, CEU_IN - 0.01, CEU_IN + 0.6, 3.0, lados=64))
    booleana(casca, caixa("afina_ponte", bx, by - 3.3, CEU_IN + 0.3 - 0.005, 1.8, 1.8, 0.61))

# ---- laterais fechadas: só as aberturas que o uso pede (SMA em cima, USB-C e micro-SD embaixo,
# chave à direita), todas de cantos arredondados. Ventilação só no fundo, longe da mão e da mesa.
# SMA de borda: flange quadrada de 6,35 mm rente à placa, por isso janela quadrada
booleana(casca, caixa("f_sma", Q(SMA_X, 0)[0], YI + PAREDE / 2, SMA_Z, 7.1, PAREDE + 2, 7.1))
ux = Q(USB_X, 0)[0]
booleana(casca, furo_y("f_usb", ux, -1.65, 6.0, 3.3, 3.2, -(YI - 1.0), -(YE + 1.0)))
# moldura rebaixada de 1 mm em volta do USB-C: o plugue entra até o fim (parede de 0,8 mm ali)
booleana(casca, furo_y("reb_usb", ux, -1.65, 7.4, 4.6, 4.5, -(YE - 1.0), -(YE + 1.0)))
# micro-SD: fenda justa para o cartão; para tirar, empurre com a unha ou a ponta de um clipe
booleana(casca, furo_y("f_sd", Q(SD_X, 0)[0], -0.7, 6.4, 1.3, 1.25, -(YI - 1.0), -(YE + 1.0)))
cy_ch = Q(0, CHAVE_Y)[1]
booleana(casca, furo_x("f_chave", cy_ch, -0.75, 4.0, 1.4, 1.35, XI - 1.0, XE + 1.0))
booleana(casca, furo_x("reb_chave", cy_ch, -0.75, 6.0, 3.0, 2.9, XE - 1.0, XE + 1.0))
# fundo: duas fileiras de fendas arredondadas embaixo do ESP32 e do regulador
for fy in (10.0, 30.0):
    for x in range(61, 81, 3):
        booleana(casca, prisma("vent_chao", ret_arred(*Q(x, fy), 0.8, 5.5, 0.79), BASE - 1.0, CHAO_IN + 0.5))

# ---- divide em tampa (z > SPLIT) e fundo, com ressalto de encaixe
tampa = casca.copy()
tampa.data = casca.data.copy()
cena.collection.objects.link(tampa)
booleana(tampa, caixa("corte", 0, 0, SPLIT - 50, 200, 200, 100))
booleana(casca, caixa("corte", 0, 0, SPLIT + 50, 200, 200, 100))
fundo = casca
fundo.name, tampa.name = "fundo", "tampa"

aro_ext = ret_arred(0, 0, XI + 0.8, YI + 0.8, 3.0)
aro_int = ret_arred(0, 0, XI, YI, 2.4)
aro = prisma("aro", aro_ext, SPLIT - 0.01, SPLIT + 1.4)
booleana(aro, prisma("aro_vao", aro_int, SPLIT - 1, SPLIT + 3))
booleana(aro, caixa("aro_f_sma", Q(SMA_X, 0)[0], YI + PAREDE / 2, SMA_Z, 7.1, PAREDE + 2, 7.1))
booleana(fundo, aro, "UNION")
sulco = prisma("sulco", ret_arred(0, 0, XI + 0.95, YI + 0.95, 3.1), SPLIT - 0.5, SPLIT + 1.55)
booleana(sulco, prisma("sulco_vao", ret_arred(0, 0, XI - 0.2, YI - 0.2, 2.2), SPLIT - 1, SPLIT + 3))
booleana(tampa, sulco)

# ---- tampa: botões (pino que aperta o tátil), torres dos parafusos e calços que seguram a placa
for x, _ in BOTOES:
    booleana(tampa, cilindro("pino", *Q(x, BOT_Y), SPLIT + 1.5 + 0.15, CEU_IN + 0.35, 1.3), "UNION")   # 0,15 de folga sobre o tátil
for x, y in FUROS_PLACA:
    booleana(tampa, cilindro("torre", *Q(x, y), SPLIT, CEU_IN + 0.1, 2.4), "UNION")
    booleana(tampa, cilindro("guia", *Q(x, y), SPLIT - 1, CEU_IN + 0.9, 0.8))
for x, y, sx, sy in ((40.0, 0.8, 3.0, 1.2), (62.0, 0.8, 3.0, 1.2), (30.0, 39.2, 3.0, 1.2),
                     (50.0, 39.2, 3.0, 1.2), (0.8, 30.0, 1.2, 3.0)):
    booleana(tampa, caixa("calco", *Q(x, y), (SPLIT + CEU_IN) / 2 + 0.05, sx, sy, CEU_IN - SPLIT + 0.1), "UNION")

# ---- fundo: colunas dos parafusos, apoios da placa, berço da bateria
for x, y in FUROS_PLACA:
    booleana(fundo, cilindro("coluna", *Q(x, y), CHAO_IN - 0.1, 0.0, 2.5), "UNION")
    booleana(fundo, cilindro("passa", *Q(x, y), BASE - 1, 0.5, 1.15))
    booleana(fundo, cilindro("cabeca", *Q(x, y), BASE - 1, BASE + 1.2, 2.2))
for x, y, sx, sy in ((25.0, 0.6, 3.0, 1.0), (45.0, 0.6, 3.0, 1.0), (47.0, 39.4, 3.0, 1.0), (0.6, 20.0, 1.0, 3.0),
                     (0.6, 30.0, 1.0, 3.0)):
    cx, cy = Q(x, y)
    # apoio colado à parede, do chão até a face de baixo da placa
    px = cx + (math.copysign(FOLGA, cx) if sx < sy else 0)
    py = cy + (math.copysign(FOLGA, cy) if sy < sx else 0)
    booleana(fundo, caixa("apoio", px, py, (CHAO_IN + 0.0) / 2, sx + (FOLGA * 2 if sx < sy else 0),
                          sy + (FOLGA * 2 if sy < sx else 0), -CHAO_IN + 0.02), "UNION")
x0, y0, x1, y1 = BAT
for cx, cy, dx, dy in ((x0, y0, 1, 1), (x1, y0, -1, 1), (x0, y1, 1, -1), (x1, y1, -1, -1)):
    ex, ey = cx - dx * 0.6, cy - dy * 0.6
    booleana(fundo, caixa("berco", *Q(ex - dx * 0.6 + dx * 2.5, ey - dy * 0.6), CHAO_IN + 1.5, 5.0, 1.2, 3.0), "UNION")
    booleana(fundo, caixa("berco", *Q(ex - dx * 0.6, ey - dy * 0.6 + dy * 2.5), CHAO_IN + 1.5, 1.2, 5.0, 3.0), "UNION")

# ---- capa do knob: assenta na tampa, presa pela porca da bucha M7 do encoder
capa = prisma("capa-knob", ret_arred(kx, ky, ENC[0] / 2 + 1.9, ENC[1] / 2 + 1.6, 2.0), TOPO, TORRE_H)
md = capa.modifiers.new("chanfro", "BEVEL")
md.width = 0.8
md.segments = 3
md.limit_method = "ANGLE"
md.angle_limit = math.radians(60)
bpy.context.view_layer.objects.active = capa
bpy.ops.object.modifier_apply(modifier=md.name)
booleana(capa, caixa("vao", kx, ky, (TOPO - 1 + TORRE_H - 1.2) / 2, ENC[0] + 0.6, ENC[1] + 0.6, TORRE_H - 1.2 - TOPO + 1))
booleana(capa, cilindro("bucha", kx, ky, TORRE_H - 2, TORRE_H + 1, 3.75))

# ------------------------------------------------------------------ saída
os.makedirs(SAIDA, exist_ok=True)


def exportar(o, arquivo):
    bpy.ops.object.select_all(action="DESELECT")
    o.select_set(True)
    bpy.context.view_layer.objects.active = o
    bpy.ops.wm.stl_export(filepath=os.path.join(SAIDA, arquivo), export_selected_objects=True,
                          global_scale=1.0, apply_modifiers=True)


def info(o):
    bm = bmesh.new()
    bm.from_mesh(o.data)
    aberto = sum(1 for e in bm.edges if not e.is_manifold)
    vol = bm.calc_volume()
    bm.free()
    bb = [o.matrix_world @ Vector(v) for v in o.bound_box]
    tam = [round(max(v[i] for v in bb) - min(v[i] for v in bb), 2) for i in range(3)]
    print(f"PECA {o.name}: {tam} mm, volume {vol / 1000:.1f} cm3, arestas abertas {aberto}")


for o in (tampa, fundo, capa):
    info(o)
    exportar(o, f"{o.name}-montada.stl")
# para imprimir: tampa de face para baixo, fundo de pé, ambos apoiados em z = 0
tampa.rotation_euler = (math.pi, 0, 0)
tampa.location = (0, 0, TOPO)
fundo.location = (0, 0, -BASE)
capa.rotation_euler = (math.pi, 0, 0)
capa.location = (-kx, ky, TORRE_H)
bpy.context.view_layer.update()
for o in (tampa, fundo, capa):
    bpy.ops.object.select_all(action="DESELECT")
    o.select_set(True)
    bpy.context.view_layer.objects.active = o
    bpy.ops.object.transform_apply(location=True, rotation=True)
    exportar(o, f"{o.name}.stl")
print("OK", SAIDA)
