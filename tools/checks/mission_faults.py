r"""mission_faults.py - faults that leave a mission standing still: read from the script text of every mission the player can start (24.12, task f6).
A Lua error in the game ends only the function it is in: a think stops at the same line every time, a one-shot step (movie end, trigger, dialogue) is lost.
  python -B tools/checks/mission_faults.py OVERLAY .. GAME [--selftest] [--all]     the first folder wins; --all prints the KNOWN places, too
F1 callback   a dialogue / listener / timer names a function that is nowhere          F6 lost_end   the only end "lost" of the mission is never called
F2 nil_list   luaGet..Around.. gives nil when it finds nothing: used without a test   F7 shadow     a local hides a function that is then called
F3 pairs_arg  pairs(arg) also gives the count n                                       F8 nil_order  "X.field or X == nil": the test comes too late
F4 not_equal  "not a == b" is "(not a) == b": one answer only                            F9 wrong_end  a "lost" function ends the mission as won, or the other way
F5 no_name    a call of, or a unit argument with, a name that is nowhere set
F10 lost_part  ["entity"] = A, B in the table of a listener: B stands under number 1, where nobody looks, so its units are not listened to
F11 undefined  a name that nothing sets is used as a value (an argument, a field, a comparison): it is nil and Lua says nothing. The names the game has
               when a mission begins are those of a real flight: mission_globals/globals.tsv, made again with mission_globals/globals_list.py
KNOWN = looked at and left, each with the reason; an entry that finds nothing any more is a fault, too. Exit 0 ok, 1 fault."""
import collections, os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path[:0] = [HERE, os.path.join(os.path.dirname(HERE), 'missionkit')]
import class_refs as R, lua_tree as T, mk_mock

M = 'scripts/missions/'
LIST = os.path.join(HERE, 'mission_globals', 'globals.tsv')
AROUND = {'luaGetShipsAround', 'luaGetShipsAroundCoordinate', 'luaGetPlanesAround', 'luaGetPlanesAroundCoordinate'}
LISTS = {'pairs', 'ipairs', 'table.getn', 'table.insert', 'table.remove', 'next', 'unpack', 'luaRemoveDeadsFromTable'}
STD = set('assert error getfenv getmetatable ipairs loadstring next pairs pcall print rawequal rawget rawset select setfenv setmetatable tonumber tostring type unpack xpcall _G string table math os io debug dofile'.split())
# registered in the exe, not in the lists of mk_mock.natives()
EXE = {'DoFile', 'AddAirBasePlanes', 'AddPowerup', 'AddUntouchableUnit', 'SetSimplifiedReconMultiplier', 'SetTimeCompression', 'GetTimeCompression'}      # the last two: own/script/time_compression.cpp
CALLBACK = {'SetThink': 1, 'CreateScript': 0, 'Blackout': 1, 'AddProximityTrigger': 2, 'SetSkipMovie': 0, 'Countdown': 3}
LATER = {'LobbySettings': 'made in a multiplayer session', 'MultiScore': 'made in a multiplayer session', 'recon': 'made by the game each step'}
LOST = re.compile(r'(luaMissionFailed|luaMissionFailedNew)$')
IDLE_DLG = 'the dialogue it is in is never started'
KNOWN = {('F1', f, n): IDLE_DLG for f, ns in (('cotp-ijn/prcpijn/prcpjm02.lua', ('luaJM2BombCamHint', 'luaJM2DelayedBuffaloDlg')), ('cotp-ijn/prcpijn/prcpjm08.lua', ('luaJM8SMHint', 'luaJM8RocketHint')),
    ('cotp-ijn/prcpijn/prcpjm13.lua', ('luaJM13Atvezeto1A',)), ('cotp-usn/prcpus/prcp_01_eastern.lua', ('luaUS01TargetHint', 'luaUS01CargoesCompleted', 'luaUS01RyujoComplete'))) for n in ns}
