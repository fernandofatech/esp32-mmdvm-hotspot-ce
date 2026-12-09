"""Cena da CE Pocket montada numa caixa de acrílico transparente, com antena, para o Blender 5.

Uso: Blender -b --python cena_pocket.py -- pocket.glb tela.png saida_dir amostras [vistas...]
Vistas: hero, frente, verso, explodida, lateral, knob, portas.
Com CAIXA=<pasta com tampa-montada.stl e fundo-montada.stl> no ambiente, usa a caixa impressa
(caixa_pocket.py) em vez da de acrílico, e os arquivos saem como ce-pocket-impressa-<vista>.png. Coordenadas em mm (convertidas para m).
A placa chega do KiCad centrada: x -42..42, y -20..20 (v0.2, 84 x 40 mm), frente para +z (topo do cobre em 1,56 mm).
"""
import math
import os
import sys

import bmesh
import bpy
from mathutils import Euler, Vector

args = sys.argv[sys.argv.index("--") + 1:]
GLB, TELA_PNG, SAIDA, AMOSTRAS = args[0], args[1], args[2], int(args[3])
VISTAS = args[4:] or [] if os.environ.get("ANIM") else args[4:] or ["hero", "frente", "verso", "explodida", "lateral", "knob", "portas"]
M = 0.001
CAIXA = os.environ.get("CAIXA")
# a luz foi feita para o acrílico transparente; com a caixa opaca e escura ela estoura, então a
# exposição baixa e o que emite luz (tela, LEDs) sobe na mesma proporção
EXPOSICAO = float(os.environ.get("EXPOSICAO", "-3.5" if CAIXA else "0"))
GANHO = 2.0 ** -EXPOSICAO
bpy.ops.wm.read_factory_settings(use_empty=True)


def P(kx, ky):
    """coordenada da placa no KiCad (mm, origem no canto) -> cena (mm)"""
    return (kx - 42.0, 20.0 - ky)


# ------------------------------------------------------------------ materiais
def mat(nome, cor, rug=0.5, metal=0.0, trans=0.0, ior=1.45, emis=None, emis_f=0.0, coat=0.0, aniso=0.0):
    m = bpy.data.materials.new(nome)
    m.use_fake_user = True   # o import do glTF apaga material sem uso
    m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    vals = {"Base Color": (*cor, 1.0), "Roughness": rug, "Metallic": metal, "Transmission Weight": trans,
            "IOR": ior, "Coat Weight": coat, "Anisotropic": aniso}
    if emis:
        vals["Emission Color"] = (*emis, 1.0)
        vals["Emission Strength"] = emis_f * GANHO
    for k, v in vals.items():
        if k in b.inputs:
            b.inputs[k].default_value = v
    return m


ACRILICO = mat("acrilico", (0.97, 0.985, 1.0), rug=0.015, trans=1.0, ior=1.49)
ACRILICO_FOSCO = mat("acrilico_fosco", (0.95, 0.97, 1.0), rug=0.25, trans=1.0, ior=1.49)
INOX = mat("inox", (0.82, 0.82, 0.84), rug=0.22, metal=1.0, aniso=0.5)
NIQUEL = mat("niquel", (0.86, 0.84, 0.80), rug=0.15, metal=1.0)
ALU_KNOB = mat("aluminio_knob", (0.10, 0.11, 0.12), rug=0.28, metal=1.0, aniso=0.7)
BORRACHA = mat("borracha", (0.025, 0.025, 0.028), rug=0.55, coat=0.15)
PLASTICO_PRETO = mat("plastico_preto", (0.03, 0.03, 0.035), rug=0.35)
POUCH = mat("pouch", (0.55, 0.58, 0.62), rug=0.3, metal=0.85)
ROTULO = mat("rotulo", (0.05, 0.22, 0.55), rug=0.45)
BRANCO = mat("branco", (0.92, 0.92, 0.92), rug=0.4)
FIO_VERM = mat("fio_vermelho", (0.65, 0.04, 0.03), rug=0.4)
FIO_PRETO = mat("fio_preto", (0.02, 0.02, 0.02), rug=0.4)
FPC = mat("flat", (0.85, 0.42, 0.05), rug=0.35, trans=0.25)
VIDRO_TELA = mat("vidro_tela", (0.02, 0.02, 0.025), rug=0.03, coat=1.0)
MOLDURA = mat("moldura", (0.01, 0.01, 0.012), rug=0.4)
LED_VERM = mat("led_verm", (1.0, 0.1, 0.05), rug=0.3, emis=(1.0, 0.08, 0.03), emis_f=40.0)
LED_VERDE = mat("led_verde", (0.1, 1.0, 0.2), rug=0.3, emis=(0.1, 1.0, 0.15), emis_f=40.0)
LED_APAG = mat("led_apagado", (0.5, 0.08, 0.06), rug=0.3, trans=0.4)
LED_AZUL = mat("led_azul", (0.1, 0.3, 1.0), rug=0.3, emis=(0.05, 0.25, 1.0), emis_f=40.0)
LED_AMAR = mat("led_amarelo", (1.0, 0.7, 0.05), rug=0.3, emis=(1.0, 0.6, 0.02), emis_f=40.0)
CHAO = mat("chao", (0.86, 0.87, 0.89), rug=0.42)
TACTIL = mat("tactil", (0.12, 0.12, 0.13), rug=0.5)


