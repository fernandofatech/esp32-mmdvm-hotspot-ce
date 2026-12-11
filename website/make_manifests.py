#!/usr/bin/env python3
"""Copy the CI firmware into the site and write the ESP Web Tools manifests.

  make_manifests.py <firmware dir> <site firmware dir> <version> [<releases dir>]

Three families, all optional (a missing file just skips its manifest):
  <env>-factory.bin           this edition, built by CI
  original-<env>-factory.bin  the original project (PD2EMC & PD8JO), built by CI from upstream main
  stock-<env>-16MB.bin        full flash image of the commercial device as shipped (restore)

Releases dir (optional, filled by the CI from the GitHub releases): list.json from
`gh release list --json tagName,isPrerelease,isDraft,publishedAt` and one folder per tag with its
<env>-factory.bin files. Each becomes releases/<tag>/manifest-<env>.json, so the installer can put
any published version on a hotspot: the newest stable (manifest-stable-<env>.json), the newest beta
(manifest-beta-<env>.json, a pre-release with a "-beta" tag) or an older one (rollback).
"""
import json, os, shutil, sys

CHIP = 'ESP32-S3'
BOARDS = {'tdisplay-s3': 'TFT pocket hotspot (T-Display-S3)', 'eth-elite': 'ETH-Elite (OLED)',
          'ce-lite': 'CE Lite (DevKit + SPI TFT)', 'ce-max': 'CE Max (4" touch)',
          'tdisplay-s3-bm': 'TFT pocket hotspot (T-Display-S3), BrandMeister Edition'}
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

# Published releases: stable, beta and older versions
releases, stable, beta = [], None, None
rdir = sys.argv[4] if len(sys.argv) > 4 else None
if rdir and os.path.exists(os.path.join(rdir, 'list.json')):
    def key(tag):                  # v2026.12.08.2 / v2026.12.09.1-beta.2: numbers, then stable above beta
        base, _, suf = tag[1:].partition('-')
        nums = [int(x) for x in base.split('.') if x.isdigit()]
        b = suf.startswith('beta')
        bn = int(''.join(c for c in suf if c.isdigit()) or 0) if b else 0
        return (nums, 0 if b else 1, bn)
    listed = [r for r in json.load(open(os.path.join(rdir, 'list.json'))) if not r.get('isDraft')]
    listed.sort(key=lambda r: key(r['tagName']), reverse=True)
    for r in listed:
        tag = r['tagName']
        is_beta = r.get('isPrerelease') or '-beta' in tag
        envs = []
        for env, board in BOARDS.items():
            src_bin = os.path.join(rdir, tag, f'{env}-factory.bin')
            if not os.path.exists(src_bin):
                continue
            out = os.path.join(dst, 'releases', tag)
            os.makedirs(out, exist_ok=True)
            shutil.copy(src_bin, os.path.join(out, f'{env}-factory.bin'))
            m = {'name': f'ESP32 MMDVM Hotspot CE {tag} - {board}', 'version': tag,
                 'new_install_prompt_erase': True, 'new_install_improv_wait_time': 15,
                 'builds': [{'chipFamily': CHIP, 'parts': [{'path': f'{env}-factory.bin', 'offset': 0}]}]}
            json.dump(m, open(os.path.join(out, f'manifest-{env}.json'), 'w'), indent=2)
            envs.append(env)
        if not envs:
            continue
        releases.append({'tag': tag, 'beta': bool(is_beta), 'date': (r.get('publishedAt') or '')[:10], 'boards': envs})
        if is_beta and beta is None and stable is None:
            beta = tag                 # a beta only counts while it is newer than the newest stable
        if not is_beta and stable is None:
            stable = tag
    for chan, tag in (('stable', stable), ('beta', beta or stable)):
        if not tag:
            continue
        for env in next(r['boards'] for r in releases if r['tag'] == tag):
            m = json.load(open(os.path.join(dst, 'releases', tag, f'manifest-{env}.json')))
            m['builds'][0]['parts'][0]['path'] = f'releases/{tag}/{env}-factory.bin'
            json.dump(m, open(os.path.join(dst, f'manifest-{chan}-{env}.json'), 'w'), indent=2)
            print('manifest', chan, env, tag)
with open(os.path.join(dst, 'index.json'), 'w') as f:
    json.dump({'version': version, 'firmware': index, 'stable': stable, 'beta': beta, 'releases': releases}, f, indent=2)
