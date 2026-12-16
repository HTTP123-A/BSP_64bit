# Game data sorted by kind in assets\, placed into the game folder by hard links (same volume, no copy).
#   python -B tools/build/assets.py scan  [game]   once: sort the files of the game folder into assets\<kind>\ (hard links) and write assets\layout.tsv
#   python -B tools/build/assets.py place [game]   make every game path of layout.tsv a hard link of its assets file (a different file is kept as <name>.__pre_assets)
#   python -B tools/build/assets.py check [game]   list game files whose link is broken or that are not in layout.tsv
#   python -B tools/build/assets.py adopt <game file> [game]   take a new/changed game file into assets\ and link it back
#   python -B tools/build/assets.py sync  [game]   after a mod script wrote into the game: take all changed/new game files into assets\ (old kept as .__pre_sync)
# Never touches user\, boot.ini, logs\, killcount.json, unlocked.json, _ultra_tools\, bin\ (program, made by build/run) except bin\renderer\analysis.
import os, sys, json
ROOT = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
A = os.path.join(ROOT, 'assets'); MAP = os.path.join(A, 'layout.tsv')
SKIP_TOP = {'user', 'logs', '_ultra_tools', 'web links'}
SKIP_ROOT = {'boot.ini', 'killcount.json', 'unlocked.json', 'battlestations pacific x64.exe', 'huong_dan.txt', 'readme_x64.txt', 'readme.txt'}   # huong_dan.txt: help file of older packages; README.txt: the package's own (pack_player)
TEX = {'.dds', '.tga', '.pdn'}

import glob, filecmp, re
# 17/12 (lane D, fresh-PC setup): bin\renderer\analysis has two owners. The package (pack_player.py) puts OUR shaders over a few stock ones
# (src/x64/renderer/shaders/*/*.hlsl): those game paths are the package's, place never links them back to stock and check accepts them.
# The compiled-shader caches (shaders_sm5\cso*) are remade by the renderer at run time: check does not count them.
OVERRIDES = {('bin\\renderer\\analysis\\shaders_sm5\\' + os.path.basename(f)).lower()
             for f in glob.glob(os.path.join(ROOT, 'src', 'x64', 'renderer', 'shaders', '*', '*.hlsl'))}
CACHE = re.compile(r'bin\\renderer\\analysis\\shaders_sm5\\cso', re.I)

def game_dir(a):
    if a: return a
    try: return json.load(open(os.path.join(ROOT, 'local.json'), encoding='utf-8'))['game']
    except Exception: return os.path.join(ROOT, 'out', 'game')

def kind(rel):
    """game path (relative) -> assets path (relative to assets\\), or None when the file is not game data"""
    p = rel.split('\\'); top = p[0].lower() if len(p) > 1 else ''; ext = os.path.splitext(rel)[1].lower(); low = rel.lower()
    if not top:
        if low in SKIP_ROOT: return None
        return 'scripts\\_root\\' + rel if ext == '.lua' else 'docs\\' + rel
    if top in SKIP_TOP: return None
    if '.pre_' in low.rsplit('\\', 1)[-1]: return None                                   # stray backup copies
    if top == 'bin': return 'shaders\\' + '\\'.join(p[3:]) if low.startswith('bin\\renderer\\analysis\\') else None
    rest = '\\'.join(p[1:])
    if ext in TEX:
        if top == 'models' and p[1].lower() == 'textures': return 'textures\\models\\' + '\\'.join(p[2:])
        return 'textures\\' + rel
    if top == 'models': return 'models\\' + rest
    if top == 'sound': return 'sounds\\' + rest
    if top == 'terrain': return 'terrains\\' + rest
    if top == 'movies': return 'movies\\' + rest
    if top == 'universe': return 'universe\\' + rest
    if top in ('effects', 'particles', 'weather'): return 'effects\\' + rel
    if top == 'shaderfx': return 'shaderfx\\' + rest
    if top == 'interface': return ('scripts\\interface\\' if ext == '.lua' else 'interface\\') + rest
    if top == 'scripts': return ('tables\\' + '\\'.join(p[2:])) if len(p) > 2 and p[1].lower() == 'datatables' else 'scripts\\' + rest
    if top == 'fonts': return 'fonts\\' + rest
    if top == 'lockit': return 'text\\' + rest
    return 'other\\' + rel

def walk(g):
    for d, dirs, files in os.walk(g, followlinks=False):
        dirs[:] = [x for x in dirs if not os.path.islink(os.path.join(d, x)) and not os.path.isjunction(os.path.join(d, x))]
        for f in files: yield os.path.relpath(os.path.join(d, f), g)

def same(a, b):
    try: sa, sb = os.stat(a), os.stat(b); return sa.st_ino == sb.st_ino and sa.st_dev == sb.st_dev
    except OSError: return False

def load():
    return [l.rstrip('\n').split('\t') for l in open(MAP, encoding='utf-8') if l.strip() and not l.startswith('#')]

def save(rows):
    rows.sort(key=lambda r: r[0].lower())
    with open(MAP, 'w', encoding='utf-8') as f:
        f.write('# assets path\tgame path\tbytes   (made by tools/build/assets.py; one line per file)\n')
        for r in rows: f.write('\t'.join(r) + '\n')

