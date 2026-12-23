# dsp.py - SFX_1223 offline DSP kit (numpy/scipy/pyloudnorm), copy of the A/B kit of 23.12 (sfx.py) + the style recipes of build_ab.py.
import numpy as np, soundfile as sf, pyloudnorm as pyln
from scipy import signal
from scipy.interpolate import CubicSpline
SR = 48000
def load(p, sr=SR):
    x, r = sf.read(p, always_2d=True, dtype='float64')
    if x.shape[1] == 1: x = np.repeat(x, 2, 1)
    if r != sr:
        g = np.gcd(int(r), sr); x = signal.resample_poly(x, sr // g, int(r) // g, axis=0)
    return x
def save(p, x, sr=SR): sf.write(p, np.clip(x, -1, 1), sr, subtype='PCM_16')
def lufs(x, sr=SR):
    if len(x) < sr * 0.45: x = np.pad(x, ((0, int(sr * 0.45) - len(x) + 1), (0, 0)))
    return pyln.Meter(sr).integrated_loudness(x)
def gain_db(x, db): return x * 10 ** (db / 20)
def fade(x, fin=0.0, fout=0.05, sr=SR):
    x = x.copy(); n = len(x)
    if fin > 0: k = min(n, int(fin * sr)); x[:k] *= np.linspace(0, 1, k)[:, None]
    if fout > 0: k = min(n, int(fout * sr)); x[n - k:] *= (np.cos(np.linspace(0, np.pi / 2, k)) ** 2)[:, None]
    return x
def trim(x, a, b, sr=SR): return x[int(a * sr):int(b * sr)]
# --- filters (RBJ biquads) ---
def _sos_peak(f, g, q, sr):
    A = 10 ** (g / 40); w = 2 * np.pi * f / sr; al = np.sin(w) / (2 * q); c = np.cos(w)
    b = [1 + al * A, -2 * c, 1 - al * A]; a = [1 + al / A, -2 * c, 1 - al / A]; return np.r_[b, a] / a[0]
def _sos_shelf(f, g, sr, high):
    A = 10 ** (g / 40); w = 2 * np.pi * f / sr; c = np.cos(w); s = np.sin(w); al = s / 2 * np.sqrt(2); sA = 2 * np.sqrt(A) * al
    if high: b = [A * ((A + 1) + (A - 1) * c + sA), -2 * A * ((A - 1) + (A + 1) * c), A * ((A + 1) + (A - 1) * c - sA)]; a = [(A + 1) - (A - 1) * c + sA, 2 * ((A - 1) - (A + 1) * c), (A + 1) - (A - 1) * c - sA]
    else: b = [A * ((A + 1) - (A - 1) * c + sA), 2 * A * ((A - 1) - (A + 1) * c), A * ((A + 1) - (A - 1) * c - sA)]; a = [(A + 1) + (A - 1) * c + sA, -2 * ((A - 1) + (A + 1) * c), (A + 1) + (A - 1) * c - sA]
    return np.r_[b, a] / a[0]
def eq(x, bands, sr=SR):
    """bands: ('peak', f, g, q) | ('low', f, g) | ('high', f, g) | ('hp', f) | ('lp', f)"""
    for b in bands:
        if b[0] == 'peak': sos = _sos_peak(b[1], b[2], b[3], sr)[None]
        elif b[0] == 'low': sos = _sos_shelf(b[1], b[2], sr, False)[None]
        elif b[0] == 'high': sos = _sos_shelf(b[1], b[2], sr, True)[None]
        elif b[0] == 'hp': sos = signal.butter(2, b[1], 'highpass', fs=sr, output='sos')
        elif b[0] == 'lp': sos = signal.butter(2, min(b[1], sr * 0.45), 'lowpass', fs=sr, output='sos')
        x = signal.sosfilt(sos, x, axis=0)
    return x
# --- repair ---
def declip(x, rel=0.995):
    x = x.copy(); pk = np.abs(x).max()
    if pk < 0.97: return x, 0
    fixed = 0
    for c in range(x.shape[1]):
        y = x[:, c]; bad = np.abs(y) >= rel * pk; d = np.diff(np.r_[0, bad.astype(np.int8), 0]); s = np.where(d == 1)[0]; e = np.where(d == -1)[0]
        for a, b in zip(s, e):
            if b - a < 2 or a < 8 or b + 8 > len(y): continue
            idx = np.r_[a - 8:a, b:b + 8]; cs = CubicSpline(idx, y[idx]); seg = cs(np.arange(a, b))
            # keep the sign and never go below the clipped level (the true peak was higher)
            y[a:b] = np.sign(y[a]) * np.maximum(np.abs(seg), np.abs(y[a:b])); fixed += 1
        x[:, c] = y
    return x / max(1.0, np.abs(x).max() / 0.98), fixed
# --- dynamics ---
def env_follow(m, sr, att, rel):
    a = np.exp(-1 / (att * sr)); r = np.exp(-1 / (rel * sr)); y = np.abs(m)
    # one-pole asymmetric follower (vectorised by blocks would be nicer; plain loop on a decimated signal)
    dec = 8; yd = np.sqrt(np.mean(y[:len(y) // dec * dec].reshape(-1, dec) ** 2, 1)); out = np.empty_like(yd); v = 0.0
    ad = a ** dec; rd = r ** dec
    for i, s in enumerate(yd): v = (ad * v + (1 - ad) * s) if s > v else (rd * v + (1 - rd) * s); out[i] = v
    return np.repeat(out, dec)[:len(m)] if len(out) * dec >= len(m) else np.r_[np.repeat(out, dec), np.full(len(m) - len(out) * dec, out[-1])]
def transient(x, attack_db=4.0, sustain_db=0.0, sr=SR):
    """attack/sustain shaper: fast vs slow envelope difference -> gain"""
    m = np.abs(x).max(1); f = env_follow(m, sr, 0.0005, 0.03) + 1e-9; s = env_follow(m, sr, 0.02, 0.03) + 1e-9
    d = np.clip(20 * np.log10(f / s) / 6.0, 0, 1); sus = np.clip(20 * np.log10(s / f) / 6.0, 0, 1)
    g = 10 ** ((attack_db * d + sustain_db * sus) / 20); g = np.convolve(g, np.ones(48) / 48, 'same'); return x * g[:, None]
def impose_decay(x, t_hold, tau, depth_db=30.0, sr=SR):
    """make a flat (compressed) sustain decay: after t_hold the level follows exp(-t/tau) relative to the hold level (attenuation only)"""
    m = np.abs(x).max(1); e = env_follow(m, sr, 0.005, 0.12) + 1e-9; n = len(x); t = np.arange(n) / sr; k = int(t_hold * sr)
    if k >= n: return x
    ref = e[max(0, k - int(0.02 * sr)):k + 1].max(); target = ref * np.exp(-(t - t_hold) / tau); target = np.maximum(target, ref * 10 ** (-depth_db / 20))
    g = np.ones(n); g[k:] = np.minimum(1.0, target[k:] / e[k:]); g = np.convolve(g, np.ones(240) / 240, 'same'); g[:k] = 1; return x * g[:, None]
def limiter(x, ceil_db=-1.0, rel=0.08, look=0.002, sr=SR):
    c = 10 ** (ceil_db / 20); la = int(look * sr); pk = np.abs(x).max(1)
    need = np.minimum(1.0, c / np.maximum(pk, 1e-9)); need = np.r_[need[la:], np.ones(la)]
    need = -signal.lfilter([1], [1], -np.minimum.accumulate(np.ones(1)) if False else need)  # placeholder (kept simple below)
    # moving min over the look-ahead window, then release smoothing
    from scipy.ndimage import minimum_filter1d
    g = minimum_filter1d(need, size=2 * la + 1); r = np.exp(-1 / (rel * sr)); out = np.empty_like(g); v = 1.0
    gd = g[::4]; od = np.empty_like(gd); r4 = r ** 4
    for i, s in enumerate(gd): v = s if s < v else (r4 * v + (1 - r4) * s); od[i] = v
    out = np.repeat(od, 4)[:len(g)]; out = np.minimum(out, g)
    return np.clip(x * out[:, None], -c, c)
def soft_sat(x, drive_db=3.0):
    k = 10 ** (drive_db / 20); return np.tanh(x * k) / np.tanh(k)
# --- space ---
def tail_ir(rt60, sr=SR, pre=0.02, er=((0.045, 0.35), (0.09, 0.25), (0.16, 0.14)), dark=0.45, seed=7, width=0.9):
    """open-sea / harbour tail: early slap reflections + diffuse noise decaying with rt60; highs decay faster (dark x rt)"""
    rng = np.random.default_rng(seed); n = int((pre + rt60 * 1.1) * sr); t = np.arange(n) / sr
    ir = np.zeros((n, 2))
    for c in range(2):
        nz = rng.standard_normal(n); lo = signal.sosfilt(signal.butter(2, 700, 'lowpass', fs=sr, output='sos'), nz); hi = nz - lo
        lo *= np.exp(-6.91 * t / rt60); hi *= np.exp(-6.91 * t / (rt60 * dark)); d = lo + 0.6 * hi; d[:int(pre * sr)] = 0
        d *= np.minimum(1, (t - pre).clip(0) / 0.03)   # 30 ms fade-in of the diffuse part
        ir[:, c] = d / np.sqrt((d ** 2).sum() + 1e-12)
    ir[:, 1] = width * ir[:, 1] + (1 - width) * ir[:, 0]
    for dt, g in er:
        i = int(dt * sr); ir[i, 0] += g * (1.0 if dt < 0.1 else 0.7); ir[min(n - 1, i + int(0.007 * sr)), 1] += g
    return ir
def add_tail(x, rt60, wet_db, sr=SR, lp=None, **kw):
    ir = tail_ir(rt60, sr, **kw); m = x.mean(1)
    if lp: m = eq(m[:, None], [('lp', lp)])[:, 0]
    w = np.stack([signal.fftconvolve(m, ir[:, c]) for c in range(2)], 1)
    y = np.zeros((len(w), 2)); y[:len(x)] += x; y += w * 10 ** (wet_db / 20) * 0.25; return y
def pitch(x, semis):
    if abs(semis) < 1e-6: return x
    r = 2 ** (semis / 12); n = int(len(x) / r); return signal.resample(x, n, axis=0) if len(x) < 400000 else signal.resample_poly(x, 1000, int(1000 * r), axis=0)
def norm_lufs(x, target=-18.0, ceil_db=-1.0):
    y = gain_db(x, target - lufs(x)); return limiter(y, ceil_db) if np.abs(y).max() > 10 ** (ceil_db / 20) else y
def mix_at(dst, src, t, g=1.0, sr=SR):
    i = int(t * sr); n = min(len(src), len(dst) - i)
    if n > 0: dst[i:i + n] += g * src[:n]
def load_fix(p, sr=SR):
    """load, repair hard clipping at the native rate, then resample"""
    x, r = sf.read(p, always_2d=True, dtype='float64')
    x, n = declip(x)
    if x.shape[1] == 1: x = np.repeat(x, 2, 1)
    if r != sr:
        g = np.gcd(int(r), sr); x = signal.resample_poly(x, sr // g, int(r) // g, axis=0)
    return x, n
# ---------------------------------------------------------------- the style recipe (learned from the pack's measurements, applied to the game's OWN waves; README 23.12 section 3)
RECIPES = {
    #  eq                                                                          atk  hold  tau   rt60 wet  sub
    'mg':     ([('hp', 45), ('peak', 320, -2.5, 1.0), ('peak', 3200, 4.0, 0.9), ('high', 8000, 2.0)],          5.0, 0.05, 0.10, 1.6, -16, None),
    'aa20':   ([('hp', 40), ('peak', 300, -2.5, 1.0), ('peak', 3000, 4.5, 0.9), ('high', 8000, 2.0)],          5.0, 0.06, 0.14, 2.0, -14, None),
    'aa25':   ([('hp', 38), ('low', 90, 1.5), ('peak', 1200, 2.5, 1.2), ('peak', 3000, 6.0, 0.9), ('high', 7000, 3.0)],              5.0, 0.07, 0.16, 2.2, -14, None),
    'mid':    ([('hp', 35), ('low', 80, 1.5), ('peak', 350, -2.0, 1.0), ('peak', 2800, 4.0, 0.8), ('high', 8000, 1.5)], 4.0, 0.08, 0.35, 3.0, -12, None),
    'medium': ([('hp', 25), ('low', 70, 1.0), ('peak', 250, -2.5, 0.9), ('peak', 2500, 4.0, 0.8), ('high', 7000, 2.0)], 3.0, 0.15, 0.9, 5.0, -10, (-9, 110)),
    'heavy':  ([('hp', 22), ('low', 55, 2.0), ('peak', 220, -3.0, 0.9), ('peak', 2000, 3.5, 0.8), ('high', 6500, 2.5)], 3.0, 0.25, 1.6, 7.5, -8, (-7, 90)),
    'torp':   ([('hp', 40), ('peak', 300, -2.0, 1.0), ('peak', 1800, 2.5, 0.9), ('high', 7000, 1.5)],          3.0, 0.20, 0.45, 1.6, -14, None),
    'depth':  ([('hp', 22), ('low', 60, 2.5), ('peak', 300, -2.0, 1.0), ('peak', 2200, 2.0, 1.0)],              4.0, 0.20, 0.8, 3.5, -10, (-6, 80)),
    'air':    ([('hp', 50), ('peak', 350, -2.0, 1.0), ('peak', 3200, 3.5, 0.9), ('high', 8000, 1.5)],          4.0, 0.04, 0.08, 1.0, -18, None),
}
def recipe(x, cls, single=True, tail=True):
    e, atk, hold, tau, rt, wet, sub = RECIPES[cls]
    y = eq(x, e); y = transient(y, atk)
    if single: y = impose_decay(y, hold, tau, depth_db=28)
    if sub:   # self-layer: the same wave an octave down, low-passed (weight without new material)
        s = eq(pitch(x[:int(1.8 * SR)], -12), [('lp', sub[1]), ('lp', sub[1])]); s = fade(s, 0, 0.6); y = y.copy(); n = min(len(s), len(y)); y[:n] += gain_db(s[:n], sub[0])
    if tail: y = fade(add_tail(y, rt, wet), 0, 0.4)
    return y
def onset(x, rel_db=30):
    m = np.abs(x).max(1); return max(0, int(np.argmax(m > m.max() * 10 ** (-rel_db / 20))) - int(0.002 * SR))
def lead(x): return x[onset(x):]
def trim_tail(w, db=-66):
    m = np.abs(w).max(1); k = np.where(m > m.max() * 10 ** (db / 20))[0]; return fade(w[:k[-1] + 1], 0, 0.05) if len(k) else w
