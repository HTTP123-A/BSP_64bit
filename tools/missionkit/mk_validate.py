"""mk_validate.py - checks of a missionkit/1 mission (orig or redesign), each with a deliberate-fault plant it must catch.

  python -B mk_validate.py <mission.json> [--lua compiled.lua ...] [--scn compiled.scn] [--only V2,V7] [--json out.json]
  python -B mk_validate.py [<mission.json>] --plants        run every plant on the mission (default: the Fiji orig); exit 1 if one is NOT caught

Checks (FAIL = must fix, WARN = look at it):
  V1 references: every unit / path / point / base named by groups, objectives, stages, waves exists (and is not removed); with --scn every
     kept entity is in the compiled scene; with --lua every FindEntity / luaFindHidden / GenerateObject name exists and every wave unit and
     objective target is named by the compiled script(s)
  V2 placement: ships on water (ground below the draught), land clearance by size (250 m big ships, else hull length, 60 m boats), inside
     the border and the nav grid, no two ships closer than 150 m (start fleet; each wave), wave ships checked like the start ones
  V3 triggers: stage starts are {t}, {after: earlier stage} or {when}; no cycles; at least one stage starts on its own; every wave group
     exists, has an `at`, and GenerateObject waves only spawn units hidden at start; objective stages exist; a quiet stage has a factor, a
     contact range, a calm time and an end that a quiet player reaches (a time); checkpoint numbers unique and ascending; effects: known targets
     of the other side, an apply function (with --lua: one the script has)
  V4 objectives: targets exist; destroy -> enemy units / bases; capture -> capturable enemy bases; protect -> own units; every stage has an
     objective; a win path (a primary objective; with --lua a luaMissionCompletedNew and a luaMissionFailedNew call)
  V5 unit select: player ships designated xor upgradeable, others neither; upgradeable = class in unit_select.changeables; the unit-select
     rows (designated + changeable) = exactly the player's ships by class (start + waves); carriers carry only carrier-capable planes
     (VehicleClass CarrierBased, corrected: LAND_ONLY never, N1K2 / A7M / A8M allowed)
  V6 strings: every string key used by stages / objectives / waves has non-empty en, ja, zh-TW, th, vi (literal texts: WARN)
  V7 balance: no enemy pair in gun range at start; an attacking player fleet starts >= 1.15 x the longer gun from enemy bases; planes at
     start head within 45 deg of the bearing to their target and do not start within 3 km of it (or of its island)
"""
import argparse, collections, copy, json, math, re, sys
from pathlib import Path

import mklib as M

DEFAULT = M.MISSIONS / 'orig' / 'ijn__ijn_20_fiji.orig.json'
CHECKS = collections.OrderedDict()
PLANTS = collections.OrderedDict()                       # check id -> [(plant name, function(js, ctx) -> js)]


def check(cid, title):
    def deco(f):
        CHECKS[cid] = (title, f); return f
    return deco


def plant(cid, name):
    def deco(f):
        PLANTS.setdefault(cid, []).append((name, f)); return f
    return deco


class Ctx:
    def __init__(s, js, lua=None, scn=None):
        s.js = js
        s.lua_paths = lua or []
        s.scn_path = scn
        s._world = None
        s._cls = None
        s._lua_text = None
        s._scn_names = None
        s._orig = None

    @property
    def U(s): return {u['name']: u for u in s.js.get('units', [])}

    @property
    def B(s): return {b['name']: b for b in s.js.get('bases', [])}

    def kept(s, u):
        """a redesign's unit that stands where the source mission has it"""
        if not s.js.get('redesign_of'): return False
        if s._orig is None:
            import mk_extract
            try: s._orig = {o['name']: (o['x'], o['z']) for o in mk_extract.original(s.js).get('units', [])}
            except Exception as x: print('note: source mission not read (%s): moored ships are judged like moved ones' % x); s._orig = {}
        o = s._orig.get(u['name'])
        return bool(o) and abs(o[0] - u['x']) <= 1 and abs(o[1] - u['z']) <= 1

    @property
    def player(s): return s.js.get('player_party') or 'Allied'

    def world(s):
        if s._world is None: s._world = M.World.from_map(s.js.get('map', {}))
        return s._world

    def cls(s):
        if s._cls is None: s._cls = M.Classes()
        return s._cls

    def lua_text(s):
        if s._lua_text is None:
            s._lua_text = '\n'.join(M.lua_strip(M.read_text(p)) for p in s.lua_paths)
        return s._lua_text

    def scn_names(s):
        if s._scn_names is None and s.scn_path: s._scn_names = M.entity_names(M.parse_scene(s.scn_path))
        return s._scn_names


def live(js, cat=None):
    return [u for u in js.get('units', []) if not u.get('removed') and (cat is None or u.get('cat') == cat)]


def enemy(a, b):
    return a and b and 'Neutral' not in (a, b) and a != b


def dist(a, b):
    return math.hypot(a['x'] - b['x'], a['z'] - b['z'])


def wave_units(js):
    """{unit: wave} of every unit spawned by a wave (wave.units, else its group's units)"""
    G = {g['id']: g for g in js.get('groups', [])}
    out = {}
    for st in js.get('stages', []):
        for w in st.get('waves', []):
            names = w.get('units') or (G.get(w.get('group'), {}).get('units') or [])
            for n in names: out.setdefault(n, w)
    return out


