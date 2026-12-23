# run.py - builds and runs the offline test of island life (J8: own/fx/birds.h, renderer/shaders/island_life). No game, no renderer, no install.
#   python -B src/x64/clean/tests/island_life/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/island_life/run.py --plant    the test, then every plant must fail (player.py runs this form)
# Also checked: every patched foliage shader carries the code of sway.hlsli (the function the test runs) and its calls, so the overlay the
# renderer compiles cannot drift from what is tested; the module and the renderer keep their hooks.
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
PLANTS = ['radius_x10', 'no_scatter', 'no_cap']   # circles and the land limit x 10, bursts ignored, birds_max not kept; + sway_floor (a build)
SH = 'src/x64/renderer/shaders/island_life/'
SITES = [('src/x64/clean/own/effects/clouds.cpp', ['if (ISLAND_LIFE_SKY_LINKED) island_life_sky(eyeXyz, air ? wind : nullptr, air ? air->windSpeed : 0.0f, seconds);']),
         ('src/x64/clean/replace.cpp', ['    island_life_install();']),
         ('src/x64/clean/modules.json', ['"island_life": {"own": "fx/birds.cpp"']),
         ('src/x64/renderer/src/host_dx11/bsp_r4host.cpp', ['islandh::life(&fixVS[28]);', 'mkdyn(128, cbFixVS)', 'islandh::noteOcean(PSC[6], oceanViewProj());',
                                                            'if (islandh::g_pending) islandh::afterOcean();', 'islandh::onRecord(r);', 'islandh::caps();']),
         ('src/x64/renderer/src/host_dx11/lib/bsp_r4lib_impl.inl', ['islandh::caps();']),
         ('config/game/bsp_ultra.ini', ['[island_life]', 'foliage_wind=1', 'birds=1'])]
CALLS = {'instanced0': ['il_sway(r1.xyz, v3.xyz, g_life)', 'OUT.t4 = float4(il_tint(v3.xyz, g_life), 0.0);'], 'instanced6': ['il_sway(r0.xyz, v1.xyz, g_life)'],
         'bush0': ['il_sway(r4.xyz, v0.xyz, g_life)'], 'bush6': ['il_sway(r1.xyz, v0.xyz, g_life)']}
def read(f):
    p = os.path.join(REPO, f)
    return open(p, encoding='utf-8', errors='replace').read() if os.path.exists(p) else None
def shaders():
    wrong = []
    code = [l.strip() for l in read(SH + 'sway.hlsli').splitlines() if l.strip() and not l.strip().startswith('//')]
    for fam, calls in CALLS.items():
        for v in ('F3', 'T3'):
            s = read(SH + fam + v + '.vso.hlsl')
            if s is None: wrong.append(fam + v + '.vso.hlsl missing'); continue
            have = [l.strip() for l in s.splitlines()]
            wrong += ['%s%s.vso.hlsl: sway code line not in the shader: %s' % (fam, v, c) for c in code if c not in have]
            wrong += ['%s%s.vso.hlsl: lost "%s"' % (fam, v, c) for c in calls + ['float4 g_life;'] if c not in s]
    for v in ('F3', 'T3'):
        s = read(SH + 'instanced0' + v + '.pso.hlsl') or ''
        if 'r1.xyz = r1.xyz * (1.0 + IN.t4.xyz);' not in s: wrong.append('instanced0%s.pso.hlsl: lost the colour line' % v)
    return wrong
def build(out, exe, defines):
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O2', '/W4', '/WX'] + ['/D' + d for d in defines]
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'island_life_test.cpp')], env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:])
    return r.returncode == 0
def main():
    wrong = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in (read(f) or '')] + shaders()
    if wrong: print('FAIL island_life sites:\n  ' + '\n  '.join(wrong)); return 1
    out = os.path.join(C, 'obj', 't', 'island_life'); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'island_life_test.exe')
    if not build(out, exe, []): return 1
    r = subprocess.run([exe], capture_output=True, text=True, cwd=HERE); print(r.stdout.strip())
    if r.returncode or '--plant' not in sys.argv: return r.returncode
    missed = []
    for p in PLANTS:
        q = subprocess.run([exe, p], capture_output=True, text=True, cwd=HERE)
        if q.returncode != 1: missed.append(p)
        print('plant %-12s -> %s' % (p, 'caught' if q.returncode == 1 else 'NOT CAUGHT (exit %d)' % q.returncode))
    po = os.path.join(out, 'plant'); os.makedirs(po, exist_ok=True); pexe = os.path.join(po, 'island_life_sway_floor.exe')
    q = subprocess.run([pexe], capture_output=True, text=True, cwd=HERE) if build(po, pexe, ['IL_PLANT_SWAY_FLOOR']) else None
    caught = q is not None and q.returncode == 1
    if not caught: missed.append('sway_floor')
    print('plant %-12s -> %s' % ('sway_floor', 'caught' if caught else 'NOT CAUGHT'))
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('island_life: %d plants caught' % (len(PLANTS) + 1)); return 0
if __name__ == '__main__':
    sys.exit(main())
