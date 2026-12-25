"""mk_ask.py - what the script of a mission asks, waits for and does, as data and as plain Vietnamese (mk_words.py says it). Static: no Lua is run.

  python -B mk_ask.py <scene-id or kit JSON> [...]    prints steps, objectives, ends, zones and what could not be read
  read(js, lua_text, rel) -> {zones, numbers, steps, objectives, ends, unread, stat}      js = mk_extract.extract(id) or a kit JSON "missionkit/1"
  say(expr, ctx) -> (vi, ok)                          ctx = Ask(js, lua_text, rel); expr = Lua text (or a node with its env)

How: the script is parsed (tools/checks/lua_tree.py, here with the place of every token). Every call and every assignment becomes a Site with the conditions
around it (if arms, the arms before it, `if X then return end` above it) and the values of the locals at that place; calls, luaDelay, Blackout, films, count downs,
listeners, triggers, dialogue call-backs join the functions into a graph from luaStageInit on. Functions nobody reaches are left out, of a name defined twice the last
one counts. A flag is followed to the places that set it (2 levels), a table to the units put into it.
Heuristic: the phase variable (Mission.*Phase / *Stage with the most numeric values); without one the steps are the places that add primary objectives, when these form
a chain; a group is "all that is ever put into the table", in no order of time; `X and not X.Dead` and once-only flags are dropped as they say nothing to a reader.
Kit missions ("mk" in js, or a compiled script with its MK table): the steps are the stages of the JSON with their waits, waves and objectives; objectives done / failed and the
ends come from the mission's own script, read with the JSON's numbers (MK.rules.x). What the stage runtime would call is put behind the script as glue() so that hooks have a step.
Fields the JSON explains (rules.fields) are said with mk_words.FIELD, or with rules.fields_vi of the JSON, which goes first; without either the English text is quoted.
Fields of the answer: steps of a kit mission name their objectives [[level, n]]; a sentence has ok False when a part of it is a quote of the script, "[dòng 123: Mission.X > 3]"; waits: always = in every step; ends: steps = only in these;
appears: new = classes of units without a name in the scene; objectives: text_vi, rule / rule_vi (kit); src = 'lua:<line>', or 'json:stages/<i>/...' / 'MK:stages/...'.
Limits: loops that compute something, strings, metatables, functions kept in tables are not followed; a condition that is not understood goes to `unread` as it is
written, and the sentence it belongs to says that a part is missing. Seconds of a step are known only when a chain of plain delays leads there: films may be skipped."""
import collections, json, re, sys
from pathlib import Path

import mklib as M

sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'checks'))
import lua_tree as L

KITVAR, GLUE = 'Mission.MkStage', 'luaMkGlue'                                              # the steps of a kit mission as if they were a phase variable of the script
ROOTS = (GLUE, 'luaStageInit', 'luaPrecacheUnits', 'luaEngineMovieInit', 'luaEngineInit')
LATER = ('AddListener', 'AddProximityTrigger', 'AddLineOfSightTrigger', 'AddSquadOrdnanceDroppedTrigger', 'luaCheckDistance', 'luaCheckDeath', 'luaCheckArrival', 'luaCheckExit', 'luaCheckAmmo', 'luaCheckRecon')
QUIET = set('luaLog print luaHelperLog luaDumpTable luaDumpTable_Tech DoFile PrepareClass error SETLOG tostring Scoring_SetFinalScoringFunctionName RemoveListener IsListenerActive luaObj_FillSingleScores type'.split())
DELAY = dict(luaDelay=(0, 1), Blackout=(1, 2), Countdown=(3, 2), luaSetCountdown=(3, 2), luaJumpToUnit=(1, 2), luaKillDelayed=(None, 1), luaDelaySet=(None, 2))     # call: (place of the function, place of the seconds)
CONSTS = dict(PARTY_ALLIED=0, PARTY_JAPANESE=1, PARTY_NEUTRAL=2, DIFF_ROOKIE=0, DIFF_REGULAR=1, DIFF_VETERAN=2)
END = dict(luaMissionCompletedNew='win', luaMissionCompleted='win', luaMissionFailedNew='loss', luaMissionFailed='loss')
SPAWN = set('GenerateObject luaGenerateObjects luaGenerateObjectsDelayed luaSpawnDelayed luaSpawn Spawn SpawnNew'.split())
SHIPS = set('MotherShip BattleShip Cruiser Destroyer TorpedoBoat Cargo LandingShip'.split())
SAME = set('luaRemoveDeadsFromTable luaRemoveEmptyPlanes luaSortByDistance luaSortByDistance2 luaSumTables luaSumTablesIndex luaRemoveByName GetFormationLeader GetPosition luaGenerateObjects luaTypeFilter luaRemoveElements GetSquadronPlanes luaIdleUnitFilter'.split())
ONE = set('luaPickRnd luaGetNearestUnitFromTable luaPickInRange'.split())
HEARD = {('kill', 0): 'entity', ('kill', 1): 'lastAttacker', ('hit', 0): 'target', ('hit', 2): 'attacker', ('recon', 0): 'entity', ('exitzone', 0): 'entity'}      # (event, parameter of the callback): field of the listener
FIND = set('MK_Unit FindEntity luaFindHidden GenerateObject Spawn luaSpawn FindEntityByName'.split())


# ----------------------------------------------------------------------------------------------- text -> tree with places
class At(int):
    """a line number that also knows the offset of its token in the text"""


def tokens(t):
    out, at, line = [], 0, 1
    for k, v, a, e in _scan(t):
        l = At(line); l.off = a; l.end = e
        if k: out.append((k, v, l))
        line += t.count('\n', at, e); at = e
    l = At(line); l.off = l.end = len(t); out.append(('eof', '', l)); return out


def _scan(t):
    at = t.index('\n') if t.startswith('#') else 0
    while at < len(t):
        m = L.TOKEN.match(t, at)
        if not m: raise L.Bad('line %d: %r' % (t.count('\n', 0, at) + 1, t[at:at + 20]))
        k, v, e = m.lastgroup, m[0], m.end()
        if m['long'] is not None and not m['eq']:                                              # [[ ]] counts pairs inside, as the game's Lua does
            deep = 0
            for q in re.compile(r'\[\[|\]\]').finditer(t, at):
                deep += 1 if q[0] == '[[' else -1; e = q.end()
                if not deep: break
            v = t[at:e]
        if m['long'] is not None: k = 'comment' if v.startswith('--') else 'str'
        if k == 'name' and v in L.WORDS or k == 'op': k = v
        if k == 'str': v = re.sub(r'\\(.)', lambda q: {'n': '\n', 't': '\t'}.get(q[1], q[1]), v[1:-1], flags=re.S) if m['long'] is None else v[2 + len(m['eq']):-2 - len(m['eq'])]
        yield (None if k in ('ws', 'comment') else k), v, at, e
        at = e


def parser(t): p = L.Parser.__new__(L.Parser); p.t = tokens(t); p.i = 0; return p


def parse(t):
    p = parser(t); b = p.block()
    if p.kind() != 'eof': raise L.Bad('line %d: %r after the end' % (p.line(), p.t[p.i][1]))
    return b


def parse_expr(t):
    p = parser(t); e = p.expr()
    if p.kind() != 'eof': raise L.Bad('%r after the expression' % p.t[p.i][1])
    return e


def lua(e, deep=0):
    """the source form of an expression, short"""
    k = e[0]
    if deep > 7: return '...'
    f = lambda x: lua(x, deep + 1)
    if k in ('nil', 'true', 'false', '...'): return k
    if k == 'num' or k == 'name': return e[2]
    if k == 'str': return '"%s"' % e[2]
    if k == 'index': return f(e[2]) + ('.' + e[3][2] if e[3][0] == 'str' and re.match(r'[A-Za-z_]\w*$', e[3][2]) else '[%s]' % f(e[3]))
    if k == 'invoke': return f(e[2]) + (':' + e[4] if e[4] else '') + '(%s)' % ', '.join(map(f, e[3]))
    if k == 'bin': return '%s %s %s' % (f(e[3]), e[2], f(e[4]))
    if k == 'un': return e[2] + (' ' if e[2] == 'not' else '') + f(e[3])
    if k == 'paren': return '(%s)' % f(e[2])
    if k == 'ret': return f(e[3])
    if k == 'table': return '{%s}' % ', '.join(('' if a is None else lua(a, deep + 1).strip('"') + ' = ') + f(b) for a, b in e[2][:4]) + ('...' if len(e[2]) > 4 else '')
    return 'function'


def bare(e):
    while e[0] == 'paren': e = e[2]
    return e


def callee(e):
    e = bare(e)
    if e[0] != 'invoke': return None
    if e[4]: return ':' + e[4]
    p = path(e[2])
    return p


def path(e):
    if e[0] == 'name': return e[2]
    if e[0] == 'index' and e[3][0] == 'str': p = path(e[2]); return p and p + '.' + e[3][2]


def ends(b):
    """the block never falls through"""
    if not b: return False
    k = b[-1]
    if k[0] in ('return', 'break'): return True
    if k[0] == 'do': return ends(k[2])
    return k[0] == 'if' and k[3] is not None and ends(k[3]) and all(ends(x) for _, x in k[2])


# ----------------------------------------------------------------------------------------------- the script as sites and a graph
class Guard:
    """one condition around a place: cond must be `pol`; body = the block it opens (None for "the arm before was not taken": of = the guard of that arm)"""
    __slots__ = 'cond pol env line body loop of chain'.split()
    def __init__(s, cond, pol, env, line, body=None, loop=False, of=None, chain=0): s.cond, s.pol, s.env, s.line, s.body, s.loop, s.of, s.chain = cond, pol, env, line, body, loop, of, chain


class Site:
    """kind 'call': name, node = the invoke; kind 'set': key, node = the value (key may end in [*]: an element)"""
    __slots__ = 'kind line node env g fn name key n loop'.split()
    def __init__(s, kind, line, node, env, g, fn, name=None, key=None, n=0, loop=()): s.kind, s.line, s.node, s.env, s.g, s.fn, s.name, s.key, s.n, s.loop = kind, line, node, env, tuple(g), fn, name, key, n, loop


class Edge:
    __slots__ = 'site to how delay arg'.split()
    def __init__(s, site, to, how, delay=None, arg=None): s.site, s.to, s.how, s.delay, s.arg = site, to, how, delay, arg


