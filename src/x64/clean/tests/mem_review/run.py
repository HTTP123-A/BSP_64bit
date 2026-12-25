# run.py - builds and runs the mem_review tests (faults found by reading, branch memreview): each NAME_test.cpp includes the product's own .cpp files and
# runs them against guest_test.h under g++ -fsanitize=address,undefined. No game, no install. Then every plant of plants.tsv: the product file with the
# fault put back must make its test FAIL (the sanitizer names it, or a CHECK), else the test proves nothing.
#   python3 -B src/x64/clean/tests/mem_review/run.py [NAME | N...]   N = only this plant (its number)     Linux (g++); on Windows it says so and ends with 0
# plants.tsv: test <TAB> file under clean/ (src/... = from the top of the repo) <TAB> good text <TAB> planted text (\n and \t written out; "good" must be in the file exactly once)
import importlib.util, os, queue, re, shutil, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); X = os.path.dirname(C); TOP = os.path.dirname(os.path.dirname(X)); OUT = os.path.join(TOP, 'out', 't', 'mem_review')
JOBS = int(os.environ.get('MEM_REVIEW_JOBS', '2'))
FLAGS = ('-std=c++20 -O1 -g1 -w -fsanitize=address,undefined -fno-sanitize=alignment,vptr,pointer-overflow,null -DBSP_CHECK_ADDRESSES -DBSP_LINUX_BOOT -fwrapv -fno-strict-aliasing '
         '-fno-delete-null-pointer-checks -fpermissive -fno-pie -no-pie -Wl,-Ttext-segment=0x70000000 -Wl,--unresolved-symbols=ignore-all').split()
DIRS = ['clean/linux/native/inc', 'runtime', 'clean', 'clean/own', '.', '../game/exe', '..'] + ['../game/%s/%s' % (m, d) for m in ('core/vfs_asset', 'world/scene_data', 'core/audio_port', 'units/unit_entity', 'physics/physics_port', 'world/game_world', 'mission/mission_rules') for d in ('include', 'src')] + ['../game/script', '../game/script/lua_cpp', '../game/ui/gui']
# "// with: NAME.cpp" in a test: a second unit of this folder, built in the header world of the Linux boot (the import shims and runtime/ need its windows.h) and linked in
BOOT = '-std=c++20 -O1 -g1 -w -pthread -fsanitize=address,undefined -fno-sanitize=alignment,vptr,pointer-overflow,null -fwrapv -fno-strict-aliasing -fnon-call-exceptions -fno-pie -include clean/linux/native/compat_gcc.h'.split() + ['-I' + d for d in ('clean/linux/boot/inc', 'clean/linux/boot', 'runtime', 'imports', 'clean/linux/native', '.')]
def lay_generated():
    """"gen_src/..." of our own files: the sources of src/game as the build rewrites them (port.py and its subst rules; there the paths are Windows')"""
    spec = importlib.util.spec_from_file_location('port_for_mem_review', os.path.join(C, 'port.py')); argv, sys.argv = sys.argv, ['port.py']
    try: port = importlib.util.module_from_spec(spec); spec.loader.exec_module(port)
    finally: sys.argv = argv
    for top in ('modules', 'shared', 'dll'):
        for d, _, files in os.walk(os.path.join(port.SRC, top)):
            for f in files:
                if not f.endswith(('.h', '.hpp', '.cpp', '.inc', '.inl', '.def')): continue
                rel = os.path.relpath(os.path.join(d, f), port.SRC); to = os.path.join(OUT, 'inc', 'gen_src', rel); os.makedirs(os.path.dirname(to), exist_ok=True)
                open(to, 'wb').write(port.port(rel.replace('/', '\\'), open(os.path.join(d, f), encoding='latin1', newline='').read()).encode('latin1'))
    if port.BAD: sys.exit('mem_review: a rule of subst_*.py has lost its text: %s' % port.BAD[:3])
