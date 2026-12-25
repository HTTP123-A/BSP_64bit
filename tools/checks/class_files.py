"""class_files.py - every model and texture the class tables name is a file of the data, and every gun a unit carries is a device (25.12, the Petya: its torpedo tubes were a row
of the mod base whose model never came with it; no tubes on the ship, and before f097810fe the game stopped when it loaded the class).
  python -B tools/checks/class_files.py [--game DIR] [--layer DIR ...] [--list] [--tsv OUT] [--plant]       exit 0 clean, 1 a FAIL line or a plant missed
Data = the game folder with the layers on top (later wins). Tables as the game builds them: VehicleClass and DeviceClass with the zz_*.lua files (ship_gun_models.read_data), and
RealisticTable, which this release does not load. Names are looked up like the game does: small letters, blanks at the ends off, as it is, then models/ + name; textures by the
rules of model_textures.py. Sounds (SoundEfx) are not looked at.
FAIL = a player can meet it: the body or a gun of a class that a mission script makes, a scene the game can start places, or the Tactical Library shows (unitlib.lua).
LIST = named but asked for by nobody; and the other texture of a camouflage (nothing in scripts or scenes chooses a camouflage by name). Counted; --list shows them.
Our own zz_*.lua files may set a model through a local name (zz_tanker_models.lua), which the reader of the tables does not follow: so every .mmod they write out must exist too.
The 3D VIEW of the library and the films run vehicleclasses.lua and deviceclasses.lua alone, without the zz_*.lua files (library_views.h:95): looked at a second time that way.
A device or class without any Mesh is no fault: tubes inside a submarine, bomb racks."""
import argparse, collections, copy, os, re, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE)
import class_refs as C, data_limits as D, model_textures as T, ship_gun_models as S

GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'
LIB = 'scripts/datatables/unitlib.lua'; REAL = 'scripts/datatables/classtables/realistic/deviceclasses.lua'
# class_refs.py reads the ship and plane words of a scene only; buildings, wrecks, vehicles and yards have their own word lists with numbers of the same VehicleClass table
WORDS = ('vehicleclasses', 'shipclasses', 'planeclasses', 'landfortclasses', 'stationarytypes', 'landvehicleclasses', 'shipyardclasses', 'airfieldclasses', 'waterminetypes')
SCENE = re.compile(r'(?:Count = I (-?\d+) ;\s*SquadSize = I \d+ ;\s*)?=\s*E\s+(\w+)\s*:\s*"?([^\s;"]+)', re.I)
KNOWN = {}   # {class: why it stays}: faults of the sold game that are not repaired; printed every time


def words(data):
    """{list: {word: class id}} of global.enums, as class_refs.enums, for all lists of WORDS"""
    keep = C.CLASS_ENUMS; C.CLASS_ENUMS = WORDS
    try: return C.enums(data)
    finally: C.CLASS_ENUMS = keep


def used(data):
    """{class id: {who asks for it}}"""
    out = collections.defaultdict(set)
    for rel in data.names('scripts/', '.lua'):
        if '/datatables/' in rel: continue
        t = D.strip_comments(data.text(rel))
        for what, makes, pat in C.LUA:
            for m in pat.finditer(t) if makes else ():
                for g in m.groups(): out[int(g)].add(rel)
    known, start = words(data), C.can_start(data)
    for rel in data.names('universe/scenes/', '.scn'):
        if not start(rel): continue
        for m in SCENE.finditer(data.text(rel)):
            i = known.get(m[2].lower(), {}).get(m[3].lower())
            if i and m[1] != '0': out[i].add(rel)
    for i in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', D.strip_comments(data.text(LIB))): out[int(i)].add('Tactical Library')
    return out


def look(files):
    folders, exts = T.rules()
    def there(name):
        n = name.replace('\\', '/').lower().strip(' ')
        return n in files or 'models/' + n in files if n.endswith('.mmod') else T.find(files, name, folders, exts)[0] is not None
    return there


