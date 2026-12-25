"""unitsel_layer.py - layer 34 of scale_release_stage (B20.12, branch unitsel, 23.12): the unit selection page before a mission lists the mission's
real fleet. STAGED only: no install.
Owner (23.12, B20.11 picture of IJN20): DESIGNATED UNITS listed Slava x3, Kirov x3, Type 055 x3, Steregushchiy x14, Kongo DDG x3 that are not in the
fleet. DESIGNATED = exactly the units of the mission (with their counts, not changeable); UPGRADEABLE = the player's changeable classes, each may be
swapped for a better class of its type (modern / what-if ones too) within the game's upgrade mechanism.
Why the rows were there: the mod tools appended classes to `allunitsid` of the missiontree side blocks (tools/mod_tools/scripts/missile_upgrade.py, 12-05:
1012 977 982 979 1023 to the Japanese blocks, 969 978 985 1022 984 to the Allied ones; CHG_UNLOCK 11-29: 59 254 388 986 987; BSM01_UNLOCK 12-02 jets)
to "load the models for the upgrades". That is not where the upgrades come from: the page (50EF80 / 50A400) offers, for a changeable row, every
VehicleClass of the same Type with Unlock = true, a unit library entry and the side's races - read from vehicleclasses.lua / unitlib.lua, not from
allunitsid - and the chosen class is loaded with the scene like any unit (the class's Mesh). An allunitsid entry that is not in `changeables` only makes
a "fixed" row; one whose class is not in the mission is a phantom row (and a crash risk: install_log PERRY_DD, AV 0x501A7A, when it has no library entry).
Edit: in every side block of scripts/datatables/missiontree.lua, the allunitsid / allunitsnum entries that are designated (not in changeables) and whose
class is not in the mission are removed (both lists, same index). In the mission = the class is placed in the mission's scene (any party, carrier plane
stocks included) or named by its stage script (PrepareClass / AddShipyardStock / SpawnNew numbers, ["Type"] = n tables, a class enum name in quotes).
Coordinator 23.12: the same for the changeable (upgradeable) entries whose class is not in the mission (allunitsid / allunitsnum and changeables):
swapping a class the player does not have changes nothing. The locked (bonus) lists and every other line stay.
Table: unitsel_changes.tsv (mission, side, class, count, kind designated / changeable, name).
Run after layer 23 newmis (build_release.py STEPS; the last layer that writes missiontree.lua), or alone on a built stage:
  BSP_STAGE_OUT=<dir> python -B unitsel_layer.py [--check] [--plant]      (--revert undoes it on that stage)
Checks: U1 every side block parses, allunitsid / allunitsnum have the same length; the output = the input minus exactly the table's rows (order kept);
U2 every designated and changeable entry of every block is in its mission (a phantom row fails); U3 changeables = the input's minus the table's,
the lock lists are the input's; U4 every class the
page can offer as an upgrade (Unlock = true, unit library entry, Race > 0) has its Mesh model in the overlay or the game (no missing model at a swap);
U5 files.tsv / before\\. Plants: phantom (977 back into IJN20), changeable_back (14 Akizuki back as an IJN20 upgradeable row), dropped_real (a real designated entry removed), count_shift (a count moved to its
neighbour), changeable_lost (a changeable entry removed), no_mesh (an offered class's model missing), not_listed.
"""
import os, re, shutil, sys

HERE = os.path.dirname(os.path.abspath(__file__))
STAGE = os.environ.get('BSP_STAGE_OUT') or HERE
GAME = os.environ.get('BSP_GAME') or r'C:\BSP\BSP_Source\out\game'
OUT = os.path.join(STAGE, 'overlay')
BEFORE = os.path.join(STAGE, 'before')
INPUT = os.path.join(STAGE, 'unitsel_input')
LAYER = 'unitsel'
TSV = 'unitsel_changes.tsv'
MT = 'scripts/datatables/missiontree.lua'


