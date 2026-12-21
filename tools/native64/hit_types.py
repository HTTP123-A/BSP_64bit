"""hit_types.py - which object a hit of a moved word really touches, by machine (21.12, H1 U4: about 4,600 hits of the role owner words).
   python -B tools/native64/hit_types.py TYPE [LO HI] [--write] [--selftest]
   python -B tools/native64/hit_types.py --check     (the build's check: the written lines, with a plant)
owned_fields.py finds every instruction of the exe with the displacement of a moved word, whatever object it touches. Here objtrace.py follows, for each word,
the classes that can stand behind its hits: the type's whole family (the class of its constructor, every class made from it and every class it is made from),
seeded as `this` of their makers, and, as `this` of each hit function and of each of its direct callers, the classes whose class table holds that function
or that it makes (out/hub/flow.pickle "makers" and "table", from hub_flow.py). At each instruction of a hit the base register then holds a set of classes.
A hit is settled when that set is known, is not "many", and holds no class of the family (a GameEntity pointer may be a unit).
Seeding every class at its makers did not finish in 36 CPU minutes; this way a word takes seconds and its flow is kept in out/hub/hit_types/ (one file per
word, named by a hash of the seeds, the watched functions and the exe, flow.pickle and objtrace.py), so a second run reads it.
What it cannot see: a pointer that also comes from a list, or from a field of an object nobody follows (the classes outside the family are followed only from
the hit functions and their callers on, so a unit pointer kept in a field of such an object before is not seen either). So only hits whose every instruction was reached with a
class are settled, the evidence (class, its maker) is written into the line, and the rest stays for reading by hand.
TYPE names a type table (tools/native64/types/TYPE.tsv) and its constructor in owned_trace's "part" line. LO HI (hex): other words than the moved ones.
--batch=N: words per flow (1). --jobs=N: flows at once (4, below normal priority). --open lists the open hits with why (not reached, family, many, flow over budget). --write appends the settled lines to owned_users.tsv (those that are not there yet).
--selftest: a hit planted on the type's own class must stay open, and every hit in a function the type table names as a real user ("use" row) must stay open."""
import bisect, collections, ctypes, hashlib, multiprocessing, os, pickle, re, struct, sys, time
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, R + '/tools/native64'); sys.path.insert(0, R + '/tools/checks')
import objtrace, owned_fields, owned_trace
from capstone import CS_ARCH_X86, CS_MODE_32, Cs
from capstone.x86 import X86_OP_MEM
CACHE = R + '/out/hub/hit_types'
BUDGET = 20000000                                                            # instructions followed in one flow (+1E8: 5 million in 31 s; most words 3 to 9 million; out/hub/hit_types/visits.tsv)

def classes():
    d = pickle.load(open(R + '/out/hub/flow.pickle', 'rb'))
    return d['makers'], d['parent'], d['cls_of'], d['fn'], d['table']

def family(c, parent):
    out = [c]
    while c in parent and parent[c] not in out: c = parent[c]; out.append(c)
    return out

def exe():
    N = owned_trace.names(); pops = {int(a, 16): int(b) for a, b in re.findall(r'\{0x([0-9A-F]+),(\d+)\}', open(R + '/src/x64/tests/argcount/argcount.inc').read())}
    return objtrace.Exe(owned_trace.EXE, set(N) | set(pops), pops)

def callers(x):
    """{function: the functions with a direct call or jump to it}, by the E8 / E9 bytes of the code (a byte that is no instruction only adds a candidate)"""
    out = collections.defaultdict(set); code = x.raw(x.t0, x.t1 - x.t0)
    for m in re.finditer(b'[\xe8\xe9]', code):
        i = m.start()
        if i + 5 > len(code): break
        g = (x.t0 + i + 5 + struct.unpack_from('<i', code, i + 1)[0]) & 0xFFFFFFFF
        if g in x.isfn:
            j = bisect.bisect_right(x.st, x.t0 + i) - 1
            if j >= 0: out[g].add(x.st[j])
    return out

def stamp():
    return '|'.join('%s:%d:%d' % (os.path.basename(p), os.path.getsize(p), int(os.path.getmtime(p))) for p in (owned_trace.EXE, R + '/out/hub/flow.pickle', objtrace.__file__))   # names, not paths: a pool process spells them otherwise

def cached(seeds, watch):
    """the file of a flow: sorted lists only, as a set comes out of another process in another order"""
    return '%s/%s.pickle' % (CACHE, hashlib.sha1(repr((sorted((f, sorted(cs)) for f, cs in seeds.items()), sorted(watch), stamp())).encode()).hexdigest()[:20])

