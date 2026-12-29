#!/usr/bin/env python3
"""Screen languages: collect the screen texts, check the translations, build src/display/tft_i18n.h.

The screen texts stay in English in the source, marked with TR("...") (translated where it is drawn)
or TFT_N("...") (a text translated later, e.g. by tftNotify). This tool

  1. writes the marked texts, in order, to i18n/tft/en.json;
  2. reads i18n/tft/<lang>.json, a {"English": "translation"} object per language;
  3. builds src/display/tft_i18n.h: the translation tables and the bitmaps of every character outside
     ASCII the screen can show (accented Latin letters, drawn from the 5x7 screen font, and the Japanese
     characters the translations use, from the Misaki 8x8 font in tools/fonts). Simplified Chinese has
     its own table: Fusion Pixel 12 px (OFL, tools/fonts), used while the screen is in Chinese.

  python3 tools/tft_i18n_build.py           # extract + build
  python3 tools/tft_i18n_build.py --check   # CI: nothing missing, generated files up to date

A "%s" in a text is filled in by the firmware (TRF); the translation must keep the same number of "%s".
"""
import glob, json, os, re, sys, unicodedata

ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..'))
LANGS = ['es', 'pt', 'it', 'fr', 'ja', 'nl', 'zh']   # same order as the web interface; English is index 0
NAMES = {'en': 'English', 'es': 'Español', 'pt': 'Português', 'it': 'Italiano', 'fr': 'Français', 'ja': '日本語', 'nl': 'Nederlands', 'zh': '中文'}
SOURCES = ['src/display/*.cpp', 'src/mmdvm/*.cpp', 'src/system/*.cpp', '*.ino']
OUT = os.path.join(ROOT, 'src/display/tft_i18n.h')
MISAKI = os.path.join(ROOT, 'tools/fonts/misaki_gothic_2nd.bdf')
FUSION = os.path.join(ROOT, 'tools/fonts/fusion_pixel_12px_zh_hans.hex')
MARK = re.compile(r'\b(?:TR|TRF|TFT_N)\(\s*"((?:[^"\\]|\\.)*)"')

# Characters always available, whatever the translations use: Latin-1 and Latin Extended-A letters
# (names and cities from RadioID), a few symbols.
ALWAYS = [chr(c) for c in range(0xA1, 0x180) if chr(c).isprintable()] + list('°·…–—‘’“”→←↑↓€')


def unescape(s):
    return s.encode('latin-1', 'backslashreplace').decode('unicode_escape')


def extract():
    texts = []
    for pattern in SOURCES:
        for path in sorted(glob.glob(os.path.join(ROOT, pattern))):
            if path.endswith('tft_i18n.h'):
                continue
            for m in MARK.finditer(open(path, encoding='utf-8').read()):
                t = unescape(m.group(1))
                if t not in texts:
                    texts.append(t)
    return texts


# ---- 5x7 font (columns, bit 0 = top) -------------------------------------------------------------
def glcd_font():
    found = glob.glob(os.path.join(ROOT, '.pio/libdeps/*/GFX Library for Arduino/src/font/glcdfont.h'))
    if not found:
        sys.exit('glcdfont.h not found: build the firmware once (pio run) so PlatformIO installs the library')
    body = open(found[0]).read()
    body = body[body.index('{') + 1:body.rindex('}')]
    body = re.sub(r'//[^\n]*', '', body)
    data = [int(x, 16) for x in re.findall(r'0x[0-9A-Fa-f]{2}', body)]
    assert len(data) == 256 * 5, len(data)
    return [data[i * 5:i * 5 + 5] for i in range(256)]


def cols_to_rows(cols, w):
    return [[(cols[x] >> y) & 1 for x in range(w)] for y in range(8)]


def rows_to_cols(rows, w):
    return [sum(rows[y][x] << y for y in range(8)) for x in range(w)]


