#!/usr/bin/env python3
"""map_edge.py - no mission script puts a unit outside its map (24.12: usn_19_coralus moved a fleet from x -13806 to -24806 on a map that ends at
-16000; the game killed it within 1 s, KillReason exitzone, and the mission broke).
  python -B tools/checks/map_edge.py [DATA ..] [--game GAME_DIR] [--repo ROOT] [--allow TSV] [--only WORD] [--verbose] [--selftest]
  DATA = data folders laid over the game folder (the first that has a file wins); default: the release overlay, as in scene_validate.py.
Edge = BorderSizeX/2 and BorderSizeY/2 of the scene header (Y there is the world's z). A script is judged with each scene whose header names it.
No Lua is run. Each function is walked with SETS of possible values (every branch, every random draw, all units of a table), numbers are intervals;
Mission.* fields, table contents, arguments and return values are the union over the whole script. Units stand where the scene puts them.
Looked at: PutTo, PutFormationTo, PutRelTo, luaPutToRecon (moves); SpawnNew refPos, GenerateObject, Spawn / luaSpawn* (spawns).
  FAIL        a possible place is outside -> exit 1 unless the allow list (script, function, reason) names the function
  ALLOWED     the same, in the allow list
  REMOVAL     outside, and the same unit gets SetDeadMeat or Kill later in the same block: meant
  PASSING     a unit whose place in the scene is outside is made there and put elsewhere further down in the same function: not a fault
  IDLE        outside, but the game can not get there: function never named, defined again further down, or the scene names a script that is not there
  UNRESOLVED  a value the text does not give (reason in the line); a line can stand beside a FAIL of the same call
  STALE       a line of the allow list that no longer matches (exit 1)
Line: LEVEL script:line function call | units | start | target | edge | scene [| note]
What the game does with a unit outside (Retreat in shipglobals.lua / planeglobals.lua): more than ExitDist = 1000 m out it is taken away at once, nearer it
has ExitTime (ships 150 s, planes 20 s) to come back. The note says how far out the place is. 24.12 (mapedge): that is asked only of a unit whose ORDER lets it
leave (ship_life.cpp 811F50, plane_steps.cpp 7EE2E0): the player's own, retreat, a move or a path that ends outside, for ships also Cruise (the scene's
"Command = Cruise"). An order against a unit, a move to a unit or to a place inside, Follow and no order keep a unit alive out there: a plane that attacks
flies in (the original game has 40 such places, flown: allow list), a ship that follows sails in.
SpawnNew is another matter: it looks for a place 200..2500 m from refPos towards lookAt where the whole group is on the map; when there is none nothing ever comes."""
import argparse, math, os, re, sys, time
from collections import Counter, defaultdict
from concurrent.futures import ThreadPoolExecutor
from pathlib import Path

HERE = Path(__file__).resolve().parent
DEFAULT_REPO = Path('C:/BSP/w/crash2')
OVERLAY = 'D:/BSP_work/b2011/data_B2011/overlay'
SCENES, SCRIPTS = 'universe/scenes/', 'scripts/missions/'
CAP = 160                                                   # alternatives of one value; more -> the extremes are kept
ROUNDS = 9                                                  # a number that still changes after so many rounds has no end
MOVES = ('PutTo', 'PutFormationTo', 'PutRelTo', 'luaPutToRecon')
SPAWNS = ('SpawnNew', 'GenerateObject', 'Spawn', 'luaSpawn', 'luaSpawnDelayed', 'luaGenerateObjects', 'luaGenerateObjectsDelayed')
KILLS = ('SetDeadMeat', 'Kill')
EXIT_DIST = 1000                                            # metres, see above
CLONES = 40                                                 # a function that places units is walked once per caller up to so many callers
ENTRY = {'luaStageInit', 'luaStageInitMulti', 'luaPrecacheUnits', 'luaEngineMovieInit'}      # named by the exe
ANY = '*'
mk = enums = None


def load_repo(repo):
    global mk, enums
    root = Path(repo) if repo else HERE.parents[1] if (HERE.parents[1] / 'tools/missionkit/mklib.py').is_file() else DEFAULT_REPO
    sys.path[:0] = [str(root / 'tools/missionkit'), str(root / 'tools/checks')]
    import mklib, scn_enum_check
    mk, enums = mklib, scn_enum_check


# ------------------------------------------------------------------------------------------------ Lua text -> tree (tokens: mklib.lua_tokens)
BINARY = {'or': (1, 1), 'and': (2, 2), '<': (3, 3), '>': (3, 3), '<=': (3, 3), '>=': (3, 3), '~=': (3, 3), '==': (3, 3), '..': (5, 4), '+': (6, 6),
          '-': (6, 6), '*': (7, 7), '/': (7, 7), '%': (7, 7), '^': (10, 9)}


class Parser:
    """expressions and statements are tuples; p = token index (the identity of a call or a table), line = 1-based line"""
    def __init__(self, text):
        self.t, self.p = mk.lua_tokens(text), 0

    def error(self): raise SyntaxError('line %d near %r' % (self.t[self.p][2], self.t[self.p][1]))
    def at(self, *words): return self.t[self.p][0] in ('op', 'name') and self.t[self.p][1] in words

    def take(self, word=None):
        tok = self.t[self.p]
        if word and not self.at(word): self.error()
        self.p = min(self.p + 1, len(self.t) - 1)
        return tok[1]

    def skip(self, word):
        if self.at(word): self.take(); return True
        return False

    def name(self):
        if self.t[self.p][0] != 'name': self.error()
        return self.take()

    def chunk(self):
        out = self.block()
        if self.t[self.p][0] != 'eof': self.error()
        return out

    def block(self):
        out = []
        while self.t[self.p][0] != 'eof' and not self.at('end', 'else', 'elseif', 'until'):
            if self.skip(';'): continue
            out.append(self.statement())
        return out

    def closed(self):
        body = self.block(); self.take('end'); return body

    def exprs(self):
        out = [self.expr()]
        while self.skip(','): out.append(self.expr())
        return out

    def statement(self):
        line = self.t[self.p][2]
        if self.skip('if'):
            arms = []
            while True:
                cond = self.expr(); self.take('then'); arms.append((cond, self.block()))
                if not self.skip('elseif'): break
            other = self.block() if self.skip('else') else []
            self.take('end')
            return 'if', arms, other
        if self.skip('while'):
            cond = self.expr(); self.take('do'); return 'while', cond, self.closed()
        if self.skip('repeat'):
            body = self.block(); self.take('until'); return 'while', self.expr(), body
        if self.skip('do'): return 'do', self.closed()
        if self.skip('for'):
            names = [self.name()]
            if self.skip('='):
                rng = self.exprs(); self.take('do'); return 'fornum', names[0], rng, self.closed()
            while self.skip(','): names.append(self.name())
            self.take('in'); it = self.exprs(); self.take('do')
            return 'forin', names, it, self.closed()
        if self.skip('function'):
            name = self.name()
            while self.at('.', ':'): name += self.take() + self.name()
            return 'function', name, self.function(line), line
        if self.skip('return'):
            stop = self.at('end', 'else', 'elseif', 'until', ';') or self.t[self.p][0] == 'eof'
            return 'return', [] if stop else self.exprs()
        if self.skip('break'): return ('break',)
        if self.skip('local'):
            if self.skip('function'):
                return 'function', self.name(), self.function(line), line
            names = [self.name()]
            while self.skip(','): names.append(self.name())
            return 'local', names, self.exprs() if self.skip('=') else []
        e = self.postfix()
        if self.at('=', ','):
            targets = [e]
            while self.skip(','): targets.append(self.postfix())
            self.take('=')
            return 'assign', targets, self.exprs()
        if e[0] != 'call': self.error()
        return 'call', e

    def function(self, line):
        self.take('('); params = []
        while not self.skip(')'):
            params.append(self.take())
            self.skip(',')
        return 'func', params, self.closed(), line

    def expr(self, limit=0):
        kind, word, line = self.t[self.p]
        if self.at('not', '-', '#'):
            self.take(); left = ('un', word, self.expr(8))
        else: left = self.simple()
        while self.at(*BINARY) and BINARY[self.t[self.p][1]][0] > limit:
            op = self.take(); left = ('bin', op, left, self.expr(BINARY[op][1]))
        return left

    def simple(self):
        kind, word, line = self.t[self.p]
        if kind == 'num': self.take(); return 'num', float(int(word, 16)) if word[:2].lower() == '0x' else float(word)
        if kind == 'str': self.take(); return 'str', self.string(word)
        if self.at('nil', 'true', 'false', '...'): self.take(); return (word,)
        if self.at('{'): return self.table()
        if self.skip('function'): return self.function(line)
        return self.postfix()

    @staticmethod
    def string(word): return re.sub(r'^\[=*\[\n?|\]=*\]$', '', word) if word[0] == '[' else re.sub(r'\\(.)', r'\1', word[1:-1])

    def postfix(self):
        if self.skip('('): e = self.expr(); self.take(')')
        else: e = 'name', self.name()
        while True:
            kind, word, line = self.t[self.p]; start = self.p
            if self.skip('.'): e = 'idx', e, ('str', self.name())
            elif self.skip('['): e = 'idx', e, self.expr(); self.take(']')
            elif self.skip(':'):
                key = self.name(); e = 'call', ('idx', e, ('str', key)), [e] + self.arguments(), line, start
            elif self.at('(', '{') or kind == 'str': e = 'call', e, self.arguments(), line, start
            else: return e

    def arguments(self):
        if self.t[self.p][0] == 'str': return [('str', self.string(self.take()))]
        if self.at('{'): return [self.table()]
        self.take('(')
        if self.skip(')'): return []
        out = self.exprs(); self.take(')')
        return out

    def table(self):
        start = self.p; self.take('{'); out = []
        while not self.skip('}'):
            if self.skip('['):
                key = self.expr(); self.take(']'); self.take('='); out.append((key, self.expr()))
            elif self.t[self.p][0] == 'name' and self.t[self.p + 1][1] == '=':
                key = 'str', self.name(); self.take('='); out.append((key, self.expr()))
            else: out.append((None, self.expr()))
            if not (self.skip(',') or self.skip(';')) and not self.at('}'): self.error()
        return 'table', out, start