# ----------------------------------------------------------------------------------------------- V1
@check('V1', 'references exist')
def v1(c):
    js = c.js
    out = []
    U = {u['name']: u for u in js.get('units', [])}
    for b in js.get('bases', []):                            # a wave may bring forts too (hidden guns); never a base that can be taken
        if b.get('type') == 'LandFort': U.setdefault(b['name'], b)
    names = set(U) | {b['name'] for b in js.get('bases', [])} | {p['name'] for p in js.get('points', [])}
    pathn = {p['name'] for p in js.get('paths', [])}
    gids = {g['id'] for g in js.get('groups', [])}
    objs = {'%s/%d' % (o['level'], o['n']) for o in js.get('objectives', [])}

    def unit_ok(n, where):
        if n not in U: out.append(('FAIL', '%s: unit %r does not exist' % (where, n)))
        elif U[n].get('removed'): out.append(('FAIL', '%s: unit %r is removed' % (where, n)))
    for g in js.get('groups', []):
        for n in g.get('units', []): unit_ok(n, 'group %s' % g['id'])
        if g.get('leader') and g['leader'] not in g.get('units', []): out.append(('FAIL', 'group %s: leader %r not among its units' % (g['id'], g['leader'])))
        if g.get('path') and g['path'] not in pathn: out.append(('FAIL', 'group %s: path %r does not exist' % (g['id'], g['path'])))
    for u in js.get('units', []):
        if u.get('group') and u['group'] not in gids: out.append(('FAIL', 'unit %s: group %r does not exist' % (u['name'], u['group'])))
        if u.get('copy_of') and u['copy_of'] not in U: out.append(('FAIL', 'unit %s: copy_of %r does not exist' % (u['name'], u['copy_of'])))
    for o in js.get('objectives', []):
        for n in o.get('targets', []):
            if n not in names: out.append(('FAIL', 'objective %s/%d: target %r does not exist' % (o['level'], o['n'], n)))
            elif n in U and U[n].get('removed'): out.append(('FAIL', 'objective %s/%d: target %r is removed' % (o['level'], o['n'], n)))
        for k in ('path', 'point'):
            if o.get(k) and o[k] not in (pathn if k == 'path' else names): out.append(('FAIL', 'objective %s/%d: %s %r does not exist' % (o['level'], o['n'], k, o[k])))
    for st in js.get('stages', []):
        for r in st.get('objectives', []):
            if r not in objs: out.append(('FAIL', 'stage %s: objective %r does not exist' % (st.get('n'), r)))
        for w in st.get('waves', []):
            if w.get('group') not in gids: out.append(('FAIL', 'stage %s: wave group %r does not exist' % (st.get('n'), w.get('group'))))
            for n in w.get('units', []) or []: unit_ok(n, 'stage %s wave %s' % (st.get('n'), w.get('group')))
            for k in ('path', 'point'):
                if w.get(k) and w[k] not in (pathn if k == 'path' else names): out.append(('FAIL', 'wave %s: %s %r does not exist' % (w.get('group'), k, w[k])))
    sn = c.scn_names()
    if sn is not None:
        for u in js.get('units', []):
            if u.get('removed') and u['name'] in sn: out.append(('WARN', 'removed unit %s still in the compiled scene' % u['name']))
            elif not u.get('removed') and u['name'] not in sn: out.append(('FAIL', 'unit %s missing from the compiled scene' % u['name']))
        for k in ('bases', 'paths', 'points'):
            for p in js.get(k, []):
                if p['name'] not in sn: out.append(('FAIL', '%s %s missing from the compiled scene' % (k[:-1], p['name'])))
    if c.lua_paths:
        t = c.lua_text()
        have = sn if sn is not None else (names | pathn)
        refs = set(re.findall(r'\b(?:FindEntity|luaFindHidden|GenerateObject)\s*\(\s*"([^"]+)"\s*[,)]', t))      # not "Cargo" .. i
        for n in sorted(refs):
            if n.split('\\')[-1] not in have and n not in have: out.append(('FAIL', 'script names entity %r that the scene lacks' % n))
        lits = set(re.findall(r'"([^"\n]+)"', t))
        for n, w in wave_units(js).items():
            if n not in lits: out.append(('FAIL', 'wave unit %s (group %s) not named by the compiled script' % (n, w.get('group'))))
        for o in js.get('objectives', []):
            for n in o.get('targets', []):
                if n not in lits: out.append(('FAIL', 'objective %s/%d target %s not named by the compiled script' % (o['level'], o['n'], n)))
    return out


@plant('V1', 'missing_unit')
def p1(js, c):
    js['groups'][0]['units'].append('NoSuchShip_PLANT'); return js


@plant('V1', 'missing_objective_target')
def p1b(js, c):
    if not js.get('objectives'): js['objectives'] = [dict(level='primary', n=1, text='x', kind='destroy', targets=[], stage=1)]
    js['objectives'][0].setdefault('targets', []).append('NoSuchBase_PLANT'); return js


