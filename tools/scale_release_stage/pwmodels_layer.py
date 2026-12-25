"""pwmodels_layer.py - layer "pwmodels" of scale_release_stage (25.12): the post-war ships 1955 .. 1958 of tools/postwar_units with new models (tools/postwar_units/shipyard: hull, upper works, fittings
drawn by script, stock fittings of the game, own guns). STAGED only: no install.  After the layers pwships and draught (their outlines are in the new files).
The .mmod and .dds files are data, not in git: PW_YARD/<unit>/models/.. (default D:/BSP_work/pwunits/yard; made by shipyard/build.py, bake.py, weather.py, assemble.py).  Only the ships whose folder is there are done.
Class rows: the platforms get the new guns.  Device rows: a copy of the stock gun's final row with another mesh, at the end of classtables/arcade/deviceclasses.lua, as rows 2060 .. 2063 (the Tactical Library reads that file).
  BSP_STAGE_OUT=<dir> python -B pwmodels_layer.py [--check] [--plant]      python -B pwmodels_layer.py stage|check OUT OVERLAY .. GAME [--plant]
Checks: M1 files there, no other ship lost   M2 the platform carries the new gun, same function as the stock one, its model is a file   M3 every texture named is a file   M4 a slot in the model for every platform, the gun's fire points
M5 she swims within 0.5 m of the drawn waterline   M6 files.tsv names the layer   M7 the arc file has the block measured on the new hull (YARD/<unit>/gun_arcs.lua): run this layer after gunarcs too."""
import csv, os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [os.path.join(os.path.dirname(HERE), 'checks'), os.path.join(os.path.dirname(HERE), 'postwar_units', 'converter')]
import mmodio, ship_float as W, ship_gun_models as S
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE; GAME = os.environ.get('BSP_GAME') or 'C:/BSP/BSP_Source/out/game'; YARD = os.environ.get('PW_YARD') or 'D:/BSP_work/pwunits/yard'
LAYER, NEAR = 'pwmodels', 0.5; VEH, DEV = 'scripts/datatables/autoload/vehicleclasses.lua', 'scripts/datatables/classtables/arcade/deviceclasses.lua'; SND, ARC = 'scripts/datatables/autoload/zz_weapon_sound.lua', 'scripts/datatables/autoload/zz_zz_gun_arcs.lua'
# unit: class, ship file, {platform: device}, {new platform: (copy of, name, list of PlatformDirections)}; GUNS: device: (copied from, mesh, name)
SHIPS = {'petya': (1956, 'models/ships/ussr/petya.mmod', {1: 2060, 2: 2060, 3: 2061, 4: 2061, 21: 2061, 22: 2061, 5: 2062}, {}),
         'black_swan_v2': (1955, 'models/ships/rn/black_swan_v2.mmod', {1: 217, 2: 217, 6: 217}, {6: (1, 'Mount B', 'FORWARD')}),   # three twin 4-inch Mk XIX as built; before two 4.5-inch turrets of the Repulse
         'pc461': (1958, 'models/ships/us/pc461.mmod', {3: 2063}, {}), 'admirable_v2': (1957, 'models/ships/us/admirable_v2.mmod', {}, {})}
BEFORE = {217: 6}      # stock device put in place of
GUNS = {2060: (274, 'models/devices/ussr/pw_ak726.mmod', 'AK-726 turret'), 2061: (8, 'models/devices/ussr/pw_rbu2500.mmod', 'RBU-2500 launcher'), 2062: (65, 'models/devices/ussr/pw_pta40.mmod', 'PTA-40-159 torpedo tubes'), 2063: (8, 'models/devices/us/pw_mousetrap.mmod', 'Mousetrap')}
GUNGREY = {'black_swan_v2': .5}      # GunColor of the class: neutral grey in place of the blue that turned the 4-inch mounts green
FLAG = {'petya': ('sovietflag.tga', 2)}      # ensign (and its size) forced by the class as for the Sovetsky Soyuz: race 7 alone gives the British one
MARK = '-- pwmodels: '


