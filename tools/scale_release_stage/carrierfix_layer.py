"""carrierfix_layer.py - layer 32 of scale_release_stage (B20.11, 23.12): no land-only plane on a carrier in any scene. STAGED only: no install.
Owner rule (23.12): a land-only plane (what-if types included) never gets a carrier slot; a what-if type that by its design could fly from a carrier keeps
its carrier slots. Japanese-side missions must stay winnable (counts kept, replacements of the same role and table strength).
Which types are carrier-capable: tools/airgroup/airgroup_data.py of the repository (carrier_capable: CarrierBased of the tables corrected by LAND_ONLY /
CARRIER_EXTRA) - the same table the C++ presets / slot code reads (own/planes/airgroup_data.inc), so data and game code agree (check C5).
Per-type decisions (MOD docs/proposals/airgroup_presets_1222.md section 10): carrier = A8M Rikufu, N1K2 Shiden-Kai, A7M Reppu; land = J2M Raiden,
J6K Jinpu, Kikka, J5N Tenrai (and the land types of the mod packs).
Edit: in every MotherShipGen entity of every scene (overlay over the clean game), the "Type = E PlaneClasses : X" line of each "PlaneStock N" and
"Slot N" block whose X is land-only becomes the replacement of REPLACE (count, squad size, Arm kept). Nothing else changes. Table: carrierfix_changes.tsv.
Run after layer 23 newmis (build_release.py STEPS), or alone on a built stage: BSP_STAGE_OUT=<dir> python -B carrierfix_layer.py [--check] [--plant]
(--revert undoes it on that stage). Env BSP_AIRGROUP_REPO = the tree with the airgroup tool (default BSP_REPO, then C:\\BSP\\w\\carrierfix).
Checks: C1 no land-only class on any carrier hangar / launch slot of any scene (overlay + game); C2 every edited scene = input + exactly the type lines
of this table; C3 every replacement is a known enum, carrier-capable, and has the Equipment index (Arm) of its slot; C4 files.tsv / before\\;
C5 the repository's airgroup_data.inc carrier flag = carrier_capable for every plane (the in-game presets / slot UI offer no land type on a carrier);
C6 no mission Lua PlaneStock table puts a land-only class on a carrier class. Kamikaze types (24.12) count by their base airframe\n(airgroup_data.py KAMIKAZE_BASE): KamikazeOscar (Ki-43) is land, KamikazeZero / Val / Judy are carrier. Plants: kamikaze_back, put_back, bad_repl, extra_edit, not_listed, inc_disagree, lua_stock.
"""
import os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT = os.path.join(STAGE, 'overlay')
BEFORE = os.path.join(STAGE, 'before')
INPUT = os.path.join(STAGE, 'carrierfix_input')
LAYER = 'carrierfix'
TSV = 'carrierfix_changes.tsv'
SCENES = 'universe/scenes'
TABLES = r'C:\BSP\BSP_Source\assets\tables'


def ag_repo():
    # the first tree whose airgroup_data.py has the 23.12 what-if decisions (it names this layer); env BSP_AIRGROUP_REPO wins
    if os.environ.get('BSP_AIRGROUP_REPO'): return os.environ['BSP_AIRGROUP_REPO']
    for r in [os.environ.get('BSP_REPO'), r'C:\BSP\w\carrierfix', r'C:\BSP\w\b2010']:
        f = os.path.join(r or '', 'tools', 'airgroup', 'airgroup_data.py')
        if r and os.path.isfile(f) and 'carrierfix_layer.py' in open(f, encoding='utf-8').read(): return r
    sys.exit('carrierfix_layer: no tools/airgroup/airgroup_data.py')
REPO = ag_repo()
sys.path.insert(0, os.path.join(REPO, 'tools', 'airgroup'))
import airgroup_data as AG
import lua_tables as LT

