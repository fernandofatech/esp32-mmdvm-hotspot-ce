"""Renders da CE Max: a caixa impressa (STLs de caixa_max.py) com os módulos prontos dentro.

Uso: Blender -b --python cena_max.py -- caixa_dir tela.png saida amostras [vistas]
Coordenadas em mm, as mesmas de caixa_max.py: X para a direita, Y para cima, Z para a frente,
Z = 0 na face de trás da placa da tela.
"""
import math
import os
import random
import sys

import bpy
from mathutils import Vector

argv = sys.argv[sys.argv.index("--") + 1:]
CAIXA_DIR, TELA_IMG, SAIDA = argv[0], argv[1], argv[2]
AMOSTRAS = int(argv[3]) if len(argv) > 3 else 96
VISTAS = argv[4].split(",") if len(argv) > 4 else None
os.makedirs(SAIDA, exist_ok=True)
M = 0.001                                # mm para metros

bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene
cena.render.engine = "CYCLES"
cena.cycles.device = "GPU"
try:
    pref = bpy.context.preferences.addons["cycles"].preferences
    pref.compute_device_type = "METAL"
    pref.get_devices()
    for d in pref.devices:
        d.use = True
except Exception:
    pass
cena.cycles.samples = AMOSTRAS
cena.cycles.use_denoising = True
cena.render.resolution_x, cena.render.resolution_y = 1920, 1280
cena.render.resolution_percentage = int(os.environ.get("RES", 40 if AMOSTRAS <= 24 else 100))
cena.view_settings.view_transform = "AgX"
cena.view_settings.look = "AgX - Medium High Contrast"
cena.view_settings.exposure = -1.6

# medidas de caixa_max.py
INCL = 15.0
XI, YI, PAREDE = 59.0, 41.0, 2.2
XO, YO = XI + PAREDE, YI + PAREDE
TW, TH = 105.4, 68.0
AA_W, AA_H, AA_DX = 83.5, 55.7, 3.0
Z_VIDRO = 5.5
Z_FRENTE = Z_VIDRO + 2.2
Z_TRAS_INT, Z_TRAS = -32.0, -34.2
ESP_W, ESP_H = 64.0, 28.0
ESP_X, ESP_Y = XI - 1.0 - ESP_W / 2, -YI + 3.0 + ESP_H / 2
Z_TRILHO = Z_TRAS_INT + 4.5
MOD_W, MOD_H = 65.0, 30.0
MOD_X, MOD_Y = XI - 3.0 - MOD_W / 2, YI - 3.0 - MOD_H / 2
Z_MODEM = Z_TRAS_INT + 6.0
SMA_X, SMA_Z = MOD_X + 20.0, -14.0


def mat(nome, cor, rug=0.5, met=0.0, emis=None, forca=0.0, img=None, coat=0.0):
    m = bpy.data.materials.new(nome)
    m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = (*cor, 1)
    b.inputs["Roughness"].default_value = rug
    b.inputs["Metallic"].default_value = met
    if coat:
        b.inputs["Coat Weight"].default_value = coat
    if emis:
        b.inputs["Emission Color"].default_value = (*emis, 1)
        b.inputs["Emission Strength"].default_value = forca
    if img:
        t = m.node_tree.nodes.new("ShaderNodeTexImage")
        t.image = bpy.data.images.load(img)
        t.interpolation = "Closest"
        m.node_tree.links.new(t.outputs["Color"], b.inputs["Base Color"])
        m.node_tree.links.new(t.outputs["Color"], b.inputs["Emission Color"])
        b.inputs["Emission Strength"].default_value = forca
        b.inputs["Roughness"].default_value = 0.08
    return m