def check(dev, veh, real, users, there):
    """[(FAIL or LIST, class id, line)]"""
    out = []; lost = {}
    for i, d in dev.items():
        if isinstance(d, dict) and isinstance(d.get('Mesh'), str) and d['Mesh'].strip() and not there(d['Mesh']): lost[i] = d['Mesh']
    carried = collections.defaultdict(set)
    for i, c in sorted((k, v) for k, v in veh.items() if isinstance(v, dict) and isinstance(k, float)):
        who = sorted(users.get(int(i), ())); sev = 'FAIL' if who else 'LIST'; name = '%d %s' % (i, c.get('Comment') or c.get('Name')); by = ' | %s' % (', '.join(who[:3]) + (' and %d more' % (len(who) - 3) if len(who) > 3 else '') or 'nobody asks for it')
        def say(s, t): out.append((s, int(i), 'class %s: %s%s' % (name, t, by)))
        if isinstance(c.get('Mesh'), str) and c['Mesh'].strip() and not there(c['Mesh']): say(sev, 'no model %s' % c['Mesh'].strip())
        if isinstance(c.get('SMIcon'), str) and c['SMIcon'].strip() and not there(c['SMIcon']): say(sev, 'no picture %s' % c['SMIcon'])
        for pn, pl in (c.get('Platforms') or {}).items():
            for g in ((pl.get('Gun') or {}) if isinstance(pl, dict) else {}).values():
                if not isinstance(g, float): continue
                carried[g].add(int(i))
                if g not in dev: say(sev, 'platform %d carries device %d, which is in no table' % (pn, g))
                elif g in lost: say(sev, 'platform %d carries device %d without a model: %s' % (pn, g, lost[g]))
        for kind in ('Camo', 'Camos'):
            for n, cm in (c.get(kind) or {}).items():
                for r in ((cm.get('TextureRemaps') or {}) if isinstance(cm, dict) else {}).values():
                    t = r.get(2.0) if isinstance(r, dict) else None
                    if isinstance(t, str) and not there(t): say('LIST', 'camouflage %d: no texture %s' % (n, t))
        for fl in (c.get('Flags') or {}).values():
            t = fl.get('ForcedTexture') if isinstance(fl, dict) else None
            if isinstance(t, str) and t.strip() and not there(t): say(sev, 'no flag texture %s' % t)
    out += [('LIST', int(i), 'device %d: no model %s | no unit carries it' % (i, m)) for i, m in sorted(lost.items()) if not carried[i]]
    out += [('LIST', int(i), 'device %d (realistic table, not loaded): no model %s' % (i, d['Mesh'])) for i, d in sorted(real.items())
            if isinstance(d, dict) and isinstance(d.get('Mesh'), str) and d['Mesh'].strip() and not there(d['Mesh']) and i not in lost]
    return out


def written(srcs, there):
    """{file: text} -> a line for each model a file names that is not there"""
    return [('FAIL', 0, '%s names a model that is not there: %s' % (rel, m)) for rel, t in sorted(srcs.items()) for m in sorted(set(re.findall(r'"([^"\n]+\.mmod)\s*"', D.strip_comments(t)))) if not there(m)]


