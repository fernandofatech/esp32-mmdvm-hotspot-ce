"""Cena da CE Lite montada (DevKit, modem MMDVM_HS com antena, tela SPI 1,9" e knob), para o Blender 5.

Uso: Blender -b --python cena_lite.py -- ce-lite.glb tela.png saida_dir amostras [vistas...]
Vistas: hero, frente, verso, explodida, lateral. Coordenadas em mm (convertidas para m).
A placa chega do KiCad centrada (export com --user-origin 149x137mm): x -49..49, y -37..37, frente +z.
As medidas dos módulos são as do gerar_lite.py (mesma origem no canto superior esquerdo da placa).
"""
import math
import os
import sys

import bmesh
import bpy
from mathutils import Euler, Vector

args = sys.argv[sys.argv.index("--") + 1:]
GLB, TELA_PNG, SAIDA, AMOSTRAS = args[0], args[1], args[2], int(args[3])
VISTAS = args[4:] or ["hero", "frente", "verso", "explodida", "lateral"]
M = 0.001
bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene


def P(kx, ky):
    """coordenada da placa no KiCad (mm, origem no canto) -> cena (mm)"""
    return (kx - 49.0, 37.0 - ky)


def mat(nome, cor, rug=0.5, metal=0.0, trans=0.0, ior=1.45, emis=None, emis_f=0.0, coat=0.0, aniso=0.0):
    m = bpy.data.materials.new(nome)
    m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    vals = {"Base Color": (*cor, 1.0), "Roughness": rug, "Metallic": metal, "Transmission Weight": trans,
            "IOR": ior, "Coat Weight": coat, "Anisotropic": aniso}
    if emis:
        vals["Emission Color"] = (*emis, 1.0)
        vals["Emission Strength"] = emis_f
    for k, v in vals.items():
        if k in b.inputs:
            b.inputs[k].default_value = v
    return m


PCB_PRETA = mat("pcb_preta", (0.025, 0.028, 0.03), rug=0.35, coat=0.4)
PCB_VERDE = mat("pcb_verde", (0.012, 0.09, 0.04), rug=0.35, coat=0.4)
PCB_AZUL = mat("pcb_azul", (0.02, 0.06, 0.22), rug=0.35, coat=0.4)
BLINDAGEM = mat("blindagem", (0.78, 0.78, 0.80), rug=0.25, metal=1.0, aniso=0.4)
NIQUEL = mat("niquel", (0.86, 0.84, 0.80), rug=0.15, metal=1.0)
OURO = mat("ouro", (0.95, 0.72, 0.32), rug=0.22, metal=1.0)
CHIP = mat("chip", (0.03, 0.03, 0.035), rug=0.45)
ALU_KNOB = mat("aluminio_knob", (0.10, 0.11, 0.12), rug=0.28, metal=1.0, aniso=0.7)
BORRACHA = mat("borracha", (0.025, 0.025, 0.028), rug=0.55, coat=0.15)
PLASTICO_PRETO = mat("plastico_preto", (0.03, 0.03, 0.035), rug=0.35)
BRANCO = mat("branco", (0.92, 0.92, 0.92), rug=0.4)
TACTIL = mat("tactil", (0.12, 0.12, 0.13), rug=0.5)
VIDRO_TELA = mat("vidro_tela", (0.02, 0.02, 0.025), rug=0.03, coat=1.0)
MOLDURA = mat("moldura", (0.01, 0.01, 0.012), rug=0.4)
LED_VERM = mat("led_verm", (1.0, 0.1, 0.05), rug=0.3, emis=(1.0, 0.08, 0.03), emis_f=40.0)
LED_VERDE = mat("led_verde", (0.1, 1.0, 0.2), rug=0.3, emis=(0.1, 1.0, 0.15), emis_f=40.0)
LED_AZUL = mat("led_azul", (0.1, 0.3, 1.0), rug=0.3, emis=(0.1, 0.3, 1.0), emis_f=30.0)
LED_APAG = mat("led_apagado", (0.6, 0.6, 0.55), rug=0.3, trans=0.4)
CHAO = mat("chao", (0.86, 0.87, 0.89), rug=0.42)