# land-only class (enum name) -> [(scene path part or None, replacement enum name, reason)]; the first matching rule wins
REPLACE = {
    'Raiden': [('engano', 'A6M5', "J2M Raiden: land interceptor (no hook). Cape Engano, Oct 1944: Ozawa's carriers flew A6M5 Zeros")],
    'J6K_Jinpu': [(None, 'A8M', 'J6K Jinpu: land interceptor project (J = land fighter). A8M Rikufu: Mitsubishi 20-Shi carrier fighter design of 1945, '
                               'same table strength (speed 88.9, HP 250)')],
    'Kikka': [(None, 'A7M_Reppu', 'Kikka: land special attack jet (folding wings for cave dispersal, no hook). A7M Reppu: IJN carrier fighter-bomber of '
                                  '1944-45; Equipment 1 = bomb, as the Kikka slot (Arm 1)')],
}
# 24.12 (linux_finish, owner): the kamikaze stocks of the IJN carriers in JM16 Invasion of Hawaii (4 scenes) and USN16 Endgame at Kure held the IJA Ki-43
# KamikazeOscar beside the naval KamikazeZero / Val / Judy. The Navy's special attack units flew A6Ms off decks; the Army's Ki-43s only from land fields.
# Same count, same squad size, same table strength (HP 180 both): the waves keep their number and timing.
REPLACE['KamikazeOscar'] = [(None, 'KamikazeZero', 'KamikazeOscar = IJA Ki-43 Oscar: land fighter, no hook (Army special attack units flew from land fields). '
                                                   'KamikazeZero: the IJN A6M special attack aircraft that did fly from carriers; same HP 180, same count')]
REPLACE['Raiden'].append((None, 'A7M_Reppu', 'J2M Raiden: land interceptor (no hook). A7M Reppu: IJN carrier fighter of 1944-45, same table speed '
                                             '(88.9), HP 250 vs 300'))


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


def files(base, sub, ext):
    out = {}
    root = os.path.join(base, *sub.split('/'))
    for d, _, fs in os.walk(root):
        for f in fs:
            if f.lower().endswith(ext): out[os.path.relpath(os.path.join(d, f), base).replace('\\', '/').lower()] = os.path.join(d, f)
    return out


def effective(sub, ext):
    """rel (lower) -> path: the overlay's file, else the game's"""
    m = files(GAME, sub, ext); m.update(files(OUT, sub, ext)); return m


def enums():
    p = os.path.join(OUT, 'universe', 'library', 'global.enums')
    t = rd(p if os.path.exists(p) else os.path.join(GAME, 'universe', 'library', 'global.enums'))
    m = re.search(r'enum PlaneClasses\s*\{(.*?)\}', t, re.S)
    return {k: int(v) for k, v in re.findall(r'(\w+)\s*=\s*(\d+)', m.group(1))}


_VC = {}
def vclasses():
    if not _VC: _VC.update(LT.read_tables(LT.read_file(os.path.join(TABLES, 'autoload', 'vehicleclasses.lua')), 'VehicleClass'))
    return _VC


def land_set():
    """plane class numbers that may not be on a carrier: airgroup_data's carrier_capable; kamikaze types by their base airframe (24.12)"""
    vc = vclasses()
    return ({n for n, c in vc.items() if c.get('Type') in AG.ROLE and not AG.carrier_capable(n, c)} |
            {n for n, c in vc.items() if c.get('Type') == 'Kamikaze' and not AG.kamikaze_carrier_capable(n, vc)})


ENT = re.compile(r'^entity "([^"]*)" \((\w+)\) \{(.*?)^\}', re.S | re.M)
BLOCK = re.compile(r'"(PlaneStock \d+|Slot \d+)" \{(.*?)\}', re.S)
TYPE = re.compile(r'(Type = E PlaneClasses : )(\w+)')


