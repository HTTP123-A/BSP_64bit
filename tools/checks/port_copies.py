# port_copies.py - check (21/12, the input listener of W106watch2): running port code in src/game that calls its own C++ copy of an exe function, while the
# shipped switches run our body (src/x64/clean/own) at that address and that body keeps the words in an owner. Two bodies of one address then run: the copy
# works on the shell, our body on the owner, and the two drift apart (setMenuInput 4D6410 -> SetContextLevel_A933F0 -> ... -> Listener_A91A50 copy, while
# own/input/actions.cpp runs at A933F0 and A91A50).
#   python -B tools/checks/port_copies.py [--selftest]       exit 1 = such a call that port_copies_known.txt does not name
# A port function is a function of src/game whose name ends in the exe address (Listener_A91A50). "Our body runs there": tools/native64/bodies.py with the
# shipped replace.ini. Running port code: every function except a copy whose address runs our body, unless running code calls that copy. A copy "keeps
# words in an owner" when its address is a row of a type table, or it calls such a copy. The wrappers of the hooked sites (*game32*.cpp, *_install.cpp,
# thunks) are the hooked body itself. port_copies_known.txt: "VA CALLER REASON" for a copy that may stay.
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
sys.path.insert(0, R + '/tools/native64'); import bodies
KNOWN = R + '/tools/checks/port_copies_known.txt'
DEFINED = re.compile(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:static\s+|inline\s+|constexpr\s+)*[\w:<>*&]+[ \t]+(\w+_([0-9A-Fa-f]{6}))\s*\(\s*E\s*&', re.M)
FUNCTION = re.compile(r'^[ \t]*(?:template\s*<[^>]*>\s*)?(?:static\s+|inline\s+)*[\w:<>*&]+[ \t]+(\w+)\s*\([^;{]*\)\s*(?:const\s*)?\{', re.M)
COMMENT = re.compile(r'//[^\n]*|/\*.*?\*/', re.S)
USE = re.compile(r'\b(\w+_[0-9A-Fa-f]{6})\s*(?:<[^>()]*>)?\s*\(')       # every name that ends in an address; the port functions among them
WRAPPERS = ('game32', '_install', 'lift_lab', '_sites.inc', 'thunks')

def sources():
    return [f for f in bodies.files(R + '/src/game') if not any(s in f for s in bodies.SKIP)]

def blank(t):
    """the text without comments, line numbers kept"""
    return COMMENT.sub(lambda m: re.sub(r'[^\n]', ' ', m.group(0)), t)

def ports(texts):
    """{name: va} of the port functions"""
    return {m.group(1): int(m.group(2), 16) for t in texts.values() for m in DEFINED.finditer(t)}

def calls(texts, named):
    """(file, line, caller, name) of each direct call of a port function from another function"""
    found = []
    for f, t in texts.items():
        if any(w in os.path.basename(f) for w in WRAPPERS): continue
        heads = [(m.start(), m.group(1)) for m in FUNCTION.finditer(t)]
        defs = {m.start(1) for m in DEFINED.finditer(t)}
        for m in USE.finditer(t):
            if m.group(1) not in named or m.start(1) in defs: continue
            head = next(((at, n) for at, n in reversed(heads) if at < m.start()), (0, '?')); caller = head[1]
            if caller == m.group(1): continue                                 # itself (a loop or a tail)
            if 'switch (fn)' in t[head[0]:m.start()]: continue                # the dispatcher of a test harness (weapon_call_more3): no game path
            found.append((os.path.relpath(f, R).replace('\\', '/'), t.count('\n', 0, m.start()) + 1, caller, m.group(1)))
    return found

def twin_rows():
    """{va: type} of every row of a type table: our body there works on a 64-bit owner"""
    rows = {}
    for p in sorted(os.listdir(R + '/tools/native64/types')):
        for l in open(R + '/tools/native64/types/' + p, encoding='utf-8'):
            if l.startswith('row\t'): rows[int(l.split('\t')[1], 16)] = p[:-4]
    return rows

def check(texts, ours, known, rows):
    """(faults, quiet): ours = {va: file} of our bodies that run. A running call of a copy that keeps words in an owner is a fault; other copies only count"""
    named = ports(texts); edges = calls(texts, named)
    copy = {n for n, va in named.items() if va in ours}                  # copies of addresses where our body runs
    live = {c for _, _, c, _ in edges if c not in copy}                  # callers that run (port bodies, helpers)
    grew = True
    while grew:
        grew = False
        for _, _, c, n in edges:
            if c in live and n in copy and n not in live: live.add(n); grew = True
    touch = {n for n in copy if named[n] in rows}
    grew = True
    while grew:
        grew = False
        for _, _, c, n in edges:
            if n in touch and c in copy and c not in touch: touch.add(c); grew = True
    bad, quiet = [], 0
    for f, line, caller, name in edges:
        if name not in copy or caller not in live or ('%X' % named[name], caller) in known: continue
        if name not in touch: quiet += 1; continue
        va = named[name]; why = rows.get(va) or 'a copy it calls'
        bad.append('%s:%d %s calls its copy %s of %08X, but the game runs our body there (%s): two bodies of one address, and %s keeps words in an owner' % (f, line, caller, name, va, ours[va], why))
    return bad, quiet

def read_known():
    if not os.path.exists(KNOWN): return set()
    return {tuple(l.split()[:2]) for l in open(KNOWN, encoding='utf-8') if l.strip() and l[0] != '#'}

if __name__ == '__main__':
    texts = {f: blank(open(f, encoding='utf-8', errors='replace').read()) for f in sources()}
    ours = {va: f for va, (f, kind) in bodies.running(R).items() if kind == 'own'}
    bad, quiet = check(texts, ours, read_known(), twin_rows())
    print('\n'.join(bad)); print('port_copies: %d port functions; %d running calls of a copy where our body runs on an owner, %d more where it works on the shell as the copy does' % (len(ports(texts)), len(bad), quiet))
    if '--selftest' in sys.argv:
        plant = {'plant/a.h': blank('template <class E> u32 Count_123450(E& e, u32 s) { return e.r32(s); }\n'
                                    'template <class E> void Pass_123470(E& e, u32 s) {\n    Count_123450(e, s);\n}\n'
                                    'template <class E> void Step_123460(E& e, u32 s) {\n    Pass_123470(e, s);   // not Count_123450(e, s) here\n}\n')}
        ours_ = {0x123450: 'src/x64/clean/own/plant.cpp', 0x123470: 'src/x64/clean/own/plant.cpp'}
        caught, _ = check(plant, ours_, set(), {0x123450: 'Plant'})                       # running Step -> copy of 123470 -> copy of a row
        alone, _ = check(plant, {0x123450: 'src/x64/clean/own/plant.cpp'}, set(), {})    # our body there keeps no owner
        if sorted(x.split()[1] + '>' + x.split()[5] for x in caught) != ['Pass_123470>Count_123450', 'Step_123460>Pass_123470'] or alone:
            bad.append('plant: %s; a copy without an owner %s' % (caught, 'reported' if alone else 'quiet')); print(bad[-1])
        else: print('port_copies selftest: ok (the plant caught through a copy, a copy without an owner quiet, a call in a comment skipped)')
    sys.exit(1 if bad else 0)
