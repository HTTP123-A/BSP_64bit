"""mk_extract.py - game mission -> missionkit/1 JSON (READ ONLY on the game).

  python -B mk_extract.py <scene-id e.g. ijn/ijn_20_fiji> [more ids] [--out DIR]
  python -B mk_extract.py --all [--out DIR]          every single-player mission of missiontree.lua + DIR/index.tsv

Output: DIR/<id with / -> __>.orig.json (DIR default tools/missionkit/missions/orig). Coordinates rounded to 1 m.
What is heuristic (see README): groups (Lua tables Mission.X filled by FindEntity / luaFindHidden, JoinFormation leader; units in no table are
clustered by side and distance), stages (values of Mission.MissionPhase or another *Phase / *Stage variable), waves (GenerateObject of hidden
units; when = the condition around the call that runs the spawn function), timeline (t only when a chain of unconditional calls / luaDelay /
Blackout delays from luaInit gives it), objective kinds (from the text), mission kind.
"""
import argparse, collections, json, math, re, sys, time, traceback
from pathlib import Path

import mklib as M

OBJ_LEVELS = ('primary', 'secondary', 'hidden')


# ----------------------------------------------------------------------------------------------- scene part
def enum_member(e, key='Type', block=None):
    v = (e.blocks.get(block, {}) if block else e.props).get(key)
    if not v or v[0] != 'E': return None, None
    p = v[1].split(':')
    return (p[0].strip(), p[-1].strip().strip('"').strip()) if len(p) > 1 else (None, p[0].strip())


def plane_list(e, C, prefix):
    out = []
    for b, props in sorted(e.blocks.items()):
        if not b.startswith(prefix): continue
        en, mem = enum_member(e, 'Type', b)
        cnt = M.val(e, 'Count', 0, b)
        try: cnt = int(float(str(cnt).strip().strip('"')))
        except ValueError: cnt = 0
        if not mem or cnt <= 0: continue
        cid = C.id_of('PlaneClasses', mem)
        out.append(dict(slot=b, cls=mem, class_id=cid, count=cnt))
    return out


def scene_part(sc, C):
    ents = sc['ents']
    by_name = {}
    units, bases, forts, paths, points, mines = [], [], [], [], [], 0
    cbs = [e for e in ents if e.kind == 'CommandBuilding' and e.world is not None]
    for e in ents:
        if e.world is None: continue
        by_name.setdefault(e.name, e)
        par = ents[e.parent].name if e.parent is not None else None
        if e.kind in M.SHIPKINDS or e.kind in M.PLANEKINDS or e.kind in M.GROUNDKINDS:
            if e.kind in M.SHIPKINDS: cat, enum_name = 'ship', 'ShipClasses'
            elif e.kind in M.PLANEKINDS: cat, enum_name = 'plane', 'PlaneClasses'
            else: cat, enum_name = 'ground', 'LandVehicleClasses'
            en, mem = enum_member(e)
            if cat == 'ground' and not mem: en, mem = enum_member(e, 'Type', 'Type1')
            cid = C.id_of(enum_name, mem)
            c = C.get(cid) or {}
            x, z = e.pos
            typ = c.get('type') or (e.kind.replace('Gen', '') if cat == 'ship' else e.kind)
            u = dict(name=e.name, side=M.side_of(e), cls=mem, class_id=cid, type=typ, kind=e.kind, cat=cat, x=M.r1(x), z=M.r1(z), hdg=e.hdg(),
                     hidden=bool(M.val(e, 'Hidden', False)), group=None, designated=False, upgradeable=False,
                     ranges=dict(gun=M.r1(c.get('gun', 0.0)) if cat == 'ship' else 0, radar=M.r1(c.get('radar', 0.0)), air=0,
                                 sight=M.r1(c.get('sight', 0.0))),
                     removed=False, length=M.r1(c.get('length', 0.0)))
            if cat == 'plane':
                u['y'] = M.r1(float(e.world[3, 1]))
                wc = M.val(e, 'WingCount')
                try: u['wing'] = int(float(str(wc).strip().strip('"')))
                except (TypeError, ValueError): pass
            if par: u['parent'] = par
            cmd = M.val(e, 'Command', None, 'Command'); tgt = M.val(e, 'CommandTarget', None, 'Command')
            if cmd: u['command'] = cmd
            if tgt: u['command_target'] = tgt.split('\\')[-1]
            if cat == 'ship':
                st = plane_list(e, C, 'PlaneStock'); sl = plane_list(e, C, 'Slot')
                if st or sl:
                    u['planes'] = dict(stock=st, slots=sl)
                if typ == 'MotherShip' and (st or sl or e.kind == 'MotherShipGen'): u['ranges']['air'] = M.r1(M.AIR_STRIKE_RADIUS)
            if cat == 'ground' and M.val(e, 'Path'): u['path'] = M.val(e, 'Path').split('\\')[-1]
            units.append(u)
        elif e.kind in M.BASEKINDS:
            x, z = e.pos
            sd = M.side_of(e)
            if sd is None and e.kind != 'CommandBuilding' and cbs:
                near = min(cbs, key=lambda b: math.hypot(b.pos[0] - x, b.pos[1] - z))
                sd = M.side_of(near)
            b = dict(name=e.name, side=sd, type=e.kind, x=M.r1(x), z=M.r1(z), capturable=False)
            if e.kind == 'CommandBuilding':
                cr = M.val(e, 'CaptureRange', 0) or 0
                b['capturable'] = bool(cr and cr > 0)
                en, mem = enum_member(e)
                if mem: b['cls'] = mem
            else:
                b['inferior'] = True                     # taken with its command building
            if e.kind == 'AirField':
                b['ranges'] = dict(gun=0, air=M.r1(M.AIR_STRIKE_RADIUS))
                st = plane_list(e, C, 'PlaneStock')
                if st: b['planes'] = dict(stock=st)
            if par: b['parent'] = par
            bases.append(b)
        elif e.kind == 'LandFort':
            en, mem = enum_member(e)
            cid = C.id_of('LandFortClasses', mem)
            c = C.get(cid) or {}
            g = c.get('gun_game', 0.0) or 0.0
            if g > 0:
                x, z = e.pos
                forts.append(dict(name=e.name, side=M.side_of(e), type='LandFort', cls=mem, class_id=cid, x=M.r1(x), z=M.r1(z), capturable=False,
                                  ranges=dict(gun=M.r1(g * FORT_GUN_FACTOR), gun_game=M.r1(g))))
                if M.val(e, 'Hidden', False): forts[-1]['hidden'] = True             # a wave brings it
        elif e.kind == 'Path':
            pts = M.path_world(e)
            if pts:
                p = dict(name=e.name, points=[[M.r1(x), M.r1(z)] for x, z in pts])
                if par: p['parent'] = par
                paths.append(p)
        elif e.kind in ('NavPoint', 'SpawnPoint'):
            x, z = e.pos
            p = dict(name=e.name, x=M.r1(x), z=M.r1(z), kind=e.kind)
            if par: p['parent'] = par
            points.append(p)
        elif e.kind == 'WaterMine':
            mines += 1
    return dict(units=units, bases=bases + forts, paths=paths, points=points, mines=mines, by_name=by_name)


