"""ship_float.py - does each ship float where her model is drawn (25.12: four post-war ships rode 3 to 5.5 m too deep in a battle, decks under water; the 3D VIEW looked right,
it does not swim)?   python -B tools/checks/ship_float.py [--game DIR] [--layer DIR ...] [--list] [--plant]       exit 0 clean, 1 a FAIL line or a plant missed
The game lets a hull swim at keel r + deck (1 - r) (ShipClass_BuildBuoyancyElements 0x82D040; ships/hydro.h): keel and deck are the point groups "bottomline" and "deckline" of the
model, r = Hull.WaterLineRatio of the class. The water of the model is y = 0, so that height is how deep she sits (below 0: how high).
A mean over the length, metres. Flown 25.12, height of the ship in the game: class 1955 +5.5 here, -5.1 to -5.6 m there, put right -0.2 here, 0 to -0.7 there;
trawler 988 -0.84 here, +0.83 to +0.93 there. Submarines are left out: another law, they lie on the surface as drawn (Kilo: 0.04 m). HackShipHeightAdd does nothing.
FAIL, for a class somebody asks for (class_files.used): her deck line under water; deeper than DEEP or higher than -DEEP; a model of our own (OURS) more than NEAR off. The ships of the sold game and the mod base lie between -2.5 and +2.7 and stay; --list shows all, NOTE = more than NEAR off."""
import argparse, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'postwar_units', 'converter')]
import numpy as np
import class_files as F, class_refs as C, mmodio, ship_gun_models as S
DEEP, NEAR, AWASH = 3.0, 0.7, -0.1                                              # AWASH: the G-5 boat is made with the lowest point of her deck at the water
OURS = re.compile(r'_ultra\.|black_swan_v2|/petya\.|admirable_v2|/pc461\.|/g5_mtb\.')


def outlines(path):
    """{'deckline': points in the axes of the ship, by z; 'bottomline': ..}"""
    m = mmodio.Model(path); res = m.root.one('Resource').kids; out = {}
    for it in m.items:
        for r in it['res']:
            if res[r].name != 'Aux': continue
            kind = mmodio._str(res[r].one('Identifier').data, 0)[0].lower()
            if kind in ('deckline', 'bottomline') and kind not in out:
                p = mmodio.xf(np.frombuffer(res[r].one('Points').data, '<f4').reshape(-1, 3).astype('f8'), it['w'])[:, :3]; out[kind] = p[np.argsort(p[:, 2])]
    return out


def depth(lines, ratio):
    d, k = lines['deckline'], lines['bottomline']; z = np.linspace(max(d[0, 2], k[0, 2]), min(d[-1, 2], k[-1, 2]), 7)[1:-1]
    return float(np.mean(np.interp(z, k[:, 2], k[:, 1]) * ratio + np.interp(z, d[:, 2], d[:, 1]) * (1 - ratio)))


def main():
    a = argparse.ArgumentParser(); a.add_argument('--game', default=F.GAME); a.add_argument('--layer', action='append', default=[]); a.add_argument('--list', action='store_true'); a.add_argument('--plant', action='store_true'); o = a.parse_args()
    f = S.Files(o.game, o.layer); _, veh = S.read_data(f); users = F.used(C.Data(o.layer[::-1], o.game)); files = {}
    for m in f.idx: files.update(m)
    seen = {}; rows = []; no = 0
    for i, c in sorted((k, v) for k, v in veh.items() if isinstance(v, dict) and isinstance(k, float)):
        if c.get('Type') == 'Submarine': continue
        mesh = c.get('Mesh'); ratio = c['Hull'].get('WaterLineRatio') if isinstance(c.get('Hull'), dict) else None
        if not isinstance(mesh, str) or not isinstance(ratio, float): continue
        rel = mesh.replace('\\', '/').lower().strip(); rel = rel if rel in files else 'models/' + rel
        if rel not in files or not rel.startswith('models/ships/'): continue
        if rel not in seen: seen[rel] = outlines(files[rel])
        if len(seen[rel]) < 2: no += 1; continue                                # no outline: the game takes a box
        l = seen[rel]; w = depth(l, ratio); z = l['bottomline'][:, 2]; z = np.linspace(z[0], z[-1], 9)[1:-1]
        rows.append((w, int(i), c.get('Name'), rel, ratio, float(np.interp(z, l['deckline'][:, 2], l['deckline'][:, 1]).min()) - w))
    if len(rows) < 150: sys.exit('SHIP FLOAT: only %d ships were read' % len(rows))
    def wrong(w, i, name, rel, ratio, free): return abs(w) > DEEP or free < AWASH or abs(w) > NEAR and bool(OURS.search(rel))
    bad = [r for r in rows if wrong(*r) and users.get(r[1])]; off = [r for r in rows if abs(r[0]) > NEAR and r not in bad]
    for r in sorted(rows, reverse=True) if o.list else bad: print('%s class %d %s: %+.2f m, deck %.2f m over the water (%s)' % ('FAIL' if r in bad else 'NOTE' if r in off else 'ok  ', r[1], r[2], r[0], r[5], r[3]))
    print('SHIP FLOAT: %d ship classes, %d without outlines, deepest %+.2f, highest %+.2f, %d of others more than %.1f m off; %d FAIL, %s' % (len(rows), no, max(rows)[0], min(rows)[0], len(off), NEAR, len(bad), 'FAIL' if bad else 'PASS'))
    missed = 0
    if o.plant:                                                                 # the fault of 23.12: the deck line on the roofs of the superstructure
        for i, up, what in ((959, 8.0, 'the deck line on the roofs'), (977, 2.5, 'a model of our own on a foreign hull')):
            r = next(x for x in rows if x[1] == i); l = dict(seen[r[3]]); l['deckline'] = l['deckline'] + [0, up, 0]; w = r[0] + up * (1 - r[4]); free = r[5] + up - up * (1 - r[4])
            ok = not wrong(*r) and wrong(w, *r[1:5], free); missed += not ok; print('PLANT %s: %s, class %d: %+.2f m, before %+.2f' % ('ok' if ok else 'MISSED', what, i, w, r[0]))
        r = next(x for x in rows if x[1] == 77); ok = not wrong(*r) and wrong(r[0] + 1.2, *r[1:5], r[5] - 1.2); missed += not ok
        print('PLANT %s: 1.2 m deeper, class 77: deck %+.2f m over the water, before %+.2f' % ('ok' if ok else 'MISSED', r[5] - 1.2, r[5]))
    return 1 if bad or missed else 0


if __name__ == '__main__': sys.exit(main())