# ----------------------------------------------------------------------------------------------- V2
@check('V2', 'placement on water, clearance, border, nav, spacing')
def v2(c):
    js = c.js
    out = []
    W = c.world()
    mp = js.get('map', {})
    bx = (mp.get('border_x') or 0) / (2 if mp.get('border_full_width', True) else 1)
    bz = (mp.get('border_y') or 0) / (2 if mp.get('border_full_width', True) else 1)
    nav = mp.get('nav_half')
    ships = live(js, 'ship')
    if not ships: return [('WARN', 'no ships')]
    import numpy as np
    H = W.height(np.array([u['x'] for u in ships], float), np.array([u['z'] for u in ships], float))
    waves = wave_units(js)
    for u, h in zip(ships, H):
        L = u.get('length') or 100
        d = M.draft(L)
        tag = '%s %s (%s, %s%s)' % (u['name'], u.get('class'), u['side'], 'wave' if u['name'] in waves else 'hidden' if u.get('hidden') else 'start',
                                    ', docked child of ' + u['parent'] if u.get('parent') else '')
        if h > -d:
            out.append(('FAIL', '%s at (%d, %d): ground %.1f m, needs water deeper than %.1f m' % (tag, u['x'], u['z'], h, d)))
        else:
            need = M.clearance(L, u.get('type'))
            ld, lp = W.land_distance(u['x'], u['z'], limit=max(need, 300.0) + 50)
            # a unit the redesign left where the game has it (a ship moored at a quay) is only a WARN
            if ld < need: out.append(('WARN' if c.kept(u) else 'FAIL', '%s at (%d, %d): land %.0f m away, needs %.0f m' % (tag, u['x'], u['z'], ld, need)))
        if bx and (abs(u['x']) > bx - 200 or abs(u['z']) > bz - 200):
            out.append(('FAIL', '%s at (%d, %d): outside the border +-%d / +-%d (200 m margin)' % (tag, u['x'], u['z'], bx, bz)))
        if nav and (abs(u['x']) > nav - 300 or abs(u['z']) > nav - 300):
            out.append(('FAIL', '%s at (%d, %d): outside the nav grid +-%d (300 m margin)' % (tag, u['x'], u['z'], nav)))
    for u in live(js, 'plane'):
        if nav and (abs(u['x']) > nav - 300 or abs(u['z']) > nav - 300):
            out.append(('FAIL', 'plane %s at (%d, %d): outside the nav grid +-%d' % (u['name'], u['x'], u['z'], nav)))
    # spacing: the start fleet together, each wave on its own
    sets = collections.OrderedDict()
    sets['start'] = [u for u in ships if not u.get('hidden') and u['name'] not in waves]
    for u in ships:
        if u['name'] in waves: sets.setdefault('wave ' + str(waves[u['name']].get('group')), []).append(u)
    for k, us in sets.items():
        for i in range(len(us)):
            for j in range(i + 1, len(us)):
                d = dist(us[i], us[j])
                need = 50 if us[i].get('type') == us[j].get('type') == 'LandingShip' else 150      # craft run in side by side
                if d < need: out.append(('FAIL', '%s: %s and %s only %.0f m apart (< %d m)' % (k, us[i]['name'], us[j]['name'], d, need)))
    return out


def land_spot(c):
    x, z = c.world().land_points(level=5.0)
    if not len(x): return None
    import numpy as np
    k = int(np.argmin((x - np.median(x)) ** 2 + (z - np.median(z)) ** 2))
    return float(x[k]), float(z[k])


@plant('V2', 'ship_on_land')
def p2(js, c):
    s = land_spot(c)
    u = live(js, 'ship')[0]
    if s is None:                                          # no land in the mission: plant a land box under the ship
        c.world().extra.append((u['x'] - 500, u['z'] - 500, u['x'] + 500, u['z'] + 500, 20.0)); c.world()._idx = None
    else: u['x'], u['z'] = int(s[0]), int(s[1])
    return js


@plant('V2', 'overlap')
def p2b(js, c):
    us = [u for u in live(js, 'ship') if not u.get('hidden')]
    us[1]['x'], us[1]['z'] = us[0]['x'] + 60, us[0]['z']; return js


@plant('V2', 'outside_border')
def p2c(js, c):
    u = live(js, 'ship')[0]
    b = js['map'].get('border_x') or 30000
    u['x'] = int(b)                                        # full width -> twice the half border
    return js


def cond_leaves(c):
    """the single conditions of a {t} / {after} / {when} / {any: [...]} / {all: [...]} condition"""
    if not isinstance(c, dict) or not c: return []
    if 'any' in c or 'all' in c: return [y for x in c.get('any', []) + c.get('all', []) for y in (cond_leaves(x) or [{}])]
    return [c]


# ----------------------------------------------------------------------------------------------- V3
@check('V3', 'triggers reachable, no cycles, waves exist and spawn hidden units')
def v3(c):
    js = c.js
    out = []
    st = js.get('stages', [])
    if not st: return [('FAIL', 'no stages')]
    ns = [s.get('n') for s in st]
    if len(set(ns)) != len(ns): out.append(('FAIL', 'stage numbers repeat: %s' % ns))
    after = {}
    roots = 0
    for s in st:
        a = s.get('start') or {}
        if 't' in a and a['t'] is not None:
            if not isinstance(a['t'], (int, float)) or a['t'] < 0: out.append(('FAIL', 'stage %s: start t %r' % (s.get('n'), a['t'])))
            else: roots += 1
        elif 'after' in a:
            k = a['after']
            if k not in ns: out.append(('FAIL', 'stage %s: starts after stage %r that does not exist' % (s.get('n'), k)))
            elif not (isinstance(k, (int, float)) and isinstance(s.get('n'), (int, float)) and k < s['n']):
                out.append(('FAIL', 'stage %s: starts after stage %r that is not earlier' % (s.get('n'), k)))
            after[s.get('n')] = k
        elif isinstance(a.get('when'), str) and a['when'].strip():
            roots += 1
            for m in re.finditer(r'\bstage\s*(\d+)', a['when'], re.I):
                if int(m.group(1)) not in ns: out.append(('FAIL', 'stage %s: condition names stage %s that does not exist' % (s.get('n'), m.group(1))))
        else:
            out.append(('FAIL', 'stage %s: start %r is none of {t}, {after}, {when}' % (s.get('n'), a)))
    if not roots: out.append(('FAIL', 'no stage starts on its own (every start waits for another stage)'))
    for n in after:                                        # cycles
        seen, k = {n}, after[n]
        while k in after:
            if k in seen: out.append(('FAIL', 'stage start cycle through stage %s' % k)); break
            seen.add(k); k = after[k]
    G = {g['id']: g for g in js.get('groups', [])}
    U = {u['name']: u for u in js.get('units', [])}
    spawned = set()
    for s in st:
        for w in s.get('waves', []):
            g = G.get(w.get('group'))
            if g is None: out.append(('FAIL', 'stage %s: wave group %r does not exist' % (s.get('n'), w.get('group')))); continue
            at = w.get('at') or {}
            leaves = cond_leaves(at)
            if not leaves or not all(('t' in x and isinstance(x['t'], (int, float))) or x.get('when') or 'after' in x for x in leaves):
                out.append(('FAIL', 'stage %s wave %s: no `at` (t / when / after)' % (s.get('n'), g['id'])))
            for x in leaves:
                if 'after' in x and x['after'] not in ns: out.append(('FAIL', 'wave %s: after stage %r that does not exist' % (g['id'], x['after'])))
            names = w.get('units') or g.get('units', [])
            spawned.update(names)
            if (w.get('how') or 'GenerateObject') == 'GenerateObject':
                vis = [n for n in names if n in U and not U[n].get('hidden') and not U[n].get('removed')]
                if vis: out.append(('FAIL', 'wave %s (GenerateObject): %d unit(s) not hidden at start: %s' % (g['id'], len(vis), ', '.join(vis[:8]))))
    first = {}                                             # an order is given once, at the start of its stage: a wave that comes then or later is not there yet and never sails
    for s in st:
        for w in s.get('waves', []): first.setdefault(w.get('group'), s.get('n'))
    for s in st:
        for o in s.get('orders', []):
            if o.get('path') and o.get('group') in first and first[o['group']] >= s.get('n'):
                out.append(('FAIL', 'stage %s: order for %s, but this wave comes in stage %s, after the order: give the group its `path` and `mode`' % (s.get('n'), o['group'], first[o['group']])))
    for o in js.get('objectives', []):
        if o.get('stage') is not None and o['stage'] not in ns: out.append(('FAIL', 'objective %s/%d: stage %r does not exist' % (o['level'], o['n'], o['stage'])))
    out += pace_checks(c)
    hid = [u['name'] for u in live(js) if u.get('hidden') and u['name'] not in spawned]
    if hid: out.append(('WARN', '%d hidden unit(s) no wave spawns (spawned by other script code?): %s' % (len(hid), ', '.join(hid[:10]))))
    return out


