"""run.py - offline twin tests of the hand-written effect functions: the frozen translation against our C++ (twin.h says how).
  python -B src/x64/clean/tests/effects_twin/run.py [GROUP ...] [--plant] [--rounds N] [--seed N] [--only TEST]
A group is cases_GROUP.cpp; its first lines name what it needs:
  // modules: own/effects/x.cpp ...      our C++ under test (paths under src/x64/clean)
  // lifted: 8227E0 822770 ...           exe functions cut out of the frozen translation: every branch must be reached
  // helpers: 41DD40 ...                 (if needed) more of them that only run inside through(): tested elsewhere, their branches are not counted
  // instead: ../a/b.h=tests/x/c.h       (if needed) our C++ is built with this header of the tests where it includes that one
--plant also runs plants_GROUP.tsv: NAME<TAB>MODULE<TAB>OLD TEXT<TAB>NEW TEXT; each is a wrong change of our C++ that the cases must catch
  (\\n in the texts = the end of a line, but '\\n' in quotes is the character of the C++ text).
  A mistake in a header: MODULE is HEADER>MODULE; the module is then built with the changed header (it must include it by the same path).
The translation is private: its store is "frozen_gen" of local.json (this tree, else C:/BSP/w/retire0, C:/BSP/g2d_wt), or TWIN_STORE, or on a host without it
out/t/effects_twin/lift as a Windows run left it (the cut bodies and the exe). Works with cl (Windows) and g++ (Linux)."""
import concurrent.futures, functools, glob, json, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); CLEAN = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(CLEAN)))
OUT = os.path.join(REPO, 'out', 't', 'effects_twin'); WIN = sys.platform == 'win32'; NAME = 'EFFECTS'      # tests/core_twin sets its own
# Linux puts the C heap of a program at a chance place, now and then on the addresses the test needs (exit 77): started without that, the addresses are always free
STILL = [] if WIN else ['setarch', os.uname().machine, '-R']


@functools.lru_cache(None)
def store():
    at = [os.environ.get('TWIN_STORE')]
    for tree in (REPO, 'C:/BSP/w/retire0', 'C:/BSP/g2d_wt'):
        p = os.path.join(tree, 'local.json')
        if os.path.exists(p): at.append(json.load(open(p, encoding='utf-8-sig')).get('frozen_gen'))
    for s in at:
        if s and os.path.exists(os.path.join(s, 'bsp_guest.exe')): return s
    cut = glob.glob(os.path.join(OUT, 'lift', '*', 'bsp_guest.exe'))       # a Linux host has no store: what the Windows run cut out of it (this folder, sent along) is enough
    if len(cut) == 1: return os.path.dirname(cut[0])
    sys.exit('no frozen translation: set TWIN_STORE or "frozen_gen" in local.json')


def bodies(vas):
    """{va: text of void f_VA} from the store, kept in out/t/effects_twin/lift (the store never changes: its name holds its hash)"""
    s = store(); keep = os.path.join(OUT, 'lift', os.path.basename(os.path.normpath(s))); os.makedirs(keep, exist_ok=True)
    want = {v for v in vas if not os.path.exists(os.path.join(keep, v + '.inc'))}; index = os.path.join(keep, 'index.json')
    if want and not os.path.exists(index):                                 # {address: file}: made once for a store
        at = {}
        for p in glob.glob(os.path.join(s, 'gen', 'g_*.cpp')):
            for l in open(p, 'rb'):
                if l.startswith(b'void f_') and l.rstrip().endswith(b'{'): at[l[7:15].decode()] = os.path.basename(p)
        if at: json.dump(at, open(index, 'w'))
    at = json.load(open(index)) if want and os.path.exists(index) else {}
    for p in {at[v] for v in want if v in at}:
        t = open(os.path.join(s, 'gen', p), encoding='utf-8', errors='replace').read()
        for v in [v for v in want if at.get(v) == p]:
            a = t.find('void f_%s(Cpu& c) {\n' % v); e = t.find('\n}\n', a)
            if a >= 0: open(os.path.join(keep, v + '.inc'), 'w', encoding='utf-8').write(t[a:e + 3]); want.discard(v)
    if want: sys.exit('not in the frozen translation: ' + ' '.join(sorted(want)))
    return {v: open(os.path.join(keep, v + '.inc'), encoding='utf-8').read() for v in vas}


