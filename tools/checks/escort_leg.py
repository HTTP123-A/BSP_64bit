r"""escort_leg.py - every Escort battle can be played: 10 to 20 minutes of sailing, a free way, a goal that is reached, escorts beside the ship, attackers in time (25.12).

  python -B tools/checks/escort_leg.py OVERLAY .. GAME [--only 1,12] [--table]      plants on it: escort_layer.py --check --plant
  python -B tools/checks/escort_leg.py --selftest              the rules on a small sea of their own, every plant caught (no game data)
The first folder that has a file wins. Everything is read from the finished scenes and scripts, nothing from the layer that placed the units.

Why: the world layer moved the ships of the skirmish scenes 30 to 80 km apart, but goals, spawnpoints and the units a script makes stayed. On map 1 Lexington
stood 70 km from her destroyers and from her goal, two hours of sailing; on map 14 the battleships stood where their script gives them no order at all.
The speed is the one the ship sails at: SetShipMaxSpeed sets the top (own/script: ship->maxSpeed), an order along a path sets the limit to the class's MaxSpeed
and SetShipSpeed after it to its own number (orders.cpp navigatorMoveOnPath, ship_drive.cpp); the lower of the two counts. A script thinks once a second.
Rules
  T1 time      the way of each escorted ship to its goal takes 10 to 20 minutes, for every number of players
  T2 way       no land within 150 m, deep enough for the hull, no mine within 300 m, from the start to the goal
  T3 goal      the way comes within the radius of the script's trigger; start, way and goal lie on the map, and so does every path the script
               names: a ship that crosses the border is gone (map 901: the American carriers sailed out of the map and Japan had won)
  T4 escorts   the ships and squadrons that protect it start within 5 km of an escorted ship
  T5 attackers none has an escorted ship under its guns in the first 30 s, no enemy spawnpoint within 3 km; the first one comes before two thirds of the way
  T6 fleets    no goal (sink the enemy's ship): the fleets meet after 1 to 10 minutes and the ship that counts can be reached within 20
  T7 waves     what comes by a clock comes before the ship is home
  T8 script    the lines these numbers hang on are in the script (else: the script changed, look at the map again)
  T9 made      the mode makes every unit named here and every ship and spawnpoint its script asks for (its box, its flags)
  T10 camera   a LookFrom / LookTo / LookAt point the script asks for stands within 3 km of a ship. Today no Escort script asks for one (the scenes still hold
               them; escort10.lua names one in a comment), so a point far from the ships, as on maps 12 and 14, shows nobody anything
The table says per ship which rule its number falls under: T1 (a goal: 10 to 20 minutes) or T6 (no goal: maps 6 and 8, the way is a patrol and its length no limit)"""
import collections, math, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); TOOLS = os.path.dirname(HERE)
sys.path[:0] = [HERE, os.path.join(TOOLS, 'missionkit')]
import numpy as np
import mode_boxes
MULTI = 'universe/scenes/missions/multi/scene%s.scn'
SHORT, LONG = 10.0, 20.0                                      # minutes: the coordinator's decision
LAND, MINE, NEAR = 150.0, 300.0, 5000.0                       # metres; NEAR: the sold game has 4.7 km on map 7
CAMERA = 3000.0
SPAWN, PLANE = 3000.0, 43.0                                   # an enemy player's spawnpoint; metres per second of the slowest carrier bombers (Dauntless, Kate, Val: MaxSpd 43.06)
KNOT = 0.514444

