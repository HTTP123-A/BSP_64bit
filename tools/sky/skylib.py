"""skylib.py - our three overcast skies as the game needs them: the sky box, its cube of reflections and the light, fog and cloud colours of a scene under it.

The box: five faces, half width 5000, floor at the eye, 5000 high; three RGBE textures (a: roof, b / c: two walls each). Every sky of ours has its sun at azimuth 180
(azimuth = atan2(x, z)), so a scene with the light from h takes SkyboxRotate = h - 180.

  STEPS                          the step of the weather -> the name of the sky
  cube_name(step, h)             the name of its cube for the light from h degrees, without .dds
  scene_values(step, h)          {key path in the .scn: value}: all of the look but the distances of the fog
  fog_distances(step)            the pair we recommend for LinFogDistStart / LinFogDistEnd, for the layer helper
  make_cube(step, h, outdir)     writes hdr_<cube>.dds and hdr_<cube>_ocean.dds (128, 8 mips, 16 bit floats)

BSP_DATA = the stock data (textures/models, textures/effects, models/sky), BSP_SKY = the folder with our hdr_sky_20x_*.dds.

What the stock game does (its code, its shaders and a fit over the 47 different looks of its 271 scenes, D:/BSP_work/ng2_sky/sky/fit):
  AmbientCube.HDR   Left = +x, Right = -x, Top, Bottom, Front = +z, Back = -z (world); light = (R G B)^2.2 x L. A surface takes n.x^2 cube[x] + n.y^2 cube[y] + n.z^2 cube[z], and
                    the ship shader takes that twice, plus (Diffuse^2.2 x Luminance) x n.l
  DirFogColor       Right = +x, Left = -x, Front = +z, Back = -z (the other way round than the cube!); light = R G B x L, no gamma: 0.75 to 1.0 x the horizon of the sky there (r 0.91)
  FogColor          (R G B x L)^2.2, for a look straight up or down. day_clock.h: without a sun disc, a luminance of R G B x L below 0.15 makes the mission a night
"""
import functools, os, struct, numpy as np
ASSETS = os.environ.get('BSP_DATA', 'C:/BSP/BSP_Source/assets/').replace('\\', '/').rstrip('/') + '/'
SKIES = os.environ.get('BSP_SKY', 'D:/BSP_work/ng2_sky/sky/overlay/models/textures').replace('\\', '/').rstrip('/') + '/'
STEPS = {'light': 'sky_201', 'heavy': 'sky_202', 'storm': 'sky_203'}
SUN_AZIMUTH = 180.0
ELEVATION = {'light': 40.0, 'heavy': 30.0, 'storm': 25.0}                       # of the sun behind the clouds of the picture; the mission keeps its own VerticalAngle
LUMA = np.array([.2126, .7152, .0722])
# ship: light on a ship / light of the sky (stock overcast scenes: see check_sky.py). sun: the part of it that comes as the soft light of the sun side. gloss: Specular.Luminance.
# puff: the game's cloud puffs against the mean of the sky. fog: metres
LOOK = {'light': dict(ship=4.3, sun=.34, gloss=7.0, puff=.80, fog=(1500., 16000.)),
        'heavy': dict(ship=4.8, sun=.22, gloss=4.0, puff=.70, fog=(800., 12500.)),
        'storm': dict(ship=5.4, sun=.15, gloss=2.5, puff=.65, fog=(400., 9500.))}

# ---- the sky box
def faces(mmod=None):
    """[(texture letter, corners 4x3, uv 4x2)] in the order of the model"""
    d = open(mmod or ASSETS + 'models/sky/skybox.mmod', 'rb').read(); at = d.find(b'pf24nubn4ussn2.mvfm') + 19; out = []
    for q in range(5):
        P, U = [], []
        for i in range(4):
            o = at + (q * 4 + i) * 16
            P.append(struct.unpack('<3e', d[o:o + 6])); u, v = struct.unpack('<2h', d[o + 12:o + 16]); U.append((u / 32767 * .5 + .5, v / 32767 * .5 + .5))
        out.append(('ccbba'[q], np.array(P, float), np.array(U)))
    return out