def rd(p): return open(p, 'rb').read().decode('latin-1')
def wr(p, t):
    os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(t.encode('latin-1'))


_CASE = {}
def find(rel):
    """the overlay's file, else the game's; the path's case does not matter (the game's file system ignores it)"""
    rel = rel.replace('\\', '/').strip('/')
    for base in (OUT, GAME):
        key = (base, rel.lower())
        if key in _CASE:
            if _CASE[key]: return _CASE[key]
            continue
        cur = base
        for part in rel.split('/'):
            if not os.path.isdir(cur): cur = None; break
            hit = [x for x in os.listdir(cur) if x.lower() == part.lower()]
            if not hit: cur = None; break
            cur = os.path.join(cur, hit[0])
        _CASE[key] = cur if cur and os.path.isfile(cur) else None
        if _CASE[key]: return _CASE[key]
    return None


def text_of(rel):
    p = find(rel); return rd(p) if p else None


# ---- the missiontree side blocks -------------------------------------------------------------------------------------------------------------------
LIST = r'\["%s"\]\s*=\s*\{([^}]*)\}'
def items(body): return re.findall(r'"?(-?\d+)"?', body)


def blocks(t):
    """every side block: mission id, side, the spans and values of its lists (allunitsid, allunitsnum, changeables, lock lists)"""
    out = []
    for m in re.finditer(LIST % 'allunitsid', t):
        pre = t[:m.start()]
        if pre.rfind('--[[') > pre.rfind(']]'): continue                             # inside a block comment
        line = pre[pre.rfind('\n') + 1:]
        if '--' in line: continue                                                   # a commented-out line
        side = max((pre.rfind('["%s"]' % k), k) for k in ('allied', 'japanese'))[1]
        mid = re.findall(r'\["id"\]\s*=\s*"([^"]+)"', pre); mid = mid[-1] if mid else '?'
        b = {'id': mid, 'side': side, 'pos': m.start()}
        end = t.find('["allunitsid"]', m.end()); end = len(t) if end < 0 else end
        for k in ('allunitsid', 'allunitsnum', 'changeables', 'allunitslockid', 'allunitslocknum'):
            mm = re.compile(LIST % k).search(t, m.start(), end)
            b[k] = (items(mm.group(1)), mm.span(1), '"' in mm.group(1)) if mm else None
        out.append(b)
    return out


def scene_of(mt, mid):
    """the mission's scene (universe/scenes/missions/...), from its own entry only (up to the next ["id"])"""
    m = re.search(r'\["id"\]\s*=\s*"%s"' % re.escape(mid), mt)
    if not m: return None
    nxt = re.compile(r'\["id"\]\s*=\s*"').search(mt, m.end()); seg = mt[m.start():nxt.start() if nxt else len(mt)]
    seg = re.sub(r'--[^\n]*', '', seg)
    sf = re.search(r'\["sceneFile"\]\s*=\s*sceneFilePath\s*\.\.\s*"([^"]+)"', seg)
    if sf: return 'universe/scenes/missions/' + sf.group(1).strip()
    sf = re.search(r'\["sceneFile"\]\s*=\s*"([^"]+)"', seg)
    return sf.group(1).strip() if sf else None


# ---- what is in a mission ---------------------------------------------------------------------------------------------------------------------------
_EN = {}
def enum_ids():
    """(enum group, name) -> class number, from global.enums"""
    if not _EN:
        t = text_of('universe/library/global.enums')
        for grp, body in re.findall(r'enum (\w+Classes)\s*\{([^}]*)', t):
            for n, i in re.findall(r'([^\s=,]+)\s*=\s*(\d+)', body): _EN[(grp, n.strip('"'))] = int(i)
    return _EN