PETG = mat("petg", (0.045, 0.05, 0.055), 0.42)
PETG_PE = mat("petg_pe", (0.035, 0.04, 0.045), 0.5)
VIDRO = mat("vidro", (0.003, 0.003, 0.004), 0.04, coat=1.0)
TELA = mat("tela", (1, 1, 1), img=TELA_IMG, forca=2.2)
TFT_PCB = mat("tft_pcb", (0.40, 0.025, 0.02), 0.35)
DEVKIT = mat("devkit", (0.015, 0.015, 0.018), 0.35)
HAT = mat("hat", (0.012, 0.09, 0.04), 0.35)
METAL = mat("metal", (0.80, 0.80, 0.82), 0.22, 1.0)
OURO = mat("ouro", (0.95, 0.72, 0.36), 0.2, 1.0)
PRETO = mat("preto", (0.012, 0.012, 0.013), 0.5)
BORRACHA = mat("borracha", (0.02, 0.02, 0.022), 0.75)
CHIP = mat("chip", (0.025, 0.025, 0.027), 0.3)
CERAMICA = mat("ceramica", (0.5, 0.42, 0.3), 0.4)
SILK = mat("silk", (0.92, 0.92, 0.9), 0.6)
FIOS = [mat(f"fio{i}", c, 0.45) for i, c in enumerate([(0.7, 0.04, 0.03), (0.02, 0.02, 0.02), (0.04, 0.12, 0.7),
                                                       (0.8, 0.32, 0.02), (0.04, 0.45, 0.08), (0.4, 0.08, 0.55),
                                                       (0.85, 0.85, 0.85), (0.75, 0.65, 0.05)])]


def grupo(nome, pai=None):
    o = bpy.data.objects.new(nome, None)
    cena.collection.objects.link(o)
    o.parent = pai
    return o


RAIZ = grupo("raiz")
G_FRENTE = grupo("frente", RAIZ)
G_TELA = grupo("tela", RAIZ)
G_MODULOS = grupo("modulos", RAIZ)
G_TRAS = grupo("traseira", RAIZ)
G_PE = grupo("pe", RAIZ)
G_ANT = grupo("antena", RAIZ)


def caixa(nome, tam, centro, m, pai, bevel=0.0):
    bpy.ops.mesh.primitive_cube_add(size=1, location=tuple(c * M for c in centro))
    o = bpy.context.object
    o.name = nome
    o.scale = tuple(t * M for t in tam)
    bpy.ops.object.transform_apply(location=False, scale=True)
    if bevel:
        bv = o.modifiers.new("bv", "BEVEL")
        bv.width = bevel * M
        bv.segments = 3
    o.data.materials.append(m)
    o.parent = pai
    return o


def cilindro(nome, r, h, centro, m, pai, eixo="Z", vert=48, r2=None):
    if r2 is None:
        bpy.ops.mesh.primitive_cylinder_add(vertices=vert, radius=r * M, depth=h * M, location=tuple(c * M for c in centro))
    else:
        bpy.ops.mesh.primitive_cone_add(vertices=vert, radius1=r * M, radius2=r2 * M, depth=h * M,
                                        location=tuple(c * M for c in centro))
    o = bpy.context.object
    o.name = nome
    if eixo == "Y":
        o.rotation_euler = (-math.pi / 2, 0, 0)
    if eixo == "X":
        o.rotation_euler = (0, math.pi / 2, 0)
    bpy.ops.object.shade_smooth()
    o.data.materials.append(m)
    o.parent = pai
    return o


def fio(pontos, m, r=0.55):
    c = bpy.data.curves.new("fio", "CURVE")
    c.dimensions = "3D"
    c.bevel_depth = r * M
    c.bevel_resolution = 3
    s = c.splines.new("BEZIER")
    s.bezier_points.add(len(pontos) - 1)
    for p, xyz in zip(s.bezier_points, pontos):
        p.co = tuple(v * M for v in xyz)
        p.handle_left_type = p.handle_right_type = "AUTO"
    o = bpy.data.objects.new("fio", c)
    o.data.materials.append(m)
    o.parent = G_MODULOS
    cena.collection.objects.link(o)
    return o


def importar(arquivo, nome, m, pai):
    bpy.ops.wm.stl_import(filepath=os.path.join(CAIXA_DIR, arquivo), global_scale=M)
    o = bpy.context.selected_objects[0]
    o.name = nome
    o.data.materials.clear()
    o.data.materials.append(m)
    for p in o.data.polygons:
        p.use_smooth = False
    o.parent = pai
    return o


# ------------------------------------------------------------------ caixa impressa
frente = importar("frente-montada.stl", "frente", PETG, G_FRENTE)
tras = importar("traseira-montada.stl", "traseira", PETG, G_TRAS)
pe = importar("pe-montada.stl", "pe", PETG_PE, G_PE)
for i, (x, y) in enumerate((sx * (XI - 4.5), sy * (YI - 4.5)) for sx in (-1, 1) for sy in (-1, 1)):
    cilindro(f"parafuso{i}", 2.7, 1.2, (x, y, Z_TRAS + 0.9), METAL, G_TRAS, vert=32)
    caixa(f"fenda{i}", (3.2, 0.6, 0.4), (x, y, Z_TRAS + 0.3), PRETO, G_TRAS)