def pace_checks(c):
    """pace, quiet, checkpoint, effects (FORMAT.md)"""
    import mk_compile
    js = c.js
    out = [('FAIL', x) for x in mk_compile.new_fields(js)]
    for s in js.get('stages', []):
        if s.get('pace') != 'quiet': continue
        def timed(x):                                       # comes true by the clock alone
            if not isinstance(x, dict) or not x: return False
            if 'any' in x: return any(timed(y) for y in x['any'])
            if 'all' in x: return bool(x['all']) and all(timed(y) for y in x['all'])
            return isinstance(x.get('t'), (int, float))
        if not s.get('end'): out.append(('FAIL', 'stage %s: a quiet stage without an end: the search would last for ever' % s.get('n')))
        elif not timed(s['end']): out.append(('FAIL', 'stage %s: a quiet stage must also end by time ({"any": [..., {"t": s}]}): a player who finds nothing would search for ever' % s.get('n')))
    names = {**c.U, **c.B}
    for e in js.get('effects') or []:
        for n in (e.get('when_dead') or []) + (e.get('count_dead') or []):
            t = names.get(n)
            if t is None or t.get('removed'): out.append(('FAIL', 'effect %s: target %r does not exist%s' % (e.get('id'), n, '' if t is None else ' (removed)')))
            elif not enemy(t.get('side'), c.player): out.append(('WARN', 'effect %s: target %s is not an enemy (%s)' % (e.get('id'), n, t.get('side'))))
        if c.lua_paths and e.get('apply') and not re.search(r'\bfunction\s+%s\s*\(' % re.escape(e['apply']), c.lua_text()):
            out.append(('FAIL', 'effect %s: apply function %s is not in the script' % (e.get('id'), e['apply'])))
    return out


@plant('V3', 'quiet_without_range')
def p3q(js, c):
    s = js['stages'][-1]; s['pace'] = 'quiet'; s['quiet'] = {'factor': 4, 'calm_s': 15}; s['end'] = {'t': 600}; return js


@plant('V3', 'call_off_no_boolean')
def p3co(js, c):
    js['stages'][0]['call_off'] = 'yes'; return js


@plant('V3', 'quiet_without_end')
def p3r(js, c):
    s = js['stages'][-1]; s['pace'] = 'quiet'; s['quiet'] = {'factor': 4, 'contact_range': 9000, 'calm_s': 15}; s['end'] = {'when': 'Mission.Found'}; return js


@plant('V3', 'checkpoint_twice')
def p3s(js, c):
    s = js['stages'][-1]; s['checkpoint'] = 1; js['stages'].append(dict(copy.deepcopy(s), n=(s.get('n') or 1) + 1, waves=[])); return js


@plant('V3', 'effect_missing_target')
def p3t(js, c):
    js.setdefault('effects', []).append({'id': 'plant', 'what': 'plant', 'count_dead': ['NoSuchFort_PLANT'], 'apply': 'luaPlant'}); return js


@plant('V3', 'after_missing_stage')
def p3(js, c):
    js['stages'][0]['start'] = {'after': 99}; return js


@plant('V3', 'cycle')
def p3b(js, c):
    s1 = js['stages'][0]
    s2 = copy.deepcopy(s1); s2['n'] = (s1.get('n') or 1) + 100; s2['waves'] = []
    s1['start'] = {'after': s2['n']}; s2['start'] = {'after': s1['n']}
    js['stages'].append(s2); return js


@plant('V3', 'order_before_wave')
def p3o(js, c):
    s, w = next(((s, w) for s in js['stages'] for w in s.get('waves', [])), (js['stages'][0], None))
    if not w: w = dict(group=js['groups'][0]['id'], side=js['groups'][0]['side'], at={'t': 60}, how='SpawnNew'); s['waves'] = [w]
    s.setdefault('orders', []).append(dict(group=w['group'], path='way', mode='simple')); return js


@plant('V3', 'visible_wave')
def p3c(js, c):
    vis = [u for u in live(js, 'ship') if not u.get('hidden')]
    g = next(g for g in js['groups'] if vis[0]['name'] in g['units'])
    js['stages'][0].setdefault('waves', []).append(dict(group=g['id'], side=g['side'], at={'t': 60}, how='GenerateObject', units=[vis[0]['name']]))
    return js


