"""mk_ranges.py - how far every class of the game shoots, swims its torpedoes, sends its missiles and sees: the circles of the mission viewer.

  python -B mk_ranges.py [class name or id ...] [--date YYYYMMDD]     a table (all classes with a weapon when none is named); --date: radar of that day
  python -B mk_ranges.py --selftest                                   rules, the rows of the later tables, planted faults, and with a Lua VM (MK_LUA) every table against it
As a module: ranges() -> {class id: row}, of(class id) -> row (zeros for an unknown class), radar_on(class id, scene, unit name) = the surface radar on the day of a mission.
A row, all in ENGINE METRES (the HUD shows metres / 500 as km), 0 = has none:
  gun        longest shell against ships (a plane: its guns), gun2 = the next battery when it reaches less than 0.9 of that, aa = low planes
  torp       how far its torpedo swims at its longest setting (only the computer's tubes have one); torp_ai = where the computer fires it (0.6 of that),
             torp_player = how far it swims from a tube the player fires (the fast setting)
  missile    anti-ship and land attack; sam = against planes
  radar      ships by radar (class table; the day of the mission may shorten it: radar_on), radar_air = planes by radar, sight = a cruiser by eye on a clear day,
  sonar      a submerged boat ahead; for a submarine its hydrophones; size = the factor of ITS size on what others see of it by eye (ReconModifier)
  weapons    [dict(kind, name, n, range, fires, player)]: gun aa torpedo missile sam aam rocket piloted_bomb depth_charge mortar bomb mine;
             n = mounts (a plane: most in one loadout); fires = where the computer opens fire, player = how far it goes for the player:
             both only when they differ from range; bombs and mines have range 0

Why a Lua interpreter in here: the tables of the game are Lua that later files change by functions (one_mode_*.lua, zz_*.lua: loops, copies of a class, loadouts). A reader of
rows (mklib.LuaEval) misses what it does not know, silently. This one runs every file the game runs, in its order (tools/scale_release_stage/mslfx_layer.py autoload):
fundamentals, luamw_init, globals, ship/planeglobals, all of datatables/autoload by name, smartweapons. No VM needed; with one the selftest compares every value.
The rules of the engine (src/x64/clean/own): weapons/shots/flight.cpp deriveRange, deriveTorpedoRange; weapons/guns/unit_guns.cpp shotOf, rebuildGunLists, findAntiAirReach;
weapons/realism.h torpedoReach; weapons/missiles/missile_reach.h; ships/detection.h; ships/radar_date.h. Classes / bullets with "arcade" in the path are the one live set
(autoload/bulletclasses.lua: "ONE GAMEPLAY MODE"); classtables/realistic is not read by the game.
"""
import functools, json, math, os, re, struct, subprocess, sys, tempfile, time

HERE = os.path.dirname(os.path.abspath(__file__))
if HERE not in sys.path: sys.path.insert(0, HERE)
import mklib as M

# ------------------------------------------------------------------------------------------- a small Lua (5.1, what data tables use), in Python
class LuaError(Exception): pass
class _Break(Exception): pass
class _Return(Exception):
    def __init__(s, v): s.v = v


class Scope:
    __slots__ = ('v', 'up')
    def __init__(s, up): s.v = {}; s.up = up


def truth(v): return v is not None and v is not False
def norm(k): return int(k) if type(k) is float and k.is_integer() else k
def first(r): return (r[0] if r else None) if type(r) is list else r


def num(v):
    if type(v) in (int, float): return v
    if type(v) is str:
        try: return int(v, 16) if v.strip().lower().startswith('0x') else float(v)
        except ValueError: pass
    raise LuaError('arithmetic on a %s value' % luatype(v))


def text(v):
    if type(v) is str: return v
    if type(v) in (int, float): return '%.14g' % v
    raise LuaError('concatenation of a %s value' % luatype(v))


def luatype(v):
    if v is None: return 'nil'
    return {bool: 'boolean', int: 'number', float: 'number', str: 'string', dict: 'table'}.get(type(v), 'function')


def border(t):
    n = 0
    while n + 1 in t: n += 1
    return n


def index(t, k):
    if type(t) is dict: return t.get(norm(k))
    if type(t) is str: return LIB['string'].get(k)
    raise LuaError('index %r of a %s value' % (k, luatype(t)))


def setindex(t, k, v):
    if type(t) is not dict: raise LuaError('set index %r of a %s value' % (k, luatype(t)))
    k = norm(k)
    if v is None: t.pop(k, None)
    elif k is None: raise LuaError('table index is nil')
    else: t[k] = v


def call(f, a):
    if not callable(f): raise LuaError('call of a %s value' % luatype(f))
    r = f(*a)
    return r if type(r) is list else [r]


def div(a, b):
    a, b = num(a), num(b)
    return a / b if b else math.nan if a == 0 or a != a else math.copysign(math.inf, a)


def less(a, b):
    if type(a) is str and type(b) is str or type(a) in (int, float) and type(b) in (int, float): return a < b
    raise LuaError('compare %s with %s' % (luatype(a), luatype(b)))


def equal(a, b): return luatype(a) == luatype(b) and (a is b if type(a) is dict else a == b)
BIN = {'+': lambda a, b: num(a) + num(b), '-': lambda a, b: num(a) - num(b), '*': lambda a, b: num(a) * num(b), '/': div, '%': lambda a, b: num(a) % num(b),
       '^': lambda a, b: float(num(a)) ** num(b),
       '..': lambda a, b: text(a) + text(b), '==': equal, '~=': lambda a, b: not equal(a, b), '<': less, '>': lambda a, b: less(b, a), '<=': lambda a, b: not less(b, a),
       '>=': lambda a, b: not less(a, b)}
PRI = {'or': (1, 1), 'and': (2, 2), '<': (3, 3), '>': (3, 3), '<=': (3, 3), '>=': (3, 3), '~=': (3, 3), '==': (3, 3), '..': (5, 4), '+': (6, 6), '-': (6, 6), '*': (7, 7),
       '/': (7, 7), '%': (7, 7), '^': (10, 9)}
END = {'end', 'else', 'elseif', 'until', ''}


