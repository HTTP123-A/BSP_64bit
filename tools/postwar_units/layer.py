r"""layer.py - data layer "postwar_units" of scale_release_stage (B20.11 pwunits, 23.12): the 12 post-war MMODs as real units.
  python -B layer.py apply --stage STAGE [--game GAME] [--private]     (a step of build_release.py, before layer 22 loc)
  python -B layer.py check --stage STAGE [--game GAME] [--plant]
What it adds to STAGE\overlay (units.py: ids, weapons, names, translations):
  models\...\<unit>.mmod + models\textures\pw_<unit>_c.dds   from D:\BSP_work\pwunits\mmod (fix_models.py: slots on the guns, props at the hull bottom)
  scripts\datatables\autoload\vehicleclasses.lua   + VehicleClass[1950..] = clone of the template's class (README of the mmod folder), own name, mesh,
                                                     race, size, speed, HP, weapons (Platforms / PlatformDirections / Equipments; stock devices only)
  universe\library\global.enums                    + the enum name in VehicleClasses and in ShipClasses / PlaneClasses / LandVehicleClasses
  scripts\datatables\unitlib.lua                   + an entry after the template's (its pictures), description = lockit key
  shipnames.lua                                    + the ship names of each new ship class
  lockit\englishauthentic.lan                      + FE.unitlib_pw_<unit>_name / _d1; postwar_units_loc_rows\<code>.tsv = ja, zh-TW, th, vi for layer 22
  files.tsv (layer column postwar_units), before\ (game files replaced for the first time), postwar_units_input\ (the input of every edited file)
PRIVATE units (units.py private=True: t34_85, junk_cn) only with --private (or env BSP_PW_PRIVATE=1), and then never in a stage inside a git work tree.
No new device rows: every weapon is a stock device id (checked to exist).
Checks P0-P9 (check, with --plant every plant must be caught):
  P0 private units only with the flag, stage outside git      P1 class ids new + unique, enum names unique, enum id = class id
  P2 every mesh path of a new class exists (overlay or game), every texture the MMOD names exists, <= 6 vertex streams per mesh
  P3 the class against its MMOD: every platform / equipment slot is a slot aux, every movie camera an aux camera, every Note of the template MMOD
     the class names is a Note of the new MMOD, every damage MshCategory is in the MMOD
  P4 every device id of a new class is a device of the arcade table      P5 unitlib entry + ship names of every new ship
  P6 lockit: English records + a translation in all 4 languages (loc rows, or the language .lan when the stage has layer 22)
  P7 files.tsv lists every file of the layer, inputs kept       P8 lua_index_check.py of the tree passes on the overlay (B20.9 menu stop)
"""
import argparse, hashlib, os, re, shutil, struct, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__))
sys.path.insert(0, HERE)
import units as U
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, os.path.join(REPO, 'tools', 'loc'))
import lan
sys.path.insert(0, os.path.join(U.MMOD_SRC, 'tools'))

LAYER = 'postwar_units'
INPUT = 'postwar_units_input'
ROWS = 'postwar_units_loc_rows'
VC = 'scripts/datatables/autoload/vehicleclasses.lua'
ENUMS = 'universe/library/global.enums'
UNITLIB = 'scripts/datatables/unitlib.lua'
SHIPNAMES = 'shipnames.lua'
EN_LAN = 'lockit/englishauthentic.lan'
DEV = 'scripts/datatables/classtables/arcade/deviceclasses.lua'
LANGS = [('ja', 'bsp_ja'), ('zh-TW', 'bsp_zh_tw'), ('th', 'bsp_th'), ('vi', 'bsp_vi')]
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'