KNOWN.update({
    # the condition never holds and the mission has been balanced with it: a change makes it harder or easier, for the owner to decide
    ('F4', 'chg/chg_1_monster.lua', 'luaSCMonstreCheckWaves'): 'balance: the last wave would wait for the one before it',
    ('F4', 'chg/chg_8_periscope.lua', 'luaPeriscopesCheckDestroyers'): 'the nearest destroyer is sent anew each time, not only when none is out',
    ('F4', 'cotp-ijn/prcpijn/jm05.lua', 'luaJM5AddObjP2'): 'always true: the main building is always a target of the objective',
    ('F4', 'cotp-ijn/prcpijn/prcpjm12.lua', 'CleanUpPlanes'): 'balance: on easy and normal the enemy planes stay',
    ('F4', 'cotp-usn/def_aleutians.lua', 'luaCheckObjectives'): 'balance: the captured airfield would send bombers, too (and names a unit that is not there)',
    ('F4', 'cotp-usn/prcpus/prcp_11_patrol.lua', 'luaUSN11Init'): 'balance: the freighters would hold their fire on easy and normal',
    ('F4', 'ijn/ijn_24_def_gaud.lua', 'luaInit'): 'balance: the cruisers would start with more damage',
    ('F4', 'multi/classic923.lua', 'luaInit'): 'balance: ships would avoid torpedoes', ('F4', 'multi/classic926.lua', 'luaInit'): 'balance: ships would avoid torpedoes',
    ('F4', 'multi/competitive11.lua', 'luaQAC11SetTarget'): 'balance: the attack height of the bombers',
    ('F4', 'multi/escort01.lua', 'luaStartKeyUnits'): 'the destroyers have the same orders from the lines that make them',
    ('F4', 'multi/escort04.lua', 'luaSetBomberTarget'): 'balance: the bombers would be sent at the carrier again (sold script)',
    ('F2', 'ijn/esmp/04_solomon_sea.lua', 'luaWashingtonSpawned: ships'): 'no Japanese ship at all: the mission is already lost',
    ('F2', 'ijn/esmp/05_philippine_sea.lua', 'luaInitMission: ijnships'): 'the first second of the mission: the fleet of the scene is there',
    ('F2', 'multi/classic950.lua', 'luaCheckForSpawn: usShips'): 'called when the ship has just come in', ('F2', 'multi/classic950.lua', 'luaCheckForSpawn: japShips'): 'called when the ship has just come in',
    ('F2', 'multi/competitive12.lua', 'luaC12CheckSpawnPoints: _dummy'): 'the type is tested in the line before',
    ('F5', 'ijn/ijn_28_prelude.lua', 'pathDir (NavigatorMoveOnPath)'): 'the direction may be left out',
    ('F6', 'traininggrounds/grounds.lua', 'luaMissionFailed'): 'a training ground is not lost',
})
NO_ID = 'AddProximityTrigger takes nothing for the name of its trigger: nobody removes it by name'
KNOWN.update({('F11', f, n + ' table.insert()'): why for f, why, ns in (
    ('multi/siege03.lua', NO_ID, 'ShipA1Watch ShipA2Watch ShipA3Watch ShipB1Watch ShipB2Watch ShipB3Watch'), ('multi/siege07.lua', NO_ID, 'LSM1 LSM2 LSM3'), ('multi/siege10.lua', NO_ID, 'TT1Watch TT2Watch TT3Watch TT4Watch'),
    ('multi/siege08.lua', NO_ID, ' '.join(['USTrigger%d' % i for i in range(1, 9)] + ['JapTrigger%d' % i for i in range(1, 8)])), ('multi/siege11.lua', NO_ID, 'TT1Watch TT2Watch TT3Watch'),
    ('traininggrounds/ijn_airtraining.lua', 'the list of events is read nowhere', 'luaStrikePlanesEvent luaIslandCaptureEvent luaAirStrikeEvent luaStuntsEvent luaParachutesEvent'),
    ('cotp-usn/prcpus/prcp_14_okinawa.lua', 'the list is read nowhere: every wave comes from the first place', 'spawncoord2 spawncoord3')) for n in ns.split()})