def lift_file(vas, helpers=()):
    marks, text = [], []
    def mark(label, fall): marks.append((label, fall)); return 'twin_marks[%d].seen = true;' % (len(marks) - 1)
    vas = vas + [v for v in helpers if v not in vas]
    for v, b in bodies(vas).items():
        if v in helpers: text.append(b); continue
        b = re.sub(r'^(L_([0-9A-F]{8}):;)', lambda m: m[1] + ' ' + mark(m[2], 0), b, flags=re.M)
        b = re.sub(r'^(\s*if \(.*\) goto L_([0-9A-F]{8});)\s*$', lambda m: m[1] + ' ' + mark(m[2], 1), b, flags=re.M)
        text.append(b)
    head = ['#include "../../../runtime/x32lift.h"', 'struct TwinLift { x32::u32 va; x32::Fn fn; }; struct TwinMark { x32::u32 label; int fall; bool seen; };', 'extern TwinMark twin_marks[];',
            '#undef CALLF', '#undef TAILF', '#define CALLF(site, fn, target, n, fl) CALLD(site, target, n, fl)', '#define TAILF(site, fn, target) TAILD(site, target)', 'namespace x32 {']
    tail = ['}', 'extern const TwinLift twin_lifts[]; extern const int twin_lift_count; extern const int twin_mark_count;',
            'const TwinLift twin_lifts[] = {%s};' % ', '.join('{0x%su, x32::f_%s}' % (v, v) for v in vas), 'const int twin_lift_count = %d;' % len(vas),
            'TwinMark twin_marks[] = {%s};' % ', '.join('{0x%su, %d, false}' % m for m in marks or [('0', 0)]), 'const int twin_mark_count = %d;' % len(marks)]
    return '\n'.join(head + text + tail) + '\n'


def image():
    """the exe of the store, copied once beside the cut bodies (the store may lie on a slow disk)"""
    s = store(); to = os.path.join(OUT, 'lift', os.path.basename(os.path.normpath(s)), 'bsp_guest.exe')
    if not os.path.exists(to): shutil.copyfile(os.path.join(s, 'bsp_guest.exe'), to + '.part%d' % os.getpid()); os.replace(to + '.part%d' % os.getpid(), to)
    return to


def line_ends(text): return re.sub(r"(?<!')\\n", '\n', text)              # t5: guestrep2 writes '\n' as C++ does, guestrep3 \n for the end of a line


def write(path, text):
    """leaves an equal file alone: what was made from it stays fresh"""
    if not os.path.exists(path) or open(path, encoding='utf-8').read() != text: open(path, 'w', encoding='utf-8').write(text)


def fresh(obj, src):
    """g++ only: the object is newer than all it was made from (the list g++ wrote beside it) and than this runner"""
    try: words = open(obj + '.d', encoding='utf-8').read().replace('\\\n', ' ').split(); made = os.path.getmtime(obj); return words[2 if words[1] == ':' else 1] == src and all(os.path.getmtime(w) < made for w in words[1:] + [__file__] if w != ':')
    except (OSError, IndexError): return False


def compile_one(src, obj, include):
    if WIN:
        import toolchain
        cmd = [toolchain.tool('cl.exe'), '/nologo', '/c', '/std:c++20', '/EHsc', '/O2', '/GS-', '/utf-8', '/w', '/I' + CLEAN, '/I' + os.path.join(CLEAN, '..', 'runtime'), '/I' + include, '/Fo' + obj, src]
        r = subprocess.run(cmd, env=toolchain.env(), capture_output=True)
    else:
        if fresh(obj, src): return None
        r = subprocess.run(['g++', '-MMD', '-MF', obj + '.d', '-std=c++20', '-O1', '-g1', '-w', '-pthread', '-fno-strict-aliasing', '-fnon-call-exceptions', '-include', CLEAN + '/linux/native/compat_gcc.h', '-I' + CLEAN + '/linux/boot/inc',
                            '-I' + CLEAN, '-I' + CLEAN + '/../runtime', '-I' + include, '-c', src, '-o', obj], capture_output=True)
    return None if r.returncode == 0 else '%s\n%s' % (src, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3500:])


def space():
    """runtime/space.asm: the program's own section over the addresses of the game's image"""
    obj = os.path.join(OUT, 'space.obj')
    if not os.path.exists(obj):
        import toolchain
        r = subprocess.run([toolchain.tool('ml64.exe'), '/nologo', '/c', '/Fo' + obj, os.path.join(CLEAN, '..', 'runtime', 'space.asm')], env=toolchain.env(), capture_output=True)
        if r.returncode: sys.exit((r.stdout + r.stderr).decode('mbcs', 'replace')[-2000:])
    return obj


def link(objs, exe):
    if WIN:
        import toolchain
        r = subprocess.run([toolchain.tool('link.exe'), '/nologo', '/OUT:' + exe, '/BASE:0x3F0000', '/FIXED', '/DYNAMICBASE:NO', '/LARGEADDRESSAWARE:NO', '/INCREMENTAL:NO', '/STACK:8388608'] + objs + [space()], env=toolchain.env(), capture_output=True)
    else: r = subprocess.run(['g++', '-no-pie', '-Wl,-Ttext-segment=0x10000000', '-pthread', '-o', exe] + objs, capture_output=True)
    if r.returncode: sys.exit((r.stdout + r.stderr).decode('mbcs' if WIN else 'utf-8', 'replace')[-3500:])


def run(exe, rounds, seed, only='', limit=1200, first=False):      # first: stop at the first wrong case
    env = dict(os.environ, TWIN_FIRST='1') if first else None
    try:
        for _ in range(4):                                                 # 77: this start of the program got a library where the game's memory belongs; the next start gets other places
            r = subprocess.run(STILL + [exe, image(), str(rounds), str(seed)] + ([only] if only else []), env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=limit)
            if r.returncode != 77: break
    except subprocess.TimeoutExpired: return 2, 'FAIL no end after %d s' % limit      # 2: a plant that is only slow is not a caught one
    return r.returncode, r.stdout