def tela_mat():
    m = bpy.data.materials.new("tela")
    m.use_fake_user = True   # o import do glTF apaga material sem uso
    m.use_nodes = True
    nt = m.node_tree
    for n in list(nt.nodes):
        nt.nodes.remove(n)
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    em = nt.nodes.new("ShaderNodeEmission")
    tx = nt.nodes.new("ShaderNodeTexImage")
    tx.image = bpy.data.images.load(os.path.abspath(TELA_PNG))
    tx.interpolation = "Closest"
    em.inputs["Strength"].default_value = 3.2 * GANHO
    nt.links.new(tx.outputs["Color"], em.inputs["Color"])
    # um pouco de reflexo do vidro por cima da imagem
    gl = nt.nodes.new("ShaderNodeBsdfGlossy")
    gl.inputs["Roughness"].default_value = 0.04
    fr = nt.nodes.new("ShaderNodeLayerWeight")
    fr.inputs["Blend"].default_value = 0.12
    mix = nt.nodes.new("ShaderNodeMixShader")
    nt.links.new(fr.outputs["Fresnel"], mix.inputs["Fac"])
    nt.links.new(em.outputs["Emission"], mix.inputs[1])
    nt.links.new(gl.outputs["BSDF"], mix.inputs[2])
    nt.links.new(mix.outputs["Shader"], out.inputs["Surface"])
    return m


# ------------------------------------------------------------------ geometria
def novo(nome, bm, material, pai=None):
    me = bpy.data.meshes.new(nome)
    bm.to_mesh(me)
    bm.free()
    o = bpy.data.objects.new(nome, me)
    bpy.context.scene.collection.objects.link(o)
    if material:
        o.data.materials.append(material)
    if pai:
        o.parent = pai
    for p in o.data.polygons:
        p.use_smooth = True
    return o


def caixa(nome, tam, centro, material, pai=None, chanfro=0.0, seg=4):
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co = Vector((v.co.x * tam[0], v.co.y * tam[1], v.co.z * tam[2])) * M + Vector(centro) * M
    o = novo(nome, bm, material, pai)
    if chanfro:
        md = o.modifiers.new("chanfro", "BEVEL")
        md.width = chanfro * M
        md.segments = seg
        md.limit_method = "ANGLE"
        aplicar(o)
    o.data.polygons.foreach_set("use_smooth", [False] * len(o.data.polygons)) if not chanfro else None
    return o


def cilindro(nome, r, h, centro, material, pai=None, eixo="z", lados=64, r2=None):
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=True, segments=lados, radius1=r * M, radius2=(r2 if r2 is not None else r) * M,
                          depth=h * M)
    rot = {"z": Euler((0, 0, 0)), "x": Euler((0, math.pi / 2, 0)), "y": Euler((math.pi / 2, 0, 0)),
           "-y": Euler((-math.pi / 2, 0, 0))}[eixo]
    bmesh.ops.rotate(bm, verts=bm.verts, cent=(0, 0, 0), matrix=rot.to_matrix())
    bmesh.ops.translate(bm, verts=bm.verts, vec=Vector(centro) * M)
    o = novo(nome, bm, material, pai)
    tampas_retas(o, {"z": (0, 0, 1), "x": (1, 0, 0)}.get(eixo, (0, 1, 0)))
    return o


def tampas_retas(o, eixo=(0, 0, 1)):
    """lados suaves e tampas retas: com tudo suave o tampo de um cilindro vira uma bola"""
    e = Vector(eixo)
    for p in o.data.polygons:
        p.use_smooth = abs(p.normal.dot(e)) < 0.7


def aplicar(o):
    bpy.context.view_layer.objects.active = o
    for md in list(o.modifiers):
        bpy.ops.object.modifier_apply(modifier=md.name)


def booleana(alvo, corte, op="DIFFERENCE", manter=False):
    md = alvo.modifiers.new("bool", "BOOLEAN")
    md.operation = op
    md.object = corte
    md.solver = "EXACT"
    aplicar(alvo)
    if not manter:
        bpy.data.objects.remove(corte, do_unlink=True)


def vazio(nome, pai=None, loc=(0, 0, 0)):
    e = bpy.data.objects.new(nome, None)
    bpy.context.scene.collection.objects.link(e)
    e.location = Vector(loc) * M
    e.parent = pai
    return e


# ------------------------------------------------------------------ cena
cena = bpy.context.scene
RAIZ = vazio("conjunto")
G_PLACA = vazio("g_placa", RAIZ)
G_TAMPA = vazio("g_tampa", RAIZ)
G_FUNDO = vazio("g_fundo", RAIZ)
G_BAT = vazio("g_bateria", RAIZ)

antes = set(bpy.data.materials.keys())
bpy.ops.import_scene.gltf(filepath=GLB)
# a máscara do export sai verde-menta; a placa da fábrica é verde escuro
for nome in set(bpy.data.materials.keys()) - antes:
    m = bpy.data.materials[nome]
    b = m.node_tree.nodes.get("Principled BSDF") if m.use_nodes else None
    if not b:
        continue
    r, g, bl, _ = b.inputs["Base Color"].default_value
    if 0.15 < g < 0.3 and g > r * 1.6 and g > bl * 1.2:
        b.inputs["Base Color"].default_value = (0.015, 0.13, 0.055, 1.0)
        b.inputs["Alpha"].default_value = 1.0
        b.inputs["Roughness"].default_value = 0.3
        if "Coat Weight" in b.inputs:
            b.inputs["Coat Weight"].default_value = 0.4
for o in list(bpy.context.selected_objects):
    if o.parent is None:
        o.parent = G_PLACA

Z_TOPO, Z_BAIXO = 1.56, -0.05

# ---- tela 1,9" sobre a fita, na moldura serigrafada
TX0, TY0, TW, TH = 4.8, 7.1, 49.72, 25.8
cx, cy = P(TX0 + TW / 2, TY0 + TH / 2)
zt = Z_TOPO + 0.25
caixa("tela_corpo", (TW, TH, 1.35), (cx, cy, zt + 0.675), MOLDURA, G_PLACA, chanfro=0.3)
caixa("tela_vidro", (TW - 0.3, TH - 0.3, 0.25), (cx, cy, zt + 1.35 + 0.125), VIDRO_TELA, G_PLACA, chanfro=0.12)
bm = bmesh.new()
bm.loops.layers.uv.new("UVMap")          # sem camada UV o calc_uvs não grava nada e a imagem sai preta
bmesh.ops.create_grid(bm, x_segments=1, y_segments=1, size=0.5, calc_uvs=True)
AW, AH = 42.72, 22.70
for v in bm.verts:
    v.co = Vector((v.co.x * AW + cx + 1.4, v.co.y * AH + cy, zt + 1.35 + 0.25 + 0.08)) * M