def tela_mat():
    m = bpy.data.materials.new("tela")
    m.use_nodes = True
    nt = m.node_tree
    for n in list(nt.nodes):
        nt.nodes.remove(n)
    out = nt.nodes.new("ShaderNodeOutputMaterial")
    em = nt.nodes.new("ShaderNodeEmission")
    tx = nt.nodes.new("ShaderNodeTexImage")
    tx.image = bpy.data.images.load(os.path.abspath(TELA_PNG))
    tx.interpolation = "Closest"
    em.inputs["Strength"].default_value = 3.2
    nt.links.new(tx.outputs["Color"], em.inputs["Color"])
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


def novo(nome, bm, material, pai=None, liso=True):
    me = bpy.data.meshes.new(nome)
    bm.to_mesh(me)
    bm.free()
    o = bpy.data.objects.new(nome, me)
    cena.collection.objects.link(o)
    if material:
        o.data.materials.append(material)
    if pai:
        o.parent = pai
    o.data.polygons.foreach_set("use_smooth", [liso] * len(o.data.polygons))
    return o


def aplicar(o):
    bpy.context.view_layer.objects.active = o
    for md in list(o.modifiers):
        bpy.ops.object.modifier_apply(modifier=md.name)


def caixa(nome, tam, centro, material, pai=None, chanfro=0.0, seg=4):
    bm = bmesh.new()
    bmesh.ops.create_cube(bm, size=1.0)
    for v in bm.verts:
        v.co = Vector((v.co.x * tam[0], v.co.y * tam[1], v.co.z * tam[2])) * M + Vector(centro) * M
    o = novo(nome, bm, material, pai, liso=False)
    if chanfro:
        md = o.modifiers.new("chanfro", "BEVEL")
        md.width = chanfro * M
        md.segments = seg
        md.limit_method = "ANGLE"
        aplicar(o)
    return o


def cilindro(nome, r, h, centro, material, pai=None, eixo="z", lados=64, r2=None):
    bm = bmesh.new()
    bmesh.ops.create_cone(bm, cap_ends=True, segments=lados, radius1=r * M, radius2=(r2 if r2 is not None else r) * M,
                          depth=h * M)
    rot = {"z": Euler((0, 0, 0)), "x": Euler((0, math.pi / 2, 0)), "y": Euler((math.pi / 2, 0, 0))}[eixo]
    bmesh.ops.rotate(bm, verts=bm.verts, cent=(0, 0, 0), matrix=rot.to_matrix())
    bmesh.ops.translate(bm, verts=bm.verts, vec=Vector(centro) * M)
    return novo(nome, bm, material, pai)


def vazio(nome, pai=None, loc=(0, 0, 0)):
    o = bpy.data.objects.new(nome, None)
    cena.collection.objects.link(o)
    o.location = Vector(loc) * M
    if pai:
        o.parent = pai
    return o


def rotulo(texto, centro, tam, material, pai, rot=0.0):
    bpy.ops.object.text_add(location=Vector(centro) * M, rotation=(0, 0, rot))
    t = bpy.context.object
    t.data.body = texto
    t.data.align_x = "CENTER"
    t.data.align_y = "CENTER"
    t.data.size = tam * M
    t.data.extrude = 0.01 * M
    t.data.materials.append(material)
    t.parent = pai
    return t


RAIZ = vazio("conjunto")
G_PLACA = vazio("g_placa", RAIZ)
G_DEVKIT = vazio("g_devkit", RAIZ)
G_TELA = vazio("g_tela", RAIZ)
G_MODEM = vazio("g_modem", RAIZ)

bpy.ops.import_scene.gltf(filepath=GLB)
for o in list(bpy.context.selected_objects):
    if o.parent is None:
        o.parent = G_PLACA