# ---- the maps. ship: (units, path or None = straight to the goal). speed: what the script says, in the order of the script:
#   top N   SetShipMaxSpeed      share N   SetShipMaxSpeed(GetShipMaxSpeed * N)      limit N   SetShipSpeed after the last order; N = regex with the number, or a number
#   path    an order along a path without a speed: the class's MaxSpeed is the limit        plane   the class's TravelSpeed (cap: never above MaxSpd)
# goal: ('script',) = Mission.TargetPoint   ('unit', name)   ('end',) = the last point of the path; radius of the trigger; lines: must stand in the script
Map = collections.namedtuple('Map', 'ships goal radius speed escorts lines waves later fleets note', defaults=((), (), (), {}, (), ''))
N = r'([\d.]+)'
SP = r'SetShipSpeed\(%s, ' + N + r'\)'; MX = r'SetShipMaxSpeed\(%s, ' + N + r'\)'
def numbered(ship, path, n): return [(ship % i, path % i) for i in range(1, n + 1)]
MAPS = {
    '1': Map([('Escort - Lexington 02', 'ep3')], ('script',), 500, ('path', 'top ' + MX % 'Mission.Keyunit', 'limit ' + SP % 'Mission.Keyunit'), (r'Escort - Fletcher 0\d',),
             ('luaGetDistance(Mission.Keyunit, Mission.TargetPoint) < 500', 'FindEntity("ep3")', 'NavigatorMoveOnPath(Mission.Keyunit, path3)'), (r'StepCounter == (\d+)',),
             {'Escort - Mogami': 40, 'Escort - Akizuki': 40}),
    '2': Map(numbered('Troop Transport %d', 'escortpathtt 0%d', 5), ('script',), 500, ('top ' + MX % 'unit', 'path'), (r'Fletcher 0\d',),
             ('luaGetDistance(unit, Mission.TargetPoint ) < 500', 'NavigatorMoveOnPath(Mission.TT1, ttpath1)')),
    '3': Map([('Escort - Yamato', 'Escort - Path')], ('script',), 200, ('path', 'limit ' + SP % 'unit'), (r'Escort Akizuki-class 0\d',),
             ('luaGetDistance(unit, Mission.TargetPoint ) < 200', 'NavigatorMoveOnPath(unit, path1)', 'Mission.StepCounter == 75'), (r'Mission\.\w+Event = (\d+)', r'StepCounter == (\d+)'),
             {'Escort NewYork': 75}),
    '4': Map(numbered('Escort - Dakota%d', 'escortpath 0%d', 4) + [('Escort - Dakota1', 'escortpath 02')], ('script',), 500, ('plane',), (r'Escort P-40 0\d',),
             ('luaGetDistance(unit, Mission.TargetPoint ) < 500', 'PilotMoveOnPath(Mission.Dakota1, Mission.EscortPath1)', 'PilotMoveOnPath(Mission.Dakota1, Mission.EscortPath2)')),
    '5': Map(numbered('Escort - Carrier%d', 'Escort - US Fleet Path 0%d', 4), ('unit', 'Escort - Carrier_Exit'), 500, ('path', 'limit ' + SP % 'unit', 'top ' + MX % 'unit'),
             (r'Escort - Fletcher 0\d',), ('luaGetDistance(unit, Mission.TargetPoint) < 500', 'NavigatorMoveOnPath(Mission.Carrier1, path1)'), (r'Mission\.Event\d = (\d+)',)),
    '6': Map([('Escort - Lexington', 'EACVpath'), ('Escort - Akagi', 'EJCVpath')], None, 0, ('path',), (), ('NavigatorAttackMove(unit, Mission.Lexington, {})', 'NavigatorAttackMove(unit, Mission.Akagi, {})'),
             fleets=(('Escort - (KingGeorge|Hood_1941|Repulse)', 'EABBpath2', 'Escort - (Fuso|Kongo)', 'EJBBpath', 10.28888), 'Escort - Lexington', 'Escort - Akagi')),
    '7': Map(numbered('Escort - LSM%d', 'epath%d', 4), ('end',), 100, ('path',), (r'Escort - Sumner 0\d',), ('NavigatorMoveOnPath(Mission.LSM1, path1)',),
             note='the goal are the hangars on the shore at the end of the way: the landing craft fire rockets, so the last 1500 m may lie near land'),
    '8': Map([('Escort - Iowa', 'ep1'), ('Escort - Yamato', 'ep4')], None, 0, ('path',), (), ('luaGetDistance(Mission.Yamato, Mission.Iowa ) < 3300',),
             fleets=(('Escort - Iowa', 'ep1', 'Escort - Yamato', 'ep4', None), 'Escort - Iowa', 'Escort - Yamato')),
    '10': Map([('Escort_Carrier', 'EscortCarrierPath')], ('end',), 300, ('path',), (r'Escort_(Iowa_01|SpawnPoint 01)',),
              ('AddProximityTrigger(Mission.Carrier[1], "CarrierReachedEndPoint"', 'NavigatorMoveOnPath(Mission.Carrier[1], Mission.Path_Carrier[1]'), (r'luaDelay\(luaKamikaze\w+, (\d+)\)',)),
    '11': Map([('Escort - Fuso', 'Escort - BB Path'), ('Escort - Kongo', 'Escort - BB Path')], ('end',), 450, ('path', 'share 0.85'), (r'Escort - Jap SP',),
              ('"BB1Trigger", "luaQAE11BB1InPos", pathpoints[pathpointsnumber], 450', 'SetShipMaxSpeed(Mission.Keyunits[1], GetShipMaxSpeed(Mission.Keyunits[1])*0.85)',
               'SetShipMaxSpeed(Mission.Keyunits[2], GetShipMaxSpeed(Mission.Keyunits[1])*0.85)')),
    '12': Map(numbered('Escort - US Tanker 0%d', 'Escort - TankerPath0%d', 6), ('end',), 1000, (r'top this\.SpeedOfTanker\s*= ' + N, 'path'), (r'Escort - Fletcher-class 0[45]',),
              ('luaEscort12_TankerReachedEndPoint", luaGetPathPoint(Mission.US_TankerPath[i], "last"), 1000', 'NavigatorMoveOnPath(pShip, Mission.US_TankerPath[i]')),
    '13': Map([('Escort - Lexington', 'Escort - Lexington Path'), ('Escort - Akagi', 'Escort - Akagi Path')], ('end',), 700, ('path', r'share GetShipMaxSpeed\(Mission\.{0}\)\*' + N),
              (r'Escort - (Clemson|Minekaze) 01',), ('"LexiTrg", "luaQAE13ShipsInPos"', '"AkagiTrg", "luaQAE13ShipsInPos"'),
              fleets=(('Escort - (Lexington|Clemson 01)', 'Escort - Lexington Path', 'Escort - (Akagi|Minekaze 01)', 'Escort - Akagi Path', None), 'Escort - Lexington', 'Escort - Akagi')),
    '14': Map([('Escort - IJN_BB 01', None), ('Escort - IJN_BB 02', None)], ('siege',), 0, ('path',), (r'Escort - IJN_CV',),
              ('dist < 5000', 'dist < 3500', 'NavigatorMoveOnPath(Mission.JPBB1, Mission.BBPath1)', 'NavigatorMoveOnPath(Mission.JPBB1, Mission.BBPath2)',
               'Mission.Base2[1] and GetHpPercentage(Mission.Base2[1]) or 0'),
              note='three shipyards one after the other: the way between them (paths 02 and 03, each until the script opens the next siege); the fire on each yard comes on top'),
    '501': Map([('Yorktown-class 01', 'USCVPath'), ('Kaga-class 01', 'IJNCVPath')], ('end',), 0, ('path',), (r'CVEscort_\d+',), ('FindEntity("USCVPath"), PATH_FM_CIRCLE', 'FindEntity("IJNCVPath"), PATH_FM_CIRCLE'),
               fleets=(None, 'Yorktown-class 01', 'Kaga-class 01'), note='carriers against carriers: the way is one length of the round trip, and the squadrons reach the other fleet in 10 minutes'),
    '901': Map([('Yamato', 'Yamato_Path')], ('unit', 'Navpoint_Okinawa'), r'"luaYamatoReachedOkinawa", GetPosition\(Mission\.Okinawa\), ' + N, ('path',),
               (r'Yahagi|Asashimo|Kasumi|Hatsushimo|Suzutsuki|Fuyuzuki|Yukikaze|Hamakaze|Isokaze',), ('NavigatorMoveOnPath(Mission.Yamato, FindEntity("Yamato_Path"))',), (r'SpawnTime = (\d+)',)),
    '903': Map([('Bombers', None), ('BBombers', None), ('BBBombers', None)], ('unit', 'Bomber destination'), 600, (r'plane SquadronSetTravelSpeed\(unit, ' + N,), (r'Japan Spawn1',),
               ('luaGetDistance(Mission.ActiveBomber, Mission.TargetPoint) < 600', 'NavigatorMoveToPos(unit, Mission.TargetPoint)'), (r'MissionTime == (\d+)',)),
    '904': Map([(n + ' Maru', None) for n in ('Tokushima', 'Johore', 'Morai', 'Tatsumo', 'Ryujo', 'Sakura')], ('unit', 'Java_land'), 300, ('top ' + MX % 'unit',), (),
               ('luaGetDistance(Mission.TransportActive, Mission.Escape) < 300', 'abda < 6000', 'abda < -5000'),
               note='no escort rule: the transports sail alone and the warships hold the other fleet 13 km to the east, as in the sold game; the script puts the players spawnpoints beside the transports when the enemy comes near'),
}


