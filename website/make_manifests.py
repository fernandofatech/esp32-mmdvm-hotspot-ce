#!/usr/bin/env python3
"""Copy the CI firmware into the site and write the ESP Web Tools manifests.

  make_manifests.py <firmware dir> <site firmware dir> <version>

Three families, all optional (a missing file just skips its manifest):
  <env>-factory.bin           this edition, built by CI
  original-<env>-factory.bin  the original project (PD2EMC & PD8JO), built by CI from upstream main
  stock-<env>-16MB.bin        full flash image of the commercial device as shipped (restore)
"""
import json, os, shutil, sys

CHIP = 'ESP32-S3'
BOARDS = {'tdisplay-s3': 'TFT pocket hotspot (T-Display-S3)', 'eth-elite': 'ETH-Elite (OLED)'}
FAMILIES = [
    ('', '{env}-factory.bin', 'ESP32 MMDVM Hotspot CE - {board}'),
    ('original-', 'original-{env}-factory.bin', 'ESP32 MMDVM Hotspot (original, PD2EMC & PD8JO) - {board}'),
    ('stock-', 'stock-{env}-16MB.bin', 'Factory firmware as shipped (full restore) - {board}'),
]

src, dst, version = sys.argv[1:4]
os.makedirs(dst, exist_ok=True)
index = []
for prefix, pattern, title in FAMILIES:
    for env, board in BOARDS.items():
        name = pattern.format(env=env)
        if not os.path.exists(os.path.join(src, name)):
            continue
        shutil.copy(os.path.join(src, name), os.path.join(dst, name))
        app = os.path.join(src, f'{env}-app.bin')
        if not prefix and os.path.exists(app):
            shutil.copy(app, os.path.join(dst, f'{env}-app.bin'))
        manifest = {
            'name': title.format(board=board),
            'version': version if prefix != 'stock-' else 'as shipped',
            'new_install_prompt_erase': True,
            'new_install_improv_wait_time': 0 if prefix else 15,
            'builds': [{'chipFamily': CHIP, 'parts': [{'path': name, 'offset': 0}]}],
        }
        mf = f'manifest-{prefix}{env}.json'
        with open(os.path.join(dst, mf), 'w') as f:
            json.dump(manifest, f, indent=2)
        index.append({'manifest': mf, 'family': prefix.rstrip('-') or 'ce', 'env': env, 'name': manifest['name']})
        print('manifest', mf)
with open(os.path.join(dst, 'index.json'), 'w') as f:
    json.dump({'version': version, 'firmware': index}, f, indent=2)