class Lua:
    """runs Lua text statement by statement. G = the globals. Tables are dicts with whole numbers as ints. No metatables, no coroutines: a file that needs them says so"""
    def __init__(s, dofile=None):
        s.G = dict(LIB, PC=True)
        s.G['_G'] = s.G; s.G['DoFile'] = s.G['dofile'] = dofile or (lambda rel: s.fail('DoFile of %s' % rel))

    def fail(s, why): raise LuaError(why)

    def run(s, src):
        outer = getattr(s, 't', None), getattr(s, 'p', 0), getattr(s, 'names', None)      # a DoFile inside a file
        s.t = M.lua_tokens(src); s.p = line = 0; s.names = [{'...'}]
        top = Scope(None); top.v['...'] = []
        try:
            while s.t[s.p][0] != 'eof':
                line = s.t[s.p][2]; s.stat()(top)
        except _Return: pass
        except LuaError as e: raise LuaError('line %d: %s' % (line, e)) from None
        finally: s.t, s.p, s.names = outer

    # ---- tokens
    def peek(s): t = s.t[s.p]; return t[1] if t[0] in ('name', 'op', 'eof') else None
    def next(s): t = s.t[s.p]; s.p += t[0] != 'eof'; return t
    def take(s, v):
        if s.peek() != v: return False
        s.p += 1; return True
    def want(s, v):
        if not s.take(v): raise LuaError('%s expected near %r (line %d)' % (v, s.t[s.p][1], s.t[s.p][2]))
    def name(s):
        k, v, ln = s.next()
        if k != 'name': raise LuaError('name expected near %r (line %d)' % (v, ln))
        return v

    # ---- statements: each gives f(scope)
    def block(s, *declare):
        s.names.append(set(declare)); body = []
        while s.peek() not in END: body.append(s.stat())
        s.names.pop()
        def f(up, **v):
            sc = Scope(up); sc.v.update(v)
            for b in body: b(sc)
        f.body = body
        return f

    def stat(s):
        w = s.peek()
        if w == ';': s.p += 1; return lambda sc: None
        if w == 'local':
            s.p += 1
            if s.take('function'):
                n = s.name(); s.names[-1].add(n); g = s.func()
                def f(sc): sc.v[n] = None; sc.v[n] = g(sc)
                return f
            ns = [s.name()]
            while s.take(','): ns.append(s.name())
            es = s.exprs() if s.take('=') else []
            s.names[-1].update(ns)
            def f(sc): v = values(es, sc); sc.v.update(zip(ns, v + [None] * len(ns)))
            return f
        if w == 'function':
            s.p += 1; target = s.var(s.name()); me = ()
            while s.peek() in ('.', ':'): me = ('self',) if s.next()[1] == ':' else (); target = field(target[0], const(s.name()))
            g = s.func(*me); return lambda sc: target[1](sc, g(sc))
        if w == 'if':
            s.p += 1; arms = []; other = None
            while True:
                c = s.expr(); s.want('then'); arms.append((c, s.block())); e = s.next()[1]
                if e == 'elseif': continue
                if e == 'else': other = s.block(); s.want('end')
                break
            def f(sc):
                for c, b in arms:
                    if truth(first(c(sc))): return b(sc)
                if other: other(sc)
            return f
        if w == 'do': s.p += 1; b = s.block(); s.want('end'); return b
        if w == 'while':
            s.p += 1; c = s.expr(); s.want('do'); b = s.block(); s.want('end')
            def f(sc):
                try:
                    while truth(first(c(sc))): b(sc)
                except _Break: pass
            return f
        if w == 'repeat':
            s.p += 1; s.names.append(set()); body = []
            while s.peek() not in END: body.append(s.stat())
            s.want('until'); c = s.expr(); s.names.pop()
            def f(sc):
                try:
                    while True:
                        i = Scope(sc)
                        for b in body: b(i)
                        if truth(first(c(i))): return
                except _Break: pass
            return f
        if w == 'for': s.p += 1; return s.loop()
        if w == 'return':
            s.p += 1; es = [] if s.peek() in END | {';'} else s.exprs()
            def f(sc): raise _Return(values(es, sc))
            return f
        if w == 'break':
            s.p += 1
            def f(sc): raise _Break
            return f
        e = s.suffixed()
        if s.peek() in ('=', ','):
            ts = [e]
            while s.take(','): ts.append(s.suffixed())
            s.want('=')
            if any(t[1] is None for t in ts): raise LuaError('cannot assign')
            es = s.exprs()
            if len(ts) == len(es) == 1:
                put, x = ts[0][1], es[0]; return lambda sc: put(sc, first(x(sc)))
            def f(sc):
                for t, v in zip(ts, values(es, sc) + [None] * len(ts)): t[1](sc, v)
            return f
        if not e[2]: raise LuaError('syntax error near %r (line %d)' % (s.t[s.p][1], s.t[s.p][2]))
        return e[0]

    def loop(s):
        ns = [s.name()]
        if s.take('='):
            es = s.exprs(); s.want('do'); b = s.block(*ns); s.want('end'); n = ns[0]
            def f(sc):
                a, z, d = (values(es, sc) + [1])[:3]; i = num(a); z = num(z); d = num(d)
                try:
                    while i <= z if d > 0 else i >= z: b(sc, **{n: i}); i += d
                except _Break: pass
            return f
        while s.take(','): ns.append(s.name())
        s.want('in'); es = s.exprs(); s.want('do'); b = s.block(*ns); s.want('end')
        def f(sc):
            step, state, k = (values(es, sc) + [None] * 3)[:3]
            try:
                while True:
                    v = call(step, [state, k]) + [None] * len(ns); k = v[0]
                    if k is None: return
                    b(sc, **dict(zip(ns, v)))
            except _Break: pass
        return f

    def func(s, *me):
        s.want('('); ps = list(me); dots = False
        while not s.take(')'):
            if s.take('...'): dots = True
            else: ps.append(s.name())
            s.take(',')
        b = s.block(*ps, '...', *(['arg'] if dots else [])); s.want('end')
        def make(sc):
            def f(*a):
                more = list(a[len(ps):]) if dots else []
                v = dict(zip(ps, list(a) + [None] * len(ps))); v['...'] = more
                if dots: v['arg'] = dict({i + 1: x for i, x in enumerate(more) if x is not None}, n=len(more))      # Lua 5.0 style, the game's libraries use it
                try: b(sc, **v)
                except _Return as r: return r.v
                return []
            return f
        return make

    # ---- expressions: f(scope) gives a value, or a list of values for a call and `...`
    def exprs(s):
        es = [s.expr()]
        while s.take(','): es.append(s.expr())
        return es

    def expr(s, limit=0):
        w = s.peek()
        if w in ('-', 'not', '#') and s.t[s.p][0] != 'str':
            s.p += 1; e = s.expr(8)
            a = (lambda sc: -num(first(e(sc)))) if w == '-' else (lambda sc: not truth(first(e(sc)))) if w == 'not' else (lambda sc: size(first(e(sc))))
        else: a = s.simple()
        while (o := s.peek()) in PRI and PRI[o][0] > limit: s.p += 1; a = binary(o, a, s.expr(PRI[o][1]))
        return a

    def simple(s):
        k, v, ln = s.t[s.p]
        if k == 'num': s.p += 1; return const(int(v, 0) if v[:2] in ('0x', '0X') else norm(float(v)))
        if k == 'str': s.p += 1; return const(M.LuaEval.prim(_One(k, v)))
        if v in ('nil', 'true', 'false'): s.p += 1; return const({'nil': None, 'true': True, 'false': False}[v])
        if v == '...': s.p += 1; return s.var('...')[0]
        if v == '{': s.p += 1; return s.table()
        if v == 'function': s.p += 1; return s.func()
        return s.suffixed()[0]

    def table(s):
        items = []; n = 1; last = None
        while not s.take('}'):
            if last: items.append((const(n), last)); n += 1; last = None
            if s.take('['): k = s.expr(); s.want(']'); s.want('='); items.append((k, s.expr()))
            elif s.t[s.p][0] == 'name' and s.t[s.p + 1][1] == '=' and s.t[s.p + 1][0] == 'op': k = const(s.name()); s.p += 1; items.append((k, s.expr()))
            else: last = s.expr()
            if s.peek() == '}': continue
            if not (s.take(',') or s.take(';')): raise LuaError('} expected near %r (line %d)' % (s.t[s.p][1], s.t[s.p][2]))
        def f(sc):
            t = {}
            for k, v in items: setindex(t, first(k(sc)), first(v(sc)))
            if last:
                r = last(sc)
                for i, v in enumerate(r if type(r) is list else [r]): setindex(t, n + i, v)
            return t
        return f

    def var(s, n):
        for hops, names in enumerate(reversed(s.names)):
            if n in names:
                def at(sc):
                    for _ in range(hops): sc = sc.up
                    return sc.v
                return (lambda sc: at(sc).get(n)), (lambda sc, v: at(sc).__setitem__(n, v)), False
        G = s.G
        return (lambda sc: G.get(n)), (lambda sc, v: setindex(G, n, v)), False

    def suffixed(s):
        """(get, set or None, is a call)"""
        if s.take('('): e = s.expr(); s.want(')'); v = ((lambda sc: first(e(sc))), None, False)
        else: v = s.var(s.name())
        while True:
            w = s.peek(); k = s.t[s.p][0]
            if w == '.': s.p += 1; v = field(v[0], const(s.name()))
            elif w == '[': s.p += 1; e = s.expr(); s.want(']'); v = field(v[0], e)
            elif w in ('(', '{') or k == 'str': v = (calling(v[0], None, s.args()), None, True)
            elif w == ':': s.p += 1; n = s.name(); v = (calling(v[0], n, s.args()), None, True)
            else: return v

    def args(s):
        if s.peek() != '(': return [s.simple()]
        s.p += 1
        if s.take(')'): return []
        es = s.exprs(); s.want(')'); return es