# ---- geometry
def ln(p): return sum(math.dist(a, b) for a, b in zip(p, p[1:]))
def along(p, s):
    for a, b in zip(p, p[1:]):
        d = math.dist(a, b)
        if d and s <= d: return a[0] + (b[0] - a[0]) * s / d, a[1] + (b[1] - a[1]) * s / d
        s -= d
    return p[-1]
def until(p, goal, radius):
    """metres along p until the trigger sees the ship; None: it never does"""
    s, total = 0.0, ln(p)
    while s <= total + 25:
        if math.dist(along(p, min(s, total)), goal) <= radius: return min(s, total)
        s += 25
    return None
def pursue(p, v, at, w, gun, t=0.0, end=None):
    """seconds until a ship from `at` that sails w after the ship on p has it within `gun`; None: not before `end`"""
    x, z = at; end = 3600.0 if end is None else end
    while t <= end:
        q = along(p, v * t); d = math.dist(q, (x, z))
        if d <= gun: return t
        s = min(w * 5, d); x += (q[0] - x) / d * s; z += (q[1] - z) / d * s; t += 5
    return None
def meeting(p, v, q, w, gun):
    t = 0.0
    while t < 3600:
        if math.dist(along(p, v * t), along(q, w * t)) <= gun: return t
        t += 5
    return None


