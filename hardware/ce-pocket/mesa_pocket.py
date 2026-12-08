"""As três peças da caixa da CE Pocket na mesa da impressora, como saem do fatiador (sem suporte).

Uso: Blender -b --python mesa_pocket.py -- pasta_dos_stl saida.png amostras
"""
import math
import os
import sys

import bpy
from mathutils import Vector

PASTA, SAIDA, AMOSTRAS = sys.argv[sys.argv.index("--") + 1:][:3]
M = 0.001
bpy.ops.wm.read_factory_settings(use_empty=True)
cena = bpy.context.scene


def mat(nome, cor, rug):
    m = bpy.data.materials.new(nome)
    m.use_nodes = True
    b = m.node_tree.nodes["Principled BSDF"]
    b.inputs["Base Color"].default_value = (*cor, 1)
    b.inputs["Roughness"].default_value = rug
    return m


PETG = mat("petg", (0.035, 0.038, 0.042), 0.42)
MESA = mat("mesa", (0.02, 0.02, 0.022), 0.25)        # chapa PEI texturizada escura
nt = MESA.node_tree
ruido = nt.nodes.new("ShaderNodeTexNoise"); ruido.inputs["Scale"].default_value = 4000
bump = nt.nodes.new("ShaderNodeBump"); bump.inputs["Strength"].default_value = 0.3
nt.links.new(ruido.outputs["Fac"], bump.inputs["Height"])
nt.links.new(bump.outputs["Normal"], nt.nodes["Principled BSDF"].inputs["Normal"])

for nome, (x, y, rz) in (("tampa", (-48, 18, 0)), ("fundo", (48, 18, 0)), ("capa-knob", (0, -22, 0))):
    bpy.ops.wm.stl_import(filepath=os.path.join(PASTA, f"{nome}.stl"), global_scale=M)
    o = bpy.context.selected_objects[0]
    o.data.materials.append(PETG)
    o.location = (x * M, y * M, 0)
    o.rotation_euler = (0, 0, math.radians(rz))
bpy.ops.mesh.primitive_plane_add(size=0.256, location=(0, 0, 0))
bpy.context.active_object.data.materials.append(MESA)

mundo = bpy.data.worlds.new("w"); cena.world = mundo; mundo.use_nodes = True
mundo.node_tree.nodes["Background"].inputs["Color"].default_value = (0.9, 0.92, 0.95, 1)
mundo.node_tree.nodes["Background"].inputs["Strength"].default_value = 0.6
for nome, loc, f, t in (("chave", (-0.3, -0.25, 0.5), 140, 0.5), ("contra", (0.3, 0.35, 0.35), 60, 0.4)):
    ld = bpy.data.lights.new(nome, "AREA"); ld.energy = f; ld.size = t
    o = bpy.data.objects.new(nome, ld); cena.collection.objects.link(o); o.location = loc
    o.rotation_euler = (-Vector(loc)).to_track_quat("-Z", "Y").to_euler()
cam = bpy.data.objects.new("cam", bpy.data.cameras.new("cam")); cena.collection.objects.link(cam); cena.camera = cam
cam.location = (0.0, -0.21, 0.19); cam.data.lens = 55
cam.rotation_euler = (Vector((0, 0.004, 0)) - cam.location).to_track_quat("-Z", "Y").to_euler()
cena.render.engine = "CYCLES"
try:
    pref = bpy.context.preferences.addons["cycles"].preferences
    pref.compute_device_type = "METAL"; pref.get_devices()
    for d in pref.devices:
        d.use = True
    cena.cycles.device = "GPU"
except Exception:
    pass
cena.cycles.samples = int(AMOSTRAS); cena.cycles.use_denoising = True
cena.render.resolution_x, cena.render.resolution_y = 1920, 1280
cena.view_settings.look = "AgX - Medium High Contrast"
cena.view_settings.exposure = -3.0
cena.render.filepath = os.path.abspath(SAIDA)
bpy.ops.render.render(write_still=True)