_PRES = {}
def present(scene_rel):
    """class numbers in the mission: the scene (any party, plane stocks) + its stage script; None = no scene"""
    if scene_rel in _PRES: return _PRES[scene_rel]
    t = text_of(scene_rel) if scene_rel else None
    if t is None: _PRES[scene_rel] = None; return None
    en = enum_ids(); ids = set()
    for g, n in re.findall(r'E\s+(\w+Classes)\s*:\s*([^\s;]+)\s*;', t):
        if (g, n) in en: ids.add(en[(g, n)])
    for st in re.findall(r'StageScript\w*\s*=\s*S\s*"([^"]+)"', t):
        if not st: continue
        s = text_of('scripts/missions/' + st.replace('\\', '/') + '.lua') or text_of(st.replace('\\', '/') + '.lua')
        if not s: continue
        s = re.sub(r'--\[\[.*?\]\]', '', s, flags=re.S); s = re.sub(r'--[^\n]*', '', s)
        ids |= {int(x) for x in re.findall(r'PrepareClass\s*\(\s*(\d+)', s)}
        ids |= {int(x) for x in re.findall(r'AddShipyardStock\s*\(\s*[^,]+,\s*(\d+)', s)}
        ids |= {int(x) for x in re.findall(r'SpawnNew\w*\s*\([^)]*?\b(\d{1,4})\b', s)}
        ids |= {int(x) for x in re.findall(r'\["?Type"?\]?\s*=\s*(\d+)', s)}
        quoted = set(re.findall(r'"([^"\\]+)"', s))
        ids |= {i for (g, n), i in en.items() if n in quoted}
    _PRES[scene_rel] = ids
    return ids


# ---- the edit ---------------------------------------------------------------------------------------------------------------------------------------
def names():
    """class number -> name (vehicleclasses.lua comment / unitlib Name) for the table"""
    out = {}
    t = text_of('scripts/datatables/autoload/vehicleclasses.lua') or ''
    for n, c in re.findall(r'^VehicleClass\[(\d+)\]\s*=\s*--\s*([^\n(]*)', t, re.M): out[int(n)] = c.strip()
    return out


def phantoms(t):
    """[(block, [allunitsid indices to drop], [changeable classes to drop])]: every entry, designated or changeable, whose class is not in the
    mission (coordinator 23.12: an upgradeable row of a class the player does not have contradicts "upgradeable = the player's own classes")"""
    out = []
    for b in blocks(t):
        ids = b['allunitsid'][0]; chg = b['changeables'][0] if b['changeables'] else []
        have = present(scene_of(t, b['id']))
        if have is None: continue                                                   # no scene found: the block stays as it is (reported by U2)
        drop = [i for i, c in enumerate(ids) if int(c) not in have]
        dchg = [c for c in chg if int(c) not in have]
        if drop or dchg: out.append((b, drop, dchg))
    return out


def fmt(vals, quoted):
    return ','.join(('"%s"' % v) if quoted else v for v in vals)


def edit(t):
    """(new text, rows) - rows: (mission, side, class, count, kind); kind designated / changeable; count '' = a changeables entry without a row"""
    edits, rows = [], []
    for b, drop, dchg in phantoms(t):
        ids, sid, qid = b['allunitsid']; num, snum, qnum = b['allunitsnum']
        chg = b['changeables'][0] if b['changeables'] else []
        keep = [i for i in range(len(ids)) if i not in drop]
        if drop:
            edits.append((sid, fmt([ids[i] for i in keep], qid))); edits.append((snum, fmt([num[i] for i in keep if i < len(num)], qnum)))
        if dchg:
            edits.append((b['changeables'][1], fmt([c for c in chg if c not in dchg], b['changeables'][2])))
        rows += [(b['id'], b['side'], ids[i], num[i] if i < len(num) else '', 'changeable' if ids[i] in chg else 'designated') for i in drop]
        rows += [(b['id'], b['side'], c, '', 'changeable') for c in dchg if c not in ids]
    out, last = [], 0
    for (a, z), s in sorted(edits):
        out += [t[last:a], s]; last = z
    out.append(t[last:])
    return ''.join(out), rows


