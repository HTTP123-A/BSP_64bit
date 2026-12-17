# regtest.py TREE INI OUTDIR : the register test (autotrain/checks.py link_register_test + register) on a built player tree, linked with /MAP
import glob, os, subprocess, sys, concurrent.futures as F
T, INI, O = sys.argv[1], sys.argv[2], sys.argv[3]; C = T + '/clean'
os.makedirs(O + '/reg/clean', exist_ok=True)
env = dict(l.split('=', 1) for l in open(T + '/proto/env64.txt').read().split('\n') if '=' in l)
PATH = env[next(x for x in env if x.upper() == 'PATH')].split(';')
tool = lambda n: next(p + '\\' + n for p in PATH if os.path.exists(p + '\\' + n))
def one(f):
    out = O + '/reg_' + os.path.basename(f).rsplit('.', 1)[0] + '.obj'
    cmd = [tool('ml64.exe'), '/nologo', '/c', '/Fo' + out, f] if f.endswith('.asm') else [tool('cl.exe'), '/nologo', '/c', '/O2', '/GS-', '/EHsc', '/std:c++20', '/I' + C, '/I' + T + '/runtime', '/w', '/Fo' + out, f]
    r = subprocess.run(cmd, env=env, capture_output=True, creationflags=0x40)
    if r.returncode: sys.exit(f + ': ' + (r.stdout + r.stderr).decode('mbcs', 'replace')[-1500:])
    return out
# K3 thunks that sit in runtime units (k3/rebind_rt.tsv: beside REPLACE rows of clean/draw_calls.cpp etc.): the register test does not link those units, so their
# k3_/k3a_ symbols get empty stand-ins here (the test only registers rows; owners.py checks the REPLACE rows themselves)
import re
rtk = sorted({m for d in ('runtime', 'eh', 'imports', 'd3d9', 'patches', 'boot', 'clean') for f in glob.glob(T + '/' + d + '/*.cpp') for m in re.findall(r'k3a_([0-9A-F]{8}) =', open(f, encoding='latin1').read())})
open(O + '/regtest_rtk3.cpp', 'w').write('namespace x32 { struct Cpu; using Fn = void (*)(Cpu&); }\n' + ''.join('extern "C" const x32::Fn k3a_%s = nullptr; extern "C" void k3_%s(x32::Cpu&) {}\n' % (a, a) for a in rtk))
srcs = [T + '/' + f for f in ('clean/tests/regtest.cpp', 'clean/entry.cpp', 'clean/replace.cpp', 'clean/ultra_x64.cpp', 'runtime/x87.asm', 'runtime/space.asm', 'autotrain/regtest_stub.cpp')] + [os.path.dirname(os.path.abspath(__file__)).replace(chr(92), '/') + '/regtest_stub5.cpp', O + '/regtest_rtk3.cpp']
with F.ThreadPoolExecutor(4) as p: objs = list(p.map(one, srcs))
objs += sorted(f for f in glob.glob(C + '/obj/*.obj') + glob.glob(C + '/obj/pch/*.obj') if os.path.basename(f) != 'ultra_x64.obj')
exe = O + '/regtest.exe'
open(O + '/regtest.rsp', 'w').write('\n'.join('"%s"' % x for x in ['/OUT:' + exe, '/MAP:' + O + '/regtest.map', '/BASE:0x3F0000', '/FIXED', '/INCREMENTAL:NO', '/DYNAMICBASE:NO', '/OPT:NOREF,NOICF'] + objs + ['user32.lib', 'dbghelp.lib']))
r = subprocess.run([tool('link.exe'), '/nologo', '@' + O + '/regtest.rsp'], env=env, capture_output=True, creationflags=0x40)
open(O + '/link.txt', 'wb').write(r.stdout + r.stderr)
if r.returncode: sys.exit('link failed, see link.txt: ' + r.stdout.decode('mbcs', 'replace')[-1500:])
open(O + '/reg/clean/replace.ini', 'w').write(open(INI, encoding='utf-8-sig').read())
e2 = dict(os.environ, G64_INI=os.environ.get('G64_INI', 'C:/BSP/BSP_Source/config/game/bsp_ultra.ini'))
r = subprocess.run([exe, T + '/patches/HOOKS.tsv', T + '/obj/bsp_guest.exe'], cwd=O + '/reg', env=e2, capture_output=True, timeout=900)
open(O + '/out_reg.txt', 'wb').write(r.stdout + r.stderr); print('exit', r.returncode, r.stdout.decode('latin1')[-400:])
