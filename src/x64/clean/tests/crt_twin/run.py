"""run.py - offline twin test of own/runtime_library (world.h says how): one program with every function of the library, both sides, and every cases_*.cpp.
  python -B src/x64/clean/tests/crt_twin/run.py [--plant [WORD]] [--rounds N] [--seed N] [--only TEST] [--checked]
Under test = every row of own/runtime_library/*.cpp; its lifted body is cut out of the frozen translation and marked: every label and every not-taken branch
must be reached. HELPERS below = lifted functions that both sides run and that this test is not about.
--plant also runs plants.tsv: NAME<TAB>FILE<TAB>OLD TEXT<TAB>NEW TEXT, each a wrong change of our C++ that a case must catch (WORD: only names with it);
every function under test needs one: the name starts with its address. --checked: with BSP_CHECK_ADDRESSES.
Compiler, frozen store and image come from tests/effects_twin/run.py. Works with cl (Windows) and g++ (Linux)."""
import concurrent.futures, glob, importlib.util, json, os, re, shutil, sys
HERE = os.path.dirname(os.path.abspath(__file__)); CLEAN = os.path.dirname(os.path.dirname(HERE)); LIB = os.path.join(CLEAN, 'own', 'runtime_library')
spec = importlib.util.spec_from_file_location('effects_run', os.path.join(CLEAN, 'tests', 'effects_twin', 'run.py')); T = importlib.util.module_from_spec(spec); spec.loader.exec_module(T)
OUT = os.path.join(CLEAN, 'obj', 't', 'crt_twin'); LIFT = os.path.join(OUT, 'lift'); JOBS = 2 if T.WIN else 24
HELPERS = '''C0680F C16898 C16879 BF7EB7 BF7EEC C28198 BF75B3 C283C5 C0323D C03468 BF83F1 C0F7C5 C17639 C0DBC4 C0DCB6 C0DCCD C0DCE6 C0DD00 BFE120 C05070 C04EFB C04FDE C04F67 C11B31 C0C9F4 C0CA23 C0F60E C07BF6 C27EB9 C1C60B C2C802 C2C96B C13940 C283B2 C2852E
C01A7F C0190B C21159 C211A0 C1846F C1820E C184AF BF94FA BF7C10 C17DD8 C16D50 C16D80 C15700 BFE56F BFFB50 BF79F0 BF672C C05920 BFBA92 C11C18 BFBAB2 BFBB61 BF93A4 C050BB C0504C
BF6FEF BF80F5 BF8384 BFB479 BFB7A6 C00730 C051AE C0CC9D C0D096 C0D244 C0DBBB C165D7 C16725 C1C2FB C27FB7 C2807A 401010 C0C9F4 BF7DF0
BF9E56 BF9E9C BF6802 BF63A6 BF638E C03DE0 BFDCEC BFDE2A BFDE30'''.split()


def rows():
    return {v.upper().zfill(8): os.path.basename(p) for p in sorted(glob.glob(LIB + '/*.cpp')) for v in re.findall(r'^    \{0x([0-9A-F]+), "', open(p, encoding='utf-8').read(), re.M)}


def bodies(vas):
    """like effects_twin's, and the functions with a landing: static void b_VA(Cpu& c, u32 resume_) and its one-line f_VA"""
    keep = os.path.join(LIFT, os.path.basename(os.path.normpath(T.store()))); os.makedirs(keep, exist_ok=True); index = os.path.join(keep, 'index.json')
    want = {v for v in vas if not os.path.exists(os.path.join(keep, v + '.inc'))}
    if want and not os.path.exists(index):
        at = {}
        for p in glob.glob(os.path.join(T.store(), 'gen', 'g_*.cpp')):
            for l in open(p, 'rb'):
                if l.startswith(b'void f_') and b'{' in l: at[l[7:15].decode()] = os.path.basename(p)
        json.dump(at, open(index, 'w'))
    at = json.load(open(index)) if want else {}
    for p in {at[v] for v in want if v in at}:
        t = open(os.path.join(T.store(), 'gen', p), encoding='utf-8', errors='replace').read()
        for v in [v for v in want if at.get(v) == p]:
            a = t.find('void f_%s(Cpu& c) {\n' % v); b = t.find('static void b_%s(Cpu& c, u32 resume_) {\n' % v)
            if a >= 0: s = t[a:t.find('\n}\n', a) + 3]
            elif b >= 0: s = t[b:t.find('\n}\n', b) + 3] + 'void f_%s(Cpu& c) { x32::run_resume(c, 0x%su, b_%s); }\n' % (v, v, v)
            else: continue
            open(os.path.join(keep, v + '.inc'), 'w', encoding='utf-8').write(s); want.discard(v)
    return {v: open(os.path.join(keep, v + '.inc'), encoding='utf-8').read() for v in vas if v not in want}, sorted(want)