class Prog:
    def __init__(s, text):
        s.text, s.lines = text, text.split('\n')
        s.starts = [0]
        for l in s.lines: s.starts.append(s.starts[-1] + len(l) + 1)
        s.tree = parse(text)
        s.fns, s.at, s.sites, s.sets, s.rets, s.lam, s.twice = {}, {}, collections.defaultdict(list), collections.defaultdict(list), collections.defaultdict(list), {}, []
        s.n, s.bind = 0, {}
        for st in s.tree: s._top(st)
        s.main = [st for st in s.tree if st[0] not in ('function', 'localfunction')]
        s.fns['(tệp)'] = ('fn', At(1), [], False, s.main, At(1)); s.at['(tệp)'] = 1
        todo = list(s.fns); s.env0 = {f: {} for f in todo}
        while todo:
            f = todo.pop(0); s.queue = []
            s._fn(f); todo += s.queue
        s._edges(); s._reach()

    def _top(s, st):
        if st[0] == 'function' and path(st[2]): n = path(st[2]); fn = st[3]
        elif st[0] == 'localfunction': n, fn = st[2], st[3]
        elif st[0] == 'set' and len(st[2]) == 1 and st[3][0][0] == 'fn' and path(st[2][0]): n, fn = path(st[2][0]), st[3][0]
        else: return
        if n in s.fns: s.twice.append((n, int(s.at[n]), int(st[1])))
        s.fns[n], s.at[n] = fn, st[1]

    def _fn(s, f):
        node = s.fns[f]; env = dict(s.env0[f])
        s.re = {t[2] for x in L.walk(node[4]) if x[0] == 'set' for t in x[2] if t[0] == 'name'}
        s.re |= {x[3][0][2] for x in L.walk(node[4]) if x[0] == 'invoke' and x[3] and callee(x) == 'table.insert' and x[3][0][0] == 'name'}         # local t = {}; table.insert(t, u)
        for i, p in enumerate(node[2]):
            if p == 'this' and i == 0: env.pop('this', None); continue
            env[p] = ('param', f, i)
        if node[3]: env['arg'] = env['...'] = ('param', f, '*')
        s._block(node[4], env, [], f, ())

    def key(s, e, env):
        """'Mission.X', 'Mission.X[2]', 'fn:local@line', a global's name; None when the place is computed"""
        k = e[0]
        if k == 'paren': return s.key(e[2], env)
        if k == 'name':
            b = env.get(e[2])
            if b is None: return 'Mission' if e[2] == 'this' else e[2]
            if b[0] == 'param' and s.kit and hasattr(s, 'live') and {s.key(x, v) for x, v in s.args_of(b[1], b[2]) if x is not e} == {KITVAR}: return KITVAR                      # f(MK_Stage())
            if b[0] == '=': return s.key(b[1], b[2]) if b[1][0] in ('name', 'index', 'paren') or callee(b[1]) == 'MK_Stage' else None
            return b[1] if b[0] == 'var' else None
        if k == 'invoke' and callee(e) == 'MK_Stage': return KITVAR
        if k == 'index':
            o = s.key(e[2], env)
            if o is None: return None
            q = bare(e[3])
            if q[0] == 'str': return o + '.' + q[2]
            if q[0] == 'num': return '%s[%s]' % (o, q[2])
        return None

    def _set(s, key, node, env, g, fn, line, loop): x = Site('set', line, node, env, g, fn, key=key, n=s._next(), loop=loop); s.sets[key].append(x); s.sites[fn].append(x); fn == '(tệp)' and node[0] == 'table' and s._deep(key, x)
    def _deep(s, key, x):
        """T = {a = {..}, b = 3} at the top of the file: T.a and T.b are known too"""
        for k, v in fields(x.node).items(): y = Site('set', x.line, v, x.env, x.g, x.fn, key='%s.%s' % (key, k), n=x.n); s.sets[y.key].append(y); v[0] == 'table' and s._deep(y.key, y)
    def _next(s): s.n += 1; return s.n

    def _block(s, b, env, g, fn, loop):
        g = list(g)
        for st in b:
            k, l = st[0], st[1]
            if k == 'local':
                for e in st[3]: s._expr(e, env, g, fn, loop)
                old, env = env, dict(env)
                for i, n in enumerate(st[2]):
                    e = st[3][i] if i < len(st[3]) else ('ret', l, i - len(st[3]) + 2, st[3][-1]) if st[3] and st[3][-1][0] == 'invoke' else ('nil', l)
                    if n in s.re: q = '%s:%s@%d' % (fn, n, l); env[n] = ('var', q); s._set(q, e, old, g, fn, l, loop)
                    else: env[n] = ('=', e, old)
            elif k == 'set':
                for e in st[3]: s._expr(e, env, g, fn, loop)
                for i, t in enumerate(st[2]):
                    e = st[3][i] if i < len(st[3]) else ('nil', l)
                    q = s.key(t, env)
                    if q is None and t[0] == 'index':
                        o = s.key(t[2], env); q = o and o + '[*]'
                    if q: s._set(q, e, env, g, fn, l, loop)
                    elif t[0] == 'index' and bare(t[2])[0] == 'name' and bare(t[3])[0] == 'str': s._set('*.' + bare(t[3])[2], e, env, g, fn, l, loop)     # a field of "each unit of ..."
            elif k == 'call': s._expr(st[2], env, g, fn, loop)
            elif k == 'do': s._block(st[2], env, g, fn, loop)
            elif k in ('while', 'repeat'):
                c, body = (st[2], st[3]) if k == 'while' else (st[3], st[2])
                s._expr(c, env, g, fn, loop); s._block(body, env, g + ([Guard(c, True, env, l, body, True)] if k == 'while' else []), fn, loop + (st,))
            elif k == 'if':
                before, out = [], True
                for c, body in st[2]:
                    line = first(c); s._expr(c, env, g + before, fn, loop)
                    arm = Guard(c, True, env, line, body); s._block(body, env, g + before + [arm], fn, loop)
                    before.append(Guard(c, False, env, line, of=arm, chain=l))
                    out = out and ends(body)
                    if out: g_after = before[:]
                if st[3] is not None:
                    last = before[-1]; s._block(st[3], env, g + before[:-1] + [Guard(last.cond, False, env, last.line, st[3], chain=l)], fn, loop)
                    if ends(st[3]) and len(st[2]) == 1: g.append(Guard(st[2][0][0], True, env, before[0].line))
                if ends(st[2][0][1]): g += g_after
            elif k == 'for':
                for e in st[3]: s._expr(e, env, g, fn, loop)
                s._block(st[4], dict(env, **{st[2]: ('count', st[3], env)}), g, fn, loop + (st,))
            elif k == 'forin':
                for e in st[3]: s._expr(e, env, g, fn, loop)
                e = bare(st[3][0]); t = e[3][0] if callee(e) in ('pairs', 'ipairs') and e[3] else st[3][1] if e[0] == 'name' and e[2] == 'next' and len(st[3]) > 1 else None
                new = dict(env)
                for i, n in enumerate(st[2]): new[n] = ('?',) if t is None else ('idx' if i == 0 else 'each', t, env)
                s._block(st[4], new, g, fn, loop + (st,))
            elif k == 'localfunction': q = s._lam(st[3], env, fn); env = dict(env); env[st[2]] = ('fn', q)
            elif k == 'function':
                n = path(st[2])
                if n and n not in s.fns: s.fns[n], s.at[n] = st[3], l; s.env0[n] = env; s.queue.append(n)
            elif k == 'return':
                for e in st[2]: s._expr(e, env, g, fn, loop)
                s.rets[fn].append(Site('ret', l, st[2][0] if st[2] else ('nil', l), env, g, fn, n=s._next(), loop=loop))

    def _lam(s, node, env, fn):
        q = s.lam.get(id(node))
        if not q: q = s.lam[id(node)] = '%s/%d' % (fn.split('/')[0], node[1]); q += "'" * sum(x == q for x in s.fns); s.lam[id(node)] = q; s.fns[q], s.at[q], s.env0[q] = node, node[1], env; s.queue.append(q)
        return q

    def _expr(s, e, env, g, fn, loop):
        k = e[0]
        if k == 'invoke':
            x = Site('call', e[1], e, env, g, fn, name=callee(e), n=s._next(), loop=loop); s.sites[fn].append(x)
            if x.name == 'table.insert' and len(e[3]) >= 2:
                q = s.key(e[3][0], env)
                if q: s._set(q + '[*]', e[3][-1], env, g, fn, e[1], loop)
            if x.name == 'luaDelaySet' and len(e[3]) >= 2 and e[3][0][0] == 'str': s._set('Mission.' + e[3][0][2], e[3][1], env, g, fn, e[1], loop)
            s._expr(e[2], env, g, fn, loop)
            for a in e[3]: s._expr(a, env, g, fn, loop)
        elif k == 'fn': s._lam(e, env, fn)
        elif k == 'bin': s._expr(e[3], env, g, fn, loop); s._expr(e[4], env, g, fn, loop)
        elif k in ('un',): s._expr(e[3], env, g, fn, loop)
        elif k in ('paren',): s._expr(e[2], env, g, fn, loop)
        elif k == 'index': s._expr(e[2], env, g, fn, loop); s._expr(e[3], env, g, fn, loop)
        elif k == 'table':
            for a, b in e[2]:
                if a: s._expr(a, env, g, fn, loop)
                s._expr(b, env, g, fn, loop)

    def fn_of(s, e, env):
        """the name of the script function an expression stands for"""
        e = bare(e)
        if e[0] == 'fn': return s.lam.get(id(e))
        if e[0] == 'str': return e[2] if e[2] in s.fns else None
        if e[0] == 'name' and e[2] in env:
            b = env[e[2]]
            return b[1] if b[0] == 'fn' else s.fn_of(b[1], b[2]) if b[0] == '=' else None
        p = path(e)
        if p in s.fns: return p
        if p and p.startswith('this.') and 'Mission' + p[4:] in s.fns: return 'Mission' + p[4:]

    def _edges(s):
        s.inc, s.out, s.dialogs = collections.defaultdict(list), collections.defaultdict(list), {}
        for x in s.sets['Mission.Dialogues'] + s.sets['Mission.Dialogs']:
            if x.node[0] == 'table':
                for k, v in x.node[2]:
                    if k and k[0] == 'str': s.dialogs[k[2]] = [s.fn_of(b, x.env) for t in L.walk(v) if t[0] == 'table' for a, b in t[2] if a and a[0] == 'str' and a[2] == 'callback' and s.fn_of(b, x.env)]
        for f in list(s.sites):
            for x in s.sites[f]:
                if x.kind == 'set':
                    q = s.fn_of(x.node, x.env) if x.node[0] in ('fn', 'name') else None
                    if q and x.node[0] == 'fn' and x.key and ':' in x.key: continue
                    if q: s._edge(Edge(x, q, 'ref'))
                    continue
                e = x.node; q = s.fn_of(e[2], x.env) if not e[4] else None
                if q: s._edge(Edge(x, q, 'call'))
                if x.name in QUIET: continue
                how, d = x.name, None
                if x.name in DELAY and DELAY[x.name][1] < len(e[3]): d = e[3][DELAY[x.name][1]]
                seen = set()
                for a in e[3]:
                    if a[0] == 'name' and s.deref(a, x.env)[0][0] == 'table': a = s.deref(a, x.env)[0]                # local pos = {... finishscript = "f"}; MovCamNew_AddPosition(pos)
                    q = s.key(a, x.env) if a[0] == 'name' and x.env.get(a[2], ('var',))[0] == 'var' else None                        # the same local filled again for each picture of a film
                    if q and any(y.node[0] == 'table' for y in s.sets.get(q, [])): a = max((y for y in s.sets[q] if y.fn == x.fn and y.n < x.n and y.node[0] == 'table'), key=lambda y: y.n, default=x).node
                    if x.name in ('luaStartDialog', 'StartDialog') and a[0] == 'str': continue
                    for b in ([a] if a[0] != 'table' else [z for t in L.walk(a) if t[0] == 'table' for _, z in t[2]]):
                        q = s.fn_of(b, x.env) if b[0] in ('str', 'name', 'fn', 'index') else None
                        if q and q not in seen: seen.add(q); s._edge(Edge(x, q, 'pcall' if x.name == 'pcall' and a is e[3][0] else how or '?', d, e))
                for a in e[3][:2]:
                    if a[0] == 'str' and a[2] in s.dialogs and (x.name or '').lower().endswith('dialog') or a[0] == 'str' and a[2] in s.dialogs and x.name in s.fns:
                        for q in s.dialogs[a[2]]: s._edge(Edge(x, q, 'dialog', None, a))
    def _edge(s, e): s.inc[e.to].append(e); s.out[e.site.fn].append(e)

    def _reach(s):
        s.live = set(); todo = [f for f in ROOTS if f in s.fns] + ['(tệp)'] or list(s.fns)
        while todo:
            f = todo.pop()
            if f in s.live: continue
            s.live.add(f); todo += [e.to for e in s.out[f]]
        s.live = in_order(s.live, s.fns)
        s.unused = sorted(f for f in s.fns if f not in s.live)
        s.inc = {f: [e for e in v if e.site.fn in s.live] for f, v in s.inc.items()}
        for k in s.sets: s.sets[k] = [x for x in s.sets[k] if x.fn in s.live]

    def place(s, off):
        """(line 1-based, col 0-based) of an offset"""
        import bisect
        i = bisect.bisect_right(s.starts, off) - 1; return i + 1, off - s.starts[i]
    def calls(s, *names): return [x for f in s.fns if f in s.live for x in s.sites[f] if x.kind == 'call' and x.name in names]


def in_order(names, fns):
    """a set of function names as a dict in the order of the script: a set of strings has another order in every process, and pages made twice would differ"""
    return dict.fromkeys([f for f in fns if f in names] + sorted(f for f in names if f not in fns))


def first(e):
    """the first line of an expression"""
    return min((n[1] for n in L.walk(e)), default=e[1])


# ----------------------------------------------------------------------------------------------- values: what a variable stands for
class Val:
    """the units an expression can stand for. names in script order; many = a table; one = one of them; label = the table's name in the script; pos = [(x, z)];
    new = classes of units spawned without a name in the scene; hole = something in it is not known; word = a fixed Vietnamese phrase"""
    __slots__ = 'names many one label pos new hole word start'.split()
    def __init__(s, names=(), many=False, one=False, label=None, pos=(), new=(), hole=False, word=None, start=True):
        s.names, s.many, s.one, s.label, s.pos, s.new, s.hole, s.word, s.start = list(names), many, one, label, list(pos), list(new), hole, word, start
    def join(s, o):
        s.names += [n for n in o.names if n not in s.names]; s.pos += [p for p in o.pos if p not in s.pos]; s.new += [n for n in o.new if n not in s.new]
        s.many |= o.many; s.hole |= o.hole; s.start &= o.start; s.word = s.word or o.word; return s
    def copy(s): return Val(s.names, s.many, s.one, s.label, s.pos, s.new, s.hole, s.word, s.start)
    def empty(s): return not (s.names or s.pos or s.new or s.word)


def fields(t): return {k[2]: v for k, v in t[2] if k and k[0] == 'str'} if t[0] == 'table' else {}
def items(t): return [v for k, v in t[2] if k is None or k[0] == 'num'] if t[0] == 'table' else []


class Cause:
    """when something happens: core = the words, d = seconds after it (None: not after), kind start / tick (looked at all the time) / state (a condition holds) / event"""
    __slots__ = 'core d kind ok line t'.split()
    def __init__(s, core, kind='state', ok=True, line=0, d=None, t=None): s.core, s.kind, s.ok, s.line, s.d, s.t = core, kind, ok, line, d, t


import mk_words as W                                                                           # noqa: E402
W.A = sys.modules[__name__]

_classes = []
def classes():
    if not _classes: _classes.append(M.Classes())
    return _classes[0]


