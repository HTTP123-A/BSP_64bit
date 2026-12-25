r"""depth_from_w.py [SHADERS_SM5_DIR] - the depth of a vertex is made with one rounding (bsp_r4host.cpp depthFromW; ship shimmer 25.12).
Fault: the game's vertex shaders make z and w as two sums over world coordinates of some km. Rounded one by one, the depth of a vertex was wrong by
about 0.2 mm x its distance, new for every vertex and frame: plates a few cm apart fought (the lining behind the I-boats' hull slots; a third of their flicker).
1. text: the host's own pattern (read from bsp_r4host.cpp) finds z and w in every vertex shader that has the game's view rows; what it misses are only
   the families in SCREEN (whole-screen steps, sprites that make their place on the screen). A missed one would fight with patched draws of the same surface;
2. text: no code of the host reads a vertex shader's text past vsText;
3. numbers, 32 bit like the shader: with z from w the depth error between vertices (what is common to all of a frame left out: it moves every surface alike) is under
   0.6 of a step of the 24-bit buffer, or under 1.5 mm near by. About half a step is what a 32-bit z can do at all; the game's own sum has 2 to 24 steps; a matrix that is no plain camera (shadow map, oblique plane) keeps the game's own z.
Plants (each must be caught): a shader whose z the pattern does not find, a reader past vsText, the game's own sum in place of z from w."""
import glob, os, re, sys
import numpy as np
R = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..')); D = os.path.join(R, 'src', 'x64', 'renderer', 'src', 'host_dx11')
SM5 = next((a for a in sys.argv[1:] if not a.startswith('-')), 'C:/BSP/BSP_Source/assets/shaders/shaders_sm5')
SCREEN = re.compile(r'^(blendparticles|bloom|blur|brightpassfilter|calculateadaptedlum|cleartargets|cloudshadow|displace_|downscale|dummy_passtrough|fakemotionblur|hdrfinalpass|'
                    r'intpasstrough|ocean(heightmapgen|heightscale|normalgen)|oldfilm|particleaxialsprite|passtrough|pipesight|resampleavglum|sampleavglum|waterdrops|waterflowdist)')
f32 = np.float32


def missed(files, pat): return [n for n, s in files.items() if not pat.search(s) and not SCREEN.match(n)]


def past(texts):
    """places that read a shader text and may be a vertex shader's: allowed are vsText itself, the pixel branch of compileCached, and lines that only look at the text"""
    bad = []
    for f, s in texts.items():
        for i, l in enumerate(s.splitlines(), 1):
            if 'readText(g_analysis / "shaders_sm5"' not in l: continue
            if 'static std::string vsText(' in l or 'ps ? readText(' in l or '.pso' in l: continue
            if re.search(r'\)\)\.find\(|cmpMaskFast\(readText|depthPack', l): continue                       # looked at, not compiled
            bad.append((f, i, l.strip()))
    return bad


# seen by hand: pixel shaders, or a text that is only looked at (file, start of the line)
KNOWN = {('thin_aa.inl', 'std::string src = readText(g_analysis / "shaders_sm5" / (s.name + ".hlsl")); if (src.empty()) return false;'),   # patchPs
         ('bsp_r4host.cpp', 'std::string src = readText(g_analysis / "shaders_sm5" / file);'),                                          # prepareShader: cmpMask
         ('bsp_r4host.cpp', 'std::string s = readText(g_analysis / "shaders_sm5" / f);')}                                               # depth_pack self-test


def zfromw(M, w, own=False, z=None):
    if own: return z
    g = M[3, :3]; zl = (g * g).sum(dtype=f32); a = (M[2, :3] * g).sum(dtype=f32) / zl; e = M[2, :3] - a * g
    return a * w + (M[2, 3] - a * M[3, 3]) if (e * e).sum() < f32(1e-8) * zl else z


def camera(eye, fw, n=1., F=40000.):
    z = fw / np.linalg.norm(fw); x = np.cross([0, 1., 0], z); x /= np.linalg.norm(x); y = np.cross(z, x); A = F / (F - n); row = lambda v: np.r_[v, -v @ eye]; W = row(z)
    return np.array([row(x) * 1.8, row(y) * 3.2, A * W + np.r_[0, 0, 0, -n * A], W])


def dot(a, b): r = a[:, 0] * b[0]; r = r + a[:, 1] * b[1]; r = r + a[:, 2] * b[2]; return r + a[:, 3] * b[3]