def units(): return [u for u in SHIPS if os.path.isdir(os.path.join(YARD, u, 'models'))]
def find(dirs, rel): return next((os.path.join(d, rel) for d in dirs if os.path.exists(os.path.join(d, rel))), None)
def model_files(u): r = os.path.join(YARD, u); return sorted(os.path.relpath(os.path.join(d, f), r).replace('\\', '/').lower() for d, _, fs in os.walk(os.path.join(r, 'models')) for f in fs)
def guns(us): return sorted({d for u in us for d in SHIPS[u][2].values() if d in GUNS})


def platforms(text, u):
    """the class rows with the new guns"""
    cid, _, P, new = SHIPS[u]; a = text.index('VehicleClass[%d] =' % cid); b = text.find('\nVehicleClass[', a); b = len(text) if b < 0 else b; body = text[a:b]; nl = '\r\n' if '\r\n' in body else '\n'; body = body.replace('\r\n', '\n')
    for slot, (src, name, side) in new.items():
        if re.search(r'\n\t\t\[%d\] = -- %s' % (slot, name), body): continue
        at = body.index('["Platforms"]'); m = re.compile(r'\n\t\t\[%d\] =[^\n]*\n\t\t\{\n.*?\n\t\t\},(?=\n)' % src, re.S).search(body, at); old = re.search(r'\["Name"\] = "([^"]*)"', m[0])[1]
        body = body[:m.end()] + re.sub(r'^\n\t\t\[%d\] =[^\n]*' % src, '\n\t\t[%d] = -- %s (pwmodels)' % (slot, name), m[0]).replace('"%s"' % old, '"%s"' % name) + body[m.end():]
        d = re.compile(r'\["%s"\] = ?\n\t\t\{\n((?:\t\t\t\[\d+\] = \d+,\n)*)' % side).search(body, body.index('["PlatformDirections"]')); body = body[:d.end()] + '\t\t\t[%d] = %d,\n' % (d[1].count('\n') + 1, slot) + body[d.end():]
    if u in FLAG and 'ForcedTexture' not in body:
        m = re.search(r'\n\{\n', body); body = body[:m.end()] + '\t["Flags"] = \n\t{\n\t\t[1] = \n\t\t{\n\t\t\t["ForcedTexture"] = "%s",\n\t\t\t["SizeHorizontal"] = %g,\n\t\t\t["SizeVertical"] = %g,\n\t\t},\n\t},\n' % (FLAG[u][0], FLAG[u][1], FLAG[u][1]) + body[m.end():]
    if u in GUNGREY:
        body, n = re.subn(r'(?m)^(\t+\["GunColor"\] = ?\n\t+\{\n)((?:\t+\[[123]\] = [\d.]+,\n){3})', lambda m: m[1] + re.sub(r'= [\d.]+', '= %g' % GUNGREY[u], m[2]), body)
        if n < 1: raise SystemExit('pwmodels_layer: class %d has no GunColor' % cid)
    at = body.index('["Platforms"]')
    for slot, dev in P.items():
        m = re.compile(r'(\n\t\t\[%d\] =[^\n]*\n\t\t\{\r?\n\t\t\t\["Gun"\] = ?\r?\n\t\t\t\{\r?\n\t\t\t\t\[1\] = )(\d+)(,)' % slot).search(body, at)
        if not m: raise SystemExit('pwmodels_layer: class %d has no platform %d with one gun' % (cid, slot))
        want = GUNS[dev][0] if dev in GUNS else BEFORE[dev]
        if int(m[2]) not in (dev, want): raise SystemExit('pwmodels_layer: platform %d of class %d has device %s, expected %s' % (slot, cid, m[2], want))
        body = body[:m.start()] + m[1] + str(dev) + m[3] + body[m.end():]
    return text[:a] + body.replace('\n', nl) + text[b:]