def rd(p): return open(p, 'rb').read().decode('latin1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'wb').write(t.encode('latin1') if isinstance(t, str) else t)
def md5(p): return hashlib.md5(open(p, 'rb').read()).hexdigest()


def stage_file(ov, rel):
    for root in (ov, GAME):
        p = os.path.join(root, rel)
        if os.path.exists(p): return p
        d = os.path.dirname(p)   # the game's case may differ
        if os.path.isdir(d):
            for f in os.listdir(d):
                if f.lower() == os.path.basename(p).lower(): return os.path.join(d, f)
    return None


def in_git(p):
    p = os.path.abspath(p)
    while True:
        if os.path.exists(os.path.join(p, '.git')): return p
        q = os.path.dirname(p)
        if q == p: return None
        p = q


def private_flag(argv=None):
    return '--private' in (argv or sys.argv) or os.environ.get('BSP_PW_PRIVATE') == '1'


# ------------------------------------------------------------------ Lua text of a class
def class_block(vc, cid):
    """text of VehicleClass[cid] (a commented-out --[[ ... ]] class too: returned without the comment marks)"""
    m = re.search(r'^(--\[\[)?VehicleClass\[%d\]\s*=[^\n]*\n' % cid, vc, re.M)
    if not m: raise SystemExit('postwar_units: no VehicleClass[%d] in the input' % cid)
    end = re.compile(r'^\}\]\]' if m.group(1) else r'^\}', re.M).search(vc, m.end())
    body = vc[m.start() + (4 if m.group(1) else 0):end.start() + 1]
    return body.replace('\r\n', '\n')


def key_span(block, key):
    """(start of the line, end incl. the trailing comma) of the top-level key, or None"""
    m = re.search(r'^(\t|    )\["%s"\]\s*=\s*' % re.escape(key), block, re.M)
    if not m: return None
    i = m.end()
    if block[i] in '{' or block.startswith('Platform(', i) or block[i] == '\n':
        j = i
        while block[j] not in '{(': j += 1
        op = block[j]; cl = '}' if op == '{' else ')'; depth = 0; k = j; s = False
        while True:
            c = block[k]
            if c == '"': s = not s
            elif not s:
                if c == op: depth += 1
                elif c == cl:
                    depth -= 1
                    if depth == 0: break
            k += 1
        k += 1
        if block[k:k + 1] == ',': k += 1
        return m.start(), k
    e = block.index('\n', i)
    return m.start(), e


def set_key(block, key, value):
    """value = Lua text (a table text starts with '{'); a missing key goes before the closing brace"""
    line = '\t["%s"] = %s,' % (key, value)
    sp = key_span(block, key)
    if sp: return block[:sp[0]] + line + block[sp[1]:]
    k = block.rindex('\n}')
    return block[:k] + '\n' + line + block[k:]


def drop_key(block, key):
    sp = key_span(block, key)
    if not sp: return block
    e = sp[1] + 1 if block[sp[1]:sp[1] + 1] == '\n' else sp[1]
    return block[:sp[0]] + block[e:]


def lua_num(x): return ('%.6f' % x).rstrip('0').rstrip('.') if isinstance(x, float) else str(x)


def lua_list(vals, ind):
    return '\n%s{\n%s%s}' % (ind, ''.join('%s\t[%d] = %s,\n' % (ind, i + 1, lua_num(v)) for i, v in enumerate(vals)), ind)


def ship_platforms(u):
    I = '\t\t'; out = ['\n\t{']
    for n in sorted(u['platforms']):
        dev, name, arc, main, rest, vmax = u['platforms'][n]
        wl = ''.join('%s\t\t[%d] = \n%s\t\t{\n%s\t\t\t["MaxHorzAngle"] = %s,\n%s\t\t\t["MaxVertAngle"] = %s,\n%s\t\t\t["MinHorzAngle"] = %s,\n%s\t\t\t["MinVertAngle"] = %s,\n%s\t\t},\n'
                     % (I, k + 1, I, I, lua_num(hi), I, lua_num(round(vmax * U.PI / 180, 6)), I, lua_num(lo), I, lua_num(-0.087266 if vmax else 0.0), I)
                     for k, (lo, hi) in enumerate(U.ARCS[arc]))
        out.append('%s[%d] = -- %s (pwunits)\n%s{\n%s\t["Gun"] = \n%s\t{\n%s\t\t[1] = %d,\n%s\t},\n%s%s\t["Name"] = "%s",\n%s\t["RestAngles"] = \n%s\t{\n%s\t\t[1] = %s,\n%s\t\t[2] = 0.034907,\n%s\t},\n%s\t["Windows"] = \n%s\t{\n%s%s\t},\n%s},'
                   % (I, n, name, I, I, I, I, dev, I, ('%s\t["MainPlatform"] = true,\n' % I) if main else '', I, name, I, I, I, lua_num(rest), I, I, I, I, wl, I, I))
    out.append('\t}')
    return '\n'.join(out)


def directions(u):
    side = {'FORWARD': ('fwd', 'all', 'fixed'), 'AFT': ('aft', 'all', 'stern'), 'LEFT': ('port', 'all'), 'RIGHT': ('stbd', 'all')}
    out = ['\n\t{']
    for k in ('AFT', 'FORWARD', 'LEFT', 'RIGHT'):
        ns = [n for n in sorted(u['platforms']) if u['platforms'][n][2] in side[k]]
        out.append('\t\t["%s"] = \n\t\t{\n%s\t\t},' % (k, ''.join('\t\t\t[%d] = %d,\n' % (i + 1, n) for i, n in enumerate(ns))))
    out.append('\t}')
    return '\n'.join(out)


def plane_platforms(u):
    I = '\t\t'; out = ['\n\t{']; bomb = {}
    for eq in u['equip']:
        for s, d in eq.items(): bomb.setdefault(s, []).append(d)
    for n in sorted(set(u['guns']) | set(bomb)):
        if n in u['guns']:
            side = 0.006981 if n in (2, 4, 6) else -0.006981
            out.append('%s[%d] = \n%s{\n%s\t["ForwardAim"] = 300,\n%s\t["Gun"] = \n%s\t{\n%s\t\t[1] = %d,\n%s\t},\n%s\t["Name"] = "",\n%s\t["PilotFires"] = true,\n%s\t["UseBayDoor"] = false,\n'
                       '%s\t["Windows"] = \n%s\t{\n%s\t\t[1] = \n%s\t\t{\n%s\t\t\t["MaxHorzAngle"] = %s,\n%s\t\t\t["MaxVertAngle"] = 0,\n%s\t\t\t["MinHorzAngle"] = %s,\n%s\t\t\t["MinVertAngle"] = 0,\n%s\t\t},\n%s\t},\n%s},'
                       % (I, n, I, I, I, I, I, u['guns'][n], I, I, I, I, I, I, I, I, I, lua_num(side), I, I, lua_num(side), I, I, I, I))
        else:
            gl = ''.join('%s\t\t[%d] = %d,\n' % (I, i + 1, d) for i, d in enumerate(sorted(set(bomb[n]))))
            out.append('%s[%d] = \n%s{\n%s\t["DefaultGun"] = -1,\n%s\t["Gun"] = \n%s\t{\n%s%s\t},\n%s\t["Name"] = "",\n%s\t["Windows"] = \n%s\t{\n%s\t\t[1] = \n%s\t\t{\n'
                       '%s\t\t\t["MaxHorzAngle"] = 0,\n%s\t\t\t["MaxVertAngle"] = 0,\n%s\t\t\t["MinHorzAngle"] = 0,\n%s\t\t\t["MinVertAngle"] = 0,\n%s\t\t},\n%s\t},\n%s},'
                       % (I, n, I, I, I, I, gl, I, I, I, I, I, I, I, I, I, I, I, I, I))
    out.append('\t}')
    return '\n'.join(out)


def equipments(u):
    if not u['equip']: return '\n\t{\n\t}'
    out = ['\n\t{']
    for k, eq in enumerate(u['equip']):
        out.append('\t\t[%d] = \n\t\t{\n%s\t\t},' % (k + 1, ''.join('\t\t\t[%d] = \n\t\t\t{\n\t\t\t\t["Ammo"] = 1,\n\t\t\t\t["Platform"] = %d,\n\t\t\t\t["ReloadTime"] = 60,\n\t\t\t},\n' % (s, d) for s, d in sorted(eq.items()))))
    out.append('\t}')
    return '\n'.join(out)


def make_class(u, vc_in):
    b = class_block(vc_in, u['template'])
    b = re.sub(r'^VehicleClass\[\d+\]\s*=[^\n]*', 'VehicleClass[%d] = -- %s (pwunits, clone of %d)' % (u['id'], u['en'], u['template']), b, count=1)
    b = set_key(b, 'Comment', '"%s (pwunits 23.12, %s)"' % (u['en'], u['unit']))
    b = set_key(b, 'Name', '"%s"' % u['en'])
    if key_span(b, 'ShortName'): b = set_key(b, 'ShortName', '"%s"' % u.get('short', u['en']))
    b = set_key(b, 'Mesh', 'Platform(\n        "%s",\n        "%s")' % (u['mmod'], u['mmod']))
    b = set_key(b, 'Race', str(u['race']))
    if u['kind'] == 'ship' and u.get('platforms'):
        for k, v in u['stats'].items():
            b = set_key(b, k, lua_num(v))
            if key_span(b, k + '_Realistic'): b = set_key(b, k + '_Realistic', lua_num(v))
        b = set_key(b, 'Platforms', ship_platforms(u)); b = set_key(b, 'PlatformDirections', directions(u))
    if u['kind'] == 'plane':
        b = set_key(b, 'Platforms', plane_platforms(u)); b = set_key(b, 'Equipments', equipments(u))
        b = set_key(b, 'DefaultEquipment', str(u['default_equip'])); b = set_key(b, 'GunDelayGroups', '\n\t{\n\t}')
        if u.get('carrier') and key_span(b, 'CarrierBased'): b = set_key(b, 'CarrierBased', 'true')
    return '\n-- [pwunits 23.12] %s: %s, template class %d (%s)\n' % (u['unit'], u['en'], u['template'], u['mmod']) + b + '\n'


# ------------------------------------------------------------------ other tables
def enum_ids(t, name):
    a = t.find('enum %s' % name); b = t.find('}', a)
    return {m.group(1): int(m.group(2)) for m in re.finditer(r'^\s*(\w+)\s*=\s*(\d+)', t[a:b], re.M)}


def add_enum(t, name, enum, cid):
    a = t.find('enum %s' % name); b = t.find('{', a) + 1
    nl = '\r\n' if '\r\n' in t else '\n'
    return t[:b] + nl + '\t%s\t\t\t\t=%d' % (enum, cid) + t[b:]


def unitlib_entry(ul, u):
    m = re.search(r'\["VehicleClass"\]\s*=\s*%d,' % u['unitlib_after'], ul)
    if not m: raise SystemExit('postwar_units: unitlib has no entry for class %d' % u['unitlib_after'])
    s = ul.rfind('{', 0, m.start()); e = re.compile(r'^\t\t\},?[ \t]*\r?$', re.M).search(ul, m.end())
    ent = ul[s:e.end()]
    bg = re.search(r'"GUITextureBackGround"\]\s*=\s*"([^"]*)"', ent).group(1); fg = re.search(r'"GUITextureForeGround"\]\s*=\s*"([^"]*)"', ent).group(1)
    nl = '\r\n' if '\r\n' in ul else '\n'
    new = nl.join(['', '\t\t{ -- %s (pwunits 23.12)' % u['en'], '\t\t\t["Name"] = "%s",' % u['unitlib'], '\t\t\t["VehicleClass"] = %d,' % u['id'],
                   '\t\t\t["GUITextureBackGround"] = "%s",' % bg, '\t\t\t["GUITextureForeGround"] = "%s",' % fg, '\t\t\t["Description"] =', '\t\t\t{',
                   '\t\t\t\t"",', '\t\t\t\t"",', '\t\t\t\t"FE.unitlib_pw_%s_d1",' % u['unit'], '\t\t\t},', '\t\t},'])
    k = e.end()
    return ul[:k] + new + ul[k:]


def shipnames_add(t, u):
    m = re.search(r'^shipGuiNameTable\s*=\s*\{', t, re.M); e = re.compile(r'^\}', re.M).search(t, m.end())
    nl = '\r\n' if '\r\n' in t else '\n'
    new = '\t[%d] = { -- %s (pwunits 23.12)%s%s\t},%s' % (u['id'], u['en'], nl, ''.join('\t\t"%s",%s' % (n, nl) for n in u['names']), nl)
    return t[:e.start()] + new + t[e.start():]


def english(us):
    return [(k, v) for u in us for k, v in (('FE.unitlib_pw_%s_name' % u['unit'], u['en']), ('FE.unitlib_pw_%s_d1' % u['unit'], u['d']))]


def translations(us, code):
    return [(k, v) for u in us for k, v in (('FE.unitlib_pw_%s_name' % u['unit'], u['tr'][code][0]), ('FE.unitlib_pw_%s_d1' % u['unit'], u['tr'][code][1]))]


# ------------------------------------------------------------------ apply
def build(stage, private):
    ov = os.path.join(stage, 'overlay'); before = os.path.join(stage, 'before'); us = U.units(private)
    if os.path.exists(os.path.join(stage, INPUT)): raise SystemExit('postwar_units: the stage has this layer already (%s)' % os.path.join(stage, INPUT))
    if private and in_git(stage): raise SystemExit('postwar_units: --private but the stage %s is inside a git work tree (%s): private models never go into git' % (stage, in_git(stage)))
    if os.path.exists(os.path.join(ov, 'lockit', 'bsp_ja.lan')): raise SystemExit('postwar_units: the stage has layer 22 loc already: this layer runs before it (its translations go to %s)' % ROWS)
    files = {}
    for rel in (VC, ENUMS, UNITLIB, SHIPNAMES, EN_LAN):
        p = stage_file(ov, rel)
        if not p: raise SystemExit('postwar_units: no %s in the stage or the game' % rel)
        wr(os.path.join(stage, INPUT, rel), open(p, 'rb').read())
    inp = lambda rel: rd(os.path.join(stage, INPUT, rel))
    vc_in, en, ul, sn = inp(VC), inp(ENUMS), inp(UNITLIB), inp(SHIPNAMES)
    # models
    for u in us:
        src = os.path.join(U.MMOD_FIXED, u['unit'], 'models')
        if not os.path.isdir(src): raise SystemExit('postwar_units: %s missing: run fix_models.py%s' % (src, ' --private' if u.get('private') else ''))
        for r, _, fs in os.walk(src):
            for f in fs:
                rel = 'models/' + os.path.relpath(os.path.join(r, f), src).replace('\\', '/')
                if stage_file(ov, rel): raise SystemExit('postwar_units: %s exists already (the models are new files)' % rel)
                wr(os.path.join(ov, rel), open(os.path.join(r, f), 'rb').read()); files[rel] = 'new'
    # classes, enums, unitlib, ship names
    nl = '\r\n' if '\r\n' in vc_in else '\n'
    add = ''.join(make_class(u, vc_in) for u in us).replace('\n', nl)
    wr(os.path.join(ov, VC), vc_in.rstrip('\r\n') + nl + add); files[VC] = 'edit'
    for u in us:
        en = add_enum(en, 'VehicleClasses', u['enum'], u['id']); en = add_enum(en, U.ENUM_GROUP[u['kind']], u['enum'], u['id'])
        if u.get('unitlib'): ul = unitlib_entry(ul, u)
        if u['kind'] == 'ship' and u.get('names'): sn = shipnames_add(sn, u)
    wr(os.path.join(ov, ENUMS), en); wr(os.path.join(ov, UNITLIB), ul); wr(os.path.join(ov, SHIPNAMES), sn)
    files.update({ENUMS: 'edit', UNITLIB: 'edit', SHIPNAMES: 'edit'})
    # English + rows for layer 22
    recs = lan.read_lan(os.path.join(stage, INPUT, EN_LAN)); have = {i: n for n, (i, _) in enumerate(recs)}
    for i, t in english(us):
        if i in have: recs[have[i]] = (i, t)
        else: recs.append((i, t)); have[i] = len(recs) - 1
    wr(os.path.join(ov, EN_LAN), lan.lan_bytes(recs)); files[EN_LAN] = 'edit'
    for code, _ in LANGS:
        lan.write_tsv(os.path.join(stage, ROWS, code + '.tsv'), ['id', 'text'], [{'id': i, 'text': t} for i, t in translations(us, code)])
    # files.tsv + before\
    ft = os.path.join(stage, 'files.tsv'); lines = [l for l in open(ft, encoding='utf-8').read().split('\n') if l]
    at = {l.split('\t')[0].lower(): n for n, l in enumerate(lines)}
    for rel in sorted(files):
        if rel.lower() in at:
            c = lines[at[rel.lower()]].split('\t')
            if LAYER not in c[1].split('+'): c[1] += '+' + LAYER
            lines[at[rel.lower()]] = '\t'.join(c)
        else:
            gp = os.path.join(GAME, rel); repl = os.path.exists(gp)
            if repl and not os.path.exists(os.path.join(before, rel)): wr(os.path.join(before, rel), open(gp, 'rb').read())
            lines.append('%s\t%s\t%s' % (rel, LAYER, repl))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(lines) + '\n')
    with open(os.path.join(stage, 'postwar_units_changes.tsv'), 'w', encoding='utf-8', newline='\n') as f:
        f.write('unit\tclass\tenum\ttemplate\tkind\tmmod\tprivate\tweapons\n')
        for u in us:
            w = u.get('platforms') and ' '.join('%d:%d' % (n, v[0]) for n, v in sorted(u['platforms'].items())) or (u.get('guns') and ' '.join('%d:%d' % kv for kv in sorted(u['guns'].items())) + ' equip ' + ' / '.join(' '.join('%d:%d' % kv for kv in sorted(e.items())) for e in u['equip'])) or ''
            f.write('%s\t%d\t%s\t%d\t%s\t%s\t%s\t%s\n' % (u['unit'], u['id'], u['enum'], u['template'], u['kind'], u['mmod'], bool(u.get('private')), w))
    print('layer postwar_units: %d units (%s), %d files (%d models)' % (len(us), 'with PRIVATE' if private else 'public only', len(files), sum(1 for v in files.values() if v == 'new')))


