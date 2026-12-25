"""draught_layer.py - layer "draught" of scale_release_stage (25.12): ships of our own that ride more than 0.7 m off the waterline of their model. STAGED only: no install.
The game lets a hull swim at keel r + deck (1 - r), two point groups of her model and r = Hull.WaterLineRatio (tools/checks/ship_float.py). These three models were put on the
hull of another ship with that ship's r. Numbers: near the drawn waterline, and the draught of the real ship where that is known. ["HackShipHeightAdd"], the field that says it
does this, does nothing: the game reads it into the class and never asks for it (flown 25.12: a trawler and a Kilo with it lie as without). Ships of the sold game and of the
mod base are left as they are (ship_float.py --list shows them).
Row in vehicleclasses.lua itself: see pwships_layer.py. After pwships.
  BSP_STAGE_OUT=<dir> python -B draught_layer.py [--check] [--plant]      python -B draught_layer.py stage|check OUT OVERLAY .. GAME [--plant]"""
import csv, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'checks'))
import ship_float as W, ship_gun_models as S
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE; GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'
LAYER, REL = 'draught', 'scripts/datatables/autoload/vehicleclasses.lua'
RATIO = {968: 0.43, 975: 0.43, 976: 0.43,      # Liberty: 2.06 m too deep, 9.6 m of draught; now 8.1 (real, loaded: 8.5)
         992: 0.41,                            # Kilmuir coaster tanker: 1.14 too deep, 1.4 m of freeboard; now 2.0
         988: 0.34}                            # trawler: 0.84 too high, the screw out of the water; now 0.3


def edit(text, ratio=None):
    for i, v in (ratio or RATIO).items():
        a = text.index('VehicleClass[%d] =' % i); b = text.find('\nVehicleClass[', a); b = len(text) if b < 0 else b
        body, n = re.subn(r'(\["WaterLineRatio"\] = )[0-9.]+', lambda m: m[1] + str(v), text[a:b]); text = text[:a] + body + text[b:]
        if n != 1: raise SystemExit('draught_layer: class %d has %d WaterLineRatio rows' % (i, n))
    return text


def check(dirs, table=None):
    """dirs: first wins"""
    files = S.Files(dirs[-1], dirs[-2::-1]); veh = table or S.read_data(files)[1]; bad = []
    for i, v in RATIO.items():
        c = veh.get(float(i))
        if not isinstance(c, dict): bad.append('D1 no VehicleClass[%d]' % i); continue
        r = c['Hull']['WaterLineRatio']; deep = W.depth(W.outlines(find(dirs, c['Mesh'])), r)
        if r != v: bad.append('D2 class %d has WaterLineRatio %s, not %s' % (i, r, v))
        if abs(deep) > W.NEAR: bad.append('D3 class %d swims %+.2f m off her waterline' % (i, deep))
    return bad


def find(dirs, rel): return next((os.path.join(d, rel) for d in dirs if os.path.exists(os.path.join(d, rel))), None)


def main(a):
    plant = '--plant' in a; only = '--check' in a; a = [x for x in a if x not in ('--plant', '--check')]
    if a and a[0] in ('stage', 'check'): out, dirs = a[1], a[2:]; only = a[0] == 'check'
    elif a: raise SystemExit(__doc__)
    else: out, dirs = os.path.join(STAGE, 'overlay'), [os.path.join(STAGE, 'overlay'), GAME]
    text = open(find(dirs, REL), 'rb').read().decode('latin-1'); p = os.path.join(out, REL); tsv = os.path.join(STAGE, 'files.tsv'); bad = []
    if not only:
        os.makedirs(os.path.dirname(p), exist_ok=True)
        if os.path.exists(p): os.remove(p)                                     # the stage may hold a hard link into the game folder
        open(p, 'wb').write(edit(text).encode('latin-1')); print('written', REL)
    if not a:
        rows = list(csv.DictReader(open(tsv, encoding='utf-8', newline=''), delimiter='\t')); cols = list(rows[0]); mine = [r for r in rows if r[cols[0]].replace('\\', '/').lower() == REL]
        if not only and LAYER not in '+'.join(r[cols[1]] for r in mine).split('+'):
            if mine: mine[0][cols[1]] += '+' + LAYER
            else: mine = [dict({c: 'True' for c in cols}, **{cols[0]: REL, cols[1]: LAYER})]; rows += mine
            with open(tsv, 'w', encoding='utf-8', newline='') as f: w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
        if len(mine) != 1 or LAYER not in mine[0][cols[1]].split('+'): bad.append('D4 files.tsv: %s has the rows %s' % (REL, [r[cols[1]] for r in mine]))
    bad += check(([out] if out not in dirs else []) + dirs); miss = 0
    for b in bad: print('draught_layer:', b)
    if plant:
        for name, i, r in (('Liberty as she was', 968, 0.32), ('the trawler as she was', 988, 0.5)):
            t = S.load_tables([edit(text, {**RATIO, i: r})], ('VehicleClass',))['VehicleClass']; hit = [b for b in check(dirs, t) if b.startswith('D3 class %d ' % i)]; miss += not hit
            print('plant draught %s: %s' % (name, 'caught: ' + hit[0] if hit else 'NOT CAUGHT'))
    print('draught layer: %s' % ('FAIL' if bad or miss else 'PASS')); return int(bool(bad or miss))


def apply():                                                       # build_release.py: the step on the stage BSP_STAGE_OUT
    if main([]): sys.exit('draught_layer: check failed')
def run_checks(plant): return main(['--check'] + (['--plant'] if plant else []))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