_x = None
def _start():
    global _x
    if os.name == 'nt': ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x4000)
    _x = exe()
def _flow(seeds, watch):
    t0 = time.time(); flow(_x, seeds, watch); return time.time() - t0

def flow(x, seeds, watch):
    """{function: uses} of objtrace for the watched functions, with seeds {function: classes given as its `this`}; kept on disk"""
    p = cached(seeds, watch)
    if os.path.isfile(p): return pickle.load(open(p, 'rb'))
    if os.path.isfile(p + '.cut%d' % BUDGET): return None
    t = objtrace.Trace(x); t.watch = set(watch)
    for f, cs in sorted(seeds.items()): t.give(f, 'ecx', {(c, 0) for c in cs}, 'seed')
    t.limit = BUDGET; n = 0
    try:
        while t.todo: f = t.todo.popleft(); t.inq.discard(f); t.one(f); n += 1
    except objtrace.Cut: t.todo.append(f)
    acc = None if t.todo else {f: t.acc[f] for f in watch if f in t.acc}  # a flow cut short has seen less than there is: none of its hits is settled
    os.makedirs(CACHE, exist_ok=True)
    open(CACHE + '/visits.tsv', 'a').write('%s\t%d\t%d\t%d\n' % (os.path.basename(p), n, t.steps, len(watch)))
    q = p if acc is not None else p + '.cut%d' % BUDGET     # a cut flow is known only for this budget
    pickle.dump(acc, open(q + '.tmp', 'wb'), 4); os.replace(q + '.tmp', q)
    return acc

def shifted(cx, moved, starts=(0,)):
    """[(function, instruction, place, size, r|w, displacement)]: every access where objtrace places a class of the type's family (seeded at its makers only,
    every function watched) on a moved byte (moved: places in the object) through a register that does not hold the start of the shell (starts: where the
    shell lies in the object, 0 unless the part line names an offset). 21.12 (A1 flight USN03): a method on a second base of a unit (this = unit + 0x310,
    the tick part) read the group as [edi - 0x8C]; the displacement scan looks for +284 only. Here any base, adjustor or interior pointer (lea edi, [esi + 0x2F4])
    counts, as objtrace keeps (class, offset) for every register. One flow per family, kept in out/hub/hit_types/ (about 15 s for the units)."""
    seeds = collections.defaultdict(set)
    for c in cx.fam:
        for m in cx.makers.get(c, ()): seeds[m].add(c)
    seeds = {g: frozenset(cs) for g, cs in seeds.items()}
    p = '%s/shift_%s.pickle' % (CACHE, hashlib.sha1(repr((sorted((f, sorted(cs, key=str)) for f, cs in seeds.items()), 'all', stamp())).encode()).hexdigest()[:20])
    if os.path.isfile(p): acc = pickle.load(open(p, 'rb'))
    else:
        t = objtrace.Trace(cx.x)
        for f, cs in sorted(seeds.items()): t.give(f, 'ecx', {(c, 0) for c in cs}, 'seed')
        t.run(); md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True; acc = []
        for f, a in sorted(t.acc.items()):
            for c, d, sz, m, at, ix in sorted(a, key=repr):
                if c == objtrace.MANYT or c not in cx.fam: continue
                g = next(md.disasm(cx.x.raw(at, 16), at, 1), None)
                acc.append((f, at, c, d, sz, m, tuple(o.mem.disp for o in g.operands if o.type == X86_OP_MEM and o.mem.base) if g else ()))
        os.makedirs(CACHE, exist_ok=True); pickle.dump(acc, open(p + '.tmp', 'wb'), 4); os.replace(p + '.tmp', p)
    out = set()
    for f, at, c, d, sz, m, disps in acc:
        if any(b in moved for b in range(d, d + max(sz, 1))) and not any(d - k in starts for k in disps): out.add((f, at, d, sz, m, disps[0] if disps else 0))
    return sorted(out)