class Ask(Prog, W.Words):
    def __init__(s, js, text, rel=''):
        s.kit = kit_of(js, text); s.end = len(text); s.last = text.count('\n') + 1
        Prog.__init__(s, text if not s.kit else unrun(text) + glue(s.kit, text)); s.js, s.rel = js, rel
        s.units = {u['name']: u for u in js.get('units', [])}; s.bases = {b['name']: b for b in js.get('bases', [])}; s.points = {p['name']: p for p in js.get('points', [])}
        s.paths = {p['name']: p for p in js.get('paths', [])}
        s.busy, s.vmemo, s.nums, s.unread, s.stat = set(), {}, collections.OrderedDict(), collections.OrderedDict(), [set(), set(), 0]
        s.player = js.get('player_party'); s.wmemo = {}; s.final = set(); s.obj = {(o['level'], o['n']): o for o in js.get('objectives', []) if 'level' in o}
        s._start(); s._phase(); s.words_init()

    # ---- numbers
    def const(s, e, env, deep=0):
        """(value, [num nodes it is made of]) of a constant, else None. A variable counts when it has one value in the whole script"""
        k = e[0]
        if deep > 8: return None
        if k == 'paren': return s.const(e[2], env, deep + 1)
        if k == 'num': return (float(e[2]) if not e[2].lower().startswith('0x') else int(e[2], 16)), [e]
        if k == 'un' and e[2] == '-': a = s.const(e[3], env, deep + 1); return a and (-a[0], a[1])
        if k == 'bin' and e[2] in '+-*/^%':
            a = s.const(e[3], env, deep + 1); b = a and s.const(e[4], env, deep + 1)
            if not b: return None
            try: return {'+': lambda x, y: x + y, '-': lambda x, y: x - y, '*': lambda x, y: x * y, '/': lambda x, y: x / y, '^': lambda x, y: x ** y, '%': lambda x, y: x % y}[e[2]](a[0], b[0]), a[1] + b[1]
            except (ZeroDivisionError, OverflowError): return None
        if k == 'bin' and e[2] == 'or': return s.const(e[3], env, deep + 1) or None
        if k in ('name', 'index'):
            if k == 'name' and e[2] in CONSTS and e[2] not in env: return CONSTS[e[2]], []
            if k == 'name' and e[2] in env:
                b = env[e[2]]
                if b[0] == '=': return s.const(b[1], b[2], deep + 1)
                if b[0] == 'param' and (b[1], b[2]) in s.bind: a, v = s.bind[b[1], b[2]]; return s.const(a, v, deep + 1)
                if b[0] == 'param':
                    got = [s.const(*x, deep + 1) for x in s.args_of(b[1], b[2])]
                    return got[0] if got and all(got) and len({g[0] for g in got}) == 1 else None
                if b[0] != 'var': return None
            q = s.key(e, env)
            if s.kit and q and q.startswith('MK.'): v = s.rule(q); return (float(v), []) if isinstance(v, (int, float)) and not isinstance(v, bool) else None
            v = s.sets.get(q, []) if q else []
            if len(v) == 1 and not v[0].loop and v[0].node[0] != 'ret': return s.const(v[0].node, v[0].env, deep + 1)
            if q and not v and '[' in q and ']' == q[-1]:                                       # Mission.T = {a, b}; Mission.T[2]
                o, i = q[:-1].rsplit('[', 1); v = s.sets.get(o, [])
                if len(v) == 1 and v[0].node[0] == 'table' and i.isdigit() and not s.sets.get(o + '[*]'):
                    it = items(v[0].node)
                    if 0 < int(i) <= len(it): return s.const(it[int(i) - 1], v[0].env, deep + 1)
        if k == 'invoke' and callee(e) in ('DEG', 'KMH', 'math.floor', 'luaRound', 'math.abs') and len(e[3]) == 1: return s.const(e[3][0], env, deep + 1)
        return None

    def options(s, e, env):
        """[(value, nodes, site)] when a variable has several constant values (difficulty, phases of the mission)"""
        c = s.const(e, env)
        if c: return [(c[0], c[1], None)]
        l = s.by_level(e, env)
        if l: return [(x, [], 'level') for x in l]
        q = s.key(bare(e), env) if bare(e)[0] in ('name', 'index') else None
        if not q or not s.sets.get(q): return []
        out = [(s.const(x.node, x.env), x) for x in s.sets[q]]
        return [(c[0], c[1], x) for c, x in out] if all(c for c, _ in out) else []

    def rule(s, q):
        """MK.rules.x of a kit mission, from its JSON"""
        v = s.kit
        for k in q.split('.')[1:]:
            v = v.get(k) if isinstance(v, dict) else None
        return v

    def by_level(s, e, env):
        """the values of f(MK.rules.x), f(t) = t[difficulty + 1]"""
        e, env = s.deref(e, env); f = callee(e)
        if not s.kit or f not in s.fns or len(e[3]) != 1 or len(s.rets.get(f, [])) != 1 or 'Difficulty' not in lua(s.rets[f][0].node): return None
        q = s.key(e[3][0], env); v = q and q.startswith('MK.') and s.rule(q)
        return [float(x) for x in v] if isinstance(v, list) and all(isinstance(x, (int, float)) for x in v) else None

    def rnd(s, e, env):
        """(low, high, nodes) of luaRnd(a, b) / math.random(a, b)"""
        e = s.deref(e, env)[0]
        if callee(e) in ('luaRnd', 'math.random', 'random') and e[3]:
            a = [s.const(x, env) for x in e[3]]
            if all(a): return (a[0][0] if len(a) > 1 else 1), a[-1][0], [n for x in a for n in x[1]]

    def deref(s, e, env):
        """through brackets and locals with one value"""
        for _ in range(12):
            if e[0] == 'paren': e = e[2]
            elif e[0] == 'name' and env.get(e[2], ' ')[0] == '=': _, e, env = env[e[2]]
            elif e[0] == 'name' and env.get(e[2], ' ')[0] == 'param' and tuple(env[e[2]][1:]) in s.bind: e, env = s.bind[tuple(env[e[2]][1:])]
            else: break
        return e, env

    def args_of(s, f, i, edges=None):
        """[(expression, env)] the callers give as parameter i of function f"""
        out = []
        for e in (s.inc.get(f, []) if edges is None else edges)[:40]:
            a = e.site.node[3] if e.site.kind == 'call' else []
            if e.how == 'pcall': a = a[1:]
            if e.how in ('call', 'pcall'): out += [(a[i], e.site.env)] if i != '*' and i < len(a) else [(x, e.site.env) for x in a] if i == '*' else []
            elif e.how == 'AddListener' and i != '*':
                t = fields(a[2]) if len(a) > 2 else {}; kind = a[0][2].lower() if a[0][0] == 'str' else ''
                n = HEARD.get((kind, i))
                if n and n in t and not (t[n][0] == 'table' and not t[n][2]): out.append((t[n], e.site.env))
            elif e.how in ('AddProximityTrigger', 'AddLineOfSightTrigger', 'luaCheckArrival', 'luaCheckDeath', 'luaCheckDistance', 'luaCheckExit') and i == 0 and a: out.append((a[0], e.site.env))
        return out

    # ---- units
    def value(s, e, env, deep=0):
        k = e[0]
        if deep > 14: return Val(hole=True)
        f = lambda x, v=env: s.value(x, v, deep + 1)
        if k == 'paren': return f(e[2])
        if k in ('nil', 'false', 'true', 'num'): return Val()
        if k == 'invoke' or k == 'index':
            w = s.crowd(e, env)
            if w: return Val(word=w, many=True, start=False)
        if k == 'ret':
            if e[2] == 2 and callee(e[3]) == 'luaGetSlotsAndSquads' and e[3][3]:
                v = f(e[3][3][0]); t, ok = s.subject(v.copy()); return Val(word='máy bay cất cánh từ ' + t, many=True, start=False) if ok else Val(hole=True)
            return Val(hole=True)
        if k == 'str': return Val([e[2]]) if e[2] in s.units or e[2] in s.bases or e[2] in s.points else Val(hole=True)
        if k == 'name' and e[2] in env:
            b = env[e[2]]
            if b[0] == '=': return f(b[1], b[2])
            if b[0] == 'each':
                v = f(b[1], b[2]); w = Val().join(v); w.one, w.many, w.label = True, False, v.label
                if w.empty(): w.hole = True
                return w
            if b[0] == 'param':
                if (b[1], b[2]) in s.bind: a, v = s.bind[b[1], b[2]]; return f(a, v)
                return s.param(b[1], b[2], deep)
            if b[0] != 'var': return Val(hole=True)
        if k in ('name', 'index'):
            q = s.key(e, env)
            if q and q in ('ORIGO', 'Mission.ORIGO'): return Val(pos=[(0.0, 0.0)])
            if q and s.known(q): return s.keyval(q, deep)
            if s.kit and k == 'index' and lua(e[2]) == 'MKR.spawned': v = f(e[3]).copy(); v.start = False; return v
            if k == 'index':
                if e[3][0] == 'str' and e[3][2] in ('Name', 'ent', 'Party', 'Class'): return f(e[2])
                o = s.key(e[2], env)
                if o and (s.sets.get(o) or s.sets.get(o + '[*]')) or s.deref(e[2], env)[0][0] == 'invoke' and e[3][0] != 'str':
                    v = f(e[2]); i = s.const(e[3], env) if e[3][0] != 'str' else None
                    w = Val().join(v); w.one, w.many, w.label = True, False, v.label
                    if i and o and len(s.sets.get(o, [])) + len(s.sets.get(o + '[*]', [])) == 1 and s.sets.get(o) and s.sets[o][0].node[0] == 'table' and 0 < i[0] <= len(items(s.sets[o][0].node)):
                        return f(items(s.sets[o][0].node)[int(i[0]) - 1], s.sets[o][0].env)
                    if i and o and not v.hole and v.names and not v.new and 0 < i[0] <= len(v.names) and s.in_order(o): return Val([v.names[int(i[0]) - 1]], start=v.start)
                    if e[3][0] == 'str': return Val(hole=True)
                    return w
            return Val(hole=True, label=q and q.split('.')[-1].split(':')[-1].split('@')[0])
        if k == 'bin' and e[2] == 'or': return f(e[3]).join(f(e[4]))
        if k == 'bin' and e[2] == 'and': return f(e[4])
        if k == 'table':
            t = fields(e)
            if 'x' in t and 'z' in t:
                x, z = s.const(t['x'], env), s.const(t['z'], env); return Val(pos=[(x[0], z[0])]) if x and z else Val(hole=True)
            v = Val(many=True)
            for x in items(e): v.join(f(x))
            v.many = True; return v
        if k == 'invoke':
            n, a = callee(e), e[3]
            if n == 'MKR.generate' and a: return f(a[0]).copy()
            if n == 'MK_GroupUnits' or n == 'MK_Leader':
                w = s.deref(a[0], env)[0] if a else ('nil',); g = s.kit and s.kit['groups'].get(w[2]) if w[0] == 'str' else None
                return Val(hole=True) if not g else Val(g['units'], True, label=w[2], start=g.get('start')) if n == 'MK_GroupUnits' else Val([g.get('leader') or g['units'][0]], start=g.get('start'))
            if n in FIND and a:
                w = s.deref(a[0], env)[0]
                v = Val([w[2]]) if w[0] == 'str' else f(a[0]).copy(); v.start &= n not in SPAWN; return v
            if n in SAME and a:
                v = f(a[0]); lab = v.label
                if n.startswith('luaSumTables'):
                    v = Val().join(v)
                    for x in a[1:]: v.join(f(x))
                    lab = None
                    v.many = True
                if n == 'luaGetPathPoint': v = Val(hole=True)
                v.label = lab; return v
            if n in ONE and a:
                v = f(a[-1] if n == 'luaGetNearestUnitFromTable' else a[0]); w = Val().join(v); w.one, w.many, w.label = True, False, v.label; return w
            if n == 'GetSelectedUnit': return Val(word='tàu người chơi đang điều khiển')
            if n == 'SpawnNew': return s.spawned(a[0], env) if a else Val(hole=True)
            if n in s.fns and s.rets.get(n) and n in s.live and (n, 'ret') not in s.busy:
                s.busy.add((n, 'ret')); v = Val(); keep = s.bind; s.bind = {**keep, **{(n, i): (x, env) for i, x in enumerate(a)}}
                for r in s.rets[n]:
                    if r.node[0] not in ('nil', 'false', 'true'): v.join(f(r.node, r.env))
                s.busy.discard((n, 'ret')); s.bind = keep; w = Val().join(v); w.one = not v.many; return w
        return Val(hole=True)

    def fits(s, e, var, n, env):
        """a condition on the loop variable var, for the unit n of the scene: True / False, None = cannot be told"""
        e = bare(e); k = e[0]
        if k == 'un' and e[2] == 'not': r = s.fits(e[3], var, n, env); return None if r is None else not r
        if k == 'bin' and e[2] in ('and', 'or'):
            a, b = s.fits(e[3], var, n, env), s.fits(e[4], var, n, env); stop = e[2] == 'or'
            return stop if stop in (a, b) and (a is stop or b is stop) else None if None in (a, b) else not stop
        if k == 'bin' and e[2] in W.OPS and bare(e[3])[0] == 'name' and env.get(bare(e[3])[2], ' ')[0] == 'idx' and s.const(e[4], env):                            # for i, u in pairs(T): i == 1
            _, t, v = env[bare(e[3])[2]]; t, v = s.deref(t, v); q = s.key(t, v) if t[0] in ('name', 'index') else None; l = s.value(t, v).names
            return W.OPS[e[2]](l.index(n) + 1, s.const(e[4], env)[0]) if n in l and (t[0] == 'table' or q and s.in_order(q)) else None
        if k == 'bin' and e[2] in ('==', '~='):
            a, b = bare(e[3]), bare(e[4]); u = s.units.get(n) or s.bases.get(n); p = path(a) if a[0] == 'index' else None; r = None
            if u and p == var + '.Class.Type' and b[0] == 'str' and u.get('type'): r = u['type'].lower() == b[2].lower()
            elif p == var + '.Name' and b[0] == 'str': r = n == b[2]
            elif u and p == var + '.Class.ID' and u.get('class_id') and s.const(b, env): r = u['class_id'] == s.const(b, env)[0]
            elif u and p == var + '.Party' and s.const(b, env) and u.get('side') in W.SIDES: r = W.SIDES[u['side']] == s.const(b, env)[0]
            return None if r is None else r == (e[2] == '==')
        return None

    def known(s, q): return bool(s.sets.get(q) or s.sets.get(q + '[*]'))
    def in_order(s, o, deep=0):
        """the units of the table stand in the order they are read: one literal, inserts one after another, or one loop over such a table"""
        x = s.sets.get(o + '[*]', []); base = s.sets.get(o, [])
        if deep > 3 or not all(y.node[0] == 'table' or callee(y.node) == 'luaRemoveDeadsFromTable' for y in base): return False
        if all(not y.loop and not [g for g in y.g if not s.plain(g)] for y in x): return True
        if len(x) != 1 or len(x[0].loop) != 1 or x[0].loop[0][0] != 'forin' or any(items(y.node) for y in base if y.node[0] == 'table'): return False
        if any(bare(g.cond)[0] != 'name' for g in x[0].g if g not in ()): return False           # `if u then`: only what is there
        e = bare(x[0].loop[0][3][0]); t = e[3][0] if callee(e) in ('pairs', 'ipairs') and e[3] else e; t, env = s.deref(t, x[0].env)
        q = s.key(t, env) if t[0] in ('name', 'index') else None
        return t[0] == 'table' or bool(q and s.in_order(q, deep + 1))

    def param(s, f, i, deep=0):
        q = (f, i)
        if q in s.busy: return Val()
        s.busy.add(q); v = Val(); n = 0
        for a, env in s.args_of(f, i): v.join(s.value(a, env, deep + 1)); n += 1
        for e in s.inc.get(f, []):
            if e.how == 'SpawnNew' and e.site.node[3]:
                w = s.spawned(e.site.node[3][0], e.site.env); n += 1
                v.join(w if i == '*' else Val(new=w.new[i:i + 1], start=False))
        s.busy.discard(q)
        if i == '*': v.many = True
        if not n and i != '*' and any(e.how == 'AddListener' and e.site.node[3][0][0] == 'str' and (e.site.node[3][0][2].lower(), i) in HEARD for e in s.inc.get(f, [])): v.word = 'đơn vị đó'
        elif not n: v.hole = True
        if n > 1 and not v.many: v.one = True
        return v

    def spawned(s, t, env):
        """the units of a SpawnNew table"""
        t, env = s.deref(t, env); g = fields(t).get('groupMembers'); v = Val(start=False)
        if not g: v.hole = True; return v
        g, env = s.deref(g, env); q = s.key(g, env) if g[0] in ('name', 'index') else None
        l = [(m, env) for m in items(g)] if g[0] == 'table' else [(m, x.env) for x in s.sets.get(q, []) if x.node[0] == 'table' for m in items(x.node)] + [(x.node, x.env) for x in s.sets.get(q, []) + s.sets.get(q + '[*]', []) if x.key != q] if q else []
        while l and callee(l[-1][0]) in ONE:                                                   # table.insert(wave, luaPickRnd(kinds))
            r, v2 = l.pop(); r = s.deref(r[3][0], v2); p = s.key(r[0], r[1]) if r[0][0] != 'table' else None
            l += [(m, r[1]) for m in items(r[0])] if r[0][0] == 'table' else [(m, y.env) for y in s.sets.get(p, []) for m in items(y.node)] + [(y.node, y.env) for y in s.sets.get(p + '[*]', [])] if p else []
        for m, env in l:
            m, env = s.deref(m, env); x = fields(m); c = s.const(x['Type'], env) if 'Type' in x else None; k = classes().get(int(c[0])) if c else None
            n = x.get('Name'); n = n[2] if n and n[0] == 'str' else None
            w = s.const(x['WingCount'], env) if 'WingCount' in x else None
            n = n and (s.loc(n) or (n.split('.')[-1].replace('unitclass_', '').capitalize() if '.' in n else n)); v.new.append(n or (k or {}).get('name') or 'máy bay'); v.many = True
            if w: v.new[-1] = '%s (%g chiếc)' % (v.new[-1], w[0])
            y = (k or {}).get('type') or ''; s.newcat[v.new[-1]] = 'sub' if 'ubmarine' in y else 'ship' if y in SHIPS else 'plane'
        if not v.new: v.word, v.many = 'đơn vị mới vào trận', True
        return v

    def keyval(s, q, deep=0):
        if q in s.vmemo: return s.vmemo[q]
        if q in s.busy: return Val()
        s.busy.add(q); v = Val(); size = len(s.busy)
        for x in s.sets.get(q, []) + s.sets.get(q + '[*]', []) + [y for i in range(1, 25) for y in s.sets.get('%s[%d]' % (q, i), [])]:
            if x.node[0] == 'ret': v.hole = True; continue
            w = s.value(x.node, x.env, deep + 1)
            if x.g and w.names and x.node[0] == 'name':                                        # if unit.Class.Type == "MotherShip" then table.insert(T, unit)
                l = [n for n in w.names if all(s.fits(g.cond, x.node[2], n, g.env) is not (not g.pol) for g in x.g)]
                if len(l) != len(w.names): w = w.copy(); w.names = l; w.one &= len(l) > 1
            if x.key != q: w = Val().join(w); v.many = True
            if x.fn not in s.t0 and not w.empty() and callee(x.node) not in SAME: w = Val().join(w); w.start = False
            v.join(w)
        s.busy.discard(q); v = Val().join(v)
        v.label = q.split('.')[-1].split(':')[-1].split('@')[0]
        if not s.busy and not s.bind: s.vmemo[q] = v
        return v

    # ---- time and phases
    def _start(s):
        """t0[function] = seconds from the start when only plain calls and constant delays lead there; tick = the functions looked at all the time; poll = those that call themselves again"""
        s.t0 = {f: 0.0 for f in ROOTS + ('(tệp)',) if f in s.fns}; s.tick = set(); s.film = set()
        todo = list(s.t0)
        for f in s.live:
            for e in s.inc.get(f, []):
                if e.how in ('SetThink',): s.tick.add(f)
        s.tick = in_order(s.tick, s.fns)
        s.once = {id(g) for f in s.tick for x in s.sites[f] for g in x.g if g.body and s.first_run(f, g)}
        for f in s.tick:
            for e in s.out[f]:
                if e.to not in s.tick and e.to not in s.t0 and s.in_first(e.site):
                    d = (s.const(e.delay, e.site.env) or [None])[0] if e.delay and e.how in DELAY else 0.0 if e.how in ('call', 'pcall') else None
                    if d is not None: s.t0[e.to] = d; todo.append(e.to)
        while todo:
            f = todo.pop(0)
            for e in s.out[f]:
                if e.to in s.t0 or e.to in s.tick or any(not s.plain(g) for g in e.site.g): continue
                d = 0.0 if e.how in ('call', 'pcall', 'CreateScript', 'ref') else (s.const(e.delay, e.site.env) or [None])[0] if e.delay and e.how in DELAY else None
                if d is not None: s.t0[e.to] = s.t0[f] + d; todo.append(e.to)
        s.poll = {f for f in s.live if any(e.to == f and e.how != 'call' for e in s.out[f])}

    def first_run(s, f, g):
        """`if not X then X = true ... end` at the top of the think function: the first look, right after the start"""
        e, pol = bare(g.cond), g.pol
        while e[0] == 'un' and e[2] == 'not': e, pol = bare(e[3]), not pol
        q = not pol and e[0] in ('index', 'name') and s.key(e, g.env)
        if not q or ':' in q: return False
        y = [x for x in s.sets.get(q, []) if x.node[0] == 'true']
        if len(y) == 1 and y[0].fn != f: return not y[0].g and any(e.how == 'call' and e.to == y[0].fn and g in e.site.g and all(s.plain(h) or h is g for h in e.site.g) for e in s.out[f])
        return len(y) == 1 and g in y[0].g and all(s.plain(h) or h is g for h in y[0].g)

    def in_first(s, x): return any(id(g) in s.once for g in x.g) and all(id(g) in s.once or s.plain(g) for g in x.g)

    def plain(s, g):
        """a guard that says nothing: EndMission, Started ..."""
        t = lua(g.cond); return bool(re.fullmatch(r'(not )?\(?(this|Mission)\.(EndMission|Started|MissionEnd|Completed|MissionCompleted|MissionFailed)\)?|luaMessageHandler\(.*\) == "killed"|(not )?Mission|Mission == nil', t))

    def _phase(s):
        cand = collections.defaultdict(set)
        for k, v in s.sets.items():
            if re.match(r'Mission\.\w*(Phase|Stage|phase|stage)\w*$', k):
                for x in v:
                    c = x.node[0] in ('num', 'un') and s.const(x.node, x.env)
                    if c: cand[k].add(c[0])
                    elif x.node[0] == 'name' or s.plus(x, k): cand[k] |= {'+', '++'}           # StepPhase(n), Phase = Phase + 1
        if s.kit: cand = {KITVAR: cand.get(KITVAR, {1.0})}
        cand = {k: v for k, v in cand.items() if re.search(r'(Phase|Stage|phase|stage)(\d*|Num|Nr)$', k)}
        s.pvar = max(cand, key=lambda k: (k == 'Mission.MissionPhase' and len(cand[k]) > 1, len(cand[k]), -s.sets[k][0].n)) if cand else None
        if s.pvar and len([v for v in cand[s.pvar] if v]) < 1: s.pvar = None
        s.fph, s.psets, s.pvals, s.alias = {}, [], [], {}
        for _ in range(8) if s.pvar else ():
            new = []
            for x in s.sets[s.pvar]:
                c = s.const(x.node, x.env) if x.node[0] != 'name' else None
                if c: new.append((c[0], x)); continue
                b = x.node[0] == 'name' and x.env.get(x.node[2])
                if b and b[0] == 'param':
                    for e in s.inc.get(x.fn, []):
                        a = s.args_of(x.fn, b[2], [e]); c = a and s.const(*a[0])
                        if c: new.append((c[0], e.site))
                elif s.plus(x, s.pvar) and s.fph:
                    for y in [x] if len(s.phases(x, False) or ()) == 1 else [e.site for e in s.inc.get(x.fn, [])]:
                        p = s.phases(y, False)
                        if p and len(p) == 1: new.append((min(p) + 1, y))
            same = len(new) == len(s.psets) and s.fph; s.psets = new; s.pvals = sorted({v for v, _ in new})
            if same: break
            s._fph()

    def plus(s, x, k): return x.node[0] == 'bin' and x.node[2] == '+' and s.key(W.base(x.node[3]), x.env) == k and x.node[4][0] == 'num' and x.node[4][2] == '1'

    def restrict(s, e, pol, env):
        """the phase values a condition leaves, None = says nothing about the phase"""
        e, env = s.deref(e, env); k = e[0]
        if k == 'un' and e[2] == 'not': return s.restrict(e[3], not pol, env)
        if k == 'bin' and e[2] in ('and', 'or'):
            a, b = s.restrict(e[3], pol, env), s.restrict(e[4], pol, env)
            if (e[2] == 'and') == pol: return a if b is None else b if a is None else a & b
            return None if a is None or b is None else a | b
        if k == 'bin' and e[2] in ('==', '~=', '<', '>', '<=', '>='):
            a, b, op = e[3], e[4], e[2]
            if s.key(b, env) == s.pvar: a, b, op = b, a, op.translate(str.maketrans('<>', '><'))
            c = s.key(a, env) == s.pvar and s.const(b, env)
            if c: return {v for v in s.pvals if W.OPS[op](v, c[0]) == pol}
        return None

    def phases(s, x, own=True):
        """the set of phases a site can run in; None = any. own: a block that sets the phase belongs to the phase it sets"""
        if not s.pvar: return None
        out = None
        for g in x.g:
            r = s.restrict(g.cond, g.pol, g.env)
            if r is not None: out = r if out is None else out & r
        v = s.sets_phase(x) if own else None; f = s.fph.get(x.fn, set())
        r = {v} if v is not None else out if f is None else f if out is None else (out & f or out)
        return r and {s.alias.get(q, q) for q in r}

    def sets_phase(s, x):
        """the phase the nearest block around a site sets itself"""
        best = None
        for v, y in s.psets:
            if y.fn == x.fn and all(g in x.g for g in y.g) and (best is None or len(y.g) >= best[0]): best = len(y.g), v
        return best and best[1]

    def _fph(s, root=None):
        """phases of every function: the union over the places that start it, to a fixed point (None = any)"""
        s.fph = {f: None if f in s.tick else root if f in ROOTS or f == '(tệp)' else set() for f in s.live}
        for _ in range(60):
            same = True
            for f, old in s.fph.items():
                if old is None: continue
                new = set(old)
                for e in s.inc.get(f, []):
                    if e.site.fn == f: continue
                    p = s.phases(e.site)
                    if p is None: new = None; break
                    if p and (e.how in LATER or f in s.poll): p = {v for v in s.pvals if v >= min(p)}               # it may come in any step from then on
                    new |= p
                if new != old: s.fph[f] = new; same = False
            if same: break


    # ---- when does a place run
    def text_of(s, c):
        if c.kind == 'start': return 'vào trận' if not c.t else '%s sau khi vào trận' % W.secs(c.t)
        return '%s sau khi %s' % (W.secs(c.d), c.core) if c.d else c.core

    def causes(s, x, c):
        """[Cause] for a site: its own conditions put together with what starts its function"""
        rest = {g.chain for g in x.g if g.body and not g.pol}                                  # in the last `else` of a chain the arms before it are the whole condition
        gs = [g for g in x.g if not s.plain(g) and not (g.of and id(g.of) in s.final and g.chain not in rest)]
        line = int(gs[-1].line if gs else x.line); out = []
        by = [g for g in gs if any(n[0] == 'name' and s.is_param(n[2], g.env, x.fn) for n in L.walk(g.cond))]; made = {}
        for b, e in s.starts_of(x.fn, c):
            k = id(e) if by else 0                                                             # `if won then` in luaEnd(won): only the calls that give true
            if k not in made:
                keep = s.bind; s.bind = {(x.fn, i): z[0] for i in range(len(s.fns[x.fn][2])) for z in [s.args_of(x.fn, i, [e])] if z} if by and e else {}
                made[k] = s.guards(gs, c.but(x=x)); s.bind = keep
            t, ok = made[k]; t = W.flat(t)
            if t is False: continue
            if not isinstance(t, str): out.append(Cause(b.core, b.kind, b.ok and ok, b.line or int(x.line), b.d, b.t)); continue
            if b.kind in ('start', 'tick') or x.fn in s.poll: n = Cause(t, 'state', ok, line)
            elif c.deep and t.count('\x01') == 1 and t.split('\x01')[1] in W.ALIVE or c.deep and any(t.endswith(' ' + w) and ' và ' not in t and ',' not in t for w in W.ALIVE): n = Cause(b.core, b.kind, b.ok and ok, b.line or line, b.d, b.t)
            elif b.kind == 'state' and not b.d: n = Cause(t if t in b.core else b.core if b.core in t else '%s và %s' % (b.core, t), 'state', ok and b.ok, line)
            else: n = Cause('%s, nếu %s' % (s.text_of(b), t), 'event', ok and b.ok, line)
            out.append(n)
        seen = {}
        for b in out: seen.setdefault((b.core, b.d, b.kind), b)
        return list(seen.values())

    def starts_of(s, f, c):
        """[(Cause, the edge it comes by)] for a function"""
        if s.kit and f.startswith(GLUE) and f != GLUE:
            w = KITFN.match(f); t = s.kit['stages'][int(w[2]) - 1]['waves'][int(w[3])]['group'] if w and w[1] == 'Wave' else None
            return [(Cause('nhóm %s xuất hiện' % t if t else 'bước %s %s' % (w[2], 'bắt đầu' if w[1] == 'Stage' else 'xong') if w else '', 'event' if w else 'tick', line=s.last), None)]
        if f in s.t0: return [(Cause('vào trận', 'start', t=s.t0[f]), None)]
        if f in s.tick: return [(Cause('', 'tick'), None)]
        if f != c.begin and s.step_of(f) is not None: return [(Cause('bước %s bắt đầu' % W.num(s.step_of(f)), 'event', line=int(s.at[f])), None)]
        q = (f, 'when'); m = (f, c.deep, c.own, c.begin)
        if m in s.wmemo: return s.wmemo[m]
        if q in s.busy: return []
        s.busy.add(q); out = []; edges = [e for e in s.inc.get(f, []) if e.site.fn != f]
        if len(edges) > 1: edges = [e for e in edges if e.how != 'SetSkipMovie'] or edges
        for e in edges[:12]: out += [(b, e) for b in s.over(e, c)]
        s.busy.discard(q); seen = {}
        for b, e in out: seen.setdefault((b.core, b.d, b.kind, id(e) if s.fns[f][2] else 0), (b, e))
        out = list(seen.values())
        if not any(isinstance(b, tuple) and b[1] == 'when' for b in s.busy): s.wmemo[m] = out
        return out

    def step_of(s, f):
        """the step a function starts whenever it runs"""
        if not hasattr(s, 'heads'):
            s.heads = {}
            for v, y in s.psets:
                if not s.is_start(y) and all(s.plain(g) or s.restrict(g.cond, g.pol, g.env) is not None for g in y.g): s.heads[y.fn] = v
        return s.heads.get(f)

    def is_param(s, n, env, f):
        b = env.get(n)
        while b and b[0] == '=':
            e = bare(b[1])
            if e[0] != 'name': return any(q[0] == 'name' and s.is_param(q[2], b[2], f) for q in L.walk(e))
            b = b[2].get(e[2])
        return bool(b and b[0] == 'param' and b[1] == f)

    def over(s, e, c):
        """the causes of the function an edge leads to"""
        x, how, a = e.site, e.how, e.site.node[3] if e.site.kind == 'call' else []
        if how in ('AddListener',):
            t, ok = s.heard(a, x.env, c); return [Cause(t, 'event', ok, int(x.line))]
        if how in ('AddProximityTrigger', 'AddLineOfSightTrigger', 'luaCheckDistance') and len(a) >= 4:
            i, j, r = (0, 3, 4) if how != 'luaCheckDistance' else (0, 1, 2)
            if len(a) > r:
                p, v, ok = s.spot(a[i], x.env, c); q, w, ok2 = s.spot(a[j], x.env, c); m = s.metres(a[r], x.env)
                if ok and ok2 and m: return [Cause('%s %s %s %s' % (p, 'tới gần' if how != 'AddLineOfSightTrigger' else 'thấy', q, 'dưới ' + m[0] if how != 'AddLineOfSightTrigger' else 'trong tầm ' + m[0]), 'event', True, int(x.line))]
            return [Cause(s.quote(x), 'event', False, int(x.line))]
        if how in ('luaCheckDeath', 'luaCheckArrival', 'luaCheckExit', 'luaCheckAmmo', 'luaCheckRecon') and a:
            t, v, ok = s.who(a[0], x.env, c); k = {'luaCheckDeath': W.CAT[s.cat(v)][1], 'luaCheckArrival': 'tới nơi', 'luaCheckExit': 'rời bản đồ', 'luaCheckAmmo': 'hết đạn', 'luaCheckRecon': 'bị phát hiện'}[how]
            return [Cause('%s %s' % (t, k), 'event', ok, int(x.line))]
        if how == 'AddSquadOrdnanceDroppedTrigger' and a:
            t, v, ok = s.who(a[0], x.env, c); return [Cause(t + ' đã thả bom / ngư lôi', 'event', ok, int(x.line))]
        base = s.causes(x, c)
        if how in ('call', 'pcall'): return base
        if how == 'dialog': return [Cause('nói xong lời thoại %s (mở khi %s)' % (e.arg[2], s.text_of(b)) if b.kind != 'tick' else 'nói xong lời thoại ' + e.arg[2], 'event', b.ok, b.line) for b in base]
        if how in DELAY:
            r = s.const(e.delay, x.env) if e.delay else None; k = s.rnd(e.delay, x.env) if e.delay and not r else None; o = s.options(e.delay, x.env) if e.delay and not r and not k else []
            if r and not r[0]: return base
            out = []
            for b in base:
                if b.kind == 'tick': out.append(b); continue
                t = s.text_of(b)
                if r and b.kind == 'start' and how not in ('Countdown', 'luaSetCountdown'): out.append(Cause('vào trận', 'event', b.ok, b.line, (b.t or 0) + r[0]))
                elif r and how in ('Countdown', 'luaSetCountdown'): out.append(Cause('đồng hồ đếm lùi %s (chạy từ lúc %s) hết giờ' % (W.secs(r[0]), re.sub('^lúc ', '', t)), 'event', b.ok, b.line))
                elif r: out.append(Cause(b.core, 'event', b.ok, b.line, (b.d or 0) + r[0]))
                else: out.append(Cause('%s sau khi %s' % ('%s–%s' % (W.num(k[0]), W.secs(k[1])) if k else '%s–%s' % (W.num(min(q[0] for q in o)), W.secs(max(q[0] for q in o))) if o else 'một lúc', t), 'event', b.ok, b.line))
            return out
        if how in SPAWN or how in ('luaSquadronSupply',): return base
        if how in ('luaIngameMovie', 'luaCamOnTargetFree', 'luaCamOnTarget', 'luaCamOnTargetNew', 'MovCamNew_AddPosition', 'luaCamIngameMovieAuto', 'luaCamGoRound', 'luaCrossFade', 'luaFadeAway', 'luaFadeIn', 'PlayBinkMovie', 'SetSkipMovie') or 'ovie' in (how or '') or 'Cam' in (how or ''):
            if x.fn in s.t0 and s.t0[x.fn] == 0 and any(g.body for g in x.g) and not all(b.ok for b in base): return [Cause('hết phim mở đầu', 'event', True, int(x.line))]     # which film is chosen does not matter
            return [Cause('hết phim mở đầu' if b.kind in ('start', 'tick') else b.core if b.core.startswith('hết ') and not b.d else 'hết đoạn phim mở ' + ('lúc ' if b.kind != 'state' or b.d else 'khi ') + s.text_of(b), 'event', b.ok, b.line) for b in base]
        if how in ('CreateScript', 'SetThink'): return [Cause('', 'tick')]
        return [Cause(s.quote(x), 'event', False, int(x.line))]

    def quote(s, x): return W.quote(x.line, lua(x.node) if x.node[0] == 'invoke' else s.lines[min(int(x.line), len(s.lines)) - 1].strip(), s.last)

    def heard(s, a, env, c):
        """the event a listener waits for"""
        t = fields(s.deref(a[2], env)[0]) if len(a) > 2 else {}; kind = a[0][2].lower() if a and a[0][0] == 'str' else ''
        def unit(k):
            if k not in t or t[k][0] == 'table' and not t[k][2]: return 'một đơn vị bất kỳ', Val(), True
            v = s.value(t[k], env).copy(); v.one = v.many or v.one; r = s.subject(v); return r[0], v, r[1]
        def lst(k): return [x for x in items(s.deref(t[k], env)[0])] if k in t else []
        me = any((q := s.const(x, env)) and 0 <= q[0] < 8 for k in ('lastAttackerPlayerIndex', 'attackerPlayerIndex') for x in lst(k)); by = ''
        for k in ('lastAttacker', 'attacker'):
            if lst(k) or k in t and t[k][0] != 'table':
                w = unit(k)
                if w[2]: by = ' bởi ' + w[0]
        if me: by = ' bởi người chơi'
        if kind == 'kill': u, v, ok = unit('entity'); return u + ' ' + W.CAT[s.cat(v)][1] + (' do ' + by[5:] if by else ''), ok
        if kind == 'hit':
            u, v, ok = unit('target'); h = [W.HIT.get(x[2].upper()) for x in lst('attackType') if x[0] == 'str']
            if any(x is None for x in h): ok = False
            return u + ' trúng ' + (' / '.join(h) if h and ok else 'đòn') + (' của ' + by[5:] if by else ''), ok
        if kind == 'recon':
            u, v, ok = unit('entity'); n = [s.const(x, env) for x in lst('newLevel')]; n = {int(x[0]) for x in n if x}; p = [s.const(x, env) for x in lst('party')]
            if n == {0}: return u + ' bị mất dấu', ok
            return u + ' bị %s%s' % ('phe %s ' % W.PARTY[int(p[0][0])] if len(p) == 1 and p[0] and p[0][0] in W.PARTY else '', 'nhận dạng' if n == {2} else 'phát hiện'), ok
        if kind == 'exitzone':
            u, v, ok = unit('entity'); n = [x[0] for x in lst('exited')]; return u + (' vào vùng rời bản đồ' if n == ['false'] else ' đã rời bản đồ' if n == ['true'] else ' tới vùng rời bản đồ'), ok
        if kind == 'input': return 'người chơi bấm phím', True
        if kind == 'command' or kind == 'target': return 'người chơi ra lệnh cho đơn vị', True
        if kind == 'hpevent': return 'một đơn vị xuống tới mức máu đã đặt', True
        if kind == 'gui': return 'người chơi dùng màn hình chỉ huy', True
        if kind == 'repair': return 'người chơi sửa tàu', True
        return W.HOLE, False

    def when(s, x, c):
        """the causes of a site as one text"""
        b = s.causes(x, c)
        if not b or len(b) > 5: return None, False
        if all(q.kind == 'tick' for q in b): return None, True
        t = []
        for q in b:
            if q.kind != 'tick' and s.text_of(q) not in t: t.append(s.text_of(q))
        return W.either(t), all(q.ok for q in b)

    # ---- what a place does
    def wrappers(s):
        """script functions that end the mission on every path: {name: win / loss}; the helpers' own names unless the script defines them itself"""
        s.enders = {n: h for n, h in END.items() if n not in s.fns}
        def final(b, how):
            for st in b:
                if st[0] == 'call' and callee(st[2]) in s.enders and s.enders[callee(st[2])] == how: return True
                if st[0] == 'call' and callee(st[2]) in ('luaDelay', 'Blackout') and any(s.enders.get(a[2] if a[0] in ('name', 'str') else None) == how for a in st[2][3]): return True
                if st[0] == 'call' and callee(st[2]) == 'luaDelay' and st[2][3] and st[2][3][0][0] == 'fn' and final(st[2][3][0][4], how): return True
                if st[0] == 'do' and final(st[2], how): return True
                if st[0] == 'if':
                    arms = [x for c, x in st[2] if not (lua(c).endswith('.EndMission') and ends(x))]
                    if arms and all(final(x, how) for x in arms) and (st[3] is not None and final(st[3], how) or lua(st[2][0][0]) in ('not Mission.EndMission', 'not this.EndMission')): return True
                if st[0] == 'return': return False
            return False
        s.final = set()                                                                        # arms that end the mission: that they were not taken goes without saying
        for _ in range(3):
            for f in s.live:
                if f not in s.enders and f not in ROOTS and f not in s.tick:
                    for how in ('win', 'loss'):
                        if final(s.fns[f][4], how): s.enders[f] = how
        for f in s.live:
            for x in s.sites[f]:
                if x.kind != 'call' or not (x.name in s.enders or any(e.site is x and (e.to in s.enders or s.both_ends(e.to)) and e.how in ('call', 'luaDelay', 'Blackout') for e in s.out.get(f, []))): continue
                for i, g in enumerate(x.g):
                    if g.body and all(s.plain(h) for h in x.g[i + 1:]): s.final.add(id(g))
        s.wmemo.clear()

    def both_ends(s, f):
        """luaEnd(won): every path ends the mission, one way or the other"""
        def over(b):
            for st in b:
                if st[0] == 'call' and callee(st[2]) in s.enders: return True
                if st[0] == 'if' and st[3] is not None and over(st[3]) and all(over(x) for _, x in st[2]): return True
                if st[0] == 'return': return False
            return False
        return over(s.fns[f][4])

    AI = re.compile(r'Navigator|Pilot|Squadron|Unit(Set|Free|Hold)|luaSetScriptTarget|SetShip|Torpedo|Artillery|LaunchSquadron|luaAirfieldManager|luaCapManager|luaLaunch|LaunchAirBase|SetRoleAvailable|SetForcedRecon|EntityTurn|SetFireTarget|JoinFormation|LeaveFormation|DisbandFormation|SetSkill|SetSubmarineDepth|AAEnable|RepairEnable|LandConvoy|luaIdle|SetAirBaseSlot|StartLanding|luaAirPatrol|SetCrew')

    def effect(s, x, deep=0):
        """[(rank, text, ai)] of one site"""
        c = W.Ctx(x)
        if x.kind == 'set':
            if x.key == s.pvar:
                v = [v for v, y in s.psets if y is x]; return [(1, 'sang bước %s' % W.num(v[0]) if v else 'sang bước kế', False)] if not s.is_start(x) else []
            return [(8, x.key, None)] if x.key.startswith('Mission.') and x.node[0] in ('true', 'false', 'num', 'nil', 'bin') and x.key.split('.')[1] not in W.NOISE else []
        n, a = x.name, x.node[3]
        if n in s.enders: return [(0, 'thắng nhiệm vụ' if s.enders[n] == 'win' else 'thua nhiệm vụ', False)]
        if n in ('luaObj_Add', 'luaObj_Completed', 'luaObj_Failed') and len(a) > 1:
            o = s.targets(x); w = {'luaObj_Add': 'giao %s', 'luaObj_Completed': 'hoàn thành %s', 'luaObj_Failed': '%s thất bại'}[n]
            return [(2, w % (s.obj_name(o[0]) + ''.join(', %d' % q[1] for q in o[1:])), False)] if o else [(2, w % 'một mục tiêu', False)]
        if n == 'luaObj_CompletedAll' or n == 'luaObj_FailedAll': return [(2, 'mọi mục tiêu còn mở được tính là ' + ('hoàn thành' if 'Comp' in n else 'thất bại'), False)]
        if n in SPAWN:
            v = s.appear(x)
            if v is None: return []
            t, ok = s.subject(v.copy()); return [(3, (t if ok else 'thêm đơn vị') + ' xuất hiện', False)]
        if n in ('luaStartDialog', 'StartDialog') or n in s.fns and a and a[0][0] == 'str' and a[0][2] in s.dialogs: return [(5, 'phát lời thoại' + (' ' + a[0][2] if a and a[0][0] == 'str' else ''), False)]
        if n in ('MissionNarrative', 'MissionNarrativeUrgent', 'luaNarrativeEnqueue') and a and a[0][0] == 'str': t = s.loc(a[0][2]); return [(5, 'hiện chữ “%s”' % t if t else 'hiện một dòng chữ', False)]
        if n in ('ShowHint', 'ShowHintForced', 'AddStoredHint'): return [(6, 'hiện lời chỉ dẫn', False)]
        if n in ('luaIngameMovie', 'luaCamOnTargetFree', 'luaCamOnTarget', 'luaCamOnTargetNew'): return [(5, 'chạy một đoạn phim', False)]
        if n in ('Kill', 'ExplodeToParts', 'BreakShip', 'luaMassKillDelayed', 'SetDeadMeat') and a:
            t, v, ok = s.who(a[0], x.env, c); return [(4, (t if ok else 'một đơn vị') + ' bị kịch bản cho nổ / xóa', False)]
        if n == 'AddDamage' and a: t, v, ok = s.who(a[0], x.env, c); return [(4, (t if ok else 'một đơn vị') + ' bị kịch bản trừ máu', False)]
        if n == 'SetInvincible' and a: t, v, ok = s.who(a[0], x.env, c); return [(6, (t if ok else 'một đơn vị') + (' hết' if len(a) > 1 and a[1][0] == 'false' else ' được') + ' bất tử', False)]
        if n == 'SetParty' and len(a) > 1 and s.const(a[1], x.env) and lua(a[0]) not in ('this', 'Mission'): t, v, ok = s.who(a[0], x.env, c); return [(4, '%s đổi sang phe %s' % (t if ok else 'một đơn vị', W.PARTY.get(s.const(a[1], x.env)[0])), False)]
        if n in ('AddPowerup', 'luaMissionAddPowerUp'): return [(4, 'thưởng một kỹ năng hỗ trợ', False)]
        if n in ('Countdown', 'luaStartCountdown'): return [(4, 'bắt đầu đồng hồ đếm lùi', False)]
        if n == 'luaCheckpoint': return [(4, 'ghi điểm lưu', False)]
        if n and s.AI.match(n):
            t = ''
            if a and n.startswith(('Navigator', 'Pilot', 'luaSetScriptTarget', 'UnitSet', 'UnitFree')):
                t, v, ok = s.who(a[1] if n == 'luaSetScriptTarget' and len(a) > 1 else a[0], x.env, c); t = t if ok else ''
            return [(7, 'ra lệnh cho ' + t if t else 'ra lệnh cho máy điều khiển', True)]
        if n in ('luaCheckMusic', 'Music_Control_SetLevel', 'luaCheckMusicSetMinLevel'): return [(9, 'đổi nhạc', False)]
        return []

    def effects(s, sites, deep=0, seen=()):
        """[(rank, text, ai)] of a list of sites with the functions they start (2 levels)"""
        out = []
        for x in sites:
            out += s.effect(x, deep)
            if x.kind == 'call' and x.name not in s.enders and deep < 3:
                for e in s.out.get(x.fn, []):
                    if e.site is x and e.to not in seen and e.how not in ('SetThink', 'AddListener', 'AddProximityTrigger', 'CreateScript', 'SetSkipMovie') and e.to not in s.enders:
                        r = s.effects(s.sites[e.to], deep + 1, seen + (e.to, x.fn))
                        d = s.const(e.delay, x.env) if e.how in DELAY and e.delay else None
                        out += [(a + (0.1 if d else 0), '%s sau: %s' % (W.secs(d[0]), t) if d and d[0] and ai is not None and ' sau: ' not in t else t, ai) for a, t, ai in r]
                    elif e.site is x and e.to in s.enders: out.append((0, 'thắng nhiệm vụ' if s.enders[e.to] == 'win' else 'thua nhiệm vụ', False))
        return out

    def what(s, sites, most=3):
        """(text, ai, story) what a block does; ai: only orders to the computer's units"""
        e = s.effects(sites); s.told = set(); best = []
        for a, t, ai in sorted((x for x in e if x[2] is not None), key=lambda x: int(x[0])):
            if t not in best and not any(t.split(' sau: ')[-1] == b.split(' sau: ')[-1] for b in best): best.append(t)
        story = any(ai is False and a < 7 for a, t, ai in e); flags = [t for a, t, ai in e if ai is None]
        if not best: return '', bool(e) and not flags, False, flags
        top = [t for t in best if not t.startswith('ra lệnh') and t != 'đổi nhạc'] or best[:2]
        return ', '.join(top[:most]) + (' …' if len(top) > most else ''), not story and not flags, story, flags

    def block(s, x_fn, g): return [x for x in s.sites[x_fn] if g in x.g]

    def appear(s, x):
        """Val of the units a spawn call brings; None when it is only a helper's inner call"""
        n, a = x.name, x.node[3]
        if not a: return None
        v = s.value(x.node, x.env) if n != 'luaGenerateObjects' else s.value(a[0], x.env)
        if n in ('luaGenerateObjectsDelayed', 'luaSpawnDelayed'): v = s.value(a[0], x.env)
        v = v.copy(); v.one = False if v.many or len(v.names) > 1 else v.one
        if len(v.names) + len(v.new) > 1: v.many = True
        return v

    def target(s, x):
        t = s.targets(x); return t[0] if len(t) == 1 else None

    def targets(s, x):
        """the objectives a call is about: one, or those of `for n = 1, 3 do`"""
        a = x.node[3]; lv = s.deref(a[0], x.env)[0] if a else ('nil',); i = len(a) > 1 and s.const(a[1], x.env)
        if lv[0] != 'str' or len(a) < 2: return []
        if i: return [(lv[2], int(i[0]))]
        r = s.span(a[1], x.env); return [(lv[2], n) for n in r] if r else []

    def span(s, e, env):
        """the numbers of a loop variable `for n = 1, 3`; None = no such loop"""
        e, env = s.deref(e, env); b = env.get(e[2]) if e[0] == 'name' else None
        c = [s.const(q, b[2]) for q in b[1]] if b and b[0] == 'count' else []
        return range(int(c[0][0]), int(c[1][0]) + 1) if len(c) == 2 and all(c) and c[1][0] - c[0][0] < 20 else None

    def obj_name(s, o): return '%s %d' % (W.LEVEL.get(o[0], o[0]), o[1])

    def loc(s, key):
        """the Vietnamese text of a lockit key or of a literal English text; None when there is none"""
        m = re.fullmatch(r'<(\w+)>', key); x = s.sets.get('NMT.' + m[1]) if m else None
        if x and x[0].node[0] == 'str': key = x[0].node[2]                                     # <obj1> = NMT.obj1
        d = lockit(); t = d.get(key.lstrip('.'))
        if t is None:
            h = 0xCBF29CE484222325
            for b in key.encode('latin-1', 'replace'): h = ((h ^ b) * 0x100000001B3) & 0xFFFFFFFFFFFFFFFF
            t = d.get('L.%016x' % h)
        return t and t.replace('##', ' ').strip()


