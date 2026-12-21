# header_compile.py - check (21.12, the watch build of B10.106: d3d9/cascade_walk.cpp still named CameraLens::draw, removed by d2ea14adf, and the build
# passed on an old object): every unit that includes a header changed since a base revision compiles now, from scratch, into a scratch folder.
# Units: the runtime units of src/x64/build.py (runtime, eh, imports, d3d9, patches, boot, clean), the port modules of clean/modules.json (own, src, extra).
#   python -B tools/checks/header_compile.py [--base REV]   changed = git diff REV (working tree included); REV defaults to HEAD^1 or $HEADER_COMPILE_BASE
#   python -B tools/checks/header_compile.py --selftest     the same, then the plants below
# Which unit includes what: its #include lines followed through the include folders of its own compile (current folder first). A header not found
# that has the name of a deleted header counts as that header. The name tables (addresses.h, k3_direct.h) count as player.py counts them: a unit
# is hit only by a changed name it uses, or by a change of a line that is no name. A changed subst_*.py counts as a change of every file its rules name.
# A unit whose source and included files are the same as at its last good compile here is not compiled again (out/header_compile.json).
# Compiles: 2 at a time through boot/run_lock.py (all lanes), idle priority. src modules go through port.py build (its objects); the others to out/header_compile/obj.
# The overlay, wraps and objects lie under out/header_compile (port.lay(out/header_compile/clean): out/header_compile stands for src/x64, so the runtime units'
# "clean/gen_src/..." (d3d9) and clean/ultra_x64.cpp's "gen_src/..." find the check's own overlay through /I before the build's). A check leaves the source tree as it found it, ignored files too
# (21.12: a clean/gen_src left by a check made fixed_limits fail); --selftest asserts that.
import concurrent.futures as F, hashlib, importlib.util, json, os, re, subprocess, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
X = R + '/src/x64'; C = X + '/clean'; OUT = R + '/out/header_compile'; CACHE = R + '/out/header_compile.json'
HEADERS = ('.h', '.hpp', '.inl', '.inc')
TABLES = ('src/x64/clean/own/exe/addresses.h', 'src/x64/clean/own/shared/k3_direct.h')
INCLUDE = re.compile(rb'^[ \t]*#[ \t]*include[ \t]*([<"])([^>"\r\n]+)[>"]', re.M)
NAME = re.compile(rb'[A-Za-z_]\w*')

def norm(p): return os.path.normcase(os.path.normpath(p))

def load_port():
    spec = importlib.util.spec_from_file_location('port_for_headers', C + '/port.py')
    port = importlib.util.module_from_spec(spec); spec.loader.exec_module(port)   # __name__ is not __main__: nothing runs
    return port

def git(*a): return subprocess.run(['git', '-C', R] + list(a), capture_output=True, check=True).stdout

def tree():
    """git status of src/, ignored files included: what a check must leave as it found it"""
    return subprocess.run(['git', 'status', '--porcelain', '--ignored', '--untracked-files=all', '--', 'src'], cwd=R, capture_output=True, text=True).stdout

def rt_root(port):
    """the folder that stands for src/x64 for the runtime units' "clean/gen_src/...": src/x64 itself, or out/header_compile after port.lay"""
    return norm(os.path.dirname(os.path.dirname(port.G)))

# ---- what changed
def table_names(text):
    """(hash of the lines that are no name, {name: entry lines}) of a name table, as player.py table() reads it"""
    fixed, names, ns = [], {}, []
    for l in text.splitlines():
        s = l.split('//')[0].strip() if not l.lstrip().startswith('#') else l.strip()
        m = re.match(r'namespace (\w+) \{$', s)
        if m: ns.append(m[1]); continue
        if s == '}' and ns: ns.pop(); continue
        m = re.match(r'inline constexpr \w+ (\w+) = (.+);$', s) or re.match(r'void (k3_[0-9A-F]{8})\(x32::Cpu& c\); extern const x32::Fn k3a_\w+;$', s)
        if m: names.setdefault(m[1], []).append('::'.join(ns) + '::' + s)
        elif s: fixed.append(s)
    return hashlib.sha1('\n'.join(fixed).encode()).hexdigest(), names

def vendor_map():
    out = {}
    for l in open(R + '/src/game/vendor_map.tsv', encoding='utf-8'):
        l = l.rstrip('\n')
        if l and not l.startswith('#'): v, g = l.split('\t'); out[g] = v
    return out