tela = novo("tela_imagem", bm, tela_mat(), G_PLACA)

# flat da tela: sai da borda esquerda, desce pelo rasgo e entra no J11 por baixo
fy = P(0, 18.0)[1]
for nome, tam, c in (("flat_a", (2.6, 15.5, 0.12), (P(3.9, 0)[0], fy, zt + 0.2)),
                     ("flat_b", (0.12, 15.5, 2.6), (P(2.6, 0)[0], fy, 0.75)),
                     ("flat_c", (5.0, 15.5, 0.12), (P(5.1, 0)[0], fy, -0.55))):
    caixa(nome, tam, c, FPC, G_PLACA)

# ---- knob: encoder EC11 + botão de alumínio serrilhado
EX, EY = P(68.5, 11.0)
caixa("ec11_corpo", (12.0, 13.2, 6.5), (EX, EY, Z_TOPO + 3.25), INOX, G_PLACA, chanfro=0.4)
cilindro("ec11_bucha", 3.5, 5.0, (EX, EY, Z_TOPO + 6.5 + 2.5), NIQUEL, G_PLACA)
cilindro("ec11_eixo", 3.0, 13.0, (EX, EY, Z_TOPO + 6.5 + 6.5), NIQUEL, G_PLACA)
H0 = 11.9 if CAIXA else 12.2      # caixa impressa: o knob fica acima da porca que prende a capa
H1 = H0 + 10.0
# saia preta serrilhada (40 dentes arredondados), chanfrada em cima e embaixo
bm = bmesh.new()
N = 160
aneis = []
for z, esc in ((H0, 0.93), (H0 + 0.9, 1.0), (H1 - 2.4, 1.0), (H1 - 1.5, 0.95)):
    anel = []
    for i in range(N):
        a = 2 * math.pi * i / N
        r = (7.0 + 0.45 * max(0.0, math.cos(40 * a)) ** 0.6) * esc
        anel.append(bm.verts.new((EX * M + r * M * math.cos(a), EY * M + r * M * math.sin(a), z * M)))
    aneis.append(anel)
for k in range(len(aneis) - 1):
    for i in range(N):
        j = (i + 1) % N
        bm.faces.new((aneis[k][i], aneis[k][j], aneis[k + 1][j], aneis[k + 1][i]))
bm.faces.new(list(reversed(aneis[0])))
bm.faces.new(aneis[-1])
KNOB_SAIA = mat("knob_saia", (0.018, 0.018, 0.02), rug=0.45, coat=0.2)
knob = novo("knob", bm, KNOB_SAIA, G_PLACA)
tampas_retas(knob)
# tampo de alumínio escovado, levemente côncavo, com o ponto indicador
ALU_TOPO = mat("knob_topo", (0.16, 0.165, 0.175), rug=0.32, metal=1.0, aniso=0.8)
topo = cilindro("knob_topo", 6.3, 1.5, (EX, EY, H1 - 0.75), ALU_TOPO, G_PLACA, lados=96, r2=6.0)
md = topo.modifiers.new("ch", "BEVEL"); md.width = 0.3 * M; md.segments = 4; md.limit_method = "ANGLE"; aplicar(topo)
cilindro("knob_concavo", 5.2, 0.12, (EX, EY, H1 + 0.0), mat("knob_concavo", (0.11, 0.115, 0.12), rug=0.4, metal=1.0),
         G_PLACA, lados=96)
cilindro("knob_ponto", 0.65, 0.2, (EX, EY + 4.2, H1 + 0.05), mat("knob_ponto", (0.95, 0.45, 0.05), rug=0.35,
         emis=(1.0, 0.45, 0.05), emis_f=0.6), G_PLACA, lados=32)
cilindro("knob_aro", 7.05, 0.35, (EX, EY, H1 - 1.6), mat("knob_aro", (0.85, 0.86, 0.88), rug=0.2, metal=1.0), G_PLACA,
         lados=96)

# ---- peças do verso que a biblioteca 3D não tem: USB-C (borda de cima), soquete micro-SD (com cartão),
# chave e o conector Qwiic de expansão
ZB = Z_BAIXO
ux, uy = P(54.0, 3.7)
usb = caixa("usb_c", (8.94, 7.35, 3.16), (ux, uy, ZB - 1.58), INOX, G_PLACA, chanfro=1.2, seg=6)
caixa("usb_boca", (8.0, 1.0, 2.3), (ux, P(0, 0.05)[1], ZB - 1.58), PLASTICO_PRETO, G_PLACA, chanfro=0.9, seg=4)
caixa("usb_lingua", (6.6, 1.2, 0.6), (ux, P(0, 0.2)[1], ZB - 1.58), mat("usb_lingua", (0.08, 0.08, 0.09), rug=0.4), G_PLACA)
qx, qy = P(68.5, 11.0)
caixa("qwiic_corpo", (6.0, 4.25, 4.25), (qx, qy, ZB - 2.125), mat("jst", (0.86, 0.82, 0.70), rug=0.5), G_PLACA,
      chanfro=0.2)
caixa("qwiic_boca", (4.4, 2.0, 0.3), (qx, qy, ZB - 4.25 + 0.1), PLASTICO_PRETO, G_PLACA)
sx, sy = P(19.4, 33.3)
caixa("sd_soquete", (11.9, 12.4, 1.3), (sx, sy, ZB - 0.65), INOX, G_PLACA, chanfro=0.15)
caixa("sd_cartao", (11.0, 15.0, 0.75), (sx, P(0, 32.0)[1], ZB - 0.70), mat("cartao_sd", (0.02, 0.02, 0.025), rug=0.35),
      G_PLACA, chanfro=0.2)