# ----------------------------------------------------------------------------------------------- V4
@check('V4', 'objectives completable')
def v4(c):
    js = c.js
    out = []
    U, B = c.U, c.B
    pl = c.player
    obs = js.get('objectives', [])
    for o in obs:
        tag = 'objective %s/%d %r (%s)' % (o['level'], o['n'], (o.get('text') or o.get('text_key') or '')[:40], o.get('kind'))
        ts = [n for n in o.get('targets', []) if not (n in U and U[n].get('removed'))]
        if not ts and o.get('kind') in ('destroy', 'capture', 'protect'):
            out.append(('WARN' if o['level'] != 'primary' else 'FAIL', '%s: no targets' % tag))
        for n in ts:
            t = U.get(n) or B.get(n)
            if t is None: out.append(('FAIL', '%s: target %s does not exist' % (tag, n))); continue
            if o.get('kind') == 'destroy' and not enemy(t.get('side'), pl):
                out.append(('FAIL', '%s: destroy target %s is not an enemy (%s)' % (tag, n, t.get('side'))))
            if o.get('kind') == 'capture':
                if n not in B: out.append(('FAIL', '%s: capture target %s is not a base' % (tag, n)))
                elif not t.get('capturable'): out.append(('FAIL', '%s: capture target %s (%s) is not capturable' % (tag, n, t.get('type'))))
                elif not enemy(t.get('side'), pl): out.append(('FAIL', '%s: capture target %s is not the enemy\'s (%s)' % (tag, n, t.get('side'))))
            if o.get('kind') == 'protect' and t.get('side') != pl:
                out.append(('FAIL', '%s: protect target %s is not own (%s)' % (tag, n, t.get('side'))))
    ref = collections.Counter()
    for s in js.get('stages', []):
        if not s.get('objectives') and not (js.get('mk') or {}).get('adapter'): out.append(('FAIL', 'stage %s has no objective' % s.get('n')))
        for r in s.get('objectives', []): ref[r] += 1
    prim = [o for o in obs if o['level'] == 'primary']
    if not prim: out.append(('FAIL', 'no primary objective: no win path'))
    else:
        last = max((s.get('n') for s in js.get('stages', []) if isinstance(s.get('n'), (int, float))), default=None)
        if last is not None and not any(('primary/%d' % o['n']) in ref for o in prim):
            out.append(('FAIL', 'no stage holds a primary objective: no win path'))
    if c.lua_paths:
        t = c.lua_text()
        if 'luaMissionCompletedNew' not in t: out.append(('FAIL', 'compiled script has no luaMissionCompletedNew (no win call)'))
        if 'luaMissionFailedNew' not in t: out.append(('FAIL', 'compiled script has no luaMissionFailedNew (no loss call)'))
    else:
        tl = js.get('timeline', [])
        if tl and not any(e.get('type') == 'win' or str(e.get('event', '')).lower().startswith('won') for e in tl): out.append(('WARN', 'timeline has no win event'))
    return out


@plant('V4', 'destroy_own')
def p4(js, c):
    own = next(u for u in live(js) if u['side'] == js['player_party'])
    js['objectives'].append(dict(level='primary', n=99, text='plant', kind='destroy', targets=[own['name']], stage=js['stages'][0]['n']))
    js['stages'][0]['objectives'].append('primary/99'); return js


@plant('V4', 'capture_not_capturable')
def p4b(js, c):
    b = next((b for b in js['bases'] if not b.get('capturable')), None)
    if b is None:
        b = dict(name='PlantFort', side='Allied' if js['player_party'] == 'Japanese' else 'Japanese', type='LandFort', x=0, z=0, capturable=False)
        js['bases'].append(b)
    js['objectives'].append(dict(level='primary', n=98, text='plant', kind='capture', targets=[b['name']], stage=js['stages'][0]['n']))
    js['stages'][0]['objectives'].append('primary/98'); return js


@plant('V4', 'stage_without_objective')
def p4c(js, c):
    js['stages'].append(dict(n=max(s['n'] for s in js['stages']) + 1, title='plant', start={'after': js['stages'][-1]['n']}, objectives=[], waves=[]))
    return js


# ----------------------------------------------------------------------------------------------- V5
def fleet_counts(js, C):
    """player's ships by class id (start + waves, not removed) and planes by class id (carrier / airfield stocks + squadrons)"""
    pl = js.get('player_party')
    ships, planes = collections.Counter(), collections.Counter()
    for u in live(js):
        if u['side'] != pl: continue
        if u['cat'] == 'ship' and u.get('class_id') is not None and not u.get('ai_only'): ships[u['class_id']] += 1
        if u['cat'] == 'plane' and u.get('class_id') is not None and not u.get('ai_only'): planes[u['class_id']] += u.get('wing') or 1
        for p in (u.get('planes') or {}).get('stock', []):
            if p.get('class_id') is not None: planes[p['class_id']] += p.get('count') or 0
    return ships, planes


