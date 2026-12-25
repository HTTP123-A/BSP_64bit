"""library_check.py - every row of the Tactical Library has a class, a model, and a plane carries only what its model can hold (25.12, libfix: the Sea Fury, class 1954, stopped the game when it
was placed; the AD-2 class it was cloned from was given the multi-rocket device 127, whose eight sub-platforms 20..27 are slot nodes of the Corsair's model and of no other).
  python -B tools/checks/library_check.py [--game DIR] [--layer DIR ...] [--plant]        exit 0 clean, 1 a FAIL line or a plant missed
Data = the game folder with the layers on top (later wins), tables as class_files.py reads them (ship_gun_models.read_data).
Rules (FAIL = the player meets it in the library):
  L1 every VehicleClass of an active row of unitlib.lua (comments taken away) is a class of the tables             (a row of a class that was commented out: the library crashed or showed nothing)
  L2 that class has a Mesh and the file is there
  L3 a plane: every Equipments slot is a slot node of its model, and so is every sub-platform of the device in it (DeviceClass.Platforms[n].platform).
     FAIL for the DefaultEquipment (the game builds it when the plane is placed: class 1954 crashed there, guest fault C0000005 at 0x4C); LATENT for the other loadouts (printed, no fault:
     they are built when a loadout is chosen, and the SU-25, class 887, DefaultEquipment 0, names slots 100..107 that its model does not have)
Rows that are commented out are not looked at: the library does not load them (251 Hiei, 344 Harima, 250 Sekiryu, 342 J7W2, 801 Daring, 425 F-86F-2, 343 R2Y2 are such rows in L20.15)."""
import argparse, copy, os, re, struct, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
sys.path.insert(0, os.path.join(os.path.dirname(HERE), 'postwar_units', 'converter'))
import data_limits as D, ship_gun_models as S, class_files as CF

GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'
LIB = 'scripts/datatables/unitlib.lua'
_slots = {}


def mesh_slots(files, rel):
    """{slot numbers} of the 'slot' aux nodes of an MMOD (None: no file)"""
    import mmodio
    p = files.get(rel) or files.get('models/' + rel.replace('\\', '/').lower().strip(' '))
    if p is None: return None
    if p not in _slots:
        m = mmodio.Model(str(p)); res = m.root.one('Resource').kids; out = set()
        for it in m.items:
            for r in it['res']:
                c = res[r]
                if c.name != 'Aux': continue
                d = c.one('Identifier').data; k = mmodio._str(d, 0)[0]
                if k == 'slot' and len(d) >= 8 + len(k): out.add(struct.unpack_from('<i', d, 4 + len(k))[0])
        _slots[p] = out
    return _slots[p]


