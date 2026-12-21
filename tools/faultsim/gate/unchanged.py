"""unchanged.py BUILD INSTALLED VA... (runs on big, from builds/BUILD/gatedata): is the machine code of a row, and of everything it calls, the same as in the installed build?
Then a difference the judge finds there is no new fault of this release; only its data can be, and that is what the flights and the static checks are for (owner's rule 21.12., weigh.py).
A line per row: VA<TAB>same | changed | unknown<TAB>what is new. Callees: the symbols of the object code (fnidx.py), the direct calls k3_XXXXXXXX by address, and the callees of the exe's function (recipes.txt).
'unknown' = the body of the row was not found, so nothing is claimed. Two functions of one name count both.   python3 unchanged.py selftest"""
import collections, os, re, subprocess, sys
def last(name): return name.split('::')[-1]
def walk(rows, names, calls, short, norm, dirty, exe_calls):
    """rows to ask; names {VA: name of the body}; calls {function: its callees}; dirty = changed functions; exe_calls {VA: [VA]}"""
    by = collections.defaultdict(set); full = collections.defaultdict(set)
    for f in calls:
        by[last(short(f))].add(f); full[norm(f)].add(f)
    out = {}
    for va in rows:
        start = by.get(names.get(va, ''), set()) if names.get(va) else set()
        if not start: out[va] = ('unknown', 'no body found'); continue
        todo = list(start); seen = set(start); seenva = {va}; news = [va] + exe_calls.get(va, []); bad = ''
        while (todo or news) and not bad:
            while news:
                v = news.pop()
                for g in exe_calls.get(v, []):
                    if g not in seenva: seenva.add(g); news.append(g)
                for g in by.get(names.get(v, ''), ()) if names.get(v) else ():
                    if g not in seen: seen.add(g); todo.append(g)
            if not todo: break
            f = todo.pop()
            if f in dirty: bad = short(f) or f; break
            for c in calls[f]:
                m = re.search(r'\bk3a?_([0-9A-F]{8})\b', c)
                if m and m[1] not in seenva: seenva.add(m[1]); news.append(m[1])
                for g in full.get(norm(c), ()):
                    if g not in seen: seen.add(g); todo.append(g)
        out[va] = ('changed', bad[:120]) if bad else ('same', '%d functions compared' % len(seen))
    return out
def changed(calls, now, before):
    """functions with new code, and those that use a constant of an object whose constants changed. An inline function lies in many objects, and the compiler lays its copies out differently: it is new when NO copy of the
    new build has the code of an old copy. Functions of an unnamed namespace are never inline copies of each other: there one new copy is enough"""
    old = collections.defaultdict(set); out = set()
    for d in before.values():
        for f, h in d.items(): old[f].add(h)
    kept = {f for d in now.values() for f, h in d.items() if h in old[f]}
    steady = {f for o, d in now.items() if d.get('@data') == before.get(o, {}).get('@data') for f, h in d.items() if h in old[f] and 'anonymous namespace' not in f}   # its constants are those of the old build, too
    for o, d in now.items():
        data = d.get('@data') != before.get(o, {}).get('@data')
        for f, h in d.items():
            if f != '@data' and (h not in old[f] and (f not in kept or 'anonymous namespace' in f) or data and f not in steady and re.search(r'(^|;)\.(L|rodata|data|bss)', calls.get(f, ''))): out.add(f)
    return out
def main(a):
    H = os.path.expanduser('~/bsp_ci/agents/faultsim'); os.chdir(H); sys.path.insert(0, H); import fnidx
    (cur, cob), (prev, pob) = fnidx.load(a[0]), fnidx.load(a[1])
    if not cur or not prev: sys.exit('unchanged: a build has no objects')
    dirty = changed({f: v[1] for f, v in cur.items()}, cob, pob)
    names = {}
    for l in subprocess.run(['builds/%s/judge' % a[0], 'list'], capture_output=True, text=True, errors='replace', env=dict(os.environ, ORA_SWITCHES='builds/%s/sw.ini' % a[0])).stdout.splitlines():
        p = l.split('\t')
        if len(p) > 2 and re.fullmatch('[0-9A-F]{8}', p[0]): names[p[0]] = last(p[2])
    exe = collections.defaultdict(list)
    for l in open('recipes.txt', errors='replace'):
        p = l.split(' ')
        if len(p) >= 16 and p[0] == 'F' and p[14] != '-': exe['%08X' % int(p[1], 16)] += ['%08X' % int(c, 16) for c in p[14].split(',') if c]
    for va, r in sorted(walk(a[2:], names, {f: [c for c in v[1].split(';') if c] for f, v in cur.items()}, fnidx.short, fnidx.norm, dirty, exe).items()): print('%s\t%s\t%s' % (va, *r))
def selftest():
    same = lambda s: s; calls = {'own::top': ['own::help', 'k3_00402000'], 'own::help': [], 'own::callee': ['own::deep'], 'own::deep': [], 'own::byNumber': [], 'own::alone': []}
    names = {'00401000': 'top', '00402000': 'callee', '00403000': 'byNumber', '00404000': 'alone', '00405000': 'nowhere'}; exe = {'00401000': ['00403000']}; R = ['00401000', '00404000', '00405000']
    w = lambda *dirty: {v: r[0] for v, r in walk(R, names, calls, same, same, set(dirty), exe).items()}
    assert w() == {'00401000': 'same', '00404000': 'same', '00405000': 'unknown'}, w()
    for f in ('own::top', 'own::help', 'own::callee', 'own::deep', 'own::byNumber'): assert w(f)['00401000'] == 'changed' and w(f)['00404000'] == 'same', 'a changed %s must be seen' % f
    old = {'a.o': {'f': '1', 'g': '2', '@data': 'x'}, 'b.o': {'t': '7', '@data': 'x'}, 'c.o': {'t': '8', '@data': 'x'}}; new = {'a.o': {'f': '1', 'g': '2', '@data': 'y'}, 'b.o': {'t': '8', '@data': 'x'}}
    assert changed({'f': '.rodata.cst4;q', 'g': 'q', 't': ''}, new, old) == {'f'}, 'a changed constant counts for who uses it'
    assert changed({}, {'b.o': {'t': '9', '@data': 'x'}}, old) == {'t'}, 'a new inline function'
    assert changed({}, {'b.o': {'t': '9', '@data': 'x'}, 'c.o': {'t': '8', '@data': 'x'}}, old) == set(), 'one copy laid out anew'
    assert changed({'t': '.rodata.str1.1'}, {'b.o': {'t': '7', '@data': 'z'}, 'c.o': {'t': '8', '@data': 'x'}}, old) == set(), 'an inline function in an object with another new constant'
    un = '(anonymous namespace)::t'; assert changed({}, {'b.o': {un: '9', '@data': 'x'}, 'c.o': {un: '8', '@data': 'x'}}, {'b.o': {un: '7', '@data': 'x'}, 'c.o': {un: '8', '@data': 'x'}}) == {un}, 'two functions of one name'
    print('unchanged ok: 8 planted changes seen, a missing body claims nothing'); return 0
if __name__ == '__main__': sys.exit(selftest() if sys.argv[1:] == ['selftest'] else main(sys.argv[1:]))