@check('V5', 'unit select: designated / upgradeable, carrier planes')
def v5(c):
    js = c.js
    out = []
    pl = c.player
    us = js.get('unit_select')
    ch = (set(us['changeables']) if 'changeables' in us else {r['class_id'] for r in us.get('rows', []) if r.get('kind') == 'changeable'}) if us else None
    C = c.cls()
    for u in live(js):
        d, up = bool(u.get('designated')), bool(u.get('upgradeable'))
        if u['side'] != pl:
            if d or up: out.append(('FAIL', '%s (%s, %s): enemy / neutral unit marked %s' % (u['name'], u['side'], u.get('class'), 'designated' if d else 'upgradeable')))
            continue
        if u['cat'] != 'ship': continue
        if u.get('ai_only'):                                                     # dunkirk: a ship only the script steers and the player protects: not in the unit select
            if d or up: out.append(('FAIL', '%s %s: ai_only (the player never commands her) and marked %s' % (u['name'], u.get('class'), 'designated' if d else 'upgradeable')))
            if u['name'] in {x for g in js.get('groups', []) if g.get('role') != 'convoy' for x in g['units']}: out.append(('FAIL', '%s %s: ai_only, but her group is no convoy' % (u['name'], u.get('class'))))
            continue
        if d and up: out.append(('FAIL', '%s %s: both designated and upgradeable' % (u['name'], u.get('class'))))
        elif not d and not up: out.append(('FAIL', '%s %s: player ship neither designated nor upgradeable' % (u['name'], u.get('class'))))
        if ch is not None and up != (u.get('class_id') in ch):
            out.append(('FAIL', '%s %s (%s): upgradeable=%s but class %s %s the unit-select changeables' % (
                u['name'], u.get('class'), u.get('class_id'), up, u.get('class_id'), 'is in' if u.get('class_id') in ch else 'is not in')))
    if us:
        ships, planes = fleet_counts(js, C)
        rows = collections.Counter()
        for r in us.get('rows', []): rows[r['class_id']] += r.get('count') or 0
        for cid in sorted(set(rows) | set(ships) | set(planes)):
            cc = C.get(cid) or {}
            name = '%s %s (%s)' % (cid, cc.get('enum') or cc.get('name') or '?', cc.get('type'))
            if cc.get('kind') == 'plane' or cid in planes:
                if rows[cid] != planes[cid]:
                    out.append(('WARN', 'plane class %s: unit-select rows %d, mission %d (carrier / airfield stocks + squadrons)' % (name, rows[cid], planes[cid])))
                continue
            if not rows[cid] and cid in M.script_craft(js): continue                          # landing craft the script brings: no row on the unit-select page
            if rows[cid] != ships[cid]:
                why = 'phantom row: not in the mission' if not ships[cid] else 'missing row' if not rows[cid] else 'count differs'
                out.append(('FAIL', 'ship class %s: unit-select rows %d, player fleet %d (%s)' % (name, rows[cid], ships[cid], why)))
    else:
        out.append(('WARN', 'no unit_select block (mission not in missiontree): designated = every player ship'))
    # carrier rules
    for u in live(js, 'ship'):
        if u.get('type') != 'MotherShip': continue
        ids = [(p.get('class_id'), p.get('class'), k) for k in ('stock', 'slots') for p in (u.get('planes') or {}).get(k, [])]
        ids += [(i, None, 'lua') for i in u.get('lua_planes', [])]
        for cid, nm, where in ids:
            cc = C.get(cid)
            if cc is None: out.append(('FAIL', 'carrier %s: plane class %s (%s) unknown' % (u['name'], cid, nm))); continue
            if not M.carrier_capable(cid, cc):
                out.append(('FAIL', 'carrier %s (%s): land-based plane %s %s (%s) in its %s' % (u['name'], u['side'], cid, cc.get('enum') or nm, cc.get('type'), where)))
    return out


@plant('V5', 'designated_and_upgradeable')
def p5(js, c):
    u = next(u for u in live(js, 'ship') if u['side'] == js['player_party'])
    u['designated'] = u['upgradeable'] = True; return js


@plant('V5', 'ai_only_warship')
def p5d(js, c):
    u = next(u for u in live(js, 'ship') if u['side'] == js['player_party'])
    u['ai_only'], u['designated'], u['upgradeable'] = True, True, False; return js


@plant('V5', 'betty_on_carrier')
def p5b(js, c):
    cv = next((u for u in live(js, 'ship') if u.get('type') == 'MotherShip'), None)
    if cv is None:
        cv = live(js, 'ship')[0]; cv['type'] = 'MotherShip'
    cv.setdefault('planes', {}).setdefault('stock', []).append({'slot': 'PlaneStock 9', 'class': 'Betty', 'class_id': 167, 'count': 12})
    return js


@plant('V5', 'phantom_row')
def p5c(js, c):
    if not js.get('unit_select'):
        js['unit_select'] = dict(side=js['player_party'].lower(), rows=[], changeables=[], lock=[])
        for u in live(js, 'ship'):
            if u['side'] == js['player_party']: u['designated'], u['upgradeable'] = True, False
        sh, pl = fleet_counts(js, c.cls())
        js['unit_select']['rows'] = [dict(class_id=k, count=v, kind='designated') for k, v in sh.items()]
    js['unit_select']['rows'].append(dict(class_id=59, count=3, kind='designated'))   # 3 x Yamato that are not in the fleet
    return js


# ----------------------------------------------------------------------------------------------- V6
KEY_RX = re.compile(r'^[A-Za-z][A-Za-z0-9_.]*[_.][A-Za-z0-9_.]*$')


@check('V6', 'strings in en, ja, zh-TW, th, vi')
def v6(c):
    js = c.js
    out = []
    S = js.get('strings') or {}
    used = []
    for s in js.get('stages', []):
        for k in ('title', 'text', 'brief'):
            if s.get(k): used.append(('stage %s %s' % (s.get('n'), k), s[k]))
        for w in s.get('waves', []):
            if w.get('text'): used.append(('wave %s text' % w.get('group'), w['text']))
    for o in js.get('objectives', []):
        if o.get('text_key'): used.append(('objective %s/%d text_key' % (o['level'], o['n']), o['text_key']))
        elif o.get('text'): used.append(('objective %s/%d text' % (o['level'], o['n']), o['text']))
    lit = []
    for where, k in used:
        if k in S: continue
        if KEY_RX.match(k): out.append(('FAIL', '%s: string key %r not in strings' % (where, k)))
        else: lit.append(where)
    for k, v in S.items():
        if not isinstance(v, dict): out.append(('FAIL', 'string %r is not a {lang: text} table' % k)); continue
        miss = [l for l in M.LANGS if not (isinstance(v.get(l), str) and v[l].strip())]
        if miss: out.append(('FAIL', 'string %r: no %s' % (k, ', '.join(miss))))
    if lit: out.append(('WARN', '%d literal text(s), not localised keys: %s' % (len(lit), '; '.join(lit[:6]))))
    return out


