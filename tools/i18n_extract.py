"""Collect the visible English texts of the web interface into i18n/web/en.json.

Run it after changing a page, then add the new strings to the other languages
(i18n/web/<lang>.json, same order) and run tools/i18n_build.py.
"""
import re, glob, json, html
import os
R=os.path.join(os.path.dirname(os.path.abspath(__file__)), '..') + '/'
files = sorted(glob.glob(R+'src/web/pages/*.h')) + [R+'src/web/include/navigation.h']
# Append-only: the translations follow en.json by position, so known texts keep their place and new
# ones go to the end (texts no longer used stay, harmless).
OUT = R + 'i18n/web/en.json'
texts = json.load(open(OUT)) if os.path.exists(OUT) else []
seen = set(texts)
before = len(texts)
def add(t):
    t = html.unescape(t).strip()
    t = re.sub(r'\s+', ' ', t)
    if len(t) < 2 or not re.search(r'[A-Za-z]{2}', t): return
    if re.search(r'[{}=;]|\bfunction\b|\bvar\b|\.value|document\.|\(\)|=>', t): return
    if "'+" in t or "+'" in t: return                       # JavaScript string building, not text
    if re.fullmatch(r'[\w-]+(\.[\w-]+)+:\d+', t): return    # host:port
    if re.fullmatch(r'[A-Z0-9]{3,8}', t) and t not in ('DMR','YSF','P25','NXDN','MQTT','POCSAG'): pass
    if re.fullmatch(r'[\w.-]+\.(local|bin|csv|json|db|h)', t) or re.fullmatch(r'(https?://|/)\S*', t): return
    if re.fullmatch(r'[A-Z]{1,2}\d[A-Z]{1,4}', t) or t in ('N0CALL','NOCALL'): return
    if t not in seen: seen.add(t); texts.append(t)
for f in files:
    src = open(f).read()
    raws = re.findall(r'R"(\w*)\((.*?)\)\1"', src, re.S)        # raw string blocks R"(...)"
    src_plain = re.sub(r'R"(\w*)\((.*?)\)\1"', '""', src, flags=re.S)
    lits = [r[1] for r in raws] + re.findall(r'"((?:[^"\\]|\\.)*)"', src_plain)
    for lit in lits:
        lit = lit.replace('\\"', '"').replace("\\'", "'").replace('\\n', ' ')
        for m in re.findall(r">([^<>]*?[A-Za-z][^<>]*?)<", lit): add(m)
        for m in re.findall(r"(?:placeholder|title)=['\"]([^'\"]*[A-Za-z][^'\"]*)['\"]", lit): add(m)
        for m in re.findall(r"(?:textContent|innerText)\s*=\s*'([^'+]+)'", lit): add(m)
        for m in re.findall(r"show(?:Alert|Confirm)\('([^'+]+)'", lit): add(m)
print(f'{len(texts)} texts ({len(texts) - before} new)')
json.dump(texts, open(OUT, 'w'), indent=0, ensure_ascii=False)
print('wrote i18n/web/en.json')