# ---- one map as the rules see it
Unit = collections.namedtuple('Unit', 'name kind side x z speed travel gun length hidden made')
class Sea:
    """units {name: Unit}, paths {name: points}, script text, mines, half = (x, z) of the map, land(points) -> [(metres to land, bed)]"""
    def __init__(s, units, paths, script, mines, half, land): s.units, s.paths, s.script, s.mines, s.half, s.land = units, paths, script, mines, half, land


def code(text): return re.sub(r'--\[\[.*?\]\]|--[^\n]*', '', text.replace('\r', ''), flags=re.S)
def number(sea, rx):
    m = re.search(rx, sea.script)
    return float(m[1]) if m else None


def speed_of(m, sea, u):
    """(metres per second, the missing line)"""
    if any(w.startswith('plane') for w in m.speed):
        rx = m.speed[0][6:]; v = number(sea, rx) if rx else u.travel
        return (min(v, u.speed) if v else None), rx
    top, limit = u.speed, math.inf
    for word in m.speed:
        kind, _, rx = word.partition(' ')
        if kind == 'path': limit = u.speed; continue
        v = float(rx) if re.fullmatch(r'[\d.]+', rx) else number(sea, rx.replace('{0}', u.name.split(' - ')[-1]))
        if v is None: return None, rx
        if kind == 'top': top = v
        elif kind == 'limit': limit = v
        elif kind == 'share': top *= v
    return min(top, limit), ''


