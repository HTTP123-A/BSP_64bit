"""shake_relink_win.py VARIANT COMMIT [BUILD_TREE] : a Windows TEST program for the shake flights = the finished player build of BUILD_TREE (default C:/BSP/w/t4, the
Windows build B20.13c, only read) with the hull decal files of COMMIT: own/fx/hull_decals.cpp, own/ships/hits.cpp and renderer/r4core.cpp (it includes bsp_r4host.cpp)
compiled again with the flags of renderer/build.py and clean/port.py (relink_win.py's). The sources are BUILD_TREE's own commit, exported into out/, with only the decal
difference (the last t5vis in COMMIT) -> COMMIT merged onto it (git merge-tree; a conflict stops): a file of t5vis next to objects of train 4 would mix two bases. VARIANT "ref" COMMIT "-" = nothing applied.
Result: out/shake_win/VARIANT/boot.exe. Refused while the owner plays, or when a decal file of the build's commit is not the file the difference starts from."""
import glob, io, json, os, re, shutil, subprocess, sys, tarfile, time
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/'); V, COMMIT = sys.argv[1:3]; B = (sys.argv[3] if sys.argv[3:] else 'C:/BSP/w/t4').rstrip('/')
playing = lambda: subprocess.run([sys.executable, '-B', 'C:/BSP/g2d_wt/tools/build/playing.py'], capture_output=True).returncode != 1
if playing(): sys.exit('NOT STARTED: playing.py')
if shutil.disk_usage('C:/').free < 17e9: sys.exit('NOT STARTED: C: under 17 GB')
PL = B + '/out/player'; T = PL + '/' + next(d for d in os.listdir(PL) if d.startswith('tree_')); O = '%s/out/shake_win/%s' % (ROOT, V); X = O + '/src'; W = X + '/src/x64'
def state():                                                                 # the build must stand still while its objects are read (25.12: t4 was built again between two relinks)
    try: j = json.load(open(PL + '/freeze/build.json'))
    except FileNotFoundError: sys.exit('REFUSED: %s has no finished build now (a build runs there?)' % B)
    return j['commit'], j['linked'], [(os.path.getsize(f), os.path.getmtime(f)) for f in (T + '/clean/clean.lib', T + '/renderer/bsp_r4static.lib', T + '/game_core/game_core.lib', PL + '/link.rsp')]
was = state(); base = was[0]; git = lambda *a, **k: subprocess.run(['git', '-C', ROOT, *a], capture_output=True, check=True, **k).stdout
START = git('merge-base', COMMIT if COMMIT != '-' else 'HEAD', 't5vis').decode().strip()
D = 'src/x64/renderer/src/host_dx11/'; WHOLE = ['src/x64/clean/own/fx/hull_decals.cpp', 'src/x64/clean/own/fx/hull_decals.h', D + 'bsp_r4host_hulldecal.inl', D + 'hull_decal_packet.h', D + 'hull_decal_ps.hlsl']
shutil.rmtree(X, ignore_errors=True); os.makedirs(X); os.makedirs(O + '/gen/hulldecal', exist_ok=True)
with tarfile.open(fileobj=io.BytesIO(git('archive', base, 'src/x64', ':(exclude)src/x64/clean/changes', ':(exclude)src/x64/clean/tests'))) as t: t.extractall(X, filter='data')
frozen = sum(open(a, 'rb').read().replace(b'\r', b'') != open(T + '/clean/own/' + n, 'rb').read().replace(b'\r', b'') for n in ('fx/hull_decals.cpp', 'ships/hits.cpp', 'scene/scene_walk.h', 'exe/addresses.h') for a in [W + '/clean/own/' + n])
if frozen: sys.exit('REFUSED: the sources of %s are not what %s was built from (%d files)' % (base[:9], T, frozen))
if COMMIT != '-':
    names = git('diff', '--name-only', START, COMMIT, '--', 'src/x64/clean/own', 'src/x64/renderer').decode().split()
    odd = [n for n in names if n not in WHOLE and n not in [D + f for f in ('bsp_r4host.cpp', 'hull_decal_shake.h', 'hull_decal_parts.h', 'hull_decal_vs.h', 'thin_aa.inl')] + ['src/x64/renderer/build.py']]
    if odd: sys.exit('REFUSED: %s changes more than the decal files: %s' % (COMMIT, odd))
    m = subprocess.run(['git', '-C', ROOT, 'merge-tree', '--write-tree', '--merge-base=' + START, base, COMMIT], capture_output=True)
    if m.returncode: sys.exit('REFUSED: %s does not merge onto %s\n%s' % (COMMIT, base[:9], m.stdout.decode()[-1500:]))
    for n in names: os.makedirs(os.path.dirname(X + '/' + n), exist_ok=True); open(X + '/' + n, 'wb').write(git('show', m.stdout.decode().split()[0] + ':' + n))
