# ref_compare.py - AAMIX_1222: octave bands (re 1 kHz), envelope contrast, onset rate, rhythm period of WAVs (reference clips vs our renders)
import sys, numpy as np, glob, os
def rd(p):
    b = open(p, 'rb').read(); i = b.find(b'data'); return np.frombuffer(b[i + 8:], dtype='<i2').astype(np.float64).reshape(-1, 2).mean(1) / 32768
BANDS = [125, 250, 500, 1000, 2000, 4000, 8000]
def feat(x, sr=48000):
    n = 1 << 14; acc = 0; f = np.fft.rfftfreq(n, 1 / sr)
    for a in range(0, len(x) - n, n // 2): acc = acc + np.abs(np.fft.rfft(x[a:a + n] * np.hanning(n))) ** 2
    ref = acc[(f >= 707) & (f < 1414)].sum(); sp = [10 * np.log10(acc[(f >= c / 2 ** .5) & (f < c * 2 ** .5)].sum() / ref) for c in BANDS]
    hop = 240; m = len(x) // hop; e = 20 * np.log10(np.sqrt((x[:m * hop].reshape(m, hop) ** 2).mean(1)) + 1e-9)
    rng = np.percentile(e, 95) - np.percentile(e, 20)                                 # envelope contrast: rhythmic shots high, rain/noise low
    d = e[2:] - e[:-2]; on = np.where((d[1:] > 4) & (d[:-1] <= 4))[0]; on = on[np.r_[True, np.diff(on) > 8]] if len(on) else on
    ee = e - e.mean(); ac = np.correlate(ee, ee, 'full')[m - 1:]; ac /= ac[0]; lag = int(np.argmax(ac[16:200]) + 16)
    return sp, rng, len(on) / (len(x) / sr), lag * 5, ac[lag]
print('%-34s' % 'clip' + ''.join('%6d' % b for b in BANDS) + '  contrast  onsets/s  period  ac   (bands dB re 1 kHz octave)')
for p in sys.argv[1:]:
    sp, rng, on, per, ac = feat(rd(p)); print('%-34s' % os.path.basename(p)[:34] + ''.join('%6.1f' % v for v in sp) + '  %6.1f dB  %6.1f  %5d ms  %.2f' % (rng, on, per, ac))

def bursts(x, sr=48000):
    """burst / gap structure: 5 ms RMS envelope (dB), 30 ms smoothing; 'firing' = above the 20th percentile + 45 % of the way to the 95th;
    gaps shorter than 120 ms are inside a burst. Returns (burst lengths s, gap lengths s, share of time in gaps >= 0.3 s)"""
    hop = 240; m = len(x) // hop; e = 20 * np.log10(np.sqrt((x[:m * hop].reshape(m, hop) ** 2).mean(1)) + 1e-9)
    e = np.convolve(e, np.ones(6) / 6, 'same'); lo, hi = np.percentile(e, 20), np.percentile(e, 95); on = e > lo + 0.45 * (hi - lo)
    runs = []; cur = on[0]; n = 0
    for v in on:
        if v == cur: n += 1
        else: runs.append((cur, n)); cur = v; n = 1
    runs.append((cur, n)); merged = []
    for v, n in runs:
        if not v and n * 0.005 < 0.12 and merged: merged[-1] = (True, merged[-1][1] + n); continue
        if merged and merged[-1][0] == v: merged[-1] = (v, merged[-1][1] + n)
        else: merged.append((v, n))
    b = [n * 0.005 for v, n in merged[1:-1] if v]; g = [n * 0.005 for v, n in merged[1:-1] if not v]
    return b, g, sum(x for x in g if x >= 0.3) / (len(x) / sr)
if __name__ == '__main__' and os.environ.get('BURSTS'):
    print('\n%-34s %8s %8s %8s %8s %10s' % ('clip', 'bursts/s', 'burst md', 'gap md', 'gap p90', 'silence>0.3s'))
    for p in sys.argv[1:]:
        b, g, s = bursts(rd(p)); dur = len(rd(p)) / 48000
        print('%-34s %8.2f %7.2fs %7.2fs %7.2fs %9.0f %%' % (os.path.basename(p)[:34], len(b) / dur, np.median(b) if b else 0, np.median(g) if g else 0, np.percentile(g, 90) if g else 0, 100 * s))
