# ref_cut.py - AAMIX_1222: cut the Midway (1942, public domain) reference clips from the decoded sound track (wav), -18 LUFS. python -P ref_cut.py <decoded.wav> <out\\ref>
# cut reference clips from the decoded Midway sound track, loudness-match to -18 LUFS (BS.1770 K-weighting), analyse them
import sys, numpy as np, os
src, out = sys.argv[1], sys.argv[2]
b = open(src, 'rb').read(); i = b.find(b'data'); X = np.frombuffer(b[i + 8:], dtype='<i2').astype(np.float64).reshape(-1, 2) / 32768
sr = 48000
def biq(x, b0, b1, b2, a1, a2):
    y = np.zeros_like(x); z1 = z2 = 0.0
    for n, v in enumerate(x): o = b0 * v + z1; z1 = b1 * v - a1 * o + z2; z2 = b2 * v - a2 * o; y[n] = o
    return y
def lufs(st):
    zs = []
    for c in range(st.shape[1]):
        y = biq(biq(st[:, c], 1.53512485958697, -2.69169618940638, 1.19839281085285, -1.69065929318241, 0.73248077421585), 1, -2, 1, -1.99004745483398, 0.99007225036621)
        zs.append(y * y)
    sq = np.sum(zs, axis=0); blk, hop = sr * 4 // 10, sr // 10; z = np.array([sq[a:a + blk].mean() for a in range(0, len(sq) - blk, hop)])
    L = -0.691 + 10 * np.log10(z + 1e-20); g = z[L > -70]; rel = -0.691 + 10 * np.log10(g.mean()) - 10; g = z[(L > -70) & (L > rel)]
    return -0.691 + 10 * np.log10(g.mean())
def write(p, st):
    d = (np.clip(st, -1, 1) * 32767).round().astype('<i2').tobytes(); h = b'RIFF' + (36 + len(d)).to_bytes(4, 'little') + b'WAVEfmt ' + (16).to_bytes(4, 'little') + (1).to_bytes(2, 'little') + (2).to_bytes(2, 'little') + sr.to_bytes(4, 'little') + (sr * 4).to_bytes(4, 'little') + (4).to_bytes(2, 'little') + (16).to_bytes(2, 'little') + b'data' + len(d).to_bytes(4, 'little')
    open(p, 'wb').write(h + d)
CLIPS = [('ref_1_midway_0445_bursts', 285, 10), ('ref_2_midway_0412_booms', 252, 8), ('ref_3_midway_0610', 370, 8), ('ref_4_midway_0818_fire', 498, 10)]
for name, t0, dur in CLIPS:
    st = X[t0 * sr:(t0 + dur) * sr].copy(); n = len(st); f = np.ones(n); r = int(0.05 * sr); f[:r] = np.linspace(0, 1, r); f[-r:] = np.linspace(1, 0, r); st *= f[:, None]
    L = lufs(st); g = 10 ** ((-18 - L) / 20); pk = np.abs(st).max() * g
    if pk > 0.98: g *= 0.98 / pk
    write(os.path.join(out, name + '.wav'), st * g); print(name, '%.1f LUFS before, gain %.1f dB' % (L, 20 * np.log10(g)))
