"""run.py - offline twin tests of two rows that carry an addition of ours: the ship's step 825F20 (own/ships/motion.cpp, [realism] sub_speed) and the script
function GetBorderCross 8AF700 (own/script/placing.cpp, [scale_fire] big_map), each against the frozen translation of the exe.
  python -B src/x64/clean/tests/ship_step/run.py [GROUP ...] [--plant] [--quick] [--rounds N] [--seed N]
A group is cases_GROUP.cpp (first lines "// modules:" and "// lifted:", as tests/effects_twin; "// helpers:" = lifted, too, but not under test: no branch of
them has to be reached); it runs once per line "// run: WORD": the word goes to the
program as TWIN_KEYS (off = our key is 0: must be equal to the exe; on = our key is 1: must be the exe with our number in place of its own).
--plant also runs plants_GROUP.tsv: NAME<TAB>FILE<TAB>OLD TEXT<TAB>NEW TEXT, a wrong change of our C++ that one of the runs must catch.
"// forward: yes" = the modules call functions of the game directly (k3_00XXXXXX, own/shared/k3_direct.h): those they do not define go to x32::call.
--quick is what player.py runs: every group with 120 made-up cases (all branches are still reached; with 60 four plants slip through) and only the plants whose name starts with "* " (one per
group); the whole set, 400 cases and every plant, is run by hand when one of the functions or the translation changes: run.py --plant.
Compiler, frozen translation and image: tests/effects_twin/run.py. No game, no install. cl (Windows) and g++ (Linux): the headers of src/game are laid
out by port.py on both (out/t/ship_step/laid); a Linux host needs the tree and out/t/effects_twin/lift of a Windows run, nothing by hand."""
import concurrent.futures, glob, importlib.util, os, re, shutil, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); CLEAN = os.path.dirname(os.path.dirname(HERE))
spec = importlib.util.spec_from_file_location('effects_run', os.path.join(CLEAN, 'tests', 'effects_twin', 'run.py')); T = importlib.util.module_from_spec(spec); spec.loader.exec_module(T)
OUT = os.path.join(T.REPO, 'out', 't', 'ship_step'); JOBS = int(os.environ.get('BSP_CHECK_JOBS') or (2 if T.WIN else 16))
LAID = os.path.join(OUT, 'laid')                                           # src/game as our C++ includes it (port.py overlay), under out/: a gen_src in the source tree breaks K2 (train 2)

if T.WIN: sys.path.insert(0, os.path.join(T.REPO, 'tools', 'build')); import toolchain; toolchain.tool('cl.exe')      # once, before the threads: it writes out/env64.json


def lay(plant=False):
    """every run: a header of src/game changed since the last one must not be tested in its old form (what is unchanged is not written again)"""
    old = sorted(glob.glob(LAID + '/gen_src/modules/lua_cpp/*.h'))[:1] if plant else []
    for p in old: open(p, 'w').write('#error an old header')
    r = subprocess.run([sys.executable, '-B', '-c', 'import sys; sys.path.insert(0, sys.argv[1]); import port; port.lay(sys.argv[2]); port.overlay()', CLEAN, LAID], capture_output=True, text=True)
    if r.returncode: sys.exit('port.py overlay failed:\n' + (r.stdout + r.stderr)[-1500:])
    if any(open(p, encoding='latin1').read().startswith('#error') for p in old): sys.exit('plant an old header in %s NOT CAUGHT' % LAID)