# ---- apply / revert ---------------------------------------------------------------------------------------------------------------------------------
def read_tsv():
    ft = os.path.join(STAGE, 'files.tsv'); return ft, open(ft, encoding='utf-8').read().rstrip('\n').split('\n')


def apply():
    ft, lines = read_tsv(); rows = {l.split('\t')[0].lower(): l for l in lines[1:]}
    if any(LAYER in l.split('\t')[1].split('+') for l in lines[1:]): sys.exit('unitsel_layer: the overlay already has this layer (--revert first)')
    p = find(MT); t = rd(p); new, table = edit(t)
    if os.path.normcase(os.path.abspath(p)).startswith(os.path.normcase(os.path.abspath(OUT)) + os.sep):   # an overlay file (slashes and case do not matter)
        f = rows[MT.lower()].split('\t'); rows[MT.lower()] = '%s\t%s+%s\t%s' % (f[0], f[1], LAYER, f[2])
    else:
        b = os.path.join(BEFORE, MT); os.makedirs(os.path.dirname(b), exist_ok=True); shutil.copy2(p, b)
        rows[MT.lower()] = '%s\t%s\tTrue' % (MT, LAYER)
    wr(os.path.join(INPUT, MT), t); wr(os.path.join(OUT, MT), new)
    open(ft, 'w', encoding='utf-8', newline='\n').write('\n'.join([lines[0]] + list(rows.values())) + '\n')
    nm = names()
    with open(os.path.join(STAGE, TSV), 'w', encoding='utf-8') as f:
        f.write('mission\tside\tclass\tcount\tkind\tname\n')
        for r in table: f.write('\t'.join(list(r) + [nm.get(int(r[2]), '?')]) + '\n')
    print('layer 34 unitsel: %d designated + %d upgradeable rows not in their mission removed from %d side blocks (%s)' % (
        sum(r[4] == 'designated' for r in table), sum(r[4] == 'changeable' for r in table), len({(r[0], r[1]) for r in table}), TSV))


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
    print('layer 34 unitsel reverted')


# ---- checks -----------------------------------------------------------------------------------------------------------------------------------------
def offers():
    """{class: mesh paths} of every class the page can offer as an upgrade: Unlock = true, Race > 0, in unitlib.lua"""
    vc = text_of('scripts/datatables/autoload/vehicleclasses.lua'); ul = text_of('scripts/datatables/unitlib.lua')
    lib = {int(x) for x in re.findall(r'\["VehicleClass"\]\s*=\s*(\d+)', re.sub(r'--[^\n]*', '', ul))}
    out = {}
    heads = list(re.finditer(r'^VehicleClass\[(\d+)\]\s*=', vc, re.M))
    for k, h in enumerate(heads):
        n = int(h.group(1)); body = vc[h.end():heads[k + 1].start() if k + 1 < len(heads) else len(vc)]
        body = re.sub(r'--[^\n]*', '', body)
        if not re.search(r'\["Unlock"\]\s*=\s*true', body) or n not in lib: continue
        race = re.search(r'\["Race"\]\s*=\s*(\d+)', body)
        if not race or int(race.group(1)) <= 0: continue
        mesh = re.search(r'\["Mesh"\]\s*=\s*(?:Platform\s*\(\s*"([^"]+)"\s*,\s*"([^"]+)"\s*\)|"([^"]+)")', body)
        out[n] = [x for x in (mesh.groups() if mesh else ()) if x]
    return out


def load():
    o = {'files.tsv': read_tsv()[1], 'mt': rd(os.path.join(OUT, MT)), 'input': rd(os.path.join(INPUT, MT)),
         'table': [l.split('\t') for l in open(os.path.join(STAGE, TSV), encoding='utf-8').read().rstrip('\n').split('\n')[1:] if l],
         'offers': offers(), 'missing_files': set()}
    return o