_shared = []
class Context:
    def __init__(self, name):
        if not _shared: _shared.extend([classes(), exe()]); _shared.append(callers(_shared[1]))   # the same for every type: read once (owned_fields shifted_check makes one per type)
        self.name = name; (self.makers, self.parent, self.cls_of, self.fname, table), self.x, self.callers = _shared
        ctor = [int(r[2], 16) for r in owned_fields.lines(R + '/tools/native64/traced_users.tsv') if r[0] == 'part' and r[1] == name]
        self.own = {self.cls_of[c] for c in ctor if c in self.cls_of} | {int(r[1], 16) for r in owned_fields.tables().get(name, []) if r[0] == 'class'}   # a part with a class line (Sighting)
        self.fam = {c for c in self.makers if self.related(c)}
        self.of = collections.defaultdict(set)                                # function -> classes whose table holds it or that it makes
        for c, fs in table.items():
            for f in fs: self.of[f].add(c)
        for c, fs in self.makers.items():
            for f in fs: self.of[f].add(c)
    def related(self, c):
        if c == objtrace.MANYT: return True
        return any(o in family(c, self.parent) for o in self.own) or any(c in family(o, self.parent) for o in self.own)
    def seeds(self, fs):
        """the family as `this` of its makers (everywhere a unit goes); every other class only as `this` of a hit function or of a direct caller whose class
        table holds it or that makes it: seeded at its makers, one word took one to three minutes, as most classes reach thousands of functions"""
        out = collections.defaultdict(set)
        for c in self.fam:
            for m in self.makers[c]: out[m].add(c)
        for f in fs:
            for g in {f} | self.callers.get(f, set()): out[g] |= self.of.get(g, set())
        return {g: frozenset(cs) for g, cs in out.items() if cs}
    def cname(self, c):
        m = self.makers.get(c, [])
        return '%s (class table %X, made by %08X)' % (self.fname.get(m[0], '?'), c, m[0]) if m else 'class table %X' % c

def settle(cx, words, plant=None, memo=None, batch=1, jobs=1, code=((0x401000, 0xC0E000),), inside=None):
    """{(offset, function): reason} for settled hits, the list of open ones, and the seconds of each flow (per batch of words). code: where the hits are looked for
    (a part with small displacements, Sighting: its "code" lines, as owned_fields). inside(class, displacement): a register that holds another object at a place
    where the part lies in it (the sightings at +1E8 of a role owner) holds the part"""
    shell = [r for r in owned_fields.tables()[cx.name] if r[0] == 'shell'][0]
    hits = owned_fields.hits(tuple(sorted(words)), int(shell[2], 16), tuple(code))
    md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True; x = cx.x
    by = collections.defaultdict(set)
    for off, f, rw, reg, fn in set(hits): by[off].add((f, fn))
    done, open_, secs = {}, [], {}
    offs = sorted(by); acc = {}
    if jobs > 1:                                                             # the flows first, in parallel processes (each keeps its flow on disk)
        todo = [(cx.seeds(fs), fs) for fs in (sorted({f for o in offs[k:k + batch] for f, fn in by[o]}) for k in range(0, len(offs), batch))]
        todo = [w for w in todo if not os.path.isfile(cached(*w)) and not os.path.isfile(cached(*w) + '.cut%d' % BUDGET)]
        if todo:
            with multiprocessing.Pool(min(jobs, len(todo)), initializer=_start) as pool: secs.update(enumerate(pool.starmap(_flow, todo, chunksize=1)))
    for k, off in enumerate(offs):
        if k % batch == 0:                                                   # one flow for `batch` words in a row: their hit functions share most seeds
            part = offs[k:k + batch]; fs = sorted({f for o in part for f, fn in by[o]})
            if memo is not None and tuple(part) in memo: acc = memo[tuple(part)]
            else:
                t0 = time.time(); acc = flow(x, cx.seeds(fs), fs)
                if jobs == 1: secs[tuple(part)] = time.time() - t0             # with jobs, the pool's own times
                if memo is not None: memo[tuple(part)] = acc
        for f, fn in sorted(by[off]):
            if acc is None: open_.append((off, f, fn, 'flow over budget')); continue
            i = bisect.bisect_right(x.st, f); end = x.st[i] if i < len(x.st) else f + 0x4000
            at = [p.address for p in md.disasm(x.raw(f, end - f) or b'', f) if any(o.type == X86_OP_MEM and o.mem.disp == off and o.mem.base for o in p.operands)]
            seen = collections.defaultdict(set)
            for c, d, sz, m, p, ix in acc.get(f, ()): seen[p].add(min(cx.own) if inside and cx.own and inside(c, d) else c)
            if plant and f == plant: seen = {p: set(cx.own) for p in at}
            types = set().union(*(seen.get(p, set()) for p in at)) if at else set()
            why = 'no instruction' if not at else 'not reached' if any(not seen.get(p) for p in at) else 'many' if objtrace.MANYT in types else 'family' if any(cx.related(c) for c in types) else None
            if why: open_.append((off, f, fn, why)); continue
            done[off, f] = 'objtrace: ' + '; '.join(sorted(cx.cname(c) for c in types))[:300]
    return done, open_, secs