def fort_factor():
    """new / old gun range of the ship classes of data/gun_new.json (median): applied to fort guns (no new-scale table for forts)"""
    try:
        d = json.load(open(M.DATA / 'gun_new.json', encoding='utf-8'))['classes']
        r = sorted(v['gun_new'] / v['gun_old'] for v in d.values() if v.get('gun_old') and v.get('gun_new'))
        return r[len(r) // 2] if r else 1.0
    except (OSError, ValueError, KeyError):
        return 1.0


FORT_GUN_FACTOR = fort_factor()


# ----------------------------------------------------------------------------------------------- Lua part
def obj_kind(text):
    t = (text or '').lower()
    if re.search(r'captur|seize|take (the |all )?(island|base|airfield|hq)|occupy|invade|land (the |your )?troops', t): return 'capture'
    if re.search(r'protect|defend|escort|keep .*alive|survive|hold|save|safety|must not|guard|cover', t): return 'protect'
    if re.search(r'sink|destroy|shoot down|kill|eliminate|wipe|neutrali|cripple|bomb|attack|take out|intercept|damage', t): return 'destroy'
    if re.search(r'reach|get .* to|move to|escape|retreat|sail|return|evacuate|rendezvous|scout|recon|find|locate|spot', t): return 'reach'
    return 'other'


def balanced(code, i, op='{', cl='}'):
    """index after the bracket that closes the one at i"""
    depth = 0
    for j in range(i, len(code)):
        c = code[j]
        if c == op: depth += 1
        elif c == cl:
            depth -= 1
            if depth == 0: return j + 1
        elif c == '"':
            k = j + 1
            while k < len(code) and code[k] not in '"\n':
                k += 2 if code[k] == '\\' else 1
    return len(code)


class Script:
    def __init__(s, path):
        s.L = M.LuaScript(path)
        s.T = s.L.tables()
        s.edges = s.L.edges()
        s.inc = collections.defaultdict(list)
        for g, f, how, d, n, cond in s.edges:
            if g != f: s.inc[f].append((g, how, d, n, cond))
        s.vars = {}                                      # Mission.var / local var -> entity name
        for ln, m in s.L.finditer(r'\b(?:(?:Mission|this)\.(\w+)|local\s+(\w+))\s*=\s*(?:FindEntity|luaFindHidden)\s*\(\s*"([^"]+)"\s*\)'):
            s.vars.setdefault(m.group(1) or m.group(2), m.group(3))
        s._time()
        s._phases()

    # time of functions: unconditional call / delay chains from luaInit
    def _time(s):
        t = {}
        for root in ('luaStageInit', 'luaInit'):
            if root in s.L.funcs: t[root] = 0.0
        changed = True
        while changed:
            changed = False
            for g, f, how, d, n, cond in s.edges:
                if g not in t or f == g: continue
                if cond: continue
                if how == 'call': nt = t[g]
                elif how == 'delay' and d is not None: nt = t[g] + d
                elif how == 'callback' and g == 'luaStageInit': nt = 0.0
                else: continue
                if f not in t or nt < t[f]: t[f] = nt; changed = True
        s.ftime = t

    def trigger_of(s, f, seen=None):
        """short text: how function f is reached"""
        seen = seen or set()
        if f in s.ftime: return 't=%gs' % s.ftime[f]
        inc = s.inc.get(f, [])
        if not inc: return 'not called'
        g, how, d, n, cond = inc[0]
        c = (' if ' + cond[-1][0]) if cond else ''
        if how == 'delay': return '%gs after %s (lua:%d)%s' % (d or 0, g, n, c) if d is not None else 'periodic from %s (lua:%d)%s' % (g, n, c)
        if how == 'listener': return 'listener in %s (lua:%d)' % (g, n)
        if how == 'callback': return 'callback in %s (lua:%d)%s' % (g, n, c)
        return 'called by %s (lua:%d)%s' % (g, n, c)

    def _phases(s):
        """stage variable (Mission.*Phase / *Stage with the most values) and the phase of every function / line"""
        cand = collections.defaultdict(list)
        for ln, m in s.L.finditer(r'\b(?:Mission|this)\.(\w*(?:Phase|Stage|phase|stage)\w*)\s*=\s*(\d+)\b'):
            if m.group(0).rstrip().endswith('=='): continue
            cand[m.group(1)].append((int(m.group(2)), ln))
        s.pvar, s.passign = None, []
        if cand:
            s.pvar = max(cand, key=lambda k: (len({v for v, _ in cand[k]}), -min(l for _, l in cand[k])))
            s.passign = sorted(cand[s.pvar], key=lambda x: x[1])
        s.fphase = {}
        for v, ln in s.passign:
            f = s.L.func_at(ln)
            if f and v > 0:
                s.fphase[f] = max(s.fphase.get(f, 0), v)
        # propagate along edges (a function reached from a phase-n function belongs to phase n)
        changed = True
        while changed:
            changed = False
            for g, f, how, d, n, cond in s.edges:
                if g == f or f in s.fphase and s.fphase[f] > 0 and any(a for a in s.passign if s.L.func_at(a[1]) == f): continue
                p = s.line_phase(n, prop=False) or s.fphase.get(g)
                if p and p > 0 and (f not in s.fphase or p < s.fphase[f]):
                    s.fphase[f] = p; changed = True

    def line_phase(s, line, prop=True):
        if s.pvar:
            for c, _ in reversed(s.L.cond_at(line)):
                m = re.search(r'%s\s*(==|>=|>)\s*(\d+)' % re.escape(s.pvar), c)
                if m and not c.startswith('not ('):
                    v = int(m.group(2)) + (1 if m.group(1) == '>' else 0)
                    if v > 0: return v
        if not prop: return None
        f = s.L.func_at(line)
        return s.fphase.get(f) if f else None

    def phase_values(s):
        return sorted({v for v, _ in s.passign if v > 0})

    # entity tables
    def members(s, name, seen=None):
        """resolved entity names of Mission.<name> (members + unions + fills + spawn-helper copies)"""
        seen = seen or set()
        if name in seen: return []
        seen.add(name)
        t = s.T.get(name)
        out = []
        if t:
            out += t['members']
            for u in t['union']: out += s.members(u, seen)
            for src, filt, ln in t['filled_from']:
                if src[0] == 'T':
                    for n in s.members(src[1], seen):
                        out.append((n, filt) if filt else n)
        # spawn helper: f(Mission.A, ..., Mission.<name>) where f GenerateObject()s its first table argument
        for f in s.spawn_helpers():
            for ln, args in s.L.call_args(f):
                tabs = [re.match(r'^(?:Mission|this)\.(\w+)$', a) for a in args]
                tabs = [m.group(1) if m else None for m in tabs]
                if name in tabs and tabs.index(name) > 0 and tabs[0] and tabs[0] != name:
                    out += s.members(tabs[0], seen)
        res, keep = [], set()
        for x in out:
            if isinstance(x, tuple): res.append(x)
            elif x not in keep: keep.add(x); res.append(x)
        return res

    def spawn_helpers(s):
        if not hasattr(s, '_sh'):
            s._sh = []
            for f in s.L.funcs:
                ps = s.L.params(f)
                a, b, body = s.L.body(f)
                for i, l in enumerate(body):
                    m = re.search(r'GenerateObject\s*\(\s*(\w+)(?:\.Name)?\s*\)', l)
                    if m:
                        src = s.L.loop_source(a + i, m.group(1))
                        if src and src[0] == 'P' and ps and src[1] == ps[0]:
                            s._sh.append(f); break
        return s._sh

    def resolve(s, expr, units_by_name=None):
        """entity names an objective / order argument stands for"""
        expr = expr.strip()
        m = re.match(r'^(?:luaRemoveDeadsFromTable\s*\(\s*)?(?:Mission|this)\.(\w+)\s*\)?$', expr)
        if m:
            nm = m.group(1)
            if nm in s.T: return [x if isinstance(x, str) else x for x in s.members(nm)], nm
            if nm in s.vars: return [s.vars[nm]], None
        m = re.match(r'^(?:FindEntity|luaFindHidden)\s*\(\s*"([^"]+)"\s*\)$', expr)
        if m: return [m.group(1)], None
        m = re.match(r'^(?:Mission|this)\.(\w+)\s*\[\s*(\d+)\s*\]$', expr)
        if m and m.group(1) in s.T:
            mem = s.members(m.group(1)); k = int(m.group(2)) - 1
            return ([mem[k] if isinstance(mem[k], str) else mem[k][0]] if 0 <= k < len(mem) else []), m.group(1)
        if re.match(r'^\w+$', expr) and expr in s.vars: return [s.vars[expr]], None
        return [], None


def flat(mem, units):
    """member list with (name, type filter) entries -> names"""
    out = []
    for x in mem:
        if isinstance(x, tuple):
            n, filt = x
            u = units.get(n)
            if u and u.get('type') == filt and n not in out: out.append(n)
        elif x not in out: out.append(x)
    return out


def lua_part(S, units, bases, paths):
    """groups, objectives, stages, waves, timeline from the script"""
    L = S.L
    U = {u['name']: u for u in units}
    B = {b['name']: b for b in bases}
    P = {p['name']: p for p in paths}
    # --- formations / paths
    leaders = {}                                          # table -> leader name
    formation_pairs = []                                  # (unit, leader)
    for ln, m in L.finditer(r'JoinFormation\s*\(\s*(\w+)\s*,\s*(?:Mission|this)\.(\w+)\s*\[\s*(\d+)\s*\]'):
        src = L.loop_source(ln, m.group(1))
        mem = flat(S.members(m.group(2)), U)
        k = int(m.group(3)) - 1
        if 0 <= k < len(mem):
            if src and src[0] == 'T': leaders[src[1]] = mem[k]
            leaders.setdefault(m.group(2), mem[k])
    for ln, m in L.finditer(r'JoinFormation\s*\(\s*FindEntity\s*\(\s*"([^"]+)"\s*\)\s*,\s*FindEntity\s*\(\s*"([^"]+)"\s*\)'):
        formation_pairs.append((m.group(1), m.group(2)))
    unit_path = {}
    for ln, m in L.finditer(r'NavigatorMoveOnPath\s*\(\s*([^,]+?)\s*,\s*FindEntity\s*\(\s*"([^"]+)"\s*\)'):
        names, tab = S.resolve(m.group(1))
        pn = m.group(2).split('\\')[-1]
        if names: unit_path.setdefault(names[0] if isinstance(names[0], str) else names[0][0], (pn, ln))
    # --- groups from tables
    groups = []
    taken = {}
    # formation tables first, then tables with their own FindEntity members, then derived ones (unions / filled at run time)
    order = sorted(S.T, key=lambda t: (0 if t in leaders else 1 if S.T[t]['members'] else 2, S.T[t]['line']))
    for t in order:
        mem = [n for n in flat(S.members(t), U) if n in U]
        free = [n for n in mem if n not in taken]
        if not free: continue
        sides = collections.Counter(U[n]['side'] for n in free)
        side = sides.most_common(1)[0][0]
        free = [n for n in free if U[n]['side'] == side]
        g = dict(id=t, side=side, role=None, leader=leaders.get(t) if leaders.get(t) in free else free[0], units=free, stage=None,
                 spawn='start', path=None, lua_table='Mission.' + t, formation=t in leaders, src='lua:%d' % S.T[t]['line'])
        others = [o for o in S.T if o != t and set(free) <= set(flat(S.members(o), U)) and o not in (t,)]
        if others: g['aliases'] = ['Mission.' + o for o in others[:6]]
        for n in free: taken[n] = t
        groups.append(g)
    # formation pairs: units joining a leader not in a table group
    for a, b in formation_pairs:
        if a in U and b in U and a not in taken:
            gb = next((g for g in groups if b in g['units']), None)
            if gb is None:
                gb = dict(id='F_' + b, side=U[b]['side'], role=None, leader=b, units=[b], stage=None, spawn='start', path=None, lua_table=None,
                          formation=True)
                groups.append(gb); taken[b] = gb['id']
            if U[a]['side'] == gb['side']: gb['units'].append(a); taken[a] = gb['id']
    return groups, taken, unit_path


def cluster_rest(units, taken, groups, dist=3000.0):
    """units in no Lua table: single-link clusters per side / category / hidden flag"""
    rest = [u for u in units if u['name'] not in taken]
    key = collections.defaultdict(list)
    for u in rest: key[(u['side'] or 'None', u['cat'], u['hidden'])].append(u)
    k = 0
    for (side, cat, hid), us in sorted(key.items(), key=lambda kv: str(kv[0])):
        left = list(us)
        while left:
            comp = [left.pop(0)]
            i = 0
            while i < len(comp):
                a = comp[i]
                near = [b for b in left if math.hypot(a['x'] - b['x'], a['z'] - b['z']) <= dist]
                for b in near: left.remove(b); comp.append(b)
                i += 1
            k += 1
            lead = max(comp, key=lambda u: (u.get('length') or 0, -comp.index(u)))
            gid = 'auto_%s_%s%d' % (side[:3], cat, k)
            groups.append(dict(id=gid, side=None if side == 'None' else side, role=None, leader=lead['name'], units=[u['name'] for u in comp],
                               stage=None, spawn='start', path=None, lua_table=None, formation=False))
            for u in comp: taken[u['name']] = gid


def role_of(g, U, kind, player):
    us = [U[n] for n in g['units'] if n in U]
    types = collections.Counter(u['type'] for u in us)
    n = max(1, len(us))
    if all(u['cat'] == 'plane' for u in us): return 'air'
    if all(u['cat'] == 'ground' for u in us): return 'ground'
    if types.get('MotherShip'): return 'carrier_tf'
    tr = types.get('Cargo', 0) + types.get('LandingShip', 0)
    if tr / n >= 0.5:
        return 'invasion' if g['side'] == player and kind == 'capture' else 'convoy'
    if tr and g['side'] == player and kind == 'capture': return 'invasion'
    if g['spawn'] == 'wave': return 'reinforcement'
    if types.get('TorpedoBoat', 0) / n >= 0.6: return 'patrol'
    if tr and g['side'] == player: return 'escort'
    return 'surface'


def extract(scene_id, C, verbose=True):
    sid = M.canon_id(scene_id)
    scn = M.scene_file(sid)
    if not scn: raise FileNotFoundError('no scene universe/scenes/missions/%s.scn' % scene_id)
    sc = M.parse_scene(scn)
    sp = scene_part(sc, C)
    units, bases, paths, points = sp['units'], sp['bases'], sp['paths'], sp['points']
    U = {u['name']: u for u in units}
    script = M.stage_script(sc)
    lua = M.game_path('scripts/missions/' + script + '.lua') if script else None
    tree = M.tree_entry(sid)
    notes = []
    S = Script(lua) if lua else None
    if not lua: notes.append('no stage script (StageScript %r)' % script)
    # player side
    player = None
    if S:
        m = re.search(r'SetParty\s*\(\s*(?:this|Mission)\s*,\s*PARTY_(JAPANESE|ALLIED)', S.L.code)
        if m: player = 'Japanese' if m.group(1) == 'JAPANESE' else 'Allied'
    if not player and tree and len(tree['sides']) == 1:
        player = 'Japanese' if 'japanese' in tree['sides'] else 'Allied'
    if not player:
        notes.append('player side not found: assumed Allied'); player = 'Allied'
    # Lua part
    groups, taken, unit_path = (lua_part(S, units, bases, paths) if S else ([], {}, {}))
    cluster_rest(units, taken, groups)
    for g in groups:
        for n in g['units']: U[n]['group'] = g['id']
    # objectives
    objectives = []
    obj_src = {}
    if S:
        m = re.search(r'\b(?:this|Mission)\.Objectives\s*=\s*\{', S.L.code)
        if m:
            i = m.end() - 1
            j = balanced(S.L.code, i)
            try:
                tab = M.LuaEval(S.L.code[i:j]).expr()
            except SyntaxError:
                tab = {}
            ln0 = S.L.code[:i].count('\n') + 1
            for lvl in tab if isinstance(tab, dict) else []:
                if not isinstance(tab[lvl], dict): continue
                for k, o in sorted(((k, o) for k, o in tab[lvl].items() if isinstance(k, float)), key=lambda x: x[0]):
                    if not isinstance(o, dict): continue
                    text = o.get('Text') if isinstance(o.get('Text'), str) else ''
                    objectives.append(dict(level=lvl, n=int(k), id=o.get('ID') if isinstance(o.get('ID'), str) else None, text=text,
                                           kind=obj_kind(text), targets=[], stage=None, src='lua:%d' % ln0))
        O = {(o['level'], o['n']): o for o in objectives}
        for ln, m in S.L.finditer(r'\bluaObj_(Add|AddUnit)\s*\(\s*"(\w+)"\s*,\s*(\d+)\s*(?:,\s*([^;\n]+?))?\)\s*(?:$|;|\n)', re.M):
            key = (m.group(2), int(m.group(3)))
            o = O.get(key)
            if o is None:
                o = dict(level=key[0], n=key[1], id=None, text='', kind='other', targets=[], stage=None, src='lua:%d' % ln)
                objectives.append(o); O[key] = o
            if m.group(1) == 'Add':
                o.setdefault('added_src', 'lua:%d' % ln)
                p = S.line_phase(ln)
                if p and o['stage'] is None: o['stage'] = p
            if m.group(4):
                arg = m.group(4).split(',')[0].strip() if m.group(1) == 'Add' else m.group(4).strip()
                names, tab = S.resolve(arg)
                names = flat(names, U)
                for n in names:
                    if n not in o['targets']: o['targets'].append(n)
                if tab: o.setdefault('target_tables', []).append('Mission.' + tab)
        for o in objectives:
            if o['level'] not in OBJ_LEVELS and not o['targets'] and not o.get('added_src'): o['marker'] = True
        objectives = [o for o in objectives if not o.get('marker') and o['level'] in OBJ_LEVELS]
        for o in objectives:
            if o['kind'] == 'other' and o['targets']:
                ts = [U.get(n) or next((b for b in bases if b['name'] == n), None) for n in o['targets']]
                ts = [t for t in ts if t]
                if ts and all(t.get('side') == player for t in ts): o['kind'] = 'protect'
                elif ts and all(t.get('side') not in (player, None) for t in ts): o['kind'] = 'destroy'
            if o['kind'] == 'capture' and o['targets'] and not any(next((b for b in bases if b['name'] == n), None) for n in o['targets']):
                o['kind'] = 'destroy' if all((U.get(n) or {}).get('side') not in (player, None) for n in o['targets']) else o['kind']
    elif tree:
        sd = tree['sides'].get(player.lower(), {})
        for lvl in OBJ_LEVELS:
            for k, t in enumerate(sd.get(lvl, []), 1):
                objectives.append(dict(level=lvl, n=k, id=None, text=t, kind=obj_kind(t), targets=[], stage=None, src='missiontree'))
    # waves (GenerateObject)
    spawned = collections.OrderedDict()                   # unit -> (line, function)
    if S:
        for ln, m in S.L.finditer(r'GenerateObject\s*\(\s*(?:"([^"]+)"|(\w+)(?:\.Name)?)\s*\)'):
            f = S.L.func_at(ln)
            if m.group(1):
                names = [m.group(1)]
            else:
                src = S.L.loop_source(ln, m.group(2))
                names = []
                if src and src[0] == 'T': names = flat(S.members(src[1]), U)
                elif src and src[0] == 'P':
                    idx = S.L.params(src[2]).index(src[1]) if src[1] in S.L.params(src[2]) else -1
                    for cl, args in S.L.call_args(src[2]):
                        if 0 <= idx < len(args):
                            nn, tab = S.resolve(args[idx]); names += flat(nn, U)
                    f = None                               # the helper: the caller is the spawn site
                    for cl, args in S.L.call_args(src[2]):
                        if 0 <= idx < len(args):
                            nn, tab = S.resolve(args[idx])
                            for n in flat(nn, U): spawned.setdefault(n, (cl, S.L.func_at(cl)))
                    continue
                elif m.group(2) in S.vars: names = [S.vars[m.group(2)]]
            for n in names: spawned.setdefault(n, (ln, f))
    waves_by_key = collections.OrderedDict()
    for n, (ln, f) in spawned.items():
        if n not in U: continue
        g = U[n]['group']
        waves_by_key.setdefault((g, f, ln), []).append(n)
    waves = []
    for (g, f, ln), names in waves_by_key.items():
        gr = next((x for x in groups if x['id'] == g), None)
        if gr is None: continue
        hidden_units = [n for n in gr['units'] if U[n]['hidden']]
        if hidden_units and set(names) >= set(hidden_units): gr['spawn'] = 'wave'
        t = S.ftime.get(f) if f else None
        cond = S.L.cond_at(ln)
        rep = None
        for gg, ff, how, d, nn, cnd in S.edges:
            if ff == f and gg == f and how == 'delay' and d: rep = d
        if t is not None and not cond: at = dict(t=t)
        else:
            inc = S.inc.get(f, [])
            cs = [c for c, _ in cond] if cond else []
            if not cs and inc and inc[0][4]: cs = [c for c, _ in inc[0][4]]
            at = dict(when=' and '.join('(%s)' % c for c in cs[-3:]) if cs else '%s() runs' % f, trigger=S.trigger_of(f) if f else '')
        w = dict(group=g, side=gr['side'], at=at, how='GenerateObject', text=None, src='lua:%d' % ln, units=names)
        if rep: w['repeat'] = rep
        st = S.line_phase(ln) or 1
        w['stage'] = st
        waves.append(w)
    # group paths, stage, roles
    kind = mission_kind(sid, objectives, tree, player)
    for g in groups:
        p = unit_path.get(g['leader']) or next((unit_path[n] for n in g['units'] if n in unit_path), None)
        if p: g['path'] = p[0]
        else:
            ct = U[g['leader']].get('command_target')
            if ct and ct in {x['name'] for x in paths}: g['path'] = ct
        w = next((w for w in waves if w['group'] == g['id']), None)
        g['stage'] = w['stage'] if w and g['spawn'] == 'wave' else None
        g['role'] = role_of(g, U, kind, player)
    # designated / upgradeable (unit selection: missiontree allunitsid / changeables of the player's side block)
    usel = None
    if tree and tree['sides'].get(player.lower()):
        sd = tree['sides'][player.lower()]
        ch = set(sd['changeables'])
        rows = []
        for cid, cnt in zip(sd['allunitsid'], sd['allunitsnum']):
            c = C.get(cid) or {}
            rows.append(dict(class_id=cid, cls=c.get('enum'), type=c.get('type'), count=cnt, kind='changeable' if cid in ch else 'designated'))
        usel = dict(side=player.lower(), rows=rows, changeables=sorted(ch), lock=[dict(class_id=a, count=b) for a, b in
                                                                                 zip(sd['allunitslockid'], sd['allunitslocknum'])],
                    src='scripts/datatables/missiontree.lua %s' % tree['id'])
        for u in units:
            if u['side'] == player and u['cat'] == 'ship':
                u['upgradeable'] = u['class_id'] in ch
                u['designated'] = not u['upgradeable']
    else:
        for u in units:
            if u['side'] == player and u['cat'] == 'ship': u['designated'] = True
        notes.append('no missiontree side block: designated = every player-side ship (start + spawned)')
    # Lua plane assignments (luaAirfieldManager(unit, fighters, bombers, ...))
    if S:
        for ln, m in S.L.finditer(r'luaAirfieldManager\s*\(\s*(\w+)\s*,\s*(\w+)\s*,\s*(\w+)'):
            ids = []
            for var in (m.group(2), m.group(3)):
                for k in range(ln - 1, max(0, ln - 40), -1):
                    l = S.L.lines[k - 1]
                    mm = re.search(r'local\s+%s\s*=\s*\{' % var, l)
                    if mm:
                        txt = '\n'.join(S.L.lines[k - 1:ln])
                        txt = txt[txt.find('{', txt.find('local ' + var)):]
                        txt = txt[:balanced(txt, 0)]
                        ids += [int(x) for x in re.findall(r'=\s*(\d+)', txt)]
                        break
            src = S.L.loop_source(ln, m.group(1))
            names = flat(S.members(src[1]), U) if src and src[0] == 'T' else []
            for n in names:
                if n in U:
                    lp = U[n].setdefault('lua_planes', [])
                    for i in ids:
                        if i not in lp: lp.append(i)
                b = next((b for b in bases if b['name'] == n), None)
                if b is not None:
                    lp = b.setdefault('lua_planes', [])
                    for i in ids:
                        if i not in lp: lp.append(i)
    # stages
    stages = []
    pv = S.phase_values() if S else []
    if not pv: pv = [1]
    for i, n in enumerate(pv):
        st = dict(n=n, title='Phase %d' % n if S and S.pvar else 'Mission', objectives=[], waves=[])
        if S and S.pvar:
            a = next(((v, ln) for v, ln in S.passign if v == n), None)
            f = S.L.func_at(a[1]) if a else None
            t = S.ftime.get(f) if f and not S.L.cond_at(a[1]) else None
            st['start'] = dict(t=t) if t is not None else dict(when='Mission.%s == %d' % (S.pvar, n), trigger=S.trigger_of(f) if f else '')
            st['start']['src'] = 'lua:%d' % a[1] if a else None
            st['end'] = dict(when='Mission.%s == %d' % (S.pvar, pv[i + 1])) if i + 1 < len(pv) else dict(when='mission end')
        else:
            st['start'] = dict(t=0); st['end'] = dict(when='mission end')
        stages.append(st)
    for o in objectives:
        if o['stage'] not in pv: o['stage'] = pv[0] if o['stage'] is None or o['stage'] < pv[0] else max(v for v in pv if v <= o['stage'])
        st = next(s for s in stages if s['n'] == o['stage'])
        st['objectives'].append('%s/%d' % (o['level'], o['n']))
    for w in waves:
        if w['stage'] not in pv: w['stage'] = pv[0] if w['stage'] < pv[0] else max(v for v in pv if v <= w['stage'])
        next(s for s in stages if s['n'] == w['stage'])['waves'].append(w)
    for w in waves: w.pop('stage', None)
    # timeline
    timeline = timeline_of(S) if S else []
    # map
    h = sc['header']
    nav = M.nav_info(scn)
    lands = []
    for e in sc['ents']:
        if e.kind == 'Landscape' and M.val(e, 'FilePath') and e.world is not None:
            W = e.world
            d = dict(name=M.val(e, 'FilePath').replace('\\', '/'), x=M.r1(W[3, 0]), z=M.r1(W[3, 2]))
            hd = M.hdg_of(W[2, 0], W[2, 2]); sc_ = float(math.hypot(W[0, 0], W[0, 2]))
            if hd: d['hdg'] = hd
            if abs(W[3, 1]) > 0.01: d['y'] = round(float(W[3, 1]), 2)
            if abs(sc_ - 1) > 1e-3: d['scale'] = round(sc_, 4)
            d['entity'] = e.name
            lands.append(d)
    mp = dict(border_x=M.r1(M.header_num(h, 'Map/BorderSizeX')), border_y=M.r1(M.header_num(h, 'Map/BorderSizeY')), border_full_width=True,
              nav_half=M.r1(nav['half']) if nav else None, nav_cells=nav['cells'] if nav else None, landscapes=lands,
              fog_end=M.r1(M.header_num(h, 'Fog/LinFogDistEnd')))
    src = dict(scn=M.rel_of(scn), nav=M.rel_of(Path(str(scn)[:-4] + '.nav')) if nav else None, lua=M.rel_of(lua) if lua else None)
    for u in units:
        if u['side'] is None: u['side'] = 'Neutral'
    js = collections.OrderedDict()
    js['format'] = M.FORMAT
    js['id'] = sid
    js['title'] = tree['name'] if tree else sid.split('/')[-1]
    js['tree_id'] = tree['id'] if tree else None
    js['date'] = tree['date'] if tree else None
    js['player_party'] = player
    js['kind'] = kind
    js['source'] = src
    js['map'] = mp
    js['units'] = units
    js['bases'] = bases
    js['paths'] = paths
    js['points'] = points
    js['groups'] = groups
    js['objectives'] = objectives
    js['stages'] = stages
    js['timeline'] = timeline
    js['strings'] = {}
    js['unit_select'] = usel
    if sp['mines']: notes.append('%d water mines in the scene' % sp['mines'])
    if S and S.pvar: notes.append('stages from Mission.%s values %s' % (S.pvar, pv))
    missing = sorted(n for n in (S.L.entity_refs() if S else {}) if n not in sp['by_name'])
    if missing: notes.append('script names entities the scene lacks: ' + ', '.join(missing[:20]))
    js['notes'] = notes
    js['extract'] = dict(tool='mk_extract.py', date=time.strftime('%Y-%m-%d'), game=str(M.GAME).replace('\\', '/'))
    return rename_cls(js)


def rename_cls(v):
    """internal key 'cls' -> the format's 'class' (a Python keyword, hence the detour)"""
    if isinstance(v, dict):
        return collections.OrderedDict((('class' if k == 'cls' else k), rename_cls(x)) for k, x in v.items())
    if isinstance(v, list): return [rename_cls(x) for x in v]
    return v


def mission_kind(sid, objectives, tree, player):
    s = sid.lower()
    if s.startswith('traininggrounds') or '/training' in s: return 'training'
    prim = [o for o in objectives if o['level'] == 'primary']
    texts = ' | '.join(o['text'] for o in prim).lower()
    if tree:
        sd = tree['sides'].get(player.lower(), {})
        texts += ' | ' + ' | '.join(sd.get('primary', [])).lower()
    if any(o['kind'] == 'capture' for o in prim) or re.search(r'captur|seize|invade|occupy', texts): return 'capture'
    if re.search(r'escort|convoy|transports? (to|safely)|get .* (to|out)', texts): return 'escort'
    if re.search(r'defend|protect the (hq|base|island|airfield|harbou?r)|hold|survive|repel|prevent', texts): return 'defense'
    if any(o['kind'] == 'destroy' for o in prim) or re.search(r'sink|destroy|shoot down|attack|strike|bomb', texts): return 'strike'
    if s.startswith('chg'): return 'training'
    return 'free'


EV = [
    ('timer', r'luaDelay\s*\(\s*"?(\w+)"?\s*,\s*([\w.]+)', lambda m: 'luaDelay %s %s s' % (m.group(1), m.group(2))),
    ('spawn', r'GenerateObject\s*\(\s*([^)]*)\)', lambda m: 'GenerateObject %s' % m.group(1).strip()),
    ('listener', r'AddListener\s*\(\s*"(\w+)"\s*,\s*"([^"]*)"', lambda m: 'listener %s %s' % (m.group(1), m.group(2))),
    ('objective_add', r'luaObj_Add\s*\(\s*"(\w+)"\s*,\s*(\d+)', lambda m: 'objective %s/%s added' % (m.group(1), m.group(2))),
    ('objective_done', r'luaObj_Completed\s*\(\s*"(\w+)"\s*,\s*(\d+)', lambda m: 'objective %s/%s completed' % (m.group(1), m.group(2))),
    ('objective_fail', r'luaObj_Failed\s*\(\s*"(\w+)"\s*,\s*(\d+)', lambda m: 'objective %s/%s failed' % (m.group(1), m.group(2))),
    ('win', r'luaMissionCompletedNew\s*\(', lambda m: 'MISSION COMPLETED (luaMissionCompletedNew)'),
    ('loss', r'luaMissionFailedNew\s*\(', lambda m: 'MISSION FAILED (luaMissionFailedNew)'),
    ('dialog', r'luaStartDialog\s*\(\s*"([^"]+)"', lambda m: 'dialog %s' % m.group(1)),
    ('order', r'NavigatorMoveOnPath\s*\(\s*([^,]+),\s*FindEntity\s*\(\s*"([^"]+)"', lambda m: '%s sails path %s' % (m.group(1).strip(), m.group(2))),
]


def timeline_of(S):
    out = []
    if S.pvar:
        for v, ln in S.passign:
            f = S.L.func_at(ln)
            out.append(dict(t=S.ftime.get(f) if f and not S.L.cond_at(ln) else None, event='%s = %d' % (S.pvar, v), type='phase',
                            trigger=_trig(S, f, ln), src='lua:%d' % ln, stage=v if v > 0 else None))
    for typ, rx, fmt in EV:
        for ln, m in S.L.finditer(rx):
            f = S.L.func_at(ln)
            if f is None: continue
            if typ == 'dialog' and f == 'luaStartDialog': continue
            if f and f.startswith('luaShow'): continue                       # debug helpers
            ev = dict(t=S.ftime.get(f) if not S.L.cond_at(ln) else None, event=fmt(m), type=typ, trigger=_trig(S, f, ln), src='lua:%d' % ln,
                      stage=S.line_phase(ln))
            if ev['t'] is not None and typ == 'timer':
                try: ev['fires'] = ev['t'] + float(m.group(2))
                except ValueError: pass
            out.append(ev)
    out.sort(key=lambda e: (e['t'] is None, e['t'] if e['t'] is not None else 0, int(e['src'].split(':')[1])))
    return out


def _trig(S, f, ln):
    c = S.L.cond_at(ln)
    s = '%s()' % f
    if c: s += ' if ' + c[-1][0][:80]
    elif f not in S.ftime: s += ' <- ' + S.trigger_of(f)
    return s


# ----------------------------------------------------------------------------------------------- output
def to_text(js):
    """missionkit JSON text: top-level keys one per line, list items (units, bases, paths ...) one per line"""
    one = lambda v: json.dumps(v, ensure_ascii=False, separators=(', ', ': '))
    parts = []
    for k, v in js.items():
        if isinstance(v, list) and v and all(isinstance(x, dict) for x in v) and k != 'stages':
            body = ',\n'.join('  ' + one(x) for x in v)
            parts.append(' %s: [\n%s\n ]' % (one(k), body))
        elif k in ('stages', 'strings') and v:
            t = json.dumps(v, ensure_ascii=False, indent=1).replace('\n', '\n ')
            parts.append(' %s: %s' % (one(k), t))
        else:
            parts.append(' %s: %s' % (one(k), one(v)))
    return '{\n' + ',\n'.join(parts) + '\n}\n'


def dump(js, path):
    path = Path(path)
    path.parent.mkdir(parents=True, exist_ok=True)
    tmp = path.with_suffix('.tmp')
    open(tmp, 'w', encoding='utf-8', newline='\n').write(to_text(js))
    tmp.replace(path)


def counts(js):
    c = collections.Counter()
    for u in js['units']:
        if u['cat'] != 'ship' or u.get('removed'): continue
        c[(u['side'], 'hidden' if u['hidden'] else 'start')] += 1
    return c


def index_row(js, status='ok'):
    c = counts(js)
    f = lambda s: '%d/%d' % (c[(s, 'start')], c[(s, 'hidden')])
    return [js['id'], js.get('tree_id') or '', js['title'], js['player_party'], f('Japanese'), f('Allied'),
            str(sum(1 for u in js['units'] if u['cat'] == 'plane')), str(len(js['bases'])), str(len(js['groups'])),
            str(len(js['stages'])), str(len(js['objectives'])), js['kind'], status]


HEAD = ['id', 'tree_id', 'title', 'player', 'ships_jp_start/hidden', 'ships_al_start/hidden', 'plane_squadrons', 'bases', 'groups', 'stages',
        'objectives', 'kind', 'status']


def original(js, C=None):
    """the source mission of a redesign: the extracted file when it is there, else extracted now from the game / stage"""
    p = M.MISSIONS / 'orig' / (M.file_id(js['id']) + '.orig.json')
    if p.exists(): return json.load(open(p, encoding='utf-8'))
    return extract(js['id'], C or M.Classes(), False)


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('ids', nargs='*')
    ap.add_argument('--all', action='store_true')
    ap.add_argument('--out', default=str(M.MISSIONS / 'orig'))
    ap.add_argument('--quiet', action='store_true')
    a = ap.parse_args(argv)
    out = Path(a.out)
    C = M.Classes(verbose=True)
    ids = list(a.ids)
    if a.all:
        seen = set()
        for m in M.mission_tree():
            k = m['scene_id'].lower()
            if k not in seen: seen.add(k); ids.append(m['scene_id'])
    if not ids: ap.print_help(); return 2
    rows, bad = [], 0
    for sid in ids:
        t0 = time.time()
        try:
            js = extract(sid, C)
            p = out / (M.file_id(js['id']) + '.orig.json')
            dump(js, p)
            rows.append(index_row(js))
            if not a.quiet:
                c = counts(js)
                print('%-42s %s  JP %d+%dh  AL %d+%dh  groups %d  stages %d  obj %d  %s  %.1fs' % (
                    js['id'], js['player_party'][:2], c[('Japanese', 'start')], c[('Japanese', 'hidden')], c[('Allied', 'start')],
                    c[('Allied', 'hidden')], len(js['groups']), len(js['stages']), len(js['objectives']), js['kind'], time.time() - t0), flush=True)
        except Exception as x:                                       # one broken mission must not stop --all
            bad += 1
            rows.append([sid, '', '', '', '', '', '', '', '', '', '', '', 'FAIL %s: %s' % (type(x).__name__, str(x)[:120])])
            print('%-42s FAIL %s: %s' % (sid, type(x).__name__, x), flush=True)
            if not a.all: traceback.print_exc()
    if a.all:
        out.mkdir(parents=True, exist_ok=True)
        with open(out / 'index.tsv', 'w', encoding='utf-8', newline='\n') as f:
            f.write('\t'.join(HEAD) + '\n')
            for r in rows: f.write('\t'.join(str(x).replace('\t', ' ') for x in r) + '\n')
        print('index: %d missions, %d failed -> %s' % (len(rows), bad, out / 'index.tsv'))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
