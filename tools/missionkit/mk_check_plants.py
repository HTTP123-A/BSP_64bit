"""mk_check_plants.py - `mk.py check --plants`: a fault of every kind is put into a mission that does not have it; the check must name it, and must not name it before.
Faults of places go through mk_edit.patch_scene (the scene text itself), faults of the course of the mission into the script; nothing is written."""
import collections, math, sys

import numpy as np

import mklib as M
import mk_check as K
import mk_scene as S

PLANTS = collections.OrderedDict()
def plant(kind, level, name): return lambda f: PLANTS.setdefault((kind, level, name), f)


def seen(s, u): return not u.get('hidden') and not u.get('removed') and not u.get('parent')
def own(s): return next(u for u in s.js['units'] if u.get('cat') == 'ship' and u['side'] == s.player and seen(s, u))
def enemy(s, hidden=False): return next(u for u in s.js['units'] if u.get('cat') == 'ship' and K.foe(s, u['side']) and bool(u.get('hidden')) == hidden and not u.get('parent') and u.get('type') in ('Cruiser', 'Destroyer', 'BattleShip'))
def move(u, x, z): return dict(what='unit', name=u['name'], kind=u['kind'], k=0, was=dict(x=u['x'], z=u['z']), set=dict(x=int(x), z=int(z)))
def again(s, *edits): return S.load(s.id, [*s.edits, *edits])


def spot(s, low, high, room=400):
    """a place whose ground lies between low and high for `room` metres around, nearest to the middle"""
    bx, bz = K.border(s); n = 400; h = s.world.raster(-bx, -bz, bx, bz, n, n); c = 2 * bx / n; k = max(1, int(room / 2 / c))
    ok = (h > low) & (h < high); good = ok.copy()
    for dy in range(-k, k + 1):
        for dx in range(-k, k + 1): good &= np.roll(np.roll(ok, dy, 0), dx, 1)
    r, q = np.nonzero(good)
    if not len(r): raise LookupError('no such place on this map')
    i = int(np.argmin((r - n / 2) ** 2 + (q - n / 2) ** 2)); x, z = -bx + (q[i] + .5) * 2 * bx / n, -bz + (r[i] + .5) * 2 * bz / n
    a, b = float(s.world.height(x, z)), float(s.world.height(x, -z))                       # the raster runs from the north or from the south: ask the ground
    return (x, z) if low < a < high else (x, -z) if low < b < high else (_ for _ in ()).throw(LookupError('raster'))


@plant('land', 'FAIL', 'a ship on dry land')
def _(s): return again(s, move(own(s), *spot(s, 3, 1e9))), own(s)['name']


@plant('land', 'WARN', 'a ship in water that is too shallow')
def _(s): u = own(s); return again(s, move(u, *spot(s, -K.TOUCH * M.draft(u.get('length')) + .3, -.3, 150))), u['name']


@plant('edge', 'FAIL', 'a ship outside the map')
def _(s): u = own(s); return again(s, move(u, K.border(s)[0] + 700, u['z'])), u['name']


@plant('range', 'WARN', 'an enemy ship 2 km from the player')
def _(s): u, e = own(s), enemy(s); return again(s, move(e, u['x'] + 1400, u['z'] + 1400)), e['name']


@plant('range', 'WARN', 'an enemy ship that comes 2 km from him after a minute')
def _(s):
    u, e = own(s), enemy(s, True); t = again(s, move(e, u['x'] - 1400, u['z'] + 1400))
    t.lua += '\nlocal mkInit = luaStageInit\nfunction luaStageInit()\n\tmkInit()\n\tluaDelay(mkCome, 60)\nend\nfunction mkCome()\n\tGenerateObject("%s")\nend\n' % e['name']; return t, e['name']


def route(s): sea, _ = K.sailors(s); return next(p for p in s.js['paths'] if p['name'] in sea and len(p['points']) > 1)
def bend(s, f): p = route(s); q = f([list(x) for x in p['points']]); return again(s, dict(what='path', name=p['name'], k=0, was=dict(points=p['points']), set=dict(points=q))), p['name']


@plant('path', 'FAIL', 'a point of a path on dry land')
def _(s): x, z = spot(s, 3, 1e9); return bend(s, lambda p: [p[0], [int(x), int(z)], *p[2:]])


@plant('path', 'WARN', 'a path straight over an island, both ends at sea')
def _(s):
    x, z = spot(s, 3, 1e9); a = -1e9
    def out(dx):                                                                          # the first deep water on this side
        for d in range(200, 30000, 100):
            if float(s.world.height(x + dx * d, z)) < -20: return [int(x + dx * (d + 200)), int(z)]
        raise LookupError('no water beside the island')
    w, e = out(-1), out(1); return bend(s, lambda p: [w, e] + [e] * (len(p) - 2))


@plant('path', 'WARN', 'a circle whose way back to its first point crosses an island')
def _(s):
    x, z = spot(s, 3, 1e9); bx, bz = K.border(s); p = route(s); free = lambda a, b: float(K.along(s, [a, b])[3].max()) < -12
    for d in range(1500, 25000, 500):
        w, e = [x - d, z], [x + d, z]
        for up in [k * v for k in range(2000, 30000, 1000) for v in (1, -1)]:
            q = [w, [x - d, z + up], [x + d, z + up], e]
            if all(abs(a) < bx and abs(b) < bz for a, b in q) and all(free(a, b) for a, b in zip(q, q[1:])) and float(s.world.height(*w)) < -12:
                t = again(s, dict(what='path', name=p['name'], k=0, was=dict(points=p['points']), set=dict(points=[[int(a), int(b)] for a, b in q] + [[int(e[0]), int(e[1])]] * (len(p['points']) - 4)))) if len(p['points']) >= 4 else None
                if t is None: raise LookupError('too few points')
                t.lua += '\nfunction mkRound()\n\tNavigatorMoveOnPath(FindEntity("%s"), FindEntity("%s"), PATH_FM_CIRCLE)\nend\n' % (own(s)['name'], p['name']); return t, p['name']
    raise LookupError('no island to go round')