# ------------------------------------------------------------------ checks
def load(stage):
    ov = os.path.join(stage, 'overlay'); o = {'ov': ov, 'stage': stage}
    for k, rel in (('vc', VC), ('enums', ENUMS), ('unitlib', UNITLIB), ('shipnames', SHIPNAMES), ('dev', DEV)):
        p = stage_file(ov, rel); o[k] = rd(p) if p else ''
    for k, rel in (('vc_in', VC),):
        p = os.path.join(stage, INPUT, rel); o[k] = rd(p) if os.path.exists(p) else ''
    o['files'] = open(os.path.join(stage, 'files.tsv'), encoding='utf-8').read()
    o['en'] = dict(lan.read_lan(os.path.join(ov, EN_LAN)))
    o['rows'] = {}
    for code, lf in LANGS:
        p = os.path.join(stage, ROWS, code + '.tsv'); q = os.path.join(ov, 'lockit', lf + '.lan')
        o['rows'][code] = {r['id']: r['text'] for r in lan.read_tsv(p)} if os.path.exists(p) else {}
        if os.path.exists(q): o['rows'][code].update({i: t for i, t in lan.read_lan(q) if i.startswith('FE.unitlib_pw_')})
    o['exists'] = lambda rel: stage_file(ov, rel) is not None
    o['mmod'] = {}
    return o


