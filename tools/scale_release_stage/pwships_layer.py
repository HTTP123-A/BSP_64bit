"""pwships_layer.py - layer "pwships" of scale_release_stage (25.12): two faults of the post-war ships 1955 .. 1958 (tools/postwar_units). STAGED only: no install.
TUBES. The Petya (class 1956) used device 380, a row of the mod base whose model models/devices/ussr/torpedo_ussr.mmod never came with it: no tubes on the ship, and before
f097810fe the game stopped when it loaded the class. Now device 65, the open five-tube mount of the US destroyers: the PTA-40-159 is an open five-tube mount too, and a light
torpedo fits a 1,150 t frigate better than the Long Lance of device 380. The row in vehicleclasses.lua itself, not a zz_*.lua file: the 3D VIEW of the Tactical Library reads
vehicleclasses.lua and deviceclasses.lua only (library_views.h:95).
DECK LINE. The game lets a hull swim between the points "bottomline" and "deckline" of her model (tools/checks/ship_float.py). The converter had put the deck line on the highest
thing near each point, roofs included: 3.1 to 5.5 m too deep, decks under water. Now the deck line of the stock hull the ship was made from (Vampire, class 959), scaled like her
keel line, so she swims as the Vampire does; the .mmod files change in these points only. conv_ship.py does the same now.
  BSP_STAGE_OUT=<dir> python -B pwships_layer.py [--check] [--plant]      python -B pwships_layer.py stage|check OUT OVERLAY .. GAME [--plant]
Checks: the finished class carries the device, it is a torpedo mount and its model is a file; the four ships swim within 0.5 m of the drawn waterline; files.tsv names the
layer. All classes: tools/checks/class_files.py and ship_float.py."""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [os.path.join(os.path.dirname(HERE), 'checks'), os.path.join(os.path.dirname(HERE), 'postwar_units', 'converter')]
import numpy as np
import mmodio, ship_float as W, ship_gun_models as S
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE; GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'
LAYER, REL = 'pwships', 'scripts/datatables/autoload/vehicleclasses.lua'; CLASS, PLATFORM, OLD, DEVICE = 1956, 5, 380, 65
HULLS = {1955: 'models/ships/rn/black_swan_v2.mmod', 1956: 'models/ships/ussr/petya.mmod', 1957: 'models/ships/us/admirable_v2.mmod', 1958: 'models/ships/us/pc461.mmod'}
STOCK = 'models/ships/rn/vampire.mmod'; NEAR = 0.5


def aux(path):
    """{kind: (the bytes of the points, matrix of the item)} of the two outlines, points in the order of the file"""
    m = mmodio.Model(path); res = m.root.one('Resource').kids; out = {}
    for it in m.items:
        for r in it['res']:
            if res[r].name != 'Aux': continue
            k = mmodio._str(res[r].one('Identifier').data, 0)[0].lower()
            if k in ('deckline', 'bottomline'): out.setdefault(k, (bytes(res[r].one('Points').data), it['w']))
    return out


def world(raw, w): return mmodio.xf(np.frombuffer(raw, '<f4').reshape(-1, 3).astype('f8'), w)[:, :3]


def lower(hull, stock):
    """the bytes of the .mmod with the deck line of the stock hull, scaled as the keel line is"""
    h, s = aux(hull), aux(stock); raw, w = h['deckline']; P, T = world(raw, w), world(*s['deckline']); K, KT = world(*h['bottomline']), world(*s['bottomline'])
    if len(P) != len(T) or len(K) != len(KT): raise SystemExit('pwships_layer: %s was not made from %s' % (hull, stock))
    P[:, 1] = T[:, 1] * (K[:, 1].sum() / KT[:, 1].sum()); new = mmodio.xf(P, np.linalg.inv(w))[:, :3].astype('<f4').tobytes(); data = open(hull, 'rb').read()
    if len(new) != len(raw) or data.count(raw) != 1: raise SystemExit('pwships_layer: the deck line of %s is not found once' % hull)
    return data.replace(raw, new)


def edit(text, device=DEVICE, old=OLD):
    """the text with the gun of the tubes changed; the one line [1] = 380 inside the class"""
    a = text.index('VehicleClass[%d] =' % CLASS); b = text.find('\nVehicleClass[', a); b = len(text) if b < 0 else b; body = text[a:b]
    new, n = re.subn(r'(\n\s*\[1\] = )%d(,\s*\n)' % old, lambda m: m[1] + str(device) + m[2], body)
    if n == 0 and re.search(r'\n\s*\[1\] = %d,\s*\n' % device, body): return text      # done before
    if n != 1: raise SystemExit('pwships_layer: %d places with device %d in class %d, expected 1' % (n, old, CLASS))
    return text[:a] + new + text[b:]