# ----------------------------------------------------------------------------------------------- kit missions
KITFN = re.compile(GLUE + r'(Stage|End|Wave)(\d+)(?:_(\d+))?$')
def unrun(text):
    """a compiled script without the stage runtime: its places stay where they are"""
    m = re.search(r'(?s)^-- ==== missionkit stage runtime.*?^-- ==== end of mk_stages\.lua[^\n]*', text, re.M)
    return text if not m else text[:m.start()] + re.sub(r'[^\n]', ' ', m[0]) + text[m.end():]


def kit_of(js, text):
    """the stages, groups, objectives and rules of a kit mission: of its JSON, or of the MK table of a compiled script. None = a stock mission"""
    if js.get('mk') and js.get('stages'):
        r = js.get('rules') or {}; s = js.get('strings') or {}; pre = js['mk'].get('key_prefix', ''); hooks = js['mk'].get('hooks') or {}
        k = dict(stages=js['stages'], objectives=js.get('objectives', []), rules=r, fields=r.get('fields'), fields_vi=r.get('fields_vi'), hooks=hooks, roots=[js['mk'].get(x) for x in ('think', 'tick')], effects=js.get('effects') or [], src='json:')
        k['groups'] = {g['id']: dict(units=list(g.get('units') or []), leader=g.get('leader'), side=g.get('side'), start=g.get('spawn') == 'start') for g in js.get('groups', [])}
        k['say'] = lambda key: next((s[q].get('vi') or s[q].get('en') for q in (key, pre + key, key.split('.')[-1]) if isinstance(s.get(q), dict)), None)
        return k
    if not re.search(r'^MK = \{', text, re.M) or '-- ==== end of mk_stages.lua' not in text: return None
    def data(e):
        if e[0] == 'table':
            if e[2] and all(k is None for k, _ in e[2]): return [data(v) for _, v in e[2]]
            return {k[2]: data(v) for k, v in e[2] if k and k[0] == 'str'}
        if e[0] == 'fn': r = [x for x in e[4] if x[0] == 'return']; return lua(r[0][2][0]) if r and r[0][2] else 'false'
        return {'str': lambda: e[2], 'true': lambda: True, 'false': lambda: False}.get(e[0], lambda: _calc(e) if e[0] in ('num', 'un', 'bin') else None)()
    m = re.search(r'(?ms)^MK = (\{.*?^\})', text); t = data(parse_expr(m[1])) or {}
    if not t.get('stages'): return None
    return dict(stages=t['stages'], objectives=t.get('objectives') or [], rules=t.get('rules') or {}, fields=None, hooks=t.get('hooks') or {}, roots=[], effects=t.get('effects') or [], src='MK:',
                groups={i: dict(units=list(g.get('units') or []), leader=g.get('leader'), side=g.get('side'), start=g.get('spawn') == 'start') for i, g in (t.get('groups') or {}).items()}, say=lambda key: None)


