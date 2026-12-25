# run.py - builds and runs hull_decals_test.cpp: as it is (must pass) and with each plant /DHULL_DECALS_PLANT=1..5 and 7..9 (each must fail); then compiles
# the decal pixel shader with fxc (it must build; its size is printed) and checks that the shader, the host and the packet agree on the layout.
#   python -B src/x64/clean/tests/hull_decals/run.py           (no game, no GPU)
# Plants: 1 world-space mark (game), 2 no cap, 3 world-space draw (renderer), 4 random places, 5 soot without fire, 7 a draw half a ship away taken for the hull, 8 the flat decal box, 9 torpedo depth.
# Then pass_state_test.cpp (the decal pass leaves the game's pipeline and the host's binding cache as they were): as it is (must pass) and with
# plant 6 (the B20 state leak: hit ships drawn as see-through ghosts; must fail).
import glob, os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
HOST = os.path.join(REPO, 'src', 'x64', 'renderer', 'src', 'host_dx11')
PLANTS = {1: 'world-space mark', 2: 'no cap', 3: 'world-space draw', 4: 'random places', 5: 'soot without fire', 7: 'a far draw taken for the hull', 8: 'an oblique scorch cut off by the flat box', 9: 'a torpedo tear left under water', 10: 'soot only where a shell rolled the fire', 11: 'the ship pose of the picture before', 18: 'the place of a pixel as a big float from the map\'s centre'}
# parts_test.cpp: marks on turrets that train and guns that rise (hull_decal_parts.h), plants 12..15; parts_gpu_test.cpp: the shaders themselves on WARP, plants 12, 17, 19;
# pass_state_test plant 16: the parts pass leaves its bindings.
PARTS = {12: 'the motion of turrets and guns ignored', 13: 'the wrong one of two sister turrets', 14: "a moved turret tests the ship's marks", 15: 'a new level of detail starts from nothing', 20: 'a mesh keeps every vertex of its range'}
OUT = os.environ.get('HULL_DECALS_OUT') or os.path.join(C, 'obj', 't')
# the renderer's own wire geometry shader for parts_gpu_test.cpp: its two texts as they stand in thin_aa.inl
_thin = open(os.path.join(HOST, 'thin_aa.inl'), encoding='utf-8').read(); os.makedirs(OUT, exist_ok=True)
open(os.path.join(OUT, 'thin_gs_text.h'), 'w', encoding='utf-8').write(_thin[_thin.index('static const char* kCb ='):_thin.index('// PS helpers: coverage of a widened wire')])
def build_and_run(plant, extra=(), test='hull_decals_test', args=()):
    out = os.path.join(OUT, '%s_%d' % (test.replace('_test', ''), plant)); os.makedirs(out, exist_ok=True); exe = os.path.join(out, test + '.exe')
    r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/std:c++17', '/EHsc', '/fp:precise', '/W3', '/I' + OUT, '/DHULL_DECALS_PLANT=%d' % plant, *extra, '/Fo' + out + '\\', '/Fe' + exe,
                        os.path.join(HERE, test + '.cpp')], env=toolchain.env(), capture_output=True, cwd=out)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-2500:]); return None, ''
    r = subprocess.run([exe, *args], capture_output=True, text=True)
    return r.returncode, r.stdout
code, text = build_and_run(0); print(text.strip())
if code != 0: sys.exit('hull_decals: FAILED' if code is not None else 'hull_decals: build failed')
# the soot's fire: asked of the game's own reader (fn_939F70), no read of the dead word in the unit (24.12: no soot ever). Plant: the old line back
def fire_source(text): return 'fn_939F70>' in text and not re.search(r'at<float>\([^)]*(?:kRepairAt|kFireSecondsAt|0xA58)', text)
SRC = open(os.path.join(HERE, '..', '..', 'own', 'fx', 'hull_decals.cpp'), encoding='utf-8').read()
if not fire_source(SRC): sys.exit('hull_decals: the fire is not read through fn_939F70')
if fire_source(re.sub(r'::ships::thiscall<float, [^;]*;', 'at<float>(s.marks.key + kRepairAt + 0x38);', SRC)): sys.exit('hull_decals: plant (dead fire word) NOT caught')
print('hull_decals: fire read through the game; plant (dead word) caught')
from concurrent.futures import ThreadPoolExecutor
with ThreadPoolExecutor(4) as pool:                                    # each build has its own folder: four compilers at a time
    first = pool.submit(build_and_run, 100, ('/FIwindows.h',))              # 100: no plant, only its own folder (9 was a plant's number: it built the plant)
    results = list(pool.map(build_and_run, PLANTS)); code, text = first.result()
