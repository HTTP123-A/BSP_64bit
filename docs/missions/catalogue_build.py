"""catalogue_build.py - builds docs/missions/catalogue.tsv: one row per single-player menu mission (read only on game data).

  python -B docs/missions/catalogue_build.py [--only ID,ID] [--no-cache]

Sources (never written):
  menu      C:/BSP/BSP_Source/out/game/scripts/datatables/missiontree.lua  MissionTree["missionGroups"] (tokeniser as tools/newmis/layer.py)
  scenes    universe/scenes/missions/**/*.scn  (parsed with world/wlib.parse_scene: entity blocks, localframe row 4 = position)
  scripts   scripts/missions/**/*.lua  (StageScript of the scene header): SetParty, this.Objectives Text, group tables, spawns
  classes   world/cache/classes.json (ship type, gun range today / new per ShipClasses name)
  original  world/dump/<scene>.tsv (positions BEFORE the 22.12 far/scale move) -> spread_orig_km
Output: catalogue.tsv, and the generated sections (counts, full table) of MISSION_REDESIGN.md between its <!-- ... START/END --> markers.
Verdicts: auto_verdict() rules + OVERRIDE (hand review) + BENIGN_FIX; see MISSION_REDESIGN.md section 1.
Units: engine metres; the HUD shows engine/500 km (1 displayed km = 500 m) once the L1 metric is installed. All *_km columns are ENGINE km.
Cache: per-scene results go to %TEMP%/missionkit_catalogue_cache.json (key = file size + mtime), so a stopped run resumes fast.
"""
import argparse, csv, json, math, os, re, sys, time

GAME = 'C:/BSP/BSP_Source/out/game/'
WORLD = 'C:/BSP/Battlestation Pacifics/MOD/docs/proposals/scale_ranges/world/'
HERE = os.path.dirname(os.path.abspath(__file__))
OUT_TSV = os.path.join(HERE, 'catalogue.tsv')
CACHE = os.path.join(os.environ.get('TEMP', HERE), 'missionkit_catalogue_cache.json')
sys.path.insert(0, WORLD)
import wlib as W  # noqa: E402  (parse_scene, val, side, SHIPKINDS)

LINK = 3000.0          # single-linkage: ships within 3 km engine are one group
MAJOR = 3              # a "major" group has >= 3 ships (lone subs / PT boats are not a task force)

# ---------------------------------------------------------------- missiontree (copy of tools/newmis/layer.py tokeniser)
TOK = re.compile(r'''
 (?P<ws>\s+)
|(?P<bcom>--\[(?P<eq>=*)\[.*?\](?P=eq)\])
|(?P<lcom>--[^\n]*)
|(?P<lstr>\[(?P<eq2>=*)\[.*?\](?P=eq2)\])
|(?P<str>"(?:\\.|[^"\\\n])*"|'(?:\\.|[^'\\\n])*')
|(?P<num>-?\d+(?:\.\d*)?(?:[eE][-+]?\d+)?|-?\.\d+)
|(?P<name>[A-Za-z_][A-Za-z0-9_]*)
|(?P<op>\.\.|==|~=|<=|>=|[{}\[\]=,;().+\-*/<>#:%^])
''', re.S | re.X)


def tokens(text):
    pos, out = 0, []
    while pos < len(text):
        m = TOK.match(text, pos)
        if not m: raise SyntaxError('bad char %r at %d' % (text[pos], pos))
        k = m.lastgroup
        if k in ('eq', 'eq2'): k = 'bcom' if m.group('bcom') else 'lstr'
        if k not in ('ws', 'bcom', 'lcom'): out.append((k, m.group(), m.start(), m.end()))
        pos = m.end()
    return out


class Parser:
    def __init__(self, toks): self.t, self.i = toks, 0
    def peek(self, o=0): return self.t[self.i + o] if self.i + o < len(self.t) else (None, None, -1, -1)
    def take(self, v=None):
        tk = self.t[self.i]
        if v is not None and tk[1] != v: raise SyntaxError('want %r got %r at %d' % (v, tk[1], tk[2]))
        self.i += 1; return tk
    def value(self):
        if self.peek()[1] == '{': return self.table()
        parts = []
        while True:
            k, v, s, e = self.take()
            if k == 'str': parts.append(re.sub(r'\\(.)', lambda m: {'n': '\n', 't': '\t'}.get(m[1], m[1]), v[1:-1]))
            elif k == 'num': parts.append(float(v) if '.' in v or 'e' in v.lower() else int(v))
            elif k == 'name': parts.append({'nil': None, 'true': True, 'false': False}[v] if v in ('nil', 'true', 'false') else '$' + v)
            else: raise SyntaxError('value %r at %d' % (v, s))
            if self.peek()[1] == '..': self.take(); continue
            break
        return parts[0] if len(parts) == 1 else ''.join(str(p) for p in parts)
    def table(self):
        start = self.take('{')[2]; arr, d = [], {}
        while self.peek()[1] != '}':
            k, v, s, e = self.peek()
            if v == '[':
                self.take(); key = self.value(); self.take(']'); self.take('='); d[key] = self.value()
            elif k == 'name' and self.peek(1)[1] == '=':
                self.take(); self.take('='); d[v] = self.value()
            else: arr.append(self.value())
            if self.peek()[1] in (',', ';'): self.take()
        end = self.take('}')[3]
        return {'arr': arr, 'd': d, 'span': (start, end)}