def carrier_rows(text):
    """every hangar / slot block of every carrier: (entity, block, class name, count, arm, absolute span of the class name)"""
    rows = []
    for e in ENT.finditer(text):
        if 'MotherShip' not in e.group(2): continue
        base = e.start(3)
        for b in BLOCK.finditer(e.group(3)):
            ty = TYPE.search(b.group(2))
            if not ty: continue
            cnt = re.search(r'Count = E PlaneCount :\s*"?\s*(\d+)', b.group(2)); arm = re.search(r'Arm = E EquipmentIndex :\s*"?\s*(\d+)', b.group(2))
            s = base + b.start(2) + ty.start(2)
            rows.append((e.group(1), b.group(1), ty.group(2), int(cnt.group(1)) if cnt else 0, int(arm.group(1)) if arm else None, (s, s + len(ty.group(2)))))
    return rows


def replacement(rel, cls):
    for part, new, why in REPLACE.get(cls, []):
        if part is None or part in rel.lower(): return new, why
    return None, None


def edit(rel, text, ids, land):
    """(new text, [(entity, block, old, new, count, arm, reason)])"""
    out, rows, last = [], [], 0
    for ent, blk, cls, cnt, arm, (a, b) in carrier_rows(text):
        if ids.get(cls) not in land: continue
        new, why = replacement(rel, cls)
        if not new: sys.exit('carrierfix_layer: %s %s %s: land-only %s on a carrier and no rule in REPLACE' % (rel, ent, blk, cls))
        out += [text[last:a], new]; last = b
        rows.append((ent, blk, cls, new, cnt, arm, why))
    out.append(text[last:])
    return ''.join(out), rows


# ---- apply ----------------------------------------------------------------------------------------------------------------------------------------
def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')


def apply():
    ft, lines = read_tsv(); rows = {l.split('\t')[0].lower(): l for l in lines[1:]}
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('carrierfix_layer: the overlay already has this layer (--revert first)')
    ids, land = enums(), land_set(); table = []
    for low, p in sorted(effective(SCENES, '.scn').items()):
        t = rd(p); new, ch = edit(low, t, ids, land)
        if not ch: continue
        if p.lower().startswith(os.path.abspath(OUT).lower()):
            rel = os.path.relpath(p, OUT).replace('\\', '/'); f = rows[rel.lower()].split('\t')
            rows[rel.lower()] = '%s\t%s+%s\t%s' % (f[0], f[1], LAYER, f[2])
        else:                                                            # a game file: into the overlay, with a before\ copy
            rel = os.path.relpath(p, GAME).replace('\\', '/')
            b = os.path.join(BEFORE, rel); os.makedirs(os.path.dirname(b), exist_ok=True); shutil.copy2(p, b)
            rows[rel.lower()] = '%s\t%s\tTrue' % (rel, LAYER)
        wr(os.path.join(INPUT, rel), t); wr(os.path.join(OUT, rel), new)
        table += [(rel,) + c for c in ch]
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join([lines[0]] + list(rows.values())) + '\n')   # order kept, LF (as the build writes it)
    with open(os.path.join(STAGE, TSV), 'w', encoding='utf-8') as f:
        f.write('scene\tcarrier\tblock\tfrom\tto\tcount\tarm\treason\n')
        for r in table: f.write('\t'.join('' if x is None else str(x) for x in r) + '\n')
    print('layer 32 carrierfix: %d carrier blocks in %d scenes (%s)' % (len(table), len({r[0] for r in table}), TSV))


def revert():
    ft, lines = read_tsv(); keep = [lines[0]]
    for l in lines[1:]:
        f = l.split('\t'); parts = f[1].split('+')
        if LAYER not in parts: keep.append(l); continue
        if parts == [LAYER]:
            for d in (OUT, BEFORE):
                q = os.path.join(d, f[0])
                if os.path.exists(q): os.remove(q)
            continue
        shutil.copy2(os.path.join(INPUT, f[0]), os.path.join(OUT, f[0])); keep.append('\t'.join([f[0], '+'.join(x for x in parts if x != LAYER)] + f[2:]))
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join(keep) + '\n')
    shutil.rmtree(INPUT, ignore_errors=True)
    if os.path.exists(os.path.join(STAGE, TSV)): os.remove(os.path.join(STAGE, TSV))
    print('layer 32 carrierfix reverted')