def changed(base, port):
    """({normalized path of a changed or deleted header or source}, {basename of a deleted header}, {name table path: changed names}) since base"""
    rows = [l.split('\t') for l in git('diff', '--name-status', '--no-renames', base, '--').decode('utf-8', 'replace').splitlines() if l]
    vm = vendor_map(); files, gone, names = set(), set(), {}
    for st, p in ((r[0], r[-1]) for r in rows):
        if p in TABLES and st != 'D':
            old = git('show', '%s:%s' % (base, p)).decode('latin1') if st != 'A' else ''
            (fo, no), (fn, nn) = table_names(old), table_names(open(R + '/' + p, encoding='latin1').read())
            if fo == fn: names[norm(R + '/' + p)] = {k for k in set(no) | set(nn) if no.get(k) != nn.get(k)}; continue
        if re.match(r'src/x64/clean/subst_\w+\.py$', p):                 # a rule changed: every file the rules name
            files |= {norm(port.gen(f.replace('\\', '/'))) for f, _, _ in port.SUBST}; continue
        if not p.lower().endswith(HEADERS + ('.cpp', '.c', '.asm')): continue
        files.add(norm(R + '/' + p))
        if p in vm: files.add(norm(port.gen(vm[p])))
        if st == 'D' and p.lower().endswith(HEADERS): gone.add(os.path.basename(p).lower())
    return files, gone, names

# ---- who includes what
class Scan:
    def __init__(s): s.direct, s.text = {}, {}
    def read(s, p):
        if p not in s.text:
            try: s.text[p] = open(p, 'rb').read()
            except OSError: s.text[p] = b''
        return s.text[p]
    def includes(s, p, dirs):
        """[(resolved path or None, name)] of the #include lines of p; quoted names look in p's folder first"""
        k = (p, dirs)
        if k not in s.direct:
            out = []
            for kind, name in INCLUDE.findall(s.read(p)):
                name = name.decode('latin1').strip(); where = ((os.path.dirname(p),) if kind == b'"' else ()) + dirs
                out.append((next((norm(os.path.join(d, name)) for d in where if os.path.isfile(os.path.join(d, name))), None), name))
            s.direct[k] = out
        return s.direct[k]
    def closure(s, src, dirs, forced):
        """(set of files, set of names not found) a unit reads"""
        seen, lost, todo = set(), set(), [norm(src)] + [norm(f) for f in forced]
        while todo:
            p = todo.pop()
            if p in seen: continue
            seen.add(p)
            for q, name in s.includes(p, dirs):
                if q: todo.append(q)
                else: lost.add(os.path.basename(name.replace('\\', '/')).lower())
        return seen, lost

def units(port):
    """[(kind, name, source, include folders, forced includes, modules.json entry)] of every unit"""
    out = []
    space = {}; text = open(X + '/build.py').read()
    exec(next(l for l in text.split('\n') if l.startswith('HOST=') or l.startswith('GEN=')), space)   # GEN=..; HOST=..
    host = space['HOST']; dirs = (rt_root(port), norm(os.path.dirname(port.G))) + tuple(norm(X + '/' + f[2:]) for f in host if f.startswith('-I')); fi = [X + '/' + f[3:] for f in host if f.startswith('-FI')]
    for d in ('runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot', 'clean'):
        for f in sorted(os.listdir(X + '/' + d)):
            if f.endswith('.cpp'): out.append(('runtime', d + '/' + f, norm(X + '/' + d + '/' + f), dirs, fi, None))
    pre = [C + '/pre_x64.h']; every = set()
    for n, m in port.MOD.items():
        dirs = tuple(norm(port.gen(i)) for i in m.get('inc', [])) + (norm(C), norm(os.path.dirname(port.G))); every |= set(m.get('inc', []))   # as port.flags()
        if 'own' in m: out.append(('own', n, norm(C + '/own/' + m['own']), dirs, pre, m))
        elif 'src' in m: out.append(('src', n, norm(port.gen(m['src'])), dirs, pre, m))
        for x in m.get('extra', []): out.append(('extra', x, norm(port.gen(x)), None, pre, None))
    every = tuple(norm(port.gen(i)) for i in sorted(every)) + (norm(C), norm(os.path.dirname(port.G)))       # port.py extra(): every module's folders
    return list({(u[0], u[1]): u if u[3] is not None else u[:3] + (every,) + u[4:] for u in out}.values())