def library_ids(text):
    return [int(i) for i in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', D.strip_comments(text))]


def check(ids, veh, dev, there, slots_of):
    """[(id, line)]"""
    out = []; tab = {int(k): v for k, v in veh.items() if isinstance(v, dict) and isinstance(k, float)}
    for i in sorted(set(ids)):
        c = tab.get(i)
        if c is None: out.append((i, 'class %d: a row of the library, and no class of that number' % i)); continue
        name = '%d %s' % (i, c.get('Comment') or c.get('Name'))
        mesh = c.get('Mesh')
        if not (isinstance(mesh, str) and mesh.strip()): out.append((i, 'class %s: no Mesh' % name)); continue
        if not there(mesh): out.append((i, 'class %s: no model file %s' % (name, mesh.strip()))); continue
        if not mesh.lower().replace('\\', '/').startswith('models/planes/'): continue
        have = slots_of(mesh)
        if have is None: continue
        dflt = int(c.get('DefaultEquipment') or 0)
        for e, eq in sorted((c.get('Equipments') or {}).items()):
            tag = '' if int(e) == dflt else 'LATENT '
            for s, row in sorted(eq.items()):
                p = int(row.get('Platform', 0)) if isinstance(row, dict) else 0
                if int(s) not in have: out.append((i, tag + 'class %s: equipment %d slot %d is no slot node of %s' % (name, e, s, mesh)))
                for sub in ((dev.get(float(p)) or {}).get('Platforms') or {}).values():
                    n = int(sub.get('platform', -1)) if isinstance(sub, dict) else -1
                    if n >= 0 and n not in have: out.append((i, tag + 'class %s: equipment %d slot %d carries device %d, whose sub-platform %d is no slot node of %s' % (name, int(e), int(s), p, n, mesh)))
    return out


def plants(ids, veh, dev, there, slots_of):
    """each: one thing made bad -> a FAIL that was not there"""
    base = set(check(ids, veh, dev, there, slots_of)); missed = 0
    plane = next(i for i in sorted(set(ids)) if isinstance(veh.get(float(i)), dict) and str(veh[float(i)].get('Mesh')).lower().startswith('models/planes/') and veh[float(i)].get('Equipments') and int(veh[float(i)].get('DefaultEquipment') or 0) > 0
                 and not any(x[0] == i for x in base))
    ghost = max(ids) + 1

    def has(got, want): return [x for x in got if x not in base and want in x[1]]
    v1 = {k: v for k, v in veh.items() if k != float(plane)}
    v2 = copy.deepcopy(veh); v2[float(plane)]['Mesh'] = 'models/planes/no_such_plane.mmod'
    bare = next(i for i in sorted(set(ids)) if isinstance(veh.get(float(i)), dict) and str(veh[float(i)].get('Mesh')).lower().startswith('models/planes/') and veh[float(i)].get('Equipments') and int(veh[float(i)].get('DefaultEquipment') or 0) > 0
                and not any(x[0] == i for x in base) and 20 not in (slots_of(veh[float(i)]['Mesh']) or {20}))
    v3 = copy.deepcopy(veh); eq = v3[float(bare)]['Equipments']; e1 = eq[float(int(v3[float(bare)].get('DefaultEquipment') or 1))]; e1[sorted(e1)[0]]['Platform'] = 127.0   # the multi-rocket device on a model without the nodes 20..27
    v4 = copy.deepcopy(veh); e1 = v4[float(plane)]['Equipments']; e1 = e1[float(int(v4[float(plane)].get('DefaultEquipment') or 1))]; e1[777.0] = {'Ammo': 1.0, 'Platform': 78.0, 'ReloadTime': 60.0}
    for what, got, want in (('a library row without a class', check(ids + [ghost], veh, dev, there, slots_of), 'no class of that number'),
                            ('the class of a row taken away', check(ids, v1, dev, there, slots_of), 'no class of that number'),
                            ('a model file that is not there', check(ids, v2, dev, there, slots_of), 'no model file'),
                            ('device 127 (nodes 20..27) on plane %d, whose model has none' % bare, check(ids, v3, dev, there, slots_of), 'sub-platform'),
                            ('an equipment slot the model does not have', check(ids, v4, dev, there, slots_of), 'no slot node')):
        hit = has(got, want); missed += not hit; print('PLANT %s: %s (plane %d) -> %s' % ('ok' if hit else 'MISSED', what, plane, hit[0][1][:140] if hit else 'nothing'))
    return missed


def main():
    a = argparse.ArgumentParser(); a.add_argument('--game', default=GAME); a.add_argument('--layer', action='append', default=[]); a.add_argument('--plant', action='store_true'); o = a.parse_args()
    f = S.Files(o.game, o.layer); dev, veh = S.read_data(f); files = {}
    for m in f.idx: files.update(m)
    there = CF.look(files); ids = library_ids(f.text(LIB)); slots_of = lambda mesh: mesh_slots(f, mesh)
    if len(ids) < 300 or len(veh) < 700: sys.exit('LIBRARY CHECK: only %d rows, %d classes: the tables were not read' % (len(ids), len(veh)))
    rows = check(ids, veh, dev, there, slots_of)
    fail = [r for r in rows if not r[1].startswith('LATENT')]
    for i, t in rows: print(t if t.startswith('LATENT') else 'FAIL ' + t)
    print('LIBRARY CHECK: %d rows (%d different classes), %d FAIL, %d latent; %s' % (len(ids), len(set(ids)), len(fail), len(rows) - len(fail), 'FAIL' if fail else 'PASS'))
    missed = plants(ids, veh, dev, there, slots_of) if o.plant else 0
    if o.plant: print('LIBRARY CHECK PLANTS: ' + ('%d missed' % missed if missed else 'all caught'))
    return 1 if fail or missed else 0


if __name__ == '__main__': sys.exit(main())