def menu():
    text = open(GAME + 'scripts/datatables/missiontree.lua', encoding='latin-1').read()
    toks = tokens(text); p = Parser(toks)
    hit = [j for j, t in enumerate(toks) if t[1] == '"missionGroups"' and toks[j - 1][1] == '[' and toks[j - 2][1] == 'MissionTree']
    p.i = hit[0] + 3
    out = []
    for gi, g in enumerate(p.table()['arr']):
        gname = g['d'].get('groupName')
        for e in g['d']['missions']['arr']:
            d = e['d']
            side = [k for k in ('japanese', 'allied') if k in d]
            objs = {}
            for s in side:
                sd = d[s]['d'] if isinstance(d[s], dict) else {}
                for k in ('primaryObjectives', 'secondaryObjectives', 'hiddenObjectives'):
                    v = sd.get(k)
                    objs.setdefault(k, [])
                    if isinstance(v, dict): objs[k] += [x for x in v['arr'] if isinstance(x, str) and x.strip()]
            out.append(dict(group=gname, gi=gi, id=d.get('id'), name=d.get('name'), scene=d.get('sceneFile'), side=side,
                            side_mission=bool(d.get('sideMission')), date=d.get('date', {}).get('arr', [])[:3] if isinstance(d.get('date'), dict) else [],
                            helpline=d.get('helpline') or '', objs=objs))
    return out


def lockit():
    """englishauthentic.lan -> {key: text} (best effort; only used for menu names that are keys)"""
    p = GAME + 'lockit/englishauthentic.lan'
    out = {}
    try:
        raw = open(p, 'rb').read()
    except OSError:
        return out
    for enc in ('utf-16', 'utf-8', 'latin-1'):
        try:
            t = raw.decode(enc); break
        except UnicodeDecodeError:
            continue
    for m in re.finditer(r'^\s*"?([\w.\-]+)"?\s*[=\t]\s*"(.*?)"\s*$', t, re.M):
        out[m.group(1).lower()] = m.group(2)
    return out


# ---------------------------------------------------------------- files
_IDX = {}


def find_file(rel):
    """case-insensitive lookup of a game file"""
    rel = rel.replace('\\', '/').lstrip('/')
    if not _IDX:
        for root, dirs, files in os.walk(GAME + 'universe/scenes'):
            for f in files:
                p = os.path.join(root, f).replace('\\', '/')
                _IDX[p[len(GAME):].lower()] = p
        for root, dirs, files in os.walk(GAME + 'scripts/missions'):
            for f in files:
                p = os.path.join(root, f).replace('\\', '/')
                _IDX[p[len(GAME):].lower()] = p
    return _IDX.get(rel.lower())


def scene_rel(sf):
    if not sf: return None
    sf = sf.replace('$sceneFilePath', 'universe/Scenes/missions/')
    return sf.strip()


# ---------------------------------------------------------------- scene analysis
CLS = json.load(open(WORLD + 'cache/classes.json', encoding='utf-8'))['classes']
PLANE_KINDS = ('PlaneSquadronGen', 'PlaneGen', 'FighterGen', 'BomberGen')


def ship_type(e):
    c = CLS.get(W.val(e, 'Type', '') or '', {})
    return c.get('type') or e.kind.replace('Gen', ''), c.get('gun_old', 0.0), c.get('gun_new', 0.0)


def clusters(pts, link=LINK):
    """single-linkage clusters of [(x, z, ...)] -> list of index lists"""
    n = len(pts); par = list(range(n))
    def f(i):
        while par[i] != i:
            par[i] = par[par[i]]; i = par[i]
        return i
    for i in range(n):
        for j in range(i + 1, n):
            if math.hypot(pts[i][0] - pts[j][0], pts[i][1] - pts[j][1]) <= link:
                a, b = f(i), f(j)
                if a != b: par[a] = b
    g = {}
    for i in range(n): g.setdefault(f(i), []).append(i)
    return sorted(g.values(), key=len, reverse=True)


def group_stats(pts):
    cl = clusters(pts)
    cents = [(sum(pts[i][0] for i in c) / len(c), sum(pts[i][1] for i in c) / len(c), len(c)) for c in cl]
    major = [c for c in cents if c[2] >= MAJOR]
    sp = lambda cs: max([math.hypot(a[0] - b[0], a[1] - b[1]) for k, a in enumerate(cs) for b in cs[k + 1:]] or [0.0])
    return dict(groups=len(cl), major=len(major), sizes='+'.join(str(c[2]) for c in cents), spread=sp(major if len(major) >= 2 else cents[:max(1, len(major))] if major else cents),
                spread_all=sp(cents), cents=cents)


def analyze_scene(path):
    sc = W.parse_scene(path)
    ships, planes, bases = [], [], []
    for e in sc['ents']:
        if e.world is None: continue
        if e.kind in W.SHIPKINDS:
            t, g0, g1 = ship_type(e)
            hd = e.heading()
            ships.append(dict(name=e.name, side=W.side(e), type=t, x=e.pos[0], z=e.pos[1], hidden=bool(W.val(e, 'Hidden', False)), gun0=g0, gun1=g1,
                              cls=W.val(e, 'Type', '?')))
        elif e.kind in PLANE_KINDS:
            hd = e.heading()
            planes.append(dict(name=e.name, side=W.side(e), x=e.pos[0], z=e.pos[1], hd=math.degrees(math.atan2(hd[0], hd[1])),
                               hidden=bool(W.val(e, 'Hidden', False)), cls=W.val(e, 'Type', '?'), top=e.parent is None))
        elif e.kind in ('CommandBuilding', 'AirField', 'Shipyard'):
            bases.append(dict(name=e.name, kind=e.kind, side=W.side(e), x=e.pos[0], z=e.pos[1]))
    info = W.scene_info(sc)
    hdr = dict(border_x=info['border_x'], border_y=info['border_y'], script=info['script'])
    del sc
    return dict(ships=ships, planes=planes, bases=bases, hdr=hdr)