def at_home(t, module):
    """the text of a module so that it compiles from another folder"""
    here = os.path.dirname(os.path.join(CLEAN, module)).replace('\\', '/')
    return re.sub(r'#include "(?=\.|[\w]+[^"]*")([^"]+)"', lambda m: '#include "%s"' % (here + '/' + m[1] if os.path.exists(here + '/' + m[1]) else m[1]), t)


def group(name, plant, rounds, seed, only):
    cases = os.path.join(HERE, 'cases_%s.cpp' % name); head = open(cases, encoding='utf-8').read()
    words = lambda key: re.search(r'^// %s: (.*)$' % key, head, re.M)[1].split()
    line = re.search(r'^// instead: (\S+)=(\S+)$', head, re.M)
    swap = (lambda t: t.replace('#include "%s"' % line[1], '#include "%s/%s"' % (CLEAN.replace('\\', '/'), line[2]))) if line else lambda t: t
    modules = words('modules'); vas, helpers = ([v.upper().zfill(8) for v in (words(k) if '\n// %s: ' % k in head else [])] for k in ('lifted', 'helpers')); d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True)
    lift = os.path.join(d, 'lifted.cpp'); text = lift_file(vas, helpers).replace('../../../runtime', CLEAN.replace('\\', '/') + '/../runtime')
    write(lift, text)
    if WIN: sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain; toolchain.tool('cl.exe')      # once, before the threads: it writes out/env64.json
    def source(i, m):
        if not line: return os.path.join(CLEAN, m)
        p = os.path.join(d, 'm%d.cpp' % i); write(p, at_home(swap(open(os.path.join(CLEAN, m), encoding='utf-8').read()), m)); return p
    todo = [(os.path.join(HERE, 'twin.cpp'), 'twin'), (cases, 'cases'), (lift, 'lifted')] + [(source(i, m), 'm%d' % i) for i, m in enumerate(modules)]
    with concurrent.futures.ThreadPoolExecutor(4) as pool: bad = [e for e in pool.map(lambda s: compile_one(s[0], os.path.join(d, s[1] + '.obj'), CLEAN), todo) if e]
    if bad: print('\n'.join(bad)); return 1
    obj = [os.path.join(d, o + '.obj') for _, o in todo]; exe = os.path.join(d, 'twin.exe'); link(obj, exe)
    code, out = run(exe, rounds, seed, only); print('== %s\n%s' % (name, out.rstrip()))
    if code or not plant: return 1 if code else 0
    plants = [l.rstrip('\r\n').split('\t') for l in open(os.path.join(HERE, 'plants_%s.tsv' % name), encoding='utf-8') if l.strip() and not l.startswith('#')]
    def one(ip):
        i, (what, module, old, new) = ip; old, new = line_ends(old), line_ends(new); p = os.path.join(d, 'plant%d' % i); os.makedirs(p, exist_ok=True); text = lambda m: open(os.path.join(CLEAN, m), encoding='utf-8').read()
        header, _, module = module.rpartition('>'); t = text(header or module)
        if t.count(old) != 1: return what, 'text found %d times in %s' % (t.count(old), header or module)
        t = t.replace(old, new)
        if header:
            line = '#include "%s"' % header; whole = text(module)
            if whole.count(line) != 1: return what, '%s does not include %s' % (module, header)
            t = whole.replace(line, t.replace('#pragma once', ''))
        src = os.path.join(p, 'plant.cpp'); write(src, at_home(swap(t), module))
        e = compile_one(src, os.path.join(p, 'plant.obj'), CLEAN)      # not "here": own/shared/limits.h would hide the one of the C library
        if e: return what, 'does not compile: ' + e[-600:]
        objs = [os.path.join(p, 'plant.obj') if m == module else o for o, m in zip(obj, [None] * 3 + modules)]; link(objs, os.path.join(p, 'twin.exe'))
        c, o = run(os.path.join(p, 'twin.exe'), rounds, seed, first=True); return what, None if c == 1 and 'FAIL' in o else 'NOT CAUGHT (exit %d)' % c
    missed = 0
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        for what, wrong in pool.map(one, enumerate(plants)): print('plant %-50s %s' % (what, wrong or 'caught')); missed += bool(wrong)
    print('PLANTS %s: %d of %d caught' % (name, len(plants) - missed, len(plants))); return 1 if missed or not plants else 0


def main():
    a = sys.argv[1:]; opt = {'--rounds': '300', '--seed': '1', '--only': ''}; names = []; plant = False
    while a:
        x = a.pop(0)
        if x == '--plant': plant = True
        elif x in opt: opt[x] = a.pop(0)
        else: names.append(x)
    names = names or sorted(os.path.basename(p)[6:-4] for p in glob.glob(os.path.join(HERE, 'cases_*.cpp')))
    bad = [n for n in names if group(n, plant, int(opt['--rounds']), int(opt['--seed']), opt['--only'])]
    print(NAME + ' TWIN %s' % ('FAILED: ' + ' '.join(bad) if bad else 'PASS (%d groups)' % len(names))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