# a máscara verde do KiCad sai clara (o cobre transparece): mesmo verde escuro do hat, sem transparência
for m in list(bpy.data.materials):
    b = m.node_tree.nodes.get("Principled BSDF") if m.use_nodes else None
    if not b or b.inputs["Base Color"].is_linked:
        continue
    r, g, b_, _ = b.inputs["Base Color"].default_value
    if g > r * 1.5 and g > b_ and b.inputs["Alpha"].default_value < 0.95:
        print("MASCARA", m.name)
        b.inputs["Base Color"].default_value = (0.012, 0.09, 0.04, 1.0)
        b.inputs["Alpha"].default_value = 1.0
        b.inputs["Roughness"].default_value = 0.3
        if "Coat Weight" in b.inputs:
            b.inputs["Coat Weight"].default_value = 0.5

Z_TOPO = 1.6
Z_SOQ = Z_TOPO + 8.5                    # módulos em soquete fêmea de 8,5 mm

# ---------------------------------------------------------------- DevKit (USB para baixo, antena em cima)
DX = 3.0 + 22.86 / 2                    # centro entre as fileiras
DY0, DY1 = 10.5, 76.0                   # topo (antena) e ponta do USB (passa da borda de baixo, 74)
dx, _ = P(DX, 0)
_, dyc = P(0, (DY0 + DY1) / 2)
caixa("devkit_pcb", (25.4, DY1 - DY0, 1.6), (dx, dyc, Z_SOQ + 0.8), PCB_PRETA, G_DEVKIT, chanfro=0.3)
zt = Z_SOQ + 1.6
# módulo WROOM: base, antena impressa e blindagem
_, my = P(0, DY0 + 12.75)
caixa("wroom_base", (18.0, 25.5, 0.8), (dx, my, zt + 0.4), PCB_AZUL, G_DEVKIT, chanfro=0.15)
_, sy = P(0, DY0 + 16.0)
caixa("wroom_blindagem", (16.6, 17.6, 2.4), (dx, sy, zt + 0.8 + 1.2), BLINDAGEM, G_DEVKIT, chanfro=0.25)
rotulo("ESP32-S3-WROOM-1\nN16R8", (dx, sy, zt + 0.8 + 2.42), 1.6, CHIP, G_DEVKIT)
_, ay = P(0, DY0 + 3.2)
for k in range(5):
    caixa(f"antena_trilha_{k}", (12.0 - 2.0 * (k % 2), 0.4, 0.05), (dx, ay + 2.4 - k * 1.2, zt + 0.82), OURO, G_DEVKIT)
# dois USB-C na ponta de baixo, botões BOOT e RST, LED RGB
for k, ux in enumerate((-6.5, 6.5)):
    _, uy = P(0, DY1 - 3.6)
    caixa(f"usb_{k}", (8.9, 7.3, 3.2), (dx + ux, uy, zt + 1.6), NIQUEL, G_DEVKIT, chanfro=1.2, seg=6)
for k, bx in enumerate((-9.5, 9.5)):
    _, by = P(0, DY1 - 12.0)
    caixa(f"botao_{k}", (3.6, 3.0, 1.3), (dx + bx, by, zt + 0.65), NIQUEL, G_DEVKIT, chanfro=0.2)
    cilindro(f"botao_haste_{k}", 0.9, 0.6, (dx + bx, by, zt + 1.6), PLASTICO_PRETO, G_DEVKIT)
_, ly = P(0, DY1 - 16.5)
caixa("devkit_led", (1.6, 1.6, 0.6), (dx + 6.0, ly, zt + 0.3), LED_AZUL, G_DEVKIT)
caixa("devkit_ldo", (3.0, 2.0, 1.1), (dx - 4.0, ly, zt + 0.55), CHIP, G_DEVKIT)
caixa("devkit_uart", (4.0, 4.0, 0.9), (dx, P(0, DY1 - 18.0)[1], zt + 0.45), CHIP, G_DEVKIT)
rotulo("ESP32-S3-DevKitC-1", (dx, P(0, DY1 - 26.0)[1], zt + 0.02), 1.7, BRANCO, G_DEVKIT)