def orig_positions(sid):
    """{ship name: (x, z, side, hidden)} from the pre-move world dump"""
    p = WORLD + 'dump/' + sid.replace('/', '__') + '.tsv'
    out = {}
    if not os.path.exists(p): return out
    with open(p, encoding='utf-8') as f:
        for r in csv.DictReader(f, delimiter='\t'):
            if r['row'] == 'ship':
                try: out[r['name']] = (float(r['x']), float(r['z']), r['side'], r['hidden'] == '1')
                except ValueError: pass
    return out


# ---------------------------------------------------------------- script analysis
OBJ_TEXT = re.compile(r'\["Text"\]\s*=\s*"([^"]*)"')
TABLE_INS = re.compile(r'table\.insert\(\s*(?:Mission|this)\.(\w+)\s*,\s*(FindEntity|luaFindHidden)\(\s*"([^"]+)"')


def analyze_lua(path):
    src = open(path, encoding='latin-1').read()
    code = re.sub(r'--\[\[.*?\]\]', '', src, flags=re.S)
    code = '\n'.join(l.split('--')[0] if not re.search(r'"[^"]*--', l) else l for l in code.split('\n'))
    party = re.findall(r'SetParty\(\s*this\s*,\s*(PARTY_\w+)', code)
    texts = list(dict.fromkeys(t for t in OBJ_TEXT.findall(code) if t.strip()))     # some scripts repeat the table per difficulty
    phases = set(re.findall(r'\bfunction\s+\w*?(?:MoveTo|Start|Init)?(?:Ph|Phase|Stage)(\d)\w*\s*\(', code))
    tables = {}
    for tname, fn, ent in TABLE_INS.findall(code):
        tables.setdefault(tname, []).append((ent, fn))
    return dict(party=party[0] if party else '', obj_texts=texts, tables=tables,
                n_generate=len(re.findall(r'\bGenerateObject\s*\(', code)),
                n_spawn_fn=len(re.findall(r'\bluaSpawn\w*\s*\(|\bSpawnNew\w*\s*\(|\bluaGenerate\w*\s*\(', code)),
                n_hidden_refs=len(re.findall(r'\bluaFindHidden\s*\(', code)),
                n_unhide=len(re.findall(r'\b(?:Unhide|luaUnhide\w*|SetHidden\s*\([^)]*false|Show\w*Hidden)\s*\(?', code)),
                n_lines=src.count('\n'),
                n_phase=max([1] + [int(x) for x in phases]),
                n_planes_gen=len(re.findall(r'GenerateObject\s*\([^)]*(?:Plane|Squad|G4M|B-?17|B-?25|Betty|Kate|Val|Zero|Dauntless|Avenger|Wildcat|Hellcat)', code, re.I)))


# ---------------------------------------------------------------- classification
OBJ_RULES = [  # (type, regex) in priority order for the "primary" type
    ('capture', r'\bcapture|\boccupy|\btake (?:over|the|all)\b.*\b(?:base|island|airfield|outpost)|\bseize|\binvade|\bland(?:ing)? (?:troops|on)'),
    ('defense', r'\bdefend|\bhold (?:the|out|your)|\bprotect (?:the |your )?(?:base|island|airfield|harbou?r|port|outpost|fleet|hq)|\bdefen[cs]e'),
    ('escort', r'\bescort|\bprotect (?:the |your )?(?:transport|convoy|cargo|troop|landing|tanker|carrier|battleship|ship)|\bmust survive|\bkeep .* alive|\bget .* (?:through|safely|to )'),
    ('survive', r'\bsurvive|\bescape|\bbreak (?:out|through)|\bretreat|\breach\b|\bget away'),
    ('convoy', r'\bconvoy|\bcargo|\btransports?\b|\btanker|\bmerchant|\bmarus?\b'),
    ('strike', r'\bsink|\bdestroy|\bstrike|\battack|\bbomb|\bshoot down|\bwipe out|\beliminate|\bcripple|\bkill|\bdefeat|\bneutrali[sz]e'),
    ('sortie', r'\bpatrol|\bscout|\brecon|\bfind|\bsearch|\bhunt|\bspot'),
]