class _One:
    """one token for LuaEval.prim: its reading of a string"""
    def __init__(s, k, v): s.x = (k, v, 0)
    def nxt(s): return s.x


def const(v): return lambda sc: v
def size(v): return border(v) if type(v) is dict else len(text(v))


def values(es, sc):
    if not es: return []
    out = [first(e(sc)) for e in es[:-1]]; r = es[-1](sc)
    return out + r if type(r) is list else out + [r]


def binary(o, a, b):
    if o == 'and': return lambda sc: first(b(sc)) if truth(v := first(a(sc))) else v
    if o == 'or': return lambda sc: v if truth(v := first(a(sc))) else first(b(sc))
    f = BIN[o]; return lambda sc: f(first(a(sc)), first(b(sc)))


def field(t, k):
    return (lambda sc: index(first(t(sc)), first(k(sc)))), (lambda sc, v: setindex(first(t(sc)), first(k(sc)), v)), False


def calling(f, method, args):
    if method is None: return lambda sc: call(first(f(sc)), values(args, sc))
    def g(sc): o = first(f(sc)); return call(index(o, method), [o] + values(args, sc))
    return g


def lua_next(t, k=None):
    ks = list(t)
    i = 0 if k is None else ks.index(norm(k)) + 1
    return [ks[i], t[ks[i]]] if i < len(ks) else [None]


def lua_pairs(t):
    if type(t) is not dict: raise LuaError('pairs of a %s value' % luatype(t))
    it = iter(list(t))
    def step(*_):
        for k in it:
            if k in t: return [k, t[k]]
        return [None]
    return [step, t, None]


def lua_ipairs(t):
    def step(t, i): v = index(t, i + 1); return [None] if v is None else [i + 1, v]
    return [step, t, 0]


def lua_error(v=None, *_): raise LuaError(str(v))
def lua_assert(*a): return list(a) if a and truth(a[0]) else lua_error(a[1] if len(a) > 1 else 'assertion failed!')
def lua_pcall(f, *a):
    try: return [True] + call(f, list(a))
    except LuaError as e: return [False, str(e)]
def lua_insert(t, a, *b):
    if not b: t[border(t) + 1] = a; return []
    n = border(t)
    for i in range(n, int(a) - 1, -1): t[i + 1] = t[i]
    t[int(a)] = b[0]; return []
def lua_remove(t, i=None):
    n = border(t); i = n if i is None else int(i); v = t.get(i)
    for j in range(i, n): t[j] = t[j + 1]
    t.pop(n, None); return v
def lua_tonumber(v, base=10):
    try: return norm(num(v) if base == 10 else int(v, int(base)))
    except (LuaError, ValueError): return None
def lua_tostring(v):
    if v is None or type(v) is bool: return {None: 'nil', True: 'true', False: 'false'}[v]
    return text(v) if type(v) in (int, float, str) else '%s: %x' % (luatype(v), id(v))


def pattern(p):
    """a Lua pattern as a Python one: classes, sets, * + - ?, ( ), ^ $; %b and %f are not there"""
    cls = {'a': 'a-zA-Z', 'd': '0-9', 'l': 'a-z', 'u': 'A-Z', 's': r'\s', 'w': 'a-zA-Z0-9', 'p': re.escape('!"#$%&\'()*+,-./:;<=>?@[\\]^_`{|}~'), 'x': '0-9a-fA-F'}
    out, i, inset = '', 0, False
    while i < len(p):
        c = p[i]
        if c == '%':
            i += 1; c = p[i:i + 1]
            if c.lower() in cls and not (inset and c.isupper()): out += cls[c] if inset else '[%s%s]' % ('^' if c.isupper() else '', cls[c.lower()])
            elif c.isalnum() or not c: raise LuaError('pattern %r' % p)
            else: out += re.escape(c)
        elif inset: inset = c != ']'; out += c if c in ']-^' else re.escape(c)
        elif c == '[': inset = True; out += c
        elif c == '-': out += '*?'
        elif c in '.()*+?' or c == '^' and i == 0 or c == '$' and i == len(p) - 1: out += c
        else: out += re.escape(c)
        i += 1
    return re.compile(out, re.S)


def caught(m): return list(m.groups()) if m.re.groups else [m.group(0)]
def lua_gsub(t, p, r, n=None):
    def one(m):
        part = lambda k: (m.group(0) if k[1] == '0' or not m.re.groups else m.group(int(k[1]))) if k[1].isdigit() else k[1]
        v = first(call(r, caught(m))) if callable(r) else r.get(caught(m)[0]) if type(r) is dict else re.sub(r'%(.)', part, text(r))
        return text(v) if truth(v) else m.group(0)
    return list(pattern(p).subn(one, text(t), int(n or 0)))
def lua_find(t, p, start=1, plain=None):
    if truth(plain): i = t.find(p, int(start) - 1); return [i + 1, i + len(p)] if i >= 0 else None
    m = pattern(p).search(text(t), int(start) - 1); return [m.start() + 1, m.end()] + list(m.groups()) if m else None