ENV = dict(os.environ, ASAN_OPTIONS='detect_leaks=0:abort_on_error=0', UBSAN_OPTIONS='print_stacktrace=0')
# the generated rows write "text behind this place" as an array of one element: not a fault
KNOWN = re.compile(r"runtime error: index -?\d+ out of bounds for type '[\w ]+ \[1\]'")
def build(source, out, top=TOP):
    os.makedirs(os.path.dirname(out), exist_ok=True)
    extra = [m for l in open(source, encoding='utf-8') if l.startswith('// flags:') for m in l[9:].split()]
    for l in open(source, encoding='utf-8').read().splitlines():
        if not l.startswith('// with:'): continue
        o = out + '.' + l[8:].strip() + '.o'; r = subprocess.run(['nice', '-n', '19', 'g++', *BOOT, '-c', os.path.join(os.path.dirname(source), l[8:].strip()), '-o', o], cwd=os.path.join(top, 'src', 'x64'), capture_output=True, text=True, errors='replace')
        if r.returncode: return '\n'.join([x for x in r.stderr.splitlines() if 'error' in x][:6]) or r.stderr[-800:]
        extra.append(o)
    if os.path.exists(out): os.remove(out)                                   # a test that no longer builds must not run as its last build (review5)
    for _ in range(3):                                                       # a compiler that dies (memory, a machine with bad RAM) says nothing about the source
        r = subprocess.run(['nice', '-n', '19', 'g++', *FLAGS, *extra, *('-I' + d for d in DIRS), '-I' + os.path.join(OUT, 'inc'), '-include', 'clean/pre_x64.h', source, '-o', out, '-lpthread'],
                           cwd=os.path.join(top, 'src', 'x64'), capture_output=True, text=True, errors='replace')
        if r.returncode == 0: return None
        if not re.search(r'internal compiler error|Killed|terminated with signal', r.stderr): break
    return '\n'.join([l for l in r.stderr.splitlines() if 'error' in l][:6]) or r.stderr[-800:] or 'g++ ended with %d and said nothing' % r.returncode
class Mirror:
    """src once more: real folders, every file a link, so that a planted file is found by all who include it, whatever way they name it"""
    def __init__(self, n):
        self.top = os.path.join(OUT, 'mirror%d_%d' % (os.getpid(), n)); shutil.rmtree(self.top, ignore_errors=True)
        for base in ('src/game', 'src/shared', 'src/x64'):
            for d, dirs, files in os.walk(os.path.join(TOP, base)):
                dirs[:] = [x for x in dirs if x not in ('obj', 'lift', '__pycache__')]; to = os.path.join(self.top, os.path.relpath(d, TOP)); os.makedirs(to)
                for f in files:
                    if f.endswith(('.h', '.inc', '.inl', '.cpp', '.c', '.hpp')): os.symlink(os.path.join(d, f), os.path.join(to, f))
    def put(self, path, text):
        f = os.path.join(self.top, path); os.remove(f)
        if text is None: os.symlink(os.path.join(TOP, path), f)
        else: open(f, 'w', encoding='utf-8', newline='').write(text)
MIRRORS = queue.Queue()
def run(exe):
    """[(test, None or what failed)]"""
    res = []; exe = ['setarch', os.uname().machine, '-R', exe]              # ThreadSanitizer needs the usual address space of a process
    for t in subprocess.run(exe, capture_output=True, text=True, env=ENV).stdout.splitlines():
        try: p = subprocess.run(['nice', '-n', '19', *exe, t], capture_output=True, text=True, errors='replace', timeout=20, env=ENV); text = p.stdout + p.stderr
        except subprocess.TimeoutExpired: res.append((t, 'no end within 20 s')); continue
        bad = [l.strip() for l in text.splitlines() if re.search(r'SUMMARY: (Address|Thread)Sanitizer|^FAIL|^STOP', l) or ('runtime error' in l and not KNOWN.search(l))]
        bad = [re.sub(r'/\S*/', '', l) for l in bad]
        res.append((t, (bad or ['exit %d' % p.returncode])[0][:200] if bad or p.returncode else None))
    return res