def obj_types(texts):
    found = []
    for t in texts:
        tl = t.lower()
        for typ, rx in OBJ_RULES:
            if re.search(rx, tl):
                if typ == 'convoy' and re.search(r'\bprotect|\bescort|\bsurvive', tl): typ = 'escort'
                if typ == 'convoy' and re.search(r'\bsink|\bdestroy|\battack', tl): typ = 'convoy'
                if typ not in found: found.append(typ)
                break
    return found


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--only', default='')
    ap.add_argument('--no-cache', action='store_true')
    ap.add_argument('--detail', default='', help='print the groups (ships, classes, centres) of these ids instead of writing the tsv')
    a = ap.parse_args()
    if a.detail:
        return detail([x.strip().upper() for x in a.detail.split(',')])
    only = set(x.strip().upper() for x in a.only.split(',') if x.strip())
    cache = {}
    if os.path.exists(CACHE) and not a.no_cache:
        try: cache = json.load(open(CACHE, encoding='utf-8'))
        except ValueError: cache = {}
    lk = lockit()
    mt = open(GAME + 'scripts/datatables/missiontree.lua', encoding='latin-1').read()
    cnames = {m.group(1): re.sub(r'\s*\(.*$', '', m.group(2)).strip() for m in re.finditer(r'\{\s*--\s*(\w+)\s+([^\n]+)', mt)}
    entries = menu()
    rows = []
    t0 = time.time()
    for k, m in enumerate(entries):
        if only and (m['id'] or '').upper() not in only: continue
        rel = scene_rel(m['scene'])
        sp = find_file(rel) if rel else None
        nm = m['name'] if m['name'] and not str(m['name']).startswith('FE.') else (lk.get(('fe.mtree_%s_name' % (m['id'] or '')).lower()) or cnames.get(m['id']) or m['name'] or '')
        row = dict(id=m['id'], group=m['group'], gi=m['gi'], name=nm,
                   side_mission=int(m['side_mission']), date='-'.join(str(int(x)) for x in m['date']) if m['date'] else '',
                   menu_side='/'.join(m['side']), scene=(rel or ''), scene_found=int(bool(sp)))
        objs = m['objs']
        row['n_primary'] = len(objs.get('primaryObjectives', []))
        row['n_secondary'] = len(objs.get('secondaryObjectives', []))
        row['n_hidden_obj'] = len(objs.get('hiddenObjectives', []))
        row['primary_text'] = ' | '.join(objs.get('primaryObjectives', []))
        row['secondary_text'] = ' | '.join(objs.get('secondaryObjectives', []))
        if not sp:
            rows.append(row); continue
        st = os.stat(sp)
        key = '%s|%d|%d' % (sp, st.st_size, int(st.st_mtime))
        if key in cache:
            sa = cache[key]
        else:
            print('[%d/%d] parse %s (%.0fs)' % (k + 1, len(entries), sp[len(GAME):], time.time() - t0), flush=True)
            sa = analyze_scene(sp)
            cache[key] = sa
            if len(cache) % 10 == 0:
                json.dump(cache, open(CACHE, 'w', encoding='utf-8'))
        sid = sp[len(GAME):].split('universe/scenes/')[1] if 'universe/scenes/' in sp[len(GAME):] else sp
        sid = re.sub(r'^missions/', '', sid, flags=re.I)[:-4]
        row['scene_id'] = sid
        script = sa['hdr']['script']
        lp = find_file('scripts/missions/' + script + '.lua') if script else None
        if not lp and script: lp = find_file('scripts/' + script + '.lua')
        row['script'] = (lp[len(GAME):] if lp else script)
        la = analyze_lua(lp) if lp else None
        # player side
        ps = None
        if len(m['side']) == 1: ps = 'Japanese' if m['side'][0] == 'japanese' else 'Allied'
        if la and la['party']: ps = 'Japanese' if 'JAP' in la['party'] else 'Allied'      # the script's mission party wins over the menu key
        row['side_mismatch'] = int(bool(la and la['party'] and len(m['side']) == 1 and (('JAP' in la['party']) != (m['side'][0] == 'japanese'))))
        row['player'] = ps or ''
        en = 'Allied' if ps == 'Japanese' else 'Japanese'
        sh = sa['ships']
        P = [s for s in sh if s['side'] == ps and not s['hidden']]
        E = [s for s in sh if s['side'] == en and not s['hidden']]
        row['p_ships'] = len(P); row['e_ships'] = len(E)
        row['p_hidden'] = sum(1 for s in sh if s['side'] == ps and s['hidden'])
        row['e_hidden'] = sum(1 for s in sh if s['side'] == en and s['hidden'])
        tc = {}
        for s in P: tc[s['type']] = tc.get(s['type'], 0) + 1
        row['p_types'] = ' '.join('%s%d' % (t[:2], n) for t, n in sorted(tc.items(), key=lambda x: -x[1]))
        row['p_cv'] = tc.get('MotherShip', 0)
        pl = sa['planes']
        row['p_planes'] = sum(1 for q in pl if q['side'] == ps and not q['hidden']); row['e_planes'] = sum(1 for q in pl if q['side'] == en and not q['hidden'])
        row['planes_hidden'] = sum(1 for q in pl if q['hidden'])
        bs = sa['bases']
        row['p_bases'] = sum(1 for b in bs if b['side'] == ps and b['kind'] == 'CommandBuilding')
        row['e_bases'] = sum(1 for b in bs if b['side'] == en and b['kind'] == 'CommandBuilding')
        row['airfields'] = sum(1 for b in bs if b['kind'] == 'AirField')
        gs = group_stats([(s['x'], s['z']) for s in P]) if P else dict(groups=0, major=0, sizes='', spread=0.0, spread_all=0.0, cents=[])
        row['p_groups'] = gs['groups']; row['p_major_groups'] = gs['major']; row['p_group_sizes'] = gs['sizes']
        row['p_group_centres'] = ' '.join('%d@%.0f,%.0f' % (c[2], c[0] / 1000, c[1] / 1000) for c in gs['cents'][:8])
        row['spread_km'] = round(gs['spread'] / 1000, 1); row['spread_all_km'] = round(gs['spread_all'] / 1000, 1)
        PA = [s for s in sh if s['side'] == ps]
        ga = group_stats([(s['x'], s['z']) for s in PA]) if PA else dict(major=0, spread=0.0, sizes='')
        row['p_all_major_groups'] = ga['major']; row['p_all_group_sizes'] = ga['sizes']; row['spread_incl_hidden_km'] = round(ga['spread'] / 1000, 1)
        row['scene_trailing_space'] = int(bool(m['scene']) and m['scene'] != m['scene'].strip())
        # original (pre far/scale move) spread
        op = orig_positions(sid)
        if op:
            OP = [(v[0], v[1]) for n, v in op.items() if v[2] == ps and not v[3]]
            og = group_stats(OP) if OP else None
            row['p_major_groups_orig'] = og['major'] if og else 0
            row['spread_orig_km'] = round(og['spread'] / 1000, 1) if og else 0.0
        # nearest enemy / gun range
        best, rng0, rng1 = None, 0, 0
        for s in P:
            for o in E:
                d = math.hypot(s['x'] - o['x'], s['z'] - o['z'])
                if best is None or d < best[0]: best = (d, s['name'], o['name'])
                if d < max(s['gun0'], o['gun0']): rng0 += 1
                if d < max(s['gun1'], o['gun1']): rng1 += 1
        row['nearest_enemy_km'] = round(best[0] / 1000, 2) if best else ''
        row['nearest_pair'] = '%s-%s' % (best[1], best[2]) if best else ''
        row['pairs_in_gun_today'] = rng0; row['pairs_in_gun_new'] = rng1
        eb = [b for b in bs if b['side'] == en and b['kind'] in ('CommandBuilding', 'AirField')]
        row['nearest_enemy_base_km'] = round(min(math.hypot(s['x'] - b['x'], s['z'] - b['z']) for s in P for b in eb) / 1000, 1) if (P and eb) else ''
        # enemy planes placed in the scene (top level; hidden ones are spawn templates): heading vs. nearest player ship / base,
        # and "spawned at its own island": within 4 km of an enemy-side base / airfield / shipyard
        bad, isl = [], []
        tg = [(s['x'], s['z']) for s in PA] + [(b['x'], b['z']) for b in bs if b['side'] == ps]
        own = [(b['x'], b['z']) for b in bs if b['side'] == en]
        row['e_planes_all'] = sum(1 for q in pl if q['side'] == en and q['top'])
        for q in pl:
            if q['side'] != en or not q['top'] or not tg: continue
            tx, tz = min(tg, key=lambda t: math.hypot(t[0] - q['x'], t[1] - q['z']))
            brg = math.degrees(math.atan2(tx - q['x'], tz - q['z']))
            off = abs((q['hd'] - brg + 180) % 360 - 180)
            dn = min([math.hypot(q['x'] - b[0], q['z'] - b[1]) for b in own] or [1e9])
            if off > 100:
                bad.append('%s(%s,off%d,base%.1fkm)' % (q['name'], q['cls'], off, dn / 1000))
                if dn < 4000: isl.append(q['name'])
        # heading that was right in the original (pre far-move) layout but is wrong now: spawn left behind when the fleets were moved
        op_all = [(v[0], v[1]) for n, v in orig_positions(sid).items() if v[2] == ps]
        stale = []
        if op_all and tg:
            for q in pl:
                if q['side'] != en or not q['top']: continue
                def off_to(pts):
                    tx, tz = min(pts, key=lambda t: math.hypot(t[0] - q['x'], t[1] - q['z']))
                    return abs((q['hd'] - math.degrees(math.atan2(tx - q['x'], tz - q['z'])) + 180) % 360 - 180)
                if off_to(tg) > 100 and off_to(op_all + [(b['x'], b['z']) for b in bs if b['side'] == ps]) < 60: stale.append(q['name'])
        row['e_planes_stale_heading'] = len(stale)
        row['e_planes_heading_away'] = len(bad)
        row['e_planes_away_at_island'] = len(isl)
        row['e_planes_away_names'] = ' '.join(bad[:8])
        if la:
            row['lua_party'] = la['party']; row['lua_obj_texts'] = len(la['obj_texts'])
            row['lua_obj_text'] = ' | '.join(la['obj_texts'])[:600]
            row['lua_tables'] = len(la['tables'])
            pnames = set(s['name'] for s in sh if s['side'] == ps)
            row['lua_player_tables'] = sum(1 for t, v in la['tables'].items() if sum(1 for n, f in v if n in pnames) >= 2)
            row['lua_generate'] = la['n_generate']; row['lua_find_hidden'] = la['n_hidden_refs']; row['lua_lines'] = la['n_lines']
            row['lua_phases'] = la['n_phase']
        texts = objs.get('primaryObjectives', []) + (la['obj_texts'] if la else [])
        ot = obj_types(texts)
        row['obj_types'] = ','.join(ot) if ot else 'free'
        rows.append(row)
    json.dump(cache, open(CACHE, 'w', encoding='utf-8'))
    verdicts(rows)
    cols = []
    for r in rows:
        for c in r:
            if c not in cols: cols.append(c)
    with open(OUT_TSV, 'w', encoding='utf-8', newline='') as f:
        w = csv.DictWriter(f, cols, delimiter='\t', extrasaction='ignore', lineterminator='\n')
        w.writeheader()
        for r in rows:
            w.writerow({c: (str(r.get(c, '')).replace('\t', ' ').replace('\n', ' ')) for c in cols})
    print('wrote %s: %d rows (%.0fs)' % (OUT_TSV, len(rows), time.time() - t0))
    if not only: write_md_table(rows)


