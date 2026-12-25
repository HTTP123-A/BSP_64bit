"""depth_pack.py [SHADERS_SM5_DIR] [--plant] - no depth shader may store 20 km and more as distance 0 (horizonline 24.12: smoke cut out in a strip at the horizon).

The depth pass stores d = z / 20000 in four bytes, frac(d * (2^24, 65536, 256, 1)); from 20 km on d is 1.0 and frac gives 0: "at the lens". The renderer
patches each such text when it loads it (bsp_r4host.cpp depthPackPatch): 20 km and more = the cleared value, all bytes 1, as the sky.
1 source    the strings of the patch are read out of bsp_r4host.cpp (no second copy here), and every place that makes a text of a pixel shader calls it
2 shape     every text of shaders_sm5 with the packing constant is patched by the same rule
3 values    each patched text is run for 0 m .. 40 km (float32, stored in 8 bits, read as the soft shaders do): never falls by more than the 8-bit
            rounding of the game's own format, below 20 km the same bytes as before, from 20 km on the cleared value
--plant     the texts as the game made them: must FAIL. Also a text with another shape (must be reported) and a renderer without the call.
Texts: the folder given, else local.json "shaders". Last line: DEPTH PACK PASS | FAIL."""
import glob, json, os, re, sys

REPO = os.path.normpath(os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', '..'))
HOST = os.path.join(REPO, 'src/x64/renderer/src/host_dx11')
RANGE = 20000.0                                         # metres of d = 1 (draw_depth*.shfx; the VS multiplies by 5e-05)
STEP = 0.5 / 255 * (1 + 1 / 256 + 1 / 65536) * 2 + 1e-6  # the game's format: k / 256 kept in steps of 1 / 255, so two depths can swap by this much


def rule(cpp):
    """(constant, comparison, assignment) of depthPackPatch as the C++ has them"""
    c = re.search(r'kDepthConst = "([^"]+)";', cpp); i = re.search(r's\.insert\(l4 \+ 1, "    if \(" \+ from \+ "([^"]+)" \+ subLine\.substr\(4, eq - 4\) \+ "([^"]+?)\\n"\);', cpp)
    if not c or not i:
        raise SystemExit('depth_pack: depthPackPatch of bsp_r4host.cpp is not what this check knows\nDEPTH PACK FAIL')
    return c[1], i[1], i[2]


def packs(text, r):
    return r[0] in text


def patch(text, r):
    """the text the renderer compiles (before patchAlphaTest), or None = a shape depthPackPatch refuses"""
    m = re.findall(r'\.xyzw = frac\(', text)
    if len(m) != 1:
        return None
    g = re.search(r'\n    (r\d+)\.x = \(saturate\((v\d+)\.([xyzw])\3{3}\)[^\n]*\n    (r\d+)\.xyzw = \1\.xxxx \* (def\d+)\.xyzw;[^\n]*\n    \4\.xyzw = frac\([^\n]*\n'
                  r'    (\w+)\.xyzw = \4\.xxyz \* \(-def[^\n]*\) \+ \4\.xyzw;[^\n]*\n', text)
    if not g or g[5] + r[0] not in text:
        return None
    return text[:g.end()] + '    if (%s.%s%s%s%s\n' % (g[2], g[3], r[1], g[6], r[2]) + text[g.end():]


def run(text, z, r):
    """bytes stored for the depths z (metres): the packing lines of this very text, float32"""
    import numpy as np
    f = np.float32; defs = {k: [f(x) for x in v.split(',')] for k, v in re.findall(r'(def\d+) = float4\(([^)]*)\)', text)}
    g = re.search(r'\n    (r\d+)\.xyzw = r\d+\.xxxx \* (def\d+)\.xyzw;[^\n]*\n    \1\.xyzw = frac\([^\n]*\n    (\w+)\.xyzw = \1\.xxyz \* \(-(def\d+)\.([xyzw]{4})\) \+ \1\.xyzw;[^\n]*\n([^\n]*)', text)
    raw = np.asarray(z, f) * f(5e-05); d = np.clip(raw, f(0), f(1)); p = np.stack([d * k for k in defs[g[2]]]); p = p - np.floor(p)
    w = [defs[g[4]]['xyzw'.index(c)] for c in g[5]]; o = np.stack([p[s] * -w[i] + p[i] for i, s in enumerate((0, 0, 1, 2))])
    m = re.match(r'    if \(v\d+\.[xyzw] >= 1\.0\) ' + g[3] + r'\.xyzw = 1\.0;', g[6])
    if m:
        o[:, raw >= f(1)] = f(1)
    return np.floor(np.clip(o, 0, 1) * 255 + 0.5).astype(int)


def read(b):   # downscale_depth, the clouds, the sea: dot(wyz, 1 1/65536 1/256)
    return b[3] / 255.0 + b[2] / 255.0 / 256 + b[1] / 255.0 / 65536


def values(name, text, r, before):
    import numpy as np
    spot = [0, 1, 19999, 20000, 25000, 40000]; z = np.unique(np.concatenate([np.array(spot, float), np.linspace(0, 19999, 4001), np.linspace(20000, 40000, 201)]))
    b = run(text, z, r); v = read(b); far = z >= RANGE; bad = []
    if (b[:, far] != 255).any():
        i = int(np.argmax(far & (b != 255).any(axis=0))); bad.append('%s: %.0f m is stored as %s = %.0f m, not as the cleared depth' % (name, z[i], ' '.join('%02X' % x for x in b[:, i]), v[i] * RANGE))
    fall = np.maximum.accumulate(v) - v
    if fall.max() > STEP:
        i = int(fall.argmax()); bad.append('%s: %.0f m reads %.0f m nearer than a nearer point' % (name, z[i], fall[i] * RANGE))
    if (b[:, ~far] != run(before, z[~far], r)).any():
        bad.append('%s: depths below 20 km changed' % name)
    return bad, ' '.join('%.0f>%.0f' % (s, v[list(z).index(s)] * RANGE) for s in spot)


def callers(src):
    """each place that turns a shaders_sm5 file into pixel shader code patches it, or cannot hold a depth packer"""
    host, thin = src; bad = []
    if not re.search(r'if \(ps\) depthPackApply\(source, file\);', host) or 'return compileByText(' not in host and '= compileByText(' not in host:
        bad.append('compileCached does not patch, or its blob is not named by the text')
    if not re.search(r'depthPackApply\(src, s\.name\); src = patchAlphaTest', thin):
        bad.append('thin::patchPs does not patch')
    if not re.search(r's\.stage == 1 && depthPackText\(readText', host):
        bad.append('prepareShader takes finished overlay code for a depth shader')
    return bad


def check(texts, r, src, planted=False):
    bad, n, said = callers(src), 0, ''
    for name, t in texts:
        if not packs(t, r):
            continue
        n += 1; p = patch(t, r)
        if p is None:
            bad.append('%s: packs the depth in a shape the renderer does not patch' % name); continue
        b, said = values(name, t if planted else p, r, t); bad += b
    if n == 0:
        bad.append('no text packs the depth: wrong folder?')
    return bad, n, said


def folder(a):
    if a:
        return a[0]
    lj = next(p for p in (os.path.join(REPO, 'local.json'), 'C:/BSP/BSP_Source/local.json') if os.path.isfile(p)); return os.path.join(json.load(open(lj))['shaders'], 'shaders_sm5')


def load(d):
    # no name list: any pixel shader can pack. The text is kept as it is on disk (line ends included)
    return [(os.path.basename(f), open(f, encoding='utf-8', newline='').read()) for f in sorted(glob.glob(os.path.join(d, '*.pso.hlsl')))]


def main(a):
    plant = '--plant' in a; a = [x for x in a if x != '--plant']
    src = [open(os.path.join(HOST, f), encoding='utf-8').read() for f in ('bsp_r4host.cpp', 'thin_aa.inl')]; r = rule(src[0]); texts = load(folder(a))
    bad, n, said = check(texts, r, src)
    print('\n'.join('  ' + b for b in bad[:20])); print('%d of %d pixel shaders store the depth; the last one, metres > read back: %s' % (n, len(texts), said))
    if plant:
        old, _, was = check(texts, r, src, planted=True); print('plant, the game\'s own texts: %d faults, e.g. %s\n  %s' % (len(old), old[0] if old else '-', was))
        one = next(x for x in texts if packs(x[1], r)); odd, _, _ = check([(one[0], one[1].replace('(saturate(v', '(abs(v', 1))], r, src); print('plant, another shape: %s' % odd)
        off, _, _ = check([one], r, [src[0].replace('depthPackApply(source, file)', 'false'), src[1]]); print('plant, a renderer without the call: %s' % off)
        if len(old) < n or not odd or not off:
            bad.append('a plant was not caught'); print('  a plant was not caught')
    print('DEPTH PACK %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
