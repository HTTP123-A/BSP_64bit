# loudness.py - the loudness of every weapon sound as the player hears it: bank wave x the game's own playback gains, distance curves and filters.
# One shot (or one gun firing, for loops) straight in front of the camera, for the original game, the mod without and with the sound layer.
#   python -B tools/sfx_layer/loudness.py table [--layer DIR] [--dist 60 300 1000] [--tab dev.tsv] [--json out.json]
#   import loudness; loudness.measure('planes.fev:planes/muzzle/muzzle5inch/muzzle_5_inch', 300, layer=loudness.LAYER)
# Two playback routes:
#   event   "planes.fev:planes/.../name[~tag]": fmod_events.h ev_update: event volume x volume curves x wave volume x fades at the point where the "Loop"
#           parameter waits; mixer on and the name is a family of aa_mix.h: x (trimDb + kLayerTrimDb with the layer) x DistMakeup, the distance low-pass, and the AA bus
#           (presence, shelf, echo; all but the K_BIG families). Other events: the Distance1..4 group of sound\soundsetup.lua.
#   direct  "sound/muzzle/x.fsb": no .def beside the bank, so the exe takes its defaults (aup_sound4.h sample_construct_a84d70): kind 0 = 2D, volume 1. The bank is
#           opened with mode 0xA4A (2D) and only its subsound 0 plays (vfsa_r4_6_sound.h sound_load_fsb_bank_a823f0). 2D = no distance, no pan, no group, no trims.
#           The exe asks setSpeakerMix(1 x 8) (aup_sound.h channel_create_paused_a7a4c0); our mixer folds that to 1 + 0.7071 + 1 + 1 = 3.707 a side, +11.4 dB
#           (au_engine.cpp FmodGains). What fmodex 4.18 did with it is NOT measured: DIRECT_GAIN_2009 below is an estimate.
# Result: lufs (BS.1770 integrated), lufs_short (highest 400 ms), peak_db, gain_db (channel gain without the filters) of the sound on the mix, BEFORE the master chain;
# heard_*: after the master chain (system compressor and limiter; mixer=False: compressor and the hard clip at full scale). Loops: 3 s. Several waves: weighted mean (peaks: highest).
# Not in the numbers: the massed-fire bed, several barrels at once, pan to the side, the random pitch, ducking.
# Read from the sources at run time, so a change there is measured: trims and distance rules (aa_mix.h), AA bus settings and the setSpeakerMix fold (au_engine.cpp), soundsetup.lua.
# Written here again, to be kept in step by hand: the rules of ev_update, the shape of the AA bus and of the master chain, the pan law, the 2D route of the direct banks. Game folder and layer: read only; no audio is written anywhere.
import argparse, functools, itertools, json, os, re, struct, sys
import numpy as np
from scipy import signal
H = os.path.dirname(os.path.abspath(__file__)); ROOT = os.path.normpath(os.path.join(H, '..', '..'))
for _p in (H, os.path.join(ROOT, 'tools', 'aa_audio')):
    if _p not in sys.path: sys.path.insert(0, _p)
import fsbio, fev

GAME = r'C:\BSP\BSP_Source\out\game'
LAYER = r'D:\BSP_work\audio_1223\sfx_layer\overlay\sound_layer'
TAB = r'D:\BSP_work\gunsound2\tab\dev.tsv'
AA_MIX = os.path.join(ROOT, 'src', 'x64', 'imports', 'audio', 'aa_mix.h')
ENGINE = os.path.join(ROOT, 'src', 'x64', 'imports', 'audio', 'au_engine.cpp')
SR = 48000
LOOP_S = 3.0            # a loop is measured over this long
SILENT = -120.0         # dB written for "no sound at all"
DIRECT_GAIN_2009 = 1.0  # ESTIMATE, used with mixer=False: gain a side of a 2D channel after setSpeakerMix(1 x 8) in fmodex 4.18, stereo output (speakers that are not there ignored)