cx_, cy_ = P(81.3, 9.5)
caixa("chave_corpo", (2.6, 6.7, 1.4), (cx_, cy_, ZB - 0.75), INOX, G_PLACA, chanfro=0.1)
caixa("chave_alavanca", (1.6, 1.2, 1.0), (P(83.4, 0)[0], P(0, 8.6)[1], ZB - 0.75), PLASTICO_PRETO, G_PLACA, chanfro=0.15)

# ---- botões táteis + hastes que passam pela tampa
for nome, kx in (("SCREEN", 63.5), ("RESET", 73.0)):
    bx, by = P(kx, 29.0)
    caixa(f"tact_{nome}", (5.1, 5.1, 1.5), (bx, by, Z_TOPO + 0.75), TACTIL, G_PLACA, chanfro=0.2)
    if not CAIXA:      # na caixa impressa o botão é uma lingüeta da própria tampa
        cilindro(f"haste_{nome}", 2.6, 10.6, (bx, by, Z_TOPO + 1.5 + 5.3), PLASTICO_PRETO, G_PLACA)
        cilindro(f"cap_{nome}", 3.0, 1.6, (bx, by, 12.3), PLASTICO_PRETO, G_PLACA)

# ---- LEDs de emissão lateral na borda de cima: TX RX NET WIFI AUX L1-L4 CHG (recebendo, conectado,
# Wi-Fi, nível 3 de 4, carregando)
for k, m in enumerate((LED_APAG, LED_VERDE, LED_VERDE, LED_AZUL, LED_APAG, LED_VERDE, LED_VERDE, LED_AMAR,
                       LED_APAG, LED_VERM)):
    lx, ly = P(18.9 + 3.1 * k, 0.75)
    caixa(f"led_{k}", (1.6, 1.0, 0.6), (lx, ly, Z_TOPO + 0.3), m, G_PLACA, chanfro=0.1)

# ---- antena UHF curta e reta na SMA (sem articulação), como as stubby de hotspot
DY = -4.0              # borda de cima em y=20 (era 24 na v0.1)
SMA = (P(12.595, 0)[0], 33.67 + DY, -0.585)
LATAO = mat("latao", (0.86, 0.62, 0.28), rug=0.2, metal=1.0)
PIVO = vazio("ant_pivo", G_PLACA, (SMA[0], 0, SMA[2]))      # o eixo da antena é +y, no plano da placa
porca = cilindro("ant_porca", 4.4, 7.2, (0, 30.2 + DY, 0), LATAO, PIVO, eixo="-y", lados=6)
md = porca.modifiers.new("chanfro", "BEVEL"); md.width = 0.4 * M; md.segments = 3; md.limit_method = "ANGLE"; aplicar(porca)
cilindro("ant_colar", 3.3, 2.4, (0, 35.0 + DY, 0), LATAO, PIVO, eixo="-y")
cilindro("ant_base", 4.3, 5.0, (0, 38.7 + DY, 0), BORRACHA, PIVO, eixo="-y", r2=4.1)
for k in range(3):
    cilindro(f"ant_nervura_{k}", 4.55, 0.9, (0, 36.8 + DY + 1.6 * k, 0), BORRACHA, PIVO, eixo="-y", r2=4.35)
cilindro("ant_corpo", 4.1, 34.0, (0, 58.2 + DY, 0), BORRACHA, PIVO, eixo="-y", r2=3.5)
bm = bmesh.new()
bmesh.ops.create_uvsphere(bm, u_segments=32, v_segments=16, radius=3.5 * M)
bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((0, 75.2 + DY, 0)) * M)
novo("ant_ponta", bm, BORRACHA, PIVO)

# ---- bateria LiPo 603450 no verso, com fios até o JST
BX0, BY0 = P(6.0, 3.0)
BX1, BY1 = P(56.0, 37.0)
bc = ((BX0 + BX1) / 2, (BY0 + BY1) / 2)
caixa("bateria", (50.0, 34.0, 5.8), (bc[0], bc[1], -2.7 - 2.9), POUCH, G_BAT, chanfro=1.4)
caixa("bateria_rotulo", (40.0, 26.0, 0.06), (bc[0], bc[1], -2.7 - 5.8 - 0.03), ROTULO, G_BAT)
bpy.ops.object.text_add(location=(bc[0] * M, bc[1] * M, (-2.7 - 5.8 - 0.07) * M), rotation=(0, math.pi, 0))
t = bpy.context.object
t.data.body = "LiPo 3.7V\n1000 mAh\n603450"
t.data.align_x = "CENTER"; t.data.align_y = "CENTER"
t.data.size = 4.2 * M
t.data.extrude = 0.02 * M
t.data.materials.append(BRANCO)
t.parent = G_BAT
jx, jy = P(6.6, 36.6)
for nome, dy, m in (("fio_pos", 0.7, FIO_VERM), ("fio_neg", -0.7, FIO_PRETO)):
    cu = bpy.data.curves.new(nome, "CURVE")
    cu.dimensions = "3D"; cu.bevel_depth = 0.55 * M; cu.bevel_resolution = 4
    sp = cu.splines.new("BEZIER"); sp.bezier_points.add(2)
    pts = ((BX0 + 3.0, BY1 + 3.0 + dy, -4.2), (BX0 + 1.0, jy + 3.0 + dy, -3.2), (jx + 0.5, jy + 1.6 + dy, -1.7))
    for bp, p in zip(sp.bezier_points, pts):
        bp.co = Vector(p) * M
        bp.handle_left_type = bp.handle_right_type = "AUTO"
    o = bpy.data.objects.new(nome, cu); cena.collection.objects.link(o)
    o.data.materials.append(m); o.parent = G_BAT


CLARA = os.environ.get("COR") == "clara"