def glue(k, text):
    """what the stage runtime calls, as Lua behind the end of the script: so the hooks have a place and a step"""
    h = k['hooks']; out = ['', 'function %s() SetThink(this, "%sTick")' % (GLUE, GLUE), 'Mission.MkT0 = GameTime()', 'Mission.MkStage = 1', 'end']; tick = ['function %sTick()' % GLUE]
    call = lambda f, *a: '%s(%s)' % (f, ', '.join(a)) if f else ''
    for i, st in enumerate(k['stages']):
        n = i + 1; st.setdefault('waves', []); st['waves'] = st['waves'] or []
        out += ['function %sStage%d() Mission.MkStage = %d' % (GLUE, n, n), call(st.get('on_start'), str(n)), call(h.get('stage'), str(n), '"start"'), 'end', 'function %sEnd%d()' % (GLUE, n), call(st.get('on_end'), str(n)), call(h.get('stage'), str(n), '"done"'), 'end']
        for j, w in enumerate(st['waves']): out += ['function %sWave%d_%d()' % (GLUE, n, j), call(h.get('wave'), '"%s"' % w['group'], 'MK_GroupUnits("%s")' % w['group']), call(w.get('on_spawn'), 'MK_GroupUnits("%s")' % w['group'], '"%s"' % w['group']), 'end']; tick.append('if Mission.MkStage >= %d then %sWave%d_%d() end' % (n, GLUE, n, j))
        tick += ['if Mission.MkStage == %d and MkNever() then %sEnd%d()' % (n, GLUE, n), '%sStage%d()' % (GLUE, n + 1) if n < len(k['stages']) else '', 'end']
    tick += [call(h.get(x), 'MkNone()') for x in ('setup', 'enemies', 'units', 'say', 'save', 'load', 'status', 'busy', 'next_unit')] + [call(e.get('apply'), 'MkNone()') for e in k['effects'] if isinstance(e, dict)] + [call(f, 'this') for f in k['roots'] if f and len(re.findall(r'\b%s\b' % re.escape(f), text)) == 1]
    return '\n'.join(out + tick + ['end', ''])