if code != 0: print(text.strip()); sys.exit('hull_decals: does not build or pass with windows.h included first')
print('hull_decals: builds and passes with windows.h included first')
for (plant, what), (code, text) in zip(PLANTS.items(), results):
    if code == 0 or code is None: print(text.strip()); sys.exit('hull_decals: plant %d (%s) was NOT caught' % (plant, what))
    print('hull_decals: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
# marks on moving parts: the renderer's arithmetic, then the shaders themselves on the CPU rasteriser
shader = [os.path.join(HOST, 'hull_decal_ps.hlsl')]
with ThreadPoolExecutor(4) as pool:
    cpu = {p: pool.submit(build_and_run, p, (), 'parts_test') for p in (0, *PARTS)}; gpu = {p: pool.submit(build_and_run, p, (), 'parts_gpu_test', shader) for p in (0, 12, 17, 19)}
    cpu = {p: f.result() for p, f in cpu.items()}; gpu = {p: f.result() for p, f in gpu.items()}
for name, runs in (('parts_test', cpu), ('parts_gpu_test', gpu)):
    code, text = runs[0]; print(text.strip())
    if code != 0: sys.exit('hull_decals: %s FAILED' % name if code is not None else 'hull_decals: %s build failed' % name)
    for p, (code, text) in runs.items():
        if not p: continue
        what = PARTS.get(p) or {17: 'the groups of the bones one off', 19: 'the wire geometry shader drops the bone'}[p]
        if code != 1 or 'FAIL ' not in text: print(text.strip()); sys.exit('hull_decals: %s plant %d (%s) was NOT caught' % (name, p, what))   # 1 = judged and failed; anything else is no judgement
        print('hull_decals: %s plant %d (%s) caught (%d checks failed)' % (name, p, what, text.count('FAIL ')))
# the pass's pipeline state: restored after its draw (the binding cache stays true), the B20 leak caught
code, text = build_and_run(0, test='pass_state_test'); print(text.strip())
if code != 0: sys.exit('hull_decals: pass_state FAILED' if code is not None else 'hull_decals: pass_state build failed')
for plant, what in ((6, 'pass state leak'), (16, 'the parts pass leaves b10 bound')):
    code, text = build_and_run(plant, test='pass_state_test')
    if code == 0 or code is None: print(text.strip()); sys.exit('hull_decals: plant %d (%s) was NOT caught' % (plant, what))
    print('hull_decals: plant %d (%s) caught (%d checks failed)' % (plant, what, text.count('FAIL ')))
# the shader: builds, and its constant layout is the host's
fxc = sorted(glob.glob('C:/Program Files (x86)/Windows Kits/10/bin/*/x64/fxc.exe'))[-1]
slots = {}
for entry in ('PS_HullDecal', 'PS_HullDecalParts'):
    asm = os.path.join(OUT, entry + '.asm')
    r = subprocess.run([fxc, '/nologo', '/T', 'ps_5_0', '/O3', '/E', entry, '/Fc', asm, os.path.join(HOST, 'hull_decal_ps.hlsl')], capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('mbcs', 'replace')[-2000:]); sys.exit('hull_decals: the pixel shader %s does not build' % entry)
    m = re.search(r'Approximately (\d+) instruction slots', open(asm, errors='replace').read()); slots[entry] = m[1] if m else '?'
pt = open(os.path.join(HOST, 'hull_decal_parts.h'), encoding='utf-8').read(); bp = open(os.path.join(HOST, '..', '..', 'build.py'), encoding='utf-8').read()
hl = open(os.path.join(HOST, 'hull_decal_ps.hlsl'), encoding='utf-8').read(); inl = open(os.path.join(HOST, 'bsp_r4host_hulldecal.inl'), encoding='utf-8').read()
pk = open(os.path.join(HOST, 'hull_decal_packet.h'), encoding='utf-8').read()
most = int(re.search(r'kMostPerShip = (\d+)', pk)[1])
agree = [('register(b8)' in hl and 'register(b9)' in hl and 'PSSetConstantBuffers(8, 2, cbs)' in pk and 'drawPassRestoring(' in inl, 'cbuffers at b8 / b9 in the shader and the host'),
         ('gD[%d * 3]' % most in hl and 'kMostPerShip * 3' in inl, 'the decal list holds kMostPerShip x 3 registers on both sides'),
         ('static_assert(sizeof cbd == 80' in inl and 'float4 gP[3];' in hl and 'cd{80,' in inl, 'the draw constants are 80 bytes (3 + 2 registers)'),
         ('register(b10)' in hl and 'kPartsCbSlot = 10' in pk and 'drawPartsPassRestoring(' in inl, 'the parts constants at b10 in the shader and the host'),
         (re.search(r'struct Seen \{(.*?) \};', hl)[1] == re.search(r'struct DX9VO \{(.*?) float4 cd0', _thin)[1], 'the marks\' shaders read the registers the vertex and wire shaders write'),
         ('STREAM[1]' not in inl[inl.index('static uint64_t meshKey('):inl.index('static void describe(')], 'a mesh is known by the streams it reads alone'),
         (inl.index('g_shake.endFrame();') < inl.index('Log("hdshake frame'), 'the line of a frame is written after its figures are made'),
         ('hulldecal::addPlace(src, marks)' in _thin and 'givesPlace(g_b.vs)' in inl, 'the ship shaders get the place, and no mark is drawn without it'),
         ('gGroup[%s];' % re.search(r'kMostGroups = (\d+)', pt)[1] in hl and 'uint4 gPart[8];' in hl and 'uint32_t part[32];' in pt, 'the parts constants hold as many bones and groups on both sides'),
         ("'g_psHullDecalParts','hull_decal_parts_ps.h'" in bp and 'hulldecal/hull_decal_parts_ps.h' in inl, 'build.py makes the header of the parts shader that the host includes'),
         ('D3D11_COMPARISON_EQUAL' in inl and 'D3D11_DEPTH_WRITE_MASK_ZERO' in inl, 'the pass is depth EQUAL without depth write'),
         ('D3D11_BLEND_ZERO, D3D11_BLEND_SRC_COLOR' in inl, 'the blend multiplies (darkening only)')]
for ok, what in agree:
    if not ok: sys.exit('hull_decals: shader / host disagree: ' + what)
print('hull_decals: pixel shaders build (%s, with parts %s instruction slots in all, the loop body runs only inside a mark), %d layout checks agree' % (*slots.values(), len(agree)))
n = len(PLANTS) + 1 + 2 + len(PARTS) + 3; print('hull_decals: OK, %d/%d plants caught' % (n, n))   # + the dead fire word, the two of the pass, the parts, the three on WARP