MD = os.path.join(HERE, 'MISSION_REDESIGN.md')
T0, T1 = '<!-- TABLE START (generated by catalogue_build.py, do not edit by hand) -->', '<!-- TABLE END -->'
C0, C1 = '<!-- COUNTS START -->', '<!-- COUNTS END -->'


def write_md_table(rows):
    """fills the generated sections of MISSION_REDESIGN.md (counts + full table) if the file has the markers"""
    if not os.path.exists(MD): return
    md = open(MD, encoding='utf-8').read()
    esc = lambda t: str(t).replace('|', '/').replace('\n', ' ')
    out, groups = [], []
    for r in rows:
        if r['group'] not in groups: groups.append(r['group'])
    for g in groups:
        G = [r for r in rows if r['group'] == g]
        out.append('\n### %s (%d)\n' % (g, len(G)))
        out.append('| ID | Name | Side | Ships P/E | Hidden P/E | Planes P/E | Bases P/E | Groups maj/all | Spread km now (orig) | Near. enemy km | Objective | Ph | Verdict | Reason; fix |')
        out.append('|---|---|---|---|---|---|---|---|---|---|---|---|---|---|')
        for r in G:
            if not r.get('scene_found'):
                out.append('| %s | %s | | | | | | | | | | | %s | %s |' % (r['id'], esc(r['name']), r['verdict'], esc(r['reason']))); continue
            sp = '%s (%s)' % (r.get('spread_km', ''), r.get('spread_orig_km', '-') if r.get('spread_orig_km', '') != '' else '-')
            fx = ('; FIX: ' + r['fix']) if r.get('fix') else ''
            out.append('| %s | %s | %s | %s/%s | %s/%s | %s/%s | %s/%s | %s/%s | %s | %s | %s | %s | **%s**%s | %s%s |' % (
                r['id'], esc(r['name']), (r.get('player') or '')[:3], r.get('p_ships', ''), r.get('e_ships', ''), r.get('p_hidden', ''), r.get('e_hidden', ''),
                r.get('p_planes', ''), r.get('e_planes', ''), r.get('p_bases', ''), r.get('e_bases', ''), r.get('p_major_groups', ''), r.get('p_groups', ''), sp,
                r.get('nearest_enemy_km', ''), esc(r.get('obj_types', '')), r.get('lua_phases', ''), r['verdict'], '' if r.get('reviewed') else ' (auto)',
                esc(r['reason']), esc(fx)))
    from collections import Counter
    vc = Counter(r['verdict'] for r in rows)
    play = [r for r in rows if r['group'] not in TRAINING_GROUPS]
    pc = Counter(r['verdict'] for r in play)
    cnt = ['| Verdict | All menu entries (%d) | Without the 14 training ranges (%d) |' % (len(rows), len(play)), '|---|---|---|']
    for v in ('keep', 'regroup', 'stage', 'rebuild', 'check'):
        if vc.get(v): cnt.append('| %s | %d | %d |' % (v, vc[v], pc.get(v, 0)))
    cnt.append('')
    cnt.append('| Group | keep | regroup | stage | rebuild |')
    cnt.append('|---|---|---|---|---|')
    for g in groups:
        c = Counter(r['verdict'] for r in rows if r['group'] == g)
        cnt.append('| %s | %d | %d | %d | %d |' % (g, c['keep'], c['regroup'], c['stage'], c['rebuild']))
    cnt.append('')
    cnt.append('Missions with a spawn / start-position fix listed (column `fix`): %d (%d of them benign after review).' % (
        sum(1 for r in rows if r.get('fix')), sum(1 for r in rows if str(r.get('fix', '')).startswith('benign'))))
    for a, b, body in ((C0, C1, '\n'.join(cnt)), (T0, T1, '\n'.join(out))):
        if a in md and b in md:
            md = md[:md.index(a) + len(a)] + '\n' + body + '\n' + md[md.index(b):]
    open(MD, 'w', encoding='utf-8', newline='\n').write(md)
    print('updated', MD)