_lockit = {}
def lockit():
    """key -> text of lockit/bsp_vi.lan of the stage or the game; empty when it is not there"""
    p = M.game_path('lockit/bsp_vi.lan')
    if p not in _lockit:
        sys.path.insert(0, str(Path(__file__).resolve().parent.parent / 'loc'))
        import lan
        _lockit.clear(); _lockit[p] = dict(lan.read_lan(str(p))) if p else {}
    return _lockit[p]


# ----------------------------------------------------------------------------------------------- the answer
def ctx_of(js, lua_text, rel=''): return Ask(js, lua_text, rel)


def say(expr, ctx, env=None):
    """a Lua condition (text or node) in Vietnamese: (vi, ok)"""
    e = parse_expr(expr) if isinstance(expr, str) else expr; ctx.told = set()
    t, ok = ctx.cond(e, True, env or {}, W.Ctx(keep=True))
    if t is True or t is False: t = 'luôn đúng' if t else 'không bao giờ đúng'
    t = W.flat(t) if t else W.quote(0, lua(e), 1); return re.sub(r'\[dòng \d+: ', '[', t) if isinstance(expr, str) else t, bool(ok and t)


class Reader:
    def __init__(s, a):
        s.a = a; a.wrappers(); s.zones, s.numbers, s.by_num = [], [], {}

    # numbers
    def number(s, nodes, unit, kind, what, func):
        """registers the number tokens as they stand in the file; tokens joined by a sum on one line (60*6) are one number. -> id of the first"""
        a = s.a; ids = []; nodes = sorted({n[1].off: n for n in nodes if hasattr(n[1], 'off')}.values(), key=lambda n: n[1].off); groups = []
        for n in nodes:
            if groups and re.fullmatch(r'[ \t]*[*/+\-][ \t]*', a.text[groups[-1][1]:n[1].off]): groups[-1][1] = n[1].end
            else: groups.append([n[1].off, n[1].end])
        for off, end in groups:
            if off >= a.end: continue
            if re.search(r'(?:[=(,{<>~]|return|and|or)[ \t]*-$', a.text[max(0, off - 12):off]): off -= 1
            ln, col = a.place(off); text = a.text[off:end]
            if (ln, col) in s.by_num:
                r = s.by_num[ln, col]
                if what and (not r['what'] or r['what'].startswith('chờ') and kind == 'wave'): r['what'] = what
                ids.append(r['id']); continue
            try: v = eval_num(text)
            except (ValueError, ZeroDivisionError): continue
            assert a.lines[ln - 1][col:col + len(text)] == text, (ln, col, text)
            r = dict(id=len(s.numbers), line=ln, col=col, len=len(text), text=text, value=v, unit=unit, what=what, func=func, kind=kind)
            s.numbers.append(r); s.by_num[ln, col] = r; ids.append(r['id'])
        return ids[0] if ids else None

    def scan(s):
        """every condition of the living functions: its zones, its numbers, what it opens"""
        a = s.a; done = set()
        for f in a.fns:
            if f not in a.live: continue
            for x in a.sites[f] + a.rets[f]:
                for g in x.g:
                    if g.body is None or id(g) in done: continue
                    done.add(id(g)); s.arm(f, g, x)
            for x in a.sites[f]:
                if x.kind == 'call': s.asks(f, x, done)
        for f in a.live:
            for e in a.out.get(f, []):
                if e.how in DELAY and e.delay:
                    r = a.const(e.delay, e.site.env); o = a.options(e.delay, e.site.env); k = a.rnd(e.delay, e.site.env)
                    nodes = r[1] if r else [n for q in o for n in q[1]] or (k[2] if k else [])
                    if nodes:
                        w = '' if e.to == f and f in a.poll else a.what(a.sites[e.to])[0] if e.to not in a.enders else 'thắng nhiệm vụ' if a.enders[e.to] == 'win' else 'thua nhiệm vụ'
                        s.number(nodes, 's', 'delay', 'bao lâu lại kiểm tra một lần' if e.to == f and f in a.poll and e.how == 'luaDelay' and not w and not (r and r[0] > 5) else 'chờ bao lâu rồi tới: ' + w if w else 'thời gian chờ trước bước kế', f)
        for x in a.calls('luaDelaySet', 'SetWait'):
            i = 2 if x.name == 'luaDelaySet' else 1; r = len(x.node[3]) > i and a.const(x.node[3][i], x.env)
            if r and r[1]: s.number(r[1], 's', 'delay', 'thời gian chờ trước khi đổi trạng thái' if x.name == 'luaDelaySet' else 'bao lâu lại kiểm tra một lần', x.fn)

    def arm(s, f, g, x):
        a = s.a; a.told = set(); sites = a.block(f, g); txt, ai, story, flags = a.what(sites, 3); a.told = set()
        c = W.Ctx(x, line=g.line, guard=g, rec=story or bool(flags)); a.stat[2] += not c.rec
        if flags and not story: txt = txt or s.flag_use(flags)
        t, ok = a.cond(g.cond, g.pol, g.env, c)
        who = W.flat(t) if isinstance(t, str) else ''
        for z in c.zones: s.zone(z, f, g.line, who if ok else '', txt, ai and not flags)
        for nodes, unit, kind in c.nums: s.number(nodes, unit, kind, ('khi %s: %s' % (who, txt or 'đổi hướng xử lý')) if who and ok and kind != 'wave' else 'cứ bao lâu một lần: ' + txt if kind == 'wave' and txt else 'mốc trong điều kiện: ' + txt if txt else 'mốc trong một điều kiện', f)

    def flag_use(s, flags):
        """a block that only notes something: what is done with the note"""
        a = s.a; out = []
        for k in flags[:3]:
            for f in a.live:
                for x in a.sites[f]:
                    for g in x.g:
                        if g.body is not None and k in {a.key(n, g.env) for n in L.walk(g.cond) if n[0] in ('index', 'name')}:
                            w = a.effect(x) if x.kind == 'call' or x.key == a.pvar else []
                            out += [t for r, t, ai in w if ai is False and r < 6 and t not in out]
        return 'ghi nhận, để sau đó: ' + ', '.join(out[:3]) if out else 'ghi nhận lại'

    def asks(s, f, x, done):
        """places asked for outside an if: triggers, and lists of ships around that no condition looks at"""
        a, n, v = s.a, x.name, x.node[3]; c = W.Ctx(x)
        if n in ('AddProximityTrigger', 'luaCheckDistance') and len(v) > 2:
            i, j, r = (0, 3, 4) if n == 'AddProximityTrigger' else (0, 1, 2)
            if len(v) <= r: return
            p, vv, ok = a.spot(v[i], x.env, c); q, w, ok2 = a.spot(v[j], x.env, c); m = a.metres(v[r], x.env); to = [e.to for e in a.out[f] if e.site is x]; txt = a.what([y for t in to for y in a.sites[t]])
            s.zone(dict(kind='proximity', v=vv, w=w, tv=p, tw=q, r=m and m[1], op='<', nums=m[2] if m else [], ok=ok and ok2), f, x.line, '%s tới gần %s%s' % (p, q, ' dưới ' + m[0] if m else '') if ok and ok2 else '', txt[0], txt[1])
        elif n in W.AROUND and len(v) > 1 and not any(z['src'] == 'lua:%d' % x.line for z in s.zones):
            q, w, ok = a.spot(v[0], x.env, c); m = a.metres(v[1], x.env); who = a.side_text(x.node, v, x.env, n); after = [y for y in a.sites[f] if y.n > x.n and all(g in y.g for g in x.g)]; txt = a.what(after)
            if m and (m[1] or 0) < 150000 or not m: s.zone(dict(kind='around', w=w, v=None, who=who, tw=q, r=m and m[1], op='<', nums=m[2] if m else [], ok=ok), f, x.line, '%s trong vòng %s quanh %s' % (who, m[0] if m else '? m', q) if ok else '', txt[0], txt[1])

    def zone(s, z, f, line, cond, txt, ai):
        a = s.a; v, w = z.get('v'), z.get('w')
        if v is not None and w is not None and a.where(v) and not a.where(w): v, w = w, v; z['tv'], z['tw'] = z.get('tw'), z.get('tv')
        at = {}
        if w is not None:
            p = a.where(w)
            if w.names: at['name' if len(w.names) == 1 else 'names'] = w.names[0] if len(w.names) == 1 else w.names
            if p: at['x'], at['z'] = p
            if len(w.pos) > 1: at['many'] = [list(p) for p in w.pos]
        if z.get('axis'): at = {z['axis']: z['at']}
        n = s.number(z['nums'], 'm', 'distance', '', f) if z.get('nums') else None
        r = dict(id=len(s.zones), kind=z['kind'], who=list(v.names) if v is not None else [], who_text=z.get('who') or z.get('tv') or (a.subject(v)[0] if v is not None else ''), at=at, r=z.get('r'), box=z.get('box'), op=z.get('op', '<'),
                 what=W.cap(cond + (' → ' + txt if txt else '')) if cond else 'Kịch bản hỏi khoảng cách / vị trí ở đây%s; máy chưa dịch được trọn điều kiện' % (' → ' + txt if txt else ''), src='lua:%d' % line, func=f.split('/')[0], num=n)
        if ai: r['ai'] = True
        if not any(all(q[k] == r[k] for k in ('kind', 'who', 'at', 'r', 'op', 'src')) for q in s.zones): s.zones.append(r)