# ---- checks ---------------------------------------------------------------------------------------------------------------------------------------
def load():
    o = {'files.tsv': read_tsv()[1], 'scenes': {k: rd(p) for k, p in effective(SCENES, '.scn').items()}, 'input': {},
         'table': [l.split('\t') for l in open(os.path.join(STAGE, TSV), encoding='utf-8').read().rstrip('\n').split('\n')[1:] if l],
         'inc': rd(os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'planes', 'airgroup_data.inc')), 'lua': {}}
    for k, p in files(INPUT, '', '.scn').items(): o['input'][k] = rd(p)
    for k, p in effective('scripts/missions', '.lua').items():
        t = rd(p)
        if 'PlaneStock' in t: o['lua'][k] = t
    return o


def checks(o):
    bad = []; ids, land = enums(), land_set(); name = {v: k for k, v in ids.items()}; vc = vclasses()
    # C1 no land class on any carrier block of any scene
    for rel, t in o['scenes'].items():
        for ent, blk, cls, cnt, arm, _ in carrier_rows(t):
            if ids.get(cls) in land: bad.append('C1 %s: %s %s holds land-only %s x%d' % (rel, ent, blk, cls, cnt))
    # C2 output = input + exactly the type lines of the table
    by = {}
    for r in o['table']: by.setdefault(r[0].lower(), []).append(r)
    for rel, t in o['input'].items():
        want = by.get(rel, [])
        out = o['scenes'].get(rel)
        if out is None: bad.append('C2 %s: edited scene missing in the overlay' % rel); continue
        exp, last, parts = t, 0, []
        rows = [r for r in carrier_rows(t) if ids.get(r[2]) in land]
        if len(rows) != len(want): bad.append('C2 %s: %d land blocks in the input, %d rows in %s' % (rel, len(rows), len(want), TSV))
        for (ent, blk, cls, cnt, arm, (a, b)), w in zip(rows, want):
            if (ent, blk, cls) != (w[1], w[2], w[3]): bad.append('C2 %s: table row %s / %s / %s does not match the input %s / %s / %s' % (rel, w[1], w[2], w[3], ent, blk, cls))
            parts += [t[last:a], w[4]]; last = b
        parts.append(t[last:])
        if ''.join(parts) != out: bad.append('C2 %s: the overlay scene is not input + the %d type edits' % (rel, len(want)))
    for rel in by:
        if rel not in o['input']: bad.append('C2 %s: in %s but no input copy' % (rel, TSV))
    # C3 replacements: known, carrier-capable, Arm index exists
    for r in o['table']:
        n = ids.get(r[4])
        if n is None or n not in vc: bad.append('C3 %s %s: replacement %s is not a plane class' % (r[0], r[1], r[4])); continue
        if n in land: bad.append('C3 %s %s: replacement %s is land-only' % (r[0], r[1], r[4]))
        eq = vc[n].get('Equipments') or {}
        if r[6] and int(r[6]) not in eq and int(r[6]) != 0: bad.append('C3 %s %s %s: %s has no Equipment %s' % (r[0], r[1], r[2], r[4], r[6]))
    # C4 files.tsv / before
    rows = {l.split('\t')[0].lower(): l.split('\t') for l in o['files.tsv'][1:]}
    for rel in by:
        f = rows.get(rel)
        if not f or LAYER not in f[1].split('+'): bad.append('C4 files.tsv: %s not listed for %s' % (rel, LAYER))
        elif f[2] == 'True' and not os.path.exists(os.path.join(BEFORE, f[0])): bad.append('C4 before\\%s missing' % f[0])
    # C5 the code's table = carrier_capable
    for n, c in vc.items():
        if c.get('Type') not in AG.ROLE: continue
        m = re.search(r'AIRGROUP_PLANE\(%d, \w+, "[^"]*", -?\d+, (true|false)\)' % n, o['inc'])
        if m and (m.group(1) == 'true') == (n in land): bad.append('C5 airgroup_data.inc: class %d (%s) carrier=%s, airgroup_data says %s' % (n, name.get(n, '?'), m.group(1), 'land' if n in land else 'carrier'))
    # C6 mission Lua stock tables (same reading as airgroup_data.py scan)
    carriers = {n for n, c in vc.items() if c.get('Type') == 'MotherShip'}
    for rel, t in o['lua'].items():
        for u in re.finditer(r'\["Type"\] = (\d+),(.{0,600}?)\["PlaneStock 1"\](.{0,2000}?)\n\t\t\},', t, re.S):
            if int(u.group(1)) not in carriers: continue
            for s in re.finditer(r'\["Type"\] = (\d+),\s*\["Count"\] = (\d+)', u.group(3)):
                if int(s.group(1)) in land and int(s.group(2)) > 0: bad.append('C6 %s: carrier class %s stock has land-only class %s x%s' % (rel, u.group(1), s.group(1), s.group(2)))
    return bad