def detail(ids):
    cache = json.load(open(CACHE, encoding='utf-8'))
    ents = {(m['id'] or '').upper(): m for m in menu()}
    for i in ids:
        m = ents[i]; sp = find_file(scene_rel(m['scene']))
        st = os.stat(sp); sa = cache['%s|%d|%d' % (sp, st.st_size, int(st.st_mtime))]
        ps = 'Japanese' if 'japanese' in m['side'] else 'Allied'
        print('=' * 20, i, m['name'], sp[len(GAME):], 'player', ps, 'border', sa['hdr'].get('border_x'), sa['hdr'].get('border_y'))
        for side in (ps, 'Allied' if ps == 'Japanese' else 'Japanese'):
            for hid in (False, True):
                S = [s for s in sa['ships'] if s['side'] == side and s['hidden'] == hid]
                if not S: continue
                for c in clusters([(s['x'], s['z']) for s in S]):
                    g = [S[k] for k in c]
                    cx, cz = sum(s['x'] for s in g) / len(g), sum(s['z'] for s in g) / len(g)
                    tc = {}
                    for s in g: tc[s['type']] = tc.get(s['type'], 0) + 1
                    print('  %-8s %-6s n=%-3d @(%6.1f,%6.1f)km %-40s %s' % (side[:3], 'HIDDEN' if hid else 'start', len(g), cx / 1000, cz / 1000,
                          ' '.join('%s%d' % (t[:3], n) for t, n in tc.items()), ', '.join('%s[%s]' % (s['name'], s['cls']) for s in g)[:400]))
        for b in sa['bases']:
            print('  base %-10s %-16s %-8s @(%6.1f,%6.1f)' % (b['kind'], b['name'], b['side'], b['x'] / 1000, b['z'] / 1000))
        for q in sa['planes']:
            if q['top']: print('  plane %-24s %-12s %-8s hid=%d @(%6.1f,%6.1f) hd %4.0f' % (q['name'], q['cls'], q['side'], q['hidden'], q['x'] / 1000, q['z'] / 1000, q['hd']))


