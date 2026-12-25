"""fix_typhoon.py - the Typhoon (class 974, models/ships/ussr/typhoon_ultra.MMOD) shines like chrome in the Tactical Library (libfix 25.12, picture 974_1 of the library sweep).
Its hull is the three LOD subsets of the node U-2501:Bow (the Mid / Stern / Details nodes are 3-vertex leftovers of the template) with the texture TyphoonUltra.dds, a dark grey
side picture; stage 3 / 4 of those subsets are the template's Spec.dds / bump.dds (a glossy specular map, a 64 x 64 bump). The hulls of the same author, akula_ultra / kilo_ultra,
use ShipGrey_spec.dds / ShipFlat_bump.dds on their main hull subsets (5 of 19 each). The same two names here; no pixel of any texture is touched, only two names in the model.
  python -B fix_typhoon.py SRC.MMOD OUT.MMOD        (SRC: the game's models/ships/ussr/typhoon_ultra.MMOD; OUT: models/ships/ussr/typhoon_ultra.MMOD of the layer)
  python -B fix_typhoon.py --check MMOD             exit 1 when a hull subset still carries Spec.dds / bump.dds"""
import os, struct, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'postwar_units', 'converter'))
import mmodio

NODES = ('U-2501:Bow', 'U-2501:Rudder', 'U-2501:RudderB')
HULL = 'typhoonultra.dds'
SWAP = {3: ('Spec.dds', 'ShipGrey_spec.dds'), 4: ('bump.dds', 'ShipFlat_bump.dds')}


def hull_subsets(m):
    res = m.root.one('Resource').kids
    for nm in NODES:
        i = m.byname.get(nm)
        if i is None: continue
        for r in m.items[i]['res']:
            if res[r].name != 'Mesh': continue
            for s in res[r].find('Subset'):
                tx = {struct.unpack_from('<I', k.data, 4 + struct.unpack_from('<I', k.data, 0)[0])[0]: k for k in s.kids if k.name == 'Texture'}
                if 0 in tx and mmodio._str(tx[0].data, 0)[0].lower() == HULL: yield nm, tx


def name_of(k): return mmodio._str(k.data, 0)[0]


def fix(src, out):
    m = mmodio.Model(src); n = 0
    for nm, tx in hull_subsets(m):
        for stage, (old, new) in SWAP.items():
            k = tx.get(stage)
            if k is not None and name_of(k) == old: k.data = struct.pack('<I', len(new)) + new.encode() + struct.pack('<I', stage); n += 1
    if not n: sys.exit('fix_typhoon: nothing to change in %s (already done, or not the Typhoon)' % src)
    os.makedirs(os.path.dirname(os.path.abspath(out)), exist_ok=True); mmodio.save(out, m.root); print('typhoon: %d texture names changed -> %s' % (n, out))


def check(path):
    m = mmodio.Model(path); bad = [(nm, stage, name_of(k)) for nm, tx in hull_subsets(m) for stage, (old, new) in SWAP.items() for k in [tx.get(stage)] if k is not None and name_of(k) == old]
    for b in bad: print('FAIL typhoon hull subset of %s: stage %d is still %s' % b)
    print('TYPHOON SPEC: %s' % ('FAIL' if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--check']: sys.exit(check(a[1]))
    if len(a) != 2: sys.exit(__doc__)
    fix(*a)