def judge(n, m, sea):
    """(faults, rows of the table)"""
    bad, rows = [], []; U = sea.units; say = lambda rule, text: bad.append('%s map %s: %s' % (rule, n, text))
    for l in m.lines:
        if l not in sea.script: say('T8', 'the script has no "%s"' % l)
    radius = m.radius if isinstance(m.radius, (int, float)) else number(sea, m.radius)
    if radius is None: say('T8', 'the script has nothing like %s: nobody looks whether the ship has arrived' % m.radius); radius = 500
    named = [s for s, _ in m.ships]
    for s in dict.fromkeys(named):
        if s not in U: say('T9', 'no %s in the scene' % s)
        elif not U[s].made: say('T9', 'the mode does not make %s (its box or its flag)' % s)
    for _, p in m.ships:
        if p and p not in sea.paths: say('T9', 'no path %s in the scene' % p)
    if any(b.startswith('T9') for b in bad): return bad, rows
    for name in sorted(set(re.findall(r'(?:FindEntity|luaFindHidden)\("([^"]+)"\)', sea.script))):
        for u in U.values():
            if u.name.split('/')[-1].strip() == name and not u.made and (u.kind.endswith('Gen') or u.kind == 'SpawnPoint'): say('T9', 'the script asks for %s, the mode does not make it (its box or its flag)' % u.name)
    for name in sorted(set(re.findall(r'(?:FindEntity|luaFindHidden)\("([^"\n]*\bLook ?(?:From|To|At)\b[^"\n]*)"', sea.script, re.I))):
        u = U.get(name); d = min((math.dist((u.x, u.z), (q.x, q.z)) for q in U.values() if u and q.made and q.kind.endswith('Gen') and q.speed), default=math.inf)
        if d > CAMERA: say('T10', 'the camera point %s %s' % (name, 'stands %.1f km from the nearest ship' % (d / 1000) if u else 'is not in the scene'))
    for name in sorted(set(re.findall(r'(?:FindEntity|luaFindHidden)\("([^"]+)"\)', sea.script)) & set(sea.paths)):
        out = [p for p in sea.paths[name] if abs(p[0]) > sea.half[0] - 100 or abs(p[1]) > sea.half[1] - 100]
        if out: say('T3', 'path %s leaves the map at %.0f, %.0f' % (name, *out[0]))
    goal = None
    if m.goal and m.goal[0] == 'script': goal = tuple(number(sea, r'TargetPoint\.%s = (-?[\d.]+)' % a) for a in 'xz')
    elif m.goal and m.goal[0] == 'unit': goal = (U[m.goal[1]].x, U[m.goal[1]].z) if m.goal[1] in U else (None, None)
    if goal and None in goal: say('T8', 'no goal %s' % (m.goal,)); return bad, rows
    home = {}                                                 # ship -> (way, metres per second, seconds)
    for s, pn in m.ships:
        u = U[s]; v, missing = speed_of(m, sea, u)
        if not v: say('T8', 'the speed of %s: no %s' % (s, missing or 'class')); continue
        if n == '11' and s.endswith('Kongo'): v = min(U['Escort - Fuso'].speed * 0.85 * 0.85, u.speed)       # her top is 0.85 of the already lowered top of Fuso
        if m.goal and m.goal[0] == 'siege': way = siege(sea, u, say)
        else: way = [(u.x, u.z)] + (sea.paths[pn] if pn else [goal])
        if way is None: continue
        end = goal or way[-1]; got = until(way, end, radius) if m.goal and m.goal[0] != 'siege' else ln(way)
        if got is None:
            say('T3', '%s comes no nearer than %.0f m to its goal, the trigger wants %.0f' % (s, min(math.dist(along(way, d), end) for d in range(0, int(ln(way)) + 25, 25)), radius)); got = ln(way)
        plane = any(w.startswith('plane') for w in m.speed)
        old = home.get(s); home[s] = max(old, (way, v, got / v), key=lambda h: h[2]) if old else (way, v, got / v)
        if m.goal and not SHORT <= (got / v) / 60 <= LONG:
            say('T1', '%s sails %.1f km at %.1f m/s: %.1f minutes, wanted %g to %g' % (s, got / 1000, v, (got / v) / 60, SHORT, LONG))
        if n == '11' and got / u.speed / 60 < SHORT: say('T1', '%s with many players (no 0.85 in the script) is home after %.1f minutes' % (s, got / u.speed / 60))
        rows.append([n, s, v, got / 1000, got / v / 60, 'T1' if m.goal else 'T6', None, None])
        for x, z in way + ([goal] if goal else []):
            if abs(x) > sea.half[0] - 100 or abs(z) > sea.half[1] - 100: say('T3', '%s: %.0f, %.0f is outside the map' % (s, x, z)); break
        if plane: continue
        pts = [along(way, d) for d in range(0, int(max(got - (1500 if n == '7' else 0), 1)), 50)]; free = sea.land(pts); need = 0.045 * u.length + 0.5
        worst = min(range(len(pts)), key=lambda i: free[i][0]); deep = max(range(len(pts)), key=lambda i: free[i][1])
        rows[-1][6:] = free[worst][0], min((math.dist(q, a) for q in sea.mines for a in pts), default=None)
        if free[worst][0] < LAND: say('T2', '%s passes %.0f m from land at %.0f, %.0f' % ((s, free[worst][0]) + pts[worst]))
        if free[deep][1] > -need: say('T2', '%s finds %.1f m of water at %.0f, %.0f and draws %.1f' % (s, -free[deep][1], *pts[deep], need))
        for q in sea.mines:
            d = min(math.dist(q, a) for a in pts)
            if d < MINE: say('T2', '%s passes %.0f m from the mine at %.0f, %.0f' % (s, d, *q)); break
    if not home: return bad, rows
    # ---- who stands around them
    keys = [U[s] for s in home]
    for rx in m.escorts:
        with_ = [u for u in U.values() if re.fullmatch(rx, u.name.split('/')[-1]) and u.side == keys[0].side or m.fleets and re.fullmatch(rx, u.name.split('/')[-1])]
        if not with_: say('T4', 'no unit like %s' % rx)
        for u in with_:
            d = min(math.dist((u.x, u.z), (k.x, k.z)) for k in keys if k.side == u.side)
            if d > NEAR: say('T4', '%s starts %.1f km from the ship it protects' % (u.name, d / 1000))
            if not u.made: say('T9', 'the mode does not make %s' % u.name)
    if m.fleets:
        lead, *key = m.fleets
        if lead:
            a, pa, b, pb, v = lead; A, B = ([u for u in U.values() if re.fullmatch(r, u.name)] for r in (a, b)); times = []
            for x in A:
                for y in B:
                    vx, vy = v or x.speed, v or y.speed
                    if n == '13': vx, vy = home[key[0]][1], home[key[1]][1]
                    t = meeting([(x.x, x.z)] + sea.paths[pa], vx, [(y.x, y.z)] + sea.paths[pb], vy, max(x.gun, y.gun)); times.append((9e9 if t is None else t, x.name, y.name))
            t = min(times)
        else:
            a, b = (U[k] for k in key); t = min((pursue(home[y.name][0], home[y.name][1], (x.x, x.z), PLANE, 500.0) or 9e9, x.name, y.name + ' (squadrons)') for x, y in ((a, b), (b, a)))
        rows.append((n, 'first contact', t[0]))
        if not 60 <= t[0] <= 600: say('T6', 'the fleets meet after %s (%s, %s), wanted 1 to 10 minutes' % ('%.1f minutes' % (t[0] / 60) if t[0] < 9e8 else 'an hour or never', *t[1:]))
        if lead:
            for k in key:
                u = U[k]; way, v2, _ = home[k]
                foes = [f for f in U.values() if f.side not in (u.side, 'Neutral') and f.made and f.gun and f.speed and f.kind != 'SpawnPoint']
                got = [t for f in foes for t in [pursue(way, v2, (f.x, f.z), f.speed, f.gun, 0, 1200)] if t is not None]
                if not got: say('T6', 'no enemy ship reaches %s in 20 minutes' % k)
        return bad, rows
    first = None; short = min(h[2] for h in home.values())
    for f in U.values():
        if f.side in (keys[0].side, 'Neutral') or not f.made: continue
        spawn = f.kind == 'SpawnPoint'; late = m.later.get(f.name, 0)
        if not spawn and (not f.gun or f.hidden and f.name not in m.later): continue
        for s, (way, v, secs) in home.items():
            if spawn and math.dist((f.x, f.z), way[0]) < SPAWN: say('T5', 'the enemy enters at %s, %.1f km from %s' % (f.name, math.dist((f.x, f.z), way[0]) / 1000, s)); break
            t = pursue(way, v, (f.x, f.z), PLANE if spawn else f.speed, 500.0 if spawn else f.gun, late, secs)
            if t is not None and t - late < 30 and not spawn: say('T5', '%s has %s under its guns after %.0f s' % (f.name, s, t - late)); break
            if t is not None and (first is None or t < first[0]): first = (t, f.name)
    if first is None or first[0] > short * 2 / 3: say('T5', 'the first attacker comes after %s, the ship is home after %.1f minutes' % ('%.1f minutes' % (first[0] / 60) if first else 'the end', short / 60))
    if first: rows.append((n, 'first contact', first[0], first[1]))
    for rx in m.waves:
        got = [float(x) for x in re.findall(rx, sea.script)]
        if not got: say('T8', 'no clock like %s in the script' % rx)
        elif max(got) >= short: say('T7', 'a wave comes after %.0f s, the ship is home after %.0f' % (max(got), short))
    return bad, rows