def lua_match(t, p, start=1): m = pattern(p).search(text(t), int(start) - 1); return caught(m) if m else None
def lua_sub(t, i, j=-1): t = text(t); n = len(t); i = int(i); j = int(j); i = max(n + i + 1, 1) if i < 0 else max(i, 1); return t[i - 1:n + j + 1 if j < 0 else j]
def lua_sort(t, f=None):
    v = [t[i + 1] for i in range(border(t))]; lt = (lambda a, b: truth(first(call(f, [a, b])))) if f else less
    v.sort(key=functools.cmp_to_key(lambda a, b: -1 if lt(a, b) else 1 if lt(b, a) else 0)); t.update({i + 1: x for i, x in enumerate(v)}); return []


LIB = {'pairs': lua_pairs, 'ipairs': lua_ipairs, 'next': lua_next, 'type': luatype, 'tostring': lua_tostring, 'tonumber': lua_tonumber, 'error': lua_error,
       'assert': lua_assert, 'pcall': lua_pcall,
       'print': lambda *a: [], 'unpack': lambda t: [t[i + 1] for i in range(border(t))], 'select': lambda n, *a: len(a) if n == '#' else list(a[int(n) - 1:]),
       'rawget': index,
       'math': {k: (lambda f: lambda *a: norm(float(f(*map(num, a)))))(getattr(math, k)) for k in ('sqrt', 'sin', 'cos', 'tan', 'asin', 'acos', 'atan', 'atan2', 'exp',
                 'log', 'floor', 'ceil', 'pow', 'fmod')},
       'string': {'lower': lambda t: text(t).lower(), 'upper': lambda t: text(t).upper(), 'len': lambda t: len(text(t)), 'sub': lua_sub, 'gsub': lua_gsub,
                  'find': lua_find, 'match': lua_match,
                  'rep': lambda t, n: text(t) * int(n), 'byte': lambda t, i=1: ord(t[int(i) - 1]) if t else None,
                   'format': lambda f, *a: re.sub(r'%i', '%d', f) % tuple(int(x) if type(x) is float and x.is_integer() else x for x in a)},
       'table': {'getn': border, 'insert': lua_insert, 'remove': lua_remove, 'sort': lua_sort,
                  'concat': lambda t, sep='', *_: sep.join(text(t[i + 1]) for i in range(border(t)))}}
LIB['math'].update(pi=math.pi, huge=math.inf, abs=lambda v: abs(num(v)), min=lambda *a: min(map(num, a)), max=lambda *a: max(map(num, a)),
                   rad=lambda v: math.radians(num(v)), deg=lambda v: math.degrees(num(v)),
                   mod=lambda a, b: math.fmod(num(a), num(b)), random=lambda *a: a[0] if a else 0.5, randomseed=lambda *a: [])


# ------------------------------------------------------------------------------------------- the tables of the game
DT = 'scripts/datatables/'
AUTO = DT + 'autoload'
FIRST = ['scripts/fundamentals.lua', 'scripts/global/luamw_init.lua', DT + 'globals.lua', DT + 'shipglobals.lua', DT + 'planeglobals.lua']
SMART = 'scripts/global/smartweapons.lua'
VERSION = 'r3'                                                                   # of the rules below; goes into the key of the cache


def order():
    """the files as the game runs them: the folder autoload by name, without case (MissionLua_RunScriptFolder)"""
    names = set()
    for base in ([M.STAGE / 'overlay'] if M.STAGE else []) + [M.GAME]:
        p = M.game_path(AUTO, base)
        if p: names |= {f.lower() for f in os.listdir(p) if f.lower().endswith('.lua')}
    return FIRST + [AUTO + '/' + n for n in sorted(names)] + [SMART]


class Tables:
    """every table after all files ran. G = the globals, files = what was read, faults = files that stopped (the game drops the rest of such a file too).
    skip, swap: for the planted faults of the selftest"""
    def __init__(s, skip=None, swap=None):
        s.files, s.faults, s.lua = [], [], Lua(s.dofile)
        s.skip, s.G = skip and re.compile(skip), s.lua.G
        for rel in (swap or list)(order()):
            try: s.dofile(rel)
            except LuaError as e: s.faults.append('%s: %s' % (rel, e))
        s.vehicles, s.devices, s.bullets, s.recon = (s.G.get(n) or {} for n in ('VehicleClass', 'DeviceClass', 'Bullets', 'ReconClass'))
        s.long = {k: v.get('Long') for k, v in (s.G.get('TorpedoSettings') or {}).items()}

    def dofile(s, rel, *_):
        rel = rel.replace('\\', '/').lower(); p = M.game_path(rel)
        if rel not in s.files: s.files.append(rel)
        if s.skip and s.skip.search(rel): return []
        if not p: raise LuaError('no file ' + rel)
        s.lua.run(M.read_text(p)); return []


# ------------------------------------------------------------------------------------------- how far: the rules of the engine
SHELL_FUNCTIONS = ('LIGHTARTILLERY', 'MEDIUMARTILLERY', 'HEAVYARTILLERY', 'LIGHTARTILLERYFLAK', 'PLANEGUN')      # unit_guns.cpp isArtillery, and the guns of a plane
CHARGE, OTHER = 240.0, 3000.0                                                    # flight.cpp kDepthChargeRange; kOtherRange = ai/ranges.h fightMetres
TORPEDO_SHARE, ASM_SHARE, SAM_SHARE = 0.6, 0.85, 6500 / 7200                     # flight.cpp deriveTorpedoRange; missile_reach.h kAntiShipMargin, kSamMargin
GATED = (970, 972, 980, 981, 983)                                                # missile_reach.h kRealismRows: the ship missiles whose crew asks that table
DUMMY = 20.0                                                                     # a "gun" that shoots less far is a launcher lid or a script's trigger (bullet 197: 1 m)
SECOND = 0.9                                                                     # gun2: the longest gun below this share of the main battery
SHIPS = {'BattleShip', 'Cruiser', 'Destroyer', 'MotherShip', 'Submarine', 'TorpedoBoat', 'Cargo', 'LandingShip'}
KEYS = ('gun', 'gun2', 'aa', 'torp', 'torp_ai', 'torp_player', 'missile', 'sam', 'radar', 'radar_air', 'sight', 'sonar')


def f(t, k, d=0.0): v = (t or {}).get(k); return float(v) if type(v) in (int, float) else d


def ammunition(dev):
    """bullet ids in the order of the engine's list: it walks the table with next() and packs what it finds (weapon_more5_g.h), so a gun with [2] alone fires that first"""
    b = dev.get('Bullet') or {}
    return [(b[k] or {}).get('Bullet') for k in sorted(b)]