def eval_num(t):
    """the value of a chain of numbers as written: 60*6"""
    if not re.fullmatch(r'[\d.eExXa-fA-F*/+\- \t]+', t): raise ValueError(t)
    v = _calc(parse_expr(t)); return int(v) if v == int(v) else v
def _calc(e):
    if e[0] == 'num': return float(e[2]) if not e[2].lower().startswith('0x') else float(int(e[2], 16))
    if e[0] == 'un': return -_calc(e[3])
    if e[0] == 'bin': x, y = _calc(e[3]), _calc(e[4]); return {'+': x + y, '-': x - y, '*': x * y}[e[2]] if e[2] in '+-*' else x / y
    raise ValueError(e)


class Story(Reader):
    """steps, objectives and ends of a stock script"""
    def ctx(s, x, **k): return W.Ctx(x, **k)

    def sentences(s, x, most=6, **k):
        """[{vi, src, time}] for a site: one per cause"""
        a = s.a; a.told = set(); out = []
        late = next((e for e in a.out.get(x.fn, []) if e.site is x and e.to in a.enders and (e.how in ('Countdown', 'luaSetCountdown') or e.delay and (a.const(e.delay, x.env) or [0])[0] >= 10)), None) if x.name not in a.enders else None
        cs = a.causes(x, s.ctx(x, **k))
        a.told = set(); cs = (a.over(late, s.ctx(x, rec=True, **k)) if late else a.causes(x, s.ctx(x, rec=True, **k))) if len(cs) else cs            # luaDelay(luaMissionFailed, 180)
        for c in cs:
            t = a.text_of(c) if c.kind != 'tick' else ''
            if W.HOLE in t: t = t.replace(W.HOLE, W.quote(c.line or x.line, a.lines[int(c.line or x.line) - 1].strip(), a.last))
            if not c.ok and '[' not in t and '“' not in t: t = (t + ' ' if t else '') + W.quote(c.line or x.line, a.lines[int(c.line or x.line) - 1].strip(), a.last)
            time = c.d if c.kind == 'event' and c.d and c.core == 'vào trận' else c.t if c.kind == 'start' else None
            r = dict(raw=t, vi=W.cap(t) if t else 'Ngay ở lượt kiểm tra đầu tiên của bước này', src='lua:%d' % (c.line or x.line), time=time, ok=c.ok)
            if not any(q['vi'] == r['vi'] for q in out): out.append(r)
        if len(out) > most: out = out[:most] + [dict(raw='trong %d trường hợp khác' % (len(out) - most), vi='… và %d trường hợp khác' % (len(out) - most), src='lua:%d' % x.line, time=None, ok=True)]
        return out

    def rel(s, n):
        """times inside step n: {function: (seconds after the step starts, guards that hold there)}; only plain calls and constant delays"""
        a = s.a; at = {}; todo = []
        for y in s.begins(n):
            if y.fn not in at: at[y.fn] = (0.0, [g for g in y.g]); todo.append(y.fn)
        if not todo or n == s.first and any(a.is_start(y) for y in s.begins(n)):
            for f, t in a.t0.items(): at.setdefault(f, (t, []))
            return at
        while todo:
            f = todo.pop(0); t, gs = at[f]
            for e in a.out[f]:
                if e.to in at or e.to in a.tick or any(g not in gs and not a.plain(g) and a.restrict(g.cond, g.pol, g.env) is None for g in e.site.g): continue
                if e.site.g and gs and not all(g in e.site.g for g in gs) : continue
                r = a.const(e.delay, e.site.env) if e.how in DELAY and e.delay else ([0.0] if e.how in ('call', 'pcall') else None)
                if r: at[e.to] = (t + r[0], []); todo.append(e.to)
        return at

    def begins(s, n): return s.starts.get(n, [])

    def time(s, x, at):
        a = s.a
        if x.fn not in at: return None
        t, gs = at[x.fn]
        if gs and not all(g in x.g for g in gs): return None
        return t if all(g in gs or a.plain(g) or a.restrict(g.cond, g.pol, g.env) is not None for g in x.g) and not x.loop or x.loop and all(g in gs or a.plain(g) for g in x.g) else None

    def plan(s):
        """the steps: phase values, or the places that add primary objectives, or one"""
        a = s.a; s.starts = {}; s.kind = 'one'
        if a.pvar:
            for v, y in a.psets: s.starts.setdefault(v, []).append(y)
            v = sorted(s.starts); real = [n for n in v if s.used(n)]
            t0 = {n: min([a.t0[y.fn] for y in s.starts[n] if y.fn in a.t0] or [-1]) for n in real}
            if len(real) > 2 and t0[real[0]] == 0 == t0[real[1]] and not any(y.g for y in s.starts[real[1]]):                                 # 0, then 1 at once: one step
                a.alias = {real[0]: real[1]}; s.starts[real[1]] = s.starts[real[0]] + s.starts[real[1]]; real = real[1:]
            if len(real) >= 2: s.kind = 'phase'; s.order = real; s.first = real[0]; return
            s.starts = {}
        a.pvar_off = a.pvar; adds = {}
        for x in a.calls('luaObj_Add'):
            o = s.a.target(x)
            if o and o[0] == 'primary' and x.fn not in adds: adds[x.fn] = x
        fs = sorted(adds, key=lambda f: a.target(adds[f])[1]); first = [f for f in fs if f in a.t0]
        rest = [f for f in fs if f not in a.t0 and f not in a.tick and f not in a.poll]
        if len(fs) >= 2 and len(rest) == len(fs) - len(first[:1]) and len(first) <= 1:
            def after(f):
                got, todo = set(), [f]
                while todo:
                    for e in a.out.get(todo.pop(), []):
                        if e.to not in got: got.add(e.to); todo.append(e.to)
                return got
            R = {f: after(f) for f in rest}
            for _ in rest:                                                                     # the number of an objective is mostly its order; the calls know better
                for i in range(len(rest) - 1):
                    if rest[i] in R[rest[i + 1]] and rest[i + 1] not in R[rest[i]]: rest[i], rest[i + 1] = rest[i + 1], rest[i]
            heads = (first or [None]) + rest
            s.kind = 'chain'; s.order = [float(i + 1) for i in range(len(heads))]; s.first = 1.0
            s.starts = {float(i + 1): [adds[h]] for i, h in enumerate(heads) if h}
            a.pvar = '(chuỗi)'; a.pvals = s.order; a.psets = [(v, y) for v, l in s.starts.items() for y in l]; a.wmemo.clear(); a.__dict__.pop('heads', None); a._fph({1.0}); return
        s.order = [1.0]; s.first = 1.0; s.starts = {1.0: []}

    def used(s, n):
        """something happens in the phase: a place runs in it only, or the script asks for it"""
        a = s.a
        if n == 0 or n < 0: return any(a.phases(x) == {n} for f in a.live for x in a.sites[f] if x.kind == 'call' and (x.name in ('luaObj_Add', 'luaObj_Completed', 'luaObj_Failed') or x.name in a.enders or x.name in SPAWN))
        return any(a.restrict(g.cond, g.pol, g.env) == {n} for f in a.live for x in a.sites[f] for g in x.g if g.body) or any(a.phases(x) == {n} and x.kind == 'call' for f in a.live for x in a.sites[f])

    def steps(s):
        a = s.a; out = []; s.plan(); ends = s.end_sites()
        for i, n in enumerate(s.order):
            at = s.rel(n); shown = n if s.kind == 'phase' else i + 1; shown = int(shown) if shown == int(shown) else shown
            r = dict(n=shown, title='', start={}, waits=[], appears=[])
            mine = lambda p: s.kind == 'one' or (n in p if p else False)
            # start
            b = s.begins(n)
            if s.kind == 'one' or any(a.is_start(y) for y in b) or i == 0 and (not b or all(y.fn in a.t0 for y in b)): r['start'] = dict(t=min([a.t0[y.fn] for y in b if y.fn in a.t0] or [0.0]), vi='Bắt đầu trận', src='lua:%d' % (b[0].line if b else a.at.get('luaStageInit', 1)))
            else:
                q = [w for y in b for w in s.sentences(y, begin=y.fn)]; t = {a.t0.get(y.fn) for y in b if all(a.plain(g) or a.restrict(g.cond, g.pol, g.env) is not None for g in y.g)}
                r['start'] = dict(t=t.pop() if len(t) == 1 else None, vi=W.cap(W.either([w['raw'] for w in q if w['raw']])) or 'Không thấy chỗ nào bắt đầu bước này', src=q[0]['src'] if q else 'lua:%d' % b[0].line)
            # waits
            if s.kind != 'one':
                for m in s.order:
                    if m == n: continue
                    for y in s.begins(m):
                        if a.is_start(y): continue
                        p = a.phases(y, own=False)
                        if p is None and s.order.index(m) != i + 1 or p is not None and n not in p: continue
                        if p and len(p) > 1 and s.order.index(m) != i + 1 and (m <= n or s.order.index(m) and s.order[s.order.index(m) - 1] in p): continue
                        for w in s.sentences(y, begin=y.fn): r['waits'].append(dict(vi=w['vi'], src=w['src'], to=int(m) if m == int(m) else m, time=s.alone(y, at, w), ok=w['ok']))
            for how, x, fn in ends:
                p = a.phases(x)
                if p is not None and n not in p: continue
                for w in s.sentences(x):
                    q = dict(vi=w['vi'], src=w['src'], to=how, time=s.alone(x, at, w), ok=w['ok'])
                    if p is None and s.kind != 'one': q['always'] = True
                    if q not in r['waits']: r['waits'].append(q)
            # what appears
            for x in s.spawns:
                p = a.phases(x)
                if not (s.kind == 'one' or p is not None and n in p and (n == min(p) or len(p) < 2) or p is None and i == 0): continue
                r['appears'] += s.appears(x, at)
            r['raw'] = r['start']['vi'].lower(); r['appears'] = s.merge(r['appears']); r['title'] = s.title(n, i, r)
            out.append(r)
        for r in out[1:]:                                                                      # what may come in any step stands in the first; when it waits for the same thing as a later step, there
            for q in out[0]['appears'][:]:
                w = q.get('why', '').lower(); t = r['raw']
                if q['t'] is None and len(t) > 15 and w and (t in w or w in t): out[0]['appears'].remove(q); r['appears'].append(q)
        for r in out:
            r.pop('raw')
            for q in r['appears']: q.pop('why', None)
        return out

    def alone(s, y, at, w):
        """the seconds after which the wait is over by time alone"""
        return s.time(y, {f: v for f, v in at.items() if f != y.fn or v[0]}) if y.fn in at else None

    def appears(s, x, at):
        a = s.a; v = a.appear(x)
        if v is None or v.word: return []
        a.told = set(); t = s.time(x, at); w = s.sentences(x) if t is None else []; names = [n for n in v.names if n in a.units or n in a.bases]
        if x.fn in s.helper and not names and not v.new: return []
        a.told = set(); who, ok = a.subject(v)
        if not ok: who = 'Đơn vị do kịch bản chọn lúc chạy'
        g = {(a.units.get(n) or a.bases.get(n))['side'] for n in names}; side = g.pop() if len(g) == 1 else None
        if v.new and not names and x.name == 'SpawnNew':
            p = fields(a.deref(x.node[3][0], x.env)[0]).get('party'); c = p and a.const(p, x.env); side = {0: 'Allied', 1: 'Japanese', 2: 'Neutral'}.get(c[0]) if c else None
        num = None
        for e in a.inc.get(x.fn, []):
            if e.how in DELAY and e.delay:
                c = a.const(e.delay, e.site.env)
                if c and c[1]: num = s.number(c[1], 's', 'delay', '', e.site.fn); break
        why = W.either([q['raw'] for q in w if q.get('raw')])
        return [dict(t=t, vi=who + ' xuất hiện' + (': ' + why if why else ''), who=who, why=why, units=names, new=list(v.new), side=side, src='lua:%d' % x.line, num=num, key=(x.fn, tuple(id(g) for g in x.g), t))]

    def merge(s, l):
        """units that appear together in one line of the list"""
        out = {}
        for r in l:
            k = r.pop('key'), r['side']; q = out.get(k)
            if q is None: out[k] = r; continue
            q['units'] += [n for n in r['units'] if n not in q['units']]; q['new'] += r['new']
        for q in out.values():
            u = q['units'] + q['new']
            if len(u) > 1 and not q['who'].startswith('nhóm') or len(u) > 6 and not q['who'].startswith('nhóm'): q['vi'] = ', '.join(u[:6]) + (' … (%d)' % len(u) if len(u) > 6 else '') + ' xuất hiện' + (': ' + q['why'] if q['why'] else '')
            q['vi'] = W.cap(q['vi'])
            q.pop('who')
            if not q['new']: q.pop('new')
        return sorted(out.values(), key=lambda q: (q['t'] is None, q['t'] or 0))

    def title(s, n, i, r):
        a = s.a; t = []
        if s.kind == 'one': return 'Cả nhiệm vụ'
        for x in a.calls('luaObj_Add'):
            o = a.target(x); p = a.phases(x)
            if o and o[0] == 'primary' and (p and n == min(p) or i == 0 and p is None and s.kind == 'phase' or i == 0 and x.fn in a.t0):
                q = a.obj.get(o); q = q and q.get('text'); t.append(q and (a.loc(q) or q) or a.obj_name(o))
        return ' / '.join(dict.fromkeys(t)) or ('Mở đầu' if i == 0 else 'Bước %s' % W.num(r['n']))

    def end_sites(s):
        """[(how, site, function)] of the calls that end the mission, not those inside a function whose every path ends it"""
        a = s.a; out = []; s.spawns = []; s.helper = set()
        for f in a.fns:
            if f not in a.live: continue
            for x in a.sites[f]:
                if x.kind != 'call': continue
                if f not in a.enders:
                    if x.name in a.enders: out.append((a.enders[x.name], x, f))
                    else:
                        for e in a.out[f]:
                            if e.site is x and e.to in a.enders and e.how not in ('AddListener', 'AddProximityTrigger', 'dialog', 'call', 'SetSkipMovie'): out.append((a.enders[e.to], x, f)); break
                if x.name in SPAWN and not (x.name in ('GenerateObject', 'Spawn') and x.fn.startswith('luaPrecache')): s.spawns.append(x)
        for f in a.enders:                                                                     # an ender started by a listener or a dialogue has no call before it
            for e in a.inc.get(f, []):
                if e.how in ('AddListener', 'AddProximityTrigger', 'dialog') and e.site.fn not in a.enders:
                    q = [x for x in a.sites[f] if x.kind == 'call' and (x.name in a.enders or x.name in DELAY)]
                    if q and not any(z[1] is q[0] for z in out): out.append((a.enders[f], q[0], f))
        return out

    def ends(s):
        out = []
        for how, x, fn in s.end_sites():
            p = s.a.phases(x) if s.kind != 'one' else None; only = [int(n) if n == int(n) else n for n in s.order if n in p] if p is not None else []; only = only if len(only) < len(s.order) else []
            if s.kind == 'chain': only = [s.order.index(n) + 1 for n in s.order if n in p] if only else []
            for w in s.sentences(x, 20):
                r = dict(how=how, vi=w['vi'], src=w['src'], func=fn.split('/')[0], ok=w['ok'])
                if only and 'last' not in s.stage_end(w, 0): r['steps'] = only; r['vi'] += ' (chỉ ở bước %s)' % ', '.join(map(str, only))
                if not any(q['how'] == how and q['vi'] == r['vi'] for q in out): out.append(r)
        return out

    def stage_end(s, w, n): return w

    def with_end(s, x):
        """(win / loss, the guards that are left) when the call x is made together with the end of the mission, else None"""
        a = s.a; real = lambda y: [g for g in y.g if not a.plain(g)]
        if x.fn in a.tick: return None
        for y in a.sites[x.fn]:
            if y.kind == 'call' and y.name in a.enders and (x.fn in a.enders or real(y)) and all(g in x.g for g in real(y)): return a.enders[y.name], [g for g in x.g if g not in y.g and not a.plain(g)]
        if x.fn in a.enders: return a.enders[x.fn], [g for g in x.g if not a.plain(g)]

    def at_end(s, x, o, how, gs):
        """the sentence for it"""
        a = s.a; a.told = set(); t, ok = a.guards([g for g in gs if g.of is None or id(g.of) not in a.final], s.ctx(x, own=o, rec=True)); t = W.flat(t)
        if t is False: return []
        return [dict(vi='Khi %s nhiệm vụ, nếu %s' % ('thắng' if how == 'win' else 'thua', t if isinstance(t, str) else a.quote(x) if not ok else 'lúc đó còn mở'), src='lua:%d' % x.line, time=None, ok=ok)]

    def objectives(s):
        a = s.a; add, done, fail, tg = ({k: [] for k in a.obj} for _ in range(4))
        for x in a.calls('luaObj_Add', 'luaObj_AddUnit', 'luaObj_Completed', 'luaObj_Failed'):
            for o in a.targets(x):
                if o not in add: continue
                v = x.node[3]
                if x.name in ('luaObj_Add', 'luaObj_AddUnit') and len(v) > 2: tg[o] += [n for n in a.value(v[2], x.env).names if n not in tg[o]]
                if x.name == 'luaObj_AddUnit': continue
                q = s.sentences(x, own=o)
                how = s.with_end(x)
                if how: q = s.at_end(x, o, *how)
                to = {'luaObj_Add': add, 'luaObj_Completed': done, 'luaObj_Failed': fail}[x.name][o]; to += [w for w in q if not any(w['vi'] == z['vi'] for z in to)]
        for x in a.calls('luaObj_CompletedAll', 'luaObj_FailedAll'):
            for o in add:
                how = s.with_end(x)
                for w in [dict(vi='Khi %s nhiệm vụ' % ('thắng' if how[0] == 'win' else 'thua'), src='lua:%d' % x.line, ok=True)] if how else s.sentences(x): (done if 'Comp' in x.name else fail)[o].append(dict(vi=w['vi'] + ' (mọi mục tiêu còn mở)', src=w['src'], ok=w['ok']))
        out = []
        for (lv, n), o in a.obj.items():
            k = lv, n; text = o.get('text') or ''; clean = lambda l: [dict(vi=w['vi'], src=w['src'], ok=w['ok']) for w in l]
            r = dict(level=lv, n=n, text=text, text_vi=a.loc(text) if text else None, added=W.cap(W.either([w.get('raw') or 'ngay đầu bước' for w in add[k]])) or 'Không bao giờ được giao', done=clean(done[k]), fail=clean(fail[k]), targets=tg[k] or o.get('targets') or [])
            out.append(r)
        return out


