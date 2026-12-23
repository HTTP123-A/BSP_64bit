# sea_table.py - the sea the picture shows against the sea the ships feel, for every scene file (F2 step 2, docs/proposals/sea_state_f2.md).
#   What: for each scene the game's ocean spectrum is made again from its Waves block: the Phillips spectrum of buildSpectrum (exe B95750) on
#         65 x 65 frequencies with the exe's own random numbers (Mersenne twister, seed 4357, polar Box-Muller), the time step of the spectrum's
#         slot 2 (B96C80 -> B95D30) and the transform back without 1/64 (B95AA0, direction -1). Hs_seen = 4 x the standard deviation of the
#         64 x 64 heights x HeightScale, the mean over a few times. Hs_F1 = sea_motion.h seaOf(sizeOf(WaveHeight, choppiness, rain)), hs_per_size 1.2.
#   Run:  python -B tools/sea/sea_table.py [--assets DIR] [--exe FILE] [--times N]
#         --exe: also runs the exe's own buildSpectrum and time step under Unicorn for two scenes and compares the 64 x 64 heights.
#   In:   DIR/universe/scenes/**/*.scn, DIR/universe/library/scene.props (the defaults); DIR defaults to C:/BSP/BSP_Source/assets.
#   Out:  src/x64/clean/tests/ocean/sea_table.tsv (one row per scene, read by tests/ocean/sea_table_test.cpp) and a short summary.
# How the numbers reach the spectrum: the Waves block is read into the scene record (4EB9B0: WindDirection 9DC, WindSpeed 9E0, WaveHeight 9E4,
# ChoppyWavesFactor 9E8, HeightScale 9EC, Falloff 9BC, LayerScale 9C0, TimeScale 9C4); Game_LoadMissionScene hands record + 990 to applySettings
# (78C9B0), so the sea settings are: amplitude = WaveHeight, smallHeight = ChoppyWavesFactor (sideways only), wind = WindDirection x pi and
# WindSpeed, heightScale = HeightScale, patch size = LayerScale, patch speed = TimeScale. The spectrum is in units of one patch: wave numbers
# 2 pi n, longest = WindSpeed^2 / 9.81, shortest = longest x 5e-5, alignment 2 (both from the spectrum's construct, never set again).
# The patch size does not change the heights, only how far one tile reaches; the heights in metres are the grid x heightScale.
import argparse, glob, math, os, re, struct, sys
import numpy as np

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
OUT = os.path.join(REPO, 'src', 'x64', 'clean', 'tests', 'ocean', 'sea_table.tsv')
GRID, EDGE = 64, 65
GRAVITY = 9.8100004196167                          # rdata CF9058 (a double holding the float 9.81)
TWO_PI = 6.283184051513672                         # rdata D638E8
ROOT_HALF = np.float32(1.0) / np.float32(math.sqrt(2.0))   # data 109048C, made by CD8870: 1 / sqrt(2)
SHORTEST_SHARE, ALIGNMENT, SEED = 5e-05, 2.0, 0x1105

# ---- the scene files: nested blocks of "Name" { Key = T value ; }
def read_blocks(path):
    values, stack = {}, []
    for line in open(path, encoding='latin-1'):
        s = line.strip()
        opened = re.match(r'"?([^"{]*?)"?\s*\{$', s)
        if opened:
            stack.append(opened.group(1)); continue
        if s.startswith('}'):
            if stack: stack.pop()
            continue
        m = re.match(r'(\S+)\s*=\s*([A-Z])\s+(.*?)\s*;$', s)
        if not m: continue
        where = '/'.join(stack[-2:])
        key = where + '/' + m.group(1)
        if key in values: values.setdefault('#twice', set()).add(where)   # a block that comes twice: the first is kept
        else: values[key] = (m.group(2), m.group(3))
    return values

WAVE_KEYS = ['WindDirection', 'WindSpeed', 'WaveHeight', 'ChoppyWavesFactor', 'HeightScale', 'LayerScale', 'TimeScale', 'Falloff']
def number(kind_value):
    kind, value = kind_value
    if kind == 'B': return 1.0 if value.lower() == 'true' else 0.0
    return float(value)