def checks(o):
    bad = []; t, tin = o['mt'], o['input']
    out_b, in_b = blocks(t), blocks(tin)
    # U1 parse + lengths + output = input - table rows
    if len(out_b) != len(in_b): bad.append('U1 %d side blocks in the output, %d in the input' % (len(out_b), len(in_b)))
    by = {}
    gone = {}
    for r in o['table']:
        if r[3] != '': by.setdefault((r[0], r[1]), []).append((r[2], r[3]))
        if r[4] == 'changeable': gone.setdefault((r[0], r[1]), set()).add(r[2])
    for b, a in zip(out_b, in_b):
        if (b['id'], b['side']) != (a['id'], a['side']): bad.append('U1 block order: %s %s / %s %s' % (b['id'], b['side'], a['id'], a['side'])); continue
        ids, num = b['allunitsid'][0], b['allunitsnum'][0] if b['allunitsnum'] else []
        if len(ids) != len(num): bad.append('U1 %s %s: %d allunitsid, %d allunitsnum' % (b['id'], b['side'], len(ids), len(num)))
        want = list(zip(a['allunitsid'][0], a['allunitsnum'][0]))
        for c in by.get((b['id'], b['side']), []):
            if c in want: want.remove(c)
            else: bad.append('U1 %s %s: table row %s x%s is not in the input' % (b['id'], b['side'], c[0], c[1]))
        if list(zip(ids, num)) != want: bad.append('U1 %s %s: output rows %s != input minus the table %s' % (b['id'], b['side'], list(zip(ids, num))[:6], want[:6]))
        # U3 changeables = input minus the table's changeable classes (order kept); locks untouched
        if b['changeables'] or a['changeables']:
            want_c = [c for c in (a['changeables'] or [[]])[0] if c not in gone.get((b['id'], b['side']), set())]
            if (b['changeables'] or [[]])[0] != want_c: bad.append('U3 %s %s: changeables %s != input minus the table %s' % (b['id'], b['side'], (b['changeables'] or [[]])[0][:8], want_c[:8]))
        for k in ('allunitslockid', 'allunitslocknum'):
            if (b[k] or [None])[0] != (a[k] or [None])[0]: bad.append('U3 %s %s: %s changed' % (b['id'], b['side'], k))
        # U2 every designated and every upgradeable entry is in the mission
        have = present(scene_of(t, b['id']))
        if have is None: continue
        chg = set(b['changeables'][0]) if b['changeables'] else set()
        for c in ids:
            if int(c) not in have: bad.append('U2 %s %s: %s class %s is not in the mission (phantom row)' % (b['id'], b['side'], 'upgradeable' if c in chg else 'designated', c))
        for c in chg:
            if int(c) not in have and c not in ids: bad.append('U2 %s %s: changeable class %s is not in the mission' % (b['id'], b['side'], c))
    # U4 every upgrade option has its model
    for n, meshes in sorted(o['offers'].items()):
        if not meshes: bad.append('U4 class %d: offered as an upgrade, no Mesh' % n); continue
        if not any(m.lower() not in o['missing_files'] and find(m) for m in meshes): bad.append('U4 class %d: offered as an upgrade, model %s missing' % (n, meshes[0]))
    # U5 files.tsv / before
    rows = {l.split('\t')[0].lower(): l.split('\t') for l in o['files.tsv'][1:]}
    f = rows.get(MT.lower())
    if not f or LAYER not in f[1].split('+'): bad.append('U5 files.tsv: %s not listed for %s' % (MT, LAYER))
    elif f[2] == 'True' and not os.path.exists(os.path.join(BEFORE, f[0])): bad.append('U5 before\\%s missing' % f[0])
    return bad


def _phantom(o):                                                                     # 977 (Slava) back into IJN20's designated rows
    o['mt'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsid"\]\s*=\s*\{)([^}]*)(\},\s*\["allunitsnum"\]\s*=\s*\{)([^}]*)\}',
                     lambda m: m.group(1) + m.group(2) + ',"977"' + m.group(3) + m.group(4) + ',"3"}', o['mt'], count=1, flags=re.S)
    o['input'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsid"\]\s*=\s*\{)([^}]*)(\},\s*\["allunitsnum"\]\s*=\s*\{)([^}]*)\}',
                        lambda m: m.group(1) + m.group(2) + ',"977"' + m.group(3) + m.group(4) + ',"3"}', o['input'], count=1, flags=re.S)
    o['table'] = [r for r in o['table'] if not (r[0] == 'IJN20' and r[2] == '977')]
