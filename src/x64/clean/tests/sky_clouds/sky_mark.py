"""sky_mark.py - the mark that tells the renderer "this is one of our overcast skies" (sky_clouds; bits and meaning: renderer/src/host_dx11/sky_patch.h).
  python -B sky_mark.py hdr_sky_201_a.dds ...            writes the mark into the pictures (step and face from the name; marking twice changes nothing)
  python -B sky_mark.py --check hdr_sky_201_a.dds ...    exit 1 when one has no mark or a wrong one
or from the program that makes them: sky_mark.mark(bgra, step, face) on the uint8 array H x W x 4 (B G R A, value = rgb / 255 * 2^(a - 128)) before it is saved.
The first 24 texels of row 0 are written again: a 1 = mantissas halved and exponent + 1 (the same colour within 0.4 % of white), a 0 = largest mantissa >= 128."""
import os, re, struct, sys
import numpy as np
MAGIC, N = 0x5C39, 24


def bits(step, face): return MAGIC << 8 | step << 6 | face << 4 | ((step * 5 + face * 3 & 15) ^ 9)   # step 1 light, 2 heavy, 3 storm; face 1 a, 2 b, 3 c


def read(bgra):
    v = 0
    for i in range(N): v = v << 1 | int(bgra[0, i, :3].max() < 128)
    step, face = v >> 6 & 3, v >> 4 & 3
    return (step, face) if step and face and v == bits(step, face) else (0, 0)


def mark(bgra, step, face):
    for i in range(N):
        m = bgra[0, i, :3].astype(int); e = int(bgra[0, i, 3])
        if not m.max(): m[:] = 1; e = 100   # black has no mantissa to halve
        while m.max() < 128: m *= 2; e -= 1
        if bits(step, face) >> (N - 1 - i) & 1: m //= 2; e += 1
        bgra[0, i, :3] = m; bgra[0, i, 3] = e
    assert read(bgra) == (step, face)
    return bgra


def main(a):
    bad = 0
    for p in [x for x in a if x != '--check']:
        m = re.search(r'sky_20([123])_([abc])\.dds$', os.path.basename(p).lower())
        if not m: sys.exit('sky_mark: %s is not named ..sky_201..203_a|b|c.dds' % p)
        want = (int(m[1]), ' abc'.index(m[2])); d = bytearray(open(p, 'rb').read()); h, w = struct.unpack('<2I', d[12:20]); t = np.frombuffer(d, np.uint8, w * h * 4, 128).reshape(h, w, 4)
        if '--check' in a: ok = read(t) == want; bad += not ok; print(p, 'marked' if ok else 'NO MARK (%s)' % (read(t),)); continue
        mark(t, *want); open(p, 'wb').write(d); print(p, 'marked step %d face %d' % want)
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]) if len(sys.argv) > 1 else __doc__)