def petg(nome, cor):
    """PETG fosco com as linhas de camada de 0,2 mm (relevo leve ao longo de z); COR=clara: translúcido"""
    if CLARA:
        m = mat(nome, (0.93, 0.95, 0.97), rug=0.22, trans=0.92, ior=1.57, coat=0.1)
    else:
        m = mat(nome, cor, rug=0.42, coat=0.05)
    nt = m.node_tree
    b = nt.nodes["Principled BSDF"]
    co = nt.nodes.new("ShaderNodeTexCoord")
    sep = nt.nodes.new("ShaderNodeSeparateXYZ")
    mt = nt.nodes.new("ShaderNodeMath"); mt.operation = "MULTIPLY"; mt.inputs[1].default_value = 1.0 / (0.2 * M) * 2 * math.pi
    sn = nt.nodes.new("ShaderNodeMath"); sn.operation = "SINE"
    bump = nt.nodes.new("ShaderNodeBump"); bump.inputs["Strength"].default_value = 0.12
    bump.inputs["Distance"].default_value = 0.03 * M
    nt.links.new(co.outputs["Object"], sep.inputs[0])
    nt.links.new(sep.outputs["Z"], mt.inputs[0])
    nt.links.new(mt.outputs[0], sn.inputs[0])
    nt.links.new(sn.outputs[0], bump.inputs["Height"])
    nt.links.new(bump.outputs["Normal"], b.inputs["Normal"])
    return m


if CAIXA:
    # ---- caixa impressa (caixa_pocket.py): STL em mm, mesma origem da placa
    ZF_EXT = -11.6
    CAMPO = os.path.exists(os.path.join(CAIXA, "tampa-preto-montada.stl"))     # tema campo (multicolor)
    OLIVA, PRETO_C, AREIA = (0.07, 0.087, 0.014), (0.011, 0.011, 0.012), (0.38, 0.26, 0.10)
    lista = [("tampa", G_TAMPA, OLIVA if CAMPO else (0.035, 0.038, 0.042)),
             ("fundo", G_FUNDO, OLIVA if CAMPO else (0.05, 0.053, 0.058)),
             ("capa-knob", G_TAMPA, PRETO_C if CAMPO else (0.035, 0.038, 0.042)),
             ("botao-screen", G_TAMPA, (0.012, 0.012, 0.014)),
             ("botao-reset", G_TAMPA, (0.012, 0.012, 0.014))]
    if CAMPO:
        lista += [("tampa-preto", G_TAMPA, PRETO_C), ("tampa-areia", G_TAMPA, AREIA), ("fundo-preto", G_FUNDO, PRETO_C)]
    for nome, pai, cor in lista:
        bpy.ops.wm.stl_import(filepath=os.path.join(CAIXA, f"{nome}-montada.stl"), global_scale=M)
        o = bpy.context.selected_objects[0]
        o.name = nome
        o.data.materials.clear()
        o.data.materials.append(petg(f"petg_{nome}", cor))
        o.data.polygons.foreach_set("use_smooth", [False] * len(o.data.polygons))
        o.parent = pai
    # alto-falante 20 x 15 x 4 mm no berço do fundo, de cara para a grade
    fx, fy = P(70.5, 30.0)
    caixa("falante", (20.0, 15.0, 3.2), (fx, fy, -10.0 + 2.4), PLASTICO_PRETO, G_FUNDO, chanfro=0.6, seg=3)
    caixa("falante_tela", (17.0, 12.0, 0.8), (fx, fy, -10.0 + 0.45), mat("falante_tela", (0.3, 0.3, 0.32), rug=0.6),
          G_FUNDO, chanfro=0.3)
    porca = cilindro("porca_m7", 5.0, 1.9, (EX, EY, 9.5 + 0.95), NIQUEL, G_PLACA, lados=6)
    for i, (kx, ky) in enumerate(((2.6, 2.6), (81.4, 2.6))):
        x, y = P(kx, ky)
        cab = cilindro(f"parafuso_b{i}", 1.9, 1.2, (x, y, ZF_EXT + 0.6), INOX, G_FUNDO)
        md = cab.modifiers.new("ch", "BEVEL"); md.width = 0.45 * M; md.segments = 4; aplicar(cab)
        caixa(f"cruz_{i}a", (2.2, 0.5, 0.3), (x, y, ZF_EXT + 0.05), PLASTICO_PRETO, G_FUNDO)
        caixa(f"cruz_{i}b", (0.5, 2.2, 0.3), (x, y, ZF_EXT + 0.05), PLASTICO_PRETO, G_FUNDO)
    for i, (x, y) in enumerate(((-36, -15), (36, -15), (-36, 15), (36, 15))):
        cilindro(f"pe_{i}", 2.6, 0.8, (x, y, ZF_EXT - 0.4), mat(f"silicone{i}", (0.9, 0.9, 0.9), rug=0.6, trans=0.6),
                 G_FUNDO, r2=2.3)