@plant('V6', 'missing_thai')
def p6(js, c):
    js.setdefault('strings', {})['mk_plant_title'] = {'en': 'Stage', 'ja': 'x', 'zh-TW': 'x', 'th': '', 'vi': 'x'}
    js['stages'][0]['title'] = 'mk_plant_title'; return js


@plant('V6', 'unknown_key')
def p6b(js, c):
    js['stages'][0].setdefault('waves', [])
    js['stages'][0]['title'] = 'mk_plant_no_such_key'; return js


# ----------------------------------------------------------------------------------------------- V7
@check('V7', 'balance: start distances, plane spawns')
def v7(c):
    js = c.js
    out = []
    pl = c.player
    vis = [u for u in live(js, 'ship') if not u.get('hidden') and u['side'] in ('Allied', 'Japanese')]
    pairs = []
    for a in vis:
        g = (a.get('ranges') or {}).get('gun') or 0
        if g <= 0 or a.get('type') == 'Submarine': continue
        for b in vis:
            if b['side'] == a['side'] or b.get('type') == 'Submarine': continue
            d = dist(a, b)
            if d < g: pairs.append((d, a, b, g))
    pairs.sort(key=lambda x: x[0])
    for d, a, b, g in pairs[:12]:
        out.append(('FAIL', '%s (%s %s) can hit %s (%s) at the start: %.0f m < gun %d m' % (a['name'], a['side'][:3], a.get('class'), b['name'], b['side'][:3], d, g)))
    if len(pairs) > 12: out.append(('FAIL', '... %d enemy pairs in gun range at the start in all' % len(pairs)))
    # attacking player fleet vs enemy bases
    if js.get('kind') in ('capture', 'strike', 'escort', 'convoy', 'sortie'):
        G = {g['id']: g for g in js.get('groups', [])}
        U = c.U
        bases = [b for b in js.get('bases', []) if enemy(b.get('side'), pl)]
        bad = collections.OrderedDict()
        for g in G.values():
            if g.get('side') != pl or g.get('spawn') == 'wave': continue
            us = [U[n] for n in g['units'] if n in U and not U[n].get('removed') and not U[n].get('hidden') and U[n]['cat'] == 'ship']
            if not us: continue
            gun = max((u.get('ranges') or {}).get('gun') or 0 for u in us)
            for b in bases:
                need = 1.15 * max(gun, (b.get('ranges') or {}).get('gun') or 0)
                if need <= 0: continue
                um = min(us, key=lambda u: dist(u, b)); dm = dist(um, b)
                if dm < need:
                    k = g['id']
                    if k not in bad or dm < bad[k][0]: bad[k] = (dm, um['name'], b['name'], b.get('type'), need)
        for k, (dm, un, bn, bt, need) in bad.items():
            out.append(('FAIL', 'group %s starts %.0f m from enemy %s %s (%s), needs >= %.0f m (1.15 x longer gun)' % (k, dm, bt, bn, un, need)))
    # planes at start
    U, B = c.U, c.B
    targets = [t for t in list(U.values()) + list(B.values()) if not t.get('removed') and not t.get('hidden') and t.get('cat') != 'plane']
    W = None
    for p in live(js, 'plane'):
        if p.get('hidden'): continue
        tgt = U.get(p.get('command_target')) or B.get(p.get('command_target'))
        if tgt is None or not enemy(tgt.get('side'), p.get('side')):
            cands = [t for t in targets if enemy(t.get('side'), p.get('side'))]
            if not cands: continue
            tgt = min(cands, key=lambda t: dist(p, t))
        d = dist(p, tgt)
        brg = M.hdg_of(tgt['x'] - p['x'], tgt['z'] - p['z'])
        dh = M.angle_diff(p.get('hdg') or 0, brg)
        if dh > 45:
            out.append(('FAIL', 'plane %s (%s %s) heads %d deg, its target %s bears %d deg (%d deg off, > 45)' % (p['name'], p['side'][:3], p.get('class'), p.get('hdg') or 0, tgt['name'], brg, dh)))
        if d < 3000:
            out.append(('FAIL', 'plane %s starts %.0f m from its target %s (< 3 km)' % (p['name'], d, tgt['name'])))
        elif tgt['name'] in B or tgt.get('cat') == 'ground':
            W = W or c.world()
            ld, lp = W.land_distance(p['x'], p['z'], limit=3000.0)
            if lp is not None and math.hypot(lp[0] - tgt['x'], lp[1] - tgt['z']) < 15000:
                out.append(('FAIL', 'plane %s starts %.0f m from the island of its target %s (< 3 km)' % (p['name'], ld, tgt['name'])))
    return out


@plant('V7', 'enemy_in_gun_range')
def p7(js, c):
    armed = [u for u in live(js, 'ship') if (u.get('ranges') or {}).get('gun') and u.get('type') != 'Submarine']
    a = next(u for u in armed if u['side'] == js['player_party'] and not u.get('hidden'))
    b = min((u for u in armed if enemy(u['side'], a['side'])), key=lambda u: bool(u.get('hidden')))      # an enemy seen at the start, else (WW2OKIN: all come later) one made visible
    b['hidden'] = False; b['x'], b['z'] = a['x'] + 800, a['z'] + 800; return js