def scene_sea(values, defaults):
    sea, own = {}, False
    for k in WAVE_KEYS:
        key = 'g_Ocean/Waves/' + k
        if key in values: sea[k] = number(values[key]); own = True
        else: sea[k] = number(defaults[key])
    rain_key = 'g_Weather/Rain/IsRain'
    sea['rain'] = number(values.get(rain_key, defaults.get(rain_key, ('B', 'false'))))
    sea['waves'] = 'own' if own else 'default'
    sea['note'] = 'g_Ocean twice, the first taken' if 'g_Ocean/Waves' in values.get('#twice', ()) else ''
    return sea

# ---- the exe's random numbers: RandomState_Seed BF0CF0 (seed | 1, x 69069), Refill BF0D20 (MT19937), NormalFloat BF0DF0 (polar, first value)
class Random:
    def __init__(self, seed):
        self.mt = [0] * 624; self.mt[0] = (seed | 1) & 0xFFFFFFFF
        for i in range(1, 624): self.mt[i] = (self.mt[i - 1] * 69069) & 0xFFFFFFFF
        self.index = 624
    def refill(self):
        mt = self.mt
        for i in range(624):
            y = (mt[i] & 0x80000000) | (mt[(i + 1) % 624] & 0x7FFFFFFF)
            mt[i] = mt[(i + 397) % 624] ^ (y >> 1) ^ (0x9908B0DF if y & 1 else 0)
        self.index = 0
    def word(self):
        if self.index >= 624: self.refill()
        y = self.mt[self.index]; self.index += 1
        y ^= y >> 11; y ^= (y << 7) & 0x9D2C5680; y ^= (y << 15) & 0xEFC60000; y ^= y >> 18
        return y
    def uniform(self):                                                    # -1 .. 1 in floats, as the exe
        w = self.word(); s = w - (1 << 32) if w >= 1 << 31 else w
        x = np.float32(s)
        if s < 0: x = np.float32(x + np.float32(4.2949673e+09))
        return np.float32(np.float32(np.float32(x * np.float32(2.3283064e-10)) * np.float32(2.0)) - np.float32(1.0))
    def normal(self):
        while True:
            a = self.uniform(); b = self.uniform()
            r = np.float32(b * b + a * a)
            if not r >= 1.0:
                return float(np.float32(math.sqrt(math.log(r) * -2.0 / r)) * a)

_noise = None
def noise():                                                              # the 65 x 65 pairs of buildSpectrum: imaginary factor first, then real
    global _noise
    if _noise is None:
        rnd = Random(SEED); imag = np.zeros((EDGE, EDGE)); real = np.zeros((EDGE, EDGE))
        for r in range(EDGE):
            for c in range(EDGE):
                imag[r, c] = rnd.normal(); real[r, c] = rnd.normal()
        _noise = (real, imag)
    return _noise

# ---- strengthOf (B94CA0, own/ocean/spectrum.cpp): amplitude x exp(-1/(kL)^2 - (kl)^2) x |k.w|^alignment / k^4
def strength(x, z, amplitude, wind_cos, wind_sin, wind_speed):
    longest = np.float32(wind_speed * wind_speed / GRAVITY); shortest = np.float32(longest * SHORTEST_SHARE)
    k = np.maximum(np.sqrt(x * x + z * z), 1e-8)
    edges = np.exp(-1.0 / (k * longest) ** 2 - (k * shortest) ** 2)
    along = (x / k) * wind_cos + (z / k) * wind_sin
    aligned = np.where(along == 0, 0.0, np.abs(along) ** ALIGNMENT)
    return amplitude * edges * aligned / k ** 4