# what fires each sound: (calibre in mm, name), for the order of the table and the inversions. Single shots of guns only are compared with each other
GUNS = {
    'muzzle_50calaa': (28, '1.1" / 20-28 mm shots'), 'muzzle_50calaa~m2': (12.7, 'Vickers .50 quad'), 'muzzle_50calaa~t96': (25, 'Type 96 25 mm shots'), 'muzzle_50calaa~mk38': (25, 'Mk 38 25 mm'),
    'muzzle_bofors': (40, '40 mm Bofors, 37 mm'), 'muzzle_5_inch~3in50': (76, '3"/50, 76 mm'), 'muzzle_5_inch': (127, '5" (event)'), 'muzzle_5_inch2.fsb': (127, '3.9-5" (direct)'),
    'muzzle_140mm.fsb': (140, '5.25-5.5" (direct)'), 'muzzle_6_inch.fsb': (178, '6-8" (direct)'), 'muzzle_12_inch.fsb': (305, '12" (direct)'), 'muzzle_14_inch': (356, '14" (event)'),
    'muzzle_nagato.fsb': (406, '15-16" (direct)'), 'muzzle_jamato': (460, '18" (event)'), 'muzzle_1600.fsb': (508, '20" (direct)'),
}

# ---------------------------------------------------------------- numbers from the sources
def _text(p): return open(p, encoding='utf-8', errors='replace').read()
def _one(rx, s, what):
    m = re.search(rx, s, re.S)
    if not m: raise RuntimeError('loudness.py: %s not found, the source has changed' % what)
    return m
F_ = r'(-?[\d.]+)f?'
@functools.lru_cache(None)
def mix_rules():
    """families, trims and distance rules of aa_mix.h; the AA bus of au_engine.cpp"""
    s = _text(AA_MIX)
    body = re.sub(r'//[^\n]*', '', _one(r'kFamilies\[\] = \{(.*?)\n\};', s, 'kFamilies').group(1))
    fam = [(m[0].lower(), m[1], float(m[2])) for m in re.findall(r'\{"(\w+)",\s*K_(\w+),\s*%s,\s*%s,\s*%s,\s*%s,' % (r'-?[\d.]+f?', r'-?[\d.]+f?', r'-?[\d.]+f?', F_), body)]
    lt = [float(x) for x in re.findall(F_ + r'(?=[,\s]|$)', _one(r'kLayerTrimDb\[\] = \{([^}]*)\}', s, 'kLayerTrimDb').group(1))]
    if len(fam) != body.count('{"') or len(fam) != len(lt) or not fam: raise RuntimeError('loudness.py: %d families, %d layer trims read from aa_mix.h' % (len(fam), len(lt)))
    cut = [float(x) for x in _one(r'DistCutoff\(float d\) \{ return std::clamp\(%s \* std::pow\(%s / std::max\(d, [\d.]+f\), %s\), %s, %s\)' % ((F_,) * 5), s, 'DistCutoff').groups()]
    mk = [float(x) for x in _one(r'DistMakeup\(float d\) \{ return DbToLin\(%s \* std::clamp\(\(d - %s\) / %s, 0\.f, 1\.f\)\)' % ((F_,) * 3), s, 'DistMakeup').groups()]
    bg = [float(x) for x in _one(r'BigMakeup\(float d\) \{ return DbToLin\(%s \* std::clamp\(\(d - %s\) / %s, 0\.f, 1\.f\)\)' % ((F_,) * 3), s, 'BigMakeup').groups()] if 'BigMakeup(float d)' in s else [0.0, 0.0, 1.0]   # an older header has none
    bus = {int(a): float(b) for a, b in re.findall(r'n->p\[(\d)\] = %s;' % F_, _one(r'if \(d\.type == aamix::kAaBusDsp\) \{([^}]*)\}', _text(ENGINE), 'the AA bus defaults').group(1))}
    if sorted(bus) != list(range(8)): raise RuntimeError('loudness.py: AA bus parameters %s' % sorted(bus))
    return dict(fam={n: (k, t, l) for (n, k, t), l in zip(fam, lt)}, cut=cut, makeup=mk, big=bg, bus=bus)