def lift_file(marked):
    text, marks = [], []
    def mark(label, fall): marks.append((label, fall, v)); return 'twin_marks[%d].seen = true;' % (len(marks) - 1)
    got, missing = bodies(sorted(set(marked) | {h.zfill(8) for h in HELPERS}))
    if set(missing) & set(marked): sys.exit('not in the frozen translation: ' + ' '.join(missing))
    for v, b in got.items():
        if v in marked:
            b = re.sub(r'^(L_([0-9A-F]{8}):;)', lambda m: m[1] + ' ' + mark(m[2], 0), b, flags=re.M)
            b = re.sub(r'^(\s*if \(.*\) goto L_([0-9A-F]{8});)\s*$', lambda m: m[1] + ' ' + mark(m[2], 1), b, flags=re.M)
        text.append(b)
    head = ['#include "%s/../runtime/x32lift.h"' % CLEAN.replace('\\', '/'), 'struct TwinLift { x32::u32 va; x32::Fn fn; }; struct TwinMark { x32::u32 label; int fall; x32::u32 owner; bool seen; };', 'extern TwinMark twin_marks[];',
            '#undef CALLF', '#undef TAILF', '#define CALLF(site, fn, target, n, fl) CALLD(site, target, n, fl)', '#define TAILF(site, fn, target) TAILD(site, target)', 'namespace x32 {']
    tail = ['}', 'extern const TwinLift twin_lifts[]; extern const int twin_lift_count; extern const int twin_mark_count;',
            'const TwinLift twin_lifts[] = {%s};' % ', '.join('{0x%su, x32::f_%s}' % (v, v) for v in got), 'const int twin_lift_count = %d;' % len(got),
            'TwinMark twin_marks[] = {%s};' % ', '.join('{0x%su, %d, 0x%su, false}' % m for m in marks), 'const int twin_mark_count = %d;' % len(marks)]
    return '\n'.join(head + text + tail) + '\n', missing


def run(exe, opt, first=False):
    import subprocess
    out = exe + '.txt'
    with open(out, 'w') as f:
        try: code = subprocess.run(T.STILL + [exe, T.image(), opt['--rounds'], opt['--seed']] + ([opt['--only']] if opt['--only'] else []), stdout=f, stderr=subprocess.STDOUT, env=dict(os.environ, TWIN_FIRST='1') if first else None, timeout=float(opt['--timeout'])).returncode
        except subprocess.TimeoutExpired: code = None
    text = open(out, errors='replace').read()
    return (1, text + 'FAIL hangs round ?: no end after %s s\n' % opt['--timeout']) if code is None else (code, text)


def compile_all(todo, extra):
    def one(s):
        src, obj, inc = s; stamp = obj + '.txt'; deps = [src] + glob.glob(LIB + '/*.h') + glob.glob(HERE + '/*.h') + [CLEAN + '/own/exe/addresses.h']
        key = extra + ''.join('%s %d;' % (d, os.stat(d).st_mtime_ns) for d in deps)
        if os.path.exists(obj) and os.path.exists(stamp) and open(stamp).read() == key: return None
        e = T.compile_one(src, obj, inc)
        if not e: open(stamp, 'w').write(key)
        return e
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool: return [e for e in pool.map(one, todo) if e]


