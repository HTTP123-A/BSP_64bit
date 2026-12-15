# toolchain.py - finds the Visual Studio compiler and the Windows SDK, and how many compilers may run at once
import functools, glob, json, os, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
@functools.lru_cache(None)
def vcvars(bits):
    where = os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)') + r'\Microsoft Visual Studio\Installer\vswhere.exe'
    vs = subprocess.run([where, '-products', '*', '-latest', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-property', 'installationPath'], capture_output=True, text=True).stdout.strip()
    f = vs + r'\VC\Auxiliary\Build\vcvars%d.bat' % bits
    if not os.path.exists(f): sys.exit('Visual Studio Build Tools with C++ are missing')
    return f
@functools.lru_cache(None)
def env():
    keep = ROOT + '/out/env64.json'
    if os.path.exists(keep): return json.load(open(keep))
    t = subprocess.run('"%s" >nul 2>&1 && set' % vcvars(64), shell=True, capture_output=True).stdout.decode('mbcs')
    e = {a: b for a, b in (l.split('=', 1) for l in t.splitlines() if '=' in l) if a.upper() in ('PATH', 'INCLUDE', 'LIB', 'LIBPATH', 'SYSTEMROOT', 'TEMP', 'TMP', 'COMSPEC', 'PROGRAMFILES(X86)', 'WINDOWSSDKVERSION')}
    e['VSLANG'] = '1033'; os.makedirs(ROOT + '/out', exist_ok=True); json.dump(e, open(keep, 'w'), indent=1); return e
@functools.lru_cache(None)
def tool(name):
    e = env(); path = e[next(k for k in e if k.upper() == 'PATH')]
    return next(p + '\\' + name for p in path.split(';') if os.path.exists(p + '\\' + name))
def fxc(): return sorted(glob.glob(r'C:\Program Files (x86)\Windows Kits\10\bin\*\x64\fxc.exe'))[-1]