def shot_range(T, dev, slot):
    """(kind, range, fires, player) of ammunition `slot` (0 = first) of a device, None for nothing that counts. fires, player: only where they differ"""
    ids = ammunition(dev); i = ids[slot] if slot < len(ids) else None; b = T.bullets.get(i); fn = dev.get('Function')
    if not b: return None
    typ, given, plane = b.get('Type'), f(b, 'Range'), fn == 'BOMBPLATFORM'
    if typ == 'Artillery': r = given
    elif typ in ('Bullet', 'Flak'): r = given or f(b, 'V0') * f(b, 'FlyTime')     # deriveRange: seconds x speed
    elif typ == 'Torpedo':
        fast, slow = (f(x, 'WaterTravelSpeed') * f(x, 'FlyTime') for x in (b, {} if plane else T.bullets.get(T.long.get(i)) or {}))
        return 'torpedo', max(fast, slow), max(fast, slow) * TORPEDO_SHARE, fast   # realism.h torpedoReach: long only from a ship's own crew
    elif typ == 'Rocket':                                                         # speeds up to VMax, dies after FlyTime (its plane's own speed is not counted)
        v, a, s = f(b, 'VMax'), f(b, 'Acceleration'), f(b, 'FlyTime')
        return 'rocket', min(OTHER, v * s - v * v / (2 * a) if a and v / a < s else a * s * s / 2)
    elif b.get('KamikazePlaneClass'): return missile(T, b['KamikazePlaneClass'], given)
    elif typ == 'Depthcharge': return ('depth_charge', 0.0) if plane else ('mortar' if fn == 'DEPTHCHARGELAUNCHER' else 'depth_charge', CHARGE)
    elif typ in ('Bomb', 'WaterMine'): return 'bomb' if typ == 'Bomb' else 'mine', 0.0
    else: return None                                                             # paratroops, targets, a boat's midget
    if r < DUMMY: return None
    return 'gun' if fn in SHELL_FUNCTIONS and slot == 0 else 'aa', r


def missile(T, vehicle, given=0.0):
    """smartweapons.lua guides it: SmartMissile.range (search and flight end there), SAM flightRange, AAM lock range; the launcher's own Range is the engine's limit"""
    ship, sam, aam = ((T.G.get(n) or {}).get(vehicle) for n in ('SmartMissile', 'SmartSamProfiles', 'SmartAamFlights'))
    least = lambda r: min(r, given) if given else r
    if ship: r = least(f(ship, 'range')); return ('missile', r, r * ASM_SHARE) if vehicle in GATED else ('missile', r)
    if sam: r = least(f(sam, 'flightRange')); return 'sam', r, r * SAM_SHARE
    if aam: return 'aam', least(f(aam, 'range', AAM_LOCK.get(vehicle, OTHER)))
    return ('aam', given) if given else ('piloted_bomb', OTHER)       # no guidance table: a stock bomb with a pilot, held for kOtherRange


AAM_LOCK = {1010: 2200.0, 1011: 3800.0, 1029: 4500.0}                             # weapons/missiles/aam_lock.h kAirToAir (the selftest compares)


def weapons_of(T, cid, v):
    """[dict(kind, name, n, range, fires, player)], the longest first. A place with DefaultGun is a hard point: what hangs there says Equipments[loadout][place].Platform"""
    fixed, sets = [], []
    for p in (v.get('Platforms') or {}).values():
        if type(p) is dict and 'DefaultGun' not in p: fixed += [g for g in (p.get('Gun') or {}).values()]
    for load in (v.get('Equipments') or {}).values():
        if type(load) is dict: sets.append([x.get('Platform') for x in load.values() if type(x) is dict])
    rows = {}
    for load in sets or [[]]:
        count = {}
        for g in fixed + load:
            dev = T.devices.get(g)
            # unit_guns.cpp shotOf: only a dual purpose gun has a second kind of ammunition for planes
            for slot in (0, 1) if dev and dev.get('Function') == 'LIGHTARTILLERYFLAK' else (0,) if dev else ():
                w = shot_range(T, dev, slot)
                if w: k = w[0], str(dev.get('Comment') or dev.get('Name') or g), *(round(x) for x in (*w[1:], *[w[1]] * (4 - len(w)))); count[k] = count.get(k, 0) + 1
        for k, n in count.items(): rows[k] = max(n, rows.get(k, 0))
    boat = (T.G.get('SmartSub') or {}).get(cid)                                   # missiles a script launches: no gun, no bullet
    if boat:
        w = missile(T, boat.get('missile')); r = round(w[1])
        rows[(w[0], str((T.G['SmartMissile'].get(boat.get('missile')) or {}).get('name')), r, r, r)] = int(f(boat, 'magazine', 1))
    out = [dict(kind=k, name=name, n=n, range=r, **{a: x for a, x in (('fires', fires), ('player', player)) if x != r})
           for (k, name, r, fires, player), n in rows.items()]
    return sorted(out, key=lambda w: (-w['range'], w['kind'], w['name']))


def sensors(T, v):
    """the recon pass keeps a target while distance <= Dist x its size (ships/detection.h):
    Dist of Details[state of the observer][state of the subject], RawType 0 eye, 1 radar, 2 sonar.
    GUIRange next to it is only the ring the map draws"""
    out = dict(radar=0.0, radar_air=0.0, sight=0.0, sonar=0.0)
    for state in ((T.recon.get(v.get('ReconClass')) or {}).get('Details') or {}).values():
        for subject, rows in state.items():
            if subject == 'GUIRange': continue
            for e in rows.values():
                raw, dist = e.get('RawType'), f(e, 'Dist')
                k = 'sonar' if raw == 2 else {(1, 'SubjectSurface'): 'radar', (1, 'SubjectAir'): 'radar_air', (0, 'SubjectSurface'): 'sight'}.get((raw, subject))
                if k: out[k] = max(out[k], dist)
    return out


@functools.lru_cache(maxsize=None)
def keel(mesh):
    """metres of the hull under the water line, as draftOf in ai/helm_law.cpp: the lowest point of the model's box, 3 to 12; None: no such model"""
    p = M.game_path(str(mesh or '').replace('\\', '/')) if mesh else None
    if not p: return None
    with open(p, 'rb') as h: b = h.read(4096)
    j = b.find(b'BoundingBox')
    if j < 0 or j + 39 > len(b): return None
    low = min(struct.unpack_from('<6f', b, j + 15)[1::3]); return round(min(12.0, max(3.0, -low if low < 0 else 6.0)), 1)


def row_of(T, cid, v):
    w = weapons_of(T, cid, v)
    most = lambda kind, key='range', below=math.inf: max([x.get(key, x['range']) for x in w if x['kind'] == kind and x['range'] < below], default=0)
    gun = most('gun')
    r = dict(gun=gun, gun2=most('gun', below=SECOND * gun), aa=most('aa'), torp=most('torpedo'), torp_ai=most('torpedo', 'fires'), torp_player=most('torpedo', 'player'),
             missile=most('missile'), sam=most('sam'))
    r.update({k: round(x) for k, x in sensors(T, v).items()})
    if v.get('Type') in SHIPS: r['draft'] = keel(v.get('Mesh'))
    return dict(r, size=f(v, 'ReconModifier', 1.0), type=v.get('Type'), name=v.get('Comment') or v.get('Name'), weapons=w)