def mmod_info(o, rel):
    if rel in o['mmod']: return o['mmod'][rel]
    import mmodio, fix_models as FM
    p = stage_file(o['ov'], rel); m = mmodio.Model(p); res = m.root.one('Resource').kids
    aux = [(k, n) for _, _, k, n, _ in FM.aux_list(m)]
    notes = set(); streams = 0; tex = set()
    for it in m.items: notes.update(FM.notes(m, it))
    for c in res:
        if c.name.lower() in ('mesh', 'matrixindexedmesh', 'skinedmesh'):
            st, idx, subs, lods, wm = mmodio.mesh_parts(c); streams = max(streams, len(st))
            tex.update(t for s in subs for _, t in s['tex'])
    info = dict(slots={n for k, n in aux if k == 'slot'}, cameras={n for k, n in aux if k == 'camera'}, notes=notes, streams=streams, tex=tex, raw=open(p, 'rb').read())
    o['mmod'][rel] = info
    return info


def check(o, private):
    bad = []; us = U.units(private); allu = U.units(True)
    vc_ids = [int(x) for x in re.findall(r'^VehicleClass\[(\d+)\]\s*=', o['vc'], re.M)]
    in_ids = set(int(x) for x in re.findall(r'^VehicleClass\[(\d+)\]\s*=', o['vc_in'], re.M))
    dev_ids = set(int(x) for x in re.findall(r'^ArcadeTable\[(\d+)\]\s*=', o['dev'], re.M))
    # P0
    for u in allu:
        if u.get('private') and not private:
            if re.search(r'^VehicleClass\[%d\]\s*=' % u['id'], o['vc'], re.M) or o['exists'](u['mmod']): bad.append('P0 private unit %s in a stage built without --private' % u['unit'])
    if private and in_git(o['stage']): bad.append('P0 private units in a stage inside git (%s)' % in_git(o['stage']))
    for u in us:
        cid = u['id']; tag = '%s (%d)' % (u['unit'], cid)
        # P1
        if cid in in_ids: bad.append('P1 %s: the id was taken before this layer' % tag)
        if vc_ids.count(cid) != 1: bad.append('P1 %s: VehicleClass[%d] defined %d times' % (tag, cid, vc_ids.count(cid)))
        for grp in ('VehicleClasses', U.ENUM_GROUP[u['kind']]):
            ids = enum_ids(o['enums'], grp)
            if ids.get(u['enum']) != cid: bad.append('P1 %s: enum %s.%s = %s' % (tag, grp, u['enum'], ids.get(u['enum'])))
            if list(ids.values()).count(cid) != 1: bad.append('P1 %s: id %d %d times in enum %s' % (tag, cid, list(ids.values()).count(cid), grp))
        m = re.search(r'^VehicleClass\[%d\]\s*=.*?^\}' % cid, o['vc'], re.M | re.S)
        if not m: bad.append('P1 %s: no class text' % tag); continue
        blk = m.group(0)
        # P2
        paths = re.findall(r'"(models/[^"]+\.mmod)"', blk, re.I)
        for pth in set(paths):
            if not o['exists'](pth): bad.append('P2 %s: model %s missing' % (tag, pth)); continue
        if not paths or not o['exists'](u['mmod']): bad.append('P2 %s: class mesh is not %s' % (tag, u['mmod'])); continue
        mi = mmod_info(o, u['mmod'])
        for t in mi['tex']:
            if t.lower().startswith('pw_') and not o['exists']('models/textures/' + t): bad.append('P2 %s: texture %s missing' % (tag, t))
        if mi['streams'] > 6: bad.append('P2 %s: %d vertex streams in a mesh (game keeps 6)' % (tag, mi['streams']))
        # P3
        sp = key_span(blk.replace('\r\n', '\n'), 'Platforms'); pt = blk.replace('\r\n', '\n')[sp[0]:sp[1]] if sp else ''
        pk = [int(x) for x in re.findall(r'^\t\t\[(\d+)\]\s*=', pt, re.M)]
        sp = key_span(blk.replace('\r\n', '\n'), 'Equipments'); et = blk.replace('\r\n', '\n')[sp[0]:sp[1]] if sp else ''
        ek = [int(x) for x in re.findall(r'^\t\t\t\[(\d+)\]\s*=', et, re.M)]
        for n in sorted(set(pk + ek) - mi['slots']): bad.append('P3 %s: platform / equipment slot %d is not a slot of %s' % (tag, n, u['mmod']))
        sp = key_span(blk.replace('\r\n', '\n'), 'MovieCameraPositions')
        if sp:
            ct = blk.replace('\r\n', '\n')[sp[0]:sp[1]]; pos = ct[:ct.find('SnittPositions')] if 'SnittPositions' in ct else ct
            cams = [int(x) for x in re.findall(r'^\t\t\t\[(\d+)\]\s*=', pos, re.M)]
            for n in sorted(set(cams) - mi['cameras']): bad.append('P3 %s: movie camera %d has no camera aux' % (tag, n))
        import fix_models as FM, mmodio
        tm = os.path.join(FM.GAME, FM.TEMPLATE_MMOD[u['template']]); tnotes = set()
        if os.path.exists(tm):
            T = mmodio.Model(tm)
            for it in T.items: tnotes.update(FM.notes(T, it))
        for s in sorted(set(re.findall(r'"([^"\n]+)"', blk)) & tnotes - mi['notes']): bad.append('P3 %s: Note %r of the class is not in the MMOD' % (tag, s))
        for c in set(re.findall(r'"MshCategory"\]\s*=\s*"([^"]+)"', blk)):
            if c.encode('latin1') not in mi['raw']: bad.append('P3 %s: damage category %s not in the MMOD' % (tag, c))
        # P4
        guns = [x for g in re.findall(r'\["Gun"\]\s*=\s*\{([^}]*)\}', blk) for x in re.findall(r'=\s*(\d+)', g)]
        for d in set(int(x) for x in re.findall(r'\["Platform"\]\s*=\s*(\d+)', blk) + guns):
            if d not in dev_ids: bad.append('P4 %s: device %d is not in the arcade device table' % (tag, d))
        # P5
        if u.get('unitlib') and not re.search(r'\["VehicleClass"\]\s*=\s*%d,' % cid, o['unitlib']): bad.append('P5 %s: no unitlib entry' % tag)
        if u['kind'] == 'ship' and u.get('names') and not re.search(r'^\t\[%d\]\s*=\s*\{' % cid, o['shipnames'], re.M): bad.append('P5 %s: no ship names' % tag)
        # P6
        for i, t in english([u]):
            if o['en'].get(i) != t: bad.append('P6 %s: English %s missing or changed' % (tag, i))
            for code, _ in LANGS:
                if not o['rows'][code].get(i): bad.append('P6 %s: no %s translation of %s' % (tag, code, i))
        # P7
        for rel in (u['mmod'], VC, ENUMS, UNITLIB, SHIPNAMES, EN_LAN):
            if not re.search(r'^%s\t[^\t]*\b%s\b' % (re.escape(rel), LAYER), o['files'], re.M | re.I): bad.append('P7 %s: files.tsv has no %s row of %s' % (tag, LAYER, rel))
    for rel in (VC, ENUMS, UNITLIB, SHIPNAMES, EN_LAN):
        if not os.path.exists(os.path.join(o['stage'], INPUT, rel)): bad.append('P7 input copy of %s missing' % rel)
    return bad