KNOWN.update({('F11', *k): why for k, why in {
    ('cotp-ijn/prcpijn/jm05.lua', 'mod ='): 'the minute is forgotten and read again at the next step: the player is reminded each minute, as he should be',
    ('cotp-usn/prcpus/usn_09_leyte.lua', 'minValue [""]'): 'an empty filter of a listener: every hit counts', ('cotp-usn/prcpus/usn_09_leyte.lua', 'maxValue [""]'): 'an empty filter of a listener: every hit counts',
    ('ijn/esmp/02_mi.lua', 'luaAFManager luaDelay()'): 'luaDelay does nothing with nothing; the airfields are watched in luaCheckObjectives',
    ('traininggrounds/ijn_airtraining.lua', 'luaCheckAirTargets luaDelay()'): 'luaDelay does nothing with nothing; the targets are watched elsewhere', ('traininggrounds/usn_airtraining.lua', 'luaCheckAirTargets luaDelay()'): 'luaDelay does nothing with nothing; the targets are watched elsewhere',
    ('ijn/ijn_28_prelude.lua', 'pathDir NavigatorMoveOnPath()'): 'the direction may be left out', ('multi/competitive08.lua', 'endplane luaMissionCompletedNew()'): 'the end without a unit to look at',
    ('multi/escort12.lua', 'msg luaMessageHandler()'): 'a step without a message: the handler returns', ('multi/escort12.lua', 'this luaMessageHandler()'): 'a step without a message: the handler returns',
    ('multi/islandcapture11.lua', 'index table.remove()'): 'only the number of ships is used, and that is right', ('multi/islandcapture13.lua', 'index table.remove()'): 'only the number of ships is used, and that is right',
    ('multi/siege08.lua', 'JAPAN luaQAS8SpawnUnit()'): 'the nation of the Japanese side: NATION below', ('multi/siege13.lua', 'JAPAN ["Race"]'): 'a list that is used for the Japanese side: NATION below',
    ('multi/classic950.lua', 'Japan ["Race"]'): 'the branch of the Japanese side: NATION below', ('multi/escort06.lua', 'Japan ["Race"]'): 'the branch of the Japanese side: NATION below'}.items()})


def nodes(t): return (x for x in T.walk(t) if isinstance(x, tuple) and x and isinstance(x[0], str))
def key(e):
    """the written form of a name, a field, a call without computed parts; else None"""
    k = e[0]
    if k == 'name': return e[2]
    if k == 'paren': return key(e[2])
    if k == 'index':
        a, b = key(e[2]), e[3]
        if a is None: return None
        if b[0] == 'str': return a + '.' + b[2]
        b = b[2] if b[0] == 'num' else key(b)
        return a + '[' + b + ']' if b else None
    if k == 'invoke' and e[4] is None:
        a, b = key(e[2]), [x[2] if x[0] in ('num', 'str') else key(x) for x in e[3]]
        return a + '(' + ','.join(b) + ')' if a and None not in b else None
    return None


def true_of(c):
    """what is surely not nil when the condition holds"""
    k = c[0]
    if k == 'paren': return true_of(c[2])
    if k == 'un': return false_of(c[3]) if c[2] == 'not' else set()
    if k == 'bin':
        if c[2] == 'and': return true_of(c[3]) | true_of(c[4])
        if c[2] == 'or': return true_of(c[3]) & true_of(c[4])
        return {key(c[3])} if (c[2] == '~=') == (c[4][0] == 'nil') and c[2] in ('~=', '==') else set()
    x = key(c); out = {x}
    if k == 'index': out.add(key(c[2]))
    if k == 'invoke' and x and x.startswith('next('): out.add(x[5:-1])
    return out - {None}
def false_of(c):
    k = c[0]
    if k == 'paren': return false_of(c[2])
    if k == 'un': return true_of(c[3]) if c[2] == 'not' else set()
    if k == 'bin':
        if c[2] == 'or': return false_of(c[3]) | false_of(c[4])
        if c[2] == 'and': return false_of(c[3]) & false_of(c[4])
        return {key(c[3])} if c[2] == '==' and c[4][0] == 'nil' else set()
    return set()