# ---------------------------------------------------------------- tela SPI 1,9" (módulo deitado, pinos à esquerda)
TX0, TY0 = 32.0, 41.1
TW, TH = 52.3, 25.8
tcx, tcy = P(TX0 - 1.8 + TW / 2, TY0 - 4.0 + TH / 2)
caixa("tela_pcb", (TW, TH, 1.6), (tcx, tcy, Z_SOQ + 0.8), PCB_AZUL, G_TELA, chanfro=0.3)
zt = Z_SOQ + 1.6
PW, PH = 48.0, 25.0                      # corpo do painel, à direita da barra de pinos
pcx = tcx + (TW - PW) / 2 - 0.3
caixa("tela_corpo", (PW, PH - 0.6, 1.3), (pcx, tcy, zt + 0.65), MOLDURA, G_TELA, chanfro=0.3)
caixa("tela_vidro", (PW - 0.3, PH - 0.9, 0.25), (pcx, tcy, zt + 1.3 + 0.125), VIDRO_TELA, G_TELA, chanfro=0.12)
bm = bmesh.new()
bm.loops.layers.uv.new("UVMap")
bmesh.ops.create_grid(bm, x_segments=1, y_segments=1, size=0.5, calc_uvs=True)
AW, AH = 42.72, 22.70
for v in bm.verts:
    v.co = Vector((v.co.x * AW + pcx + 1.2, v.co.y * AH + tcy, zt + 1.3 + 0.25 + 0.08)) * M
novo("tela_imagem", bm, tela_mat(), G_TELA)
for i, nome in enumerate(("GND", "VCC", "SCL", "SDA", "RES", "DC", "CS", "BLK")):
    px, py = P(TX0, TY0 + 2.54 * i)
    cilindro(f"tela_solda_{i}", 0.75, 0.3, (px, py, zt + 0.15), NIQUEL, G_TELA, lados=24)

# ---------------------------------------------------------------- modem MMDVM_HS (formato Pi Zero, girado 180°)
MX, MY = 32.0, 1.5
mcx, mcy = P(MX + 32.5, MY + 15.0)
Z_HAT = Z_TOPO + 2.5 + 8.5              # barra macho na placa + soquete fêmea do hat
caixa("modem_pcb", (65.0, 30.0, 1.6), (mcx, mcy, Z_HAT + 0.8), PCB_VERDE, G_MODEM, chanfro=1.5, seg=6)
# furos de fixação (anéis dourados)
for hx, hy in ((3.5, 3.5), (61.5, 3.5), (3.5, 26.5), (61.5, 26.5)):
    x, y = P(MX + 65.0 - hx, MY + hy)
    cilindro(f"modem_furo_{hx}_{hy}", 2.8, 1.62, (x, y, Z_HAT + 0.8), OURO, G_MODEM, lados=32)
_, sy = P(0, MY + 27.77 - 1.27)
sx, _ = P(MX + 65.0 - 8.37 - 2.54 * 9.5, 0)
caixa("modem_soquete", (50.8, 5.08, 8.5), (sx, sy, Z_HAT - 4.25), PLASTICO_PRETO, G_MODEM, chanfro=0.2)
zt = Z_HAT + 1.6


def no_hat(x, y):
    return P(MX + 65.0 - x, MY + y)


ax, ay = no_hat(30.0, 12.0)
caixa("adf7021", (7.0, 7.0, 0.9), (ax, ay, zt + 0.45), CHIP, G_MODEM, chanfro=0.1)
rotulo("ADF7021", (ax, ay, zt + 0.92), 1.1, BRANCO, G_MODEM)
bx, by = no_hat(45.0, 12.0)
caixa("stm32", (7.0, 7.0, 1.4), (bx, by, zt + 0.7), CHIP, G_MODEM, chanfro=0.1)
for lado in range(4):
    for k in range(12):
        off = -2.75 + k * 0.5
        if lado < 2:
            caixa(f"stm_pino_{lado}_{k}", (0.22, 1.0, 0.15), (bx + off, by + (4.0 if lado else -4.0), zt + 0.1), NIQUEL, G_MODEM)
        else:
            caixa(f"stm_pino_{lado}_{k}", (1.0, 0.22, 0.15), (bx + (4.0 if lado == 3 else -4.0), by + off, zt + 0.1), NIQUEL, G_MODEM)