# ---- caixa de acrílico: tampa e fundo, cantos arredondados, furos para knob, botões, SMA, USB e chave
ZF_EXT, ZF_INT, ZT_INT, ZT_EXT = (-11.6 if CAIXA else -11.2), -9.2, 9.5, 11.5
if not CAIXA:
    SEAM = -1.0
    ext = caixa("casca", (91.0, 47.0, ZT_EXT - ZF_EXT), (0, 0, (ZT_EXT + ZF_EXT) / 2), ACRILICO, chanfro=4.0, seg=10)
    inn = caixa("vao", (87.0, 43.0, ZT_INT - ZF_INT), (0, 0, (ZT_INT + ZF_INT) / 2), None, chanfro=2.2, seg=8)
    booleana(ext, inn)
    furos = [cilindro("f_knob", 4.0, 6.0, (EX, EY, ZT_EXT - 1.0), None),
             cilindro("f_scr", 3.3, 6.0, (*P(63.5, 29.0), ZT_EXT - 1.0), None),
             cilindro("f_rst", 3.3, 6.0, (*P(73.0, 29.0), ZT_EXT - 1.0), None),
             cilindro("f_sma", 3.7, 8.0, (SMA[0], 26.5 + DY, SMA[2]), None, eixo="y"),
             caixa("f_usb", (10.6, 8.0, 4.6), (*P(32.0, 40.0), -1.6), None, chanfro=1.0),
             caixa("f_sd", (13.0, 8.0, 2.6), (*P(19.4, 40.0), -1.2), None, chanfro=0.6),
             caixa("f_chave", (8.0, 9.0, 3.4), (44.5, P(0, 9.5)[1], -1.3), None, chanfro=0.6)]
    for f in furos:
        booleana(ext, f)
    tampa = ext.copy(); tampa.data = ext.data.copy(); cena.collection.objects.link(tampa)
    booleana(tampa, caixa("corte_t", (120, 80, 40), (0, 0, SEAM + 20), None))
    booleana(ext, caixa("corte_f", (120, 80, 40), (0, 0, SEAM - 20), None))
    tampa.name, ext.name = "tampa", "fundo"
    tampa.parent, ext.parent = G_TAMPA, G_FUNDO
    for o in (tampa, ext):
        o.data.polygons.foreach_set("use_smooth", [True] * len(o.data.polygons))
        md = o.modifiers.new("wn", "WEIGHTED_NORMAL")

    # colunas e parafusos M2 nos quatro furos da placa
    for i, (kx, ky) in enumerate(((2.6, 2.6), (81.4, 2.6))):
        x, y = P(kx, ky)
        cilindro(f"coluna_t{i}", 2.2, ZT_INT - Z_TOPO, (x, y, (ZT_INT + Z_TOPO) / 2), ACRILICO_FOSCO, G_TAMPA)
        cilindro(f"coluna_f{i}", 2.2, Z_BAIXO - ZF_INT, (x, y, (Z_BAIXO + ZF_INT) / 2), ACRILICO_FOSCO, G_FUNDO)
        cab = cilindro(f"parafuso_{i}", 1.9, 1.3, (x, y, ZT_EXT + 0.65), INOX, G_TAMPA)
        md = cab.modifiers.new("ch", "BEVEL"); md.width = 0.45 * M; md.segments = 4; aplicar(cab)
        caixa(f"fenda_{i}", (2.6, 0.45, 0.5), (x, y, ZT_EXT + 1.25), PLASTICO_PRETO, G_TAMPA)
        cab = cilindro(f"parafuso_b{i}", 1.9, 1.3, (x, y, ZF_EXT - 0.65), INOX, G_FUNDO)
        md = cab.modifiers.new("ch", "BEVEL"); md.width = 0.45 * M; md.segments = 4; aplicar(cab)
    # pezinhos de silicone no fundo
    for i, (x, y) in enumerate(((-37, -16), (37, -16), (-37, 16), (37, 16))):
        cilindro(f"pe_{i}", 2.6, 0.8, (x, y, ZF_EXT - 0.4), mat(f"silicone{i}", (0.9, 0.9, 0.9), rug=0.6, trans=0.6),
                 G_FUNDO, r2=2.3)

# ------------------------------------------------------------------ luz, chão, render
chao_bm = bmesh.new()
bmesh.ops.create_grid(chao_bm, x_segments=1, y_segments=1, size=1.5)
bmesh.ops.translate(chao_bm, verts=chao_bm.verts, vec=Vector((0, 0, (ZF_EXT - 0.8) * M)))
CHAO_OBJ = novo("chao", chao_bm, CHAO)

mundo = bpy.data.worlds.new("estudio")
cena.world = mundo
mundo.use_nodes = True
bg = mundo.node_tree.nodes["Background"]
bg.inputs["Color"].default_value = (0.92, 0.93, 0.95, 1.0)
bg.inputs["Strength"].default_value = 0.55


def luz(nome, loc, alvo, forca, tam, cor=(1, 1, 1)):
    ld = bpy.data.lights.new(nome, "AREA")
    ld.energy = forca
    ld.size = tam
    ld.color = cor
    o = bpy.data.objects.new(nome, ld)
    cena.collection.objects.link(o)
    o.location = Vector(loc)
    o.rotation_euler = (Vector(alvo) - Vector(loc)).to_track_quat("-Z", "Y").to_euler()
    return o


luz("chave", (-0.35, -0.25, 0.55), (0, 0, 0), 120, 0.45, (1.0, 0.97, 0.93))
luz("preench", (0.45, -0.35, 0.25), (0, 0, 0), 35, 0.6, (0.9, 0.95, 1.0))
luz("contra", (0.1, 0.5, 0.35), (0, 0, 0), 70, 0.3)

cena.render.engine = "CYCLES"
try:
    pref = bpy.context.preferences.addons["cycles"].preferences
    pref.compute_device_type = "METAL"
    pref.get_devices()
    for d in pref.devices:
        d.use = True
    cena.cycles.device = "GPU"
except Exception as e:
    print("GPU indisponível:", e)
cena.cycles.samples = AMOSTRAS
cena.cycles.use_denoising = True
cena.cycles.max_bounces = 24
cena.cycles.transmission_bounces = 20
cena.cycles.glossy_bounces = 8
cena.cycles.caustics_reflective = False
cena.cycles.caustics_refractive = False
cena.render.resolution_x = int(os.environ.get("RX", 1920))
cena.render.resolution_y = int(os.environ.get("RY", 1280))
# nas animações só a câmera e a pose mudam: reaproveita a cena já carregada na GPU entre quadros
cena.render.use_persistent_data = True
cena.render.resolution_percentage = int(os.environ.get("RES", 40 if AMOSTRAS <= 24 else 100))
cena.view_settings.look = "AgX - Medium High Contrast"
cena.view_settings.exposure = EXPOSICAO