def hits(port, files, gone, names, scan=None):
    """[(unit, reason, files it reads)] of the units a change reaches"""
    scan = scan or Scan(); out = []; words = {}
    for u in units(port):
        kind, name, src, dirs, forced, _ = u
        seen, lost = scan.closure(src, dirs, forced)
        why = sorted(seen & files) + ['deleted ' + g for g in sorted(lost & gone)]
        if not why and names:
            tabs = [t for t in seen if t in names]
            if tabs:
                used = set()
                for f in seen - set(names):
                    if f not in words: words[f] = frozenset(w.decode('latin1') for w in NAME.findall(scan.read(f)))
                    used |= words[f]
                why = ['%s: %s' % (os.path.basename(t), ' '.join(sorted(names[t] & used)[:4])) for t in tabs if names[t] & used]
        if why: out.append((u, why, seen))
    return out

# ---- compile
def compiler(port):
    sys.path.insert(0, X + '/boot'); import run_lock
    space = {}; exec(next(l for l in open(X + '/build.py').read().split('\n') if l.startswith('GEN=')), space)
    def run(u, extra_dirs=()):
        kind, name, src, dirs, forced, m = u; o = OUT + '/obj/' + kind + '_' + re.sub(r'\W', '_', name) + '.obj'
        if kind == 'src': _, _, err = port.build(name); return err
        if kind == 'runtime': cmd = [port.CL, '/nologo', '/c', src, '/Fo' + o, '-I' + rt_root(port), '-I' + os.path.dirname(port.G)] + space['HOST'] + ['-I' + d for d in extra_dirs]; cwd = X
        else: cmd = [port.CL] + port.flags(m or {'inc': sorted({i for q in port.MOD.values() for i in q['inc']})}) + ['/I' + d for d in extra_dirs] + ['/Fo' + o, src]; cwd = C
        with run_lock.cl(): r = subprocess.run(cmd, cwd=cwd, env=port.env, capture_output=True, creationflags=0x40 | 0x08000000)
        if not r.returncode: return ''
        text = (r.stdout + r.stderr).decode('mbcs', 'replace').splitlines()
        return '\n'.join([l for l in text if ': error ' in l or ': fatal error ' in l][:12] or text[-12:])
    return run

def digest(u, seen, scan):
    h = hashlib.sha1(repr(u[:2] + (u[3], u[5])).encode())
    for f in sorted(seen): h.update(f.encode() + b'\0' + scan.read(f) + b'\0')
    return h.hexdigest()

def check(port, base, cache, use_cache=True):
    files, gone, names = changed(base, port); scan = Scan()
    found = hits(port, files, gone, names, scan)
    todo = [(u, why, digest(u, seen, scan)) for u, why, seen in found]
    todo = [t for t in todo if not (use_cache and cache.get('%s:%s' % t[0][:2]) == t[2])]
    print('header_compile: base %s, %d changed files, %d deleted headers, %d table names; %d units reached, %d to compile' % (base, len(files), len(gone), sum(map(len, names.values())), len(found), len(todo)), flush=True)
    run = compiler(port); os.makedirs(OUT + '/obj', exist_ok=True); bad = []
    with F.ThreadPoolExecutor(2) as p:
        for (u, why, d), err in zip(todo, p.map(lambda t: run(t[0]), todo)):
            k = '%s:%s' % u[:2]
            if err: bad.append('%s %s (reads %s): %s' % (u[0], u[1], ', '.join(os.path.basename(w) for w in why[:3]), err[:700])); cache.pop(k, None)
            else: cache[k] = d
    return bad, len(todo)