class Flow:
    """F2: follows the results of AROUND through a function"""
    def __init__(self): self.out, self.fn = [], '-'
    def ex(self, e, m):
        k = e[0]
        if k == 'index':
            if key(e[2]) in m or e[2][0] == 'invoke' and key(e[2][2]) in AROUND: self.out.append((e[1], self.fn, key(e[2]) or key(e[2][2])))
            self.ex(e[2], m); self.ex(e[3], m)
        elif k == 'invoke':
            self.ex(e[2], m)
            for i, a in enumerate(e[3]):
                if i == 0 and key(e[2]) in LISTS and (key(a) in m or a[0] == 'invoke' and key(a[2]) in AROUND): self.out.append((e[1], self.fn, key(a) or key(a[2])))
                self.ex(a, m)
        elif k == 'fn': self.block(e[4], set())
        elif k == 'bin': self.ex(e[3], m); self.ex(e[4], m - true_of(e[3]) if e[2] == 'and' else m - false_of(e[3]) if e[2] == 'or' else m)
        elif k == 'un': self.ex(e[3], m)
        elif k == 'table':
            for a, b in e[2]:
                if a: self.ex(a, m)
                self.ex(b, m)
        elif k == 'paren': self.ex(e[2], m)
    def block(self, b, m):
        m = set(m)
        for s in b:
            k = s[0]
            if k in ('local', 'set'):
                for e in s[3]: self.ex(e, m)
                was = set(m)
                for i, t in enumerate(('name', s[1], n) for n in s[2]) if k == 'local' else enumerate(s[2]):
                    if t[0] == 'index': self.ex(t, m - {key(t)})
                    x = key(t); e = s[3][i] if i < len(s[3]) else None
                    if x: m = {y for y in m if y != x and not y.startswith((x + '.', x + '['))}
                    if x and e and (e[0] == 'invoke' and key(e[2]) in AROUND or key(e) in was): m.add(x)
            elif k == 'call': self.ex(s[2], m)
            elif k == 'do': m = self.block(s[2], m)
            elif k == 'while': self.ex(s[2], m); self.block(s[3], m - true_of(s[2]))
            elif k == 'repeat': m = self.block(s[2], m); self.ex(s[3], m)
            elif k == 'if':
                cur, ends = m, []
                for c, bb in s[2]:
                    self.ex(c, cur); o = self.block(bb, cur - true_of(c)); cur = cur - false_of(c)
                    if not (bb and bb[-1][0] in ('return', 'break')): ends.append(o)
                o = self.block(s[3], cur) if s[3] is not None else cur
                if not (s[3] and s[3][-1][0] in ('return', 'break')): ends.append(o)
                m = set().union(*ends)
            elif k in ('for', 'forin'):
                for e in s[3]: self.ex(e, m)
                self.block(s[4], m - set([s[2]] if k == 'for' else s[2]))
            elif k in ('function', 'localfunction'):
                was, self.fn = self.fn, s[2] if k == 'localfunction' else key(s[2]) or '-'; self.block(s[3][4], set()); self.fn = was
            elif k == 'return':
                for e in s[2]: self.ex(e, m)
        return m


def true_names(c):
    """the names that are not nil where the condition holds"""
    if c[0] == 'paren': return true_names(c[2])
    if c[0] == 'bin' and c[2] == 'and': return true_names(c[3]) + true_names(c[4])
    if c[0] == 'bin' and c[2] == '~=' and c[4][0] == 'nil': c = c[3]
    return [c[2]] if c[0] == 'name' else []