def lua_index(ov):
    tool = os.path.join(REPO, 'tools', 'checks', 'lua_index_check.py')
    if not os.path.exists(tool): return 1, 'no ' + tool
    r = subprocess.run([sys.executable, '-B', tool, ov], capture_output=True, text=True, encoding='utf-8', errors='replace')
    return r.returncode, (r.stdout + r.stderr).strip()


def plants(o, private):
    import copy
    pub = U.units(False); bs = next(u for u in pub if u['unit'] == 'black_swan_v2'); f9 = next(u for u in pub if u['unit'] == 'f9f5_panther')
    def mod(**kw):
        q = dict(o); q.update(kw); return q
    vcx = o['vc']
    P = {
        'id_taken': lambda: mod(vc_in=o['vc_in'] + '\nVehicleClass[%d] = -- old\n{\n}\n' % bs['id']),
        'id_twice': lambda: mod(vc=vcx + '\nVehicleClass[%d] = -- twice\n{\n}\n' % bs['id']),
        'enum_wrong': lambda: mod(enums=o['enums'].replace('\t%s\t\t\t\t=%d' % (bs['enum'], bs['id']), '\t%s\t\t\t\t=%d' % (bs['enum'], bs['id'] + 100), 1)),
        'model_missing': lambda: mod(exists=lambda rel, e=o['exists']: False if rel == bs['mmod'] else e(rel)),
        'slot_missing': lambda: mod(vc=re.sub(r'(VehicleClass\[%d\].*?\t\t)\[21\] = ' % bs['id'], r'\g<1>[77] = ', vcx, count=1, flags=re.S)),
        'device_unknown': lambda: mod(vc=re.sub(r'(VehicleClass\[%d\].*?\t\t\t\t\[1\] = )302,' % bs['id'], r'\g<1>9302,', vcx, count=1, flags=re.S)),
        'no_unitlib': lambda: mod(unitlib=o['unitlib'].replace('["VehicleClass"] = %d,' % bs['id'], '["VehicleClass"] = 1,')),
        'no_translation': lambda: mod(rows=dict(o['rows'], th={k: v for k, v in o['rows']['th'].items() if 'black_swan' not in k})),
        'private_leak': lambda: mod(vc=vcx + '\nVehicleClass[1961] = -- leak\n{\n}\n'),
        'equip_slot_missing': lambda: mod(vc=re.sub(r'(VehicleClass\[%d\].*?\t\t\t)\[20\] = ' % f9['id'], r'\g<1>[99] = ', vcx, count=1, flags=re.S)),
        'files_row_missing': lambda: mod(files=re.sub(r'^%s\t.*\n' % re.escape(bs['mmod']), '', o['files'], flags=re.M | re.I)),
    }
    missed = []
    for k, f in P.items():
        q = f(); q['mmod'] = o['mmod']
        if k == 'model_missing': q['mmod'] = {}
        got = check(q, private)
        print('  plant %-20s %s' % (k, 'caught' if got else 'NOT CAUGHT'))
        if not got: missed.append(k)
    # lua index: a class line that indexes a nil table while loading must fail the tool on a copy of the overlay's file
    return missed