def siege(sea, u, say):
    """map 14: the way of a battleship between its three targets, as luaE14CheckBases orders it"""
    base = [next((b for b in sea.units.values() if b.name == 'CB%d_SY' % k), None) for k in (7, 4, 3)]
    if None in base: say('T9', 'a shipyard is missing'); return None
    at = (u.x, u.z)
    if math.dist(at, (base[0].x, base[0].z)) >= 5000: say('T3', '%s stands %.1f km from the first shipyard: its script orders it nowhere before a ship is within 5 km' % (u.name, math.dist(at, (base[0].x, base[0].z)) / 1000))
    way = [at]
    for path, b in (('Escort - IJNPath 02', base[1]), ('Escort - IJNPath 03', base[2])):
        p = sea.paths.get(path)
        if not p: say('T9', 'no path %s' % path); return None
        i = min(range(len(p)), key=lambda i: math.dist(p[i], way[-1])); leg = [way[-1]] + p[i:]; d = until(leg, (b.x, b.z), 3500.0)
        if d is None: say('T3', '%s ends %.1f km from %s, the siege wants 3.5' % (path, math.dist(p[-1], (b.x, b.z)) / 1000, b.name)); return None
        s = 0
        for a, q in zip(leg, leg[1:]):
            s += math.dist(a, q)
            if s >= d: break
            way.append(q)
        way.append(along(leg, d))
    return way