cam_d = bpy.data.cameras.new("cam")
cam = bpy.data.objects.new("cam", cam_d)
cena.collection.objects.link(cam)
cena.camera = cam
cam_d.clip_start = 0.005
cam_d.dof.use_dof = True
cam_d.dof.aperture_fstop = 8.0


def mirar(loc, alvo, lente, foco=None, orto=0.0):
    cam.location = Vector(loc) * M
    cam.rotation_euler = ((Vector(alvo) - Vector(loc)) * M).to_track_quat("-Z", "Y").to_euler()
    cam_d.type = "ORTHO" if orto else "PERSP"
    cam_d.ortho_scale = orto * M if orto else cam_d.ortho_scale
    cam_d.dof.use_dof = not orto
    cam_d.dof.aperture_fstop = 16.0 if lente >= 90 else 8.0
    cam_d.lens = lente
    cam_d.dof.focus_distance = ((Vector(foco or alvo) - Vector(loc)) * M).length


Z_CHAO = ZF_EXT - 0.8
EM_PE = YI_EXT = 22.1          # meia altura externa da caixa: em pé, a borda de baixo encosta no chão


def esconder(grupo, sim):
    for ob in grupo.children_recursive:
        ob.hide_render = sim


def pose(explodir=0.0, virar=False, chao=True, em_pe=False, giro=0.0, nua=False, ocultar=()):
    """em_pe: o aparelho de pé na borda de baixo, tela para a câmera e antena para cima, como num
    hotspot de mesa; giro em graus em volta do eixo vertical; nua: só a placa, sem caixa nem bateria"""
    G_TAMPA.location = Vector((0, 0, 34.0 * explodir)) * M
    G_BAT.location = Vector((0, 0, -24.0 * explodir)) * M
    G_FUNDO.location = Vector((0, 0, -46.0 * explodir)) * M
    g = math.radians(giro)
    if em_pe:
        RAIZ.rotation_euler = (math.pi / 2, 0, g)
        RAIZ.location = Vector((0, 0, Z_CHAO + EM_PE)) * M
    else:
        RAIZ.rotation_euler = (0, math.pi, g) if virar else (0, 0, g)
        RAIZ.location = (0, 0, 0)
    for grupo in (G_TAMPA, G_FUNDO, G_BAT):
        esconder(grupo, nua)
    esconder(G_PLACA, "placa" in ocultar)
    if "tampa" in ocultar:
        esconder(G_TAMPA, True)
    if "porca_m7" in bpy.data.objects:
        bpy.data.objects["porca_m7"].hide_render = nua or "placa" in ocultar
    CHAO_OBJ.hide_render = not chao
    # sem chão, o fundo é o mundo: na caixa impressa ele fica claro para a placa aparecer
    bg.inputs["Strength"].default_value = 0.55 * (GANHO * (1.0 if chao else 0.9) if CAIXA else 1.0)
    for ob in bpy.data.objects:
        if ob.type == "LIGHT":
            ob.visible_glossy = not virar


def P_V(kx, ky, z=0.5):
    """ponto da placa (KiCad, mm) visto com a placa virada (verso para cima)"""
    return (42.0 - kx, 20.0 - ky, z)


PE = dict(em_pe=True)
ROTEIRO = {
    # aparelho de pé, como fica na mesa
    "hero": dict(pose=dict(PE, giro=-28), cam=((150, -300, 95), (2, 0, 22), 80)),
    "frente": dict(pose=dict(PE), cam=((0, -330, 34), (0, 0, 28), 80)),
    "lateral": dict(pose=dict(PE, giro=-78), cam=((40, -300, 60), (0, 0, 24), 85)),
    "verso": dict(pose=dict(PE, giro=158), cam=((150, -300, 95), (2, 0, 22), 80)),
    # deitado
    "deitado": dict(pose=dict(), cam=((235, -275, 185), (4, 8, 0), 74)),
    "explodida": dict(pose=dict(explodir=1.0, chao=False), cam=((215, -260, 160), (8, 6, -4), 58)),
    "knob": dict(pose=dict(), cam=((95, -95, 105), (24, 2, 6), 105)),
    "portas": dict(pose=dict(PE, giro=-18), cam=((60, -125, 125), (6, 0, 40), 88)),
    "expansao": dict(pose=dict(PE, giro=158), cam=((-95, -160, 70), (-24, 0, 28), 62)),
    # etapas da montagem: bateria no fundo, placa por cima, tampa fechada
    "passo1": dict(pose=dict(ocultar=("tampa", "placa")), cam=((150, -230, 200), (0, 2, -6), 72)),
    "passo2": dict(pose=dict(ocultar=("tampa",)), cam=((150, -230, 200), (0, 2, -6), 72)),
    "passo3": dict(pose=dict(), cam=((150, -230, 200), (0, 2, -6), 72)),
    # só a placa, de perto
    "placa-frente": dict(pose=dict(nua=True, chao=False), cam=((95, -190, 190), (2, 0, 0), 70)),
    "placa-verso": dict(pose=dict(nua=True, virar=True, chao=False), cam=((-95, -190, 190), (-2, 2, 0), 70)),
    "zoom-radio": dict(pose=dict(nua=True, virar=True, chao=False), cam=((40, -75, 95), P_V(28, 11), 95)),
    "zoom-esp32": dict(pose=dict(nua=True, virar=True, chao=False), cam=((-5, -95, 100), P_V(68, 28), 95)),
    "zoom-energia": dict(pose=dict(nua=True, virar=True, chao=False), cam=((40, -110, 80), P_V(30, 33), 90)),
    "zoom-frente": dict(pose=dict(nua=True, chao=False), cam=((75, -85, 95), P(68, 20) + (3,), 95)),
    # vistas de cima, sem perspectiva, para o mapa de arquitetura (92 mm na largura da imagem)
    "planta-verso": dict(pose=dict(nua=True, virar=True, chao=False), cam=((0, 0, 300), (0, 0, 0), 50), orto=92.0),
    "planta-frente": dict(pose=dict(nua=True, chao=False), cam=((0, 0, 300), (0, 0, 0), 50), orto=92.0),
}
os.makedirs(SAIDA, exist_ok=True)
for v in VISTAS:
    r = ROTEIRO[v]
    pose(**r["pose"])
    mirar(*r["cam"], orto=r.get("orto", 0.0))
    cena.render.film_transparent = False
    pref = ("impressa-clara-" if CLARA else "impressa-") if CAIXA else ""
    cena.render.filepath = os.path.join(SAIDA, f"ce-pocket-{pref}{v}.png")
    bpy.ops.render.render(write_still=True)
    print("RENDER", cena.render.filepath)
