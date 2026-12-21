# owned_trace.py - check (21.12, the menu buttons of B10.105): who uses a moved word is found by following POINTERS through the exe, not by the name or the place of a function.
# owned_fields.py reads the code range of a class; the mouse was also read by the widgets (00AA87B0, 00AA7190, 0067C170), far away from it, and stayed "down" for ever.
# tools/native64/objtrace.py starts at the constructors (also of every class that holds the object inside) and follows ecx, edx, the stack, returns, class tables, globals and fields.
#   python -B tools/checks/owned_trace.py [--selftest]       exit 1 = a user that nobody explained, an explanation that is no hit any more, or a body that lost its way to the owner
# tools/native64/traced_users.tsv:
#   part    TYPE  VA [OFFSET]         the constructor of the object, or of the class that holds it at OFFSET (hex); its place inside other classes is found by itself
#   gives   TYPE  VA                  a function that returns such an object from a list (device() of the input manager)
#   list    TYPE  VA  OFFSETS         the global VA points to an object that keeps such objects in vectors; the words at OFFSETS (hex, comma) point to the first element
#   same    TYPE  0   TYPE2           TYPE2 is a class made of TYPE with the same owner: its rows are rows of TYPE, too
#   none    TYPE  0   REASON          a type that this check does not follow, and why
#   owner   TYPE  VA  FILE  TEXT      the exe uses the word there; our body in FILE asks the owner, TEXT is the proof and must stand in the file (several: TEXT && TEXT)
#   meeting TYPE  VA  FILE  TEXT      the exe code at VA works on the shell, and only inside a meeting of FILE: export before, the shell alone inside, import after.
#                                     FILE must lend the shell to the word watch (::game::watch::Lend); TEXT as for owner (21.12, B10.106: the sound records of EnginePower)
#   other   TYPE  VA  REASON          the hit is no user of the shell in our game
#   inmeeting TYPE FILE GUARDS CALLS  (22.12, P1) every function of FILE that hands the shell to the exe (a CALLS text) holds the meeting itself (a GUARDS text)
#                                     or is called in FILE only by functions that do; both lists split by &&. A meeting line proves only that FILE has one meeting:
#                                     the word watch of B10.106 saw startChannel and EffectVector_Destruct read the sound handles outside it (meeting_scope()).
# Not seen: an object reached only through a list that has no "gives" line, and our own raw offsets in src/game.
import bisect, collections, glob, os, re, struct, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, R + '/tools/native64'); import objtrace
EXE = next((p for p in (os.environ.get('BSP_GAME_EXE'), R + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe') if p and os.path.isfile(p)), None)
NOTES = R + '/tools/native64/traced_users.tsv'
WATCH = R + '/tools/native64/word_watch.tsv'                             # the word watch of the flights (copy of its list.tsv): kind, type, word, how, function, count, behind, flights
# 21.12 (B10.106): a use in a function whose body the shipped game runs as ours (bodies.running: our row or a hooked port site) is no use of the exe code: the exe's
# instructions there never run. What runs is our C++; whether it reads an old word is what the word watch of the flights measures. Such a use is settled when the
# function is on AND the watch has no FAULT line that could be it: for a typed use none of its TYPE at all, for a use through 'many' none whose host function carries
# the function's address or name. It stays red when the
# body is off, or when the watch saw it read a word behind its owner. Plants: a FAULT line for a settled function; the function switched off.
# 21.12 (B10.106, word watch round 3): such a settled body may be half moved: 84BF00 wrote the landing count into the owner but still read and counted
# it down in the shell, and the trace never reached it (its plane comes through the hit object). half_moved() reads our C++ itself: in one function, a
# read of the old place reg+OFF beside a use of the owner word of OFF through the same register (no other value in between) is red, wherever it lies.
def watch_faults(p=WATCH):
    return [(r[1], r[4]) for r in (l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8', errors='replace')) if len(r) > 4 and r[0] == 'FAULT'] if os.path.isfile(p) else None
def faulted(f, n, faults, N):
    short = N.get(f, '').split('::')[-1]
    pat = re.compile(r'(?i)(?<![0-9a-f])0*%X(?![0-9a-f])' % f + (r'|(?<![A-Za-z0-9])%s(?![A-Za-z0-9])' % re.escape(short) if len(short) >= 6 else ''))
    return [x for x in faults if x[0] == n] if n != MANY else [x for x in faults if pat.search(x[1])]   # a typed use: any FAULT of its type keeps it red (the watch names host functions, not exe ones)
MANY = 'many'                                                             # the "type" of a use through a pointer of more than objtrace.CAP objects: explained by lines 'other many VA why'
def lines(p): return [l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and l[0] != '#']
def tables(): return {os.path.basename(p)[:-4]: lines(p) for p in sorted(glob.glob(R + '/tools/native64/types/*.tsv'))}
def read(p): return open(R + '/' + p, encoding='utf-8', errors='replace').read()
def inputs():
    import capstone
    return [EXE, objtrace.__file__, NOTES, WATCH, R + '/src/game/exe/exe.tsv', R + '/src/x64/tests/argcount/argcount.inc', R + '/src/x64/k3/winners_b10.tsv', capstone._cs._name, *sorted(glob.glob(R + '/tools/native64/types/*.tsv')), *sorted({R + '/' + r[3] for r in lines(NOTES) if r[0] == 'owner'})]
def names(): return {int(p[1], 16): p[2] for p in lines(R + '/src/game/exe/exe.tsv') if p[0] == 'fn'}

LEAF = re.compile(r'[.\[]')
OWNER_USE = re.compile(r'\b\w+(?:Of|At)\((?:pointer<[\w:]+>\()?(?:u32\()?(\w+)\)+\.(?:\w+\.)*(\w+)')   # landingOf(pointer<Plane>(ebp)).landingTries, statusAt(u32(x)).state
FUNCTION = re.compile(r'^[A-Za-z].*\)\s*(?:const\s*)?\{\s*$')
def leaves(types):
    """{last name of an owner member: {(TYPE, offset, bytes)}} of every moved word"""
    out = collections.defaultdict(set)
    for n, t in types.items():
        for r in t:
            if r[0] == 'field' and len(r) > 5 and r[4] != '-' and not r[5].startswith('ignore'): out[LEAF.split(r[4])[-1]].add((n, int(r[1], 16), int(r[2], 16)))
    return out
def half_moved(types, read_file=None, files=None):
    """lines of our C++ that read a moved word in the shell in a function that uses the same word of the owner through the same register"""
    leaf = leaves(types); bad = []
    files = files if files is not None else sorted(glob.glob(R + '/src/x64/clean/own/**/*.cpp', recursive=True))
    for f in files:
        text = read_file(f) if read_file else open(f, encoding='utf-8', errors='replace').read()
        if 'Of(' not in text and 'At(' not in text: continue
        blocks = [[]]
        for i, l in enumerate(text.split('\n')):
            if FUNCTION.match(l): blocks.append([])
            blocks[-1].append((i + 1, l))
        for b in blocks:
            uses = [(k, x, lf) for k, (i, l) in enumerate(b) for x, lf in OWNER_USE.findall(l) if lf in leaf]
            for x in {u[1] for u in uses}:
                old = re.compile(r'memory<\w+>\(%s \+ 0x([0-9A-Fa-f]+)u?\)(\s*=(?!=))?|pointer<[\w:]+>\(%s\)->field_([0-9A-F]+)\b(\s*=(?!=))?' % (re.escape(x), re.escape(x)))
                again = re.compile(r'(?<![\w.>])%s\s*[-+|&^]?=(?!=)' % re.escape(x))
                for k, (i, l) in enumerate(b):
                    for m in old.finditer(l):
                        if m.group(2) or m.group(4): continue                     # the old place written (a double write): no read
                        off = int(m.group(1) or m.group(3), 16); word = lambda lf: any(o <= off < o + z for n, o, z in leaf[lf])
                        if any(k2 == k and x2 == x and word(lf) for k2, x2, lf in uses): continue   # the copy into the owner right after a write of the shell
                        for k2, x2, lf in uses:
                            if x2 != x or not word(lf): continue
                            lo, hi = sorted((k, k2))
                            if any(again.search(b[j][1]) for j in range(lo + 1, hi)): continue   # the register holds another object there
                            bad.append('%s:%d reads +%X in the shell beside the owner\'s %s (%s): %s' % (os.path.relpath(f, R).replace('\\', '/'), i, off, lf, x, l.strip()[:90])); break
    return bad

BODY_NAME = re.compile(r'(\w+)\s*\(')
ONE_LINE = re.compile(r'^[A-Za-z][^;=]*\)\s*(?:const\s*)?\{.*\}\s*$')
def meeting_scope(notes, read=read):
    """'inmeeting' lines: a function of FILE that hands the shell's records to the exe outside a meeting (its own, or one of every caller in FILE)"""
    bad = []
    for r in notes:
        if r[0] != 'inmeeting': continue
        if len(r) < 5 or not r[4].strip(): bad.append('traced_users.tsv: a line without its proof: ' + ' '.join(r)); continue
        guards, calls = [x.strip() for x in r[3].split('&&') if x.strip()], [x.strip() for x in r[4].split('&&') if x.strip()]
        body, at, name = {}, None, None
        for l in read(r[2]).split('\n'):
            if at is None and ONE_LINE.match(l):                          # void startChannel(EngineSound& sound, bool running) { call(...); }
                m = BODY_NAME.search(l)
                if m: body[m.group(1)] = [l[l.index('{'):]]
                continue
            if at is None and FUNCTION.match(l):
                m = BODY_NAME.search(l); name = m and m.group(1); at = []
                if name: body[name] = at
                continue
            if at is None: continue
            if l.startswith('}'): at = None; continue
            at.append(l)
        text = {f: '\n'.join(b) for f, b in body.items()}
        callers = {f: [g for g in text if g != f and re.search(r'(?<![\w.>:])%s\(' % re.escape(f), text[g])] for f in text}
        memo = {}
        def held(f, path=()):
            if f in memo: return memo[f]
            if any(x in text[f] for x in guards): memo[f] = True; return True
            up = [g for g in callers[f] if g not in path]
            got = bool(up) and len(up) == len(callers[f]) and all(held(g, path + (f,)) for g in up)
            if not path: memo[f] = got
            return got
        for x in calls:
            users = [f for f in text if x in text[f]]
            if not users: bad.append('%s: "%s" is in no function of %s (inmeeting line out of date)' % (r[1], x, r[2])); continue
            bad += ['%s: %s of %s hands the shell to the exe (%s) outside a meeting: no "%s" in it or in each of its callers there' % (r[1], f, r[2], x, guards[0]) for f in users if not held(f)]
    return bad

def trace(notes):
    """{function: {(constructor, offset, address, r|w)}}, {constructor: {(TYPE, offset of the object in it)}}"""
    N = names(); pops = {int(a, 16): int(b) for a, b in re.findall(r'\{0x([0-9A-F]+),(\d+)\}', open(R + '/src/x64/tests/argcount/argcount.inc').read())}
    rows = {int(a, 16) for a in re.findall(r'(?m)^([0-9A-F]{8})\b', open(R + '/src/x64/k3/winners_b10.tsv', encoding='utf-8').read())}      # C++ rows that have no name
    x = objtrace.Exe(EXE, set(N) | set(pops) | rows, pops); part = {(r[1], int(r[2], 16), int(r[3], 16) if len(r) > 3 else 0) for r in notes if r[0] == 'part'}
    code = x.raw(x.t0, x.t1 - x.t0); sites = collections.defaultdict(set); i = code.find(b'\xE8')
    while 0 <= i < len(code) - 5:
        g = (x.t0 + i + 5 + struct.unpack_from('<i', code, i + 1)[0]) & 0xFFFFFFFF
        if g in x.isfn: sites[g].add(x.st[bisect.bisect_right(x.st, x.t0 + i) - 1])
        i = code.find(b'\xE8', i + 1)
    cand = {a for n, a, d in part}; front = set(cand); inside = collections.defaultdict(set)      # inside[C] = {(constructor of the part, offset)}
    while front:
        nxt = set()
        for c in front:
            for g in sites[c] - {c}:
                got = set(); t = objtrace.Trace(x)
                t.give = lambda f, s, v, why=None: got.update(d for ty, d in v if ty == 'T') if f == c and s == 'ecx' else None
                t.par[g] = {'ecx': frozenset({('T', 0)})}; t.one(g); got = {d for d in got if d >= 0}
                if got: nxt |= {g} - cand; inside[g] |= {(c, d) for d in got}
        cand |= nxt; front = nxt
    def parts(c, seen=()):
        r = {(n, d) for n, a, d in part if a == c}
        for c2, d in inside.get(c, ()):
            if c2 not in seen: r |= {(n, d + e) for n, e in parts(c2, seen + (c,))}
        return r
    t = objtrace.Trace(x); full = {c: parts(c) for c in cand}
    for r in notes:
        if r[0] == 'gives': t.ret[int(r[2], 16)] = frozenset((a, 0) for n, a, d in part if n == r[1] and not d)
        if r[0] == 'list':
            t.glob[int(r[2], 16)] = t.glob.get(int(r[2], 16), frozenset()) | {('owner ' + r[2], 0)}
            for o in r[3].split(','): t.path['owner ' + r[2], int(o, 16)] = frozenset({('list ' + r[1], 0)})
            for k in range(8): t.path['list ' + r[1], 4 * k] = frozenset((a, 0) for n, a, d in part if n == r[1] and not d)
            w = struct.pack('<I', int(r[2], 16)); i = code.find(w)
            while i >= 0: t.push(x.st[bisect.bisect_right(x.st, x.t0 + i) - 1]); i = code.find(w, i + 1)
    for c in cand: t.give(c, 'ecx', {(c, 0)}, 'seed')
    for r in notes:
        if r[0] == 'gives':
            for f in sites[int(r[2], 16)]: t.push(f)
    t.run()
    return {f: {(c, o, p, m) for c, o, sz, m, p, ix in a} for f, a in t.acc.items()}, full

def users(used, full, types, notes=()):
    """{(TYPE, function): {offset}} outside the rows of the type. A pointer that can be many classes counts for a family of classes only where most of it goes (loops over neighbours)"""
    out = collections.defaultdict(set); where = collections.defaultdict(list); rows = {n: {int(r[1], 16) for r in t if r[0] == 'row'} for n, t in types.items()}
    for r in notes:
        if r[0] == 'same': rows[r[1]] |= rows[r[3]]
    words = {n: [o for r in t if r[0] == 'field' and not r[5].startswith('ignore') for o in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16))] for n, t in types.items()}
    for c, s in full.items():
        for n, d in s:
            for o in words.get(n, ()): where[c, d + o].append((n, o))
    fam = {c: frozenset(s) if len(s) > 3 else frozenset(n for n, d in s) for c, s in full.items()}
    moved = {o for n in words for o in words[n]} | {d + o for c, ps in full.items() for n, d in ps for o in words.get(n, ())}
    for f, a in used.items():
        many = {o for c, o, p, m in a if c == objtrace.MANYT and o in moved}  # only where some object holds a moved word (relative to its type or to a constructor that holds it): +0 table reads etc. are no use
        if many: out[MANY, f] |= many                                        # a pointer that can be more than CAP objects: every use through it must be explained (21.12)
        by = collections.defaultdict(lambda: collections.defaultdict(set))
        for c, o, p, m in a:
            if c != objtrace.MANYT: by[p, fam.get(c)][o].add(c)
        for c, o, p, m in a:
            if c == objtrace.MANYT: continue
            b = by[p, fam.get(c)]
            if 2 * len(b[o]) < max(map(len, b.values())): continue
            for n, w in where.get((c, o), ()):
                if f not in rows[n]: out[n, f].add(w)
    return out

def grade(hits, notes, types, N={}, read=read, on=frozenset(), faults=()):
    bad = []; told = {}; settled = 0; known = {r[1] for r in notes if r[0] in ('part', 'none')} | {MANY}
    for r in notes:
        if r[0] in ('owner', 'meeting', 'other', 'none'):
            if len(r) < (5 if r[0] in ('owner', 'meeting') else 4) or not r[-1].strip(): bad.append('traced_users.tsv: a line without its proof: ' + ' '.join(r)); continue
            if r[0] != 'none': told[r[1], int(r[2], 16)] = r
        elif r[0] not in ('part', 'gives', 'list', 'same', 'inmeeting'): bad.append('traced_users.tsv: unknown line ' + ' '.join(r)[:80])
    for n, t in types.items():
        if any(r[0] == 'shell' for r in t) and n not in known: bad.append('%s: traced_users.tsv has no "part" line (its constructor) and no "none" line' % n)
    for (n, f), o in sorted(hits.items()):
        if (n, f) not in told and f in on and faults is not None and not faulted(f, n, faults, N): settled += 1; continue
        if (n, f) not in told and f in on and faults is not None: bad.append('%s: %08X %s runs as our body, but the word watch saw a word of it read behind its owner: %s' % (n, f, N.get(f, '?'), faulted(f, n, faults, N)[0][1][:80])); continue
        if (n, f) not in told: bad.append('%s: %08X %s uses +%s %s' % (n, f, N.get(f, '?'), ' +'.join('%X' % x for x in sorted(o)[:8]), 'of a pointer that can be more objects than objtrace follows one by one' if n == MANY else 'of the shell, the words live in the owner'))
    for (n, f), r in sorted(told.items()):
        if (n, f) not in hits: bad.append('%s: traced_users.tsv explains %08X, which is no hit' % (n, f))
        if r[0] in ('owner', 'meeting'):
            text = read(r[3]); bad += ['%s: %08X no longer asks the owner: "%s" is gone from %s' % (n, f, x.strip(), r[3]) for x in r[4].split('&&') if x.strip() not in text]
            if r[0] == 'meeting' and '::game::watch::Lend' not in text: bad.append('%s: %08X works on the shell in a meeting of %s, which lends no shell to the word watch (::game::watch::Lend)' % (n, f, r[3]))
    grade.settled = settled
    return bad

def cap_problems(join=None):
    """a value that grows past objtrace.CAP must become MANY, never be dropped (the old code dropped it, so the order of the work decided what was seen)"""
    join = join or objtrace.join; big = frozenset(('C', 4 * i) for i in range(objtrace.CAP)); bad = []
    if join(big, frozenset({('C', -4)})) != objtrace.MANY: bad.append('objtrace: a set of %d values is not "many"' % (objtrace.CAP + 1))
    if join(objtrace.MANY, frozenset({('C', 0)})) != objtrace.MANY or join(frozenset({('C', 0)}), objtrace.MANY) != objtrace.MANY: bad.append('objtrace: "many" does not absorb a join')
    return bad
def loop_problems(bounded=None):
    """a pointer stepped in a loop of 3 rounds of 4 bytes from +10: +14..+1C are inside, +1C is also the word just past the last round (used behind the loop) and must stay; +20 is beyond"""
    class X:
        def loops(self, f): return {0x100: ((0x50, 0x60), 6, 4, 3)}
    t = objtrace.Trace.__new__(objtrace.Trace); t.x = X(); t.entry = collections.defaultdict(frozenset); t.entry[0x40, 0x50, 0x60, 6] = frozenset({('C', 0x10)})
    got = (bounded or objtrace.Trace.bounded)(t, 0x40, 0x100, frozenset(('C', d) for d in (0x14, 0x18, 0x1C, 0x20, 0x13)))
    return [] if got == frozenset(('C', d) for d in (0x14, 0x18, 0x1C)) else ['objtrace: a bounded loop keeps %s' % sorted('+%X' % d for _, d in got)]
def same_output(texts): return [] if len(set(texts)) == 1 else ['owned_trace: the answer depends on the hash seed (%s)' % ', '.join('%d lines' % len(t.splitlines()) for t in texts)]
def order_problems(argv):
    bad = cap_problems() + same_output([subprocess.run([sys.executable, '-B', os.path.abspath(__file__)], capture_output=True, text=True, encoding='utf-8', env={**os.environ, 'PYTHONHASHSEED': s}).stdout for s in '123'])
    if not cap_problems(lambda o, v: o if len(o | v) > objtrace.CAP else o | v): bad.append('plant not caught: a set past CAP that is dropped')
    if not same_output(['a\n', 'a\n', 'b\n']): bad.append('plant not caught: two seeds with different answers')
    bad += loop_problems()
    src = open(objtrace.__file__, encoding='utf-8').read(); cut = src.replace('1 <= (d - e) // st <= most', '1 <= (d - e) // st < most')
    space = {}; exec(compile(cut, objtrace.__file__, 'exec'), space)
    if not loop_problems(space['Trace'].bounded): bad.append('plant not caught: the word just past a bounded loop is dropped')
    for b in bad: print(b)
    if not bad: print('owned_trace order: the same answer under three hash seeds, a set past CAP is kept as many, a bounded loop keeps the word just past its end (3 plants caught)')
    return bad

def main(argv):
    if not EXE: sys.exit('owned_trace: no exe (BSP_GAME_EXE or assets/ref/bsp_hybrid.exe)')
    types, notes = tables(), lines(NOTES); used, full = trace(notes); hits = users(used, full, types, notes); N = names()
    sys.path.insert(0, R + '/tools/native64'); import bodies; on = frozenset(bodies.running(R)); faults = watch_faults()
    bad = grade(hits, notes, types, N, read, on, faults) + half_moved(types) + meeting_scope(notes)
    print('\n'.join(bad)); print('owned_trace: %d functions followed from %d constructors, %d uses outside the rows, %d of them run as our bodies with no FAULT in the word watch, %d wrong' % (len(used), len(full), len(hits), grade.settled, len(bad)))
    if '--selftest' in argv and not bad:
        line = [r for r in notes if r[0] == 'owner' and r[2] == 'AA87B0'][0]; less = {**types, 'Wake': [r for r in types['Wake'] if r[0] != 'row' or int(r[1], 16) != 0x815E20]}
        plants = {'the buttons of B10.105: the widget reads the mouse itself': ([hits, notes, types, N, lambda p: read(p).replace('historyOf', 'oldBytes') if p == line[3] else read(p)], '00AA87B0 no longer asks'),
                  'a user without an explanation': ([hits, [r for r in notes if r is not line], types, N], '00AA87B0'), 'an explanation too many': ([hits, notes + [['other', 'DeviceHistory', 'B98000', 'planted']], types, N], 'which is no hit'),
                  'a row taken out of a type': ([users(used, full, less, notes), notes, less, N], '00815E20'), 'no reason': ([hits, notes + [['other', 'Wake', '810630', ' ']], types, N], 'without its proof'),
                  'a type nobody named': ([hits, [r for r in notes if r[1] != 'Gun'], types, N], 'Gun: traced_users.tsv has no')}
        mine = sorted((n, f) for (n, f) in hits if (n, f) not in {(r[1], int(r[2], 16)) for r in notes if r[0] in ('owner', 'other')} and f in on)
        if mine:
            n0, f0 = mine[0]
            plants['the word watch saw %08X read a word behind its owner' % f0] = ([hits, notes, types, N, read, on, faults + [(n0 if n0 != MANY else 'Airframe', 'planted_%X' % f0)]], 'the word watch saw a word of it read')
            plants['%08X switched off: its exe code runs again' % f0] = ([hits, notes, types, N, read, on - {f0}, faults], '%08X' % f0)
        meet = [r for r in notes if r[0] == 'meeting']
        if meet: plants['a meeting without its window for the word watch'] = ([hits, notes, types, N, lambda p: read(p).replace('::game::watch::Lend', '::game::watch::Pause') if p == meet[0][3] else read(p)], 'lends no shell')
        for k, (a, want) in plants.items():
            if not any(want in b for b in grade(*a)): bad.append('plant not caught: ' + k); print(bad[-1])
        hit = R + '/src/x64/clean/own/generated_weapons/xweapons84bf00y_01.cpp'; count = 'game::planes::landingOf(pointer<game::planes::Plane>(ebp)).landingTries'
        halves = {'84BF00 of B10.106: the landing count read in the shell beside the owner': lambda t: t.replace('if (%s <= 0)' % count, 'if (s32(memory<u32>(ebp + 0xC18)) <= 0)', 1),
                  'counted down in the shell': lambda t: t.replace('--%s;' % count, 'memory<u32>(ebp + 0xC18) += 0xFFFFFFFFu;\n    %s = memory<s32>(ebp + 0xC18);' % count)}
        for k, change in halves.items():
            t = open(hit, encoding='utf-8').read()
            if change(t) == t or not any('+C18 in the shell' in b for b in half_moved(types, lambda f: change(open(f, encoding='utf-8').read()), [hit])): bad.append('plant not caught: ' + k); print(bad[-1])
        if any(half_moved(types, None, [hit])) or half_moved(types, lambda f: open(f, encoding='utf-8').read().replace('memory<u32>(ebp + 0xC18) += 0xFFFFFFFFu;', ''), [hit]): bad.append('half_moved: the fixed 84BF00 is red')
        scope = [r for r in notes if r[0] == 'inmeeting']
        cuts = {'startEngineSound without its meeting (the start of onFlightState)': ('    const SoundMeeting meeting(self, powerOf(self));\n    startChannel(self->engine, true);', '    startChannel(self->engine, true);', 'startChannel of'),
                'the step without its meeting (startChannel of B10.106)': ('    const SoundMeeting meeting(self, power);\n    w.load', '    w.load', '(BSP_PlaneEngineSound_StepParams) outside'),
                'endEngines without its window': ('    const ::game::watch::Lend meeting(native64::shellAddress(self), sizeof(Engines));   // the records stop', '    // the records stop', 'endEngines of')}
        for k, (a, b, want) in cuts.items():
            t = read(scope[0][2]) if scope else ''
            if a not in t: bad.append('plant does not fit: ' + k); print(bad[-1]); continue
            if not any(want in x for x in meeting_scope(scope, lambda p: t.replace(a, b, 1))): bad.append('plant not caught: ' + k); print(bad[-1])
        if not bad: print('owned_trace selftest: ok (%d plants caught, %d half moved bodies, %d meetings taken away)' % (len(plants), len(halves), len(cuts)))
    if '--selftest' in argv: bad += order_problems(argv)                   # also on a red tree: one tree, one answer
    return 1 if bad else 0
if __name__ == '__main__': sys.exit(main(sys.argv))
