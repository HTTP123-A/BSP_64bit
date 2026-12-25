# toolchain.py - finds the Visual Studio compiler, the Windows SDK and git, and how many compilers may run at once
# Any Visual Studio 2022 with the C++ x64/x86 tools works (Build Tools, Community, Professional, Enterprise, any folder). Order: the folder that
# tools/setup/setup.ps1 found (tools/setup/found_tools.json, not in git), then vswhere. The same file names git when it is not on PATH.
import functools, glob, json, os, shutil, subprocess, sys
ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
@functools.lru_cache(None)
def found():
    try: return json.load(open(ROOT + '/tools/setup/found_tools.json', encoding='utf-8-sig'))
    except Exception: return {}
def _vs_dirs():
    f = found().get('vs')
    if f: yield f
    where = os.environ.get('ProgramFiles(x86)', r'C:\Program Files (x86)') + r'\Microsoft Visual Studio\Installer\vswhere.exe'
    if os.path.exists(where):
        r = subprocess.run([where, '-products', '*', '-version', '[17.0,18.0)', '-requires', 'Microsoft.VisualStudio.Component.VC.Tools.x86.x64', '-sort', '-property', 'installationPath'], capture_output=True, text=True)
        yield from (l.strip() for l in r.stdout.splitlines() if l.strip())
@functools.lru_cache(None)
def vcvars(bits):
    for vs in _vs_dirs():
        f = vs + r'\VC\Auxiliary\Build\vcvars%d.bat' % bits
        if os.path.exists(f): return f
    sys.exit('Visual Studio 2022 with the C++ x64/x86 build tools is missing (run tools\\setup\\setup.cmd, Builder)')
@functools.lru_cache(None)
def env():
    keep = ROOT + '/out/env64.json'
    if os.path.exists(keep):                                                 # the cache is used only while it belongs to the Visual Studio found now (out\ copied from another PC, VS moved or updated)
        e = json.load(open(keep)); path = e.get(next((k for k in e if k.upper() == 'PATH'), 'PATH'), '')
        vs = os.path.dirname(os.path.dirname(os.path.dirname(os.path.dirname(vcvars(64)))))
        if vs.lower() in path.lower() and any(os.path.exists(os.path.join(d, 'cl.exe')) for d in path.split(';') if d): return e
    t = subprocess.run('"%s" >nul 2>&1 && set' % vcvars(64), shell=True, capture_output=True).stdout.decode('mbcs')
    e = {a: b for a, b in (l.split('=', 1) for l in t.splitlines() if '=' in l) if a.upper() in ('PATH', 'INCLUDE', 'LIB', 'LIBPATH', 'SYSTEMROOT', 'TEMP', 'TMP', 'COMSPEC', 'PROGRAMFILES(X86)', 'WINDOWSSDKVERSION')}
    if not any(k.upper() == 'INCLUDE' for k in e): sys.exit('%s gave no compiler environment (nothing kept): run it by hand to see why' % vcvars(64))   # 24.12: an empty answer was cached in out/env64.json and broke every later step
    e['VSLANG'] = '1033'; os.makedirs(ROOT + '/out', exist_ok=True); json.dump(e, open(keep, 'w'), indent=1); return e
@functools.lru_cache(None)
def tool(name):
    e = env(); path = e[next(k for k in e if k.upper() == 'PATH')]
    f = next((p + '\\' + name for p in path.split(';') if os.path.exists(p + '\\' + name)), None)
    if not f: sys.exit('%s is not in the environment of %s: repair Visual Studio or run tools\\setup\\setup.cmd (5 tests the tools)' % (name, vcvars(64)))
    return f
def kits_root():
    if found().get('kits_root'): return found()['kits_root']
    try:
        import winreg
        for view in (winreg.KEY_WOW64_64KEY, winreg.KEY_WOW64_32KEY):
            try:
                with winreg.OpenKey(winreg.HKEY_LOCAL_MACHINE, r'SOFTWARE\Microsoft\Windows Kits\Installed Roots', 0, winreg.KEY_READ | view) as k: return winreg.QueryValueEx(k, 'KitsRoot10')[0]
            except OSError: pass
    except ImportError: pass
    return r'C:\Program Files (x86)\Windows Kits\10'
def fxc():
    ver = lambda f: tuple(int(x) for x in os.path.basename(os.path.dirname(os.path.dirname(f))).split('.') if x.isdigit())
    c = sorted(glob.glob(os.path.join(kits_root(), 'bin', '10.*', 'x64', 'fxc.exe')), key=ver)
    if not c: sys.exit('fxc.exe of the Windows SDK is missing (run tools\\setup\\setup.cmd, Builder)')
    return c[-1]
@functools.lru_cache(None)
def git():
    f = found().get('git')
    return f if f and os.path.exists(f) else (shutil.which('git') or 'git')