# ------------------------------------------------------------------ tela 4" (módulo pronto)
caixa("tft_pcb", (TW, TH, 1.6), (0, 0, 0.8), TFT_PCB, G_TELA, bevel=0.3)
caixa("tft_moldura", (AA_W + 9.0, AA_H + 6.0, 2.6), (AA_DX, 0, 1.6 + 1.3), METAL, G_TELA, bevel=0.3)
caixa("tft_vidro", (AA_W + 8.0, AA_H + 5.0, 1.2), (AA_DX, 0, Z_VIDRO - 0.6), VIDRO, G_TELA, bevel=0.3)
bpy.ops.mesh.primitive_plane_add(size=1, location=(AA_DX * M, 0, (Z_VIDRO + 0.03) * M))
tela = bpy.context.object
tela.name = "imagem"
tela.scale = (AA_W * M, AA_H * M, 1)
bpy.ops.object.transform_apply(scale=True)
tela.data.materials.append(TELA)
tela.parent = G_TELA
caixa("tft_pinos", (2.5, 35.6, 2.5), (-TW / 2 + 3.0, 0, -1.25), PRETO, G_TELA)
for k in range(14):
    caixa("pino", (0.64, 0.64, 7.0), (-TW / 2 + 3.0, -16.5 + k * 2.54, -4.0), OURO, G_TELA)
caixa("sd_slot", (24.0, 26.0, 2.2), (TW / 2 - 18.0, -8.0, -1.1), METAL, G_TELA, bevel=0.3)
caixa("xpt2046", (5.0, 4.4, 1.0), (-20.0, 14.0, -0.5), CHIP, G_TELA)
# os quatro parafusos M3 que prendem a tela nas colunas da frente
for sx in (-1, 1):
    for sy in (-1, 1):
        cilindro("parafuso_tela", 2.7, 1.2, (sx * (TW / 2 - 3.2), sy * (TH / 2 - 3.2), -0.6), METAL, G_TELA, vert=32)

# ------------------------------------------------------------------ YD-ESP32-S3, de cabeça para baixo nos trilhos
ZE = Z_TRILHO + 0.8                      # meio da placa
caixa("devkit", (ESP_W, ESP_H, 1.6), (ESP_X, ESP_Y, ZE), DEVKIT, G_MODULOS, bevel=0.3)
caixa("wroom", (18.0, 25.5, 0.8), (ESP_X - 16.0, ESP_Y, ZE - 1.2), DEVKIT, G_MODULOS)
caixa("wroom_blind", (15.6, 17.6, 2.4), (ESP_X - 14.0, ESP_Y, ZE - 2.8), METAL, G_MODULOS, bevel=0.15)
for yy in (ESP_Y - 4.4, ESP_Y + 4.4):
    caixa("usbc", (7.4, 9.0, 3.2), (ESP_X + ESP_W / 2 - 3.0, yy, ZE - 2.4), METAL, G_MODULOS, bevel=1.2)
for yf in (ESP_Y - 12.7, ESP_Y + 12.7):
    caixa("barra_pinos", (55.9, 2.5, 2.5), (ESP_X, yf, ZE + 2.05), PRETO, G_MODULOS)
    for k in range(22):
        caixa("pino", (0.64, 0.64, 6.0), (ESP_X - 26.7 + k * 2.54, yf, ZE + 5.5), OURO, G_MODULOS)
for k, nome in enumerate(("led_rgb",)):
    caixa(nome, (5.0, 5.0, 1.6), (ESP_X + 10.0, ESP_Y, ZE - 1.6), SILK, G_MODULOS)