def main():
    ap = argparse.ArgumentParser(); ap.add_argument('what', choices=['apply', 'check']); ap.add_argument('--stage', required=True)
    ap.add_argument('--game'); ap.add_argument('--private', action='store_true'); ap.add_argument('--plant', action='store_true')
    a = ap.parse_args()
    global GAME
    if a.game: GAME = a.game
    import fix_models as FM; FM.GAME = os.environ.get('BSP_GAME_MODELS') or FM.GAME
    priv = a.private or os.environ.get('BSP_PW_PRIVATE') == '1'
    if a.what == 'apply':
        build(a.stage, priv); return 0
    o = load(a.stage); bad = check(o, priv)
    rc, txt = lua_index(o['ov'])
    if rc: bad.append('P8 lua_index_check: ' + txt[-600:])
    for b in bad: print('FAIL postwar_units', b)
    if not bad:
        print('layer postwar_units checks: P0 private %s, P1 ids/enums, P2 models/textures/streams, P3 slots/cameras/notes/damage, P4 devices, P5 unitlib/ship names, P6 lockit en + 4 languages, P7 files.tsv, P8 lua_index_check: PASS (%d units)'
              % ('included (stage outside git)' if priv else 'excluded', len(U.units(priv))))
    if a.plant and not bad:
        missed = plants(o, priv)
        print('layer postwar_units plants: %d caught%s' % (11 - len(missed), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: return 1
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