def build(T): return {int(i): row_of(T, i, v) for i, v in T.vehicles.items() if type(v) is dict and type(i) is int}


def key_of(files): return '%s|%s|%s|%s' % (VERSION, M.GAME, M.STAGE, M._srcs_key(files))


@functools.lru_cache(maxsize=1)
def ranges(verbose=False):
    """{class id: row} for every class of VehicleClass; cached in cache/ranges.json (key = place, sizes and times of all files that were read)"""
    cp = M.CACHE / 'ranges.json'
    try:
        d = json.load(open(cp, encoding='utf-8'))
        if d['order'] == order() and d['key'] == key_of(d['files']): return {int(k): v for k, v in d['classes'].items()}
    except (OSError, ValueError, KeyError): pass
    if verbose: print('mk_ranges: running the class tables (once; cached in %s)' % cp, file=sys.stderr)
    for _ in (1, 2):                                                              # a fault may be a file just being written or bad memory: once more
        start = time.time(); T = Tables(); out = build(T)
        if not T.faults: break
    for x in T.faults: print('mk_ranges: %s (the rest of that file does not count, as in the game)' % x, file=sys.stderr)
    seen = [os.stat(p) for p in map(M.game_path, T.files) if p]
    if not T.faults and max(max(s.st_mtime, s.st_ctime) for s in seen) < start:   # never keep a doubtful table, or one of files that changed meanwhile
        M.CACHE.mkdir(parents=True, exist_ok=True)
        M.save_cache(cp, dict(key=key_of(T.files), order=order(), files=T.files, classes=out), separators=(',', ':'))
    return out


def of(class_id):
    try: r = ranges().get(int(class_id))
    except (TypeError, ValueError): r = None
    return r or dict({k: 0 for k in KEYS}, size=1.0, type=None, name=None, weapons=[])


# ------------------------------------------------------------------------------------------- the radar on the day of the battle ([realism] radar_date=1)
@functools.lru_cache(maxsize=1)
def radar_dates():
    """the tables of ships/radar_date.h and mission_dates.h, read from the source (one home): steps, families, ships with the better set, {scene: day}"""
    own = os.path.join(os.path.dirname(os.path.dirname(HERE)), 'src', 'x64', 'clean', 'own', 'ships')
    try: a, b = (re.sub(r'//[^\n]*', '', open(os.path.join(own, n), encoding='utf-8').read()) for n in ('radar_date.h', 'mission_dates.h'))
    except OSError: return [], {}, set(), {}
    steps = [(x, int(d), math.inf if m == 'kNoLimit' else float(m.rstrip('f'))) for x, d, m in re.findall(r'\{(k\w+),\s*(\d{8}),\s*(kNoLimit|[\d.]+f)\}', a)]
    family = {int(i): x for i, x in re.findall(r'\{(\d+), (k\w+)\}', a)}
    return steps, family, set(re.findall(r'\{"([^"]+)", "([^"]+)"\}', a)), {s: int(d) for s, d in re.findall(r'\{"([^"]+)", (\d+)\}', b)}


def scene_key(scene): return re.sub(r'^universe/scenes/|\.scn$', '', str(scene or '').replace('\\', '/').lower())
def day_of(scene): return radar_dates()[3].get(scene_key(scene), 0)


def radar_on(class_id, scene=None, name=None, date=None):
    """metres: the surface radar of the class in this mission (scene file, name of the unit in it) or on a day YYYYMMDD; without a day the range of the class"""
    r = of(class_id)['radar']; steps, family, better, _ = radar_dates()
    date = date or day_of(scene); fam = family.get(int(class_id))
    if not r or not date or fam in (None, 'kLater') or (scene_key(scene), name) in better: return r
    return min(r, max([(d, m) for x, d, m in steps if x == fam and d <= date], default=(0, 0))[1])


# ------------------------------------------------------------------------------------------- the selftest
ROW_FIELDS = 'Range|FlyTime|WaterTravelSpeed|V0|VMax|Acceleration|ReconClass|ReconModifier'


def written():
    """what the later tables say, read as plain text without the interpreter: {(table, id, field): value}, in the order of the game, the last row wins"""
    want = {}
    def scan(rel):
        p = M.game_path(rel)
        if not p: return
        t = re.sub(r'--[^\n]*', '', M.read_text(p))
        if rel.endswith('/vehicleclasses.lua'): return                            # the base table has no rows
        home = {n: 'vehicles' if 'VehicleClass' in body else 'bullets' for n, body in re.findall(r'local function (\w+)\(id, k, v\)([^\n]*)', t)}
        for m in re.finditer(r'DoFile\("([^"]+)"\)|\b(\w+)\(([^()"\n]*(?:"\w+")?[^()"\n]*)\)', t):
            if m[1]: scan(m[1].replace('\\', '/').lower()); continue
            fn, a = m[2], [x.strip().strip('"') for x in m[3].split(',')]
            try: n = [float(x) if re.match(r'-?[\d.]+$', x) else x for x in a]
            except ValueError: continue
            if type(n[0]) is not float: continue
            i = int(n[0])
            if fn in home and len(n) == 3 and re.match(ROW_FIELDS + '$', str(n[1])): want[home[fn], i, n[1]] = n[2]
            elif fn == 'B' and len(n) == 4: want['devices', i, int(n[1])] = n[3]
            elif fn == 'Long' and len(n) == 4:
                want.update({('long', i, 'Long'): n[1], ('bullets', int(n[1]), 'WaterTravelSpeed'): n[2], ('bullets', int(n[1]), 'FlyTime'): n[3]})
            elif fn == 'RcSet': want['vehicles', i, 'ReconClass'] = n[1]
            elif fn == 'RcShip' and len(n) == 9:
                for k, x in zip(('sight', 'radar', 'radar_air', 'sonar'), (n[1], n[3], n[4], max(n[5], n[6]))): want['recon', i, k] = x
    for rel in order(): scan(rel)
    return want


def check_written(T, want):
    bad = []
    for (table, i, k), x in want.items():
        if table == 'devices': got = (((T.devices.get(i) or {}).get('Bullet') or {}).get(k) or {}).get('Bullet')
        elif table == 'long': got = T.long.get(i)
        elif table == 'recon': got = sensors(T, {'ReconClass': i})[k] if i in T.recon else None
        else:
            row = getattr(T, table).get(i)
            if row is None: continue                                              # the row function asks for the class first
            got = row.get(k)
        if type(got) not in (int, float) or abs(got - x) > 1e-6 * max(1, abs(x)): bad.append('R1 %s[%d].%s is %s, the last row says %g' % (table, i, k, got, x))
    return bad