def first_spectrum(sea):                                                  # buildSpectrum: initial (65 x 65), frequency (64 x 64)
    angle = np.float32(sea['WindDirection'] * np.float32(3.14159274))
    wind_cos, wind_sin = float(np.float32(math.cos(angle))), float(np.float32(math.sin(angle)))
    n = np.arange(-32, 33, dtype=np.float64)
    z, x = np.meshgrid(n * TWO_PI, n * TWO_PI, indexing='ij')             # row = z, column = x
    s = np.sqrt(strength(x, z, sea['WaveHeight'], wind_cos, wind_sin, sea['WindSpeed'])) * float(ROOT_HALF)
    real, imag = noise()
    initial = real * s + 1j * (imag * s)
    m = np.arange(-32, 32, dtype=np.float64) * TWO_PI
    kz, kx = np.meshgrid(m, m, indexing='ij')
    frequency = np.sqrt(np.sqrt(kx * kx + kz * kz) * GRAVITY)
    return initial, frequency

def heights_at(initial, frequency, t):                                    # B95D30 then B95AA0(-1): the real parts are the heights
    phase = (frequency * t).astype(np.float32).astype(np.float64)
    turn = np.cos(phase) + 1j * np.sin(phase)
    here = initial[0:64, 0:64]                                            # (r, c), r and c -32 .. 31
    there = initial[64:0:-1, 64:0:-1]                                     # (-r, -c)
    h = here * turn + np.conj(there) * np.conj(turn)
    grid = np.zeros((GRID, GRID), dtype=complex)
    idx = np.arange(-32, 32) & 63
    grid[np.ix_(idx, idx)] = h
    return np.fft.ifft2(grid) * (GRID * GRID)                             # e^{+i}, no 1/64: direction -1 of transformLine

def times(count, speed):                                                  # game seconds 0 .. 10 minutes, times the patch speed
    return [i * 600.0 / count * speed for i in range(count)]

def spread(sea, count):
    initial, frequency = first_spectrum(sea)
    stds = [float(np.std(heights_at(initial, frequency, t).real)) for t in times(count, sea['TimeScale'])]
    m = np.arange(-32, 32, dtype=np.float64) * TWO_PI
    kz, kx = np.meshgrid(m, m, indexing='ij')
    angle = np.float32(sea['WindDirection'] * np.float32(3.14159274))
    p = strength(kx, kz, sea['WaveHeight'], math.cos(angle), math.sin(angle), sea['WindSpeed'])
    expected = math.sqrt(2.0 * float(np.sum(p)))                          # E|h(k)|^2 = P(k) + P(-k); Parseval over the grid
    return float(np.mean(stds)), min(stds), max(stds), expected

# ---- F1, as sea_motion.h (floats)
def hs_f1(wave_height, chop, rain, per_size=1.2):
    f = np.float32
    if not (math.isfinite(wave_height) and math.isfinite(chop)): return 0.0
    size = f(f(max(wave_height, 0.0)) * f(0.005)) * f(math.sqrt(f(f(max(chop, 0.0)) * f(0.6666667))))
    if rain: size = f(size * f(1.5))
    hs = min(max(float(f(size * f(per_size))), 0.0), 12.0)
    return hs if hs > 0.05 else 0.0
def picture_match(seen, wanted):                                          # sea_state.h pictureMatch
    if not seen > 1e-3 or not wanted > 0: return 1.0
    return min(max(wanted / seen, 0.5), 2.0)

