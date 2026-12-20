# host_locals.py - check: a C++ local object whose address is handed to a game function (a callee in the exe).
# In the readable files (src/x64/clean/own, not generated_*, lanec_*, auto*) a local such as  Vec3 place;  OwnedString name;  Message m;
# lives on the host stack. The game callee gets its address:  call(fn, self, {&place}).  This works because the host stack is below 4 GB
# (BSP_CHECK_ADDRESSES aborts above it), but the callee sees another address than in the exe and other words around it, so
#   - the judge (tools/faultsim) reports a memory diff when the callee reads stack words around the object (uninitialised neighbours),
#   - a callee that KEEPS the address (stores it, links it into a list, frees it later, takes over the string/refcount) reads a dead host frame later.
# Safe when the callee only reads or fills the object during the call and the exe also held the object in its frame (the usual case).
# Risky ones are put at the exe's frame place: ExeFrame + frameWord<T>(entry, offset) / FrameText (laneEb 7a49229bd, e523ea5d9 for 6ADDC0).
#
# Every hit of the scan is listed in tools/checks/host_locals_known.txt with a class and a reason:
#   SAFE   the callee only reads/fills it during the call (or copies it); judged equal or by reading the callee
#   RISK   a callee keeps/frees/links it, or the game runs the destructor: at the exe's frame place (fixed) or reviewed (reason says)
# A hit that is NOT in the list fails the build (exit 1). Fix it (frame place) or, after reading the callee, add one line:
#   file|Type name|CLASS|reason
# Entries are per file, type and variable name (not per line), so moving code does not break the list. A listed entry whose hit is gone is
# reported as stale (not a failure; --prune lists them).
#   python -B tools/checks/host_locals.py [--root WT] [--all] [--out FILE] [--self-test]     exit 0 = no new hit, 1 = new hit(s), 2 = usage
import os, re, sys
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
args = sys.argv[1:]
OUT = None; ALL = False; SELF = False
while args:
    if args[0] == '--root': ROOT = os.path.abspath(args[1]); args = args[2:]
    elif args[0] == '--out': OUT = args[1]; args = args[2:]
    elif args[0] == '--all': ALL = True; args = args[1:]
    elif args[0] == '--self-test': SELF = True; args = args[1:]
    else: print(__doc__); sys.exit(2)
KNOWN = os.path.join(os.path.dirname(os.path.abspath(__file__)), 'host_locals_known.txt')
SKIP_PREFIX = ('generated', 'lanec', 'auto/', '_')
# types that are the exe frame helpers themselves (they ARE the frame place)
FRAME_TYPES = ('ExeFrame', 'FrameText', 'Cpu', 'Fpu')
DECL = re.compile(r'(?:^|[{;])[ \t]*(?:const\s+)?([A-Z]\w*(?:<[^;>]*>)?)\s+(\w+)\s*(\{[^;]*\}|\([^;]*\))?\s*;', re.M)
PARAM = re.compile(r'[(,]\s*(?:const\s+)?([A-Z]\w*(?:<[^;>()]*>)?)\s+(\w+)\s*(?=[,)])')   # a struct taken by value is a host local, too (20.12 S3a: a native object's bridge)
AT_FRAME = re.compile(r'cpu\(\)\.esp|frameWord|\bentry\b')               # initialised from the exe frame: it IS the frame place
CALL = re.compile(r'\bcall\w*(<[^>]*>)?\(')

def scan_text(text):
    """-> sorted list of (line, type, name) where the address of a declared local is on a line that calls the game"""
    if 'call' not in text: return []
    names = {m.group(2): m.group(1) for m in DECL.finditer(text) if m.group(1) not in FRAME_TYPES and not AT_FRAME.search(m.group(3) or '')}
    for m in PARAM.finditer(text):
        if m.group(1) not in FRAME_TYPES: names.setdefault(m.group(2), m.group(1))
    hits = set()
    for ln, line in enumerate(text.splitlines(), 1):
        if not CALL.search(line): continue
        code = line.split('//', 1)[0]
        for n, ty in names.items():
            if re.search(r'&' + n + r'\b(?!\s*(?:\(|->))', code) or re.search(r'&' + n + r'\.', code):
                hits.add((ln, ty, n))
    return sorted(hits)

def scan(own):
    out = {}                                                              # (file, type, name) -> first line
    for d, dirs, fs in os.walk(own):
        for f in sorted(fs):
            if not f.endswith(('.cpp', '.h')): continue
            p = os.path.join(d, f); rel = os.path.relpath(p, own).replace('\\', '/')
            if rel.startswith(SKIP_PREFIX): continue
            for ln, ty, n in scan_text(open(p, encoding='latin1').read()):
                out.setdefault((rel, ty, n), ln)
    return out

def load_known():
    known = {}
    if os.path.exists(KNOWN):
        for l in open(KNOWN, encoding='utf-8').read().split('\n'):
            if not l or l.startswith('#'): continue
            p = l.split('|', 3)
            if len(p) == 4 and p[2] in ('SAFE', 'RISK'): known[(p[0], p[1])] = (p[2], p[3])
    return known

if SELF:
    bad = []
    good = 'void f() {\n    Vec3 place;\n    call(fn, self, {&place});\n}\n'
    ok = 'void f() {\n    ExeFrame frame(8);\n    FrameText t;\n    call(fn, self, {&t});\n    Vec3 v;\n    use(&v);\n}\n'
    by_value = 'void f(View* v, Size size) { call(fn, v, {&size}); }\nvoid g(View* v, const Size& other) { call(fn, v, {&other}); }\n'
    if scan_text('void h(Word self);\nvoid f(Engines* self) { call(fn, &self->throttle, {}); }\n'): bad.append('a field behind a pointer flagged')
    if scan_text(by_value) != [(1, 'Size', 'size')]: bad.append('struct parameter by value not found (or a reference flagged)')
    if scan_text(good) != [(3, 'Vec3', 'place')]: bad.append('local Vec3 not found')
    if scan_text(ok): bad.append('frame helper or non-call flagged')
    print('self-test: ' + ('ok' if not bad else '; '.join(bad))); sys.exit(1 if bad else 0)

own = os.path.join(ROOT, 'src', 'x64', 'clean', 'own')
hits = scan(own)
known = load_known()
new = sorted(k for k in hits if (k[0], k[1] + ' ' + k[2]) not in known)
stale = sorted(k for k in known if not any((h[0], h[1] + ' ' + h[2]) == k for h in hits))
shown = sorted(hits) if ALL else new
for rel, ty, n in shown:
    print('%s:%d: host local %s %s: its address goes to a game call (frame place: ExeFrame + frameWord, or list it in host_locals_known.txt with a reason)' % (rel, hits[(rel, ty, n)], ty, n))
print('host_locals: %d hit(s) in %d file(s) (%d listed, %d NEW), %d stale list line(s)' % (len(hits), len({h[0] for h in hits}), len(hits) - len(new), len(new), len(stale)))
if OUT:
    open(OUT, 'w', encoding='utf-8', newline='\n').write('\n'.join('%s:%d|%s %s' % (r, hits[(r, t, n)], t, n) for r, t, n in sorted(hits)) + '\n')
sys.exit(1 if new else 0)
