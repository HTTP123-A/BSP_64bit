# check_icons.py - offline checks of the missile icons (no game run): PASS / FAIL per check, exit 1 on any FAIL.
#   1 atlas: common_msl_icons.ats parses as the game reads it (scene/texture_atlas.cpp), is a part of common.ats, its .dds is DXT5 of the
#     right size, every item lies inside the sheet, items do not overlap, every item has drawn pixels; both files are rows of layout.tsv
#   2 rows: every picture of missile_icons.h resolves to an item of our atlas (findItem: name without type, small letters, '/' suffix match);
#     the class-icon lists of the Lua screens have the game's 34 states, then [35] / [36] = the class icons of iconOf(kThick) / iconOf(kSlim)
#   3 no collision: no item name of a stock atlas (every .ats of interface/textures) is found by our names or finds ours; the file names are new
#   4 classes: every missile of the weapon groups (own/weapons/parts/weapon_groups.h) has a look: anti-ship thick, SAM / AAM slim
#   5 Lua (--lua): luac -p of the two screens on the Ubuntu host big (Lua 5.1.5, the game's version)
#   python -B tools/msl_groups/icons/check_icons.py [--lua] [assets dir]
import os, re, subprocess, sys
from PIL import Image
R = os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..', '..'))
args = [a for a in sys.argv[1:] if not a.startswith('--')]
ASSETS = args[0] if args else r'C:\BSP\BSP_Source\assets'
NAME = 'common_msl_icons'
TEX = os.path.join(ASSETS, 'interface', 'textures')
SCREENS = [os.path.join(ASSETS, 'scripts', 'interface', f) for f in ('gui_classicons.lua', 'gui_markers.lua')]
fails = []
def check(ok, what):
    print(('PASS ' if ok else 'FAIL ') + what)
    if not ok: fails.append(what)

def table():
    t = open(os.path.join(R, 'src', 'game', 'ui', 'gui', 'mainmenu_map', 'missile_icons.h')).read()
    v = open(os.path.join(R, 'vendor', 'bsp_src', 'src', 'modules', 'gui', 'mainmenu_map', 'missile_icons.h')).read()
    check(t == v, 'missile_icons.h: src/game and vendor/bsp_src copies are equal')
    pics = re.findall(r'\{"([^"]+)", "([^"]+)", "([^"]+)"\}', t)
    looks = {int(a): b for a, b in re.findall(r'\{(\d+), (kThick|kSlim)\}', t)}
    stock = int(re.search(r'kStockIcons = (0x[0-9A-Fa-f]+|\d+)', t).group(1), 0)
    return pics, looks, stock

def atlas(path):
    """(sheet file, [(name, u1, v1, u2, v2)]) the way readAtlas / readItem take the text"""
    lines = [l.strip() for l in open(path, encoding='latin1')]
    if not lines or not lines[0].startswith('TextureAtlas '): return None, []
    items, cur = [], None
    for l in lines[1:]:
        w = l.split()
        if w and w[0] == 'TextureItem': cur = [w[1], 0.0, 0.0, 0.0, 0.0]; items.append(cur)
        elif w and w[0] == 'Param' and cur is not None and w[1] in ('U1', 'V1', 'U2', 'V2'): cur[('U1', 'V1', 'U2', 'V2').index(w[1]) + 1] = float(w[2])
    return lines[0].split()[1], [tuple(i) for i in items]

def key(name):                                                            # withoutType + small letters + '/' (findItem)
    name = name.replace('\\', '/').lower().lstrip('/')
    p = name.rfind('.')
    return name if p <= 0 else name[:p]
def has(item, asked):                                                    # AtlasItem hasName
    own, a = key(item), key(asked)
    return own == a or (len(a) < len(own) and own[len(own) - len(a) - 1] == '/' and own.endswith(a))
def resolve(asked, items):                                               # findItem: the first item by the whole name, else by the file name
    a = key(asked)
    for n in items:
        if has(n, a): return n
    if '/' not in a: return None
    for n in items:
        if has(n, a[a.rfind('/') + 1:]): return n
    return None