# ---- the exe itself under Unicorn: buildSpectrum and the time step on a made-up Spectrum, for a cross-check
def exe_heights(exe, sea, t):
    from unicorn import Uc, UC_ARCH_X86, UC_MODE_32
    from unicorn.x86_const import UC_X86_REG_ESP
    data = open(exe, 'rb').read()
    pe = struct.unpack_from('<I', data, 0x3C)[0]; count = struct.unpack_from('<H', data, pe + 6)[0]
    optional = struct.unpack_from('<H', data, pe + 20)[0]; base = struct.unpack_from('<I', data, pe + 52)[0]
    uc = Uc(UC_ARCH_X86, UC_MODE_32)
    uc.mem_map(0, 0x10000)                                                # a guard of the random state writes to page 0
    for i in range(count):
        o = pe + 24 + optional + 40 * i
        vsize, va, rsize, raw = struct.unpack_from('<IIII', data, o + 8)
        start = (base + va) & ~0xFFF; end = (base + va + max(vsize, rsize) + 0xFFF) & ~0xFFF
        uc.mem_map(start, end - start); uc.mem_write(base + va, data[raw:raw + min(rsize, vsize or rsize)])
    STACK, HEAP, CODE = 0x0F000000, 0x20000000, 0x30000000
    uc.mem_map(STACK, 0x100000); uc.mem_map(HEAP, 0x200000); uc.mem_map(CODE, 0x1000)
    spectrum, field, vtable = HEAP, HEAP + 0x100, HEAP + 0x200
    uc.mem_write(vtable, struct.pack('<I', 0xB96E60))                     # the field's slot 0: a plain ret of the exe
    uc.mem_write(field, struct.pack('<I', vtable))
    head = bytearray(0x90)
    struct.pack_into('<III', head, 0, 0xD638F8, 1, field)                 # Spectrum vtable, users, field
    at = HEAP + 0x1000
    for offset, size in [(0x0C, 65 * 65 * 8), (0x1C, 4096 * 8), (0x2C, 4096 * 8), (0x3C, 4096 * 8), (0x4C, 4096 * 4), (0x5C, 4096 * 4)]:
        struct.pack_into('<IIII', head, offset, 0, at, at + size, at + size); at += size + 0x100
    angle = np.float32(sea['WindDirection'] * np.float32(3.14159274))
    struct.pack_into('<fffff', head, 0x6C, math.cos(angle), math.sin(angle), sea['WindSpeed'], 0, 0)
    struct.pack_into('<ffff', head, 0x80, sea['WaveHeight'], ALIGNMENT, sea['ChoppyWavesFactor'], SHORTEST_SHARE)
    uc.mem_write(spectrum, bytes(head))
    uc.mem_write(0x109048C, struct.pack('<f', ROOT_HALF))                 # made by a CRT initializer the image has not run
    def run(target, args):
        code = bytearray(b'\xDB\xE3\xD9\x2D' + struct.pack('<I', CODE + 0x800))    # fninit; fldcw [cw]: 24-bit precision, as the game's D3D
        for a in reversed(args): code += b'\x68' + struct.pack('<I', a)
        code += b'\xB9' + struct.pack('<I', spectrum) + b'\xE8' + struct.pack("<i", target - (CODE + len(code) + 10))
        code += b'\xF4'
        uc.mem_write(CODE, bytes(code)); uc.mem_write(CODE + 0x800, struct.pack('<H', 0x007F))
        uc.reg_write(UC_X86_REG_ESP, STACK + 0xF0000)
        uc.emu_start(CODE, CODE + len(code) - 1)
    run(0xB95750, [])
    run(0xB96C80, [struct.unpack('<I', struct.pack('<f', t))[0]])
    first = struct.unpack_from('<I', uc.mem_read(spectrum + 0x20, 4))[0]
    return np.frombuffer(bytes(uc.mem_read(first, 4096 * 8)), dtype='<f4').reshape(GRID, GRID, 2)[:, :, 0].astype(np.float64)