# ---- the data
class Data:
    def __init__(s, dirs):
        s.dirs = dirs; os.environ['BSP_GAME'] = dirs[-1]
        import mklib as mk
        from pathlib import Path
        mk.GAME = Path(dirs[-1]); mk.STAGE = next((Path(d).parent for d in dirs[:-1] if Path(d).name == 'overlay'), None); s.mk = mk; s.classes = mk.Classes(); s.travel = {}
        auto = [p for d in reversed(dirs) for a in [s.find('scripts/datatables/autoload', (d,))] if a for p in (os.path.join(a, f) for f in sorted(os.listdir(a), key=lambda f: (f.lower() != 'vehicleclasses.lua', f.lower())))]
        for p in auto:                                        # the last file that writes a speed wins, as in the game
            if not p.lower().endswith('.lua'): continue
            t = open(p, encoding='latin-1').read(); cur = None
            if p.lower().endswith('vehicleclasses.lua'):
                for l in t.split('\n'):
                    a = re.match(r'\s*VehicleClass\[(\d+)\]\s*=', l); cur = int(a[1]) if a else cur
                    b = re.match(r'\s*(?:VehicleClass\[\d+\])?\["(MaxSpeed|MaxSpd|TravelSpeed)"\]\s*=\s*(KTS\()?([\d.]+)', l)
                    if b and cur is not None: s.travel.setdefault(cur, {})[b[1]] = float(b[3]) * (KNOT if b[2] else 1)
            for i, k, v in re.findall(r'^\s*[A-Z]\((\d+), "(MaxSpeed|MaxSpd|TravelSpeed)", ([\d.]+)\)', t, re.M): s.travel.setdefault(int(i), {})[k] = float(v)
    def find(s, rel, dirs=None):
        for d in dirs or s.dirs:
            for part in rel.split('/'):
                hit = [f for f in (os.listdir(d) if os.path.isdir(d) else []) if f.lower() == part.lower()]
                if not hit: d = None; break
                d = os.path.join(d, hit[0])
            if d: return d
        return None
    def sea(s, n, scene=None, script=None):
        mk = s.mk; rel = MULTI % n; p = s.find(rel)
        if not p: return None
        text = scene if scene is not None else open(p, 'rb').read().decode('latin-1'); sc = mk.parse_scene(p, text); units, boxes, _, border = mode_boxes.parse(text)
        made = {mode_boxes.key(u) for u in mode_boxes.made(units, boxes['Escort'], 'Escort')}; U, P, mines = {}, {}, []
        m = re.search(r'StageScriptEscort = S "([^"]+)"', text); path = s.find('scripts/missions/' + re.sub(r'[\\/]+', '/', m[1]).removesuffix('.lua') + '.lua')
        script = script if script is not None else open(path, 'rb').read().decode('latin-1')
        for e in sc['ents']:
            if e.world is None: continue
            top, k = e, []
            while top is not None: k.append(top.name); top = sc['ents'][top.parent] if top.parent is not None else None
            name = '/'.join(reversed(k))
            if e.kind == 'Path': P.setdefault(e.name, mk.path_world(e)); continue
            if 'Mine' in e.kind: mines.append(e.pos)
            if e.kind in ('Landscape', 'Cloud'): continue
            word = mk.val(e, 'Type') or mk.val(e, 'ShipType'); i = word and (s.classes.id_of('ShipClasses', word) or s.classes.id_of('PlaneClasses', word)); c = s.classes.get(i) or {}; v = s.travel.get(i or -1, {})
            if e.kind != 'SpawnPoint' and '/' in name: continue
            U.setdefault(name, Unit(name, e.kind, mk.side_of(e), *e.pos, v.get('MaxSpeed', v.get('MaxSpd', 0.0)), v.get('TravelSpeed', 0.0), 0 if e.kind == 'PlaneSquadronGen' else c.get('gun') or 0,
                                    c.get('length') or 100.0, bool(mk.val(e, 'Hidden')), name in made))
        world = mk.World.from_scene(sc)
        def land(pts):
            h = world.height(np.array([a for a, _ in pts]), np.array([b for _, b in pts])); return [(world.land_distance(x, z, limit=1500)[0], float(b)) for (x, z), b in zip(pts, h)]
        return Sea(U, P, code(script), mines, (border[0] / 2, border[1] / 2), land)


def report(dirs, only, table):
    data = Data(dirs); bad = []; seen = 0; rows = []
    for n, m in MAPS.items():
        if only and n not in only: continue
        sea = data.sea(n)
        if sea is None: bad.append('T9 map %s: no scene' % n); continue
        seen += 1; b, r = judge(n, m, sea); bad += b; rows += r
    if table:
        for r in rows: print('  %-4s %-26s %s' % (r[0], r[1], '%5.2f m/s  %5.1f km  %5.1f min  %s  %s' % (*r[2:6], 'in the air' if r[6] is None else 'land %s m, mines %s' % ('>= 1500' if r[6] >= 1500 else '%.0f' % r[6], 'none' if r[7] is None else '%.0f m' % r[7])) if len(r) == 8 else '%.1f min  %s' % (r[2] / 60, r[3] if len(r) > 3 else '')))
    return seen, bad, data


# ---- plants
def small(**over):
    """a sea of its own: a transport on a way of 9 km, a destroyer beside it, a cruiser and a spawnpoint of the enemy, an island north of the way"""
    o = dict(ship=(0, 0), top='10.0', way=[(500, 0), (9000, 0)], goal=(9000, 0), radius=400, escort=(0, 600), foe=(9000, 9000), spawn=(4000, 7000), island=(4500, 1500), bed=-50.0, mines=[], half=12000, wave=120, made=True, foemade=True, camera=(300, 300), foes=9000, extra=''); o.update(over)
    U = {u.name: u for u in (Unit('Ship', 'DestroyerGen', 'Allied', *o['ship'], 9.0, 0, 0, 150.0, False, o['made']), Unit('Escort 01', 'DestroyerGen', 'Allied', *o['escort'], 18.0, 0, 5000, 110.0, False, True),
                             Unit('Foe', 'DestroyerGen', 'Japanese', *o['foe'], 15.0, 0, 5000, 200.0, False, o['foemade']), Unit('Spawn', 'SpawnPoint', 'Japanese', *o['spawn'], 0, 0, 0, 100.0, False, True), Unit('LookFrom 01', 'NavPoint', 'Neutral', *o['camera'], 0, 0, 0, 100.0, False, True))}
    script = 'SetShipMaxSpeed(unit, %s)\nTargetPoint.x = %s\nTargetPoint.z = %s\nif dist < 400 then\nEvent1 = %s\nFindEntity("Foe")\nFindEntity("LookFrom 01")\nFindEntity("Foes")\n' % (o['top'], *o['goal'], o['wave']) if not o['extra'] else o['extra']
    ix, iz = o['island']
    return Sea(U, {'Way': o['way'], 'Foes': [(0, 5000), (0, o['foes'])]}, script, o['mines'], (o['half'], o['half']), lambda pts: [(max(0.0, math.dist(p, (ix, iz)) - 1000), o['bed']) for p in pts])