def _put_back(o):
    r = o['table'][0]; k = r[0].lower(); o['scenes'][k] = o['input'][k]
def _bad_repl(o):
    r = o['table'][0]; r[4] = 'J5N_Tenrai'
def _extra(o):
    k = o['table'][0][0].lower(); o['scenes'][k] = re.sub(r'(Count = E PlaneCount :\s*"?\s*)(\d+)', lambda m: m.group(1) + str(int(m.group(2)) + 1), o['scenes'][k], count=1)
def _unlisted(o): o['files.tsv'] = [l.replace('+' + LAYER, '').replace('\t' + LAYER + '\t', '\tworld\t') for l in o['files.tsv']]
def _inc(o): o['inc'] = o['inc'].replace('AIRGROUP_PLANE(329, kFighter, "J6K Jinpu", 0, false)', 'AIRGROUP_PLANE(329, kFighter, "J6K Jinpu", 0, true)')
def _lua(o):
    o['lua']['plant.lua'] = '\t\t{\n\t\t\t["Type"] = 271,\n\t\t\t["PlaneStock 1"] = {\n\t\t\t\t["Type"] = 183, ["Count"] = 30,\n\t\t\t},\n\t\t},\n'
def _kamikaze_back(o):   # 24.12: a KamikazeOscar put back on a carrier must be caught (C1 sees kamikaze types by their base airframe)
    r = next((x for x in o['table'] if x[3] == 'KamikazeOscar'), None)
    if r: o['scenes'][r[0].lower()] = o['input'][r[0].lower()]
    else: o['table'].append(['plant.scn', 'none', 'none', 'KamikazeOscar', 'KamikazeZero', '0', '', 'no kamikaze row in the table'])
PLANTS = {'kamikaze_back': _kamikaze_back, 'put_back': _put_back, 'bad_repl': _bad_repl, 'extra_edit': _extra, 'not_listed': _unlisted, 'inc_disagree': _inc, 'lua_stock': _lua}


def run_checks(plant):
    base = load(); bad = checks(base)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('layer 32 carrierfix checks: C1 no land-only plane on a carrier (%d scenes), C2 = input + %d type edits, C3 replacements, C4 files.tsv/before, '
          'C5 airgroup_data.inc (%s), C6 mission Lua stocks: PASS' % (len(base['scenes']), len(base['table']), REPO))
    if plant:
        missed = []
        for nm, f in PLANTS.items():
            o = {k: (dict(v) if isinstance(v, dict) else [list(x) for x in v] if k == 'table' else list(v) if isinstance(v, list) else v) for k, v in base.items()}
            f(o)
            if not checks(o): missed.append(nm)
        print('layer 32 plants: %d of %d caught%s' % (len(PLANTS) - len(missed), len(PLANTS), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: return 1
    return 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