env = dict(l.rstrip('\n').split('=', 1) for l in open(B + '/src/x64/proto/env64.txt', errors='replace') if '=' in l); P = env[next(x for x in env if x.upper() == 'PATH')].split(';')
env['TEMP'] = env['TMP'] = O.replace('/', '\\'); LOW = 0x4000 | 0x08000000; tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n)); t0 = time.time()
def run(c, cwd=T):
    if playing(): sys.exit('STOPPED: playing.py')
    r = subprocess.run(c, env=env, cwd=cwd, capture_output=True, creationflags=LOW); t = (r.stdout + r.stderr).decode('mbcs', 'replace')
    if r.returncode: sys.exit('%s rc %d\n%s' % (c[0], r.returncode, '\n'.join(l for l in t.split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)[-3000:]))
    return t
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
for e, v, h in (('PS_HullDecal', 'g_psHullDecal', 'hull_decal_ps.h'), ('PS_HullDecalParts', 'g_psHullDecalParts', 'hull_decal_parts_ps.h')): run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', e, '/Vn', v, '/Fh', O + '/gen/hulldecal/' + h, W + '/renderer/src/host_dx11/hull_decal_ps.hlsl'])
S = PL + '/src32/src'; SDK = 'E:/BSP_cold/thirdparty/dlss'; C = T + '/clean'; M = json.load(open(W + '/clean/modules.json'))
assert os.path.exists(SDK + '/include/nvsdk_ngx.h'), 'no DLSS SDK: the test program would lack what the build has'
R = ['/Z7', '/Brepro', '/O2', '/EHsc', '/W3', '/utf-8', '/MT', '/FI' + W + '/renderer/r4session.h', '/std:c++17', '/DBSP_R4_LIB', '/I' + W + '/renderer/src', '/I' + S, '/I' + S + '/modules/ocean/include', '/I' + O + '/gen', '/I' + T + '/obj/renderer/gen',
     '/DBSP_DLSS=1', '/I' + SDK + '/include', '/DBSP_DLSS_LIB="%s/lib/Windows_x86_64/x64/nvsdk_ngx_s.lib"' % SDK]
def G(n): return ['/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/we4311', '/we4302', '/Brepro', '/source-charset:.1252', '/execution-charset:.1252', '/FI' + W + '/clean/pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1',
    '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/D' + d for d in M[n].get('def', [])] + ['/I' + C + '/gen_src/' + i for i in M[n]['inc']] + ['/I' + W + '/clean', '/I' + C]
J = {'hull_decals': (W + '/clean/own/fx/hull_decals.cpp', G('hull_decals')), 'ship_hits': (W + '/clean/own/ships/hits.cpp', G('ship_hits')), 'r4core': (W + '/renderer/r4core.cpp', R + ['/bigobj'])}   # /bigobj is NOT in renderer/build.py: without it r4core.cpp + the meter ends with C1128 (more than 65279 sections); the code is the same
for n in J:                                                                  # one after the other: the main PC is shared
    t = run([tool('cl.exe'), '/nologo', '/c', J[n][0], '/Fo%s/%s.obj' % (O, n)] + J[n][1], W); print('compiled %-12s %7d bytes, warnings %d, at %.0f s' % (n, os.path.getsize('%s/%s.obj' % (O, n)), t.count(': warning '), time.time() - t0), flush=True)
def relib(lib, new, names):                                                  # the library with its members `names` exchanged
    have = [l.strip() for l in run([tool('lib.exe'), '/nologo', '/LIST', lib]).split('\n') if l.strip()]; old = [h for h in have if h.replace('/', '\\').split('\\')[-1].lower() in [n + '.obj' for n in names]]
    if len(old) != len(names): sys.exit('%s: members %s, wanted %s' % (lib, old, names))
    mid = new + '.old'; run([tool('lib.exe'), '/nologo', '/OUT:' + mid] + ['/REMOVE:' + o for o in old] + [lib]); run([tool('lib.exe'), '/nologo', '/OUT:' + new, mid] + ['%s/%s.obj' % (O, n) for n in names]); os.remove(mid)
relib(T + '/renderer/bsp_r4static.lib', O + '/bsp_r4static.lib', ['r4core']); relib(C + '/clean.lib', O + '/clean.lib', ['ship_hits', 'hull_decals']); print('libraries at %.0f s' % (time.time() - t0), flush=True)
rsp = open(PL + '/link.rsp').read().replace(PL + '/freeze', O)
for a, b in (('renderer/bsp_r4static.lib', O + '/bsp_r4static.lib'), ('clean/clean.lib', O + '/clean.lib')): assert rsp.count(a) == 1, a; rsp = rsp.replace(a, b)
open(O + '/link.rsp', 'w').write(rsp); run([tool('link.exe'), '/nologo', '@' + O + '/link.rsp'])
if state() != was: os.remove(O + '/boot.exe'); sys.exit('REFUSED: %s was built again while this program was made from it' % B)
for f in ('clean.lib', 'bsp_r4static.lib', 'boot.map', 'boot.exp', 'boot.lib', 'boot.pdb'): os.path.exists(O + '/' + f) and os.remove(O + '/' + f)
says = 'base %s + the decal files of %s' % (base[:9], 'the base' if COMMIT == '-' else git('rev-parse', '--short=9', COMMIT).decode().strip()); open(O + '/what.txt', 'w').write(says + '\n')
print('LINKED %s: %d bytes, %s, %.0f s' % (V, os.path.getsize(O + '/boot.exe'), says, time.time() - t0))