def plants(dev, veh, real, users, files):
    """each: one thing made bad in the real tables -> a FAIL line that was not there"""
    base = {x for x in check(dev, veh, real, users, look(files)) if x[0] == 'FAIL'}; missed = 0
    ship = next(i for i, c in sorted(veh.items()) if isinstance(c, dict) and users.get(int(i)) and str(c.get('Mesh')).startswith('models/ships/') and any(isinstance(p, dict) and any((dev.get(g) or {}).get('Mesh') for g in (p.get('Gun') or {}).values()) for p in (c.get('Platforms') or {}).values()))
    c = veh[ship]; pn, gun = next((n, g) for n, p in c['Platforms'].items() for g in (p.get('Gun') or {}).values() if (dev.get(g) or {}).get('Mesh'))
    def without(name): n = name.replace('\\', '/').lower().strip(' '); return {k: v for k, v in files.items() if k not in (n, 'models/' + n)}
    def other(g): v = dict(veh); v[ship] = copy.deepcopy(c); v[ship]['Platforms'][pn]['Gun'][1.0] = g; return v
    for what, got, want in (('the file of a gun taken away', check(dev, veh, real, users, look(without(dev[gun]['Mesh']))), 'device %d without a model' % gun),
                            ('the file of a hull taken away', check(dev, veh, real, users, look(without(c['Mesh']))), 'class %d ' % ship),
                            ('a gun that is in no table', check(dev, other(9999.0), real, users, look(files)), 'device 9999'),
                            ('the tubes of the Petya of L20.14 (device 380)', check(dev, other(380.0), real, users, look(files)), 'device 380 without a model')):
        hit = [x for x in got if x[0] == 'FAIL' and x not in base and want in x[2]]; missed += not hit; print('PLANT %s: %s -> %s' % ('ok' if hit else 'MISSED', what, hit[0][2][:150] if hit else 'nothing'))
    ok = len(written({'zz_x.lua': 'c["Mesh"] = "models/ships/us/no_such_hull.mmod" -- "models/old.mmod"'}, look(files))) == 1; missed += not ok; print('PLANT %s: a layer file that names a hull we do not have' % ('ok' if ok else 'MISSED'))
    quiet = check(dev, veh, real, {}, look(files)); ok = not any(x[0] == 'FAIL' for x in quiet); missed += not ok; print('PLANT %s: what nobody asks for is a list, no fault' % ('ok' if ok else 'MISSED'))
    return missed


def main():
    a = argparse.ArgumentParser(); a.add_argument('--game', default=GAME); a.add_argument('--layer', action='append', default=[]); a.add_argument('--list', action='store_true'); a.add_argument('--tsv'); a.add_argument('--plant', action='store_true'); o = a.parse_args()
    f = S.Files(o.game, o.layer); dev, veh = S.read_data(f); files = {}
    for m in f.idx: files.update(m)
    real = S.load_tables([f.text(REAL)], ('RealisticTable',))['RealisticTable']; users = used(C.Data(o.layer[::-1], o.game)); rows = check(dev, veh, real, users, look(files)) + written({r: f.text(r) for r in f.all_rel('scripts/datatables/autoload/zz_') if r.endswith('.lua')}, look(files))
    bare = S.load_tables([f.text('scripts/datatables/autoload/vehicleclasses.lua')], ('VehicleClass',))['VehicleClass']; seen = {r[1:] for r in rows}
    rows += [(s, i, t + ' | in the 3D VIEW') for s, i, t in check(dev, bare, {}, {i: w & {'Tactical Library'} for i, w in users.items()}, look(files)) if s == 'FAIL' and (i, t) not in seen]
    if len(dev) < 500 or len(veh) < 700 or len(users) < 200: sys.exit('CLASS FILES: only %d devices, %d classes, %d of them asked for: the tables were not read' % (len(dev), len(veh), len(users)))
    n = collections.Counter(r[0] for r in rows); fail = [r for r in rows if r[0] == 'FAIL' and r[1] not in KNOWN]
    for s, i, t in rows:
        if s == 'FAIL' or o.list: print(s if i not in KNOWN or s == 'LIST' else 'KNOWN', t + (' | ' + KNOWN[i] if i in KNOWN and s == 'FAIL' else ''))
    if o.tsv: open(o.tsv, 'w', encoding='utf-8', newline='\n').write(''.join('%s\t%d\t%s\n' % r for r in rows))
    print('CLASS FILES: %d devices (%d in the other mode), %d classes, %d of them asked for; %d FAIL, %d known, %d named by nobody\'s unit; %s' % (len(dev), len(real), len(veh), len(users), len(fail), n['FAIL'] - len(fail), n['LIST'], 'FAIL' if fail else 'PASS'))
    missed = plants(dev, veh, real, users, files) if o.plant else 0
    if o.plant: print('CLASS FILES PLANTS: ' + ('%d missed' % missed if missed else 'all caught'))
    return 1 if fail or missed else 0


if __name__ == '__main__': sys.exit(main())
