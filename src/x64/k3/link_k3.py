# link_k3.py - link check of K3 batch 1 on top of B10.16 (G25). Writes only k3/ in this worktree; nothing packed, nothing installed.
#   python -B k3/link_k3.py      (after  J=8 python -B clean/port.py build $(cat k3/modules_touched.txt))
# clean lib = this tree's clean/clean.lib (= G24/G25's) with the recompiled members swapped (lib /REMOVE + add), replace.obj = k3/obj/replace.obj,
# game_core = the K2 lib, link line = G25's link.rsp with OUT/PDB/MAP -> k3/link/.
import ctypes, os, re, subprocess, sys, time, hashlib
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))); SUB = os.path.dirname(W); K = W + '\\k3'; O = K + '\\link'
os.chdir(W); sys.path.insert(0, SUB + '\\autotrain\\boot'); import run_lock
env = dict(l.rstrip('\n').split('=', 1) for l in open(W + '\\proto\\env64.txt', errors='replace') if '=' in l)
P = env[next(x for x in env if x.upper() == 'PATH')].split(';'); tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n))
BASE = '--base' in sys.argv            # measuring: the same modules recompiled WITHOUT K3 (../k3base_wt), replace.obj of G25 -> k3/link_base
if BASE: O = K + '\\link_base'
LIST = os.environ.get('K3_LIST', K + '\\modules_touched.txt')     # batch 2: K3_LIST=k3/modules_b2.txt K3_OUT=k3/link_b2
if os.environ.get('K3_OUT'): O = os.path.abspath(os.environ['K3_OUT'])
OBJ = (SUB + '\\k3base_wt' if BASE else W) + '\\clean\\obj\\'
os.makedirs(O, exist_ok=True)
mods = [l.strip() for l in open(LIST) if l.strip() and not (BASE and l.strip() == 'k3_direct')]
mem = [l.strip() for l in subprocess.run([tool('lib.exe'), '/nologo', '/list', W + '\\clean\\clean.lib'], env=env, capture_output=True).stdout.decode('mbcs').split('\n') if l.strip()]
byname = {os.path.basename(m).lower(): m for m in mem}
rem = [byname[(n + '.obj').lower()] for n in mods if (n + '.obj').lower() in byname]
new = [n for n in mods if (n + '.obj').lower() not in byname]
print('members %d, swapped %d, new %s' % (len(mem), len(rem), new))
open(O + '\\lib.rsp', 'w').write('\n'.join(['"%s"' % (W + '\\clean\\clean.lib')] + ['"/REMOVE:%s"' % r for r in rem] + ['"%s"' % (OBJ + n + '.obj') for n in mods]))
r = subprocess.run([tool('lib.exe'), '/nologo', '/OUT:' + O + '\\clean_k3.lib', '@' + O + '\\lib.rsp'], env=env, capture_output=True, creationflags=0x40)
print('lib', r.returncode, r.stdout.decode('mbcs', 'replace')[-600:])
if r.returncode: sys.exit(1)
line = open(SUB + '\\autotrain\\obj\\trains\\G25\\link.rsp').read().split('\n')
line = [re.sub(r'^"/(OUT|PDB|MAP):[^"]*"', lambda m: '"/%s:%s\\boot.%s"' % (m[1], O, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in line]
line = [('"%s\\k3\\obj\\%s.obj"' % (W, x[8:-5])) if x in ('"obj/rt/replace.obj"', '"obj/rt/count_calls.obj"') and not BASE else ('"/WHOLEARCHIVE:%s\\clean_k3.lib"' % O) if x == '"/WHOLEARCHIVE:clean/clean.lib"' else x for x in line]
open(O + '\\link.rsp', 'w').write('\n'.join(line))
t = time.time()
with run_lock.cl():
    r = subprocess.run([tool('link.exe'), '/nologo', '@' + O + '\\link.rsp'], cwd=W, env=env, capture_output=True, creationflags=0x40 | 0x08000000)
out = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
open(O + '\\link.txt', 'w').write(out); print('link exit %d in %d s' % (r.returncode, time.time() - t), out.strip()[-2000:])
if not r.returncode: print('boot.exe md5', hashlib.md5(open(O + '\\boot.exe', 'rb').read()).hexdigest(), os.path.getsize(O + '\\boot.exe'))
