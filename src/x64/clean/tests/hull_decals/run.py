# run.py - builds and runs hull_decals_test.cpp: as it is (must pass) and with each plant /DHULL_DECALS_PLANT=1..5 (each must fail); then compiles
# the decal pixel shader with fxc (it must build; its size is printed) and checks that the shader, the host and the packet agree on the layout.
#   python -B src/x64/clean/tests/hull_decals/run.py           (no game, no GPU)
# Plants: 1 world-space mark (game), 2 no cap, 3 world-space draw (renderer), 4 random places, 5 soot without fire.
import glob, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
HOST = os.path.join(REPO, 'src', 'x64', 'renderer', 'src', 'host_dx11')
PLANTS = {1: 'world-space mark', 2: 'no cap', 3: 'world-space draw', 4: 'random places', 5: 'soot without fire'}
OUT = os.environ.get('HULL_DECALS_OUT') or os.path.join(C, 'obj', 't')
def build_and_run(plant, extra=()):
    out = os.path.join(OUT, 'hull_decals_%d' % plant); os.makedirs(out, exist_ok=True); exe = os.path.join(out, 'hull_decals_test.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++17', '/EHsc', '/fp:precise', '/W3', '/DHULL_DECALS_PLANT=%d' % plant, *extra, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, 'hull_decals_test.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('hull_decals: FAILED' if code is not None else 'hull_decals: build failed')
code, text = build_and_run(9, ('/FIwindows.h',))
if code != 0: sys.exit('hull_decals: does not build or pass with windows.h included first')
print('hull_decals: builds and passes with windows.h included first')
for plant, what in PLANTS.items():
    code, text = build_and_run(plant)
    if code == 0 or code is None: print(text.strip()); sys.exit('hull_decals: plant %d (%s) was NOT caught' % (plant, what))
    print('hull_decals: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
# the shader: builds, and its constant layout is the host's
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
asm = os.path.join(OUT, 'hull_decal_ps.asm')
r = subprocess.run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', 'PS_HullDecal', '/Fc', asm, os.path.join(HOST, 'hull_decal_ps.hlsl')], capture_output=True)
if r.returncode: print((r.stdout + r.stderr).decode('mbcs', 'replace')[-2000:]); sys.exit('hull_decals: the pixel shader does not build')
a = open(asm, errors='replace').read(); n = re.search(r'Approximately (\d+) instruction slots', a)
hl = open(os.path.join(HOST, 'hull_decal_ps.hlsl'), encoding='utf-8').read(); inl = open(os.path.join(HOST, 'bsp_r4host_hulldecal.inl'), encoding='utf-8').read()
pk = open(os.path.join(HOST, 'hull_decal_packet.h'), encoding='utf-8').read()
most = int(re.search(r'kMostPerShip = (\d+)', pk)[1])
agree = [('register(b8)' in hl and 'register(b9)' in hl and 'PSSetConstantBuffers(8, 2' in inl, 'cbuffers at b8 / b9 in the shader and the host'),
         ('gD[%d * 3]' % most in hl and 'kMostPerShip * 3' in inl, 'the decal list holds kMostPerShip x 3 registers on both sides'),
         ('static_assert(sizeof cbd == 112' in inl and hl.count('float4') >= 4 and 'float4 gL[4];' in hl, 'the draw constants are 112 bytes (4 + 3 registers)'),
         ('D3D11_COMPARISON_EQUAL' in inl and 'D3D11_DEPTH_WRITE_MASK_ZERO' in inl, 'the pass is depth EQUAL without depth write'),
         ('D3D11_BLEND_ZERO, D3D11_BLEND_SRC_COLOR' in inl, 'the blend multiplies (darkening only)')]
for ok, what in agree:
    if not ok: sys.exit('hull_decals: shader / host disagree: ' + what)
print('hull_decals: pixel shader builds (%s instruction slots in all, the loop body runs only inside a mark), %d layout checks agree' % (n[1] if n else '?', len(agree)))
print('hull_decals: OK, %d/%d plants caught' % (len(PLANTS), len(PLANTS)))