def check(dirs, table=None):
    """dirs: first wins; table: VehicleClass to look at instead of the one in the data"""
    files = S.Files(dirs[-1], dirs[-2::-1]); dev, veh = S.read_data(files); c = (table or veh).get(float(CLASS)); bad = []
    if not isinstance(c, dict): return ['P1 no VehicleClass[%d] in the data' % CLASS]
    p = c.get('Platforms', {}).get(float(PLATFORM)) or {}; now = (p.get('Gun') or {}).get(1.0); d = dev.get(now) or {}
    if 'orpedo' not in str(p.get('Name')): bad.append('P1 platform %d of class %d is "%s", not the torpedo tubes' % (PLATFORM, CLASS, p.get('Name')))
    if now != DEVICE: bad.append('P2 the tubes of class %d are device %s, not %d' % (CLASS, now, DEVICE))
    if d.get('Function') != 'TORPEDO': bad.append('P3 device %s is no torpedo mount' % now)
    if not isinstance(d.get('Mesh'), str) or not files.get(d['Mesh']): bad.append('P4 device %s: no model file %s' % (now, d.get('Mesh')))
    for i, rel in HULLS.items() if table is None else ():
        path = find(dirs, rel); deep = W.depth(W.outlines(path), veh[float(i)]['Hull']['WaterLineRatio']) if path else 99.0
        if abs(deep) > NEAR: bad.append('P6 class %d swims %+.2f m off her waterline (%s)' % (i, deep, path))
    return bad


def find(dirs, rel): return next((os.path.join(d, rel) for d in dirs if os.path.exists(os.path.join(d, rel))), None)


def main(a):
    plant = '--plant' in a; only = '--check' in a; a = [x for x in a if x not in ('--plant', '--check')]
    if a and a[0] in ('stage', 'check'): out, dirs = a[1], a[2:]; only = a[0] == 'check'
    elif a: raise SystemExit(__doc__)
    else: out, dirs = os.path.join(STAGE, 'overlay'), [os.path.join(STAGE, 'overlay'), GAME]
    text = open(find(dirs, REL), 'rb').read().decode('latin-1'); tsv = os.path.join(STAGE, 'files.tsv'); bad = []; rels = [REL, *HULLS.values()]
    if not only:
        new = {REL: edit(text).encode('latin-1')} | {rel: lower(find(dirs, rel), find(dirs, STOCK)) for rel in HULLS.values()}
        for rel, b in new.items():
            p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
            if os.path.exists(p): os.remove(p)                                 # the stage may hold a hard link into the game folder
            open(p, 'wb').write(b); print('written', rel)
    if not a:
        rows = list(csv.DictReader(open(tsv, encoding='utf-8', newline=''), delimiter='\t')); cols = list(rows[0]); by = {r[cols[0]].replace('\\', '/').lower(): r for r in rows}
        if not only:
            for rel in rels:
                r = by.get(rel)
                if r is None: r = by[rel] = dict({c: 'True' for c in cols}, **{cols[0]: rel, cols[1]: LAYER}); rows.append(r)
                elif LAYER not in r[cols[1]].split('+'): r[cols[1]] += '+' + LAYER
            with open(tsv, 'w', encoding='utf-8', newline='') as f: w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
        bad += ['P5 files.tsv: %s does not name the layer' % rel for rel in rels if LAYER not in by.get(rel, {}).get(cols[1], '').split('+')]
    bad += check(([out] if out not in dirs else []) + dirs); miss = 0
    for b in bad: print('pwships_layer:', b)
    if plant:
        done = edit(text)
        for name, num, want in (('the device without a model', 380, 'P4'), ('a gun for the tubes', 274, 'P3'), ('the layer left out', 380, 'P2')):
            hit = [b for b in check(dirs, S.load_tables([edit(done, num, DEVICE)], ('VehicleClass',))['VehicleClass']) if b.startswith(want)]; miss += not hit
            print('plant pwships %s: %s' % (name, 'caught: ' + hit[0] if hit else 'NOT CAUGHT'))
        hit = [b for b in check([d for d in dirs if d != out]) if b.startswith('P6')]; ok = len(hit) == len(HULLS); miss += not ok
        print('plant pwships the old deck lines: %s' % ('caught: %d ships, %s' % (len(hit), hit[0]) if ok else 'NOT CAUGHT'))
    print('pwships layer: %s' % ('FAIL' if bad or miss else 'PASS')); return int(bool(bad or miss))


def apply():                                                       # build_release.py: the step on the stage BSP_STAGE_OUT
    if main([]): sys.exit('pwships_layer: check failed')
def run_checks(plant): return main(['--check'] + (['--plant'] if plant else []))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