def text_of(e):
    """the expression as a path ('Mission.Fleet[1]'), for messages, for strong updates and to compare units"""
    k = e[0]
    if k == 'name': return 'Mission' if e[1] in ('this', 'self') else e[1]
    if k == 'str': return '"%s"' % e[1]
    if k == 'num': return '%g' % e[1]
    if k == 'idx':
        if e[2][0] == 'str' and re.fullmatch(r'\w+', e[2][1]): return text_of(e[1]) + '.' + e[2][1]
        return '%s[%s]' % (text_of(e[1]), text_of(e[2]))
    if k == 'call': return '%s(%s)' % (text_of(e[1]), ', '.join(map(text_of, e[2])))
    if k == 'bin': return '%s %s %s' % (text_of(e[2]), e[1], text_of(e[3]))
    if k == 'un': return e[1] + text_of(e[2])
    return {'table': '{..}', 'func': 'function'}.get(k, k)


def path_of(e):
    """text of a name or a field path with constant keys; None for the rest"""
    x = e
    while x[0] == 'idx' and x[2][0] in ('str', 'num'): x = x[1]
    return text_of(e) if x[0] == 'name' else None


# ------------------------------------------------------------------------------------------------ values: frozensets of
#   ('n', low, high, label)  ('s', text)  ('g', regex)  ('t', table id)  ('f', function)  ('u', reason not known)
#   ('p', X, Z, label) a place and ('e', name, X, Z) a unit; X, Z = (low, high) or a text why it is not known; label = the unit the place came from
NONE = frozenset()
def one(*a): return frozenset([a])
def num(lo, hi=None, label=''): return one('n', lo, lo if hi is None else hi, label)
def unknown(why): return one('u', why)
def why_not(v): return {a[1] for a in v if a[0] == 'u'}


def hull(parts):
    """one interval over intervals; a reason when one of them is not known"""
    parts = list(parts)
    bad = [p for p in parts if isinstance(p, str)]
    return bad[0] if bad else (min(p[0] for p in parts), max(p[1] for p in parts))


def spots(xs, zs):
    """places of x values and z values [(interval or reason, label)]; x and z of the same unit stay together"""
    xs, zs = xs or [('no value for x', '')], zs or [('no value for z', '')]
    if len(xs) * len(zs) > CAP:
        hx, hz = hull(x for x, _ in xs), hull(z for z, _ in zs)
        return {('p', x, hz, l) for x, l in xs} | {('p', hx, z, l) for z, l in zs}
    own = defaultdict(list)
    for z, l in zs: own[l].append((z, l))
    return {('p', x, z, l or l2) for x, l in xs for z, l2 in (own.get(l) if l else None) or zs}


def axis(v):
    return [((a[1], a[2]), a[3]) if a[0] == 'n' else (a[1], '') for a in v if a[0] in 'nu']


def thin(v):
    """keep the extremes when a value has too many alternatives (the edge test needs only those)"""
    nums = [a for a in v if a[0] == 'n']
    if len(nums) > CAP: v = (v - frozenset(nums)) | {min(nums, key=lambda a: a[1]), max(nums, key=lambda a: a[2])}
    pts = [a for a in v if a[0] == 'p' and not isinstance(a[1], str) and not isinstance(a[2], str)]
    if len(pts) > CAP:
        v = (v - frozenset(pts)) | {min(pts, key=lambda a: a[1][0]), max(pts, key=lambda a: a[1][1]), min(pts, key=lambda a: a[2][0]),
                                    max(pts, key=lambda a: a[2][1])}
    return v


def arith(op, a, b):
    out = set()
    for x in a:
        for y in b:
            if x[0] == 'n' and y[0] == 'n':
                l = x[3] or y[3]
                if op == '+': r = x[1] + y[1], x[2] + y[2]
                elif op == '-': r = x[1] - y[2], x[2] - y[1]
                elif op == '*': q = [i * j for i in x[1:3] for j in y[1:3]]; r = min(q), max(q)
                elif op == '/' and not y[1] <= 0 <= y[2]: q = [i / j for i in x[1:3] for j in y[1:3]]; r = min(q), max(q)
                elif op == '%' and y[1] > 0: r = 0.0, y[2]
                elif op == '^' and x[1] >= 0 and 0 <= y[1] and x[2] < 1e6 and y[2] < 9: r = x[1] ** y[1], x[2] ** y[2]
                else: out.add(('u', 'arithmetic ' + op)); continue
                out.add(('n', *r, l))
            else: out.update(z for z in (x, y) if z[0] == 'u')
            if len(out) > 4 * CAP: out = set(thin(frozenset(out)))
    return thin(frozenset(out))


def wave(fn, lo, hi):
    """sin or cos over an interval in radians"""
    if hi - lo >= 2 * math.pi: return -1.0, 1.0
    pts = [fn(lo), fn(hi)] + [fn(k * math.pi / 2) for k in range(math.ceil(lo * 2 / math.pi), math.floor(hi * 2 / math.pi) + 1)]
    return min(pts), max(pts)


def words(v):
    """the texts a value can be when it is joined to a string"""
    out = set()
    for a in v:
        if a[0] in 'sg': out.add(a)
        elif a[0] == 'n' and a[1] == int(a[1]) and a[2] == int(a[2]) and a[2] - a[1] <= 64:
            out.update(('s', str(i)) for i in range(int(a[1]), int(a[2]) + 1))
        elif a[0] == 'n' and a[1] == a[2]: out.add(('s', '%g' % a[1]))
        else: out.add(('g', '.*'))
    return out


def joined(a, b):
    a, b = words(a), words(b)
    if len(a) * len(b) > 40 * CAP: return one('g', '.*')
    rx = lambda w: re.escape(w[1]) if w[0] == 's' else w[1]
    return frozenset(('s', x[1] + y[1]) if x[0] == y[0] == 's' else ('g', rx(x) + rx(y)) for x in a for y in b)


# ------------------------------------------------------------------------------------------------ scene
KEEP = '{', '}', 'localframe', 'Pos = V3', 'BorderSize'


class Scene:
    def __init__(self, rel, text):
        sc = mk.parse_scene(rel, '\n'.join(l for l in text.split('\n') if any(k in l for k in KEEP)))    # the other lines hold nothing this check reads; braces stay balanced
        size = [mk.header_num(sc['header'], 'BorderSize' + k) for k in 'XY']
        self.rel, self.edge = rel, (size[0] / 2, size[1] / 2) if all(size) else None
        self.ents, self.paths, self.frames = {}, {}, {}
        for e in sc['ents']:
            if e.world is None or not e.name or e.name.lower() in self.ents: continue
            key = e.name.lower(); x, z = e.pos
            self.ents[key] = ('e', e.name, (x, x), (z, z))
            self.frames[key] = [[float(c) for c in e.world[r][:3:2]] for r in (0, 2)]
            if e.kind == 'Path': self.paths[key] = mk.path_world(e)

    def find(self, a):
        """units for a name ('s') or a pattern ('g')"""
        if a[0] == 's': return [self.ents[a[1].lower()]] if a[1].lower() in self.ents else []
        if a[1].replace('.*', '') == '': return None
        rx = re.compile(a[1], re.I)
        return [e for k, e in self.ents.items() if rx.fullmatch(k)]


# ------------------------------------------------------------------------------------------------ script
def walk(node):
    """all tuples of a tree"""
    stack = [node]
    while stack:
        x = stack.pop()
        if isinstance(x, tuple) and x and isinstance(x[0], str): yield x
        if isinstance(x, (tuple, list)): stack.extend(x)


