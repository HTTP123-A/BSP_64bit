# compile_tree.py RESULT.json [J=8] - step 2, own process: compiles the merged tree with the scripts of that tree (clean/port.py, build.py), every compiler run through cache.py.
# What made the full build slow: port.py starts the compiler twice per module and knows no header files, so after a merge "all" was the only safe answer; the same system headers were read 180 times.
# Here: content cache with the headers the compiler names, one precompiled pre_x64.h per set of switches, generated parts of one module in one text as before.
import concurrent.futures, glob, hashlib, json, os, sys, time
from common import TREE, HIDDEN, IDLE, Stop, read, run, run_lock
import cache

RESULT = os.path.abspath(sys.argv[1])
WORKERS = int(dict(a.split('=') for a in sys.argv[2:]).get('J', 12 if os.environ.get('TRAIN_ALL_SLOTS') else 8))
os.chdir(TREE)
sys.path.insert(0, TREE + '\\clean')
sys.argv = ['port.py']
import port                                                                 # noqa: E402  (the module of the merged tree)

PRE = port.C + r'\pre_x64.h'
PRE_READS = [PRE] + [port.C + '\\' + n for n in ('entry.h', 'clean.h', 'asmx64.h', 'guestfn.h', 'call_check.h')] + sorted(glob.glob(TREE + r'\runtime\*.h'))
heads, heads_lock = {}, __import__('threading').Lock()


def precompiled(defines):
    """obj/pch/HASH.pch for this set of /D and code switches. (file, object) or None"""
    key = hashlib.sha1('\0'.join(defines + [str(cache.digest(p)) for p in PRE_READS]).encode()).hexdigest()[:16]
    with heads_lock:
        if key in heads:
            return heads[key]
        folder = TREE + r'\clean\obj\pch'
        os.makedirs(folder, exist_ok=True)
        source, pch, obj = (folder + '\\' + key + e for e in ('.cpp', '.pch', '.obj'))
        if not (os.path.exists(pch) and os.path.exists(obj) and os.path.exists(source + '.ok')):
            with open(source, 'w') as f:
                f.write('// precompiled pre_x64.h\n')
            with run_lock.cl():
                code, text = run([port.CL] + [d for d in defines if not d.startswith('/FI')] + ['/Yc' + PRE, '/FI' + PRE, '/Fp' + pch, '/Fo' + obj, source], cwd=TREE, env=port.env)
            if code:
                print('no precompiled header:', text[-600:], flush=True)
                heads[key] = None
                return None
            open(source + '.ok', 'w').close()
        heads[key] = (pch, obj)
        return heads[key]


def cached_cl(arguments):
    """stands in for port.cl"""
    pch = None
    if '/E' not in arguments and '/FI' + PRE in arguments:
        pch = precompiled([a for a in arguments if a[:2] != '/I' and a[:3] != '/Fo' and a[0] == '/'])
        if pch:
            arguments = ['/Yu' + PRE, '/Fp' + pch[0]] + arguments
    return cache.compile([port.CL] + arguments, port.C, port.env, PRE_READS if pch else ())


def library():
    """every module and extra source; {name: error text}"""
    port.overlay()
    port.cl = cached_cl
    os.makedirs(port.C + '/obj', exist_ok=True)
    names = list(port.MOD) + sorted({x for m in port.MOD.values() for x in m.get('extra', [])})
    bad = {}
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
        for name, _, error in pool.map(lambda n: port.extra(n) if n.endswith('.cpp') else port.build(n), names):
            if error:
                bad[name] = error
                print('FAILED', name, error[:600], flush=True)
    valid = {n + '.obj' for n in port.MOD} | {'x_' + os.path.basename(x)[:-4] + '.obj' for x in names if x.endswith('.cpp')}
    for f in glob.glob(port.C + '/obj/*.obj') + glob.glob(port.C + '/obj/mine/*.obj'):      # modules of a branch that is no longer in
        if os.path.basename(f) not in valid:
            os.remove(f)
    for f in glob.glob(port.C + '/obj/pch_*.obj'):
        os.remove(f)
    for key, p in heads.items():                                             # whoever links the modules (tests/reg.sh takes obj/*.obj) needs these too
        if p:
            cache.copy_if_changed(p[1], port.C + '/obj/pch_%s.obj' % key)
    for n in bad:                                                            # never an old object under a new name
        for f in glob.glob(port.C + '/obj/%s.obj' % n):
            os.remove(f)
    return bad


def runtime():
    """the objects of build.py (runtime, eh, imports, d3d9, patches, boot, clean); flags and file list come from build.py itself"""
    text = read(TREE + '/build.py')
    head = text[:text.index("os.makedirs('game_core/obj'")]
    space = {'__file__': TREE + '\\build.py', '__name__': 'build'}
    exec(compile(head, 'build.py', 'exec'), space)
    listing = next(l for l in text.split('\n') if l.startswith('rt=['))
    exec(listing, space)
    os.makedirs('obj/rt', exist_ok=True)
    includes = sorted(glob.glob('runtime/*.inc') + glob.glob('clean/*.inc'))

    def one(unit):
        source, obj, _ = unit
        command = [space['tool']('ml64.exe'), '/nologo', '/c', '/Fo' + obj, source] if source.endswith('.asm') else [space['tool']('cl.exe'), '/nologo', '/c', source, '/Fo' + obj] + space['HOST']
        r = cache.compile(command, TREE, space['env'], includes if source.endswith('.asm') else ())
        return source, '' if not r.returncode else (r.stdout + r.stderr).decode('mbcs', 'replace')[-1500:]
    with concurrent.futures.ThreadPoolExecutor(WORKERS) as pool:
        bad = {s: e for s, e in pool.map(one, space['rt']) if e}
    for s, e in bad.items():
        print('FAILED', s, e[:600], flush=True)
    link = next(l for l in text.split('\n') if l.startswith("L=[tool('link.exe')"))   # the link line of build.py, for link.py
    space['lib'] = 'game_core/game_core.lib'
    open('clean/clean.lib', 'ab').close()
    exec(link, space)
    return bad, space['L']


start = time.time()
bad = library()
middle = time.time()
bad_runtime, link_line = runtime()
pchs = [p[1] for p in heads.values() if p]
with open(RESULT, 'w') as f:
    json.dump(dict(bad=bad, bad_runtime=bad_runtime, link=link_line, pch=pchs, stats=cache.STATS, slowest=sorted(cache.TIMES, reverse=True)[:25], seconds=[round(middle - start), round(time.time() - middle)],
                   modules=list(port.MOD)), f, indent=1)
cache.trim()
print('modules', len(port.MOD), 'failed', len(bad) + len(bad_runtime), cache.STATS, flush=True)