# Accents over 5 columns: (x, y) pixels in a 2-row box
ACCENT = {
    '̀': [(1, 0), (2, 1)],                     # grave
    '́': [(3, 0), (2, 1)],                     # acute
    '̂': [(2, 0), (1, 1), (3, 1)],             # circumflex
    '̃': [(1, 1), (2, 0), (3, 1), (4, 0)],     # tilde
    '̄': [(1, 1), (2, 1), (3, 1)],             # macron
    '̆': [(1, 0), (2, 1), (3, 0)],             # breve
    '̇': [(2, 1)],                             # dot above
    '̈': [(1, 1), (3, 1)],                     # diaeresis
    '̊': [(2, 0), (1, 1), (3, 1)],             # ring (close enough at this size)
    '̋': [(2, 0), (4, 0), (1, 1), (3, 1)],     # double acute
    '̌': [(1, 0), (3, 0), (2, 1)],             # caron
}
BELOW = {'̧': [(2, 7), (1, 7)], '̨': [(3, 7), (4, 7)]}   # cedilla, ogonek


def compose(ch, font):
    """5x8 glyph of ch: base letter + accent (same look for every accent), else the cp437 glyph of the
    font (symbols such as ß ¿ « °); None if neither works."""
    composed = compose_accent(ch, font)
    if composed is not None:
        return composed
    try:
        code = ch.encode('cp437')[0]
        if code >= 0x80:
            return list(font[code])
    except UnicodeEncodeError:
        pass
    special = {'·': 250, '°': 248, '→': 26, '←': 27, '↑': 24, '↓': 25}
    if ch in special:
        return list(font[special[ch]])
    simple = {'–': '-', '—': '-', '‘': "'", '’': "'", '“': '"', '”': '"', '€': 'E'}
    if ch in simple:
        return list(font[ord(simple[ch])])
    if ch == '…':
        return [0x40, 0x00, 0x40, 0x00, 0x40]
    return None


def compose_accent(ch, font):
    d = unicodedata.decomposition(ch).split()
    if not d or d[0].startswith('<'):
        return None
    base = chr(int(d[0], 16))
    marks = [chr(int(x, 16)) for x in d[1:]]
    if len(base) != 1 or not base.isascii() or not base.isalpha():
        return None
    rows = cols_to_rows(font[ord(base)], 5)
    if base in 'ij':                                    # dotless i / j under the accent
        rows[0] = [0] * 5
        rows[1] = [0] * 5
    top = min((y for y in range(8) if any(rows[y])), default=8)
    if any(m in ACCENT for m in marks) and top < 2:      # capitals and tall letters: squeeze into rows 2-7
        keep = [r for i, r in enumerate(rows[:7]) if i != 1]
        rows = [[0] * 5, [0] * 5] + keep
        if base == 'I':                                  # its top bar would touch the accent: drop it
            rows[2] = [0] * 5
    for m in marks:
        for x, y in ACCENT.get(m, []):
            rows[y][x] = 1
        for x, y in BELOW.get(m, []):
            rows[y][x] = 1
    return rows_to_cols(rows, 5)


# ---- Misaki 8x8 ------------------------------------------------------------------------------------
def misaki():
    glyphs, cur = {}, None
    ascent = 7
    for line in open(MISAKI, encoding='latin-1'):
        p = line.split()
        if not p:
            continue
        if p[0] == 'FONT_ASCENT':
            ascent = int(p[1])
        elif p[0] == 'ENCODING':
            cur = {'cp': int(p[1]), 'bits': []}
        elif p[0] == 'DWIDTH' and cur is not None:
            cur['dw'] = int(p[1])
        elif p[0] == 'BBX' and cur is not None:
            cur['bbx'] = list(map(int, p[1:5]))
        elif p[0] == 'BITMAP' and cur is not None:
            cur['in'] = True
        elif p[0] == 'ENDCHAR' and cur is not None:
            w, h, xo, yo = cur['bbx']
            rows = [[0] * 8 for _ in range(8)]
            for i, hx in enumerate(cur['bits']):
                v = int(hx, 16) << (8 - 4 * len(hx)) if len(hx) < 2 else int(hx[:2], 16)
                y = ascent - yo - h + i
                for x in range(w):
                    if v & (0x80 >> x) and 0 <= y < 8 and 0 <= x + xo < 8:
                        rows[y][x + xo] = 1
            glyphs[cur['cp']] = (rows_to_cols(rows, 8), cur.get('dw', 8))
            cur = None
        elif cur is not None and cur.get('in'):
            cur['bits'].append(p[0])
    return glyphs