def _changeable_back(o):                                                            # 14 (Akizuki, not in IJN20) back as an upgradeable row
    rx = r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsid"\]\s*=\s*\{)([^}]*)(\},\s*\["allunitsnum"\]\s*=\s*\{)([^}]*)(\}.*?\["changeables"\]\s*=\s*\{)([^}]*)\}'
    f = lambda m: m.group(1) + m.group(2) + ',"14"' + m.group(3) + m.group(4) + ',"14"' + m.group(5) + m.group(6) + ',"14"}'
    o['mt'] = re.sub(rx, f, o['mt'], count=1, flags=re.S); o['input'] = re.sub(rx, f, o['input'], count=1, flags=re.S)
    o['table'] = [r for r in o['table'] if not (r[0] == 'IJN20' and r[2] == '14')]
def _dropped_real(o):                                                                # IJN20's first designated entry (77 Gyoraitei x10) removed
    o['mt'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsid"\]\s*=\s*\{[^}]*?)"77",', r'\1', o['mt'], count=1, flags=re.S)
    o['mt'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsnum"\]\s*=\s*\{(?:"\d+",){11})"10",', r'\1', o['mt'], count=1, flags=re.S)
def _count_shift(o):
    o['mt'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["allunitsnum"\]\s*=\s*\{)"1","1"', r'\1"2","1"', o['mt'], count=1, flags=re.S)
def _changeable_lost(o):
    o['mt'] = re.sub(r'(\["id"\]\s*=\s*"IJN20".*?\["changeables"\]\s*=\s*\{)"93",', r'\1', o['mt'], count=1, flags=re.S)
def _no_mesh(o): o['missing_files'] = {m.lower() for m in o['offers'].get(977, [])}
def _unlisted(o): o['files.tsv'] = [l.replace('+' + LAYER, '') for l in o['files.tsv']]
PLANTS = {'phantom': _phantom, 'changeable_back': _changeable_back, 'dropped_real': _dropped_real, 'count_shift': _count_shift, 'changeable_lost': _changeable_lost, 'no_mesh': _no_mesh,
          'not_listed': _unlisted}


def run_checks(plant):
    base = load(); bad = checks(base)
    for b in bad: print('FAIL', b)
    if bad: return 1
    print('layer 34 unitsel checks: U1 = input - %d rows (%d side blocks), U2 every designated and upgradeable row in its mission, U3 changeables = input - table, locks kept, '
          'U4 %d upgrade classes have their model, U5 files.tsv: PASS' % (len(base['table']), len(blocks(base['mt'])), len(base['offers'])))
    if plant:
        missed = []
        for nm, f in PLANTS.items():
            o = {k: (set(v) if isinstance(v, set) else dict(v) if isinstance(v, dict) else [list(x) for x in v] if k == 'table' else list(v) if isinstance(v, list) else v)
                 for k, v in base.items()}
            before = (o['mt'], o['files.tsv'], o['missing_files'])
            f(o)
            if (o['mt'], o['files.tsv'], o['missing_files']) == before: missed.append(nm + '(no effect)'); continue
            if not checks(o): missed.append(nm)
        print('layer 34 plants: %d of %d caught%s' % (len(PLANTS) - len(missed), len(PLANTS), (' MISSED ' + ', '.join(missed)) if missed else ''))
        if missed: return 1
    return 0


if __name__ == '__main__':
    if '--revert' in sys.argv: revert(); sys.exit(0)
    if '--check' not in sys.argv: apply()
    sys.exit(run_checks('--plant' in sys.argv))