def devices(text, ids):
    """the device rows at the end of the arcade table"""
    crlf = '\r\n' in text; text = text.replace('\r\n', '\n')
    if MARK in text: text = text[:text.index(MARK)].rstrip('\r\n') + '\n'
    for i in ids:
        if re.search(r'ArcadeTable\[%d\]\s*=' % i, text): raise SystemExit('pwmodels_layer: device %d is taken' % i)
    rows = ''.join('    ArcadeTable[%d] = copy(ArcadeTable[%d])\n    ArcadeTable[%d].Mesh = Platform("%s", "%s")\n    ArcadeTable[%d].Name = "%s"\n    ArcadeTable[%d].Comment = "%s"\n' % (i, GUNS[i][0], i, GUNS[i][1], GUNS[i][1], i, GUNS[i][2], i, GUNS[i][2]) for i in ids)
    text += MARK + 'guns of the post-war ships, final values of the stock gun, only mesh and name differ (pwmodels_layer.py)\ndo\n    local function copy(t)\n        if type(t) ~= "table" then return t end\n        local r = {}\n        for k, x in pairs(t) do r[k] = copy(x) end\n        return r\n    end\n' + rows + 'end\n'
    return text.replace('\n', '\r\n') if crlf else text


def sounds(text, ids):
    """zz_weapon_sound.lua names devices: every row of the stock gun again for its copy"""
    nl = '\r\n' if '\r\n' in text else '\n'; L = [l for l in text.split(nl) if MARK not in l]
    while L and not L[-1]: L.pop()
    return nl.join(L + ['%s   %s%s, as device %d' % (m[0], MARK, GUNS[i][2], GUNS[i][0]) for i in ids for l in L for m in [re.match(r'(D\()%d(,[^)]*\))' % GUNS[i][0], l)] if m for m in [(m[1] + str(i) + m[2],)]]) + nl


def block(cid): return re.compile(r'(?ms)^do -- %d [^\n]*\n.*?^end\n' % cid)
def arc_block(u): p = os.path.join(YARD, u, 'gun_arcs.lua'); return open(p, 'rb').read().decode('ascii').replace('\r\n', '\n') if os.path.exists(p) else None


def arcs(text, us):
    """the arc file of layer gunarcs with the block that was measured on the new hull (YARD/<unit>/gun_arcs.lua)"""
    crlf = '\r\n' in text; text = text.replace('\r\n', '\n')
    for u in us:
        n = arc_block(u); o = block(SHIPS[u][0]).search(text)
        if n and not o: raise SystemExit('pwmodels_layer: the arc file has no block for class %d' % SHIPS[u][0])
        if n: text = text[:o.start()] + n + text[o.end():]
    return text.replace('\n', '\r\n') if crlf else text


def names(path):
    """(slots, fire points, textures) of a model"""
    m = mmodio.Model(path); sl, fi, tx = set(), set(), set()
    for c in m.root.one('Resource').kids:
        if c.name == 'Aux':
            k, o = mmodio._str(c.one('Identifier').data, 0); n = int.from_bytes(c.one('Identifier').data[o:o + 4], 'little'); (sl if k == 'slot' else fi if k == 'fire' else set()).add(n)
        elif c.name.lower() in ('mesh', 'matrixindexedmesh'): tx |= {t for s in mmodio.mesh_parts(c)[2] for _, t in s['tex']}
    return sl, fi, tx


def sound_rows(dirs, i): p = find(dirs, SND); return re.findall(r'(?m)^D\(%d,([^)]*)\)' % i, open(p, 'rb').read().decode('latin-1')) if p else []


