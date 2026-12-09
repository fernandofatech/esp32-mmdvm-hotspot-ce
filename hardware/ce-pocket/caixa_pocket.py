"""Caixa da CE Pocket v0.2 para impressão 3D: tampa e fundo, em STL.

Uso: Blender -b --python caixa_pocket.py -- saida_dir
Gera tampa.stl, fundo.stl, capa-knob.stl e botao.stl (imprima 2) prontos para imprimir, todos sem
suporte (tampa de face para baixo, fundo de pé, capa e botão de cabeça para baixo), e *-montada.stl na posição da montagem
(para o render e o teste de colisão).

Medidas em mm. Coordenadas da placa como no gerar_pocket.py: x 0..84 para a direita, y 0..40
para baixo, vista de frente. No espaço da caixa: X = x - 42, Y = 20 - y, Z = 0 na face de baixo da
placa, frente para +Z.

Montagem: a placa entra no fundo, a bateria (603450 sobre espuma de 3,5 mm) fica no berço, a
tampa encaixa no ressalto e dois parafusos M2 x 12 auto-atarraxantes passam por baixo, pelos
furos da placa, até a tampa. O corpo do encoder passa por uma janela da tampa; a capa do knob vai
por cima e fica presa pela própria porca do encoder (M7), como num rádio. Os botões SCREEN e RESET
são peças soltas, redondas e abauladas (no estilo dos botões de um controle de videogame): a aba de
baixo deles fica presa entre a tampa e o tátil.

Aberturas: SMA e USB-C na borda de cima (o aparelho carrega em pé), chave na lateral direita, knob e
botões na frente. Atrás, as fendas de ventilação e a janela do conector Qwiic (expansão I2C).
O micro-SD fica dentro: para trocar o cartão, abra a caixa.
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
# TEMA=campo: caixa no estilo de rádio portátil de campo (grip serrilhado, cantoneiras, plaqueta,
# grade atrás), em STL de uma cor e em 3MF multicolor (oliva, preto e areia)
TEMA = os.environ.get("TEMA", "")
CORES = {"corpo": (0x4B, 0x53, 0x20), "preto": (0x1C, 0x1C, 0x1C), "areia": (0xA6, 0x8B, 0x5B)}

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
# LEDs de emissão lateral na borda de cima da placa (frente), acendem para cima por janelinhas na parede
LEDS = [(18.9 + 3.1 * k, n) for k, n in enumerate(("TX", "RX", "NET", "WIFI", "AUX", "L1", "L2", "L3", "L4", "CHG"))]
LED_Z = PLACA_T + 0.3                    # centro da lente
FALANTE = (70.5, 30.0, 20.0, 15.0, 4.0)  # alto-falante retangular 20 x 15 x 4 mm, no fundo, sobre a grade
BOTOES = ((63.5, "SCREEN"), (73.0, "RESET"))
BOT_Y = 29.0
TELA_ATIVA = (29.66 + 1.4, 20.0, 42.7, 22.7)   # centro x, y e tamanho da área visível do painel 1,9"
SMA_X, SMA_Z = 12.595, -0.585
USB_X, CHAVE_Y = 54.0, 9.5
QWIIC = (68.5, 11.0)                    # conector JST SH vertical no verso, sobe 4,25 mm da placa
BOTAO = (2.8, 3.6, 0.15)               # raio do furo na tampa, raio da aba, folga sobre o tátil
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
ROTULOS = [(n, x, 1.3, 1.0) for x, n in LEDS if not n.startswith("L")]
ROTULOS.append(("LEVEL", (LEDS[5][0] + LEDS[8][0]) / 2, 1.3, 1.0))
for t, x, y, tam in (("CE POCKET", 30.0, 37.4, 2.8), *ROTULOS,
                     ("SCREEN", 63.5, 35.0, 1.6), ("RESET", 73.0, 35.0, 1.6)):
    booleana(casca, texto(t, *Q(x, y), tam, TOPO - 0.4, TOPO + 0.5), exato=True)

# ---- janela do encoder: o corpo do EC11E sobe 6,5 mm, mais que a tampa; a capa do knob cobre
kx, ky = Q(*KNOB)
booleana(casca, caixa("vao_enc", kx, ky, (CEU_IN + TOPO) / 2, ENC[0] + 0.6, ENC[1] + 0.6, TOPO - CEU_IN + 2))

# ---- furos que atravessam a tampa (feitos antes de dividir)
tx, ty, tw, th = TELA_ATIVA
booleana(casca, tronco("janela", Q(tx, ty), (tw + 1.2, th + 1.2), (tw + 4.6, th + 4.6), CEU_IN - 0.2, TOPO + 0.2))

# botões: furo redondo; por dentro, um rebaixo onde a aba do botão solto assenta
for x, _ in BOTOES:
    bx, by = Q(x, BOT_Y)
    booleana(casca, cilindro("f_bot", bx, by, CEU_IN - 1, TOPO + 1, BOTAO[0], lados=64))
    booleana(casca, cilindro("reb_bot", bx, by, CEU_IN - 0.01, CEU_IN + 0.55, BOTAO[1] + 0.3, lados=64))

# ---- laterais fechadas: só as aberturas que o uso pede (SMA e USB-C em cima, chave à direita), todas
# de cantos arredondados. Ventilação e a porta de expansão só atrás.
# SMA de borda: flange quadrada de 6,35 mm rente à placa, por isso janela quadrada
booleana(casca, caixa("f_sma", Q(SMA_X, 0)[0], YI + PAREDE / 2, SMA_Z, 7.1, PAREDE + 2, 7.1))
ux = Q(USB_X, 0)[0]
booleana(casca, furo_y("f_usb", ux, -1.65, 6.0, 3.3, 3.2, YI - 1.0, YE + 1.0))
# moldura rebaixada de 1 mm em volta do USB-C: o plugue entra até o fim (parede de 0,8 mm ali)
booleana(casca, furo_y("reb_usb", ux, -1.65, 7.4, 4.6, 4.5, YE - 1.0, YE + 1.0))
# janelinhas redondas dos LEDs na parede de cima, na altura da lente
for x, _ in LEDS:
    booleana(casca, furo_y("f_led", Q(x, 0)[0], LED_Z + 0.2, 0.8, 0.8, 0.8, YI - 1.0, YE + 1.0))
cy_ch = Q(0, CHAVE_Y)[1]
booleana(casca, furo_x("f_chave", cy_ch, -0.75, 4.0, 1.4, 1.35, XI - 1.0, XE + 1.0))
booleana(casca, furo_x("reb_chave", cy_ch, -0.75, 6.0, 3.0, 2.9, XE - 1.0, XE + 1.0))
# fundo: janela do Qwiic (o plugue entra por trás, guiado por uma chaminé até o conector)
qx, qy = Q(*QWIIC)
booleana(casca, prisma("f_qwiic", ret_arred(qx, qy, 3.6, 2.1, 0.8), BASE - 1.0, CHAO_IN + 0.5))
# duas fileiras de fendas arredondadas embaixo do ESP32
for fy in (25.0, 33.0):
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
for x, _ in LEDS:     # o aro do fundo passa na frente dos LEDs: abre a passagem da luz
    booleana(aro, furo_y("aro_f_led", Q(x, 0)[0], LED_Z + 0.2, 0.8, 0.8, 0.8, YI - 2.0, YE + 1.0))
booleana(fundo, aro, "UNION")
sulco = prisma("sulco", ret_arred(0, 0, XI + 0.95, YI + 0.95, 3.1), SPLIT - 0.5, SPLIT + 1.55)
booleana(sulco, prisma("sulco_vao", ret_arred(0, 0, XI - 0.2, YI - 0.2, 2.2), SPLIT - 1, SPLIT + 3))
booleana(tampa, sulco)

# ---- tampa: botões (pino que aperta o tátil), torres dos parafusos e calços que seguram a placa
for x, y in FUROS_PLACA:
    booleana(tampa, cilindro("torre", *Q(x, y), SPLIT, CEU_IN + 0.1, 2.4), "UNION")
    booleana(tampa, cilindro("guia", *Q(x, y), SPLIT - 1, CEU_IN + 0.9, 0.8))
for x, y, sx, sy in ((52.0, 0.8, 3.0, 1.2), (62.0, 0.8, 3.0, 1.2), (30.0, 39.2, 3.0, 1.2),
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
chamine = prisma("chamine", ret_arred(qx, qy, 4.4, 2.9, 1.4), CHAO_IN - 0.1, -4.25 - 0.6)
booleana(chamine, prisma("chamine_vao", ret_arred(qx, qy, 3.6, 2.1, 0.8), CHAO_IN - 1, 0))
booleana(fundo, chamine, "UNION")
# berço do alto-falante, sobre a grade (fendas de ventilação embaixo dele)
fx, fy = Q(FALANTE[0], FALANTE[1])
berco = prisma("berco_f", ret_arred(fx, fy, FALANTE[2] / 2 + 1.2, FALANTE[3] / 2 + 1.2, 1.2), CHAO_IN - 0.1, CHAO_IN + 2.5)
booleana(berco, prisma("berco_f_vao", ret_arred(fx, fy, FALANTE[2] / 2 + 0.2, FALANTE[3] / 2 + 0.2, 0.6), CHAO_IN - 1, 0))
booleana(fundo, berco, "UNION")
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

# ---- botão solto: aba embaixo da tampa, haste que passa pelo furo e topo abaulado
TATIL = SPLIT + 1.5                      # topo do tátil TS-1187A
bx, by = Q(BOTOES[0][0], BOT_Y)
z_aba = TATIL + BOTAO[2]
botao = cilindro("botao", bx, by, z_aba, CEU_IN + 0.5, BOTAO[1], lados=64)
haste = cilindro("haste", bx, by, CEU_IN + 0.4, TOPO + 1.1, BOTAO[0] - 0.25, lados=64)
md = haste.modifiers.new("arred", "BEVEL")
md.width = 0.9
md.segments = 6
md.limit_method = "ANGLE"
md.angle_limit = math.radians(60)
bpy.context.view_layer.objects.active = haste
bpy.ops.object.modifier_apply(modifier=md.name)
booleana(botao, haste, "UNION")
botoes = []
for x, nome in BOTOES:
    b = botao.copy()
    b.data = botao.data.copy()
    cena.collection.objects.link(b)
    b.location.x += Q(x, BOT_Y)[0] - bx
    b.name = f"botao-{nome.lower()}"
    botoes.append(b)

# ---- tema campo: cada peça vira corpo + partes coloridas que se encostam sem se sobrepor
partes = {"tampa": {}, "fundo": {}}


def regiao(o, nome, corte):
    """Separa de o a parte dentro do prisma corte (devolve a parte; o fica com o resto)."""
    p = o.copy()
    p.data = o.data.copy()
    cena.collection.objects.link(p)
    c2 = corte.copy()
    c2.data = corte.data.copy()
    cena.collection.objects.link(c2)
    booleana(p, corte, "INTERSECT")
    booleana(o, c2)
    p.name = nome
    return p


def juntar(lista, nome):
    base = lista[0]
    for o in lista[1:]:
        booleana(base, o, "UNION")
    base.name = nome
    return base


if TEMA == "campo":
    # grade de alto-falante atrás (sulcos cegos que se juntam às fendas de ventilação)
    for fy in (25.0, 33.0):
        for x in range(46, 61, 3):
            booleana(fundo, prisma("sulco", ret_arred(*Q(x, fy), 0.8, 5.5, 0.79), BASE - 1.0, BASE + 0.6))
    painel_g = prisma("painel_g", ret_arred(*Q(62.5, 29.0), 19.0, 8.6, 2.5), BASE - 1.0, BASE + 0.6)
    preto_f = [regiao(fundo, "fundo_grade", painel_g)]
    # grip serrilhado nas duas laterais (a direita para antes da chave) e cantoneiras nos quatro cantos
    zg0, zg1 = BASE + 1.2, SPLIT - 0.2
    for lado, y0, y1 in ((-1, -13.0, 13.0), (1, -13.0, 5.5)):
        y = y0
        while y <= y1 + 1e-6:
            preto_f.append(caixa("grip", lado * (XE + 0.35), y, (zg0 + zg1) / 2, 0.7, 1.1, zg1 - zg0))
            y += 2.2
    for parte, z0, z1, lista in (("fundo", BASE, SPLIT, preto_f), ("tampa", SPLIT, TOPO, None)):
        for sx in (-1, 1):
            for sy in (-1, 1):
                c = prisma("cant", ret_arred(0, 0, XE + 0.9, YE + 0.9, RAIO_EXT + 0.9), z0, z1)
                booleana(c, prisma("cant_vao", ret_arred(0, 0, XE, YE, RAIO_EXT), z0 - 1, z1 + 1))
                booleana(c, caixa("cant_q", sx * (XE + 3), sy * (YE + 3), (z0 + z1) / 2, 20, 20, z1 - z0 + 2), "INTERSECT")
                if lista is not None:
                    lista.append(c)
                else:
                    partes["tampa"].setdefault("preto_cant", []).append(c)
    partes["fundo"]["preto"] = preto_f
    # tampa: plaqueta areia no nome, moldura preta na tela, painel preto dos controles (embutidos 0,6 mm)
    zf = (TOPO - 0.6, TOPO + 1.0)
    partes["tampa"]["areia"] = [regiao(tampa, "tampa_placa", prisma("plaqueta", ret_arred(*Q(30.0, 37.4), 15.0, 2.0, 1.0), *zf))]
    moldura = prisma("moldura", ret_arred(*Q(tx, ty), (tw + 4.6) / 2 + 1.2, (th + 4.6) / 2 + 1.2, 2.0), *zf)
    booleana(moldura, prisma("moldura_vao", ret_arred(*Q(tx, ty), (tw + 4.6) / 2, (th + 4.6) / 2, 0.5), zf[0] - 1, zf[1] + 1))
    painel_c = prisma("painel_c", ret_arred(*Q(69.5, 20.5), 12.0, 17.6, 3.0), *zf)
    partes["tampa"]["preto"] = [regiao(tampa, "tampa_moldura", moldura), regiao(tampa, "tampa_painel", painel_c)]
    partes["tampa"]["preto"] += partes["tampa"].pop("preto_cant")
    partes["tampa"]["preto"] = [juntar(partes["tampa"]["preto"], "tampa_preto")]
    partes["fundo"]["preto"] = [juntar(partes["fundo"]["preto"], "fundo_preto")]
    partes["tampa"]["areia"] = [juntar(partes["tampa"]["areia"], "tampa_areia")]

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


def escrever_3mf(caminho, objetos):
    """3MF com um objeto por peça e uma parte por cor (o fatiador pergunta se junta as partes: sim)."""
    import zipfile
    cores = list(CORES)
    xml = ['<?xml version="1.0" encoding="UTF-8"?>',
           '<model unit="millimeter" xml:lang="en-US" xmlns="http://schemas.microsoft.com/3dmanufacturing/core/2015/02">',
           '<metadata name="Title">CE Pocket, tema campo</metadata>', "<resources>",
           '<basematerials id="1">']
    for c in cores:
        r, g, b = CORES[c]
        xml.append(f'<base name="{c}" displaycolor="#{r:02X}{g:02X}{b:02X}FF"/>')
    xml.append("</basematerials>")
    oid, itens = 2, []
    for nome, pecas, dx in objetos:
        comps = []
        for cor, o in pecas:
            me = o.evaluated_get(bpy.context.evaluated_depsgraph_get()).to_mesh()
            me.calc_loop_triangles()
            vs = "".join(f'<vertex x="{v.co.x:.4f}" y="{v.co.y:.4f}" z="{v.co.z:.4f}"/>' for v in me.vertices)
            ts = "".join(f'<triangle v1="{t.vertices[0]}" v2="{t.vertices[1]}" v3="{t.vertices[2]}"/>'
                         for t in me.loop_triangles)
            xml.append(f'<object id="{oid}" name="{nome}-{cor}" type="model" pid="1" pindex="{cores.index(cor)}">'
                       f"<mesh><vertices>{vs}</vertices><triangles>{ts}</triangles></mesh></object>")
            comps.append(oid)
            oid += 1
        xml.append(f'<object id="{oid}" name="{nome}" type="model"><components>'
                   + "".join(f'<component objectid="{c}"/>' for c in comps) + "</components></object>")
        itens.append((oid, dx))
        oid += 1
    xml.append("</resources><build>")
    xml += [f'<item objectid="{o}" transform="1 0 0 0 1 0 0 0 1 {dx:.2f} 0 0"/>' for o, dx in itens]
    xml.append("</build></model>")
    with zipfile.ZipFile(caminho, "w", zipfile.ZIP_DEFLATED) as z:
        z.writestr("[Content_Types].xml", '<?xml version="1.0" encoding="UTF-8"?><Types xmlns='
                   '"http://schemas.openxmlformats.org/package/2006/content-types"><Default Extension="rels" '
                   'ContentType="application/vnd.openxmlformats-package.relationships+xml"/><Default Extension='
                   '"model" ContentType="application/vnd.ms-package.3dmanufacturing-3dmodel+xml"/></Types>')
        z.writestr("_rels/.rels", '<?xml version="1.0" encoding="UTF-8"?><Relationships xmlns="http://schemas.'
                   'openxmlformats.org/package/2006/relationships"><Relationship Target="/3D/3dmodel.model" '
                   'Id="rel0" Type="http://schemas.microsoft.com/3dmanufacturing/2013/01/3dmodel"/></Relationships>')
        z.writestr("3D/3dmodel.model", "\n".join(xml))


# peça -> [(cor, objeto)]; sem tema, cada peça é uma parte só
pecas = {"tampa": [("corpo", tampa)], "fundo": [("corpo", fundo)], "capa-knob": [("preto", capa)],
         "botao": [("preto", botao)]}
for nome in ("tampa", "fundo"):
    for cor, objs in partes[nome].items():
        pecas[nome] += [(cor, o) for o in objs]
for nome, lista in pecas.items():
    for cor, o in lista:
        info(o)
for o in botoes:
    exportar(o, f"{o.name}-montada.stl")
for nome in ("tampa", "fundo", "capa-knob"):
    for cor, o in pecas[nome]:
        exportar(o, f"{nome}-montada.stl" if cor in ("corpo",) or nome == "capa-knob" else f"{nome}-{cor}-montada.stl")
# para imprimir: tampa de face para baixo, fundo de pé, capa e botão de cabeça para baixo, apoiados em z = 0
pose_imp = {"tampa": ((math.pi, 0, 0), (0, 0, TOPO)), "fundo": ((0, 0, 0), (0, 0, -BASE)),
            "capa-knob": ((math.pi, 0, 0), (-kx, ky, TORRE_H)), "botao": ((0, 0, 0), (-bx, -by, -z_aba))}
for nome, (rot, loc) in pose_imp.items():
    for cor, o in pecas[nome]:
        o.rotation_euler, o.location = rot, loc
bpy.context.view_layer.update()
for nome in pose_imp:
    for cor, o in pecas[nome]:
        bpy.ops.object.select_all(action="DESELECT")
        o.select_set(True)
        bpy.context.view_layer.objects.active = o
        bpy.ops.object.transform_apply(location=True, rotation=True)
if TEMA:
    for nome in ("tampa", "fundo"):
        for cor, o in pecas[nome]:
            exportar(o, f"{nome}-{cor}.stl")
    escrever_3mf(os.path.join(SAIDA, "ce-pocket-campo-multicor.3mf"),
                 [(n, pecas[n], dx) for n, dx in (("tampa", 0), ("fundo", 100), ("capa-knob", 190), ("botao", 215))])
for nome in pose_imp:
    lista = pecas[nome]
    o = lista[0][1]
    if len(lista) > 1:                     # uma cor: junta as partes
        o = o.copy()
        o.data = lista[0][1].data.copy()
        cena.collection.objects.link(o)
        for cor, p in lista[1:]:
            q = p.copy()
            q.data = p.data.copy()
            cena.collection.objects.link(q)
            booleana(o, q, "UNION")
        o.name = nome
        info(o)
    exportar(o, f"{nome}.stl")
print("OK", SAIDA)