@functools.lru_cache(None)
def direct_gain_port():
    """gain a side of a 2D channel in our mixer after setSpeakerMix(1 x 8): the fold of au_engine.cpp FmodGains, then the limit of ApplyAll"""
    s = _text(ENGINE); sides = []
    for v in 'LR':
        t = _one(r'if \(c\.hasMix\) \{.*?g%s = ([^;]*);' % v, s, 'the setSpeakerMix fold').group(1); k = [re.fullmatch(r'(?:([\d.]+)f? \* )?c\.mix\[\d\]', x.strip()) for x in t.split('+')]
        if not all(k): raise RuntimeError('loudness.py: the setSpeakerMix fold has changed: ' + t)
        sides.append(sum(float(x.group(1) or 1) for x in k))
    if sides[0] != sides[1]: raise RuntimeError('loudness.py: the setSpeakerMix fold is not the same on both sides')
    return min(float(_one(r'gL = std::min\(gL, %s\)' % F_, s, 'the gain limit').group(1)), sides[0])
def dist_cutoff(d): a, d0, e, lo, hi = mix_rules()['cut']; return min(hi, max(lo, a * (d0 / max(d, d0)) ** e))
def dist_makeup(d, which='makeup'): db, a, w = mix_rules()[which]; return 10 ** (db * min(1.0, max(0.0, (d - a) / w)) / 20)

@functools.lru_cache(None)
def setup(game=None):
    """sound\\soundsetup.lua: distance bands, volume and low-pass of the Distance groups, the system compressor"""
    s = re.sub(r'--[^\n]*', '', _text(os.path.join(game or GAME, 'sound', 'soundsetup.lua')))
    bands = [float(_one(r'\bSoundDistance%d\s*=\s*([\d.]+)' % i, s, 'SoundDistance%d' % i).group(1)) for i in (1, 2, 3, 4)]
    def group(n): return _one(r'Channelgroups\["%s"\]=(.*?)(?=\nChannelgroups\[|\nListeners|\Z)' % n, s, 'group ' + n).group(1)
    def val(g, k, d): m = re.search(r'\["%s"\]\s*=\s*(-?[\d.]+)' % k, g); return float(m.group(1)) if m else d
    out = [(1.0, None)] + [(val(group('Distance%d' % i), 'Volume', 1.0), val(group('Distance%d' % i), 'Cutoff', None)) for i in (1, 2, 3, 4)]
    c = group('System')   # the exe asks for "Threshold" (aup_sound4.h kDsp3, 0 when missing); the game's file spells it "Treshold", so it is 0 dB
    return dict(bands=bands, groups=out, comp=(val(c, 'Threshold', 0.0), val(c, 'Attack', 50.0), val(c, 'Release', 50.0), val(c, 'Gain', 0.0)))

# ---------------------------------------------------------------- planes.fev
@functools.lru_cache(None)
def project(game=None):
    path = os.path.join(game or GAME, 'sound', 'events', 'planes.fev'); ev, props, sets = fev.read(path); d = open(path, 'rb').read(); at = 0
    def text(s): b = s.encode('latin1') + b'\0'; return struct.pack('<I', len(b)) + b
    def find(b):
        nonlocal at
        k = d.find(b, at)
        if k < 0: raise RuntimeError('loudness.py: planes.fev record not found')
        at = k + len(b)
    for e in ev.values():   # fev.py leaves out where a parameter waits for keyOff (the sustain point of the loops): read it here, records in file order
        find(text(e['name']) + struct.pack('<32I', *e['raw']))
        for p in e['params']:
            find(text(p['name']) + struct.pack('<fffI', p['vel'], p['lo'], p['hi'], p['flags'])); n, = struct.unpack_from('<I', d, at + 8)
            p['hold'] = list(struct.unpack_from('<%df' % n, d, at + 12))
    return ev, props, sets
def curve(pts, x):   # fmod_events.h curve()
    if not pts: return 1.0
    if x <= pts[0][0]: return pts[0][1]
    for (x0, a, _), (x1, b, s) in zip(pts, pts[1:]):
        if x < x1:
            t = (x - x0) / (x1 - x0)
            if s == 1: return a + (b - a) * t * t * (3 - 2 * t)
            if s != 4: return a + (b - a) * t
            g = lambda u: (2.0 ** (-10 * u) - 1 / 1024) / (1 - 1 / 1024)
            return b + (a - b) * g(t) if a > b else a + (b - a) * g(1 - t)
    return pts[-1][1]