def check(dirs, us, tables=None):
    files = S.Files(dirs[-1], dirs[-2::-1]); dev, veh = tables or S.read_data(files); bad = []; tex = lambda t: any(files.get('models/textures/' + os.path.splitext(t)[0] + e) for e in ('.dds', '.tga'))
    a = find(dirs, ARC); a = open(a, 'rb').read().decode('ascii').replace('\r\n', '\n') if a else None
    for u in us:
        if arc_block(u) and (a is None or arc_block(u) not in a): bad.append('M7 %s: the arc file does not have the block of the new hull (run this layer after gunarcs)' % u)
        cid, rel, P, new = SHIPS[u]; c = veh.get(float(cid)); path = files.get(rel)
        if not isinstance(c, dict) or not path: bad.append('M1 %s: class %d or its model %s is not there' % (u, cid, rel)); continue
        for f in model_files(u):
            if not files.get(f): bad.append('M1 %s: %s is not in the data' % (u, f))
        sl, _, tx = names(path); bad += ['M3 %s: texture %s is no file' % (u, t) for t in sorted(tx) if not tex(t)]
        for p in c.get('Platforms', {}):
            if int(p) not in sl: bad.append('M4 %s: no slot %d in the model' % (u, p))
        for slot, (_, _, side) in new.items():
            if float(slot) not in c.get('PlatformDirections', {}).get(side, {}).values(): bad.append('M4 %s: platform %d is not in the list %s' % (u, slot, side))
        for slot, want in P.items():
            g = (c['Platforms'].get(float(slot)) or {}).get('Gun', {}).get(1.0); d = dev.get(g) or {}
            if g != want: bad.append('M2 %s: platform %d has device %s, not %d' % (u, slot, g, want)); continue
            if want not in GUNS: continue
            old = dev.get(float(GUNS[want][0])) or {}; q = files.get(d['Mesh']) if isinstance(d.get('Mesh'), str) else None
            n = sound_rows(dirs, want), sound_rows(dirs, GUNS[want][0])
            if n[0] != n[1]: bad.append('M2 %s: device %d has the sound rows %s, the stock gun %s' % (u, want, *n))
            if d.get('Function') != old.get('Function') or d.get('Bullet') != old.get('Bullet'): bad.append('M2 %s: device %d does not work like device %d' % (u, want, GUNS[want][0]))
            if not q: bad.append('M2 %s: device %d has no model file %s' % (u, want, d.get('Mesh'))); continue
            _, f1, t1 = names(q); f0 = names(files.get(old['Mesh']))[1]; bad += ['M3 %s: texture %s of device %d is no file' % (u, t, want) for t in sorted(t1) if not tex(t)]
            if f0 != f1: bad.append('M4 %s: device %d has the fire points %s, the stock gun %s' % (u, want, sorted(f1), sorted(f0)))
        if u in FLAG and (c.get('Flags', {}).get(1.0, {}).get('ForcedTexture') != FLAG[u][0] or not tex(FLAG[u][0])): bad.append('M2 %s: the class does not force the flag %s, or it is no file' % (u, FLAG[u][0]))
        deep = W.depth(W.outlines(path), c['Hull']['WaterLineRatio'])
        if abs(deep) > NEAR: bad.append('M5 %s swims %+.2f m off her waterline' % (u, deep))
    return bad