def compile_one(src, obj):
    """as effects_twin's, with the folders of the Lua and GUI types that own/ships and own/script include"""
    dirs = [CLEAN, CLEAN + '/../runtime'] + [LAID + '/gen_src/modules' + d for d in ('/lua_cpp', '/gui', '')]
    if T.WIN: cmd = [toolchain.tool('cl.exe'), '/nologo', '/c', '/std:c++20', '/EHsc', '/O2', '/GS-', '/utf-8', '/w'] + ['/I' + d for d in dirs] + ['/Fo' + obj, src]
    elif src.endswith('.S'): cmd = ['gcc', '-c', src, '-o', obj]
    else: cmd = ['g++', '-std=c++20', '-O1', '-g1', '-w', '-pthread', '-fno-strict-aliasing', '-fnon-call-exceptions', '-include', CLEAN + '/linux/native/compat_gcc.h', '-I' + CLEAN + '/linux/boot/inc'] + ['-I' + d for d in dirs] + ['-c', src, '-o', obj]
    r = subprocess.run(cmd, env=toolchain.env() if T.WIN else None, capture_output=True)
    return None if r.returncode == 0 else '%s\n%s' % (src, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3500:])


def run(exe, word, rounds, seed):
    try: r = subprocess.run([exe, T.image(), rounds, seed], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, timeout=600, env=dict(os.environ, TWIN_KEYS=word))
    except subprocess.TimeoutExpired: return 2, 'FAIL no end after 600 s'
    return r.returncode, r.stdout


def absolute(text, module):
    """a planted copy lies elsewhere: its "x.h" that stand beside the module are named in full"""
    here = os.path.dirname(os.path.join(CLEAN, module)).replace('\\', '/')
    return re.sub(r'#include "([^"]+)"', lambda m: '#include "%s"' % (here + '/' + m[1] if os.path.exists(here + '/' + m[1]) else m[1]), text)


def forwarders(modules, to):
    """k3_ functions that the modules and the headers beside them name and do not define -> a file with one that goes through x32::call for each"""
    named, made = set(), set()
    for m in modules:
        text = open(os.path.join(CLEAN, m), encoding='utf-8').read(); here = os.path.dirname(os.path.join(CLEAN, m))
        made |= set(re.findall(r'extern "C" void k3_00([0-9A-F]{6})\(x32::Cpu& c\) \{', text))
        for h in [text] + [open(os.path.join(here, i), encoding='utf-8').read() for i in re.findall(r'#include "([^"/]+)"', text) if os.path.exists(os.path.join(here, i))]: named |= set(re.findall(r'\bk3_00([0-9A-F]{6})\b', h))
    open(to, 'w', encoding='utf-8').write('#include "%s/clean.h"\n' % CLEAN.replace('\\', '/') + ''.join('extern "C" void k3_00%s(x32::Cpu& c) { x32::call(c, 0x%s); }\n' % (v, v) for v in sorted(named - made)))