# ---- Fusion Pixel 12x12, Simplified Chinese ------------------------------------------------------------
def fusion():
    glyphs = {}
    for line in open(FUSION, encoding='utf-8'):
        if ':' in line and not line.startswith('#'):
            cp, rows = line.strip().split(':')
            glyphs[int(cp, 16)] = bytes.fromhex(rows)       # 12 rows of 12 bits = 18 bytes
    return glyphs


def fnv(s):
    h = 0x811C9DC5
    for b in s.encode('utf-8'):
        h = ((h ^ b) * 0x01000193) & 0xFFFFFFFF
    return h


def c_str(s):
    out = ''
    for b in s.encode('utf-8'):
        out += chr(b) if 32 <= b < 127 and chr(b) not in '"\\?' else '\\%03o' % b
    return '"' + out + '"'


def build(texts, trans, need_font=True):
    errors = []
    for lang in LANGS:
        t = trans[lang]
        for e in texts:
            if e not in t or not t[e]:
                errors.append(f'{lang}: missing "{e}"')
            elif t[e].count('%s') != e.count('%s'):
                errors.append(f'{lang}: "%s" count differs in "{e}"')
        for e in t:
            if e not in texts:
                errors.append(f'{lang}: not used any more: "{e}"')
    chars = set(ALWAYS)
    for lang in LANGS:
        if lang != 'zh':
            for v in trans[lang].values():
                chars.update(c for c in v if ord(c) > 0x7E)
    chars.update(c for n in NAMES.values() for c in n if ord(c) > 0x7E)
    if not need_font:
        return errors, None
    font, jp = glcd_font(), misaki()
    glyphs = {}
    for ch in sorted(chars):
        g = compose(ch, font)
        if g is not None:
            glyphs[ord(ch)] = (g, 1)
        elif ord(ch) in jp:
            bits, dw = jp[ord(ch)]
            glyphs[ord(ch)] = (bits if dw > 4 else bits[:5], 2 if dw > 4 else 1)
        elif ch in ''.join(v for lang in LANGS if lang != 'zh' for v in trans[lang].values()):
            errors.append(f'no glyph for {ch!r} (U+{ord(ch):04X})')
    zh12 = fusion()
    for ch in sorted({c for v in trans['zh'].values() for c in v if ord(c) > 0x7E}):
        if ord(ch) in zh12:
            glyphs[('zh', ord(ch))] = zh12[ord(ch)]
        elif ord(ch) not in glyphs:
            errors.append(f'zh: no glyph for {ch!r} (U+{ord(ch):04X}) in {os.path.basename(FUSION)}')
    return errors, glyphs