# tomadas do vídeo: a câmera vai de c0 a c1 (posição, alvo, lente), ou orbita em volta de um
# centro (raio, altura, ângulo inicial e final em graus); "giro" anima a pose do aparelho
NUA_V = dict(nua=True, virar=True, chao=False)
NUA_F = dict(nua=True, chao=False)
PLANOS = {
    "abre": dict(pose=PE, giro=(-48, -26), c0=((330, -640, 210), (2, 0, 24), 70), c1=((150, -300, 95), (2, 0, 22), 80)),
    "final": dict(pose=PE, giro=(-26, -38), c0=((150, -300, 95), (2, 0, 22), 80), c1=((300, -600, 260), (2, 0, 18), 62)),
    "voo-verso": dict(pose=NUA_V, c0=((75, -80, 62), P_V(14, 12), 55), c1=((-60, -85, 62), P_V(70, 28), 55)),
    "voo-frente": dict(pose=NUA_F, c0=((-75, -85, 70), P(18, 20) + (3,), 50), c1=((70, -80, 70), P(72, 20) + (3,), 58)),
    "radio": dict(pose=NUA_V, orbita=(P_V(26, 14), 95, 62, -115, -55), lente=75),
    "energia": dict(pose=NUA_V, c0=((90, -150, 120), P_V(32, 32), 60), c1=((45, -95, 70), P_V(30, 33), 90)),
    "leds": dict(pose=PE, c0=((-75, -105, 118), (-28, 0, 44), 85), c1=((75, -105, 118), (28, 0, 44), 85)),
    "verso-mov": dict(pose=dict(PE, giro=158), c0=((-120, -170, 75), (-24, 0, 28), 62), c1=((90, -260, 110), (0, 0, 24), 72)),
    "explodida": dict(pose=dict(explodir=1.0, chao=False), orbita=((8, 6, -4), 330, 165, -72, -34), lente=58),
    "turn": dict(pose=PE, giro=(-70, 20), c0=((150, -300, 95), (2, 0, 22), 80), c1=((150, -300, 95), (2, 0, 22), 80)),
}


def plano(p, t):
    pz = dict(p["pose"])
    if "giro" in p:
        pz["giro"] = p["giro"][0] + (p["giro"][1] - p["giro"][0]) * t
    pose(**pz)
    if "orbita" in p:
        (cx, cy, cz), r, h, a0, a1 = p["orbita"]
        a = math.radians(a0 + (a1 - a0) * t)
        mirar((cx + r * math.cos(a), cy + r * math.sin(a), cz + h), (cx, cy, cz), p["lente"])
    else:
        (l0, m0, f0), (l1, m1, f1) = p["c0"], p["c1"]
        mirar(tuple(Vector(l0).lerp(Vector(l1), t)), tuple(Vector(m0).lerp(Vector(m1), t)), f0 + (f1 - f0) * t)


# animações: ANIM=giro (volta completa em pé) ou montagem (as peças se juntam e o aparelho fica de pé)
for ANIM in [a for a in os.environ.get("ANIM", "").split(",") if a]:
    QUADROS = int(os.environ.get("QUADROS", "150"))
    pasta = os.path.join(SAIDA, f"anim-{ANIM}")
    os.makedirs(pasta, exist_ok=True)

    def suave(t):
        return t * t * (3 - 2 * t)

    for q in range(QUADROS):
        t = q / QUADROS
        if ANIM in PLANOS:
            plano(PLANOS[ANIM], suave(t))
        elif ANIM == "giro":
            pose(em_pe=True, giro=-28 + 360 * t)
            mirar((150, -300, 95), (2, 0, 22), 80)
        else:
            # 0-55%: deitado, explodido -> montado; 55-100%: levanta e gira um pouco
            a = min(1.0, t / 0.55)
            if t < 0.55:
                pose(explodir=1.0 - suave(a), chao=True, giro=-10 * suave(a))
                mirar((215, -260, 160), (8, 6, -6), 58)
            else:
                b = suave((t - 0.55) / 0.45)
                pose(em_pe=True, giro=-10 - 18 * b)
                # a câmera desce junto, para terminar no mesmo enquadramento do hero
                c0, c1 = Vector((215, -260, 160)), Vector((150, -300, 95))
                a0, a1 = Vector((8, 6, -6)), Vector((2, 0, 22))
                mirar(tuple(c0.lerp(c1, b)), tuple(a0.lerp(a1, b)), 58 + 22 * b)
                # levantar: anima a rotação do conjunto de deitado (0) para em pé (90°)
                RAIZ.rotation_euler = (math.pi / 2 * b, 0, math.radians(-10 - 18 * b))
                th = math.pi / 2 * b          # tomba sobre a borda: o canto mais baixo fica no chão
                RAIZ.location = Vector((0, 0, Z_CHAO + EM_PE * math.sin(th) + (-Z_CHAO) * math.cos(th))) * M
        cena.render.filepath = os.path.join(pasta, f"{q:04d}.png")
        bpy.ops.render.render(write_still=True)
    print("ANIM", pasta)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(SAIDA, "ce-pocket-cena.blend"))