if __name__ == '__main__':
    if os.name == 'nt': ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x4000)     # below normal: the main PC builds meanwhile
    if '--check' in sys.argv:                                                # every line written by this tool is still what the flow says, and the plants are caught
        rows = [r for r in owned_fields.lines(R + '/tools/native64/owned_users.tsv') if r[0] == 'other' and r[4].startswith('objtrace: ')]
        bad, n = [], 0
        for name in sorted({r[1] for r in rows}) or ['RoleState']:           # no line yet: the plant still runs, on the cost word of the role owner
            mine = {(int(r[2], 16), int(r[3], 16)) for r in rows if r[1] == name}; cx = Context(name); memo = {}
            done, open_, _ = settle(cx, {o for o, f in mine} or {0x304}, memo=memo, jobs=4); n += len(mine)
            mine = mine or set(sorted(done)[:1])
            bad += ['%s +%X %08X: written as settled by objtrace, now open' % (name, o, f) for o, f in sorted(mine - set(done))]
            plant = min(mine)[1]; d2, o2, _ = settle(cx, {o for o, f in mine}, plant=plant, memo=memo)
            print('hit_types check: the plant on %s %08X (the type\'s own class) %s' % (name, plant, 'is caught' if not any(g == plant for o, g in d2) else 'is NOT caught'))
            if any(g == plant for o, g in d2): bad.append('plant not caught: %s %08X with the type\'s own class stays settled' % (name, plant))
            users = {int(r[1], 16) for r in owned_fields.tables()[name] if r[0] == 'row' and r[3] == 'use'}
            bad += ['%s +%X %08X: a real user of the type written as another object' % (name, o, f) for o, f in sorted(mine) if f in users]
        print('\n'.join(bad)); print('hit_types check: %d lines of objtrace, %d wrong' % (n, len(bad))); sys.exit(1 if bad else 0)
    a = [s for s in sys.argv[1:] if not s.startswith('--')]; name = a[0]
    T = owned_fields.tables()[name]
    words = {o for r in T if r[0] == 'field' and not r[5].startswith('ignore') for o in range(int(r[1], 16), int(r[1], 16) + int(r[2], 16), 4)}
    if len(a) > 2: words = set(range(int(a[1], 16), int(a[2], 16), 4))
    cx = Context(name); memo = {}; t0 = time.time()
    opt = lambda k, d: int(next((v.split('=')[1] for v in sys.argv if v.startswith('--%s=' % k)), d))
    batch, jobs = opt('batch', 1), opt('jobs', 4)
    done, open_, secs = settle(cx, words, memo=memo, batch=batch, jobs=jobs)
    print('hit_types %s: %d hits settled by machine, %d open (%.0f s, %d flows of up to %d words, the longest %.0f s)' % (name, len(done), len(open_), time.time() - t0, len(secs), batch, max(secs.values(), default=0)))
    per = collections.Counter(o for o, f in done); per_open = collections.Counter(o for o, f, n, w in open_)
    print(' '.join('+%X:%d/%d' % (o, per[o], per[o] + per_open[o]) for o in sorted(set(per) | set(per_open))))
    print('open:', ', '.join('%s %d' % kv for kv in collections.Counter(w for o, f, n, w in open_).most_common()))
    if '--open' in sys.argv: print('\n'.join('+%X\t%08X\t%s\t%s' % o for o in sorted(open_)))
    if '--write' in sys.argv:
        have = {(r[1], int(r[2], 16), int(r[3], 16)) for r in owned_fields.lines(R + '/tools/native64/owned_users.tsv') if r[0] == 'other'}
        new = ['other\t%s\t%X\t%X\t%s' % (name, o, f, why) for (o, f), why in sorted(done.items()) if (name, o, f) not in have]
        open(R + '/tools/native64/owned_users.tsv', 'a', encoding='utf-8', newline='\n').write(''.join(l + '\n' for l in new)); print('written', len(new))
    if '--selftest' in sys.argv:
        bad = []
        f = next(f for o, f in sorted(done)) if done else None
        d2, o2, _ = settle(cx, words, plant=f, memo=memo, batch=batch)
        if f is None or any(g == f for o, g in d2) or not any(g == f for o, g, n, w in o2): bad.append('a hit planted on the type\'s own class was settled (or no hit was settled at all)')
        users = {int(r[1], 16) for r in T if r[0] == 'row' and r[3] == 'use'}
        wrong = sorted('%X %08X' % (o, g) for o, g in done if g in users)
        if not users or wrong: bad.append('hits in the real users of the type were settled: %s' % ' '.join(wrong[:10]) if wrong else 'the type table names no real user')
        print('hit_types selftest: %s' % ('ok (a planted hit on the own class and the hits of %d real users stay open)' % len(users) if not bad else 'FAIL: ' + '; '.join(bad)))
        sys.exit(1 if bad else 0)