def scan(g):
    rows, seen, n, b, kinds = [], {}, 0, 0, {}
    for rel in walk(g):
        k = kind(rel)
        if k is None: continue
        if k.lower() in seen: sys.exit('two game files map to one assets path: %s and %s' % (seen[k.lower()], rel))
        seen[k.lower()] = rel
        src, dst = os.path.join(g, rel), os.path.join(A, k)
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        if not os.path.exists(dst): os.link(src, dst)
        elif not same(src, dst): sys.exit('assets file exists and is another file: ' + dst)
        s = os.path.getsize(src); rows.append([k, rel, str(s)]); n += 1; b += s
        kk = k.split('\\')[0]; c = kinds.setdefault(kk, [0, 0]); c[0] += 1; c[1] += s
    save(rows)
    for kk, (c, s) in sorted(kinds.items(), key=lambda x: -x[1][1]): print('%-10s %7d files %8.3f GB' % (kk, c, s / 2**30))
    print('total %d files %.3f GB -> %s' % (n, b / 2**30, MAP))

def busy():
    try:
        sys.path.insert(0, os.path.dirname(os.path.abspath(__file__))); from locks import playing, game_runs; return playing() or game_runs()
    except Exception: return False

def place(g):
    if busy(): print('assets place: skipped, the game runs or somebody plays'); return 0
    made = kept = absent = relinked = 0
    for k, rel, _ in load():
        src, dst = os.path.join(A, k), os.path.join(g, rel)
        if not os.path.exists(src): absent += 1; continue                     # e.g. shader caches the renderer makes again (tools/setup/tools.json, game_data groups)
        if same(src, dst) or rel.lower() in OVERRIDES: continue           # an override is the package's file (our shader), not stock data
        os.makedirs(os.path.dirname(dst), exist_ok=True)
        if os.path.exists(dst):
            if os.path.getsize(dst) == os.path.getsize(src) and filecmp.cmp(src, dst, shallow=False):
                os.replace(dst, dst + '.__pre_link'); os.link(src, dst); os.remove(dst + '.__pre_link'); relinked += 1; continue   # a COPY of the same bytes: link it, keep nothing
            os.replace(dst, dst + '.__pre_assets'); kept += 1
        os.link(src, dst); made += 1
    print('placed %d links, relinked %d identical copies, kept %d differing files as .__pre_assets' % (made, relinked, kept) + (', %d listed files not in assets\\ (skipped)' % absent if absent else '')); return 0

def check(g):
    rows = load(); known = {r[1].lower() for r in rows}; bad = 0
    for k, rel, _ in rows:
        low = rel.lower()
        if CACHE.match(rel) or (low in OVERRIDES and os.path.isfile(os.path.join(g, rel))): continue
        if not same(os.path.join(A, k), os.path.join(g, rel)): print('broken link:', rel); bad += 1
    for rel in walk(g):
        if rel.lower() not in known and kind(rel) is not None and not rel.endswith('.__pre_assets'): print('not in layout:', rel); bad += 1
    print('check: %d problems' % bad); return 1 if bad else 0

def adopt(rel, g):
    rel = os.path.relpath(os.path.abspath(os.path.join(g, rel)), g); k = kind(rel)
    if k is None: sys.exit('not game data: ' + rel)
    src, dst = os.path.join(g, rel), os.path.join(A, k)
    os.makedirs(os.path.dirname(dst), exist_ok=True)
    if os.path.exists(dst) and not same(src, dst): os.replace(dst, dst + '.__pre_adopt')
    if not os.path.exists(dst): os.link(src, dst)
    rows = [r for r in load() if r[1].lower() != rel.lower()] + [[k, rel, str(os.path.getsize(src))]]; save(rows); print('adopted', rel, '->', k)

def sync(g):
    """after a mod script wrote into the game folder: take every changed or new game file into assets\\ (the old assets file is kept as
    <name>.__pre_sync), so assets\\ and the game stay the same files. Game files missing from the game are only reported."""
    rows = load(); known = {r[1].lower() for r in rows}; took = new = gone = 0
    for k, rel, _ in rows:
        a, gp = os.path.join(A, k), os.path.join(g, rel)
        if not os.path.exists(gp): gone += 1; print('missing in game:', rel); continue
        if same(a, gp): continue
        if os.path.exists(a): os.replace(a, a + '.__pre_sync')
        os.makedirs(os.path.dirname(a), exist_ok=True); os.link(gp, a); took += 1
    add = []
    for rel in walk(g):
        if rel.lower() in known or rel.endswith(('.__pre_assets', '.__pre_reorg')): continue
        k = kind(rel)
        if k is None: continue
        a = os.path.join(A, k); os.makedirs(os.path.dirname(a), exist_ok=True)
        if os.path.exists(a) and not same(a, os.path.join(g, rel)): os.replace(a, a + '.__pre_sync')
        if not os.path.exists(a): os.link(os.path.join(g, rel), a)
        add.append([k, rel, str(os.path.getsize(os.path.join(g, rel)))]); new += 1
    if add:
        save(rows + add)
    print('assets sync: %d changed taken, %d new adopted, %d missing in game' % (took, new, gone)); return 0

if __name__ == '__main__':
    a = sys.argv[1:] or ['check']
    if a[0] == 'adopt': adopt(a[1], game_dir(a[2] if len(a) > 2 else None))
    else: sys.exit({'scan': scan, 'place': place, 'check': check, 'sync': sync}[a[0]](game_dir(a[1] if len(a) > 1 else None)))