def header(texts, trans, glyphs):
    idx = sorted(range(len(texts)), key=lambda i: fnv(texts[i]))
    hashes = [fnv(texts[i]) for i in idx]
    assert len(set(hashes)) == len(hashes), 'hash collision: change a text'
    L = ['// Generated by tools/tft_i18n_build.py from i18n/tft/*.json: do not edit.',
         '#pragma once', '#include <stdint.h>', '',
         f'#define TFT_LANG_COUNT {len(LANGS) + 1}',
         'static const char *const TFT_LANG_CODE[] = {"en", ' + ', '.join(f'"{l}"' for l in LANGS) + '};',
         'static const char *const TFT_LANG_NAME[] = {' + ', '.join(c_str(NAMES[l]) for l in ['en'] + LANGS) + '};',
         f'#define TFT_TEXT_COUNT {len(texts)}',
         '// English text hash (FNV-1a), sorted, and its row in the tables below',
         'static const uint32_t TFT_TEXT_HASH[] = {' + ', '.join('0x%08X' % h for h in hashes) + '};',
         'static const uint16_t TFT_TEXT_ROW[] = {' + ', '.join(str(i) for i in idx) + '};']
    for lang in LANGS:
        L.append(f'static const char *const TFT_TEXT_{lang.upper()}[] = {{')
        L += [f'  {c_str(trans[lang][e])},' for e in texts]
        L.append('};')
    L.append('static const char *const *const TFT_TEXTS[] = {nullptr, ' + ', '.join(f'TFT_TEXT_{l.upper()}' for l in LANGS) + '};')
    zh = sorted(k[1] for k in glyphs if isinstance(k, tuple))
    cps = sorted(k for k in glyphs if not isinstance(k, tuple))
    off, bits = [], []
    for cp in cps:
        off.append(len(bits))
        bits += glyphs[cp][0]
    L += ['', '// Characters outside ASCII: code point, columns (bit 0 = top row), cells (1 = 6 px, 2 = 12 px)',
          f'#define TFT_GLYPH_COUNT {len(cps)}',
          'static const uint16_t TFT_GLYPH_CP[] = {' + ', '.join('0x%04X' % c for c in cps) + '};',
          'static const uint16_t TFT_GLYPH_OFF[] = {' + ', '.join(map(str, off)) + '};',
          'static const uint8_t TFT_GLYPH_COLS[] = {' + ', '.join(str(len(glyphs[c][0])) for c in cps) + '};',
          'static const uint8_t TFT_GLYPH_CELLS[] = {' + ', '.join(str(glyphs[c][1]) for c in cps) + '};',
          'static const uint8_t TFT_GLYPH_BITS[] = {']
    for i in range(0, len(bits), 24):
        L.append('  ' + ', '.join('0x%02X' % b for b in bits[i:i + 24]) + ',')
    L.append('};')
    L += ['', '// Simplified Chinese, 12x12 px (Fusion Pixel): 12 rows of 12 bits = 18 bytes each, left pixel first',
          f'#define TFT_LANG_ZH {LANGS.index("zh") + 1}',
          f'#define TFT_ZH_COUNT {len(zh)}',
          'static const uint16_t TFT_ZH_CP[] = {' + ', '.join('0x%04X' % c for c in zh) + '};',
          'static const uint8_t TFT_ZH_BITS[][18] = {']
    L += ['  {' + ', '.join('0x%02X' % b for b in glyphs[('zh', c)]) + '},' for c in zh]
    L.append('};')
    return '\n'.join(L) + '\n'


def main():
    check = '--check' in sys.argv
    texts = extract()
    en_path = os.path.join(ROOT, 'i18n/tft/en.json')
    en_json = json.dumps(texts, ensure_ascii=False, indent=0) + '\n'
    trans = {}
    for lang in LANGS:
        p = os.path.join(ROOT, f'i18n/tft/{lang}.json')
        trans[lang] = json.load(open(p, encoding='utf-8')) if os.path.exists(p) else {}
    errors, glyphs = build(texts, trans, need_font=not check or bool(glob.glob(os.path.join(ROOT, '.pio/libdeps/*'))))
    if check:
        if not os.path.exists(en_path) or open(en_path, encoding='utf-8').read() != en_json:
            errors.append('i18n/tft/en.json is out of date: run tools/tft_i18n_build.py')
        if glyphs is not None and (not os.path.exists(OUT) or open(OUT, encoding='utf-8').read() != header(texts, trans, glyphs)):
            errors.append('src/display/tft_i18n.h is out of date: run tools/tft_i18n_build.py')
    else:
        open(en_path, 'w', encoding='utf-8').write(en_json)
        if not errors:
            open(OUT, 'w', encoding='utf-8').write(header(texts, trans, glyphs))
    for e in errors:
        print(e)
    print(f'{len(texts)} screen texts, {len(LANGS)} translations, {len(glyphs or {})} characters outside ASCII')
    sys.exit(1 if errors else 0)


if __name__ == '__main__':
    main()