def main(a):
    plant = '--plant' in a; only = '--check' in a; a = [x for x in a if x not in ('--plant', '--check')]
    if a and a[0] in ('stage', 'check'): out, dirs = a[1], a[2:]; only = a[0] == 'check'
    elif a: raise SystemExit(__doc__)
    else: out, dirs = os.path.join(STAGE, 'overlay'), [os.path.join(STAGE, 'overlay'), GAME]
    us = units(); bad = [] if us else ['M1 no model folder in %s' % YARD]; rels = [VEH, DEV] + [r for r in (SND, ARC) if find(([out] if out not in dirs else []) + dirs, r)] + [f for u in us for f in model_files(u)]; tsv = os.path.join(STAGE, 'files.tsv'); all_ = ([out] if out not in dirs else []) + dirs
    if not only and us:
        v = open(find(dirs, VEH), 'rb').read().decode('latin-1'); d = open(find(dirs, DEV), 'rb').read().decode('latin-1')
        for u in us: v = platforms(v, u)
        new = {VEH: v.encode('latin-1'), DEV: devices(d, guns(us)).encode('latin-1')} | {f: open(os.path.join(YARD, u, f), 'rb').read() for u in us for f in model_files(u)}
        if SND in rels: new[SND] = sounds(open(find(dirs, SND), 'rb').read().decode('latin-1'), guns(us)).encode('latin-1')
        if ARC in rels: new[ARC] = arcs(open(find(dirs, ARC), 'rb').read().decode('ascii'), us).encode('ascii')
        for rel, b in new.items():
            p = os.path.join(out, rel); os.makedirs(os.path.dirname(p), exist_ok=True)
            if os.path.exists(p): os.remove(p)                                 # the stage may hold a hard link into the game folder
            open(p, 'wb').write(b)
        print('written: %s, %d files, devices %s' % (', '.join(us), len(new), guns(us)))
    if not a:
        rows = list(csv.DictReader(open(tsv, encoding='utf-8', newline=''), delimiter='\t')); cols = list(rows[0]); by = {r[cols[0]].replace('\\', '/').lower(): r for r in rows}
        if not only:
            for rel in rels:
                r = by.get(rel)
                if r is None: r = by[rel] = dict({c: 'True' for c in cols}, **{cols[0]: rel, cols[1]: LAYER}); rows.append(r)
                elif LAYER not in r[cols[1]].split('+'): r[cols[1]] += '+' + LAYER
            with open(tsv, 'w', encoding='utf-8', newline='') as f: w = csv.DictWriter(f, cols, delimiter='\t', lineterminator='\n'); w.writeheader(); w.writerows(rows)
        bad += ['M6 files.tsv: %s does not name the layer' % rel for rel in rels if LAYER not in by.get(rel, {}).get(cols[1], '').split('+')]
    bad += check(all_, us); miss = 0
    for b in bad: print('pwmodels_layer:', b)
    if plant and us:
        import copy
        files = S.Files(all_[-1], all_[-2::-1]); dev, veh = S.read_data(files); u = next(x for x in us if set(SHIPS[x][2].values()) & set(GUNS)) if guns(us) else None
        if u is None: print('no plants: no ship with own guns'); return int(bool(bad))
        cid, rel, P, _ = SHIPS[u]; slot = float(next(iter(P))); g = float(next(iter(P.values())))
        def broken(f): d, v = dict(dev), dict(veh); d[g] = copy.deepcopy(d[g]); v[float(cid)] = copy.deepcopy(v[float(cid)]); f(d, v[float(cid)]); return check(all_, us, (d, v))
        for name, f, want in (('the old gun on the platform', lambda d, v: v['Platforms'][slot]['Gun'].__setitem__(1.0, float(GUNS[int(g)][0])), 'M2'), ('a gun without a model', lambda d, v: d[g].__setitem__('Mesh', 'models/devices/none.mmod'), 'M2'),
                              ('a platform without a slot', lambda d, v: v['Platforms'].__setitem__(77.0, v['Platforms'][slot]), 'M4'), ('another waterline', lambda d, v: v['Hull'].__setitem__('WaterLineRatio', v['Hull']['WaterLineRatio'] * .5), 'M5')):
            hit = [b for b in broken(f) if b.startswith(want)]; miss += not hit; print('plant pwmodels %s: %s' % (name, 'caught: ' + hit[0] if hit else 'NOT CAUGHT'))
    print('pwmodels layer: %s' % ('FAIL' if bad or miss else 'PASS')); return int(bool(bad or miss))


def apply():                                                       # build_release.py: the step on the stage BSP_STAGE_OUT
    if main([]): sys.exit('pwmodels_layer: check failed')
def run_checks(plant): return main(['--check'] + (['--plant'] if plant else []))


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