class Names:
    """the globals a script writes and reads; reads = [(name, line, 'called' | the called function it is an argument of)];
    values = [(name, line, where)]: read as a value; a name that is only tested ("if X", "X and ..", "X == nil") is none"""
    def __init__(self, tree): self.sets, self.reads, self.values, self.tested = set(), [], [], (); self.block(tree, frozenset())
    def block(self, b, sc):
        for s in b:
            k = s[0]
            if k in ('local', 'set'):
                for e in s[3]: self.ex(e, sc, at='=')
                if k == 'local': sc = sc | set(s[2])
                else:
                    for e in s[2]:
                        if e[0] != 'name': self.ex(e, sc)
                        elif e[2] not in sc: self.sets.add(e[2])
            elif k in ('call', 'while', 'if', 'return', 'repeat', 'do'):
                if k == 'if':
                    for c, bb in s[2]:
                        was = self.tested; self.ex(c, sc); self.tested = was + tuple(true_names(c)); self.block(bb, sc); self.tested = was
                    if s[3]: self.block(s[3], sc)
                elif k == 'return':
                    for e in s[2]: self.ex(e, sc, at='return')
                elif k == 'while': self.ex(s[2], sc); self.block(s[3], sc)
                elif k == 'repeat': self.block(s[2], sc); self.ex(s[3], sc)
                elif k == 'do': self.block(s[2], sc)
                else: self.ex(s[2], sc)
            elif k in ('for', 'forin'):
                for e in s[3]: self.ex(e, sc, at='for')
                self.block(s[4], sc | set([s[2]] if k == 'for' else s[2]))
            elif k == 'function':
                if s[2][0] == 'name' and s[2][2] not in sc: self.sets.add(s[2][2])
                self.ex(s[3], sc)
            elif k == 'localfunction': sc = sc | {s[2]}; self.ex(s[3], sc)
    def ex(self, e, sc, how='', at=''):
        k = e[0]
        if k == 'name':
            if e[2] not in sc and how: self.reads.append((e[2], e[1], how))
            if e[2] not in sc and at and e[2] not in self.tested: self.values.append((e[2], e[1], at))
        elif k == 'index': self.ex(e[2], sc, at='[]'); self.ex(e[3], sc, at='[]')
        elif k == 'invoke':
            self.ex(e[2], sc, '' if e[4] else 'called', '[]' if e[4] else 'called')
            for a in e[3]: self.ex(a, sc, key(e[2]) or '', (key(e[2]) or '?') + '()')
        elif k == 'fn': self.block(e[4], sc | set(e[2]) | ({'arg'} if e[3] else set()))
        elif k == 'bin':
            if e[2] in ('and', 'or'): self.ex(e[3], sc); self.ex(e[4], sc, at=at)
            else:
                tested = e[2] in ('==', '~=') and {e[3][0], e[4][0]} & {'nil', 'true', 'false'}
                for x in e[3:5]: self.ex(x, sc, at='' if tested else e[2])
        elif k == 'un': self.ex(e[3], sc, at='' if e[2] == 'not' else e[2])
        elif k == 'paren': self.ex(e[2], sc, how, at)
        elif k == 'table':
            for a, b in e[2]:
                if a: self.ex(a, sc, at='[]')
                self.ex(b, sc, at='["%s"]' % a[2] if a and a[0] == 'str' else '{}')


def scripts(data):
    """the mission scripts of every scene that can be started"""
    start, out = R.can_start(data), set()
    for r in data.names('universe/scenes/', '.scn'):
        if start(r):
            for v in re.findall(r'\bStageScript\w*\s*=\s*S\s*"([^"]+)"', data.text(r)): out.add(M + re.sub(r'[\\/]+', '/', v).lower().removesuffix('.lua') + '.lua')
    have = set(data.names('scripts/', '.lua')); return sorted(out & have)


class World:
    def __init__(self, data):
        self.data, self.trees, self.names = data, {}, {}
        self.natives = set(mk_mock.natives()) | STD | EXE; self.base, self.words = set(), set()
        for r in data.names('scripts/', '.lua'):
            if '/missions/' in r or '/datatables/' in r and not r.endswith('globals.lua') or '/classtables/' in r: continue
            self.base |= self.of(r).sets
        self.real = {l.split('\t')[0] for l in open(LIST, encoding='ascii') if l.strip() and l[0] != '#'}
        for r in ('shipnames.lua', 'unlocks.lua', 'gamemode.lua'):
            try: self.base |= self.of(r).sets
            except (OSError, KeyError): pass
    def tree(self, r):
        if r not in self.trees: self.trees[r] = T.parse(self.data.text(r))
        return self.trees[r]
    def of(self, r):
        if r not in self.names: self.names[r] = Names(self.tree(r))
        return self.names[r]
    def drop(self, r): self.trees.pop(r, None); self.names.pop(r, None)
    def known(self, r, start=None):
        """the names set by the script and the files it runs"""
        got, todo, out = set(), [r], set(self.base) | self.natives if start is None else set(start)
        while todo:
            q = todo.pop()
            if q in got: continue
            got.add(q); out |= self.of(q).sets
            for n in nodes(self.tree(q)):
                if n[0] == 'invoke' and key(n[2]) in ('DoFile', 'dofile') and n[3] and n[3][0][0] == 'str':
                    w = re.sub(r'[\\/]+', '/', n[3][0][2]).lower()
                    if self.data._find(w): todo.append(w)
        return out


def functions(tree): return {n[2][2]: n[3] for n in nodes(tree) if n[0] == 'function' and n[2][0] == 'name'}