class Script:
    """the tree of one file, its functions and which of them can be reached"""
    def __init__(self, rel, text):
        self.rel, self.error = rel, None
        try: self.tree = Parser(text).chunk()
        except SyntaxError as e: self.tree, self.error = [], str(e)
        self.funcs, self.again, self.top = {}, [], []
        for s in self.tree:
            if s[0] != 'function': self.top.append(s); continue
            if s[1] in self.funcs: self.again.append((s[1], self.funcs[s[1]], s[3]))
            self.funcs[s[1]] = s[2]
        nodes = {n: list(walk(f[2])) for n, f in self.funcs.items()}
        everything = [x for l in nodes.values() for x in l] + list(walk([self.top, [f for _, f, _ in self.again]]))
        self.placing = {x[4]: x for x in everything if x[0] == 'call' and len(x) == 5 and x[1][0] == 'name' and x[1][1] in MOVES + SPAWNS}
        self.clones = {}                                    # function that places what it is given -> {token of a call of it: line}
        for n, f in self.funcs.items():
            if f[1] and any(x[0] == 'call' and len(x) == 5 and x[4] in self.placing for x in nodes[n]): self.clones[n] = {}
        for x in everything:
            if x[0] == 'call' and len(x) == 5 and x[1][0] == 'name' and x[1][1] in self.clones: self.clones[x[1][1]][x[4]] = x[3]
        self.clones = {n: c for n, c in self.clones.items() if 1 < len(c) <= CLONES}
        self.nested = {x[1] for x in everything if x[0] == 'function'}
        self.refs = {n: self.names(l) for n, l in nodes.items()}
        self.calls = Counter(x[1][1] for x in self.placing.values())

    @staticmethod
    def names(nodes): return {x[1] for x in nodes if x[0] in ('name', 'str') and len(x) == 2}

    def reached(self, outside):
        """functions named by the top of the file, by the scene or the shared scripts, and by functions reached that way"""
        top = self.names(walk(self.top))
        todo = [n for n in self.funcs if n in outside or n in top]
        seen = set(todo)
        while todo:
            new = {n for n in self.refs[todo.pop()] if n in self.funcs} - seen
            seen |= new; todo += new
        return seen


class Env:
    """what the names hold at one point of a function; `local` names shadow the globals"""
    __slots__ = 'v', 'local'
    def __init__(self, v=None, local=None): self.v, self.local = dict(v or {}), set(local or ())
    def copy(self): return Env(self.v, self.local)