# ------------------------------------------------------------------ modem MMDVM_HS, nos espaçadores
ZM = Z_MODEM + 0.8
caixa("hat", (MOD_W, MOD_H, 1.6), (MOD_X, MOD_Y, ZM), HAT, G_MODULOS, bevel=0.4)
caixa("adf7021", (7.0, 7.0, 0.9), (MOD_X + 12.0, MOD_Y - 4.0, ZM + 1.25), CHIP, G_MODULOS)
caixa("stm32", (7.0, 7.0, 1.4), (MOD_X - 8.0, MOD_Y - 3.0, ZM + 1.5), CHIP, G_MODULOS, bevel=0.1)
caixa("tcxo", (3.2, 2.5, 1.0), (MOD_X + 20.0, MOD_Y + 5.0, ZM + 1.3), METAL, G_MODULOS)
caixa("u_fl", (3.0, 3.0, 1.2), (MOD_X + 28.0, MOD_Y - 10.0, ZM + 1.4), OURO, G_MODULOS)
caixa("hat_barra", (50.8, 5.0, 8.5), (MOD_X, MOD_Y + 11.5, ZM + 5.0), PRETO, G_MODULOS)
for dx in (-29.0, 29.0):
    for dy in (-11.5, 11.5):
        cilindro("parafuso_m25", 2.3, 1.0, (MOD_X + dx, MOD_Y + dy, ZM + 1.3), METAL, G_MODULOS, vert=24)
random.seed(7)
for i in range(46):
    x, y = MOD_X + random.uniform(-29, 29), MOD_Y + random.uniform(-12, 6)
    if abs(x - MOD_X - 12) < 5 and abs(y - MOD_Y + 4) < 5:
        continue
    if abs(x - MOD_X + 8) < 6 and abs(y - MOD_Y + 3) < 6:
        continue
    caixa("passivo", (1.0, 0.5, 0.45), (x, y, ZM + 1.03), CHIP if i % 3 == 0 else CERAMICA, G_MODULOS)

# ------------------------------------------------------------------ antena: cabo U.FL para SMA de painel no topo
cilindro("sma_painel", 3.1, 9.0, (SMA_X, YO + 2.0, SMA_Z), OURO, G_ANT, eixo="Y")
cilindro("sma_porca", 4.6, 2.2, (SMA_X, YO + 1.3, SMA_Z), OURO, G_ANT, eixo="Y", vert=6)
cilindro("sma_porca_in", 4.6, 2.2, (SMA_X, YI - 1.2, SMA_Z), OURO, G_ANT, eixo="Y", vert=6)
cilindro("ant_colar", 4.2, 6.0, (SMA_X, YO + 8.0, SMA_Z), OURO, G_ANT, eixo="Y")
cilindro("ant_base", 5.6, 16.0, (SMA_X, YO + 19.0, SMA_Z), PRETO, G_ANT, eixo="Y")
for k in range(6):
    cilindro("ant_anel", 5.2, 1.0, (SMA_X, YO + 29.0 + k * 2.0, SMA_Z), BORRACHA, G_ANT, eixo="Y")
cilindro("antena", 4.2, 110.0, (SMA_X, YO + 96.0, SMA_Z), BORRACHA, G_ANT, eixo="Y", r2=3.4, vert=40)
bpy.ops.mesh.primitive_uv_sphere_add(radius=3.4 * M, location=(SMA_X * M, (YO + 151.0) * M, SMA_Z * M))
bpy.context.object.data.materials.append(BORRACHA)
bpy.context.object.parent = G_ANT
bpy.ops.object.shade_smooth()
fio([(MOD_X + 28.0, MOD_Y - 10.0, ZM + 2.0), (MOD_X + 34.0, MOD_Y - 4.0, ZM + 6.0),
     (SMA_X + 4.0, YI - 10.0, SMA_Z - 2.0), (SMA_X, YI - 2.0, SMA_Z)], PRETO, r=0.7)

# ------------------------------------------------------------------ jumpers (SPI da tela, toque, UART do modem)
random.seed(3)
for k in range(13):
    yt = -16.5 + k * 2.54
    xe = ESP_X - 26.7 + (k + 3) * 2.54
    ye = ESP_Y + 12.7
    fio([(xe, ye, ZE + 8.5), (xe - 6.0, ye + 6.0, -14.0 + random.uniform(-2, 2)),
         (-TW / 2 + 3.0 + 3.0, yt, -10.5), (-TW / 2 + 3.0, yt, -7.5)], FIOS[k % len(FIOS)], r=0.55)