ROOT = re.compile(r'(?i)(luaInit|init|luaMain|luaStage|luaPrecache|luaEngine|lua\w*think|lua\w*init)')
def idle(w, t, fns):
    """the functions nobody can call: named nowhere but in themselves and in other idle ones"""
    use = {f: {n[2] for n in nodes(b) if n[0] in ('name', 'str') and n[2] in fns} for f, b in fns.items()}
    seen, todo = set(), [f for f in fns if ROOT.match(f) or f in w.base and not LOST.match(f)]
    for s in t:
        if s[0] != 'function': todo += [n[2] for n in nodes(s) if n[0] in ('name', 'str') and n[2] in fns]
    while todo:
        f = todo.pop()
        if f not in seen: seen.add(f); todo += use[f]
    return set(fns) - seen


TELLS = re.compile(r'(type|tostring|print|assert|Assert|next|pcall|xpcall|luaLog\w*|Dump|Log)\(\)$')       # what is done with nil there is seen or harmless
# SpawnNew gives a unit without a nation the first of its side (own/script/spawning.cpp: Japan or the USA), so these names, nil in the sold game too, change nothing
# where the side is the same; flown on 25.12: Race = JAPAN, = JAPANESE and no Race at all give race 1, Race = ALLIED, = USA race 2
NATION = {**dict.fromkeys(('Japan', 'JAPAN', 'Japanese'), 'PARTY_JAPANESE'), **dict.fromkeys(('ALLIED', 'USN'), 'PARTY_ALLIED')}
def usual_nations(t):
    """{(name, line)}: Race = a name of NATION in a function that makes units of that side only"""
    out = set()
    for s in t:
        got, sides = set(), set()
        for x in nodes(s):
            for a, b in x[2] if x[0] == 'table' else ():
                if a and a[0] == 'str' and a[2].lower() == 'party': sides.add(key(b))
                if a and a[0] == 'str' and a[2].lower() == 'race' and b[0] == 'name' and b[2] in NATION: got.add((b[2], b[1]))
        out |= {g for g in got if sides == {NATION[g[0]]}}
    return out


def undefined(w, r, t, fns):
    """F11"""
    have = w.known(r, w.real); usual = usual_nations(t)
    return [('F11', l, '%s %s' % (n, at)) for n, l, at in w.of(r).values if n not in have and n not in LATER and n not in EXE and not TELLS.match(at) and not ((n, l) in usual and at.lower() == '["race"]')]