rotulo("STM32", (bx, by, zt + 1.42), 1.2, BRANCO, G_MODEM)
tx_, ty_ = no_hat(22.0, 18.0)
caixa("tcxo", (3.2, 2.5, 1.0), (tx_, ty_, zt + 0.5), BLINDAGEM, G_MODEM, chanfro=0.15)
rx_, ry_ = no_hat(52.0, 20.0)
caixa("regulador", (3.0, 1.7, 1.1), (rx_, ry_, zt + 0.55), CHIP, G_MODEM)
for k in range(14):                                     # passivos espalhados
    px, py = no_hat(18.0 + (k % 7) * 4.6, 6.0 + (k // 7) * 15.5)
    caixa(f"passivo_{k}", (1.0, 0.5, 0.45), (px, py, zt + 0.22), mat(f"pass{k}", (0.55, 0.45, 0.32), rug=0.5) if k % 3 else CHIP, G_MODEM)
for k, mled in enumerate((LED_VERDE, LED_VERM, LED_APAG, LED_VERDE)):  # PTT, COS, SVC, PWR
    lx, ly = no_hat(54.0 + k * 2.6, 7.0)
    caixa(f"modem_led_{k}", (1.6, 0.8, 0.6), (lx, ly, zt + 0.3), mled, G_MODEM)
rotulo("MMDVM_HS_Hat", no_hat(36.0, 23.0) + (zt + 0.02,), 2.2, BRANCO, G_MODEM)

# SMA vertical (rosca de 8 mm) + antena UHF borrachuda. A antena é montada num pivô com o eixo em +z
# local: sem caixa ela fica na rosca, em pé; com caixa (CAIXA=1) vai num adaptador SMA de 90 graus e
# sobe paralela à placa.
SX, SY = no_hat(11.04, 4.49)
caixa("sma_base", (6.35, 6.35, 1.6), (SX, SY, zt + 0.8), OURO, G_MODEM, chanfro=0.2)
cilindro("sma_rosca", 3.2, 8.0, (SX, SY, zt + 1.6 + 4.0), OURO, G_MODEM)
Z_ROSCA = zt + 1.6 + 8.0
COM_CAIXA = os.environ.get("CAIXA", "") not in ("", "0")
if COM_CAIXA:
    # adaptador 90 graus: porca na rosca, corpo, cotovelo e saída para cima (+y)
    cilindro("ad_porca", 4.6, 6.0, (SX, SY, Z_ROSCA - 3.0), NIQUEL, G_MODEM, lados=6)
    EZ = Z_ROSCA + 5.0
    cilindro("ad_corpo", 3.6, 5.5, (SX, SY, Z_ROSCA + 2.2), OURO, G_MODEM)
    caixa("ad_cotovelo", (7.6, 7.6, 7.6), (SX, SY, EZ), OURO, G_MODEM, chanfro=1.8)
    cilindro("ad_saida", 3.6, 6.0, (SX, SY + 6.0, EZ), OURO, G_MODEM, eixo="y")
    ANT = vazio("ant_pivo", G_MODEM, (SX, SY + 9.0, EZ))
    ANT.rotation_euler = (-math.pi / 2, 0, 0)
else:
    ANT = vazio("ant_pivo", G_MODEM, (SX, SY, Z_ROSCA - 6.0))
cilindro("ant_colar", 4.0, 6.0, (0, 0, 3.0), PLASTICO_PRETO, ANT)
cilindro("ant_base", 4.6, 8.0, (0, 0, 10.0), BORRACHA, ANT)
for k in range(5):
    cilindro(f"ant_nervura_{k}", 5.0, 1.2, (0, 0, 15.5 + 2.0 * k), BORRACHA, ANT, lados=48, r2=4.6)
cilindro("ant_corpo", 4.5, 90.0, (0, 0, 70.0), BORRACHA, ANT, r2=3.3)
bm = bmesh.new()
bmesh.ops.create_uvsphere(bm, u_segments=32, v_segments=16, radius=3.3 * M)
bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((0, 0, 115.0)) * M)
novo("ant_ponta", bm, BORRACHA, ANT)
cilindro("ant_faixa", 4.58, 1.2, (0, 0, 30.0), mat("faixa", (0.95, 0.45, 0.05), rug=0.4), ANT, r2=4.55)

# ---------------------------------------------------------------- botão do knob (EC11 em 88,5 / 47)
EX, EY = P(90.0, 47.0)
# encoder EC11 em pé na placa: corpo metálico, bucha roscada e eixo até dentro da capa
caixa("ec11_corpo", (12.0, 13.2, 6.5), (EX, EY, Z_TOPO + 3.25), BLINDAGEM, G_PLACA, chanfro=0.4)
caixa("ec11_base", (12.4, 13.6, 0.8), (EX, EY, Z_TOPO + 0.4), PLASTICO_PRETO, G_PLACA, chanfro=0.2)
cilindro("ec11_bucha", 3.5, 5.0, (EX, EY, Z_TOPO + 6.5 + 2.5), NIQUEL, G_PLACA)
cilindro("ec11_porca", 5.0, 1.6, (EX, EY, Z_TOPO + 6.5 + 0.8), NIQUEL, G_PLACA, lados=6)
cilindro("ec11_eixo", 3.0, 9.0, (EX, EY, Z_TOPO + 6.5 + 5.0 + 4.5), NIQUEL, G_PLACA)
bm = bmesh.new()
N, R1, R2, H0, H1 = 90, 7.2, 6.85, 10.5, 25.0
aneis = []
for z in (H0, H0 + 0.6, H1 - 1.6, H1 - 0.6):
    anel = []
    for i in range(N):
        a = 2 * math.pi * i / N
        r = (R1 if i % 2 == 0 else R2) if H0 + 0.5 < z < H1 - 0.5 else R2 - 0.25 if z in (H0, H1 - 0.6) else R2
        anel.append(bm.verts.new((EX * M + r * M * math.cos(a), EY * M + r * M * math.sin(a), z * M)))
    aneis.append(anel)
topo = [bm.verts.new((EX * M + 5.6 * M * math.cos(2 * math.pi * i / N), EY * M + 5.6 * M * math.sin(2 * math.pi * i / N),
                      (H1 - 0.1) * M)) for i in range(N)]
aneis.append(topo)
for k in range(len(aneis) - 1):
    for i in range(N):
        j = (i + 1) % N
        bm.faces.new((aneis[k][i], aneis[k][j], aneis[k + 1][j], aneis[k + 1][i]))
bm.faces.new(list(reversed(aneis[0])))
bm.faces.new(aneis[-1])
novo("knob", bm, ALU_KNOB, G_PLACA)
caixa("knob_marca", (0.7, 3.2, 0.12), (EX, EY + 3.6, H1), BRANCO, G_PLACA)
# LED de status aceso (o modelo do KiCad é vermelho; uma tampa emissiva por cima)
lx, ly = P(86.0, 70.0)
bm = bmesh.new()
bmesh.ops.create_uvsphere(bm, u_segments=24, v_segments=12, radius=1.55 * M)
bmesh.ops.translate(bm, verts=bm.verts, vec=Vector((lx, ly, 16.9 if COM_CAIXA else Z_TOPO + 4.4)) * M)
novo("led_status", bm, LED_VERM, G_PLACA)

# ---------------------------------------------------------------- caixa impressa (CAIXA=1)
G_FRENTE = vazio("g_frente", RAIZ)
G_FUNDO = vazio("g_fundo", RAIZ)
G_PE = vazio("g_pe", RAIZ)
if COM_CAIXA:
    PETG = mat("petg", (0.045, 0.05, 0.055), rug=0.55, coat=0.1)
    DIR_CAIXA = os.environ.get("CAIXA_DIR", "caixa")
    for nome, grupo, m in (("frente", G_FRENTE, PETG), ("botao", G_FRENTE, PLASTICO_PRETO),
                           ("fundo", G_FUNDO, PETG), ("pe", G_PE, PETG)):
        bpy.ops.wm.stl_import(filepath=os.path.join(DIR_CAIXA, f"{nome}-montada.stl"), global_scale=M)
        o = bpy.context.selected_objects[0]
        o.name = f"caixa_{nome}"
        o.data.materials.append(m)
        o.parent = grupo
        o.data.polygons.foreach_set("use_smooth", [False] * len(o.data.polygons))

# ---------------------------------------------------------------- luz, chão, render
chao_bm = bmesh.new()
bmesh.ops.create_grid(chao_bm, x_segments=1, y_segments=1, size=40.0)
bmesh.ops.translate(chao_bm, verts=chao_bm.verts, vec=Vector((0, 0, -3.5 * M)))
CHAO_OBJ = novo("chao", chao_bm, CHAO)
# pezinhos nos furos M3 (a placa não encosta na mesa)
for kx, ky in ((3.5, 3.5), (94.5, 70.5), (31.8, 70.5), (94.5, 3.5)):
    x, y = P(kx, ky)
    cilindro(f"pe_{kx}", 2.8, 3.5, (x, y, -1.75), mat(f"pe{kx}", (0.85, 0.85, 0.85), rug=0.5, trans=0.5), G_PLACA)

mundo = bpy.data.worlds.new("estudio")
cena.world = mundo
mundo.use_nodes = True
bg = mundo.node_tree.nodes["Background"]
bg.inputs["Color"].default_value = (0.92, 0.93, 0.95, 1.0)
bg.inputs["Strength"].default_value = 0.3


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


luz("chave", (-0.4, -0.3, 0.6), (0, 0, 0), 150, 0.5, (1.0, 0.97, 0.93))
luz("preench", (0.5, -0.4, 0.3), (0, 0, 0), 45, 0.7, (0.9, 0.95, 1.0))
luz("contra", (0.1, 0.55, 0.4), (0, 0, 0), 85, 0.35)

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
cena.cycles.max_bounces = 12
cena.render.resolution_x, cena.render.resolution_y = 1920, 1280
if os.environ.get("ANIM"):
    cena.render.resolution_y = 1080              # 16:9 para o vídeo
cena.render.resolution_percentage = int(os.environ.get("RES", 40 if AMOSTRAS <= 24 else 100))
cena.view_settings.look = "AgX - Medium High Contrast"
cena.view_settings.exposure = -2.0

cam_d = bpy.data.cameras.new("cam")
cam = bpy.data.objects.new("cam", cam_d)
cena.collection.objects.link(cam)
cena.camera = cam
cam_d.clip_start = 0.005
cam_d.dof.use_dof = True
cam_d.dof.aperture_fstop = 9.0


def mirar(loc, alvo, lente, foco=None):
    cam.location = Vector(loc) * M
    cam.rotation_euler = ((Vector(alvo) - Vector(loc)) * M).to_track_quat("-Z", "Y").to_euler()
    cam_d.lens = lente
    cam_d.dof.focus_distance = ((Vector(foco or alvo) - Vector(loc)) * M).length


def pose(explodir=0.0, virar=False, chao=True, antena=True, em_pe=False):
    G_FRENTE.location = Vector((0, 0, 45.0 * explodir if em_pe else 0)) * M
    G_PE.location = Vector((0, -40.0 * explodir if em_pe else 0, 0)) * M
    for ob in bpy.data.objects:
        if ob.name.startswith(("ant_", "sma_porca", "sma_rosca")):
            ob.hide_render = not antena
    G_DEVKIT.location = Vector((0, 0, 26.0 * explodir)) * M
    G_TELA.location = Vector((0, 0, 34.0 * explodir)) * M
    G_MODEM.location = Vector((0, 0, 30.0 * explodir)) * M
    RAIZ.rotation_euler = (math.radians(75), 0, 0) if em_pe else (0, math.pi, 0) if virar else (0, 0, 0)
    RAIZ.location = (0, 0, 0)
    CHAO_OBJ.hide_render = not chao
    CHAO_OBJ.location.z = 0
    for ob in bpy.data.objects:
        if ob.name.startswith("pe_"):
            ob.hide_render = not chao or em_pe
    if em_pe:
        # apoia o pé na mesa (z = 0 do mundo; o chão desce para lá)
        bpy.context.view_layer.update()
        pe_obj = bpy.data.objects["caixa_pe"]
        zmin = min((pe_obj.matrix_world @ v.co).z for v in pe_obj.data.vertices)
        RAIZ.location = (0, 0, -zmin)
        CHAO_OBJ.location.z = 3.5 * M


ROTEIRO = {
    "hero": dict(pose=dict(), cam=((150, -205, 150), (0, 0, 14), 50), foco=(0, -8, 12)),
    "frente": dict(pose=dict(), cam=((0, -20, 300), (0, 0, 0), 50)),
    "lateral": dict(pose=dict(), cam=((-30, -250, 45), (0, 0, 28), 60)),
    "verso": dict(pose=dict(chao=False, antena=False), cam=((-95, -150, -210), (0, 0, 0), 50)),
    "explodida": dict(pose=dict(explodir=1.0, chao=False), cam=((175, -215, 165), (0, 0, 22), 46)),
    # com a caixa (CAIXA=1), em pé na mesa
    "caixa-hero": dict(pose=dict(em_pe=True), cam=((230, -360, 170), (8, 0, 72), 55), foco=(10, -30, 55)),
    "caixa-frente": dict(pose=dict(em_pe=True), cam=((0, -430, 90), (0, 0, 80), 50)),
    "caixa-lado": dict(pose=dict(em_pe=True), cam=((-420, -90, 80), (0, 0, 62), 55)),
    "caixa-tras": dict(pose=dict(em_pe=True), cam=((-210, 340, 150), (0, 0, 60), 55)),
    "caixa-explodida": dict(pose=dict(em_pe=True, explodir=1.0), cam=((300, -360, 200), (0, -10, 70), 45)),
}
os.makedirs(SAIDA, exist_ok=True)


def suave(t):
    return t * t * (3 - 2 * t)


def animar(nome, quadros):
    """tomadas para o vídeo: giro (com CAIXA=1), montagem e voo (sem caixa)"""
    d = os.path.join(SAIDA, f"anim-{nome}")
    os.makedirs(d, exist_ok=True)
    for k in range(quadros):
        t = k / (quadros - 1)
        f = os.path.join(d, f"{k:04d}.png")
        if os.path.exists(f):
            continue
        if nome == "giro":
            pose(em_pe=True)
            RAIZ.rotation_euler = (math.radians(75), 0, 0)
            bpy.context.view_layer.update()
            a = math.radians(-35 + 360 * t)
            r = 430
            mirar((r * math.sin(a), -r * math.cos(a), 150), (0, 0, 75), 55)
        elif nome == "montagem":
            pose(explodir=1.0 - suave(min(1.0, t * 1.25)), chao=True)
            a = math.radians(30 - 25 * t)
            mirar((330 * math.sin(a), -330 * math.cos(a), 210 - 40 * t), (0, 0, 15), 50)
        elif nome == "voo":
            pose()
            x = -60 + 120 * suave(t)
            mirar((x, -150, 120), (x * 0.6, 8, 10), 45, foco=(x * 0.6, 0, 12))
        cena.render.filepath = f
        bpy.ops.render.render(write_still=True)
    print("ANIM", nome, quadros)


if os.environ.get("ANIM"):
    for nome in os.environ["ANIM"].split(","):
        animar(nome, int(os.environ.get("QUADROS", "150")))
    VISTAS = []
for v in VISTAS:
    r = ROTEIRO[v]
    pose(**r["pose"])
    mirar(*r["cam"], foco=r.get("foco"))
    cena.render.filepath = os.path.join(SAIDA, f"ce-lite-{v}.png")
    bpy.ops.render.render(write_still=True)
    print("RENDER", cena.render.filepath)
bpy.ops.wm.save_as_mainfile(filepath=os.path.join(SAIDA, "ce-lite-cena.blend"))