for k in range(5):                       # UART, BOOT0, RESET, 5 V, GND até a barra do modem
    xm = MOD_X - 20.0 + k * 2.54
    xe = ESP_X + 8.0 + k * 2.54
    fio([(xe, ESP_Y + 12.7, ZE + 8.5), (xe, ESP_Y + 20.0, -16.0), (xm, MOD_Y + 6.0, -14.0),
         (xm, MOD_Y + 11.5, ZM + 9.5)], FIOS[(k + 4) % len(FIOS)], r=0.55)

# ------------------------------------------------------------------ mundo, chão, luzes
mundo = bpy.data.worlds.new("w")
cena.world = mundo
mundo.use_nodes = True
mundo.node_tree.nodes["Background"].inputs[0].default_value = (0.85, 0.87, 0.9, 1)
mundo.node_tree.nodes["Background"].inputs[1].default_value = 0.3
bpy.ops.mesh.primitive_plane_add(size=40.0, location=(0, 0, 0))
CHAO = bpy.context.object
CHAO.data.materials.append(mat("chao", (0.72, 0.73, 0.75), 0.6))
for nome, loc, en, tam in (("chave", (-0.35, -0.45, 0.5), 22, 0.35), ("cheia", (0.45, -0.25, 0.25), 8, 0.5),
                           ("recorte", (0.1, 0.45, 0.45), 14, 0.3)):
    luz = bpy.data.lights.new(nome, "AREA")
    luz.energy = en
    luz.size = tam
    o = bpy.data.objects.new(nome, luz)
    o.location = loc
    cena.collection.objects.link(o)
    o.rotation_euler = (Vector((0, 0, 0.07)) - Vector(loc)).to_track_quat("-Z", "Y").to_euler()

cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam"))
cena.collection.objects.link(cam)
cena.camera = cam
cam.data.lens = 85
cam.data.dof.use_dof = True
cam.data.dof.aperture_fstop = 8.0


def mirar(loc_mm, alvo_mm, lente=85):
    cam.location = Vector(loc_mm) * M
    cam.data.lens = lente
    alvo = Vector(alvo_mm) * M
    cam.rotation_euler = (alvo - cam.location).to_track_quat("-Z", "Y").to_euler()
    cam.data.dof.focus_distance = (alvo - cam.location).length


def apoiar():
    bpy.context.view_layer.update()
    zmin = min((o.matrix_world @ Vector(c)).z for o in bpy.data.objects
               if o.type in ("MESH", "CURVE") and o != CHAO and not o.hide_render for c in o.bound_box)
    RAIZ.location.z -= zmin


def pose(em_pe=True, explodir=0.0, sem_tras=False, sem_pe=False, virar=False):
    RAIZ.location = (0, 0, 0)
    RAIZ.rotation_mode = "XYZ"
    RAIZ.rotation_euler = (math.radians(90 - INCL), 0, 0) if em_pe else (0, 0, 0)
    if virar:
        RAIZ.rotation_mode = "YXZ"
        RAIZ.rotation_euler = (math.radians(90 - INCL - 10), math.pi, 0)
    for g, dz in ((G_FRENTE, 120), (G_TELA, 72), (G_MODULOS, 22), (G_TRAS, -25), (G_PE, -80)):
        g.location = (0, 0, dz * explodir * M)
    G_ANT.location = (0, 40 * explodir * M, 0)
    for o in G_TRAS.children:
        o.hide_render = sem_tras
    for o in G_PE.children:
        o.hide_render = sem_pe
    apoiar()


ROTEIRO = {
    "hero": dict(pose=dict(), cam=((-230, -470, 190), (8, 0, 92), 70)),
    "frente": dict(pose=dict(), cam=((0, -430, 95), (0, 0, 72), 85)),
    "lado": dict(pose=dict(), cam=((-420, -170, 120), (0, 0, 70), 85)),
    "tras": dict(pose=dict(), cam=((230, 360, 170), (0, 0, 70), 70)),
    "dentro": dict(pose=dict(sem_tras=True, sem_pe=True), cam=((150, 400, 210), (0, 0, 60), 70)),
    "explodida": dict(pose=dict(em_pe=False, explodir=1.0, sem_pe=True), cam=((-380, -420, 330), (0, 0, 75), 60)),
}

for nome, r in ROTEIRO.items():
    if VISTAS and nome not in VISTAS:
        continue
    pose(**r["pose"])
    mirar(*r["cam"])
    cena.render.filepath = os.path.join(SAIDA, f"{nome}.png")
    bpy.ops.render.render(write_still=True)
    print("VISTA", nome)