def numbers(own=False):
    rng = np.random.default_rng(1); bad = []; said = []
    for dist in (45, 130, 300, 700, 1540):
        err = []
        for _ in range(40):
            ship = np.array([3000., 0, -3500]) + rng.uniform(-900, 900, 3) * [1, 0, 1]; d = rng.normal(size=3) * [1, .15, 1]; d /= np.linalg.norm(d); M = camera(ship - d * dist, d)
            P = np.c_[ship + rng.uniform(-30, 30, (500, 3)) * [1, .1, 1], np.ones(500)]; m = M.astype(f32); p = P.astype(f32); z, w = dot(p, m[2]), dot(p, m[3])
            A = 40000. / 39999.; q = zfromw(m, w, own, z).astype(float) / w.astype(float); t = P @ M[3]; e = A / (A - q) - t; err.append(e - np.polyval(np.polyfit(t, e, 1), t))   # a common shift or scale moves every surface of the frame alike
        e = float(np.sqrt((np.array(err) ** 2).mean())); step = dist * dist / 2 ** 24; said.append('%d m %.2f mm (step %.2f)' % (dist, e * 1e3, step * 1e3))
        if e > max(step * .6, 1.5e-3): bad.append('%d m: depth error between vertices %.1f mm, the buffer step is %.1f mm' % (dist, e * 1e3, step * 1e3))
    M = camera(np.array([3000., 20, -3500]), np.array([1., -.1, .3])).astype(f32); S = M.copy(); S[2, :3] = M[2, :3] + f32(.01) * M[0, :3]; O = S.copy(); O[3] = [0, 0, 0, 1]   # oblique plane; shadow map (w = 1)
    for name, m in (('oblique plane', S), ('shadow map', O)):
        with np.errstate(all='ignore'):
            if not np.array_equal(zfromw(m, np.ones(3, f32), z=np.array([1, 2, 3], f32)), np.array([1, 2, 3], f32)): bad.append(name + ': the z of the game is replaced')
    return bad, said


def main():
    T = {os.path.relpath(f, D).replace('\\', '/'): open(f, encoding='utf-8', errors='replace').read() for p in ('*.cpp', '*.inl', '*.h', 'temporal/*.inl') for f in glob.glob(os.path.join(D, p))}
    m = re.search(r'static bool depthFromW.*?R"\((.*?)\)"\);', T['bsp_r4host.cpp'], re.S)
    if not m: print('depth_from_w: FAIL no pattern in bsp_r4host.cpp'); return 1
    pat = re.compile(m[1]); V = {os.path.basename(f)[:-9]: open(f, encoding='utf-8', errors='replace').read() for f in glob.glob(os.path.join(SM5, '*.vso.hlsl'))}
    if len(V) < 500: print('depth_from_w: FAIL only %d vertex shaders in %s' % (len(V), SM5)); return 1
    bad = ['no z / w pair found: ' + n for n in missed(V, pat)]; reads = [x for x in past(T) if (x[0], x[2]) not in {(f, l) for f, l in KNOWN} and not any(x[0] == f and x[2].startswith(l) for f, l in KNOWN)]
    bad += ['%s:%d reads a shader text past vsText: %s' % x for x in reads]; n, said = numbers(); bad += n
    for b in bad[:20]: print('depth_from_w: FAIL', b)
    print('vertex shaders: %d with z from w, %d screen steps without | %s' % (sum(bool(pat.search(s)) for s in V.values()), sum(not pat.search(s) for s in V.values()), ', '.join(said)))
    one = 'ship0T3'; plants = [('a shader the pattern misses', bool(missed({one: V[one].replace('C[17]', 'C[19]')}, pat))),
                               ('a reader past vsText', any('vs.name' in x[2] for x in past(dict(T, **{'thin_aa.inl': T['thin_aa.inl'].replace('std::string src = vsText(vs.name + ".hlsl");', 'std::string src = readText(g_analysis / "shaders_sm5" / (vs.name + ".hlsl"));')})))),
                               ("the game's own sum", bool(numbers(own=True)[0]))]
    for name, got in plants: print('plant (%s): %s' % (name, 'caught' if got else 'MISSED')); bad += [] if got else ['plant']
    print('depth_from_w:', 'FAIL' if bad else 'PASS'); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
