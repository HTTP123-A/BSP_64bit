"""model_textures (errskin, 24.12): every texture name in every model of the data is found by the game's own lookup; a name it does not find shows error.tga.
  python -B tools/checks/model_textures.py [--game DIR] [--layer DIR ...] [--only DIR] [--tsv OUT] [--baseline TSV] [--with-layer] [--plant]
Data = the game folder with the layers on top (later wins, any case). --only: judge only the models of that layer (they are still looked up in the whole data).
--with-layer: judge the data as tools/scale_release_stage/texname_layer.py leaves it (player.py: the game folder may hold data from before the layer).
The rules are read out of the source, not copied: lookup = src/game/core/vfs_asset/src/vfsa_r4_3_resolve.h (0xBDDC80), its folders and extensions =
the group "textures" of vfsa_738360_tab.h. In short: small letters, '\\' -> '/', blanks at both ends off; the name as it is; then it must hold a '.'
after the last '/' (the FIRST one counts) and the text behind it must be one of the extensions (dds, tga); then folder + name, folder + name without its
path, both also with the other extension. A name without extension is never looked for in a folder: 22.12 "ZeroHD", "DauntlessHD" -> ERROR on every Zero and SBD.
Kinds: no_extension, bad_extension, no_file, unreadable. Baseline (model_textures_baseline.tsv, kind + name): faults of the mod base / sold game, counted,
not failed. A name of our own never goes in there: repair the model (tools/scale_release_stage/texname_layer.py) or add the file."""
import argparse, os, re, struct, sys, tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'
SRC = REPO + '/src/game/core/vfs_asset/src/'
BASELINE = HERE + '/model_textures_baseline.tsv'


def rules():
    """(folders in the order of the game, extensions) of the group "textures", from the registration table + the texts in addresses.h"""
    tab = open(SRC + 'vfsa_738360_tab.h', encoding='utf-8').read(); adr = open(REPO + '/src/x64/clean/own/exe/addresses.h', encoding='utf-8').read()
    text = {m[1]: m[2] for m in re.finditer(r'uint32_t (\w+) = 0xCF[EF]\w+;\s+// \? auto: text "([^"]*)"', adr)}
    text.update({m[1]: m[2] for m in re.finditer(r'uint32_t (\w+) = 0xCE8\w+;\s+// \? auto: text "([^"]*)"', adr) if m[1] not in text})
    slot, folders, exts = {}, [], []
    for m in re.finditer(r'\{(\d), (\d), (\d), ::game::exe::(?:var::text|fn::scene)::(\w+), \d+u\}', tab):
        kind, a, b, name = int(m[1]), int(m[2]), int(m[3]), m[4]
        if kind < 2: slot[a] = name
        elif kind == 2 and slot.get(a) == 'textures' and name in ('VFS_RegisterSearchDirectory', 'VFS_RegisterSearchExtension'):
            (folders if name.endswith('Directory') else exts).append(slot[b])
    lost = [n for n in folders + exts if n not in text]
    if lost: sys.exit('model_textures: no text in addresses.h for ' + ', '.join(lost))
    folders = [text[n].strip().replace(' ', '/').lower() + '/' for n in folders]; exts = [text[n].lower() for n in exts]       # the comment writes '\\' as a blank
    if sorted(exts) != ['dds', 'tga'] or 'models/textures/' not in folders or len(folders) < 20: sys.exit('model_textures: cannot read the search rules: %s %s' % (exts, folders))
    return folders, exts


class Data:
    def __init__(self, roots):
        self.files = {}
        for r in roots:
            if not os.path.isdir(r): sys.exit('model_textures: no folder ' + r)
            for d, _, fs in os.walk(r):
                rel = os.path.relpath(d, r).replace('\\', '/'); rel = '' if rel == '.' else rel.lower() + '/'
                for f in fs: self.files[rel + f.lower()] = d + '/' + f


def find(files, name, folders, exts):
    """(file, '') or (None, kind)"""
    n = name.lower().replace('\\', '/').strip(' ')
    if n in files: return n, ''
    slash = n.rfind('/'); dot = n.find('.', max(slash, 0))
    if dot <= 0: return None, 'no_extension'
    stem, base, ext = n[:dot], n[slash + 1:dot], n[dot + 1:]
    if ext not in exts: return None, 'bad_extension'
    for x in [ext] + [e for e in exts if e != ext]:
        for p in ([''] if x != ext and stem != base else []) + folders:          # the empty folder: only for the other extension of a name with a path
            if stem != base and p + stem + '.' + x in files: return p + stem + '.' + x, ''
        for p in folders:
            if p + base + '.' + x in files: return p + base + '.' + x, ''
    return None, 'no_file'


CONTAINERS = {'mmod': 4, 'resource': 0, 'hierarchy': 0, 'item': 0, 'mesh': 4, 'matrixindexedmesh': 4, 'skinedmesh': 4, 'aux': 0}   # tools/mod/validate/mmodio.py
MESHES = ('mesh', 'matrixindexedmesh', 'skinedmesh')