class Walker:
    """one script with one scene"""
    def __init__(self, script, scene):
        self.s, self.scene = script, scene
        self.heap = defaultdict(dict)                       # table id -> key -> value
        self.readers = defaultdict(set)
        self.changed = defaultdict(set)                     # (table, key) -> rounds
        self.dirty, self.round, self.cur = set(), 0, None
        self.hits = None
        self.loops, self.place, self.rets = 0, (), None

    # -- the shared store
    def put(self, tid, key, v):
        old = self.heap[tid].get(key, NONE)
        if v <= old: return
        log = self.changed[tid, key]; log.add(self.round)
        new = thin(old | v)
        if len(log) > ROUNDS: new = frozenset(a for a in new if a[0] not in 'np') | unknown('changes without end')
        if new == old: return
        self.heap[tid][key] = new
        self.dirty |= self.readers[tid, key] | self.readers[tid, ANY]

    def get(self, tid, key):
        """key: text, number, (low, high) or ANY"""
        self.readers[tid, ANY if key == ANY or not isinstance(key, str) else key].add(self.cur)
        d = self.heap.get(tid) or {}
        if isinstance(key, str) and key != ANY: return d.get(key, NONE)
        put_in = sorted(k for k in d if isinstance(k, tuple))
        if key != ANY:
            lo, hi = key if isinstance(key, tuple) else (key, key)
            out = [v for k, v in d.items() if isinstance(k, float) and lo <= k <= hi] + [d.get(ANY, NONE)]
            if len({k[1] for k in put_in}) == 1 and put_in[0][1] is not None:       # table.insert in one block: the order is known
                base = sum(isinstance(k, float) for k in d)
                put_in = [k for i, k in enumerate(put_in, base + 1) if lo <= i <= hi]
            return NONE.union(*out, *(d[k] for k in put_in))
        return NONE.union(*d.values()) if d else NONE

    def count(self, tid):
        """number of entries (None = not known)"""
        self.readers[tid, ANY].add(self.cur)
        d = self.heap.get(tid) or {}
        if ANY in d or any(isinstance(k, tuple) and k[1] is None for k in d): return None
        return len(d)

    def lack(self, what):
        """an empty value: early rounds may still fill it, so it is a finding only in the last walk"""
        return {('u', 'no value found for ' + what)} if self.hits is not None else set()

    def spots(self, xs, zs): return spots(xs, zs) if xs and zs or self.hits is not None else set()

    # -- names and fields
    def look(self, e, env):
        path = path_of(e)
        if path in env.v: return env.v[path]
        if e[0] == 'name':
            n = e[1]
            if n in ('Mission', 'this', 'self'): return one('t', 'Mission')
            if n == 'thisTable': return one('t', 'thisTable')
            if n in env.local: return NONE
            if n in self.s.funcs or n in self.s.nested: return one('f', n)
            return self.get('_G', n)
        obj, keys = self.ev(e[1], env), self.ev(e[2], env)
        out = set()
        for o in obj:
            if o[0] == 'u': out.add(o); continue
            if o == ('t', 'thisTable'): out.update(k for k in keys if k[0] in 'eu'); continue
            for k in keys or ([('u', 'no key')] if self.hits is not None else []):
                name = k[1] if k[0] == 's' else None
                if o[0] == 'p':
                    if name in ('x', 'z'):
                        part = o[1] if name == 'x' else o[2]
                        out.add(('u', part) if isinstance(part, str) else ('n', *part, o[3]))
                    elif name == 'y': out.add(('u', 'a height'))
                elif o[0] == 'e' and name == 'Name': out.add(('s', o[1]))
                elif o[0] == 'e' and name == 'ID': out.add(o)
                elif o[0] == 'e': out |= self.get(('unit', o[1]), name or ANY) or self.lack('field %s of a unit' % name)
                elif o[0] == 't':
                    if name is not None: out |= self.get(o[1], name)
                    elif k[0] == 'n': out |= self.get(o[1], k[1:3])
                    elif o[1] == 'Mission' and k[0] == 'g':
                        self.readers['Mission', ANY].add(self.cur)
                        rx = re.compile(k[1])
                        for f, v in list(self.heap['Mission'].items()):
                            if isinstance(f, str) and rx.fullmatch(f): out |= v
                    elif o[1] == 'Mission': out.add(('u', 'Mission[..] with a key not known'))
                    else: out |= self.get(o[1], ANY)
        return thin(frozenset(out))

    def forget(self, env, path=None):
        """drop what is known of the fields under a path; without a path: of everything another function can change"""
        for k in list(env.v):
            if (k.startswith((path + '.', path + '[')) if path else ('.' in k or '[' in k or k not in env.local)): del env.v[k]

    def store(self, target, v, env):
        path = path_of(target)
        if target[0] == 'name':
            if path == 'Mission': return
            self.forget(env, path); env.v[path] = v
            if path not in env.local: self.put('_G', path, v)
            return
        if target[0] != 'idx': return
        obj, keys = self.ev(target[1], env), self.ev(target[2], env)
        name = target[2][1] if target[2][0] == 'str' else None
        if name in ('x', 'y', 'z') and path_of(target[1]):
            # a place is a value here: build the changed place and store it under the same name
            new = set()
            for o in obj:
                if o[0] == 'p': parts = [(o[1], o[3])], [(o[2], o[3])]
                elif o[0] == 't' and o[1] not in ('Mission', 'thisTable'):
                    self.put(o[1], name, v); parts = axis(self.get(o[1], 'x')), axis(self.get(o[1], 'z'))
                else: new.add(o); continue
                if name == 'y': new |= self.spots(*parts) if o[0] == 'p' else {o}; continue
                vals = axis(v)
                if o[0] == 'p' and o[3]: vals = [a for a in vals if a[1] == o[3]] or vals
                new |= self.spots(vals, parts[1]) if name == 'x' else self.spots(parts[0], vals)
            if new and any(o[0] == 'p' for o in new):
                self.store(target[1], thin(frozenset(new)), env); return
        for o in obj:
            tid = o[1] if o[0] == 't' else ('unit', o[1]) if o[0] == 'e' else None
            if tid is None or tid == 'thisTable': continue
            for k in keys:
                key = k[1] if k[0] == 's' or k[0] == 'n' and k[1] == k[2] else ANY
                if not (tid == 'Mission' and key == ANY): self.put(tid, key, v)
        base = path_of(target[1])
        if path: self.forget(env, path); env.v[path] = v
        elif base: self.forget(env, base)

    # -- expressions
    def ev(self, e, env):
        k = e[0]
        if k == 'num': return num(e[1])
        if k == 'str': return one('s', e[1])
        if k in ('name', 'idx'): return self.look(e, env)
        if k == 'call': return (self.call(e, env) or [NONE])[0]
        if k == 'table': return self.table(e, env)
        if k == 'func':
            self.inline(e, env, [unknown('argument from the engine')] * len(e[1])); return NONE
        if k == 'un':
            v = self.ev(e[2], env)
            if e[1] == '-': return arith('-', num(0.0), v)
            return self.size(v) if e[1] == '#' else NONE
        if k == 'bin':
            op, a = e[1], self.ev(e[2], env)
            if op == 'and': return self.ev(e[3], self.narrow(env.copy(), e[2], True))
            b = self.ev(e[3], env)
            if op == 'or': return a | b
            if op == '..': return joined(a, b)
            if op in ('==', '~=', '<', '>', '<=', '>='): return NONE
            return arith(op, a, b)
        if k == '...': return env.v.get('...', NONE)
        return NONE

    def table(self, e, env):
        """a table with x and z is a place; the others live in the store under their token"""
        fields, tid, n = [], (e[2], self.cur[1] if isinstance(self.cur, tuple) else 0), 0.0
        for key, x in e[1]:
            if key is None:
                n += 1
                vals = self.call(x, env) if x[0] == 'call' and x is e[1][-1][1] else [self.ev(x, env)]
                fields += [(n + i, v) for i, v in enumerate(vals)]
            else:
                for q in self.ev(key, env) or [('u', '')]:
                    fields.append((q[1] if q[0] == 's' or q[0] == 'n' and q[1] == q[2] else ANY, self.ev(x, env)))
        d = dict(fields)
        if 'x' in d and 'z' in d and len(d) <= 4: return thin(frozenset(self.spots(axis(d['x']), axis(d['z']))))
        for key, v in fields: self.put(tid, key, v)
        return one('t', tid)

    def items(self, v):
        """all entries of the tables of a value"""
        return NONE.union(*(self.get(a[1], ANY) if a[0] == 't' else {a} if a[0] == 'u' else NONE for a in v))

    def size(self, v):
        out = set()
        for a in v:
            if a[0] == 't':
                n = self.count(a[1])
                if n: out.add(('n', float(n), float(n), ''))
                elif n is None: out.add(('u', 'length of a table'))
            elif a[0] == 'u': out.add(a)
        return frozenset(out)

    def places(self, v):
        out = set()
        for a in v:
            if a[0] in 'pu': out.add(a)
            elif a[0] == 'e': out.add(('p', a[2], a[3], a[1]))
            elif a[0] == 't':
                x, z = self.get(a[1], 'x'), self.get(a[1], 'z')
                if x or z: out |= self.spots(axis(x), axis(z))
                elif len(v) == 1: out |= self.lack('x and z of a table')
        return thin(frozenset(out))

    def units(self, v):
        """entities a name or a unit stands for"""
        out = set()
        for a in v:
            if a[0] in 'sg':
                found = self.scene.find(a)
                if found is None: out.add(('u', 'a unit name built at run time')); continue
                made = self.get('made', a[1].lower()) if a[0] == 's' else NONE
                out.update(found or made or (self.lack('the unit "%s", it is not in the scene' % a[1])))
            elif a[0] in 'eu': out.add(a)
        return frozenset(out)

    # -- calls
    def call(self, e, env):
        """list of the values a call gives"""
        _, fn, args, line, tok = e
        name = text_of(fn)
        vals = []
        for i, a in enumerate(args):
            vals += self.call(a, env) if a[0] == 'call' and i == len(args) - 1 else [self.ev(a, env)]
        a = vals + [NONE] * (9 - len(vals))
        targets = [f[1] for f in self.look(fn, env) if f[0] == 'f']
        if targets:
            out = []
            for f in targets:
                if f in self.s.clones and tok in self.s.clones[f]: f = f, tok
                for i, v in enumerate(vals): self.put(('arg', f), str(i), v)
                rets = [self.get(('ret', f), str(i)) for i in range(4)]
                out = [x | y for x, y in zip(out, rets)] if out else rets
            self.forget(env)
            return out
        special = getattr(self, 'do_' + name.replace('.', '_'), None)
        if special: return special(a, e, env) or [NONE]
        if name in KNOWN: return [KNOWN[name](self, a, tok)]
        for v in a[:2]:                                         # a function handed over by name runs with arguments of its own
            for f in v:
                if f[0] == 'f' or f[0] == 's' and f[1] in self.s.funcs: self.delayed(f[1], vals)
        return [unknown(name + '()')] * 3

    def delayed(self, f, vals):
        """luaDelay(f, time, "key", value ..): f gets a table with ParamTable = {key = value ..}"""
        tid = 'param', f
        for i, v in enumerate(vals[:-1]):
            for k in v:
                if k[0] == 's' and i > 1: self.put(tid, k[1], vals[i + 1])
        if self.heap.get(tid):
            self.put(tid, 'ParamTable', one('t', tid)); self.put(('arg', f), '0', one('t', tid))

    def do_table_insert(self, a, e, env):
        v = a[2] if len(e[2]) > 2 else a[1]
        for t in a[0]:
            if t[0] == 't': self.put(t[1], (e[4], None if self.loops or len(e[2]) > 2 else self.place), v)
        if path_of(e[2][0]): self.forget(env, path_of(e[2][0]))

    def do_next(self, a, e, env): return [unknown('key of next()'), self.items(a[0])]
    def do_luaPickRnd(self, a, e, env): return [unknown('key of luaPickRnd()'), self.items(a[0])] if len(e[2]) > 1 else [self.items(a[0])]

    def do_PutTo(self, a, e, env):
        self.arrive(e, a[0], self.places(a[1]) or self.lack(text_of(e[2][1])), env)

    do_PutFormationTo = do_PutTo

    def do_luaPutToRecon(self, a, e, env):
        self.arrive(e, a[0], {('p', 'recon range of the class', 'recon range of the class', '')}, env)

    def do_PutRelTo(self, a, e, env):
        """the offset is in the frame of the other unit; its heading is the one of the scene"""
        out = set()
        for ref in self.units(a[1]) or self.lack(text_of(e[2][1])):
            if ref[0] == 'u': out.add(ref); continue
            f = self.scene.frames.get(ref[1].lower(), [[1, 0], [0, 1]])
            for off in self.places(a[2]) or self.lack('the offset'):
                if off[0] == 'u': out.add(off); continue
                part = []
                for i in (0, 1):
                    v = one('u', off[1]) if isinstance(off[1], str) else num(*off[1])
                    w = one('u', off[2]) if isinstance(off[2], str) else num(*off[2])
                    base = one('u', ref[2 + i]) if isinstance(ref[2 + i], str) else num(*ref[2 + i])
                    part.append(axis(arith('+', base, arith('+', arith('*', v, num(f[0][i])), arith('*', w, num(f[1][i])))))[:1])
                out |= {(p[0], p[1], p[2], ref[1]) for p in self.spots(*part)}
        self.arrive(e, a[0], out, env)

    def do_GenerateObject(self, a, e, env):
        """(template), (template, new name), (template, place) or (template, new name, place)"""
        tmpl = self.units(a[0]) or self.lack(text_of(e[2][0]))
        names = [x[1] for x in a[1] if x[0] == 's']
        where = self.places(frozenset(x for x in a[1] if x[0] in 'pte')) or self.places(a[2])
        if where: self.note(e, tmpl, where)
        else: self.note(e, tmpl, {('p', u[2], u[3], u[1]) if u[0] == 'e' else u for u in tmpl})
        out = set()
        for u in tmpl:
            if u[0] == 'u': out.add(u); continue
            for n in names or [u[1]]:
                out |= {('e', n, p[1], p[2]) if p[0] == 'p' else ('e', n, p[1], p[1]) for p in where} or {('e', n, u[2], u[3])}
        for u in out:
            if u[0] == 'e' and names: self.put('made', u[1].lower(), one(*u))
        return [frozenset(out)]

    def do_luaGenerateObjects(self, a, e, env):
        u = self.units(self.items(a[0])) or self.lack(text_of(e[2][0]))
        self.note(e, u, {('p', x[2], x[3], x[1]) if x[0] == 'e' else x for x in u})
        return [a[0]]

    do_luaGenerateObjectsDelayed = do_luaGenerateObjects

    def do_SpawnNew(self, a, e, env):
        tabs = [t[1] for t in a[0] if t[0] == 't']
        if not tabs: self.note(e, NONE, self.lack(text_of(e[2][0])))
        for t in tabs:
            where = set()
            group = [m for g in self.get(t, 'groupMembers') if g[0] == 't' for m in self.order(g[1])]
            apart = [x[2] for q in self.get(t, 'excludeRadiusOverride') if q[0] == 't' for x in self.get(q[1], 'formationHorizontal') if x[0] == 'n']
            for area in self.get(t, 'area'):
                if area[0] == 't': where |= self.solved(self.places(self.get(area[1], 'refPos')), self.places(self.get(area[1], 'lookAt')), self.get(area[1], 'distRange'), len(group), max(apart, default=0.0))
            where = where or self.lack('refPos')
            names = [[x[1] for x in self.get(m, 'Name') if x[0] == 's'] or ['?'] for m in group]
            self.note(e, frozenset(('e', n, 'new', 'new') for ns in names for n in ns), where)
            for cb in self.get(t, 'callback'):
                if cb[0] not in 'sf': continue
                for i, ns in enumerate(names):
                    made = frozenset(('e', n, p[1], p[2]) if p[0] == 'p' else ('e', n, p[1], p[1]) for n in ns for p in where)
                    self.put(('arg', cb[1]), str(i), made)
            for u in {('e', n, p[1], p[2]) for ns in names for n in ns for p in where if p[0] == 'p'}: self.put('made', u[1].lower(), one(*u))
        return [NONE]

    def solved(self, where, look, reach, count, apart):
        """SpawnNew puts the group 200..2500 m (or distRange) from refPos, straight towards lookAt, on the first step of 250 m where EVERY unit of it is on the map; when
        there is none, the request stays in the queue for ever (94A140, 941D30, 94C490). The units stand in rows of three, 2.5 x formationHorizontal + 5 m apart, the next
        row 1.5 x formationHorizontal + 5 m further from lookAt (948CC0; larger for very large units). A place that has no step becomes the unit furthest out on the last one"""
        if not self.scene.edge: return where
        beyond = lambda q: max(abs(q[0]) - self.scene.edge[0], abs(q[1]) - self.scene.edge[1])
        low, high = 200.0, 2500.0
        for t in reach:
            if t[0] == 't' and all(len(v) == 1 and min(v)[0] == 'n' for v in (self.get(t[1], 1.0), self.get(t[1], 2.0))): low, high = (min(self.get(t[1], k))[i] for k, i in ((1.0, 1), (2.0, 2)))
        steps = [low + 250 * i for i in range(int(max(0, high - low) // 250) + 1)]
        side = (2.5 * apart + 5) * (0 if count < 2 else 0.5 if count == 2 else 1)
        rows = [(1.5 * apart + 5) * i for i in {0, max(0, (count + 2) // 3 - 1)}]
        out = set()
        for p in where:
            if p[0] != 'p' or isinstance(p[1], str) or isinstance(p[2], str): out.add(p); continue
            own = [l for l in look if l[0] == 'p' and l[3] == p[3]] or list(look)
            if not own or any(l[0] != 'p' or isinstance(l[1], str) or isinstance(l[2], str) for l in own): out.add(p); continue
            for x in p[1]:
                for z in p[2]:
                    for lx, lz in {(a, b) for l in own for a in l[1] for b in l[2]}:
                        way = math.hypot(lx - x, lz - z) or 1.0
                        ux, uz = (lx - x) / way, (lz - z) / way
                        group = [[(x + ux * (s - back) - uz * wide, z + uz * (s - back) + ux * wide) for back in rows for wide in (-side, side)] for s in steps]
                        q = next(((x + ux * s, z + uz * s) for s, g in zip(steps, group) if max(map(beyond, g)) <= 0), None) or max(group[-1], key=beyond)
                        out.add(('p', (q[0], q[0]), (q[1], q[1]), p[3]))
        return thin(frozenset(out))

    def order(self, tid):
        """entries of a table that are tables, in the order of their keys"""
        self.readers[tid, ANY].add(self.cur)
        d = self.heap.get(tid) or {}
        keys = sorted((k for k in d if isinstance(k, float))) + sorted(k for k in d if isinstance(k, tuple)) + [k for k in d if k == ANY]
        return [v[1] for k in keys for v in d[k] if v[0] == 't']

    def do_luaSpawn(self, a, e, env):
        """(template, angle type, target, nearest, farthest, height, angle, angle): the engine draws a place in that sector"""
        out = set()
        for p in self.places(a[2]) or self.lack(text_of(e[2][2])):
            if p[0] == 'u' or isinstance(p[1], str) or isinstance(p[2], str): out.add(p if p[0] == 'u' else ('u', str(p[1]))); continue
            r = hull(x for x, _ in axis(a[3] | a[4])) if a[3] and a[4] else 'no distance'
            if isinstance(r, str): out.add(('u', r)); continue
            box = p[1][0] - r[1], p[1][1] + r[1], p[2][0] - r[1], p[2][1] + r[1]
            if self.scene.edge and max(-box[0], box[1]) <= self.scene.edge[0] and max(-box[2], box[3]) <= self.scene.edge[1]: out.add(p)
            else: out.add(('u', 'drawn by the engine up to %d m from %s, reaches over the edge' % (r[1], p[3] or 'a place')))
        self.note(e, self.units(a[0]), out)
        return [unknown('luaSpawn()')]

    do_Spawn = do_luaSpawnDelayed = do_luaSpawn

    # -- what is reported
    def arrive(self, e, unit, where, env):
        unit = self.units(unit) or self.lack(text_of(e[2][0]))
        self.note(e, unit, where)
        path = path_of(e[2][0])
        if path and path != 'Mission':
            now = set()
            for u in unit:
                if u[0] == 'u': now.add(u); continue
                own = [p for p in where if p[0] == 'p' and p[3] == u[1]] or where
                now |= {('e', u[1], p[1], p[2]) if p[0] == 'p' else ('e', u[1], p[1], p[1]) for p in own}
            env.v[path] = thin(frozenset(now)) if len(now) < 4 * CAP else unknown('too many places')

    def note(self, e, unit, where):
        if self.hits is None: return
        func, by = self.cur if isinstance(self.cur, tuple) else (self.cur, None)
        rec = self.hits.setdefault((e[4], by or 0), dict(line=e[3], call=text_of(e[1]), func=func, unit=set(), where=set(), removed=False,
                                                         by=self.s.clones[func][by] if by else None))
        rec['unit'] |= unit; rec['where'] |= set(where)
        rec['removed'] = rec['removed'] or e[4] in self.meant

    # -- statements; each returns the state after it, or None when the path ends there
    def join(self, a, b):
        if a is None or b is None: return a or b
        out = Env(a.v, a.local | b.local)
        for k in set(a.v) | set(b.v):
            x, y = a.v.get(k), b.v.get(k)
            if x is None or y is None:
                other = b if y is None else a
                if k in out.local and '.' not in k and '[' not in k: v = x or y or NONE
                elif '.' in k or '[' in k: del_ = out.v.pop(k, None); continue
                else: v = (x or y or NONE) | self.get('_G', k)
            else: v = x if x == y else thin(x | y)
            out.v[k] = v
        return out

    def block(self, body, env):
        """a block; names made local in it end with it"""
        outer_local, saved = set(env.local), {}
        place, self.place = self.place, (id(body),)
        for i, s in enumerate(body):
            if s[0] == 'call' and s[1][1][0] == 'name' and s[1][1][1] in MOVES and s[1][2]: self.removal(s[1], body[i + 1:])
            if s[0] == 'local':
                for n in s[1]:
                    if n not in saved: saved[n] = env.v.get(n)
            env = self.step(s, env)
            if env is None: break
        self.place = place
        if env is not None:
            for n, v in saved.items():
                self.forget(env, n)
                if v is None: env.v.pop(n, None)
                else: env.v[n] = v
            env.local = outer_local
        return env

    def removal(self, call, rest):
        unit = text_of(call[2][0])
        for s in rest:
            if s[0] in ('assign', 'local') and unit in [text_of(t) if isinstance(t, tuple) else t for t in s[1]]: return
            if s[0] == 'call' and text_of(s[1][1]) in KILLS and s[1][2] and text_of(s[1][2][0]) == unit: self.meant.add(call[4]); return

    def step(self, s, env):
        k = s[0]
        if k == 'call': self.call(s[1], env); return env
        if k in ('local', 'assign'):
            vals = [self.ev(x, env) for x in s[2][:-1]]
            if s[2]: vals += self.call(s[2][-1], env) if s[2][-1][0] == 'call' else [self.ev(s[2][-1], env)]
            for i, t in enumerate(s[1]):
                v = vals[i] if i < len(vals) else NONE
                if k == 'local': self.forget(env, t); env.local.add(t); env.v[t] = v
                else: self.store(t, v, env)
            return env
        if k == 'if':
            out, rest = None, env
            for cond, body in s[1]:
                self.ev(cond, rest)
                out = self.join(out, self.block(body, self.narrow(rest.copy(), cond, True)))
                rest = self.narrow(rest.copy(), cond, False)
            return self.join(out, self.block(s[2], rest))
        if k == 'do': return self.block(s[1], env)
        if k == 'while':
            self.ev(s[1], env); return self.loop(s[2], env, {}, None)
        if k == 'fornum':
            v = [self.ev(x, env) for x in s[2]]
            ends = v[0] | v[1]
            nums = [a for a in ends if a[0] == 'n']
            bad = why_not(ends)
            it = unknown(sorted(bad)[0]) if bad else num(min(a[1] for a in nums), max(a[2] for a in nums)) if v[0] and v[1] and nums else NONE
            times = next((int(a[2] - a[1]) + 1 for a in it if a[0] == 'n'), None) if len(s[2]) < 3 else None
            return self.loop(s[3], env, {s[1]: it}, times)
        if k == 'forin':
            v = self.ev(s[2][0][2][0], env) if s[2][0][0] == 'call' and s[2][0][2] else self.ev(s[2][0], env)
            keys, times = set(), 0
            for a in v:
                if a[0] != 't': continue
                n = self.count(a[1])
                names = [q for q in self.heap.get(a[1], {}) if isinstance(q, str) and q != ANY]
                keys |= {('s', q) for q in names}
                if n is None: keys.add(('u', 'length of a table')); times = None
                elif n > len(names): keys.add(('n', 1.0, float(n), ''))
                if times is not None and n: times = max(times, n)
            names = dict(zip(s[1], (frozenset(keys), self.items(v)))) if len(s[1]) > 1 else {s[1][0]: frozenset(keys)}
            return self.loop(s[3], env, names, times)
        if k == 'function':
            if s[1] not in self.s.funcs or self.s.funcs[s[1]] is not s[2]:
                self.inline(s[2], env, [self.get(('arg', s[1]), str(i)) for i in range(len(s[2][1]))], s[1])
            return env
        if k == 'return':
            for i, x in enumerate(s[1]):
                for j, v in enumerate(self.call(x, env)[:4] if x[0] == 'call' and i == len(s[1]) - 1 else [self.ev(x, env)]):
                    if self.rets: self.put(('ret', self.rets), str(i + j), v)
            return None
        if k == 'break':
            self.breaks.append(env); return None
        return env

    def loop(self, body, env, names, times):
        """walk the body until nothing changes; as often as it runs when that is known, else a value that keeps changing is not known"""
        outer, self.breaks, start = getattr(self, 'breaks', []), [], env
        self.loops += 1
        limit = min(times or 4, 40)
        for turn in range(limit + 2):
            into = env.copy()
            for n, v in names.items(): self.forget(into, n); into.v[n] = v; into.local.add(n)
            after = self.block(body, into)
            if after is None: break
            for n in names:
                self.forget(after, n); after.v.pop(n, None)
                if n in env.v: after.v[n] = env.v[n]
            after.local = set(env.local)
            new = self.join(env, after)
            if new.v == env.v or times and turn + 1 >= times: env = new; break
            if turn + 1 >= limit:
                for k, v in new.v.items():
                    if v != start.v.get(k) and any(a[0] in 'np' for a in v):
                        new.v[k] = frozenset(a for a in v if a[0] not in 'np') | unknown('changes in a loop')
            env = new
        for b in self.breaks:
            b.local = set(env.local)
            for n in names: b.v.pop(n, None)
            env = self.join(env, b)
        self.breaks = outer
        self.loops -= 1
        return env

    def narrow(self, env, cond, truth):
        """use `name < number`, `name == number` and `unit.Name == "text"`; an empty result is not used"""
        if cond[0] == 'un' and cond[1] == 'not': return self.narrow(env, cond[2], not truth)
        if cond[0] != 'bin': return env
        op, a, b = cond[1:]
        if op == ('and' if truth else 'or'): return self.narrow(self.narrow(env, a, truth), b, truth)
        if b[0] == 'str' and a[0] == 'idx' and a[2] == ('str', 'Name') and path_of(a[1]) and op in ('==', '~='):
            v = self.ev(a[1], env)
            new = frozenset(u for u in v if u[0] != 'e' or (u[1].lower() == b[1].lower()) == ((op == '==') == truth))
            if new: env.v[path_of(a[1])] = new
        if b[0] in ('str', 'nil', 'true', 'false') or not path_of(a): return env
        lim = self.ev(b, env)
        if len(lim) != 1 or min(lim)[0] != 'n' or min(lim)[1] != min(lim)[2]: return env
        if not truth: op = {'==': '~=', '~=': '==', '<': '>=', '>=': '<', '>': '<=', '<=': '>'}.get(op)
        v, c, new = self.ev(a, env), min(lim)[1], set()
        for q in v:
            if q[0] != 'n': new.add(q); continue
            lo, hi = q[1], q[2]
            whole = lo == int(lo) and hi == int(hi) and c == int(c)
            if op == '==': lo, hi = max(lo, c), min(hi, c)
            elif op == '~=' and whole: lo, hi = lo + (lo == c), hi - (hi == c)
            elif op in ('<', '<='): hi = min(hi, c - (whole and op == '<'))
            elif op in ('>', '>='): lo = max(lo, c + (whole and op == '>'))
            if lo <= hi: new.add(('n', lo, hi, q[3]))
        if any(q[0] == 'n' for q in new):
            if a[0] == 'idx' and a[2] in (('str', 'x'), ('str', 'z')) and any(q[0] == 'p' for q in self.ev(a[1], env)): self.store(a, frozenset(new), env)
            else: env.v[path_of(a)] = frozenset(new)
        return env

    def inline(self, f, env, args, name=None):
        env, rets, breaks = env.copy(), self.rets, getattr(self, 'breaks', [])
        self.rets, self.breaks = name, []
        for p, v in zip(f[1], args): self.forget(env, p); env.v[p] = v; env.local.add(p)
        if '...' in f[1]:                                   # Lua 5.0: the rest of the arguments is the table `arg`
            env.v['arg'] = one('t', ('arg', name)); env.local.add('arg'); env.v['...'] = self.get(('arg', name), ANY)
        self.block(f[2], env)
        self.rets, self.breaks = rets, breaks

    def function(self, name, f):
        """name = function, or (function, token of the call it is walked for)"""
        self.cur = name
        self.inline(f, Env(), [one('t', 'Mission') if p == 'this' else self.get(('arg', name), str(i)) for i, p in enumerate(f[1])], name)

    def run(self):
        """round after round over the functions whose input changed; then once more to note the places"""
        self.meant = set()
        units = {None: ('func', [], self.s.top, 0), **self.s.funcs}
        for n, calls in self.s.clones.items(): units.update({(n, tok): self.s.funcs[n] for tok in calls})
        ready = lambda n: n not in self.s.clones or self.heap.get(('arg', n))        # its callers are walked one by one; itself only as a callback
        todo = list(units)
        while todo and self.round < 4 * ROUNDS:
            self.round += 1; self.dirty = set()
            for n in todo:
                if ready(n): self.function(n, units[n])
                else: self.readers[('arg', n), ANY].add(n)
            todo = [n for n in units if n in self.dirty]
        self.hits = {}
        for n, f in units.items():
            if ready(n): self.function(n, f)
        for n, f, _ in self.s.again: self.function(n, f)
        return self.hits


def random_of(w, a, tok):
    if not a[0]: return num(0.0, 32766.0)                                 # whole numbers, not 0..1 (random_use.py)
    span = axis(a[0] | (a[1] or num(0.0)))
    r = hull(x for x, _ in span)
    return unknown(r) if isinstance(r, str) else num(*r)


def each(fn):
    """a function of one number, monotone or given as an interval function"""
    def run(w, a, tok): return frozenset(('n', *sorted(fn(x[1], x[2])), x[3]) if x[0] == 'n' else x for x in a[0] if x[0] in 'nu')
    return run


def least(pick):
    """math.min and math.max; the unit a number came from stays known"""
    def run(w, a, tok):
        out, parts = None, [v for v in a if v]
        for v in parts:
            if out is None: out = v; continue
            out = frozenset(('n', pick(x[1], y[1]), pick(x[2], y[2]), x[3] or y[3]) if x[0] == y[0] == 'n' else x if x[0] == 'u' else y if y[0] == 'u' else ('u', 'min or max') for x in out for y in v)
        return thin(out or NONE)
    return run


def along(w, a, tok):
    """luaMoveCoordinate(place, distance, degrees)"""
    ang = frozenset(('n', math.radians(x[1]), math.radians(x[2]), '') if x[0] == 'n' else x for x in a[2])
    turn = [frozenset(('n', *wave(fn, x[1], x[2]), '') if x[0] == 'n' else x for x in ang) for fn in (math.sin, math.cos)]
    out = set()
    for p in w.places(a[0]):
        if p[0] == 'u': out.add(p); continue
        part = [arith('+', unknown(p[1 + i]) if isinstance(p[1 + i], str) else num(*p[1 + i]), arith('*', a[1], turn[i])) for i in (0, 1)]
        out |= {(q[0], q[1], q[2], p[3]) for q in spots(*map(axis, part))}
    return thin(frozenset(out))


def points(w, a, tok):
    """FillPathPoints(path)"""
    out = set()
    for u in w.units(a[0]):
        pts = w.scene.paths.get(u[1].lower()) if u[0] == 'e' else None
        if pts is None: out.add(u if u[0] == 'u' else ('u', 'path ' + u[1])); continue
        tid = 'path', u[1].lower()
        for i, (x, z) in enumerate(pts, 1): w.put(tid, float(i), one('p', (x, x), (z, z), 'path ' + u[1]))
        out.add(('t', tid))
    return frozenset(out)


def path_point(w, a, tok):
    out = NONE
    for t in points(w, a, tok):
        n = w.count(t[1]) if t[0] == 't' else 0
        if t[0] == 'u': out |= {t}; continue
        for k in a[1] or [('u', '')]:
            key = {'first': (1, 1), 'last': (n, n)}.get(k[1]) if k[0] == 's' else k[1:3] if k[0] == 'n' else ANY
            out |= w.get(t[1], key or ANY)
    return out


def summed(w, a, tok):
    tid = 'sum', tok
    w.put(tid, ANY, NONE.union(*(w.items(v) for v in a)))
    return one('t', tid) if any(a) else NONE


KNOWN = {
    'GetPosition': lambda w, a, t: w.places(a[0]), 'FindEntity': lambda w, a, t: w.units(a[0]), 'luaFindHidden': lambda w, a, t: w.units(a[0]),
    'luaFindEntity': lambda w, a, t: w.units(a[0]), 'tostring': lambda w, a, t: a[0], 'tonumber': lambda w, a, t: a[0],
    'table.getn': lambda w, a, t: w.size(a[0]), 'luaCountTable': lambda w, a, t: w.size(a[0]), 'table.remove': lambda w, a, t: w.items(a[0]),
    'luaRemoveDeadsFromTable': lambda w, a, t: a[0], 'copy_table': lambda w, a, t: a[0], 'luaSortByDistance': lambda w, a, t: a[1], 'luaSumTablesIndex': summed, 'luaSumTables': summed,
    'random': random_of, 'luaRnd': random_of, 'math.random': random_of, 'GetFormationLeader': lambda w, a, t: a[0],
    'luaGetNearestUnitFromTable': lambda w, a, t: w.items(a[1]), 'luaMoveCoordinate': along, 'FillPathPoints': points, 'luaGetPathPoint': path_point,
    'math.floor': each(lambda x, y: (math.floor(x), math.floor(y))), 'math.ceil': each(lambda x, y: (math.ceil(x), math.ceil(y))),
    'luaRound': each(lambda x, y: (round(x), round(y))), 'math.abs': each(lambda x, y: (0.0 if x <= 0 <= y else min(abs(x), abs(y)), max(abs(x), abs(y)))),
    'math.rad': each(lambda x, y: (math.radians(x), math.radians(y))), 'DEG': each(lambda x, y: (math.radians(x), math.radians(y))),
    'luaRAD': each(lambda x, y: (math.radians(x), math.radians(y))), 'math.deg': each(lambda x, y: (math.degrees(x), math.degrees(y))),
    'math.sin': each(lambda x, y: wave(math.sin, x, y)), 'math.cos': each(lambda x, y: wave(math.cos, x, y)),
    'math.min': least(min), 'math.max': least(max), 'math.sqrt': each(lambda x, y: (math.sqrt(max(x, 0)), math.sqrt(max(y, 0)))),
}


# ------------------------------------------------------------------------------------------------ judgement
def shown(i): return i if isinstance(i, str) else '%.0f' % i[0] if i[0] == i[1] else '%.0f..%.0f' % i
def span(parts):
    """(x, z) of places, as one text"""
    parts = [p for p in parts if not isinstance(p[0], str) and not isinstance(p[1], str)]
    return '(%s, %s)' % tuple(shown(hull(p[i] for p in parts)) for i in (0, 1)) if parts else '-'


def judge(rec, scene):
    """[(level, units, start, target, note)] of one call"""
    out = []
    ex, ez = scene.edge
    far = lambda i, e: not isinstance(i, str) and (i[0] < -e or i[1] > e)
    bad = [p for p in rec['where'] if p[0] == 'p' and (far(p[1], ex) or far(p[2], ez))]
    units = {u[1]: u for u in rec['unit'] if u[0] == 'e'}
    names = lambda ns: ', '.join(ns[:6]) + (' +%d' % (len(ns) - 6) if len(ns) > 6 else '') if ns else '?'
    if bad:
        own = sorted({p[3] for p in bad if p[3] in units}) or sorted(units)
        start = span([units[n][2:4] for n in own]) if own else '-'
        over = max(max(-i[0], i[1]) - e for p in bad for i, e in ((p[1], ex), (p[2], ez)) if far(i, e))
        note = '%.0f m out' % over + (': the request waits for ever, nothing comes' if rec['call'] == 'SpawnNew' else ': taken away at once, if its order lets it leave' if over > EXIT_DIST
                                      else ': has to come back in time, if its order lets it leave')
        if any(p[i][0] < p[i][1] for p in bad for i in (1, 2) if not isinstance(p[i], str)): note += ', at the end of the range'
        base = sorted({p[3] for p in bad if p[3] and p[3] not in units})
        if base: note += ', counted from where the scene puts ' + names(base)
        if rec['by']: note += ', called from line %d' % rec['by']
        out.append(('REMOVAL' if rec['removed'] else 'FAIL', names(own), start, span([p[1:3] for p in bad]), note))
    why = {p[1] for p in rec['where'] if p[0] == 'u'} | {i for p in rec['where'] if p[0] == 'p' for i in p[1:3] if isinstance(i, str)}
    if not rec['where']: why = {'no value found for the place'}
    if why: out.append(('UNRESOLVED', names(sorted(units)), '-', '-', '; '.join(sorted(why)[:4])))
    return out


def links(data):
    """{script: [(scene, whether the header's path is there)]}, {scene: script name that is not there}"""
    out, lost = defaultdict(list), []
    scripts = data.names(SCRIPTS, '.lua')
    field = re.compile(r'StageScript\w*\s*=\s*\w+\s+"([^"\n]+)"')
    for rel in data.names(SCENES, '.scn'):
        for v in sorted(set(field.findall(data.text(rel)))):
            path = SCRIPTS + re.sub(r'[\\/]+', '/', v.lower()).removesuffix('.lua') + '.lua'
            if path in data.files or path in data.over: out[path].append((rel, True))
            else: lost.append((rel, path))
    for rel, path in lost:                                                  # copies of a mission folder: the script of that name beside the scene
        twin = SCRIPTS + rel.split('scenes/missions/')[-1].rpartition('/')[0] + '/' + path.rpartition('/')[2]
        if twin in scripts and twin not in out: out[twin].append((rel, False))
    return out, lost


def check(data, allow=(), only='', verbose=False, say=print):
    """prints the lines; returns (counts, exit code)"""
    n, used, began = Counter(), set(), time.time()
    with ThreadPoolExecutor(8) as pool:                                     # opening a file is slow here (virus scanner); reading is not
        list(pool.map(data.text, [r for r in data.files if r.startswith((SCENES, SCRIPTS, 'scripts/global/')) and r.endswith(('.scn', '.lua'))]))
    link, lost = links(data)
    shared = ENTRY | set(re.findall(r'\w+', ' '.join(data.text(r) for r in data.names('scripts/global/', '.lua'))))
    for rel in data.names(SCRIPTS, '.lua'):
        if only and only.lower() not in rel: continue
        text = data.text(rel); data.cache.pop(rel, None)
        script = Script(rel, text)
        n['scripts'] += 1
        n['moves'] += sum(script.calls[c] for c in MOVES); n['spawns'] += sum(script.calls[c] for c in SPAWNS)
        if script.error:
            n['UNRESOLVED'] += 1; say(f'UNRESOLVED {rel}:1 not read: {script.error}'); continue
        if not script.calls: continue
        total, done = sum(script.calls.values()), {}
        if not link.get(rel):
            n['UNRESOLVED'] += total; n['calls unresolved'] += total; n['scripts without a scene'] += 1
            for _, x in sorted(script.placing.items()): say(f'UNRESOLVED {rel}:{x[3]} {x[1][1]} | no scene names this script')
            continue
        for scn, there in link[rel]:
            body = data.text(scn)
            scene = Scene(scn, body)
            where = scn.split('missions/')[-1]
            if not scene.edge:
                n['UNRESOLVED'] += total; n['calls unresolved'] += total; say(f'UNRESOLVED {rel}:1 {total} calls | the scene {where} has no border size'); continue
            alive = script.reached(shared | set(re.findall(r'lua\w+', body)))
            hits = Walker(script, scene).run()
            again = {id(f): line for _, f, line in script.again}
            old = {x[4]: again[id(f)] for _, f, _ in script.again for x in walk(f[2]) if x[0] == 'call' and len(x) == 5}
            moved = defaultdict(set)                                        # units put somewhere: function -> (line, unit)
            for rec in hits.values():
                if rec['call'] in MOVES: moved[rec['func']] |= {(rec['line'], u[1]) for u in rec['unit'] if u[0] == 'e'}
            for (tok, _), rec in sorted(hits.items()):
                lines = judge(rec, scene)
                state = done.setdefault(tok, 'resolved')
                if any(l[0] == 'UNRESOLVED' for l in lines): done[tok] = 'unresolved'
                kind = 'move' if rec['call'] in MOVES else 'spawn'
                f = rec['func'] or '(top)'
                if not lines: lines = [('OK', '-', '-', span([p[1:3] for p in rec['where']]), '')]
                for level, units, start, target, note in lines:
                    if level == 'FAIL':
                        idle = ('defined again at line %d' % old[tok] if tok in old else 'function never named' if rec['func'] and rec['func'] not in alive
                                else 'the scene names a script that is not there' if not there else '')
                        if idle: level, note = 'IDLE', note + ', ' + idle
                        elif rec['call'] == 'GenerateObject' and all(any(l > rec['line'] and n == u[1] for l, n in moved[rec['func']])
                                                                     for u in rec['unit'] if u[0] == 'e'): level = 'PASSING'
                        elif (rel, f) in allow: level, note = 'ALLOWED', note + ', ' + allow[rel, f]; used.add((rel, f))
                    if level != 'OK': n[level] += 1; n[level + ' ' + kind] += 1
                    if level != 'OK' or verbose:
                        say(f"{level} {rel}:{rec['line']} {f} {rec['call']} | {units} | {start} | {target} | +-{scene.edge[0]:.0f}, +-{scene.edge[1]:.0f}"
                            f' | {where}' + (' | ' + note if note else ''))
        n['calls resolved'] += sum(v == 'resolved' for v in done.values()); n['calls unresolved'] += sum(v != 'resolved' for v in done.values())
        if len(done) < total:                                               # code after a return, for one
            n['calls not walked'] += total - len(done); say(f'UNRESOLVED {rel}:1 {total - len(done)} calls in code that is never reached')
    if not only:
        for key in sorted(set(allow) - used): n['STALE'] += 1; say('STALE', *key)
    say('map_edge', dict(n), '%.0f s, processor %.0f s' % (time.time() - began, time.process_time()))
    return n, int(bool(n['FAIL'] or n['STALE'] or not n['scripts']))


def read_allow(path):
    out = {}
    if path.is_file():
        for i, l in enumerate(path.read_text('utf-8').splitlines(), 1):
            if not l.strip() or l.startswith('#'): continue
            c = [x.strip() for x in l.split('\t')]
            if len(c) != 3 or not all(c): raise SystemExit(f'{path}:{i}: script, function, reason')
            out[c[0].lower(), c[1]] = c[2]
    return out


# ------------------------------------------------------------------------------------------------ selftest
def selftest():
    """one small scene, one script per plant; each plant must give its level and nothing else"""
    frame = lambda x, z: f'localframe 1 0 0 0 0 1 0 0 0 0 1 0 {x} 0 {z} 1 ;'
    ent = lambda n, x, z, k='CruiserGen': f'entity "{n}" ({k}) {{\n  {frame(x, z)}\n}}\n'
    scene = ('header {\n  properties {\n    BorderSizeX = F 32000.0000 ;\n    BorderSizeY = F 89000.0000 ;\n    StageScript = S "t\\\\plant" ;\n  }\n}\n'
             + ent('West', -13806, 1200) + ent('East', 9000, -500) + ent('Mark', 15000, 0, 'NavPoint') + ent('Hidden', 0, 0) + ent('Far', 16900, 0))
    head = ('function luaStageInit()\n  Mission.Fleet = {}\n  table.insert(Mission.Fleet, FindEntity("West"))\n'
            '  table.insert(Mission.Fleet, FindEntity("East"))\n  luaPlant()\nend\n')
    move = ('for idx,unit in pairs(Mission.Fleet) do\n  if unit and not unit.Dead then\n    local unitpos = GetPosition(unit)\n'
            '    unitpos.x = unitpos.x %s\n    PutTo(unit, unitpos)\n%s  end\nend\n')
    spawn = 'SpawnNew({["groupMembers"] = {{["Name"] = "Raider"}}, ["area"] = {["refPos"] = %s}, ["callback"] = "luaMade"})'
    toward = spawn.replace('%s}', '{["x"] = %d, ["y"] = 500, ["z"] = 0}, ["lookAt"] = {["x"] = 0, ["y"] = 0, ["z"] = 0}}')
    wide = ('SpawnNew({["groupMembers"] = {{["Name"] = "Raider"}, {["Name"] = "Raider"}, {["Name"] = "Raider"}}, ["area"] = {["refPos"] = {["x"] = %d, ["y"] = 500, ["z"] = 9000}, '
            '["lookAt"] = {["x"] = 15500, ["y"] = 0, ["z"] = 0}}, ["excludeRadiusOverride"] = {["formationHorizontal"] = %d}})')
    plants = [
        ('relative move out', move % ('- 11000', ''), {'FAIL': 1}, '| West | (-13806, 1200) | (-24806, 1200) | +-16000, +-44500'),
        ('relative move just inside', move % ('- 2194', ''), {}, None),
        ('relative move one metre too far', move % ('- 2195', ''), {'FAIL': 1}, '(-16001, 1200)'),
        ('one arm of a random draw', 'local r = random(1,2)\nif r == 1 then\n' + move % ('+ 100', '') + 'else\n' + move % ('+ 11000', '') + 'end\n',
         {'FAIL': 1}, '| East | (9000, -500) | (20000, -500)'),
        ('random offset', move % ('+ random(-1000, 8000)', ''), {'FAIL': 1}, '8000..17000'),
        ('offset through a helper', 'Mission.Step = 9000\nluaShift(FindEntity("East"), Mission.Step)\nend\nfunction luaShift(u, d)\n'
         '  local p = GetPosition(u)\n  p.x = p.x + d\n  PutTo(u, p)\n', {'FAIL': 1}, '(18000, -500)'),
        ('literal out', 'PutTo(FindEntity("East"), {["x"] = 100, ["y"] = 0, ["z"] = -44600})', {'FAIL': 1}, '(100, -44600)'),
        ('place built field by field', 'Mission.P = {}\nMission.P.x = 100\nMission.P.z = -44600\nluaUse()\nend\nfunction luaUse()\n'
         '  PutTo(FindEntity("East"), Mission.P)\n', {'FAIL': 1}, '(100, -44600)'),
        ('literal in', 'PutTo(FindEntity("East"), {["x"] = -16000, ["y"] = 0, ["z"] = 44500})', {}, None),
        ('beside another unit', 'PutRelTo(FindEntity("East"), FindEntity("Mark"), {["x"] = 1500, ["y"] = 0, ["z"] = 0})', {'FAIL': 1}, '(16500, 0)'),
        ('spawn out', spawn % '{["x"] = 17000, ["y"] = 500, ["z"] = 0}', {'FAIL': 1}, '| Raider | - | (17000, 0)'),
        ('spawn too far out for its search', toward % 19000, {'FAIL': 1}, '(16550, 0) | +-16000, +-44500 | t/plant.scn | 550 m out: the request waits for ever'),
        ('spawn out, found on the way in', toward % 18000, {}, None),
        ('spawn out, short range', toward.replace('["lookAt"]', '["distRange"] = {200, 700}, ["lookAt"]') % 18000, {'FAIL': 1}, '(17300, 0)'),
        ('spawn on the map, its group too wide', wide % (15500, 700), {'FAIL': 1}, '| Raider | - | (17255, '),
        ('spawn on the map, a narrow group', wide % (15500, 100), {}, None),
        ('spawn in', spawn % 'GetPosition(FindEntity("Mark"))', {}, None),
        ('spawned unit moved on', spawn % 'GetPosition(FindEntity("Mark"))' + '\nend\nfunction luaMade(u)\n  local p = GetPosition(u)\n'
         '  p.x = p.x + 5000\n  PutTo(u, p)\n', {'FAIL': 1}, '| Raider | (15000, 0) | (20000, 0)'),
        ('GenerateObject out', 'GenerateObject("Hidden", {["x"] = 0, ["y"] = 0, ["z"] = 50000})', {'FAIL': 1}, '(0, 50000)'),
        ('deliberate removal', move % ('- 40000', '    SetDeadMeat(unit)\n'), {'REMOVAL': 1}, '| East, West |'),
        ('another unit is killed', move % ('- 11000', '    Kill(Mission.Other)\n'), {'FAIL': 1}, None),
        ('unresolved unit place', 'local p = GetPosition(GetSelectedUnit())\np.x = p.x + 10\nPutTo(FindEntity("East"), p)', {'UNRESOLVED': 1}, 'GetSelectedUnit()'),
        ('commented code', '--PutTo(FindEntity("East"), {["x"] = 99000, ["y"] = 0, ["z"] = 0})\n--[[\n' + move % ('- 11000', '') + ']]\n', {}, None),
        ('two callers of one helper', 'luaTo(FindEntity("East"), 6000)\nluaTo(FindEntity("West"), 20000)\nend\nfunction luaTo(u, d)\n  local p = GetPosition(u)\n'
         '  p.x = p.x + d\n  PutTo(u, p)\n', {}, None),
        ('kept inside by the script', move.replace('    PutTo', '    if unitpos.x < Mission.Low then unitpos.x = Mission.Low end\n    PutTo') % ('- 11000', '')
         + 'end\nfunction luaStart()\n  Mission.Low = -15000\n', {}, None),
        ('held at the edge by math.min', move.replace('unitpos.x %s', 'math.min(unitpos.x + 11000, 15000)%s') % ('', ''), {}, None),
        ('math.min with too large an end', 'local p = GetPosition(FindEntity("East"))\np.x = math.min(p.x + 11000, 16500)\nPutTo(FindEntity("East"), p)', {'FAIL': 1}, '(16500, -500)'),
        ('made outside, then put inside', 'local u = GenerateObject("Far")\nPutTo(u, GetPosition(FindEntity("Mark")))', {'PASSING': 1}, '| Far |'),
        ('made outside and left there', 'local u = GenerateObject("Far")', {'FAIL': 1}, '900 m out: has to come back'),
        ('function never named', 'end\nfunction luaNever()\n' + move % ('- 11000', ''), {'IDLE': 1}, 'function never named'),
    ]
    levels = ('FAIL', 'REMOVAL', 'PASSING', 'UNRESOLVED', 'IDLE', 'ALLOWED', 'STALE')
    bad = 0

    def case(name, body, want, words, allow=()):
        nonlocal bad
        out = []
        files = {SCENES + 'missions/t/plant.scn': scene, SCRIPTS + 't/plant.lua': head + 'function luaPlant()\n' + body + '\nend\n'}
        n, code = check(enums.Data([], files), dict(allow), say=lambda *a: out.append(' '.join(map(str, a))))
        got = {k: n[k] for k in levels if n[k]}
        ok = got == want and code == int('FAIL' in want or 'STALE' in want) and (not words or any(words in l for l in out))
        if not want and n['calls resolved'] != n['moves'] + n['spawns']: ok = False     # quiet because it was judged, not because it was missed
        bad += not ok
        print('OK  ' if ok else 'BAD ', name, '->', got or 'no finding', '' if ok else (want, words))
        for l in out[:-1]: print('      ' + l)

    for p in plants: case(*p)
    rule = {(SCRIPTS + 't/plant.lua', 'luaPlant'): 'plant'}
    case('allow list', plants[0][1], {'ALLOWED': 1}, 'plant', rule)
    case('stale allow list', plants[1][1], {'STALE': 1}, None, rule)
    print('selftest', 'FAILED %d' % bad if bad else 'passed', len(plants) + 2, 'plants')
    return int(bool(bad))


def main():
    ap = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    ap.add_argument('data', nargs='*', default=[OVERLAY]); ap.add_argument('--game'); ap.add_argument('--repo')
    ap.add_argument('--allow', type=Path, default=HERE / 'map_edge_allow.tsv'); ap.add_argument('--only', default='')
    ap.add_argument('--verbose', action='store_true'); ap.add_argument('--selftest', action='store_true')
    a = ap.parse_args()
    load_repo(a.repo)
    sys.setrecursionlimit(5000)
    if a.selftest: return selftest()
    return check(enums.Data(a.data + [a.game or enums.DEFAULT_GAME]), read_allow(a.allow), a.only, a.verbose)[1]


if __name__ == '__main__':
    sys.exit(main())
