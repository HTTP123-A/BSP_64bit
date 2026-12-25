# build_rt_test_win.py : Windows build of the RT harness rt_test.cpp (no window, no SDL) with the D3D12 DXR backend rt_dxr.cpp.
#   python build_rt_test_win.py [--env ENV64.txt] [--out DIR] [--stub]
# MSVC environment: KEY=VALUE lines (default C:\BSP\w\rtwin\out\prebuilt\env64.txt). Output DIR\rt_test_win.exe (default D:\BSP_work\rtwin_tmp),
# static CRT (/MT), d3d11 + dxgi (rt_dxr.cpp loads d3d12.dll itself: a PC without D3D12 still starts and probes code 7); rt_test_win.ps1
# (the test machine's suite) is copied beside it: copy both, run  powershell -NoProfile -ExecutionPolicy Bypass -File rt_test_win.ps1
# rt_dxr.cpp missing (or --stub): "rt_dxr.cpp missing" and the harness is built against rt_vk.cpp's Windows stub (every call "unavailable")
# as DIR\rt_test_win_stub.exe, which proves only that the harness compiles.
# Shader headers that rt_dxr.cpp includes and that are not in the source tree are generated here into DIR\gen\rt (independent of build.py,
# which writes obj/renderer/gen/rt) with the commands of renderer/build.py (RECIPES below: keep them equal; an include of rt_dxr.cpp that is
# neither in the tree nor in RECIPES stops the build). One compiler at a time with the other lanes (boot/run_lock.py cl slot), idle priority.
import os, re, sys, subprocess, argparse
HERE = os.path.dirname(os.path.abspath(__file__)); X64 = os.path.normpath(os.path.join(HERE, '..', '..'))
KITS = r'C:\Program Files (x86)\Windows Kits\10\bin\10.0.26100.0\x64'
DXC, FXC = os.path.join(KITS, 'dxc.exe'), os.path.join(KITS, 'fxc.exe')
# header -> argument list, as renderer/build.py (23.12): {dxc}/{fxc} = the tool, {src} = this folder, {out} = the header
RECIPES = {
    'rt_shadow_dxil.h': ['{dxc}', '-nologo', '-T', 'cs_6_5', '-E', 'main', '-DMODE=1', '-O3', '-Vn', 'g_rtShadowDxil', '-Fh', '{out}', '{src}/rt_shade.hlsl'],
    'g_rtCsDepth.h': ['{fxc}', '/nologo', '/T', 'cs_5_0', '/O3', '/E', 'CS_Depth', '/Vn', 'g_rtCsDepth', '/Fh', '{out}', '{src}/rt_dxr_cs.hlsl'],
    'g_rtCsAlpha.h': ['{fxc}', '/nologo', '/T', 'cs_5_0', '/O3', '/E', 'CS_Alpha', '/Vn', 'g_rtCsAlpha', '/Fh', '{out}', '{src}/rt_dxr_cs.hlsl'],
}
def signedDxil(h, var):   # renderer/build.py's test: a DXBC container with a non-zero hash (validated by dxil.dll) and a DXIL part
    t = open(h, errors='replace').read(); b = bytes(int(x, 16) for x in re.findall(r'0x([0-9a-fA-F]{2})\b', t[t.find(var + '[] ='):]))
    return len(b) >= 4096 and b[:4] == b'DXBC' and any(b[4:20]) and b'DXIL' in b
ap = argparse.ArgumentParser()
ap.add_argument('--env', default=r'C:\BSP\w\rtwin\out\prebuilt\env64.txt')
ap.add_argument('--out', default=r'D:\BSP_work\rtwin_tmp')
ap.add_argument('--stub', action='store_true', help="build against rt_vk.cpp's Windows stub even when rt_dxr.cpp exists")
a = ap.parse_args()
env = dict(l.rstrip('\n').split('=', 1) for l in open(a.env, errors='replace') if '=' in l)
PATH = env[next(k for k in env if k.upper() == 'PATH')].split(';')
def tool(n):
    for p in PATH:
        if p and os.path.exists(os.path.join(p, n)): return os.path.join(p, n)
    sys.exit('not in the PATH of %s: %s' % (a.env, n))
try:
    sys.path.insert(0, os.path.join(X64, 'boot')); import run_lock; LOCK = run_lock.cl
