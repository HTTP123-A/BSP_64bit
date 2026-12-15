# selftest.py - checks in seconds that the build tools of this PC work, before a build of an hour:
#   python -B tools/setup/selftest.py          (setup.cmd option 5, setup.ps1 -SelfTest, and setup.ps1 before it builds)
# Uses the same search as the build (tools/build/toolchain.py: tools/setup/found_tools.json, then vswhere). Works in out/selftest only.
# Steps: Python + capstone, Visual Studio x64 environment, cl + link + run a tiny C++ program, ml64, the 32-bit compiler (vcvars32, as
# tools/lifter/patches/image.py uses it), fxc with a tiny shader, git. Log: out/logs/selftest_<time>.log. Exit code 0 = all passed.
import os, subprocess, sys, time, traceback
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
sys.path.insert(0, os.path.join(ROOT, 'tools', 'build'))
W = os.path.join(ROOT, 'out', 'selftest'); os.makedirs(W, exist_ok=True); os.makedirs(os.path.join(ROOT, 'out', 'logs'), exist_ok=True)
LOG = os.path.join(ROOT, 'out', 'logs', 'selftest_%s.log' % time.strftime('%Y%m%d_%H%M%S'))
log = open(LOG, 'w', encoding='utf-8')
def say(t):
    print(t, flush=True); log.write(t + '\n'); log.flush()
def run(cmd, env=None, shell=False):
    r = subprocess.run(cmd, env=env, shell=shell, cwd=W, capture_output=True)
    out = (r.stdout + r.stderr).decode('mbcs', 'replace').strip()
    return r.returncode, out
results = []
def step(name, fn):
    t = time.time(); say('  checking %s ...' % name)
    try: detail = fn() or ''; ok = True
    except Exception as e: detail = str(e) or traceback.format_exc(); ok = False
    results.append(ok); say('    %s  %s (%.1f s)%s' % ('PASS' if ok else 'FAIL', name, time.time() - t, ('\n      ' + detail.replace('\n', '\n      ')) if detail else ''))
    return ok
def need(code, out, what):
    if code: raise RuntimeError('%s failed (exit %s):\n%s' % (what, code, out[-3000:]))
    return out

say('BSP64 self-test of the build tools, %s' % time.strftime('%Y-%m-%d %H:%M:%S'))
say('  Python %s (%s)' % (sys.version.split()[0], sys.executable))
def py():
    if sys.version_info < (3, 12): raise RuntimeError('Python 3.12 or newer is needed')
    import capstone
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); i = next(md.disasm(b'\x55', 0x401000))
    if i.mnemonic != 'push': raise RuntimeError('capstone disassembled 55 as %s' % i.mnemonic)
    return 'capstone %s works' % capstone.__version__
step('Python and capstone', py)
import toolchain
E = {}
def vsenv():
    f = toolchain.vcvars(64)
    keep = os.path.join(ROOT, 'out', 'env64.json')
    e = toolchain.env()
    path = e[next(k for k in e if k.upper() == 'PATH')]
    vs = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(f))))
    if not any(os.path.exists(os.path.join(d, 'cl.exe')) for d in path.split(';') if d):
        raise RuntimeError('%s gave no C++ environment (cl.exe not found): repair Visual Studio (Visual Studio Installer, Repair) or run setup.cmd, Builder' % f)
    E.update(e)
    return 'Visual Studio %s, Windows SDK %s, environment cached in %s' % (vs, e.get('WindowsSDKVersion', e.get('WINDOWSSDKVERSION', '?')).strip('\\'), os.path.relpath(keep, ROOT))
if step('Visual Studio x64 environment (vcvars64)', vsenv):
    def cpp():
        open(os.path.join(W, 't.cpp'), 'w').write('#include <cstdio>\n#include <vector>\n#include <windows.h>\nint main(){ std::vector<int> v{1,2,3}; std::printf("selftest %d\\n", (int)v.size()); return GetCurrentProcessId() ? 0 : 1; }\n')
        cl = toolchain.tool('cl.exe')
        out = need(*run([cl, '/nologo', '/c', '/O2', '/EHsc', '/std:c++20', '/MT', 't.cpp', '/Fot.obj'], env=E), 'cl')
        need(*run([toolchain.tool('link.exe'), '/nologo', 't.obj', '/OUT:t.exe', 'user32.lib'], env=E), 'link')
        out = need(*run([os.path.join(W, 't.exe')]), 'running the test program')
        if 'selftest 3' not in out: raise RuntimeError('the test program printed: ' + out)
        return 'cl %s: compiled, linked and ran a C++20 program' % os.path.dirname(cl)
    step('C++ compiler and linker (x64)', cpp)
    def asm():
        open(os.path.join(W, 't.asm'), 'w').write('.code\nselftest proc\n  xor eax, eax\n  ret\nselftest endp\nend\n')
        need(*run([toolchain.tool('ml64.exe'), '/nologo', '/c', '/Fot_asm.obj', 't.asm'], env=E), 'ml64')
        return 'ml64 assembled a file'
    step('assembler (ml64)', asm)
def x86():
    f = toolchain.vcvars(32)
    open(os.path.join(W, 't32.cpp'), 'w').write('extern "C" int __cdecl selftest32(int a){ return a + 1; }\n')
    open(os.path.join(W, 't32.cmd'), 'w').write('@echo off\nset VSLANG=1033\ncall "%s" >nul 2>&1\ncd /d "%s"\ncl /nologo /c /O1 /GS- /arch:SSE2 /std:c++17 t32.cpp /Fot32.obj\n' % (f, W))
    need(*run(['cmd', '/c', os.path.join(W, 't32.cmd')]), '32-bit cl (vcvars32)')
    return '32-bit compiler from %s' % f
step('32-bit compiler (vcvars32, for the patch stubs)', x86)
def fxc():
    f = toolchain.fxc()
    open(os.path.join(W, 't.hlsl'), 'w').write('float4 main(float4 p : SV_Position) : SV_Target { return p * 0.5; }\n')
    need(*run([f, '/nologo', '/T', 'ps_5_0', '/O3', '/E', 'main', '/Fo', 't.cso', 't.hlsl']), 'fxc')
    return 'fxc %s compiled a ps_5_0 shader' % f
step('shader compiler (fxc)', fxc)
def git():
    g = toolchain.git()
    out = need(*run([g, '-C', ROOT, 'rev-parse', '--short', 'HEAD']), 'git rev-parse')
    return 'git %s, commit %s' % (g, out.splitlines()[-1] if out else '?')
step('git', git)
bad = results.count(False)
say('  %s: %d of %d checks passed. Log: %s' % ('SELF-TEST PASS' if not bad else 'SELF-TEST FAIL', len(results) - bad, len(results), LOG))
log.close(); sys.exit(1 if bad else 0)