class Kit(Story):
    """a kit mission: its steps, waves and objectives stand in its JSON, what is done and what ends it in its own script"""
    def plan(s):
        a, k = s.a, s.a.kit; s.kind = 'kit'; s.order = [float(i + 1) for i in range(len(k['stages']))]; s.first = 1.0; s.starts = {n: [] for n in s.order}

    def src(s, *p): return s.a.kit['src'] + '/'.join(str(x) for x in ('stages',) + p)

    def cond(s, c, start='bước bắt đầu'):
        """[(words, ok, seconds)] of a condition of the JSON: one entry for each way it can be met"""
        a = s.a
        if c.get('any'): return [x for q in c['any'] for x in s.cond(q, start)]
        if c.get('all'):
            p = [s.cond(q, start) for q in c['all']]; t = [W.either([x[0] for x in q]) for q in p]; t = ['(%s)' % x if ' hoặc ' in x and len(t) > 1 else x for x in t]
            only = [q[0][2] for q in p if len(q) == 1]
            return [(' và '.join(re.sub(r'^(\S+ .*?) sau khi (bước|trận) bắt đầu$', r'đã qua \1 từ lúc \2 bắt đầu', x) for x in t), all(x[1] for q in p for x in q), max(only) if len(only) == len(p) and None not in only else None)]
        if c.get('after') is not None: return [('%sbước %d xong' % (W.secs(c['delay']) + ' sau khi ' if c.get('delay') else 'ngay khi ', c['after']), True, None)]
        if c.get('when'):
            a.told = set(); e = c.get('src') if isinstance(c.get('src'), str) else c['when']; n = len(a.unread)
            t, ok = a.cond(parse_expr('\n' * a.last + e), True, {}, W.Ctx(rec=True, line=a.last))
            if t is True or t is False: t = 'ngay lập tức' if t else 'không bao giờ'
            if ok and t: return [(W.flat(t), True, None)]
            q = path(parse_expr(e)); f = (a.kit.get('fields') or {}).get(q[8:]) if q and q.startswith('Mission.') else None
            return [('điều kiện của kịch bản: “%s”' % (f or e), False, None)]
        if c.get('t') is not None: return [('%s sau khi %s' % (W.secs(c['t']), start) if c['t'] else 'ngay khi ' + start, True, float(c['t']))]
        return [(W.quote(0, json.dumps(c, ensure_ascii=False), 1), False, None)]

    def steps(s):
        a, k = s.a, s.a.kit; s.plan(); ends = s.end_sites(); out = []; S = k['stages']
        for i, st in enumerate(S):
            n = i + 1; c = st.get('start') or {}; at = s.cond(c, 'trận' + ' bắt đầu' if i == 0 else 'bước %d xong' % i); first = i == 0 and c.get('t') == 0
            title = st.get('title') or ''; r = dict(n=n, title=k['say'](title) or a.loc(title) or 'Bước %d' % n, start=dict(t=0.0 if first else None, vi='Bắt đầu trận' if first else W.cap(W.either([x[0] for x in at])), src=s.src(i, 'start')), waits=[], appears=[], objectives=[[q[0], int(q[1])] for q in [z.split('/') if isinstance(z, str) else z for z in st.get('objectives') or []]])
            e = st.get('end')
            for j, (t, ok, sec) in enumerate(s.cond(e) if e else []): r['waits'].append(dict(vi=W.cap(t), src=s.src(i, 'end'), to=n + 1 if n < len(S) else None, time=sec, ok=ok))
            for how, x, fn in ends:
                p = a.phases(x)
                if p is not None and n not in p: continue
                for w in s.sentences(x):
                    w = s.stage_end(w, n)
                    if w is None: continue
                    q = dict(vi=w['vi'], src=w['src'], to=how, time=None, ok=w['ok'], **({'always': True} if p is None and 'last' not in w else {}))
                    if not any(q['vi'] == z['vi'] and q['to'] == z['to'] for z in r['waits']): r['waits'].append(q)
            for j, w in enumerate(st.get('waves') or []): r['appears'].append(s.wave(i, j, st, w))
            for x in s.spawns:
                p = a.phases(x)
                if p is not None and n in p and n == min(p) or p is None and i == 0: r['appears'] += s.appears(x, {})
            r['appears'] = [dict((q, v) for q, v in z.items() if q not in ('why', 'who', 'key') and (q != 'new' or v)) for z in sorted(r['appears'], key=lambda q: (q['t'] is None, q['t'] or 0))]
            for q in r['appears']: q['vi'] = W.cap(q['vi'])
            out.append(r)
        return out

    def stage_end(s, w, n):
        """an end that asks for `step m is over` belongs to step m"""
        m = re.findall(r'(?i)bước (\d+) đã xong', w['vi']); return w if not m else dict(w, last=True) if n in (0, int(m[0])) else None

    def wave(s, i, j, st, w):
        a, k = s.a, s.a.kit; g = k['groups'].get(w['group']) or dict(units=[], side=w.get('side')); at = s.cond(w['at']); a.told = set()
        t = a.subject(Val(g['units'], True, label=w['group']))[0] if g['units'] else 'nhóm ' + w['group']
        near = w.get('min_enemy_dist') and k['hooks'].get('enemies'); d = w.get('difficulty')
        vi = t + ' xuất hiện' + (': ' + W.either([x[0] for x in at]) if len(at) > 1 or at[0][2] is None else '')
        if isinstance(d, list): vi += '; chỉ ở độ khó ' + ' hoặc '.join(W.DIFF[x] for x in d if x in W.DIFF)
        if near: vi += '; còn đối phương trong vòng %s quanh chỗ hiện thì chờ, lâu nhất %s' % (W.far(w['min_enemy_dist']), W.secs(w.get('max_delay') or 0))
        if k['hooks'].get('units') and len(g['units']) > 1: vi += '; kịch bản có thể cho ra ít hơn'
        if st.get('call_off') and not w.get('after_end'): vi += '; bước xong trước thì thôi không tới nữa'
        return dict(t=at[0][2] if len(at) == 1 else None, vi=vi, units=list(g['units']), side=g.get('side') or w.get('side'), src=s.src(i, 'waves', j), num=None, ok=all(x[1] for x in at))

    def objectives(s):
        a, k = s.a, s.a.kit; out = Story.objectives(s); add = {}
        for i, st in enumerate(k['stages']):
            for r in st.get('objectives') or []: r = r.split('/') if isinstance(r, str) else r; add.setdefault((r[0], int(r[1])), []).append(i + 1)
        for r in out:
            o = next((x for x in k['objectives'] if x['level'] == r['level'] and x['n'] == r['n']), {}); r['text_vi'] = k['say'](o.get('text') or '') or r['text_vi']
            if (r['level'], r['n']) in add and o.get('add') != 'hook': r['added'] = 'Bước %d bắt đầu' % add[r['level'], r['n']][0]
            if o.get('rule'): r['rule'] = o['rule']; r['rule_vi'] = o.get('rule_vi') or W.RULE.get(o['rule'])
            if r.get('rule_vi'): r['rule_vi'] = re.sub(r'\{(\w+)\}', lambda m: W.num(a.rule('MK.rules.' + m[1])), r['rule_vi'])
        return out


def read(js, lua_text, rel=''):
    """the whole answer for a mission; see the head of the file"""
    a = Ask(js, lua_text, rel); s = (Kit if a.kit else Story)(a); s.end_sites(); steps = s.steps(); obj = s.objectives(); ends_ = s.ends(); s.scan()
    unread = [dict(src='lua:%d' % l if not a.kit or l < a.last else a.kit['src'] + 'stages', text=t, why=w) for (l, t), w in sorted(a.unread.items())]
    return dict(zones=s.zones, numbers=s.numbers, steps=steps, objectives=obj, ends=ends_, unread=unread, stat=dict(said=len(a.stat[0]), unread=len(a.unread), other=a.stat[2], steps=s.kind, dead=a.unused, twice=a.twice))


def show(r, full=False):
    for q in r['steps']:
        print('== %s. %s   [%s] %s (%s)' % (q['n'], q['title'], q['start'].get('t'), q['start'].get('vi'), q['start'].get('src')))
        for w in q['waits']: print('   -> %-5s %s%s (%s)%s%s' % (w['to'], w['vi'], '' if w['time'] is None else ' [%gs]' % w['time'], w['src'], ' *' if w.get('always') else '', '' if w['ok'] else ' ???'))
        for w in q['appears']: print('   +  %s %s (%s, %s)' % (w['t'], w['vi'], w['side'], w['src']))
    for o in r['objectives']:
        print('-- %s %s: %s | %s\n     giao: %s' % (o['level'], o['n'], o['text'], o['text_vi'], o['added']))
        for k in ('done', 'fail'):
            for w in o[k]: print('     %s: %s (%s)%s' % (k, w['vi'], w['src'], '' if w['ok'] else ' ???'))
    for e in r['ends']: print('## %s: %s (%s %s)%s' % (e['how'], e['vi'], e['src'], e['func'], '' if e['ok'] else ' ???'))
    if full:
        for z in r['zones']: print('zone', json.dumps(z, ensure_ascii=False))
        for z in r['numbers']: print('num', json.dumps(z, ensure_ascii=False))
    for u in r['unread']: print('unread', u['src'], u['text'], '--', u['why'])


def main(argv=None):
    import mk_extract
    for i in argv if argv is not None else sys.argv[1:]:
        if i == '--full': continue
        js = json.loads(Path(i).read_text(encoding='utf-8')) if i.endswith('.json') else mk_extract.extract(i, classes(), False); rel = (js.get('source') or {}).get('lua') if isinstance(js.get('source'), dict) else None
        p = M.game_path(rel) if rel else None
        show(read(js, M.read_text(p) if p else '', rel or ''), '--full' in sys.argv)


if __name__ == '__main__': sys.exit(main())