def texture_chunks(f, end, parent=None):
    """(name, slot) of every Texture chunk; reads only the heads, jumps over vertices and hierarchy"""
    while f.tell() < end:
        n = struct.unpack('<I', f.read(4))[0]
        if n > 64: raise ValueError('chunk name of %d bytes at %d' % (n, f.tell() - 4))
        key = f.read(n).decode('cp1252').lower(); size = struct.unpack('<I', f.read(4))[0]; stop = f.tell() + size
        if stop > end: raise ValueError('chunk %s runs over its parent' % key)
        if key == 'subset' and parent in MESHES:
            f.seek(20, 1); f.seek(struct.unpack('<I', f.read(4))[0], 1); yield from texture_chunks(f, stop, key)
        elif key == 'texture':
            m = struct.unpack('<I', f.read(4))[0]; name = f.read(m).decode('cp1252'); yield name, struct.unpack('<I', f.read(4))[0]
        elif key in ('mmod', 'resource') + MESHES and not (key in MESHES and parent != 'resource') and not (key == 'resource' and parent == 'item'):
            f.seek(CONTAINERS[key], 1); yield from texture_chunks(f, stop, key)
        f.seek(stop)


def model_names(path):
    with open(path, 'rb') as f: return sorted(set(texture_chunks(f, os.path.getsize(path))))


def scan(data, only=None):
    """rows (kind, name, slots, model) + the number of models and names"""
    folders, exts = rules(); rows, models, names, seen = [], 0, set(), {}
    for rel, path in sorted(data.files.items()):
        if not rel.endswith('.mmod') or (only is not None and rel not in only): continue
        models += 1; bad = {}
        try:
            for name, slot in model_names(path):
                names.add(name.lower())
                if name not in seen: seen[name] = find(data.files, name, folders, exts)
                if not seen[name][0]: bad.setdefault((seen[name][1], name), []).append(slot)
        except (ValueError, struct.error, UnicodeDecodeError) as e: bad[('unreadable', str(e))] = []
        rows += [(k, n, ','.join(map(str, sorted(set(s)))), rel) for (k, n), s in sorted(bad.items())]
    return rows, models, len(names)


def slip(data, name):
    """the file is in the data, only the name in the model is wrong"""
    folders, exts = rules(); n = name.strip(' ').rstrip('.').lower().replace('\\', '/')
    return any(find(data.files, c + '.dds', folders, exts)[0] for c in {n, n.split('.')[0]} if c)


def plant(data):
    """one good model with one name each made bad (2 slips, 1 missing file), one good spelling that must pass"""
    folders, exts = rules()
    for rel, path in sorted(data.files.items()):
        if rel.startswith('models/planes/') and rel.endswith('.mmod'):
            good = [n for n, s in model_names(path) if s == 0 and n.lower().endswith('.tga') and find(data.files, n, folders, exts)[0]]
            if good: break
    else: print('PLANT: no good model'); return 1
    name = good[0]; raw = open(path, 'rb').read(); miss = 0; old = struct.pack('<I', len(name)) + name.encode('cp1252'); b = name[:-4]
    for label, new, want in (('name without extension', b.ljust(len(name)), 'no_extension'), ('a file that is not there', ('zz' + name[2:]) if len(name) > 6 else 'zz.tga', 'no_file'),
                             ('wrong extension', b + '.png', 'bad_extension'), ('capital letters', name.upper(), None)):
        with tempfile.TemporaryDirectory() as t:
            p = t + '/' + os.path.basename(path); open(p, 'wb').write(raw.replace(old, struct.pack('<I', len(new)) + new.encode('cp1252')))
            d = Data([]); d.files = dict(data.files); d.files[rel] = p; rows, _, _ = scan(d, {rel}); hit = [r for r in rows if r[1] == new]
        ok = bool(hit) and hit[0][0] == want if want else not hit
        miss += not ok; print('PLANT %s: %s "%s" in %s -> %s' % ('ok' if ok else 'MISSED', label, new, rel, hit[0][0] if hit else 'found'))
    return miss


def main():
    a = argparse.ArgumentParser(); a.add_argument('--game', default=GAME); a.add_argument('--layer', action='append', default=[]); a.add_argument('--only'); a.add_argument('--tsv')
    a.add_argument('--baseline', default=BASELINE); a.add_argument('--with-layer', action='store_true'); a.add_argument('--plant', action='store_true'); o = a.parse_args()
    data = Data([o.game] + o.layer)
    if o.plant and plant(data): print('model_textures FAIL: a plant was not caught'); return 1
    only = {k for k in Data([o.only]).files} if o.only else None
    rows, models, names = scan(data, only); base = set()
    if o.with_layer: rows = [r for r in rows if not (r[0] == 'no_extension' and slip(data, r[1]))]     # the rule of texname_layer.py
    if os.path.isfile(o.baseline): base = {tuple(l.split('\t')[:2]) for l in open(o.baseline, encoding='utf-8').read().splitlines() if l and l[0] != '#'}
    new, known = [], []
    for r in rows: (known if (r[0], r[1].lower()) in base else new).append(r)
    if o.tsv:
        with open(o.tsv, 'w', encoding='utf-8', newline='\n') as f:
            f.write('state\tkind\ttexture\tslots\tmodel\n' + ''.join('%s\t%s\n' % (s, '\t'.join(r)) for s, l in (('FAIL', new), ('known', known)) for r in l))
    for r in new: print('FAIL %s "%s" (slot %s) in %s' % r)
    print('model_textures %s: %d models, %d texture names; %d models with %d names the game does not find; %d known names of the base data in %d models' % (
        'FAIL' if new else 'PASS', models, names, len({r[3] for r in new}), len({r[1].lower() for r in new}), len({r[1].lower() for r in known}), len({r[3] for r in known})))
    return 1 if new else 0


if __name__ == '__main__': sys.exit(main())
