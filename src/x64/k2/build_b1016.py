# build_b1016.py - B10.16 = B10.15 (gunbot_c auto/B1015, train G24) + K2 (27,815 dead lifted functions deleted). Idle priority, run_lock compiler slot.
#   python -B k2/build_b1016.py link|pack     (from this worktree root k2b_wt)
# link: k2/gen is identical to autotrain_k2/k2/gen (k2gen.py with K2_CPP_ROOT=gunbot_c gives the same dead.txt), so game_core.lib = autotrain_k2's K2 lib;
#       clean.lib + obj/rt = copies of gunbot_c's (what G24 linked); link line = G24's link.rsp with OUT/PDB/MAP -> train G25 freeze; cwd = this worktree.
# pack: freeze gets G24's bsp_guest.exe, bsp_r4.dll, analysis and G24's bin/clean/replace.ini byte for byte; make_package.py from this tree, + G24's setup/,
#       then playercheck/twicecheck of autotrain/obj. Nothing installed.
import ctypes, hashlib, os, shutil, subprocess, sys, time, re
ctypes.windll.kernel32.SetPriorityClass(ctypes.windll.kernel32.GetCurrentProcess(), 0x40)
W = os.path.dirname(os.path.dirname(os.path.abspath(__file__))).replace('\\', '/'); SUB = os.path.dirname(W)
AT = SUB + '/autotrain'; GB = SUB + '/gunbot_c'; G24 = AT + '/obj/trains/G24'; N = 'G25'; D = AT + '/obj/trains/' + N; F = D + '/freeze'
os.chdir(W); sys.path.insert(0, AT + '/boot'); import run_lock
env = dict(l.rstrip('\n').split('=', 1) for l in open(W + '/proto/env64.txt', errors='replace') if '=' in l)
P = env[next(x for x in env if x.upper() == 'PATH')].split(';'); tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n))
say = lambda *a: print(time.strftime('%d.%m %H:%M:%S'), *a, flush=True)
sha = lambda p: hashlib.sha256(open(p, 'rb').read()).hexdigest()
step = sys.argv[1]
if step == 'link':
    os.makedirs(W + '/game_core', exist_ok=True); os.makedirs(W + '/obj/rt', exist_ok=True); os.makedirs(F, exist_ok=True)
    shutil.copy2(SUB + '/autotrain_k2/game_core/game_core.lib', W + '/game_core/game_core.lib')
    shutil.copy2(GB + '/clean/clean.lib', W + '/clean/clean.lib')
    for n in os.listdir(GB + '/obj/rt'): shutil.copy2(GB + '/obj/rt/' + n, W + '/obj/rt/' + n)
    line = open(G24 + '/link.rsp').read().split('\n')
    line = [re.sub(r'^"/(OUT|PDB|MAP):[^"]*"', lambda m: '"/%s:%s/boot.%s"' % (m[1], F, {'OUT': 'exe', 'PDB': 'pdb', 'MAP': 'map'}[m[1]]), x) for x in line]
    open(D + '/link.rsp', 'w').write('\n'.join(line)); say('link inputs ready; lib md5 game_core', hashlib.md5(open(W + '/game_core/game_core.lib', 'rb').read()).hexdigest())
    t = time.time()
    with run_lock.cl():
        r = subprocess.run([tool('link.exe'), '/nologo', '@' + D + '/link.rsp'], cwd=W, env=env, capture_output=True, creationflags=0x40 | 0x08000000)
    out = '\n'.join(l for l in (r.stdout + r.stderr).decode('mbcs', 'replace').split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)
    open(D + '/link.txt', 'w').write(out); say('link exit %d in %d s' % (r.returncode, time.time() - t), out.strip()[-1500:])
    if r.returncode: sys.exit('B10.16 STOP link')
    for n in ('bsp_guest.exe', 'bsp_r4.dll'): shutil.copy2(G24 + '/freeze/' + n, F + '/' + n)
    shutil.copy2(G24 + '/BSP64/bin/clean/replace.ini', F + '/replace.ini')
    shutil.copytree(G24 + '/freeze/analysis', F + '/analysis', dirs_exist_ok=True)
    shutil.copy2(G24 + '/switches.ini', D + '/switches.ini')
    open(F + '/SHA256.txt', 'w').write(''.join('%s *%s\n' % (sha(F + '/' + n), n) for n in ('boot.exe', 'boot.pdb', 'bsp_guest.exe', 'bsp_r4.dll', 'replace.ini')))
    say('B10.16 boot.exe md5 %s, %d bytes' % (hashlib.md5(open(F + '/boot.exe', 'rb').read()).hexdigest(), os.path.getsize(F + '/boot.exe')))
if step == 'pack':
    p = subprocess.run([sys.executable, '-B', 'package/make_package.py', '--name', 'B10.16', '--freeze', F], cwd=W, capture_output=True, text=True, creationflags=0x40)
    print(p.returncode, (p.stdout + p.stderr)[-900:])
    if p.returncode: sys.exit('make_package failed')
    if os.path.isdir(D + '/BSP64'): sys.exit('BSP64 exists already: ' + D)
    shutil.copytree(W + '/obj/pkg/BSP64', D + '/BSP64'); shutil.copytree(G24 + '/BSP64/setup', D + '/BSP64/setup')
    a, b = G24 + '/BSP64/bin/clean/replace.ini', D + '/BSP64/bin/clean/replace.ini'
    print('replace.ini byte-identical to G24:', open(a, 'rb').read() == open(b, 'rb').read())
    os.chdir(AT)
    c = subprocess.run([sys.executable, '-B', 'obj/playercheck.py', N]); print('playercheck rc', c.returncode)
    t = subprocess.run([sys.executable, '-B', 'obj/twicecheck.py', F + '/replace.ini']); print('twicecheck rc', t.returncode)
    print('PACKAGE', D + '/BSP64')