def main():
    a = sys.argv[1:]; opt = {'--rounds': '300', '--seed': '1', '--only': '', '--timeout': '120'}; plant = word = None; checked = False
    while a:
        x = a.pop(0)
        if x == '--plant': plant = True; word = a.pop(0) if a and not a[0].startswith('--') else ''
        elif x == '--checked': checked = True
        else: opt[x] = a.pop(0)
    d = OUT + ('_checked' if checked else ''); os.makedirs(d, exist_ok=True); os.makedirs(os.path.join(T.OUT, 'lift', os.path.basename(os.path.normpath(T.store()))), exist_ok=True); marked = rows()
    if T.WIN: sys.path.insert(0, os.path.join(T.REPO, 'tools', 'build')); import toolchain; toolchain.tool('cl.exe')
    text, missing = lift_file(set(marked)); lift = os.path.join(d, 'lifted.cpp')
    if missing: print('helpers without a lifted body: ' + ' '.join(missing))
    if not os.path.exists(lift) or open(lift, encoding='utf-8').read() != text: open(lift, 'w', encoding='utf-8').write(text)
    modules = sorted(glob.glob(LIB + '/*.cpp')); src = [os.path.join(HERE, 'world.cpp'), lift] + sorted(glob.glob(HERE + '/cases_*.cpp')) + modules
    if checked:                                                            # the define in front of every source of ours
        for i, m in enumerate(modules):
            w = os.path.join(d, 'checked_' + os.path.basename(m)); open(w, 'w', encoding='utf-8').write('#define BSP_CHECK_ADDRESSES 1\n#include "%s"\n' % m.replace('\\', '/')); src[len(src) - len(modules) + i] = w
    objs = [os.path.join(d, os.path.splitext(os.path.basename(s))[0] + '.obj') for s in src]
    bad = compile_all([(s, o, HERE) for s, o in zip(src, objs)], '')
    if bad: print('\n'.join(bad)); return 1
    exe = os.path.join(d, 'twin.exe'); T.link(objs, exe); code, out = run(exe, opt); print(out.rstrip())
    if code or not plant: return 1 if code else 0
    plants = [[x.replace('\\n', '\n') for x in l.rstrip('\r\n').split('\t')] for l in open(os.path.join(HERE, 'plants.tsv'), encoding='utf-8') if l.strip() and not l.startswith('#')]
    without = sorted(set(marked) - {p[0].split()[0].zfill(8) for p in plants})
    if without: print('FAIL functions without a planted fault: ' + ' '.join('%s(%s)' % (v, marked[v]) for v in without))
    plants = [p for p in plants if any(w in p[0] for w in word.split(','))]
    def one(ip):
        i, (what, file, old, new) = ip; p = os.path.join(d, 'plant%d' % i); os.makedirs(p, exist_ok=True); m = os.path.join(LIB, file); t = open(m, encoding='utf-8').read()
        if t.count(old) != 1: return what, 'text found %d times in %s' % (t.count(old), file)
        s = os.path.join(p, 'plant.cpp'); open(s, 'w', encoding='utf-8').write(t.replace(old, new)); o = os.path.join(p, 'plant.obj'); e = T.compile_one(s, o, HERE)
        if e: return what, 'does not compile: ' + e[-600:]
        T.link([o if x == m else y for x, y in zip(src, objs)], os.path.join(p, 'twin.exe')); c, r = run(os.path.join(p, 'twin.exe'), opt, True); shutil.rmtree(p, ignore_errors=True)
        hit = re.search(r'^FAIL \S+ round', r, re.M); return what, None if c and hit else 'NOT CAUGHT (exit %d) %s' % (c, r[-200:] if c else '')
    missed = 0
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        for what, wrong in pool.map(one, enumerate(plants)): print('plant %-70s %s' % (what, wrong or 'caught')); missed += bool(wrong); sys.stdout.flush()
    print('PLANTS: %d of %d caught' % (len(plants) - missed, len(plants))); return 1 if missed or (without and not word) else 0


if __name__ == '__main__': sys.exit(main())