def group(name, plant, rounds, seed, quick=False):
    cases = os.path.join(HERE, 'cases_%s.cpp' % name); head = open(cases, encoding='utf-8').read()
    words = lambda key: (re.search(r'^// %s: (.*)$' % key, head, re.M) or ['', ''])[1].split()
    modules = words('modules'); d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True); lift = os.path.join(d, 'lifted.cpp')
    tested, helpers = ([v.upper().zfill(8) for v in words(k)] for k in ('lifted', 'helpers'))
    text = T.lift_file(tested + helpers); known = {m for b in T.bodies(helpers).values() for m in re.findall(r'^L_([0-9A-F]{8}):;', b, re.M)}
    text = re.sub(r'\{0x([0-9A-F]{8})u, (\d), false\}', lambda m: '{0x%su, %s, %s}' % (m[1], m[2], 'true' if m[1] in known else 'false'), text).replace('../../../runtime', CLEAN.replace('\\', '/') + '/../runtime')
    open(lift, 'w', encoding='utf-8').write(text)
    todo = [(cases, 'cases'), (lift, 'lifted')] + [(os.path.join(CLEAN, m), 'm%d' % i) for i, m in enumerate(modules)] + ([] if T.WIN else [(CLEAN + '/linux/boot/x87_linux.S', 'x87')])
    if words('forward'): forwarders(modules, os.path.join(d, 'forward.cpp')); todo.append((os.path.join(d, 'forward.cpp'), 'forward'))
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool: bad = [e for e in pool.map(lambda s: compile_one(s[0], os.path.join(d, s[1] + '.obj')), todo) if e]
    if bad: print('\n'.join(bad)); return 1
    obj = [os.path.join(d, o + '.obj') for _, o in todo]; exe = os.path.join(d, 'twin.exe'); wrong = 0
    if T.WIN:                                                              # runtime/x87.asm: the chip's own sine and cosine
        obj.append(os.path.join(d, 'x87.obj')); r = subprocess.run([toolchain.tool('ml64.exe'), '/nologo', '/c', '/Fo' + obj[-1], CLEAN + '/../runtime/x87.asm'], env=toolchain.env(), capture_output=True)
        if r.returncode: print((r.stdout + r.stderr).decode('mbcs', 'replace')[-2000:]); return 1
    loose = [] if not words('unresolved') else ['/FORCE:UNRESOLVED', '/IGNORE:4006,4088'] if T.WIN else ['-Wl,--unresolved-symbols=ignore-all']      # the rest of the module's family: calling it ends the run
    T.link(obj + loose, exe)
    for word in words('run'):
        code, out = run(exe, word, rounds, seed); print('== %s, our key %s\n%s' % (name, word, out.rstrip())); wrong |= code != 0
    if wrong or not plant: return int(wrong)
    plants = [l.rstrip('\r\n').split('\t') for l in open(os.path.join(HERE, 'plants_%s.tsv' % name), encoding='utf-8') if l.strip() and not l.startswith('#') and (l.startswith('* ') or not quick)]
    def one(ip):
        i, (what, module, old, new) = ip; p = os.path.join(d, 'plant%d' % i); os.makedirs(p, exist_ok=True); t = open(os.path.join(CLEAN, module), encoding='utf-8').read()
        if t.count(old) != 1: return what, 'text found %d times in %s' % (t.count(old), module)
        src = os.path.join(p, 'plant.cpp'); open(src, 'w', encoding='utf-8').write(absolute(t.replace(old, new), module)); e = compile_one(src, os.path.join(p, 'plant.obj'))
        if e: return what, 'does not compile: ' + e[-600:]
        T.link([os.path.join(p, 'plant.obj') if m == module else o for o, m in zip(obj, [None] * 2 + modules + [None] * 3)] + loose, os.path.join(p, 'twin.exe'))
        seen = [w for w in words('run') if (lambda r: r[0] == 1 and 'FAIL' in r[1])(run(os.path.join(p, 'twin.exe'), w, rounds, seed))]; shutil.rmtree(p, ignore_errors=True)
        return what, None if seen else 'NOT CAUGHT'
    missed = 0
    with concurrent.futures.ThreadPoolExecutor(JOBS) as pool:
        for what, bad in pool.map(one, enumerate(plants)): print('plant %-60s %s' % (what, bad or 'caught')); missed += bool(bad); sys.stdout.flush()
    print('PLANTS %s: %d of %d caught' % (name, len(plants) - missed, len(plants))); return 1 if missed or not plants else 0


def main(title='SHIP STEP TWIN'):
    a = sys.argv[1:]; lay('--plant' in a or '--quick' in a); opt = {'--rounds': '400', '--seed': '1'}; names = []; plant = quick = False
    while a:
        x = a.pop(0)
        if x == '--plant': plant = True
        elif x == '--quick': plant = quick = True; opt['--rounds'] = '120'
        elif x in opt: opt[x] = a.pop(0)
        else: names.append(x)
    os.makedirs(T.OUT, exist_ok=True); names = names or sorted(os.path.basename(p)[6:-4] for p in glob.glob(os.path.join(HERE, 'cases_*.cpp')))
    bad = [n for n in names if group(n, plant, opt['--rounds'], opt['--seed'], quick)]
    print('%s %s' % (title, 'FAILED: ' + ' '.join(bad) if bad else 'PASS (%d groups)' % len(names))); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