SMALL = Map([('Ship', 'Way')], ('script',), 400, ('top ' + MX % 'unit', 'path'), (r'Escort 01',), ('dist < 400',), (r'Event1 = (\d+)',))
DUEL = Map([('Ship', 'Way'), ('Foe', 'Back')], None, 0, ('path',), fleets=(('Ship', 'Way', 'Foe', 'Back', None), 'Ship', 'Foe'))
PLANTS = {'70 km from the goal (map 1)': ('T1', dict(way=[(-60000, 0), (9000, 0)], half=80000)), 'a way of 3 km': ('T1', dict(way=[(1500, 0), (3000, 0)], goal=(3000, 0))),
          'a slower ship': ('T1', dict(top='5.0')), 'over the island': ('T2', dict(island=(4500, 500))), 'shallow water': ('T2', dict(bed=-3.0)), 'a mine in the way': ('T2', dict(mines=[(5000, 100)])),
          'the way ends short of the goal': ('T3', dict(goal=(9000, 900))), 'the goal outside the map': ('T3', dict(half=8000)), "the enemy's path leaves the map (map 901)": ('T3', dict(foes=27000)), 'the escort left behind': ('T4', dict(escort=(0, -70000))),
          'an enemy alongside': ('T5', dict(foe=(1000, 1000))), 'an enemy spawnpoint alongside': ('T5', dict(spawn=(500, 1500))), 'the enemy an hour away': ('T5', dict(foe=(9000, 90000), spawn=(4000, 90000))),
          'the wave after the end': ('T7', dict(wave=3000)), 'another trigger in the script': ('T8', dict(extra='SetShipMaxSpeed(unit, 9)\nTargetPoint.x = 9000\nTargetPoint.z = 0\nif dist < 100 then\nEvent1 = 9\n')),
          'the box leaves the ship out': ('T9', dict(made=False)), 'the camera looks at an empty sea': ('T10', dict(camera=(9000, -9000))), 'the box leaves an attacker out': ('T9', dict(foemade=False))}
def selftest():
    bad, _ = judge('x', SMALL, small())
    if bad: print('FAIL selftest: the good map was refused: %s' % bad); return 1
    missed = []
    for name, (rule, over) in PLANTS.items():
        got = [b for b in judge('x', SMALL, small(**over))[0] if b.startswith(rule)]
        if not got: missed.append(name)
    def duel(foe, back): s = small(foe=foe); s.paths['Back'] = back; s.units['Ship'] = s.units['Ship']._replace(gun=5000); return judge('x', DUEL, s)[0]
    if duel((9000, 5000), [(0, 5000)]): print('FAIL selftest: good fleets were refused: %s' % duel((9000, 5000), [(0, 5000)])); return 1
    for name, foe, back in (('fleets 60 km apart (map 8)', (9000, 60000), [(9000, 70000)]), ('fleets in range at the start', (3000, 1000), [(0, 1000)])):
        if not any(b.startswith('T6') for b in duel(foe, back)): missed.append(name)
    for name in missed: print('FAIL selftest: plant not caught: ' + name)
    if missed: return 1
    print('escort_leg selftest: the good map and the good fleets pass, %d plants caught' % (len(PLANTS) + 2)); return 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if '--selftest' in a: sys.exit(selftest())
    only = a[a.index('--only') + 1].split(',') if '--only' in a else None
    dirs = [x for i, x in enumerate(a) if not x.startswith('--') and (not i or a[i - 1] != '--only')]
    if not dirs: print(__doc__); sys.exit(2)
    seen, bad, data = report(dirs, only, '--table' in a)
    for b in bad: print('FAIL ' + b)
    print('escort_leg: %d Escort maps, %s' % (seen, '%d faults' % len(bad) if bad else 'each a battle of %g to %g minutes, the way free, the goal in reach, escorts near, attackers in time' % (SHORT, LONG)))
    sys.exit(1 if bad or not seen else 0)
