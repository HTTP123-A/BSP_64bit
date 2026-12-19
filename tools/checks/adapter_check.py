# adapter_check.py - check: the live DX11 renderer must pick its GPU adapter and log it.
# Bug class (19/12): D3D11CreateDevice(nullptr, ...) lets the system choose an unspecified adapter (an iGPU on a PC with a dGPU) and nothing in the
# log says which one rendered. The live renderer (src/x64/renderer/src/host_dx11, built by tools/build/player.py) must
#   - never call D3D11CreateDevice with a null adapter (the pick-less fallback passes pick.Get(), not a literal nullptr),
#   - log the choice with "adapter: using".
#   python -B tools/checks/adapter_check.py [--root WT]     exit 0 = ok, 1 = violation
import glob, os, re, sys
ROOT = os.environ.get('BSP_WT') or os.path.abspath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
if '--root' in sys.argv: ROOT = os.path.abspath(sys.argv[sys.argv.index('--root') + 1])
bad = []; logged = False
for f in sorted(glob.glob(ROOT + '/src/x64/renderer/src/host_dx11/**/*.*', recursive=True)):
    if not f.endswith(('.cpp', '.inl', '.h')): continue
    for n, line in enumerate(open(f, encoding='utf-8', errors='replace'), 1):
        code = line.split('//')[0]
        if re.search(r'D3D11CreateDevice(AndSwapChain)?\s*\(\s*(nullptr|NULL|0)\s*,', code): bad.append('%s:%d: D3D11CreateDevice with a null adapter' % (os.path.relpath(f, ROOT), n))
        if 'adapter: using' in line: logged = True
if not logged: bad.append('no "adapter: using" log line in src/x64/renderer/src/host_dx11')
print('\n'.join(bad) if bad else 'adapter_check: ok')
sys.exit(1 if bad else 0)