def faults(w, r):
    """[(rule, line, what)] of one script"""
    t, out = w.tree(r), []; have = w.known(r); fns = functions(t); at = lambda l: next((f for f, b in fns.items() if b[1] <= l <= b[5]), '-')
    flow = Flow(); flow.block(t, set()); out += [('F2', l, '%s: %s' % (f, x)) for l, f, x in flow.out]
    for n in nodes(t):
        if n[0] == 'table':
            out += [('F1', v[1], v[2]) for k, v in n[2] if k and k[0] == 'str' and k[2] == 'callback' and v[0] == 'str' and v[2] and v[2] not in have]
            if any(k and k[0] == 'str' and k[2] == 'callback' for k, _ in n[2]): out += [('F10', v[1], '%s: %s' % (at(v[1]), key(v) or v[0])) for k, v in n[2] if not k]
        elif n[0] == 'invoke':
            f = key(n[2]); i = CALLBACK.get(f, 99)
            if i < len(n[3]) and n[3][i][0] == 'str' and n[3][i][2] and n[3][i][2] not in have: out.append(('F1', n[1], n[3][i][2]))
            if f == 'pairs' and n[3] and key(n[3][0]) == 'arg': out.append(('F3', n[1], at(n[1])))
        elif n[0] == 'bin' and n[2] in ('==', '~=', '<', '>', '<=', '>=') and n[3][0] == 'un' and n[3][2] == 'not' and n[4][0] not in ('true', 'false'): out.append(('F4', n[1], at(n[1])))
        elif n[0] == 'bin' and n[2] == 'or' and n[4][0] == 'bin' and n[4][2] == '==' and n[4][4][0] == 'nil' and n[3][0] == 'index' and key(n[3][2]) == key(n[4][3]): out.append(('F8', n[1], key(n[4][3]) or '-'))
    for f, b in fns.items():
        loc = {}
        for n in nodes(b):
            if n[0] == 'local':
                for i, x in enumerate(n[2]):
                    if x in w.natives and not (i < len(n[3]) and n[3][i][0] in ('fn', 'name')): loc[x] = n[1]
        out += [('F7', n[1], '%s: %s' % (f, n[2][2])) for n in nodes(b) if n[0] == 'invoke' and n[2][0] == 'name' and n[1] > loc.get(n[2][2], 1 << 30)]
        for n in nodes(b):
            k = key(n[2]) if n[0] == 'invoke' else None
            if k == 'luaMissionCompletedNew' and re.search('fail', f, re.I) or k == 'luaMissionFailedNew' and re.search('victory|completed$', f, re.I): out.append(('F9', n[1], f))
    out += [('F5', l, '%s (%s)' % (n, how)) for n, l, how in w.of(r).reads if n not in have and (how == 'called' or how in w.natives and n.lower() == n[:1].lower() + n[1:].lower() and not n.isupper())]
    out += undefined(w, r, t, fns)
    dead = idle(w, t, fns); out = [x for x in out if at(x[1]) not in dead]             # nothing happens in a function that is never called
    if '/multi/' not in r:                                             # F6: nothing that is ever called ends the mission as lost
        lost = {f: b[1] for f, b in fns.items() for n in nodes(b) if n[0] == 'invoke' and LOST.match(key(n[2]) or '') and f != 'luaMissionFailed' or n[0] == 'invoke' and key(n[2]) == 'luaMissionFailedNew'}
        if lost and not set(lost) - dead: out.append(('F6', min(lost.values()), ', '.join(sorted(lost))))
        elif not lost and any(n[0] == 'invoke' and key(n[2]) == 'luaMissionCompletedNew' for n in nodes(t)): out.append(('F6', 1, 'no end "lost" at all'))
        # a check that starts itself again and that nobody starts, with an end of the mission in it
        words = collections.Counter(n[2] for n in nodes(t) if n[0] in ('name', 'str') and n[2] in fns)
        for f, b in fns.items():
            own = sum(n[2] == f for n in nodes(b) if n[0] in ('name', 'str'))
            if own and words[f] == own + 1 and any(n[0] == 'invoke' and re.search(r'Failed|Fail', key(n[2]) or '') for n in nodes(b)): out.append(('F6', b[1], f + ' is never started'))
    return sorted(set(out))


# cured by the layer mislogic, which runs after sweepdata: there in the check of sweepdata's own step, gone on the finished stage
CURED = {('F4', 'cotp-usn/def_aleutians.lua', 'luaCheckObjectives'), ('F4', 'cotp-usn/prcpus/prcp_11_patrol.lua', 'luaUSN11Init'), ('F4', 'multi/classic923.lua', 'luaInit'), ('F4', 'multi/classic926.lua', 'luaInit')}


# cured by the layer scriptnil, which runs after the steps that call check(): only the command line (strict) asks for these, on the finished data
def cured_later():
    text = open(os.path.join(os.path.dirname(HERE), 'scale_release_stage', 'scriptnil_edits.txt'), encoding='utf-8').read(); out = set()
    for part in re.split(r'(?m)^@@ ', text)[1:]: out |= {(part.split()[1].lower(), n) for old in re.findall(r'(?ms)^<<<<[^\n]*\n(.*?)\n====$', part) for n in re.findall(r'\w+', old)} | {(part.split()[1].lower(), n) for n in re.findall(r'(?m)^NIL (\w+)$', part)}
    return out


def run(w, which=None):
    """(faults, known places found, scripts)"""
    bad, ok, names = [], set(), which or scripts(w.data)
    for r in names:
        for rule, line, what in faults(w, r):
            k = (rule, r[len(M):], what)
            if k in KNOWN: ok.add(k)
            else: bad.append('%s %s:%d %s' % (rule, r[len(M):], line, what))
    return bad, ok, names