def check_rules(T, R):
    bad = ['R2 ' + x for x in T.faults]
    say = lambda i, what: bad.append('R3 %d %s: %s' % (i, R[i]['name'], what))
    ship = [i for i, r in R.items() if r['type'] in M.SHIP_TYPES]
    for i, r in R.items():
        if not all(0 <= r[k] <= 40000 for k in KEYS): say(i, 'a range outside 0 .. 40 km: %s' % {k: r[k] for k in KEYS})
        if r['gun2'] and r['gun2'] >= r['gun']: say(i, 'second battery %d not under the first %d' % (r['gun2'], r['gun']))
        if max(r['torp_ai'], r['torp_player']) > r['torp'] or any(max(w.get('fires', 0), w.get('player', 0)) > w['range'] or w['n'] < 1 for w in r['weapons']):
            say(i, 'fires beyond the reach')
    if len(ship) < 200: bad.append('R3 only %d ship classes' % len(ship))
    for i in ship:
        r = R[i]; guns = [T.devices.get(g) or {} for p in (T.vehicles[i].get('Platforms') or {}).values() for g in (p.get('Gun') or {}).values()]
        shots = [T.bullets.get(a[0]) or {} for a in map(ammunition, guns) if a]
        if r['sight'] < 4000: say(i, 'a ship that sees %d m' % r['sight'])
        if r['type'] == 'BattleShip' and not 6000 <= r['gun'] <= 13500: say(i, 'a battleship that shoots %d m (history x 0.31: 6.5 to 13 km)' % r['gun'])
        if any(b.get('Type') == 'Torpedo' for b in shots) and r['torp'] < 1200: say(i, 'tubes, but a torpedo run of %d m' % r['torp'])
        if any(b.get('KamikazePlaneClass') and b.get('Range') for b in shots) and not r['missile'] + r['sam']:
            say(i, 'a launcher, but no missile range (smartweapons.lua)')
        if any(ammunition(g)[0] in T.long and g.get('Function') == 'TORPEDO' for g in guns if ammunition(g)) and r['torp'] <= r['torp_player']:
            say(i, 'the long torpedo setting does not count')
    a, b = (sorted(R[i]['radar'] for i in ship if radar_dates()[1].get(i) == fam and R[i]['radar']) or [0] for fam in ('kUsShip', 'kJapanese'))
    if a[len(a) // 2] <= b[len(b) // 2]: bad.append('R4 the usual US ship radar %d does not reach farther than the Japanese %d' % (a[len(a) // 2], b[len(b) // 2]))
    return bad


def engine_text():
    own = os.path.join(os.path.dirname(os.path.dirname(HERE)), 'src', 'x64', 'clean', 'own'); at = lambda *p: open(os.path.join(own, *p), encoding='utf-8').read()
    try: return {'flight': at('weapons', 'shots', 'flight.cpp'), 'reach': at('weapons', 'missiles', 'missile_reach.h'), 'lock': at('weapons', 'missiles', 'aam_lock.h'),
                 'metres': at('ai', 'ranges.h'),
                 'ini': open(os.path.join(own, '..', '..', '..', '..', 'config', 'game', 'bsp_ultra.ini'), encoding='utf-8', errors='replace').read()}
    except OSError: return None


def check_engine(T, src):
    """the numbers this file repeats from the C++, and the missile tables of the C++ against those of the Lua"""
    bad = []
    def same(what, rx, text, x):
        m = re.search(rx, text)
        if not m or abs(float(m[1]) - x) > 1e-3: bad.append('R5 %s: the engine has %s, here %g' % (what, m and m[1], x))
    same('torpedo share', r'cls->range = cls->swimSpeed \* cls->seconds \* ([\d.]+)f', src['flight'], TORPEDO_SHARE)
    same('depth charge', r'kDepthChargeRange = ([\d.]+)f', src['flight'], CHARGE); same('other shots', r'fightMetres = ([\d.]+)f', src['metres'], OTHER)
    same('anti-ship margin', r'kAntiShipMargin = ([\d.]+)f', src['reach'], ASM_SHARE); limit = float(re.search(r'kLauncherRange = ([\d.]+)f', src['reach'])[1])
    for i in GATED:
        x = f((T.G.get('SmartMissile') or {}).get(i), 'range')
        if '{%d, ' % i not in src['reach'].split('kRealismRows[]')[1] or x != limit:
            bad.append('R5 missile %d: %g in smartweapons.lua, %g in missile_reach.h' % (i, x, limit))
    for i, x in re.findall(r'\{(\d+), 700\.0f \* [\d.]+f, [\d.]+f, ([\d.]+)f, kSamMargin', src['reach']):
        if f((T.G.get('SmartSamProfiles') or {}).get(int(i)), 'flightRange') != float(x): bad.append('R5 SAM %s: flightRange is not %s' % (i, x))
    lock = {int(i): float(x) for i, x in re.findall(r'\{(\d+), "[^"]+", ([\d.]+)f', src['lock'])}
    if lock != AAM_LOCK: bad.append('R5 lock ranges of the air-to-air missiles: %s' % lock)
    for key in ('torpedo_settings', 'missile_reach', 'radar_date', 'flat'):
        if not re.search(r'(?m)^%s=1\s*$' % key, src['ini']): bad.append('R5 bsp_ultra.ini: %s is not on' % key)
    return bad


PROOF = ('VehicleClass', 'Bullets', 'DeviceClass', 'ReconClass', 'TorpedoSettings', 'ShipGlobals', 'SmartMissile', 'SmartSub', 'SmartSamProfiles', 'SmartAamFlights')
VM_RUN = r'''PC = true
local at, order, names = {}, {}, {}
for l in io.lines(arg[1]) do local k, a, b = string.match(l, "^(%w+)\t([^\t]*)\t?(.*)$") if k == "file" then at[a] = b
	elseif k == "run" then order[#order + 1] = a else names[#names + 1] = a end
end
function DoFile(n) n = string.lower((string.gsub(n, "\\\\", "/"))); assert(loadfile(assert(at[n], "no file " .. n)))() end
for _, n in ipairs(order) do local ok, e = pcall(DoFile, n) if not ok then print("fault\t" .. n) end end
local function show(p, v)
	local t = type(v)
	if t == "table" then for k, x in pairs(v) do show(p .. "/" .. (type(k) == "number" and string.format("%.9g", k) or "." .. tostring(k)), x) end
	else print(p .. "\t" .. (t == "number" and string.format("%.9g", v) or t == "string" and "s" .. string.gsub(v, "%c", "?") or t == "function" and t or tostring(v))) end
end
for _, n in ipairs(names) do show(n, _G[n]) end
'''


def flat(p, v, out):
    if type(v) is dict:
        for k, x in v.items(): flat(p + '/' + ('%.9g' % k if type(k) in (int, float) else '.' + str(k)), x, out)
    elif type(v) in (int, float): out[p] = '%.9g' % v
    elif type(v) is str: out[p] = 's' + re.sub(r'[\x00-\x1f\x7f]', '?', v)
    elif v is not None: out[p] = {True: 'true', False: 'false'}[v] if type(v) is bool else 'function'
    return out


def check_vm(T, vm):
    """every value of the tables as the game's own Lua makes them"""
    with tempfile.TemporaryDirectory(prefix='mk_ranges_') as d:
        with open(os.path.join(d, 'run.lua'), 'w') as h: h.write(VM_RUN)
        with open(os.path.join(d, 'list.txt'), 'w') as h:
            for r in T.files:
                if M.game_path(r): h.write('file\t%s\t%s\n' % (r, str(M.game_path(r)).replace('\\', '/')))
            h.write(''.join('run\t%s\n' % r for r in order()) + ''.join('show\t%s\n' % n for n in PROOF))
        r = subprocess.run([vm, os.path.join(d, 'run.lua'), os.path.join(d, 'list.txt')], capture_output=True, timeout=300)
    if r.returncode: return ['R6 the VM stops: ' + r.stderr.decode('latin-1')[:300]], 0
    theirs = dict(l.split('\t', 1) for l in r.stdout.decode('latin-1').replace('\r', '').split('\n') if '\t' in l)
    ours = {}
    for n in PROOF: flat(n, T.G.get(n), ours)
    ours.update(('fault', x.split(':')[0]) for x in T.faults)
    def same(a, b):                                                               # the VM counts in 32-bit floats, Python in 64: the last digit may differ, nothing else
        if a == b: return True
        try: return abs(float(a) - float(b)) <= 1e-6 * abs(float(a))
        except (TypeError, ValueError): return False
    bad = [k for k in theirs.keys() | ours.keys() if not same(theirs.get(k), ours.get(k))]
    return ['R6 %s: the VM has %s, here %s' % (k, theirs.get(k), ours.get(k)) for k in sorted(bad)], len(theirs)


def selftest():
    import mk_mock
    T = Tables(); R = build(T); want = written(); src = engine_text(); vm = mk_mock.lua_vm(); bad = check_rules(T, R) + check_written(T, want); n = 0
    print('%d files, %d classes, %d rows of later tables' % (len(T.files), len(R), len(want)))
    if len(want) < 500: bad.append('R1 only %d rows of later tables found' % len(want))
    if src: bad += check_engine(T, src)
    else: print('NOT CHECKED: the C++ is not next to this kit (R5)')
    if vm: x, n = check_vm(T, vm); bad += x; print('against the Lua VM: %d values, %d differ' % (n, len(x)))
    else: print('NOT CHECKED: no Lua VM (MK_LUA), the interpreter stands alone (R6)')
    ship = {int(k): c for k, c in M.classes().items() if c['kind'] == 'ship' and int(k) in R}; new = [i for i, c in ship.items() if c['gun_new']]
    print('data/gun_new.json: %d ship classes, not as the tables say: %s' % (len(new), [i for i in new if abs(ship[i]['gun_new'] - R[i]['gun']) > 1]))
    print('not in it, and mklib.classes() gun is another: %s' % [i for i, c in ship.items() if not c['gun_new'] and c['gun'] != R[i]['gun']])
    for x in bad[:40]: print('FAIL', x)
    print('%d faults' % len(bad)); missed = 0
    if T.faults or not R: print('planted faults: NOT TRIED, the tables do not run'); return 1
    print('planted faults:')
    quick = r'/effects\.lua|/zz_shell\w+_fx|/zz_shelltrail'
    def tables(skip): t = Tables(skip='%s|%s' % (quick, skip)); return check_written(t, want) + check_rules(t, build(t))
    def changed(at, k, x, then):
        old = at[k]; at[k] = x
        try: return then()
        finally: at[k] = old
    rules = lambda: check_written(T, want) + check_rules(T, build(T))
    first_bb = next(i for i, r in R.items() if r['type'] == 'BattleShip' and r['gun2'])
    def worse(): return changed(R[first_bb], 'gun2', 99, lambda: changed(R[first_bb], 'gun', 90, lambda: check_rules(T, R)))
    def table_order(): t = Tables(skip=quick, swap=lambda o: o[:5] + sorted(o[5:-1], reverse=True) + o[-1:]); return check_written(t, want) + check_rules(t, build(t))
    plants = [('the history ranges of the shells are not read', 'R1', lambda: tables('one_mode_bullets')),
              ('the sensors of zz_realism_x_recon are not read', 'R1', lambda: tables('x_recon')),
              ('the slow torpedo setting is not read', 'R1', lambda: tables('torpedo_settings')), ('the later tables run before the classes', 'R1', table_order),
              ('smartweapons.lua is not read', 'R3', lambda: tables('smartweapons')),
              ('a file that is not there', 'R2', lambda: check_rules(changed(globals(), 'SMART', 'scripts/no_such.lua', lambda: Tables(skip=quick)), R)),
              ('a shell reaches as far as before', 'R1', lambda: changed(T.bullets[23], 'Range', 3300, rules)),
              ('a battleship with the old range', 'R3', lambda: changed(T.bullets[23], 'Range', 3300, rules)),
              ('second battery longer than the first', 'R3', worse)]
    if src: plants += [('the engine fires torpedoes at 0.8 of their run', 'R5', lambda: check_engine(T, dict(src, flight=src['flight'].replace('* 0.6f', '* 0.8f')))),
                       ('a missile reaches less in the Lua than in the C++', 'R5',
                        lambda: changed(T.G['SmartMissile'][970], 'range', 9000, lambda: check_engine(T, src)))]
    if vm: plants.append(('the interpreter gets one number wrong', 'R6', lambda: changed(T.bullets[67], 'FlyTime', 251.2, lambda: check_vm(T, vm)[0])))
    for what, rule, run in plants:
        got = [x for x in run() if x.startswith(rule)]; missed += not got
        print('  %-6s %s: %s' % ('caught' if got else 'MISSED', what, got[0][:150] if got else 'nothing says ' + rule))
    return 1 if bad or missed else 0


def main(a):
    if '--selftest' in a: return selftest()
    date = int(a.pop(a.index('--date') + 1)) if '--date' in a else None; asked = [x for x in a if x != '--date']
    R = ranges(True); enum = {int(k): c.get('enum') or '' for k, c in M.classes().items()}; ids = []
    for x in asked:
        hit = [int(x)] if x.isdigit() else [i for i, r in R.items() if x.lower() in ('%s %s' % (enum.get(i), r['name'])).lower()]
        if not hit or hit[0] not in R: print('no class', x)
        ids += [i for i in hit if i in R and i not in ids]
    ids = ids if asked else sorted(i for i, r in R.items() if r['weapons'] or r['radar'])
    print('%5s %-30s %-13s' % ('id', 'class (engine metres)', 'type') + ''.join('%8s' % k.replace('torp_player', 'torp_pl') for k in KEYS))
    for i in ids:
        r = dict(R[i], radar=round(radar_on(i, date=date)))
        print('%5d %-30s %-13s' % (i, str(r['name'])[:30], str(r['type'])[:13]) + ''.join('%8s' % (r[k] or '-') for k in KEYS))
        if asked:
            for w in r['weapons']:
                more = ''.join('  %s %d' % (k, w[k]) for k in ('fires', 'player') if k in w)
                print('        %-13s %2d x %-46s %6s%s' % (w['kind'], w['n'], w['name'][:46], w['range'] or '-', more))
    return 0


if __name__ == '__main__':
    try: sys.exit(main(sys.argv[1:]))
    except BrokenPipeError: sys.exit(0)
