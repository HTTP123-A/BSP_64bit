# build_k2.py - builds the K2 boot.exe in THIS worktree only (idle priority, at most 8 compilers, PC-wide compiler slots of run_lock respected).
#   python -B k2/build_k2.py [all|core|tree|link]      (from the worktree root; run k2/k2gen.py first)
# tree : clean modules + runtime objects exactly as ad7c's train does (autotrain/compile_tree.py), but with a private compiler cache k2/cache
#        (the shared autotrain/obj/cache is neither read nor written)
# core : k2/gen/*.cpp -> k2/obj/*.obj -> game_core/game_core.lib (flags of the lead's build.py: -O1 -GS- -EHsc -std:c++20 -Iruntime -w, g_table -Od)
# link : clean.lib (clean/port.py lib) + the link line of build.py -> k2/freeze/boot.exe|pdb|map; bsp_guest.exe, bsp_r4.dll, replace.ini, analysis
#        copied from B10.11 (autotrain/obj/trains/G17/freeze), SHA256.txt written
import concurrent.futures as CF, ctypes, glob, hashlib, json, os, shutil, subprocess, sys, time
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); SUB = os.path.dirname(W)
AT = SUB + '\\autotrain'; G17 = AT + '\\obj\\trains\\G17\\freeze'; K = W + '\\k2'; J = 8
os.chdir(W); sys.path.insert(0, AT + '\\boot'); import run_lock   # autotrain's: obj/locks = the PC-wide compiler slots
env = dict(l.rstrip('\n').split('=', 1) for l in open(W + '\\proto\\env64.txt', errors='replace') if '=' in l); P = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n))
say = lambda *a: print(time.strftime('%d.%m %H:%M:%S'), *a, flush=True)
step = sys.argv[1] if len(sys.argv) > 1 else 'all'

def tree():
    ct = AT + '\\autotrain\\compile_tree.py'
    boot = ("import sys; sys.path.insert(0, r'%s\\autotrain'); import common; common.CACHE = r'%s\\cache'; "
            "sys.argv = [r'%s', r'%s\\compile.json', 'J=%d']; exec(compile(open(sys.argv[0]).read(), sys.argv[0], 'exec'), {'__name__': '__main__', '__file__': sys.argv[0]})") % (AT, K, ct, K, J)
    t = time.time(); r = subprocess.run([sys.executable, '-B', '-c', boot], env=dict(os.environ, TRAIN_TREE=W.replace('\\', '/'), PYTHONPATH=AT + '\\autotrain'), capture_output=True, text=True, creationflags=0x40)
    open(K + '\\compile.txt', 'w').write(r.stdout + r.stderr)
    say('tree: %d s, exit %d,' % (time.time() - t, r.returncode), (r.stdout + r.stderr).strip().split('\n')[-1][:300])
    res = json.load(open(K + '\\compile.json'))
    if res['bad'] or res['bad_runtime']: sys.exit('K2 STOP: does not compile: %s' % (list(res['bad']) + list(res['bad_runtime'])))

def core():
    os.makedirs(K + '\\obj', exist_ok=True)
    src = sorted(glob.glob(K + '\\gen\\*.cpp')); [os.remove(o) for o in glob.glob(K + '\\obj\\*.obj') if os.path.basename(o)[:-4] + '.cpp' not in map(os.path.basename, src)]
    def one(f):
        o = K + '\\obj\\' + os.path.basename(f)[:-4] + '.obj'
        if os.path.exists(o) and os.path.getmtime(o) > max(os.path.getmtime(f), os.path.getmtime(W + '\\runtime\\x32lift.h')): return f, 0, 0
        fl = ['-Od' if f.endswith('g_table.cpp') else '-O1', '-GS-', '-EHsc', '-std:c++20', '-Iruntime', '-w']
        with run_lock.cl():
            t = time.time(); r = subprocess.run([tool('cl.exe'), '/nologo', '/c', f, '/Fo' + o + '.new'] + fl + (['/bigobj'] if f.endswith('g_k2dead.cpp') else []), env=env, capture_output=True, creationflags=0x40 | 0x08000000)
        if r.returncode: return f, 2, (r.stdout + r.stderr).decode('mbcs', 'replace')[-800:]
        os.replace(o + '.new', o); return f, 1, time.time() - t
    t = time.time()
    with CF.ThreadPoolExecutor(J) as p: res = list(p.map(one, src))
    bad = [(f, e) for f, k, e in res if k == 2]
    say('core: %d compiled, %d up to date, %d failed, %d s' % (sum(k == 1 for _, k, _ in res), sum(k == 0 for _, k, _ in res), len(bad), time.time() - t))
    if bad: sys.exit('K2 STOP: ' + '\n'.join('%s %s' % b for b in bad[:5]))
    os.makedirs(W + '\\game_core', exist_ok=True)
    open(K + '\\core_lib.rsp', 'w').write('\n'.join('"%s"' % (K + '\\obj\\' + os.path.basename(f)[:-4] + '.obj') for f in src))
    r = subprocess.run([tool('lib.exe'), '/nologo', '/OUT:' + W + '\\game_core\\game_core.lib', '@' + K + '\\core_lib.rsp'], env=env, capture_output=True, creationflags=0x40)
    if r.returncode: sys.exit('K2 STOP lib: ' + r.stdout.decode('mbcs', 'replace')[-800:])
    say('game_core.lib: %d members, %d bytes' % (len(src), os.path.getsize(W + '\\game_core\\game_core.lib')))

def link():
    r = subprocess.run([sys.executable, '-B', 'clean/port.py', 'lib', 'clean.lib'], cwd=W, capture_output=True, text=True, creationflags=0x40)
    say('clean.lib:', r.returncode, (r.stdout + r.stderr).strip()[-300:])
    if r.returncode: sys.exit('K2 STOP clean.lib')
    res = json.load(open(K + '\\compile.json')); F = K + '\\freeze'; os.makedirs(F, exist_ok=True)
    import re
    line = [re.sub(r'^/(OUT|PDB|MAP):.*', lambda m: '/%s:%s\\boot.%s' % (m[1], F, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in res['link'][2:]] + res['pch']
    open(K + '\\link.rsp', 'w').write('\n'.join('"%s"' % x for x in line))
    t = time.time()
    with run_lock.cl():
        r = subprocess.run([res['link'][0], '/nologo', '@' + K + '\\link.rsp'], cwd=W, env=env, capture_output=True, creationflags=0x4000 | 0x08000000)
    out = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    open(K + '\\link.txt', 'w').write(out)
    say('link: exit %d in %d s' % (r.returncode, time.time() - t), out.strip()[-1500:])
    if r.returncode: sys.exit('K2 STOP link')
    for n in ('bsp_guest.exe', 'bsp_r4.dll', 'replace.ini'): shutil.copy2(G17 + '\\' + n, F + '\\' + n)
    shutil.copytree(G17 + '\\analysis', F + '\\analysis', dirs_exist_ok=True)
    sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
    open(F + '\\SHA256.txt', 'w').write(''.join('%s *%s\n' % (sha(F + '\\' + n), n) for n in ('boot.exe', 'boot.pdb', 'bsp_guest.exe', 'bsp_r4.dll', 'replace.ini')))
    say('K2 boot.exe %s, %d bytes' % (sha(F + '\\boot.exe')[:12], os.path.getsize(F + '\\boot.exe')))

if step in ('all', 'tree'): tree()
if step in ('all', 'core'): core()
if step in ('all', 'link'): link()
say('K2 BUILD DONE' if step == 'all' else 'step %s done' % step)
