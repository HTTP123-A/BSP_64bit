"""relink_win.py [BUILD_TREE] : a Windows TEST program = the finished player build of BUILD_TREE (default C:/BSP/w/t3prep, only read; it must be the branch's base) with this
branch's three units compiled again (renderer/r4core.cpp, own/ships/hits.cpp, own/fx/hull_decals.cpp), the same flags as renderer/build.py and clean/port.py. No full build.
Result: out/hulldecal_win/boot.exe. Refused while the owner plays, or when the branch changes a unit this list does not know."""
import json, os, re, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/'); B = (sys.argv[1] if sys.argv[1:] else 'C:/BSP/w/t3prep').rstrip('/')
if subprocess.run([sys.executable, '-B', 'C:/BSP/g2d_wt/tools/build/playing.py'], capture_output=True).returncode != 1: sys.exit('NOT STARTED: playing.py')
PL = B + '/out/player'; T = PL + '/' + next(d for d in os.listdir(PL) if d.startswith('tree_')); W = ROOT + '/src/x64'; O = ROOT + '/out/hulldecal_win'; os.makedirs(O + '/gen/hulldecal', exist_ok=True)
base = json.load(open(PL + '/freeze/build.json'))['commit']
git = lambda *a: subprocess.run(['git', '-C', ROOT, *a], capture_output=True, text=True, check=True).stdout.split('\n')
KNOWN = r'src/x64/renderer/src/host_dx11/(hull_decal_(packet|parts|shake)\.h|hull_decal_ps\.hlsl|bsp_r4host_hulldecal\.inl|bsp_r4host\.cpp)|src/x64/renderer/build\.py|src/x64/clean/own/(fx/hull_decals\.(cpp|h)|ships/hits\.cpp|shared/exe_fields\.h|menu/options/video_model\.h)|src/x64/clean/tests/.*|src/x64/clean/modules\.json|tools/.*|docs/.*|config/.*|'
odd = [f for f in git('diff', '--name-only', base) if not re.fullmatch(KNOWN, f)]
if odd: sys.exit('REFUSED: changed since %s and not in the list: %s' % (base[:9], odd))
env = dict(l.rstrip('\n').split('=', 1) for l in open(B + '/src/x64/proto/env64.txt', errors='replace') if '=' in l); P = env[next(x for x in env if x.upper() == 'PATH')].split(';')
env['TEMP'] = env['TMP'] = O.replace('/', '\\'); LOW = 0x4000 | 0x08000000; tool = lambda n: next(p + '\\' + n for p in P if os.path.exists(p + '\\' + n)); t0 = time.time()
def run(c, cwd=T):
    r = subprocess.run(c, env=env, cwd=cwd, capture_output=True, creationflags=LOW); t = (r.stdout + r.stderr).decode('mbcs', 'replace')
    if r.returncode: sys.exit('%s rc %d\n%s' % (c[0], r.returncode, '\n'.join(l for l in t.split('\n') if 'LNK4281' not in l and 'LNK4254' not in l)[-3000:]))
    return t
import glob
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
for e, v, o in (('PS_HullDecal', 'g_psHullDecal', 'hull_decal_ps.h'), ('PS_HullDecalParts', 'g_psHullDecalParts', 'hull_decal_parts_ps.h')): run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', e, '/Vn', v, '/Fh', O + '/gen/hulldecal/' + o, W + '/renderer/src/host_dx11/hull_decal_ps.hlsl'])
S = PL + '/src32/src'; SDK = 'E:/BSP_cold/thirdparty/dlss'; C = T + '/clean'; M = json.load(open(W + '/clean/modules.json'))   # the branch's own list: a missing include folder fails here, not in the train build
assert os.path.exists(SDK + '/include/nvsdk_ngx.h'), 'no DLSS SDK: the test program would lack what the build has'
R = ['/Z7', '/Brepro', '/O2', '/EHsc', '/W3', '/utf-8', '/MT', '/FI' + W + '/renderer/r4session.h', '/std:c++17', '/DBSP_R4_LIB', '/I' + W + '/renderer/src', '/I' + S, '/I' + S + '/modules/ocean/include', '/I' + O + '/gen', '/I' + T + '/obj/renderer/gen',
     '/DBSP_DLSS=1', '/I' + SDK + '/include', '/DBSP_DLSS_LIB="%s/lib/Windows_x86_64/x64/nvsdk_ngx_s.lib"' % SDK]
def G(n): return ['/O2', '/GS-', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/we4311', '/we4302', '/Brepro', '/source-charset:.1252', '/execution-charset:.1252', '/FI' + W + '/clean/pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1',
    '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/D' + d for d in M[n].get('def', [])] + ['/I' + C + '/gen_src/' + i for i in M[n]['inc']] + ['/I' + W + '/clean', '/I' + C]
J = {'r4core': (W + '/renderer/r4core.cpp', R), 'ship_hits': (W + '/clean/own/ships/hits.cpp', G('ship_hits')), 'hull_decals': (W + '/clean/own/fx/hull_decals.cpp', G('hull_decals'))}
with ThreadPoolExecutor(3) as p: list(p.map(lambda n: run([tool('cl.exe'), '/nologo', '/c', J[n][0], '/Fo%s/%s.obj' % (O, n)] + J[n][1], W), J))
print('compiled %.0f s' % (time.time() - t0), flush=True)
def relib(lib, new, names):   # the library with its members `names` exchanged
    have = [l.strip() for l in run([tool('lib.exe'), '/nologo', '/LIST', lib]).split('\n') if l.strip()]; old = [h for h in have if h.replace('/', '\\').split('\\')[-1].lower() in [n + '.obj' for n in names]]
    if len(old) != len(names): sys.exit('%s: members %s, wanted %s' % (lib, old, names))
    mid = new + '.old'; run([tool('lib.exe'), '/nologo', '/OUT:' + mid] + ['/REMOVE:' + o for o in old] + [lib]); run([tool('lib.exe'), '/nologo', '/OUT:' + new, mid] + ['%s/%s.obj' % (O, n) for n in names]); os.remove(mid)
with ThreadPoolExecutor(2) as p: list(p.map(lambda a: relib(*a), ((T + '/renderer/bsp_r4static.lib', O + '/bsp_r4static.lib', ['r4core']), (C + '/clean.lib', O + '/clean.lib', ['ship_hits', 'hull_decals']))))
rsp = open(PL + '/link.rsp').read().replace(PL + '/freeze', O)
for a, b in (('renderer/bsp_r4static.lib', O + '/bsp_r4static.lib'), ('clean/clean.lib', O + '/clean.lib')): assert rsp.count(a) == 1, a; rsp = rsp.replace(a, b)
open(O + '/link.rsp', 'w').write(rsp); run([tool('link.exe'), '/nologo', '@' + O + '/link.rsp'])
os.remove(O + '/clean.lib'); os.remove(O + '/boot.map') if os.path.exists(O + '/boot.map') else 0
print('LINKED %d bytes, base %s + %s, %.0f s' % (os.path.getsize(O + '/boot.exe'), base[:9], git('rev-parse', '--short=9', 'HEAD')[0], time.time() - t0))