END = '\nlocal mkEnd = luaMissionCompletedNew\n'


@plant('quiet', 'WARN', 'ten minutes of nothing before the end')
def _(s): t = again(s); t.lua += END + 'function luaMissionCompletedNew(...)\n\tmkArg = arg\n\tif not mkOnce then mkOnce = true; luaDelay(mkLate, 600) end\nend\nfunction mkLate()\n\tmkEnd(unpack(mkArg))\nend\n'; return t, None


@plant('reach', 'FAIL', 'a mission nobody can win')
def _(s): t = again(s); t.lua += '\nfunction luaMissionCompletedNew()\nend\n'; return t, None


@plant('reach', 'WARN', 'a main objective nobody ever gets')
def _(s): t = again(s); t.lua += '\nlocal mkInit = luaStageInit\nfunction luaStageInit()\n\tmkInit()\n\tMission.Objectives.primary[9] = { ["ID"] = "mk9", ["Text"] = "x", ["Active"] = false, ["Target"] = {}, ["ScoreCompleted"] = 0, ["ScoreFailed"] = 0 }\nend\n'; return t, None


@plant('reach', 'WARN', 'a mission that only goes on when a computer unit hits something')
def _(s):
    t = again(s); u, e = own(s), enemy(s)
    t.lua += '\nlocal mkEnd2, mkInit3 = luaMissionCompletedNew, luaStageInit\nfunction luaStageInit()\n\tmkInit3()\n\tAddListener("hit", "mkHit", { ["callback"] = "mkWasHit", ["target"] = { FindEntity("%s") }, ["attacker"] = { FindEntity("%s") }, ["attackType"] = {} })\nend\nfunction mkWasHit() mkHitOnce = true end\nfunction luaMissionCompletedNew(...)\n\tif mkHitOnce then mkEnd2(unpack(arg)) end\nend\n' % (u['name'], e['name']); return t, None


@plant('load', 'WARN', 'more ships than the frame time allows')
def _(s):
    t = again(s); u = own(t); n = K.limits()['slow']['ships']; t.js['units'] = [*t.js['units'], *[dict(u, name='%s_%d' % (u['name'], i), x=u['x'] + 300 * i) for i in range(n)]]; return t, None


@plant('text', 'FAIL', 'a text no language has')
def _(s): t = again(s); t.lua += '\nfunction mkTell()\n\tMissionNarrative("missionglobals.mk_no_such_text")\nend\n'; return t, 'missionglobals.mk_no_such_text'


@plant('text', 'FAIL', 'an English text of the script that nobody translated')
def _(s): t = again(s); t.lua += '\nfunction mkTell()\n\tMissionNarrative("Nobody has translated this line yet!")\nend\n'; return t, 'Nobody has translated this line yet!'


@plant('text', 'FAIL', 'a text that is missing in Thai')
def _(s):
    k, en = next((k, en) for k, _, en, name in S.shown(s)[0] if not name and S.lockit()['th'].get(k)); t = again(s); t.undo = (k, S.lockit()['th'].pop(k)); return t, en or k


@plant('text', 'FAIL', 'a subtitle that is in no message map the script loads')
def _(s): t = again(s); t.lua += '\nlocal mkInit = luaStageInit\nfunction luaStageInit()\n\tmkInit()\n\tmkSay("mk_no_such_line")\nend\nfunction mkSay(k)\n\tStartDialog(k, { ["sequence"] = { { ["message"] = k } } })\nend\n'; return t, 'mk_no_such_line'


def caught(found, kind, level, name): return any(f['kind'] == kind and f['level'] == level and (name is None or name in f['names'] or name in f.get('keys', [])) for f in found)


def main(names=(), kinds=None):
    names = list(names) or ['USN01', 'newmis/ww2_savo_island', 'IJN03', 'IJN20', 'USN12', 'BSM03']; clean = {}; bad = 0; todo = {k: f for k, f in PLANTS.items() if not kinds or k[0] in kinds}
    for (kind, level, title), f in todo.items():
        why = 'no mission of the list can carry it'; ok = None
        for n in names:                                                                   # the first mission that is clean of it and has what the plant needs
            if n not in clean:
                try: s = S.load(n); clean[n] = (s, K.run(s))
                except SystemExit as x: clean[n] = (None, str(x))
            s, before = clean[n]
            if s is None: continue
            try: t, name = f(s)
            except (StopIteration, LookupError) as x: continue
            if caught(before, kind, level, name): 
                if hasattr(t, 'undo'): S.lockit()['th'][t.undo[0]] = t.undo[1]
                continue
            found = K.run(t); ok = caught(found, kind, level, name); why = '%s%s' % (s.id, ': ' + name if name else '')
            if hasattr(t, 'undo'): S.lockit()['th'][t.undo[0]] = t.undo[1]
            break
        bad += ok is not True
        print('%-10s %-6s %-4s %-62s %s' % ('caught' if ok else 'NOT CAUGHT' if ok is False else 'NOT TRIED', kind, level, title, why), flush=True)
    print('mk check plants: %s, %d faults' % ('FAIL, %d not caught' % bad if bad else 'PASS', len(todo))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