def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--assets', default=os.environ.get('BSP_ASSETS', 'C:/BSP/BSP_Source/assets'))
    ap.add_argument('--exe', default='')
    ap.add_argument('--times', type=int, default=16)
    args = ap.parse_args()
    universe = os.path.join(args.assets, 'universe')
    defaults = read_blocks(os.path.join(universe, 'library', 'scene.props'))
    scenes_dir = os.path.join(universe, 'scenes')
    files = sorted(glob.glob(os.path.join(scenes_dir, '**', '*.scn'), recursive=True))
    rows, cache = [], {}
    for path in files:
        sea = scene_sea(read_blocks(path), defaults)
        key = (sea['WindDirection'], sea['WindSpeed'], sea['WaveHeight'], sea['TimeScale'])
        if key not in cache: cache[key] = spread(sea, args.times)
        mean, low, high, expected = cache[key]
        scale = abs(sea['HeightScale'])
        seen, f1 = 4 * mean * scale, hs_f1(sea['WaveHeight'], sea['ChoppyWavesFactor'], sea['rain'] != 0)
        m = picture_match(seen, f1)
        rows.append(dict(scene=os.path.relpath(path, scenes_dir).replace('\\', '/'), sea=sea, seen=seen, low=4 * low * scale, high=4 * high * scale,
                         expected=4 * expected * scale, f1=f1, match=m, shown=seen * m))
    head = ['scene', 'waves', 'wave_height', 'choppiness', 'rain', 'wind_speed', 'wind_direction', 'height_scale', 'patch_m', 'time_scale',
            'hs_seen', 'hs_seen_low', 'hs_seen_high', 'hs_seen_expected', 'hs_f1', 'f1_over_seen', 'match', 'within_25', 'note']
    os.makedirs(os.path.dirname(OUT), exist_ok=True)
    with open(OUT, 'w', newline='\n') as out:
        out.write('\t'.join(head) + '\n')
        for r in rows:
            s = r['sea']; ratio = r['f1'] / r['seen'] if r['seen'] > 0 else float('inf')
            ok = r['f1'] > 0 and abs(r['shown'] - r['f1']) <= 0.25 * r['f1']
            out.write('\t'.join([r['scene'], s['waves'], '%g' % s['WaveHeight'], '%g' % s['ChoppyWavesFactor'], '%d' % s['rain'], '%g' % s['WindSpeed'],
                                 '%g' % s['WindDirection'], '%g' % s['HeightScale'], '%g' % s['LayerScale'], '%g' % s['TimeScale'], '%.4f' % r['seen'],
                                 '%.4f' % r['low'], '%.4f' % r['high'], '%.4f' % r['expected'], '%.4f' % r['f1'], '%.4f' % ratio, '%.4f' % r['match'],
                                 'yes' if ok else 'no', s['note']]) + '\n')
    # summary
    ratios = np.array([r['f1'] / r['seen'] for r in rows if r['seen'] > 0])
    bad = [r for r in rows if not (r['f1'] > 0 and abs(r['shown'] - r['f1']) <= 0.25 * r['f1'])]
    print('sea_table: %d scenes, %d distinct spectra -> %s' % (len(rows), len(cache), os.path.relpath(OUT, REPO).replace('\\', '/')))
    print('  Hs_seen / Hs_F1: min %.3f  median %.3f  max %.3f' % tuple(np.percentile(1 / ratios, [0, 50, 100])))
    print('  scenes the 0.5..2 match cannot bring within 25 %%: %d' % len(bad))
    for r in bad[:40]: print('    %-50s Hs_seen %.3f  Hs_F1 %.3f  ratio %.3f' % (r['scene'], r['seen'], r['f1'], r['f1'] / r['seen'] if r['seen'] else 0))
    groups = {}
    for r in rows:
        s = r['sea']; g = (s['WaveHeight'], s['ChoppyWavesFactor'], s['HeightScale'], s['LayerScale'], s['WindSpeed'], s['rain'])
        groups.setdefault(g, []).append(r)
    print('  groups: WaveHeight chop HeightScale patch WindSpeed rain | Hs_seen Hs_F1 F1/seen | scenes')
    for g, rs in sorted(groups.items()):
        print('    %5g %4g %4g %5g %4g %d | %.3f %.3f %.3f | %d' % (g + (rs[0]['seen'], rs[0]['f1'], rs[0]['f1'] / rs[0]['seen'], len(rs))))
    if args.exe:
        for r in rows[:1] + [x for x in rows if x['sea']['WaveHeight'] != rows[0]['sea']['WaveHeight']][:1]:
            s = r['sea']; t = 37.25 * s['TimeScale']
            ours = heights_at(*first_spectrum(s), t).real
            theirs = exe_heights(args.exe, s, t)
            print('  exe check %s (WaveHeight %g, WindSpeed %g, t %g): std exe %.6f, ours %.6f, largest difference %.2e'
                  % (r['scene'], s['WaveHeight'], s['WindSpeed'], t, np.std(theirs), np.std(ours), np.max(np.abs(theirs - ours))))

if __name__ == '__main__':
    main()
