r"""shadow_plane.py [SHADERS_SM5_DIR] - no stripes of its own shadow on a hull side at a low sun (bsp_r4host.cpp shadowPlane; ship shimmer 25.12).
Fault: the game compares one depth with four texels of the sun's shadow picture. On a side the sun only grazes, the side's own depth changes by more than the bias
from texel to texel: diagonal stripes, crawling while the ship turns. The patch compares every texel with the depth the surface's plane has there.
The two functions are cut from bsp_r4host.cpp, so the test (src/x64/clean/tests/shadow_plane/test.cpp) runs the text the game compiles:
1. every pixel shader with that lookup is patched, or left alone on purpose (land, bushes, sea, particles, cut-out railings, map screen, cockpit pass);
2. on WARP: lit sides at four slopes are fully lit, and a shadow thrown by something else stays;
3. compileCached calls the patch, and logs a shader it does not know.
Plants (each must be caught): the game's one depth for four texels, a patch that throws every shadow away, the call removed."""
import json, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); T = os.path.join(R, 'src', 'x64', 'clean', 'tests', 'shadow_plane', 'test.cpp')
SM5 = next((a for a in sys.argv[1:] if not a.startswith('-')), 'C:/BSP/BSP_Source/assets/shaders/shaders_sm5')
LEFT = ('bterrain', 'bush', 'ocean', 'particle', 'noshadow', 'texturedvcalphatest', 'airfield7', 'map')   # and the planes of the cockpit view (pass 12): another pass, not looked at


def called(s): return bool(re.search(r'if \(ps && shadowPlaneFile\(file\).*?!shadowPlane\(source\)\)\s*\n\s*Log\("BSPCHECK shadow_plane FAIL', s))


def main():
    s = open(os.path.join(R, 'src', 'x64', 'renderer', 'src', 'host_dx11', 'bsp_r4host.cpp'), encoding='utf-8', errors='replace').read()
    a, b = s.find('static bool shadowPlaneFile('), s.find('static ComPtr<ID3DBlob> compileCached(')
    if a < 0 or b < a: print('shadow_plane: FAIL no shadowPlaneFile / shadowPlane in bsp_r4host.cpp'); return 1
    ej = os.environ.get('BSP_ENV64') or 'C:/BSP/BSP_Source/out/env64.json'; env = json.load(open(ej)); P = env[next(k for k in env if k.upper() == 'PATH')].split(';')
    cl = next(os.path.join(p, 'cl.exe') for p in P if os.path.exists(os.path.join(p, 'cl.exe'))); bad = [] if called(s) else ['compileCached does not call the patch']
    with tempfile.TemporaryDirectory() as d:
        open(os.path.join(d, 'cut.inl'), 'w', encoding='utf-8').write(s[a:b])
        def run(plant):
            w = os.path.join(d, plant or 'real'); os.makedirs(w)
            c = subprocess.run([cl, '/nologo', '/std:c++17', '/EHsc', '/utf-8', '/W3', '/I' + d, T, '/Fe:t.exe'] + (['/D' + plant] if plant else []) + ['/link', 'd3d11.lib', 'd3dcompiler.lib'], cwd=w, env=env, capture_output=True, text=True, errors='replace')
            if c.returncode: return 2, c.stdout[-1500:]
            r = subprocess.run([os.path.join(w, 't.exe'), SM5], cwd=w, env=env, capture_output=True, text=True, errors='replace'); return r.returncode, r.stdout
        with ThreadPoolExecutor(3) as ex: (code, out), one, none = ex.map(run, ['', 'PLANT_ONE_DEPTH', 'PLANT_NO_SHADOW'])
    print(out.strip()); left = re.findall(r'^left (\S+)', out, re.M); bad += ['left alone without a reason: ' + f for f in left if not f.startswith(LEFT) and '12T3' not in f] + (['the test failed (above)'] if code else [])
    for name, got in (("the game's one depth for four texels", one[0] == 1 and 'shadows itself' in one[1]), ('every shadow thrown away', none[0] == 1 and 'thrown shadow is gone' in none[1]), ('the call removed', not called(s.replace('!shadowPlane(source)', 'false')))):
        print('plant (%s): %s' % (name, 'caught' if got else 'MISSED')); bad += [] if got else ['plant']
    for x in bad: print('shadow_plane: FAIL', x)
    print('shadow_plane:', 'FAIL' if bad else 'PASS'); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