def walls(size):
    """[(texture letter, slice of rows, directions h x w x 3 through the texel centres)] of the five faces; every texel of the three textures lies in exactly one"""
    out = []
    for t, P, U in faces():
        n = size[t]; M = np.linalg.lstsq(np.c_[U, np.ones(4)], P, rcond=None)[0]
        rows = slice(0, n) if t == 'a' else slice(0, n // 2) if U[:, 1].mean() < .5 else slice(n // 2, n)
        u, v = np.meshgrid((np.arange(n) + .5) / n, (np.arange(n)[rows] + .5) / n); p = np.stack([u, v, np.ones_like(u)], -1) @ M
        out.append((t, rows, p / np.linalg.norm(p, axis=-1, keepdims=True)))
    return out
def texdirs(size):
    """{letter: directions n x n x 3 through the texel centres}; size = {'a': 1024, 'b': 2048, 'c': 2048}"""
    out = {k: np.zeros((n, n, 3)) for k, n in size.items()}
    for t, rows, D in walls(size): out[t][rows] = D
    return out
def read_rgbe(p):
    b = open(p, 'rb').read(); h, w = struct.unpack('<2I', b[12:20]); a = np.frombuffer(b[128:128 + w * h * 4], np.uint8).reshape(h, w, 4)
    return a[..., 2::-1].astype(np.float32) / 255 * np.exp2(a[..., 3:].astype(np.float32) - 128)
def write_rgbe(p, rgb):
    """A8R8G8B8 with the shared exponent in alpha, and the header of the stock files"""
    h, w = rgb.shape[:2]; m = np.maximum(rgb.max(-1), 1e-9); e = np.ceil(np.log2(m)); s = 255 * np.exp2(-e)[..., None]; q = np.clip(np.rint(rgb * s), 0, 255).astype(np.uint8)
    head = b'DDS ' + struct.pack('<7I44x8I5I', 124, 0x81007, h, w, h * w * 4, 0, 0, 32, 65, 0, 32, 0xff0000, 0xff00, 0xff, 0xff000000, 4096, 0, 0, 0, 0)
    assert len(head) == 128
    with open(p, 'wb') as f: f.write(head); f.write(np.dstack([q[..., ::-1], (e + 128).astype(np.uint8)]).tobytes())
def sample(tex, D, smooth=True):
    """the sky (dict a, b, c of linear pictures) along the directions Nx3 with y >= 0, bilinear inside each face"""
    out = np.zeros((len(D), 3), np.float32); best = np.zeros(len(D), bool)
    for t, P, U in faces():
        n0 = np.cross(P[1] - P[0], P[2] - P[0]); q = D @ n0; s = (P[0] @ n0) / np.where(abs(q) < 1e-9, 1e-9, q); X = D * s[:, None]
        ok = (s > 0) & (abs(X) <= 5001).all(1) & (X[:, 1] >= -1) & ~best
        if not ok.any(): continue
        n = tex[t].shape[0]; uv = np.c_[X[ok], np.ones(ok.sum())] @ np.linalg.lstsq(np.c_[P, np.ones(4)], U, rcond=None)[0] * n - .5
        top, end = (0, n - 1) if t == 'a' else (0, n // 2 - 1) if U[:, 1].mean() < .5 else (n // 2, n - 1)
        x, y = np.clip(uv[:, 0], 0, n - 1), np.clip(uv[:, 1], top, end)
        if smooth:
            i, j = np.minimum(x.astype(int), n - 2), np.minimum(y.astype(int), end - 1); a, b = (x - i)[:, None], (y - j)[:, None]; T = tex[t]
            out[ok] = (T[j, i] * (1 - a) + T[j, i + 1] * a) * (1 - b) + (T[j + 1, i] * (1 - a) + T[j + 1, i + 1] * a) * b
        else: out[ok] = tex[t][np.rint(y).astype(int), np.rint(x).astype(int)]
        best |= ok
    return out
def box(a, k): h, w = a.shape[:2]; return a.reshape(h // k, k, w // k, k, -1).mean((1, 3)) if k > 1 else a
def sky_file(name, letter):
    for d in (SKIES, ASSETS + 'textures/models/'):
        p = d + 'hdr_%s_%s.dds' % (name, letter)
        if os.path.exists(p): return p
    raise FileNotFoundError('hdr_%s_%s.dds is neither in %s nor in the data (make_sky.py makes it; BSP_SKY names the folder)' % (name, letter, SKIES))
def load_sky(name, most=4096):
    """{a, b, c} linear, made smaller to at most `most` texels a side"""
    out = {}
    for c in 'abc': t = read_rgbe(sky_file(name, c)); out[c] = box(t, max(1, t.shape[0] // most))
    return out
@functools.lru_cache(8)
def small_sky(name, most=256): return load_sky(name, most)
def direction(azimuth, elevation=0.0):
    a, e = np.radians(azimuth), np.radians(elevation); return np.stack(np.broadcast_arrays(np.sin(a) * np.cos(e), np.sin(e), np.cos(a) * np.cos(e)), -1)
def turned(D, degrees):
    """directions with the azimuth made greater by `degrees`"""
    a = np.radians(degrees); c, s = np.cos(a), np.sin(a); x, z = D[..., 0], D[..., 2]; return np.stack([x * c + z * s, D[..., 1], z * c - x * s], -1)

# ---- the cubes
def read_cube(p, mip=0):
    """6 x n x n x 3 linear, D3D order +x -x +y -y +z -z"""
    b = open(p, 'rb').read(); n = struct.unpack('<I', b[12:16])[0]; a = np.frombuffer(b[128:], np.float16); per = sum((max(n >> i, 1)) ** 2 * 4 for i in range(8)); F = []
    for f in range(6):
        o = f * per + sum((n >> i) ** 2 * 4 for i in range(mip)); m = n >> mip; F.append(a[o:o + m * m * 4].reshape(m, m, 4)[..., :3].astype(np.float32))
    return np.array(F)
def cube_dirs(n):
    x = (np.arange(n) + .5) / n * 2 - 1; u, v = np.meshgrid(x, x); o = np.ones_like(u)
    F = [(o, -v, -u), (-o, -v, u), (u, o, v), (u, -o, -v), (u, -v, o), (-u, -v, -o)]
    D = np.array([np.stack(f, -1) for f in F]); return D / np.linalg.norm(D, axis=-1, keepdims=True)
def cube_name(step, h_angle): return 'RCS_ng2_%s_%d' % (STEPS[step][4:], round(float(h_angle)) % 360)
def below(step, D):
    """what is seen below the horizon (directions of the picture, y < 0): the haze of the horizon, sinking into the colour of the sea"""
    H = horizon(step); az = np.degrees(np.arctan2(D[:, 0], D[:, 2])) % 360; i = az.astype(int); f = (az - i)[:, None]; h = H[i % 360] * (1 - f) + H[(i + 1) % 360] * f
    k = np.exp(-(np.degrees(np.arcsin(np.clip(-D[:, 1], 0, 1))) / 7.0) ** 1.6)[:, None]; return h * k + sea(step) * (1 - k)
@functools.lru_cache(8)
def _lobe(n, k=32):
    """the weights that make a cube of n from one of k: a round lobe over all faces, so the edges of the cube do not show; n = 1 is one colour for all"""
    A, B = (cube_dirs(q).reshape(-1, 3).astype(np.float32) for q in (n, k)); x = (np.arange(k) + .5) / k * 2 - 1; w = np.tile(((1 + x[None] ** 2 + x[:, None] ** 2) ** -1.5).ravel(), 6).astype(np.float32)
    K = np.ones((6, len(B)), np.float32) if n == 1 else np.exp(np.float32(np.log(.5) / np.log(np.cos(np.radians(49.5 / n)))) * np.log(np.maximum(A @ B.T, 1e-6)))
    K *= w; return K / K.sum(1, keepdims=True)
def make_cube(step, h_angle, outdir):
    """the sky seen along world directions; hdr_<name>.dds with the sea below, hdr_<name>_ocean.dds with the mirrored sky below, as the stock pairs. Returns the two paths."""
    N, name, fine = 128, cube_name(step, h_angle), 2; T = small_sky(STEPS[step], 512); turn = -(round(float(h_angle)) % 360 - SUN_AZIMUTH); paths = []
    D = turned(cube_dirs(N * fine), turn).reshape(-1, 3); low = D[:, 1] < 0; up = D * np.where(low, -1, 1)[:, None] ** np.array([0, 1, 0]); S = sample(T, up)
    for ocean in (False, True):
        F = S.copy()
        if not ocean: F[low] = below(step, D[low])
        F = F.reshape(6, N, fine, N, fine, 3).mean((2, 4)); mips = [F]
        for m in range(1, 8):
            n = N >> m
            mips.append(mips[-1].reshape(6, n, 2, n, 2, 3).mean((2, 4)) if n >= 32 else (_lobe(n) @ mips[2].reshape(-1, 3)).reshape(6, n, n, 3))
        head = b'DDS ' + struct.pack('<7I44x2I4s5I5I', 124, 135175, N, N, 0, 0, 8, 32, 4, struct.pack('<I', 113), 0, 0, 0, 0, 0, 4198408, 65024, 0, 0, 0); assert len(head) == 128
        p = os.path.join(outdir, 'hdr_%s%s.dds' % (name.lower(), '_ocean' if ocean else '')); os.makedirs(outdir, exist_ok=True); paths.append(p)
        with open(p, 'wb') as f:
            f.write(head)
            for face in range(6):
                for M in mips: f.write(np.dstack([M[face], np.zeros(M.shape[1:3])]).astype(np.float16).tobytes())
    return paths

# ---- what the picture says
@functools.lru_cache(8)
def horizon(step):
    """360 x 3: the colour of the lowest 1.5 degrees of the picture at each degree of azimuth"""
    T = load_sky(STEPS[step], 1024); a = np.arange(360) * 1.0; return np.mean([sample(T, direction(a, e)) for e in (.15, .5, .9, 1.4)], 0)
@functools.lru_cache(8)
def dome(step):
    """(directions, light, weight) of the upper half, evenly spread"""
    n = 12000; i = np.arange(n) + .5; y = i / n; a = i * 2.399963229728653; r = np.sqrt(1 - y * y); D = np.stack([r * np.sin(a), y, r * np.cos(a)], 1); return D, sample(small_sky(STEPS[step]), D)
@functools.lru_cache(8)
def sea(step):
    """the colour of the open sea from above, far off: a part of the light from the sky, green blue grey"""
    D, S = dome(step); return (S * D[:, 1:2]).sum(0) / D[:, 1].sum() * np.array([.20, .27, .30])
def light_on(step, normals):
    """the mean light that surfaces with these normals (picture directions) see, sea and haze included"""
    D, S = dome(step); L = D * [1, -1, 1]; A = np.r_[D, L]; C = np.r_[S, below(step, L)]; K = np.maximum(normals @ A.T, 0); return K @ C / K.sum(1, keepdims=True)
def ship_light(cube, sun, to_sun):
    """what the ship shader gives a white surface, mean over the deck and eight sides (tilted 20 degrees up); cube {+x -x +y -y +z -z: linear}, sun linear with its luminance"""
    N = np.r_[[[0, 1, 0]] * 4, direction(np.arange(8) * 45.0, 20.0)]
    E = sum(np.maximum(s * N[:, [i]], 0) ** 2 * cube[k] for k, i, s in (('+x', 0, 1), ('-x', 0, -1), ('+y', 1, 1), ('-y', 1, -1), ('+z', 2, 1), ('-z', 2, -1)))
    return (2 * E + np.maximum(N @ to_sun, 0)[:, None] * sun).mean(0)
def _four(H):
    """the colours at +x -x +z -z whose mix x^2 c[x] + z^2 c[z] (the fog of the shaders) comes nearest, in parts of the colour, to the 360 horizon colours H (world)"""
    d = direction(np.arange(360) * 1.0); B = np.stack([np.maximum(d[:, 0], 0) ** 2, np.maximum(-d[:, 0], 0) ** 2, np.maximum(d[:, 2], 0) ** 2, np.maximum(-d[:, 2], 0) ** 2], 1)
    w = 1 / (H @ LUMA)[:, None]; return np.maximum(np.linalg.lstsq(B * w, H * w, rcond=None)[0], .002)

def scene_values(step, h_angle):
    """{('g_Environment', 'Lights', 'Diffuse', 'R'): 0.5, ...} for the sky of this step turned so that its sun side is at h_angle (= HorizontalAngle of the scene)"""
    h = round(float(h_angle)) % 360; turn = h - SUN_AZIMUTH; look = LOOK[step]; out = {}; E, W = ('g_Environment',), ('g_Weather',)
    def colour(path, c, level=None, gamma=True, key='L'):
        c = np.asarray(c, float); top = level if level is not None else c.max(); c = c / top; c = np.clip(c, 0, 1) ** (1 / 2.2 if gamma else 1)
        for k, v in zip('RGB', c): out[path + (k,)] = round(float(v), 4)
        if key: out[path + (key,)] = round(float(top), 4)
    H = horizon(step); D, S = dome(step); mean = (S * D[:, 1:2]).sum(0) / D[:, 1].sum(); sky = float(mean @ LUMA)
    # the light on the ships: the cube follows the picture, the sun side adds a soft light
    N = np.r_[np.eye(3), -np.eye(3), direction(np.arange(24) * 15.0, 0), direction(np.arange(24) * 15.0, 45), direction(np.arange(24) * 15.0, -45)]; M = light_on(step, turned(N, -turn))
    B = np.concatenate([np.maximum(N, 0) ** 2, np.maximum(-N, 0) ** 2], 1); C = np.maximum(np.linalg.lstsq(B, M, rcond=None)[0], .02 * sky)
    side = S[(D[:, 1] > .15) & (D @ direction(SUN_AZIMUTH, ELEVATION[step]) > .7)]; tint = side.mean(0) / (side.mean(0) @ LUMA); tint = tint * .7 + .3; to_sun = direction(h, 40.0)
    cube = dict(zip(('+x', '+y', '+z', '-x', '-y', '-z'), C)); zero = np.zeros(3); a = ship_light(cube, zero, to_sun) @ LUMA; s = ship_light({k: zero for k in cube}, tint, to_sun) @ LUMA
    ka, ks = look['ship'] * sky * (1 - look['sun']) / a, look['ship'] * sky * look['sun'] / s
    for name, k in (('Left', '+x'), ('Right', '-x'), ('Top', '+y'), ('Bottom', '-y'), ('Front', '+z'), ('Back', '-z')): colour(E + ('Lights', 'AmbientCube', 'HDR', name), cube[k] * ka)
    colour(E + ('Lights', 'Diffuse'), tint * ks, key='Luminance'); colour(E + ('Lights', 'Specular'), tint / tint.max() * look['gloss'], level=look['gloss'], key='Luminance')
    colour(E + ('Lights', 'Ambient'), mean, level=max(1.0, mean.max())); out[E + ('Lights', 'AmbientLumScale')] = 1.0; out[E + ('Lights', 'AmbientLumOffset')] = 0.0
    out[E + ('Skybox',)] = STEPS[step]; out[E + ('SkyboxLuminance',)] = 1.0; out[E + ('SkyboxRotate',)] = float(turn); out[E + ('Sun',)] = ''; out[E + ('ReflCubemap',)] = cube_name(step, h) + '.dds'
    out[('g_PostProcess', 'Colorize', 'TextureName')] = 'volume_DLC_14.dds'     # the colour table of the game's own overcast Komandorski, the only neutral one: volume_IJN_01 made the grey of Java Sea sepia
    # the fog ends in the horizon of the picture
    for name, c in zip(('Right', 'Left', 'Front', 'Back'), _four(np.roll(H, int(turn), 0))): colour(W + ('Fog', 'DirFogColor', name), c, gamma=False)
    down = .6 * H.mean(0) + .4 * sea(step); enc = down ** (1 / 2.2); enc *= max(1.0, .24 / float(enc @ LUMA)); colour(W + ('Fog', 'FogColor'), enc, gamma=False)
    # the game's cloud puffs: Sun x (its diffuse + shine) on the lit side, Bottom from below, Ambient x the cube. Stock Sun 0.6 0.6 0.69 is white against a sky of 0.29
    grey = mean / sky; lit = .325 * look['puff'] * sky / .29
    for name, c in (('Sun', grey * lit), ('Bottom', grey * lit * .10), ('Ambient', grey * lit * .8)): colour(W + ('CloudLights', name), c, level=1.0, key=None)
    return out
def fog_distances(step):
    """(LinFogDistStart, LinFogDistEnd) that suit the haze of the picture; the scene decides (visibility is a rule of the game, not only a look)"""
    return LOOK[step]['fog']

if __name__ == '__main__':
    import sys
    for s in sys.argv[1:2] or STEPS:
        h = float(sys.argv[2]) if len(sys.argv) > 2 else 180.0; print('---- %s (%s), light from %g; recommended fog %g .. %g m' % ((s, STEPS[s], h) + fog_distances(s)))
        for k, v in scene_values(s, h).items(): print('  %-60s %s' % ('.'.join(k), v))