# ---------------------------------------------------------------- verdict rules (see MISSION_REDESIGN.md section 1)
TRAINING_GROUPS = ('Training ranges',)
NEW_1222 = ('WW2SAVO', 'WW2RPLT', 'PW02', 'WW2DMST', 'WW2TASS')      # tools/newmis missions (B20.8 NEWMIS)
BENIGN_FIX = ('IJN30', 'USN06', 'BSM08', 'IJN03', 'JM05')
OVERRIDE = {   # hand review (MISSION_REDESIGN.md section 3); id -> (verdict, reason)
    'IJN20': ('rebuild', 'Fiji: 56 ships in 5 groups at the map corners (119 km), landing group alone 4 km off the enemy island, one script phase -> 2 TFs + 3 stages, see FIJI_REDESIGN.md'),
    'IJN31': ('rebuild', '54 ships in 3 groups on the south edge 94 km apart, 116 enemy spawns, 2 phases -> CV TF + invasion/surface TF, 3 stages'),
    'FINAL': ('rebuild', '56 ships in 4 groups (BB, 2 CV, Alaska group alone in the NE corner, 106 km), 8 objectives -> 2 TFs, 4 stages'),
    'IJN28': ('rebuild', '46 ships: 32-ship main fleet in the SE corner, 13-ship group 96 km W, enemy split in 10 groups, one phase -> CV TF + BB TF, waves'),
    'IJN27': ('rebuild', '3 groups 80 km apart (invasion 18 km off the base, CV TF and BB group at the east edge), 7 objectives -> 2 TFs sailing together'),
    'IJN10': ('rebuild', 'invasion group 5 km off Port Moresby while the CV TF waits 57 km away in the SE corner (4.5 km before the move), 8 objectives'),
    'USNFJ': ('rebuild', 'US mirror of Fiji: LST + 11 PT 4 km off the Japanese bases, CV TF 44 km NE, Maine alone; 68 enemy ships in 6 groups'),
    'USNSS': ('rebuild', '3 groups of 11 (2 transport groups + CV group in the NE corner, 53 km), 73 enemy ships in 11 groups, one phase'),
    'JM16': ('rebuild', '42 ships (8 CV, 4 BB) in 3 groups on the south edge, 75 enemy ships in one blob, one phase -> CV TF x2 + surface TF, 3 stages'),
    'IJN15': ('stage', '48 ships in 3 groups only 12 km apart (fine), but 8 objectives and 141 enemy spawns: trim CV TF to 4 CV, move Amagi/Kii to the BB group, 4 stages'),
    'USNCH': ('rebuild', '3 x 8-ship groups strung 70 km along the south edge, CV group hidden in the NW corner, 63-ship enemy blob -> one surface TF + CV TF'),
    'USN19': ('rebuild', 'CV TF (29 ships, 7 CV) in the NW corner 58 km from the invasion group, 11 objectives -> CV TF 4 CV + BB group + invasion group close'),
    'PRCP03': ('stage', 'Tarawa: 55 ships but 36 are landing craft; groups 23 km apart are the historical fire-support layout; 10 objectives -> stages; fix the bomber spawns'),
    'USN18': ('stage', 'Iwo Jima: 3 sensible TFs (transports, CV, BB) 16 km apart, 8 objectives -> keep groups, stage the objectives'),
    'IJN02': ('regroup', 'player PT flotilla starts in the SE corner 72 km from the transports it must protect -> PTs with the transports, BB group as wave 2'),
    'IJN08': ('rebuild', 'US strike planes spawn over the island heading south to where the IJN fleet was before the move (fleet now 55 km SE); 6 objectives'),
    'IJN06': ('stage', '24-ship CV fleet in one group (fine); 12 British plane templates point at the old fleet position; long single fight -> fix spawns, 3 stages'),
    'USNCV': ('rebuild', '91 player ships spawned in 4 groups (39 km), 216 enemy spawns, 8 objectives, 10 Japanese plane templates point at the old fleet position'),
    'YAMA': ('regroup', 'escort mission: the 9 cargo ships to protect start 57 km from Yamato in 3 groups -> start the cargo with the Yamato group'),
    'IJN09': ('regroup', 'CV TF and invasion group 28 km apart (9.5 km before the move), one phase -> invasion group 6-8 km ahead of the CV TF'),
    'JM05': ('regroup', 'invasion group starts 3 km off Port Moresby, Shokaku/Zuikaku 45 km south -> invasion group starts with the CV TF; CAP spawns on the airfield are fine'),
    'JM12': ('stage', 'PRCP Fiji: one 16-ship group (fine), enemy PT 2.7 km away at start, 57 enemy spawns, Swordfish/PBY spawns at the island heading away -> fix + stages'),
    'IJN30': ('keep', 'enemy ships next to the player at start are scripted burning wrecks in Pearl (DisablePhysics); finale already phased'),
    'USN06': ('keep', '30 ships in 2 groups 8 km apart, coherent; the plane flagged at the island is the intro cinematic Zero'),
    'BSM08': ('keep', 'small fleet; the plane flagged at the island is a recon Emily'),
    'IJN03': ('keep', 'small start fleet + reinforcements, 3 phases; flagged Warhawks are parked/taking off on the airfield'),
    'USNBR': ('keep', '13-ship surface group, coherent; 8 kamikaze templates point where the fleet started before the move (spawn fix only)'),
    'PRCP05': ('keep', 'Taffy-3 style defence, 5 phases; kamikaze/Betty templates at the island heading away (spawn fix only)'),
    'IJN19': ('keep', 'defensive (protect installations), already 4 phases; fleet spawned in 3 groups 25 km apart: optional regroup'),
    'IJN25': ('regroup', '48 spawned battleline ships in 4 groups of 12 (18 km) -> 2 battle divisions in line, the 3 US waves already exist'),
    'ESMP01': ('keep', 'historical: MO Main Force (Shoho + cruisers) and the Carrier Striking Force really sailed apart; 2 groups only'),
    'ESMP05': ('keep', 'A-Go: 48 ships in 2 groups 9.5 km apart (Van and Main force, historical); waves come to the player'),
    'ESMP03': ('keep', 'Santa Cruz: 12 ships in one group; the 9 texts are mostly optional/hidden objectives'),
    'LOMP08': ('keep', 'Yamamoto interception: an air mission, one group of 9 planes/ships, objectives are one chain'),
    'USN17': ('regroup', 'Engano: TF34 BB group + 2 carrier TGs (41 ships) 20 km apart -> keep TF34 as the second group, merge the CV TGs into one TF (4 CV + 2 CL + 8 DD), extra CVs stay as TG 2'),
    'USN14': ('keep', 'Philippine Sea: 3 carrier TGs 19 km apart is the historical TF58 layout; defensive objectives'),
    'PRCP04': ('regroup', '3 x 8-ship groups 26 km apart -> one CV TF + one BB/screen group'),
    'USNIJ': ('regroup', '2 groups 37 km apart (6 km before the move) -> back within 8-10 km'),
    'USN04': ('regroup', 'Lexington and Yorktown TFs 27 km apart (historically TF11/TF17 ~10 nm) -> 8-10 km'),
    'USN07': ('regroup', 'Enterprise and Saratoga TFs spawned 62 km apart -> 8-10 km, historical TF16/TF11'),
    'USNOS': ('regroup', 'CV group (6 CV) and invasion group 20 km apart, 8 objectives already phased -> CV TF 4 CV, 2 extra CV + escorts as second group following'),
    'IJN29': ('regroup', '3 groups within 23 km (BB, 4-CV group, cruisers) and 7 objectives, already 3 phases -> 2 TFs'),
    'IJN38': ('regroup', '2 groups 11 km + a third group 42 km away, already 3 phases -> merge the far group into wave 2'),
}