# ---- plants
def selftest(port):
    """1. lens.h changed: d3d9/cascade_walk.cpp (runtime, includes it by a relative path) and an own module that reads it are reached.
    2. a copy of cascade_walk.cpp that still names CameraLens::draw fails to compile.
    3. a deleted header still named by a unit reaches it.  4. a changed name of addresses.h reaches only units that use it."""
    lens = norm(C + '/own/camera_input/lens.h'); scan = Scan(); bad = []
    got = {(u[0], u[1]) for u, _, _ in hits(port, {lens}, set(), {}, scan)}
    if ('runtime', 'd3d9/cascade_walk.cpp') not in got: bad.append('plant 1: a change of lens.h does not reach d3d9/cascade_walk.cpp')
    if not any(k == 'own' for k, _ in got): bad.append('plant 1: a change of lens.h reaches no own module')
    u = next(u for u in units(port) if u[:2] == ('runtime', 'd3d9/cascade_walk.cpp'))
    text = open(u[2], encoding='latin1').read(); old = text.replace('all.cameras[i]->farPlane', 'optics::camera(all.cameras[i]).draw')
    if old == text: bad.append('plant 2: the line it changes is gone from cascade_walk.cpp')
    else:
        os.makedirs(OUT + '/plant', exist_ok=True); p = OUT + '/plant/cascade_walk.cpp'; open(p, 'w', encoding='latin1', newline='').write(old)
        err = compiler(port)(('runtime', 'plant', norm(p), u[3], u[4], None), extra_dirs=(os.path.dirname(u[2]),))
        if 'draw' not in err: bad.append('plant 2: a unit naming CameraLens::draw compiled: ' + err[:200])
    deleted = os.path.basename(lens)
    got = {(u[0], u[1]) for u, _, _ in hits(port, set(), {deleted}, {}, _Gone(scan, lens))}
    if ('runtime', 'd3d9/cascade_walk.cpp') not in got: bad.append('plant 3: a deleted lens.h still named by cascade_walk.cpp does not reach it')
    addr = norm(C + '/own/exe/addresses.h')
    got = {(u[0], u[1]) for u, _, _ in hits(port, set(), set(), {addr: {'NoUnitNamesThisWord'}}, scan)}
    if got: bad.append('plant 4: a changed table name no unit uses reaches %d units' % len(got))
    _, names = table_names(open(addr, encoding='latin1').read())
    used = next((n for n in names if n.startswith('BSP_') and re.search(r'\b%s\b' % n, open(u[2], encoding='latin1').read())), None)
    if used:
        got = {(v[0], v[1]) for v, _, _ in hits(port, set(), set(), {addr: {used}}, scan)}
        if ('runtime', 'd3d9/cascade_walk.cpp') not in got: bad.append('plant 4: a changed table name %s that cascade_walk.cpp uses does not reach it' % used)
    for b in bad: print(b)
    if not bad: print('header_compile selftest: ok (4 plants: a header reaches a runtime unit by a relative path, a lost member fails, a deleted header, table names)')
    return bad

class _Gone(Scan):
    """a scan in which one header does not exist"""
    def __init__(s, scan, path): super().__init__(); s.text, s.path = dict(scan.text), path
    def includes(s, p, dirs):
        k = (p, dirs)
        if k not in s.direct: s.direct[k] = [(q if q != s.path else None, n) for q, n in Scan.includes(s, p, dirs)]
        return s.direct[k]

def main(argv):
    port = load_port()
    if not port.CL: print('header_compile: no MSVC environment (src/x64/proto/env64.txt)'); return 2
    base = argv[argv.index('--base') + 1] if '--base' in argv else os.environ.get('HEADER_COMPILE_BASE', 'HEAD^1')
    base = git('rev-parse', '--short', base).decode().strip()
    cache = json.load(open(CACHE)) if os.path.exists(CACHE) else {}
    before = tree(); port.lay(OUT + '/clean')                          # the overlay, wraps and objects of this check: under out/, never in src/
    port.overlay()                                                     # own modules and some runtime units include gen_src
    bad, done = check(port, base, cache)
    os.makedirs(os.path.dirname(CACHE), exist_ok=True); json.dump(cache, open(CACHE, 'w'), indent=0)
    for b in bad: print('FAIL', b)
    if '--selftest' in argv:
        bad += selftest(port)
        after = tree()
        if after != before: bad.append('the check changed the source tree: %s' % ' '.join(sorted(set(after.splitlines()) ^ set(before.splitlines())))[:600]); print(bad[-1])
        probe = C + '/out_tree_plant.json'                              # plant: an ignored file in clean/ (out_*), as the overlay's report and gen_src lay before port.lay
        open(probe, 'w').close(); caught = tree() != after; os.remove(probe)   # the one file the plant made
        if caught: print('header_compile selftest: ok (a file the check leaves in the source tree is seen)')
        else: bad.append('plant not caught: a file left in src/x64/clean'); print(bad[-1])
    print('header_compile: %d units compiled now, %d fail' % (done, len(bad)))
    return 1 if bad else 0

if __name__ == '__main__':
    sys.exit(main(sys.argv))