def check(dirs, game, selftest=False, show=False, strict=False):
    w = World(R.Data(dirs, game)); bad, ok, names = run(w)
    if not strict: later = cured_later(); bad = [b for b in bad if not (b.startswith('F11 ') and (b.split()[1].rsplit(':', 1)[0], b.split()[2]) in later)]
    bad += ['KNOWN has %s %s %s, and it is not found any more: take it out' % k for k in KNOWN if k not in ok and k not in CURED]
    for b in bad: print('FAIL ' + b)
    if show:
        for k in sorted(ok): print('known %s %s %s: %s' % (*k, KNOWN[k]))
    print('mission faults: %s (%d scripts, %d faults, %d known places left)' % ('FAIL' if bad else 'PASS', len(names), len(bad), len(ok)))
    if bad or not selftest: return 1 if bad else 0
    return plants(w)


def plants(w):
    missed = 0
    for name, (rule, rel, old, new) in PLANTS.items():
        rel = M + rel; t = w.data.text(rel)
        if t.count(old) < 1: print('  plant %-12s the text is not there' % name); missed += 1; continue
        w.data.over = {rel: t.replace(old, new, -1 if name == 'never_lost' else 1)}; w.drop(rel); got = [b for b in run(w, [rel])[0] if b.startswith(rule + ' ')]; w.data.over = {}; w.drop(rel)
        print('  plant %-12s %s' % (name, 'caught' if got else 'NOT CAUGHT')); missed += not got
    return 1 if missed else 0


E, C = 'ijn/esmp/', 'cotp-usn/prcpus/'
PLANTS = {   # name: (rule, file, text, the fault)
    'callback': ('F1', 'usn/lomp/09_samar.lua', '["callback"] = "', '["callback"] = "luaNobody'), 'nil_list': ('F2', 'usn/lomp/08_lightning_strike.lua', 'pairs(jpplanes or {})', 'pairs(jpplanes)'),
    'nil_index': ('F2', E + '01_coral_sea.lua', 'planes and (planes[2] or planes[1]) or Mission.Shoho', 'planes[2]'), 'pairs_arg': ('F3', C + 'prcp_14_okinawa.lua', 'in ipairs(arg)', 'in pairs(arg)'),
    'not_equal': ('F4', C + 'prcp_04_defend.lua', 'Mission.HQ.Party ~= PARTY_ALLIED', 'not Mission.HQ.Party == PARTY_ALLIED'), 'no_function': ('F5', 'multi/competitive07.lua', 'PilotMoveToRange(unit, Mission.USEscapePoint)', 'PilotMove(unit, Mission.USEscapePoint)'),
    'no_unit': ('F5', E + '02_mi.lua', 'PilotSetTarget(unit,', 'PilotSetTarget(v,'), 'never_lost': ('F6', E + '03_south_pacific.lua', '\t\tluaMissionFailed()\n', '\n'), 'not_started': ('F6', 'usn/lomp/10_san_jose.lua', '\tCheckHQ()\n', '\n'),
    'shadow': ('F7', 'chg/chg_7_cargo.lua', 'local nearest =', 'local next ='), 'nil_order': ('F8', 'cotp-usn/usn_12_indochina.lua', 'Mission.PlayerPlane == nil or Mission.PlayerPlane.Dead', 'Mission.PlayerPlane.Dead or Mission.PlayerPlane == nil'),
    'lost_part': ('F10', E + '07_surigao.lua', 'luaSumTablesIndex(Mission.DesRon56, Mission.DesRon24)', 'Mission.DesRon56, Mission.DesRon24'),
    'undefined': ('F11', 'usn/usn_1_marshall.lua', 'SKILL_SPNORMAL', 'SKILL_NORMAL'), 'undef_arg': ('F11', 'usn/usn_8_cape.lua', 'SetParty(this, PARTY_ALLIED)', 'SetParty(this, PARTY_ALLIES)'), 'nation': ('F11', E + '06_sibuyan_dash.lua', '["Race"] = ALLIED', '["Race"] = JAPAN'),
    'wrong_end': ('F9', E + '10_san_jose.lua', 'luaMissionFailedNew(', 'luaMissionCompletedNew('),
}

if __name__ == '__main__':
    a = [x for x in sys.argv[1:] if not x.startswith('--')]
    if len(a) < 1: sys.exit(__doc__)
    sys.exit(check(a[:-1], a[-1], '--selftest' in sys.argv, '--all' in sys.argv, True))