DEF_NAME = re.compile(r'defen[cs]e|defend|holding|hold out|stand\b|saving|protect|escape|onslaught|survive', re.I)


def fleet(r):
    """the player's starting fleet: the visible ships, or (script spawns the whole fleet at start) all player ships"""
    if int(r.get('p_ships') or 0) >= 3:
        return int(r['p_ships']), int(r.get('p_major_groups') or 0), float(r.get('spread_km') or 0), 'start'
    return (int(r.get('p_ships') or 0) + int(r.get('p_hidden') or 0), int(r.get('p_all_major_groups') or 0),
            float(r.get('spread_incl_hidden_km') or 0), 'spawned')


def verdicts(rows):
    """auto verdict (column verdict_auto) + hand review (OVERRIDE) -> verdict / reason"""
    for r in rows:
        r['verdict_auto'], r['reason_auto'] = auto_verdict(r)
        r['verdict'], r['reason'] = OVERRIDE.get(r['id'], (r['verdict_auto'], r['reason_auto']))
        if r.get('fix') and r['id'] in BENIGN_FIX: r['fix'] = 'benign (see reason): ' + r['fix']
        r['reviewed'] = int(r['id'] in OVERRIDE)


def auto_verdict(r):
    """structure verdict (scatter / load / phases); spawn and start-range problems go to r['fix'] and escalate regroup -> rebuild"""
    r['fix'] = ''
    if not r.get('scene_found'):
        return 'check', 'scene file not found'
    if r['group'] in TRAINING_GROUPS or 'traininggrounds' in (r['scene'] or '').lower():
        return 'keep', 'training range (player ship spawned by the range script)'
    if r['id'] in NEW_1222:
        return 'keep', 'new mission 22.12 (new_missions_1222.md), built coherent'
    n, mg, sp, how = fleet(r)
    ot = (r.get('obj_types') or 'free').split(',')
    nobj = max(int(r.get('n_primary') or 0) + int(r.get('n_secondary') or 0), int(r.get('lua_obj_texts') or 0))
    waves = int(r.get('e_hidden') or 0) + int(r.get('lua_generate') or 0)
    total = n + (int(r.get('p_hidden') or 0) if how == 'start' else 0)
    r['fleet_ships'], r['fleet_major_groups'], r['fleet_spread_km'], r['fleet_from'] = n, mg, sp, how
    r['n_objectives'], r['enemy_spawns'] = nobj, waves
    scattered = n > 8 and (mg >= 3 or sp > SPREAD_KM)
    overloaded = nobj >= 6 or (nobj >= 4 and (waves >= 25 or total >= 30))
    phased = int(r.get('lua_phases') or 1) >= 2
    fix = []
    if int(r.get('pairs_in_gun_today') or 0) > 0:
        fix.append('enemy in gun range at start (%s at %s km)' % (r.get('nearest_pair'), r.get('nearest_enemy_km')))
    if int(r.get('e_planes_away_at_island') or 0) > 0 or int(r.get('e_planes_stale_heading') or 0) >= 3:
        fix.append('enemy plane spawns head away from the player (%s at their island, %s pointed at the fleet before the 22.12 move)'
                   % (r.get('e_planes_away_at_island') or 0, r.get('e_planes_stale_heading') or 0))
    r['fix'] = '; '.join(fix)
    defensive = bool(DEF_NAME.search(r.get('name') or '')) or ot[0] in ('defense', 'survive') or ot == ['free']
    small = n <= 8 and mg <= 2
    why = '%d ships (%s) in %d task groups, spread %.1f km' % (n, how, mg, sp)
    load = '%d objectives, %d enemy spawns, %s script phase(s)' % (nobj, waves, r.get('lua_phases') or 1)
    if defensive:
        v, t = 'keep', '%s mission%s; %s' % ('defensive' if ot != ['free'] else 'no fixed objective', ' (groups scattered: optional regroup)' if scattered else '', why)
    elif small:
        v, t = 'keep', 'small fleet: ' + why
    elif scattered and overloaded and not phased:
        v, t = 'rebuild', 'scattered and overloaded, one phase: ' + why + '; ' + load
    elif scattered:
        v, t = 'regroup', why + '; ' + load
    elif overloaded and not phased:
        v, t = 'stage', 'one long phase: ' + load + '; ' + why
    elif overloaded:
        v, t = 'keep', 'already phased: ' + load + '; ' + why
    else:
        v, t = 'keep', 'coherent: ' + why
    if fix and v == 'regroup':
        v, t = 'rebuild', t + '; plus spawn fixes'
    return v, t


SPREAD_KM = 10.0


if __name__ == '__main__':
    main()