def fade(kind, t, into):   # fmod_events.h fade()
    t = min(1.0, max(0.0, t))
    if kind == 7 and into: return (1 - 2.0 ** (-5 * t)) * 32 / 31
    return t ** 0.5 if kind in (0, 7) else t

# ---------------------------------------------------------------- banks
@functools.lru_cache(None)
def bank_index(game):
    out = {}
    for base in ('muzzle', 'events', 'explosions', 'impact', 'splash', 'engines', 'environment'):
        p = os.path.join(game, 'sound', base)
        for f in (os.listdir(p) if os.path.isdir(p) else ()):
            if f.lower().endswith('.fsb'): out.setdefault(f.lower(), os.path.join(p, f))
    return out
@functools.lru_cache(None)
def layer_index(layer):
    out = {}
    if layer:
        for l in _text(os.path.join(layer, 'layer.tsv')).splitlines():
            k = l.strip().split('\t')
            if len(k) == 2 and not l.startswith('#'): out[k[0].lower()] = os.path.join(layer, *k[1].split('/'))
    return out
def bank_path(name, layer, game=None):   # imp_fmod.cpp layer_read: by file name, the layer first
    name = re.split(r'[\\/]', name)[-1].lower(); p = layer_index(layer).get(name) or bank_index(game or GAME).get(name)
    if not p: raise FileNotFoundError(name)
    return p