except Exception as e:
    import contextlib; LOCK = contextlib.nullcontext; print('no run_lock (%s): compiling without the shared compiler slot' % e)
IDLE = 0x40
def sh(cmd, what):
    with LOCK(): r = subprocess.run(cmd, env=env, capture_output=True, creationflags=IDLE)
    out = (r.stdout + r.stderr).decode('mbcs', 'replace')
    if r.returncode:
        print('FAIL %s (exit %d)' % (what, r.returncode))
        e = [l for l in out.splitlines() if 'error' in l.lower()]
        print('\n'.join('   ' + l for l in e[:40]) if e else out[-3000:])
        return False
    w = [l for l in out.splitlines() if 'warning' in l.lower()]
    if w: print('WARN %s: %d warnings\n%s' % (what, len(w), '\n'.join('   ' + l for l in w[:12])))
    return True

os.makedirs(a.out, exist_ok=True)
dxr = os.path.join(HERE, 'rt_dxr.cpp'); real = os.path.exists(dxr) and not a.stub
if not os.path.exists(dxr): print('rt_dxr.cpp missing: harness built against the rt_vk.cpp Windows stub (rt_test_win_stub.exe)')
gen = os.path.join(a.out, 'gen', 'rt'); os.makedirs(gen, exist_ok=True)
srcs = [os.path.join(HERE, 'rt_test.cpp')]; incs = [HERE, gen]
if real:
    srcs.append(dxr); lines = open(dxr, encoding='utf-8', errors='replace').read().splitlines()
    for k, l in enumerate(lines):
        m = re.match(r'\s*#\s*include\s*"([^"]+)"', l)
        if not m: continue
        h = m.group(1); name = os.path.basename(h)
        if any(os.path.exists(os.path.join(d, h)) for d in (HERE, os.path.join(HERE, '..'), os.path.join(X64))): continue
        if name not in RECIPES: sys.exit('rt_dxr.cpp includes %s: not in the tree and no recipe in RECIPES (see renderer/build.py)' % h)
        dst = os.path.join(gen, name); src = os.path.join(RECIPES[name][-1].replace('{src}', HERE))
        if os.path.exists(dst) and os.path.getmtime(dst) > os.path.getmtime(src): continue
        c = [x.format(dxc=DXC, fxc=FXC, src=HERE, out=dst) for x in RECIPES[name]]
        if not os.path.exists(c[0]): sys.exit('missing ' + c[0])
        print('gen %s: %s %s' % (name, os.path.basename(c[0]), ' '.join(c[1:-3])), flush=True)
        if not sh(c, 'shader ' + name): sys.exit(1)
        if name == 'rt_shadow_dxil.h' and not signedDxil(dst, 'g_rtShadowDxil'): os.remove(dst); sys.exit('rt_shadow_dxil.h is not a signed DXIL container (dxil.dll next to dxc.exe?)')
else:
    srcs.append(os.path.join(HERE, 'rt_vk.cpp'))
exe = os.path.join(a.out, 'rt_test_win.exe' if real else 'rt_test_win_stub.exe'); obj = os.path.join(a.out, 'obj_rt_test' + ('' if real else '_stub')) + os.sep
os.makedirs(obj, exist_ok=True)
cmd = [tool('cl.exe'), '/nologo', '/O2', '/MT', '/EHsc', '/std:c++17', '/W3', '/utf-8', '/DNDEBUG', '/Zi', '/Fd' + obj + 'vc.pdb', '/Fo' + obj, '/Fe' + exe] + ['/I' + d for d in incs] + srcs + \
      ['/link', '/DEBUG', '/OPT:REF', '/OPT:ICF', 'd3d11.lib', 'dxgi.lib', 'dxguid.lib']
print('cl %s -> %s' % (' '.join(os.path.basename(s) for s in srcs), exe), flush=True)
ok = sh(cmd, 'rt_test_win')
if ok and real:   # the test machine's runner beside the exe (it runs the exe of its own folder)
    import shutil; shutil.copy2(os.path.join(HERE, 'rt_test_win.ps1'), os.path.join(a.out, 'rt_test_win.ps1'))
print(('BUILD OK ' if ok else 'BUILD FAILED ') + exe + (' (+ rt_test_win.ps1)' if ok and real else ''))
sys.exit(0 if ok else 1)