def main():
    pics, looks, stock = table()
    # 1 atlas
    ats = os.path.join(TEX, NAME + '.ats'); dds = os.path.join(ASSETS, 'textures', 'interface', 'textures', NAME + '.dds')
    check(os.path.exists(ats) and os.path.exists(dds), 'atlas files exist')
    sheet, items = atlas(ats)
    check(sheet == NAME + '.dds' and len(items) == 6, 'atlas parses: sheet %s, %d items' % (sheet, len(items)))
    stem = 'common'; check(NAME.startswith(stem + '_'), 'atlas is a part of common.ats (common_*.ats)')
    h = open(dds, 'rb').read(128)
    im = Image.open(dds).convert('RGBA'); W, H = im.size
    check(h[:4] == b'DDS ' and h[84:88] == b'DXT5' and (W, H) == (128, 128), 'dds: DXT5 128x128 (%s %dx%d)' % (h[84:88], W, H))
    boxes = []
    for n, u1, v1, u2, v2 in items:
        inside = 0 <= u1 < u2 <= 1 and 0 <= v1 < v2 <= 1
        box = (round(u1 * W), round(v1 * H), round(u2 * W), round(v2 * H))
        drawn = inside and im.crop(box).getchannel('A').getextrema()[1] > 0
        check(inside and drawn, 'item %s: inside the sheet, drawn' % n)
        boxes.append((n, box))
    overlap = [(a[0], b[0]) for i, a in enumerate(boxes) for b in boxes[i + 1:] if a[1][0] < b[1][2] and b[1][0] < a[1][2] and a[1][1] < b[1][3] and b[1][1] < a[1][3]]
    check(not overlap, 'items do not overlap %s' % overlap)
    layout = open(os.path.join(ASSETS, 'layout.tsv'), encoding='utf-8').read().splitlines()
    for a, f in (('interface\\textures\\%s.ats' % NAME, ats), ('textures\\interface\\textures\\%s.dds' % NAME, dds)):
        row = [r.split('\t') for r in layout if r.split('\t')[0] == a]
        check(len(row) == 1 and int(row[0][2]) == os.path.getsize(f), 'layout.tsv row %s' % a)
    # 2 rows
    names = [n for n, *_ in items]
    for look, row in zip(('thick', 'slim'), pics):
        for p in row:
            got, want = resolve(p, names), 'interface/textures/' + p
            check(got == want, 'table %s %s -> %s' % (look, p, got))
    for screen in SCREENS:
        t = open(screen, encoding='latin1').read()
        lists = 0
        for m in re.finditer(r'\[34\] = \{\s*\["Texture"\] = "common/icons/class/command_03_s\.tga"', t):
            lists += 1
            start = t.rfind('["States"]', 0, m.start())
            seg = t[start:m.end() + 600]
            states = re.findall(r'\[(\d+)\] = \{\s*\["Texture"\] = "([^"]+)"', seg)
            nums = [int(s) for s, _ in states]
            got = dict((int(s), x) for s, x in states)
            ok = nums[:stock] == list(range(1, stock + 1)) and got.get(stock + 1) == pics[0][2] and got.get(stock + 2) == pics[1][2] and len(nums) == stock + 2
            check(ok, '%s list %d: %d stock states, [%d] %s, [%d] %s' % (os.path.basename(screen), lists, stock, stock + 1, got.get(stock + 1), stock + 2, got.get(stock + 2)))
        check(lists >= 1, '%s: class-icon lists found: %d' % (os.path.basename(screen), lists))
    # 3 no collision
    stockItems, files = [], set()
    for f in os.listdir(TEX):
        if f.lower().endswith('.ats') and f.lower() != NAME + '.ats':
            s, its = atlas(os.path.join(TEX, f)); files |= {f.lower(), (s or '').lower()}; stockItems += [n for n, *_ in its]
    check(NAME + '.ats' not in files and NAME + '.dds' not in files, 'file names are new (%d stock atlases)' % len([f for f in os.listdir(TEX) if f.lower().endswith('.ats')]))
    # the game's list = stock atlases first or ours first (load order is the folder's): no name may change its answer
    clash = [(s, resolve(s, names + stockItems)) for s in stockItems if resolve(s, names + stockItems) != resolve(s, stockItems)]
    clash += [(p, resolve(p, stockItems + names)) for row in pics for p in row if resolve(p, stockItems + names) != 'interface/textures/' + p]
    check(not clash, 'every stock name finds the same item with ours loaded, ours find ours, both orders (%d stock items) %s' % (len(stockItems), clash[:4]))
    # 4 classes of the weapon groups
    w = open(os.path.join(R, 'src', 'x64', 'clean', 'own', 'weapons', 'parts', 'weapon_groups.h')).read()
    lists = {k: [int(x) for x in re.search(r'%s\[\] = \{([^}]*)\}' % k, w).group(1).split(',')] for k in ('kAntiShipMissiles', 'kSamMissiles', 'kAirMissiles')}
    want = {**{i: 'kSlim' for i in lists['kAirMissiles']}, **{i: 'kThick' for i in lists['kAntiShipMissiles']}, **{i: 'kSlim' for i in lists['kSamMissiles']}}
    bad = {i: (looks.get(i), l) for i, l in want.items() if looks.get(i) != l}
    check(not bad and set(looks) == set(want), 'every missile class of the weapon groups has its look (%d classes) %s' % (len(want), bad))
    # 5 Lua
    if '--lua' in sys.argv:
        ub = os.path.join(R, '..', 'Battlestation Pacifics', 'MOD', 'tools', 'autotest', 'ub.sh')
        if not os.path.exists(ub): ub = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest\ub.sh'
        cmd = '[ -x luac ] || { cp -r ~/lua51src/lua-5.1.5/src l && make -C l -j8 luac CFLAGS="-O2 -DLUA_USE_LINUX" >/dev/null 2>&1 && cp l/luac .; }; for f in gui_classicons.lua gui_markers.lua; do ./luac -p $f && echo "luac ok $f"; done'
        r = subprocess.run(['bash', ub.replace('\\', '/'), 'big', 'msl_icons', cmd] + [s.replace('\\', '/') for s in SCREENS], capture_output=True, text=True)
        out = r.stdout + r.stderr
        for s in SCREENS: check('luac ok ' + os.path.basename(s) in out, 'luac -p %s (Lua 5.1.5 on big)' % os.path.basename(s))
        if fails and 'luac' in out: print(out[-600:])
    print('check_icons: %d failed' % len(fails)); print('PASS' if not fails else 'FAIL')
    return 1 if fails else 0

if __name__ == '__main__':
    sys.exit(main())