def test(name):
    exe = os.path.join(OUT, name, 'test'); err = build(os.path.join(HERE, name + '_test.cpp'), exe)
    if err: return ['%s: does not build\n%s' % (name, err)], 1, None
    r = run(exe); bad = [x for x in r if x[1]]
    return ['%s: %d of %d tests pass' % (name, len(r) - len(bad), len(r))] + ['  FAIL %s: %s' % x for x in bad], len(bad) + (not r), {x[0] for x in bad}
def plant(n, name, path, good, bad):
    path = path if path.startswith('src/') else 'src/x64/clean/' + path; text = open(os.path.join(TOP, path), encoding='utf-8', newline='').read(); what = '%s plant %d (%s)' % (name, n, os.path.basename(path))
    if text.count(good) != 1: return ['%s: its text is %d times in the file' % (what, text.count(good))], 1, None
    exe = os.path.join(OUT, name, 'plant%d' % n); m = MIRRORS.get()
    try:
        m = m if isinstance(m, Mirror) else Mirror(m); m.put(path, text.replace(good, bad))
        err = build(os.path.join(m.top, 'src/x64/clean/tests/mem_review', name + '_test.cpp'), exe, m.top); m.put(path, None)
    finally: MIRRORS.put(m)
    if err: return ['%s: does not build\n%s' % (what, err)], 1, None
    return [what], 0, [x for x in run(exe) if x[1]]
def main():
    if os.name == 'nt': print('mem_review: these tests need g++ and its sanitizers (Linux); not run here'); return 0
    names = [a for a in sys.argv[1:] if not a.isdigit()]; only = {int(a) for a in sys.argv[1:] if a.isdigit()}; names = names or ([] if only else sorted(f[:-9] for f in os.listdir(HERE) if f.endswith('_test.cpp')))
    rows = [l.rstrip('\n').split('\t') for l in open(os.path.join(HERE, 'plants.tsv'), encoding='utf-8') if l.strip() and l[0] != '#']
    un = lambda s: s.replace('\\n', '\n').replace('\\t', '\t')
    names += sorted({r[0] for i, r in enumerate(rows, 1) if i in only} - set(names))
    jobs = [(test, n) for n in names] + [(plant, i, r[0], r[1], un(r[2]), un(r[3])) for i, r in enumerate(rows, 1) if (i in only if only else r[0] in names)]
    if names: lay_generated()                                               # always (7 s): a test that did not say it needs them only built after another one had made them
    for n in range(JOBS): MIRRORS.put(n)
    with ThreadPoolExecutor(JOBS) as ex: results = list(ex.map(lambda j: j[0](*j[1:]), jobs))
    while not MIRRORS.empty():
        m = MIRRORS.get()
        if isinstance(m, Mirror): shutil.rmtree(m.top, ignore_errors=True)
    failed = 0; broken = {j[1]: found for j, (_, _, found) in zip(jobs, results) if j[0] is test}
    for j, (lines, bad, found) in zip(jobs, results):
        if j[0] is plant and found is not None:                             # a test that fails without the plant, too, says nothing about the plant
            new = [x for x in found if broken[j[2]] is not None and x[0] not in broken[j[2]]]; bad = not new
            lines = [lines[0] + (' CAUGHT by "%s": %s' % new[0] if new else ' MISSED')]
        failed += bool(bad); print('\n'.join(lines)); lost = [n for n in names if not any(r[0] == n for r in rows)]
    for n in lost: print('%s: no plant in plants.tsv' % n)
    print('mem_review: %s (%d tests files, %d plants)' % ('FAILED' if failed or lost else 'PASS', len(names), len(jobs) - len(names))); return 1 if failed or lost else 0
if __name__ == '__main__': sys.exit(main())