@plant('V7', 'bomber_heads_away')
def p7b(js, c):
    pl = next((u for u in live(js, 'plane') if not u.get('hidden')), None)
    if pl is None:
        s = live(js, 'ship')[0]
        pl = dict(name='PlantBetty', side=s['side'], **{'class': 'Betty'}, class_id=167, type='LevelBomber', kind='PlaneSquadronGen', cat='plane',
                  x=s['x'], z=s['z'], hdg=0, hidden=False, ranges={}, removed=False)
        js['units'].append(pl)
    cands = [t for t in live(js) + js['bases'] if enemy(t.get('side'), pl['side']) and t.get('cat') != 'plane' and not t.get('hidden')]
    t = min(cands, key=lambda t: dist(pl, t))
    pl['command_target'] = t['name']
    pl['hdg'] = (M.hdg_of(t['x'] - pl['x'], t['z'] - pl['z']) + 180) % 360
    return js


# ----------------------------------------------------------------------------------------------- runner
def run(js, lua=None, scn=None, only=None, ctx=None):
    c = ctx or Ctx(js, lua, scn)
    c.js = js
    res = collections.OrderedDict()
    for cid, (title, f) in CHECKS.items():
        if only and cid not in only: continue
        try: r = f(c)
        except Exception as x:                               # a check that crashes is a FAIL, not a crash of the tool
            import traceback
            r = [('FAIL', 'check crashed: %s: %s' % (type(x).__name__, x))]
            traceback.print_exc()
        res[cid] = r
    return res


def status(r):
    return 'FAIL' if any(l == 'FAIL' for l, _ in r) else 'WARN' if any(l == 'WARN' for l, _ in r) else 'PASS'


def report(res, limit=25, out=sys.stdout):
    w = lambda s: out.write(s + '\n')
    w('%-4s %-5s %5s %5s  %s' % ('ID', 'RES', 'FAIL', 'WARN', 'check'))
    for cid, r in res.items():
        w('%-4s %-5s %5d %5d  %s' % (cid, status(r), sum(1 for l, _ in r if l == 'FAIL'), sum(1 for l, _ in r if l == 'WARN'), CHECKS[cid][0]))
    for cid, r in res.items():
        if not r: continue
        w('\n%s %s' % (cid, CHECKS[cid][0]))
        for l, m in r[:limit]: w('  %-4s %s' % (l, m))
        if len(r) > limit: w('  ... %d more' % (len(r) - limit))


def run_plants(js, path):
    base_ctx = Ctx(copy.deepcopy(js))
    base = run(copy.deepcopy(js), ctx=base_ctx)
    missed = 0
    print('plants on %s' % path)
    for cid, plist in PLANTS.items():
        for name, f in plist:
            c = Ctx(None)
            c._world, c._cls = base_ctx._world, base_ctx._cls
            extra0 = list(c._world.extra) if c._world else []
            try:
                pj = f(copy.deepcopy(js), c)
                r = run(pj, only={cid}, ctx=c)[cid]
                before = {m for l, m in base[cid] if l == 'FAIL'}
                new = [m for l, m in r if l == 'FAIL' and m not in before]
                ok = bool(new)
            except Exception as x:
                ok, new = False, ['plant crashed: %s: %s' % (type(x).__name__, x)]
            finally:
                if c._world is not None and c._world.extra != extra0:
                    c._world.extra[:] = extra0; c._world._idx = None
            if not ok: missed += 1
            print('  %-3s %-28s %s  %s' % (cid, name, 'caught' if ok else 'NOT caught', (new[0] if new else '')[:110]))
    print('%d plants, %d NOT caught' % (sum(len(v) for v in PLANTS.values()), missed))
    return 1 if missed else 0


@plant('V3', 'unreachable_trigger')
def p3d(js, c):
    s = js['stages'][-1]                                   # a wave whose only trigger is an empty condition inside an any
    g = next((g for g in js['groups'] if g.get('spawn') == 'wave'), js['groups'][0])
    s.setdefault('waves', []).append(dict(group=g['id'], side=g['side'], at={'any': [{}]}, how='GenerateObject')); return js


@plant('V7', 'fleet_next_to_enemy_base')
def p7c(js, c):
    js['kind'] = 'capture'
    b = next((b for b in js['bases'] if enemy(b.get('side'), js['player_party']) and (b.get('ranges') or {}).get('gun')), None)
    if b is None:
        b = dict(name='PlantFort', side='Allied' if js['player_party'] == 'Japanese' else 'Japanese', type='LandFort', x=0, z=0, capturable=False, ranges={'gun': 5000})
        js['bases'].append(b)
    g = next(g for g in js['groups'] if g['side'] == js['player_party'] and g.get('spawn') != 'wave' and any(c2['name'] in g['units'] and c2['cat'] == 'ship' for c2 in live(js)))
    for u in js['units']:
        if u['name'] in g['units']: u['x'], u['z'] = b['x'] + 3000, b['z']
    return js


def main(argv=None):
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('mission', nargs='?')
    ap.add_argument('--lua', action='append', default=[], help='compiled mission script(s); repeat for data files the script loads')
    ap.add_argument('--scn', help='compiled scene')
    ap.add_argument('--plants', action='store_true')
    ap.add_argument('--only', help='comma list of check ids')
    ap.add_argument('--limit', type=int, default=25, help='detail lines per check')
    ap.add_argument('--json', help='write the results as JSON here')
    a = ap.parse_args(argv)
    path = Path(a.mission) if a.mission else DEFAULT
    js = json.load(open(path, encoding='utf-8'))
    if js.get('format') != M.FORMAT: print('WARN: format %r, expected %r' % (js.get('format'), M.FORMAT))
    if a.plants: return run_plants(js, path)
    only = set(a.only.split(',')) if a.only else None
    res = run(js, a.lua, a.scn, only)
    print('mk_validate %s (%s)' % (path.name, js.get('id')))
    report(res, a.limit)
    if a.json:
        json.dump({k: dict(status=status(v), items=[dict(level=l, msg=m) for l, m in v]) for k, v in res.items()},
                  open(a.json, 'w', encoding='utf-8'), indent=1, ensure_ascii=False)
    return 1 if any(status(r) == 'FAIL' for r in res.values()) else 0


if __name__ == '__main__':
    sys.exit(main())