def _ima(data, ch, n):   # fsbio._ima for all blocks at once (a block starts with its own predictor and index)
    b = len(data) // (36 * ch); raw = np.frombuffer(data, np.uint8)[:b * 36 * ch].reshape(b, 9, ch, 4)
    p = raw[:, 0, :, :2].copy().view('<i2')[..., 0].astype(np.int64); i = np.minimum(raw[:, 0, :, 2].astype(np.int64), 88); out = np.zeros((b, 64, ch), np.int16)
    step, idx = np.array(fsbio.STEP), np.array(fsbio.IDX)
    for k in range(64):
        by = raw[:, 1 + k // 8, :, (k % 8) // 2].astype(np.int64); nib = by >> 4 if k & 1 else by & 15; st = step[i]
        dl = (st >> 3) + st * ((nib >> 2) & 1) + (st >> 1) * ((nib >> 1) & 1) + (st >> 2) * (nib & 1)
        p = np.clip(np.where(nib & 8, p - dl, p + dl), -32768, 32767); i = np.clip(i + idx[nib & 7], 0, 88); out[:, k] = p
    return out.reshape(-1, ch)[:n]
@functools.lru_cache(None)
def _bank(path, stamp): return fsbio.parse(open(path, 'rb').read())[1]
@functools.lru_cache(256)
def _wave(path, stamp, index):
    s = _bank(path, stamp)[index]
    return (_ima(s['data'], s['ch'], s['frames']).astype(np.float64) / 32768.0 if s['mode'] & fsbio.S_IMA else fsbio.decode(s)), s['freq']
def wave(path, index): return _wave(path, os.stat(path).st_mtime_ns, index)

# ---------------------------------------------------------------- filters of the mixer
def lp_simple(x, hz):   # FMOD LowpassSimple: twice y += k (x - y), k = w / (1 + w); au_engine.cpp ApplyDspParams
    if hz >= 21990: return x
    w = 2 * np.pi * min(22000.0, max(10.0, hz)) / SR; k = w / (1 + w)
    for _ in range(2): x = signal.lfilter([k], [1, k - 1], x, axis=0)
    return x
def aa_bus(x):   # au_engine.cpp FxProcess, type kAaBusDsp, no ducking
    p = mix_rules()['bus']; one = lambda y, hz: signal.lfilter([1 - np.exp(-2 * np.pi * hz / SR)], [1, -np.exp(-2 * np.pi * hz / SR)], y, axis=0)
    x = np.pad(x, ((0, int((max(p[3], p[4]) / 1000 + 0.02) * SR)), (0, 0)))
    y = x + (10 ** (p[7] / 20) - 1) * (one(x, 7000.0) - one(x, 2200.0)); dry = y + (10 ** (p[1] / 20) - 1) * (y - one(y, p[0]))
    def late(z, ms): n = int(ms * 0.001 * SR); return np.pad(z, ((n, 0), (0, 0)))[:len(z)]
    return dry + p[2] * one(0.6 * late(dry[:, ::-1], p[3]) + 0.4 * late(dry, p[4]), p[5])
def master(x, limiter, game=None):
    """the system compressor, then our limiter (au_limiter.h) or, 2009, the clip of the 16-bit output"""
    thr, at, rl, gain = setup(game)['comp']; thr = 10 ** (thr / 20); mk = 10 ** (gain / 20); pk = np.abs(x).max(1)
    if pk.max(initial=0) > thr:
        a, r = np.exp(-1 / (max(1.0, at) * 0.001 * SR)), np.exp(-1 / (max(1.0, rl) * 0.001 * SR)); env = 0.0; g = np.ones(len(x))
        for i, v in enumerate(pk.tolist()):
            env = a * env + (1 - a) * v if v > env else r * env + (1 - r) * v
            if env > thr: g[i] = thr / env
        x = x * g[:, None]
    x = x * mk; pk = np.abs(x).max(1)
    if pk.max(initial=0) <= 1.0: return x
    if limiter:
        rel = 1 - np.exp(-1 / (0.150 * SR)); g = 1.0; out = np.ones(len(x))
        for i, v in enumerate(pk.tolist()):
            if v > 1.0 and 1.0 / v < g: g = 1.0 / v
            if g < 1.0:
                out[i] = g; g += (1.0 - g) * rel
                if g > 0.9999: g = 1.0
        x = x * out[:, None]
    return np.clip(x, -1, 1)

# ---------------------------------------------------------------- the meter
def db(v): return max(SILENT, 20 * np.log10(v)) if v > 0 else SILENT
def meter(x):
    """stereo at 48 kHz -> (integrated LUFS, highest 400 ms, sample peak dB); BS.1770-4 without the absolute gate (levels are set afterwards), short sounds padded to 0.45 s"""
    peak = np.abs(x).max(initial=0)
    if peak <= 0: return SILENT, SILENT, SILENT
    if len(x) < 0.45 * SR: x = np.pad(x, ((0, int(0.45 * SR) + 1 - len(x)), (0, 0)))
    y = signal.lfilter([1.53512485958697, -2.69169618940638, 1.19839281085285], [1, -1.69065929318241, 0.73248077421585], x, axis=0)
    y = signal.lfilter([1, -2, 1], [1, -1.99004745483398, 0.99007225036621], y, axis=0)
    c = np.r_[0.0, np.cumsum((y ** 2).sum(1))]; blk, hop = int(0.4 * SR), int(0.01 * SR); a = np.arange(0, len(c) - blk, hop); z = (c[a + blk] - c[a]) / blk
    L = lambda v: -0.691 + 10 * np.log10(max(v, 1e-12)); q = z[::10]; q = q[q > z.max() * 1e-6]; q = q[q > q.mean() / 10]   # gates: silence (60 LU under the loudest, for the absolute gate), then 10 LU under the mean; 100 ms steps
    return L(q.mean()), L(z.max()), db(peak)

# ---------------------------------------------------------------- the two routes
def split_event(sample):
    k = re.match(r'planes\.fev:([^~]+)(?:~(\w+))?$', sample.strip(), re.I)
    return (k.group(1).lower(), (k.group(2) or '').lower()) if k else (None, None)
def short(sample): return re.split(r'[\\/]', sample)[-1].lower()
def to_stereo(x, rate, seconds=None):   # as the mixer pans it: in front; mono 0.7071 a side, stereo as it is (FmodGains)
    if seconds: x = np.tile(x, (int(np.ceil(seconds * rate / len(x))), 1))[:int(seconds * rate)]
    if x.shape[1] == 1: x = np.repeat(x, 2, 1) * 0.5 ** 0.5
    if rate != SR: g = np.gcd(int(round(rate)), SR); x = signal.resample_poly(x, SR // g, int(round(rate)) // g, axis=0)
    return x
def event_plan(sample, dist, layer, game):
    """ev_update of one instance that has reached its waiting point: -> gain (linear, all layers), low-pass Hz, [(gain, [(weight, bank, index)], loop, rate factor)]"""
    ev, props, sets = project(game); name, tag = split_event(sample)
    if name not in ev: raise KeyError('event not in planes.fev: ' + sample)
    e = ev[name]; pr = e['prop']; par = e['params']; cut = None; plan = []
    banks = {w['bank'].lower() for l in e['layers'] for s in l['sounds'] for w in sets[s['set']]['waves']}
    if not (tag and all(b + '~' + tag + '.fsb' in layer_index(layer) for b in banks)): tag = ''   # find_event: the alias only with all its banks in the layer
    def at(p):   # normalised value of a parameter: the distance, or where it waits for keyOff, or its start
        k = par[p]
        if k['name'] == '(distance)': return (min(k['hi'], max(k['lo'], dist)) - k['lo']) / (k['hi'] - k['lo']) if k['hi'] > k['lo'] else 0.0
        return k['hold'][0] if k['vel'] and k['hold'] else 0.0
    for l in e['layers']:
        g = pr[0] * (1 - pr[3] * 0.5); octave = 4 * pr[1]; x = at(l['param'])
        if l['sounds'] and l['sounds'][0]['linear'] and pr[8] > pr[7]: g *= 1 - min(1.0, max(0.0, (dist - pr[7]) / (pr[8] - pr[7])))
        elif pr[7] > 0 and all(p['name'] != '(distance)' for p in par): g *= pr[7] / min(max(pr[8], pr[7]), max(pr[7], dist))
        for v in l['envs']:
            y = curve(v['pts'], at(v['param']))
            if v['kind'] & 8: g *= y
            elif v['kind'] & 16: octave += 8 * (y - 0.5)
            elif v['dsp'] == 'FMOD Lowpass Simple': cut = 10 * 2200 ** min(1.0, max(0.0, y))
        for s in l['sounds']:
            if not s['start'] <= x <= s['start'] + s['len']: continue
            q = sets[s['set']]; w = props[q['prop']]; h = g * s['vol'] * w[4] * (w[8] + (1 - w[8]) * 0.5); t = (x - s['start']) / s['len'] if s['len'] > 0 else 0.0
            if s['fin'] > 0 and t < s['fin']: h *= fade(s.get('tin', 0), t / s['fin'], True)
            if s['fout'] > 0 and t > 1 - s['fout']: h *= fade(s.get('tout', 0), (1 - t) / s['fout'], False)
            plan.append((h, [(k['weight'], k['bank'] + ('~' + tag if tag else '') + '.fsb', k['index']) for k in q['waves']], not s['loop'] & 1, 2.0 ** octave))
    return plan, cut, e['name'].lower()
@functools.lru_cache(4096)
def _unit(parts, chain, stamps):
    """meter of the waves of one variant (relative gains) through the linear filters: the level is added afterwards"""
    x = _signal(parts, chain); return meter(x)
def _signal(parts, chain):
    s = [to_stereo(*_rated(p, i, f), LOOP_S if loop else None) * g for g, p, i, loop, f in parts]; n = max(map(len, s)); x = sum(np.pad(y, ((0, n - len(y)), (0, 0))) for y in s)
    for c in chain: x = aa_bus(x) if c == 'bus' else lp_simple(x, c)
    return x
def _rated(path, index, f): x, r = wave(path, index); return x, r * f
@functools.lru_cache(4096)
def _heard(parts, chain, gain, limiter, game, stamps): return meter(master(_signal(parts, chain) * gain, limiter, game))

def measure(sample, dist, layer=None, mixer=True, game=None, direct_gain=None):
    """sample: as the Effects table writes it. dist: metres from the camera. layer: a sound_layer folder or None. mixer: True = the mod now (aa_mix=1), False = the
    game of 2009 (aa_mix off, direct banks with DIRECT_GAIN_2009). direct_gain: gain a side of the direct banks instead of these. -> dict, see the head of the file"""
    variants = []; dist = float(dist); note = ''   # (weight, gain, parts, chain)
    if split_event(sample)[0]:
        route = 'event'; plan, cut, name = event_plan(sample, dist, layer, game); chain = [] if cut is None else [cut]; g = 1.0; fam = mix_rules()['fam'].get(name) if mixer else None
        if fam:
            kind, trim, extra = fam; g = 10 ** ((trim + (extra if layer else 0.0)) / 20) * ((dist_makeup(dist, 'big') if layer else 1.0) if kind == 'BIG' else dist_makeup(dist))
            if cut is None: chain.append(dist_cutoff(dist))
            note = 'family %+.1f dB' % (trim + (extra if layer else 0.0))
        if fam and fam[0] != 'BIG': chain.append('bus')   # aa_first moves the event from its distance group to the AA bus
        else:
            s = setup(game); vol, hz = s['groups'][sum(dist >= b for b in s['bands'])]; g *= vol   # SoundSystem_SelectDistanceBand A79A40
            if hz: chain.append(hz)
        top = max([h for h, *_ in plan], default=0.0)
        if top <= 0: variants = []
        else:
            for pick in itertools.islice(itertools.product(*[w for _, w, _, _ in plan]), 64):
                weight = float(np.prod([k[0] for k in pick])); parts = tuple((h / top, bank_path(b, layer, game), i, loop, f) for (h, _, loop, f), (_, b, i) in zip(plan, pick))
                variants.append((weight, g * top, parts, tuple(chain)))
    else:
        route = 'direct'; g = direct_gain if direct_gain is not None else (direct_gain_port() if mixer else DIRECT_GAIN_2009); p = bank_path(sample, layer, game)
        mono = wave(p, 0)[0].shape[1] == 1; variants = [(1.0, g * (2 ** 0.5 if mono else 1.0), ((1.0, p, 0, False, 1.0),), ())]; note = '2D, subsound 0 of %d' % len(_bank(p, os.stat(p).st_mtime_ns))   # 2D mono: the full gain on both sides
    out = dict(sample=sample, dist=dist, route=route, note=note, waves=len(variants), banks=sorted({os.path.basename(k[1]) for v in variants for k in v[2]}))
    keys = ('lufs', 'lufs_short', 'peak_db'); hk = ('heard_lufs', 'heard_short', 'heard_peak_db')
    if not variants: out.update({k: SILENT for k in keys + hk + ('gain_db',)}); return out
    rows = []; tot = sum(v[0] for v in variants)
    for weight, gain, parts, chain in variants:
        stamps = tuple(os.stat(k[1]).st_mtime_ns for k in parts); u = [max(SILENT, v + db(gain)) for v in _unit(parts, chain, stamps)]
        rows.append((weight / tot, u, list(_heard(parts, chain, gain, mixer, game, stamps)) if u[2] > min(0.0, setup(game)['comp'][0]) else u))   # quieter than full scale: the master chain leaves it alone
    for names, k in ((keys, 1), (hk, 2)):
        for j, n in enumerate(names): out[n] = float(max(r[k][j] for r in rows) if j == 2 else sum(r[0] * r[k][j] for r in rows))
    out['gain_db'] = float(db(variants[0][1])); return out

# ---------------------------------------------------------------- the table
def samples(tab=TAB):
    """{Sample: [Effects rows]} of every muzzle sound of the table dump (lines "Effects<TAB>id<TAB>json")"""
    out = {}
    for l in open(tab, encoding='latin1'):
        k = l.rstrip('\n').split('\t', 2)
        if k[0] != 'Effects': continue
        r = json.loads(k[2])
        for x in (r.values() if isinstance(r, dict) else ()):
            if not isinstance(x, dict) or x.get('Type') != 'Sound': continue
            s = x.get('Sample'); s = [s] if isinstance(s, str) else list(s.values()) if isinstance(s, dict) else s or []
            for q in s:
                if 'muzzle' in q.lower() and int(k[1]) not in out.setdefault(q, []): out[q].append(int(k[1]))
    return out
def order(sample): return GUNS.get(short(sample), (0, ''))[0] or 9999
def inversions(rows, dist, config, key='lufs_short', margin=1.0):
    """[(louder small gun, quieter big gun, dB)] among the single shots of GUNS; rows: {(sample, config, dist): measure()}"""
    g = sorted({s for s, c, d in rows if short(s) in GUNS}, key=order); out = []
    for i, a in enumerate(g):
        for b in g[i + 1:]:
            x, y = rows[a, config, dist], rows[b, config, dist]
            if order(a) < order(b) and x.get(key, SILENT) > y.get(key, SILENT) + margin: out.append((a, b, x[key] - y[key]))
    return sorted(out, key=lambda v: -v[2])
CONFIGS = ('original', 'mod', 'layer')
def table(dists=(60, 300, 1000), layer=LAYER, tab=TAB):
    cfg = dict(original=dict(layer=None, mixer=False), mod=dict(layer=None, mixer=True), layer=dict(layer=layer, mixer=True)); rows = {}; ids = samples(tab)
    for s in ids:
        for c in CONFIGS:
            for d in dists:
                try: rows[s, c, d] = measure(s, d, **cfg[c])
                except (FileNotFoundError, KeyError) as x: rows[s, c, d] = dict(error='no bank' if isinstance(x, FileNotFoundError) else 'no event', missing=str(x))
    return ids, rows
def main():
    ap = argparse.ArgumentParser(description='loudness of the weapon sounds as the game plays them'); ap.add_argument('cmd', choices=['table']); ap.add_argument('--layer', default=LAYER)
    ap.add_argument('--dist', type=float, nargs='+', default=[60, 300, 1000]); ap.add_argument('--tab', default=TAB); ap.add_argument('--json'); a = ap.parse_args()
    ids, rows = table(a.dist, a.layer, a.tab); w = 21
    print('one shot / one gun in front of the camera. Each cell: integrated LUFS / highest 400 ms / peak dBFS on the mix, before the master chain; -- = silent; * = over full scale:\nthe limiter (2009: the clip) works, see the second table. "original" direct banks: gain a side %.2f, an ESTIMATE (DIRECT_GAIN_2009)' % DIRECT_GAIN_2009)
    print('%-36s %-20s' % ('', '') + ' |'.join(''.join('%*s' % (w, '%s %g m' % (c, d)) for d in a.dist) for c in CONFIGS)); f = lambda v: '--' if v <= SILENT else '%.1f' % v
    for s in sorted(ids, key=lambda s: (order(s), short(s))):
        def cell(m): return '%*s' % (w, m['error'][:w - 1] if 'error' in m else '--' if m['lufs'] <= SILENT + 60 else '%s/%s/%s%s' % (f(m['lufs']), f(m['lufs_short']), f(m['peak_db']), '*' if m['peak_db'] > 0 else ''))
        print('%-36s %-20s' % (short(s)[:36], (GUNS.get(short(s), (0, 'row ' + ','.join(map(str, ids[s][:4]))))[1])[:20]) + ' |'.join(''.join(cell(rows[s, c, d]) for d in a.dist) for c in CONFIGS))
    print('\nafter the master chain, where it changes anything (integrated / 400 ms / peak):')
    for (s, c, d), m in sorted(rows.items(), key=lambda k: (order(k[0][0]), short(k[0][0]), CONFIGS.index(k[0][1]), k[0][2])):
        if 'error' not in m and abs(m['heard_lufs'] - m['lufs']) > 0.05: print('  %-28s %-9s %5g m  %6.1f /%6.1f /%6.1f   (%.1f LU lost)' % (short(s), c, d, m['heard_lufs'], m['heard_short'], m['heard_peak_db'], m['lufs'] - m['heard_lufs']))
    print('\ncalibre order: a smaller gun more than 1 LU louder (highest 400 ms) than a bigger one')
    for c in CONFIGS:
        for d in a.dist: v = inversions(rows, d, c); print('  %-9s %5g m: %d%s' % (c, d, len(v), ''.join('\n      %-24s over %-24s by %5.1f' % (GUNS[short(x)][1], GUNS[short(y)][1], z) if rows[y, c, d]['lufs'] > SILENT + 60 else '\n      %-24s over %-24s (silent)' % (GUNS[short(x)][1], GUNS[short(y)][1]) for x, y, z in v)))
    if a.json: json.dump([dict(config=c, **m) for (s, c, d), m in rows.items()], open(a.json, 'w'), indent=1)
if __name__ == '__main__': main()
