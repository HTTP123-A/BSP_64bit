# sfx_layer.py - SFX_1223: the owner's choice of 23.12 ("Dung ban moi": the NEW weapon sounds of the A/B set, D:\BSP_work\audio_1223\ab\README.txt)
# as a separate data layer. Nothing of the game is overwritten: replacement banks go to <game>\sound_layer\<folder>\<bank>.fsb (FSB4 PCM16, the
# original's subsounds in the same order, planes.fev plays bank + index), listed in sound_layer\layer.tsv; the mixer reads them when boot\live.ini
# sfx_layer=1 (default; G64_SFX_LAYER wins), see src/x64/imports/imp_fmod.cpp layer_*. Effects rows that need a sound of their own play an event
# alias "event~tag" (fmod_events.h find_event): bank B is read as B~tag.fsb from the layer; without the layer the alias is the event itself.
#   python -B tools/sfx_layer/sfx_layer.py build [out]      the layer (default D:\BSP_work\audio_1223\sfx_layer\overlay\sound_layer) + layer_meta.json
#   python -B tools/sfx_layer/sfx_layer.py check [out]      the checks, each with its plant (count/order, clipping, loudness, era, off = old path)
#   python -B tools/sfx_layer/sfx_layer.py offcheck <old aa_render.exe> <new aa_render.exe>   layer off = byte-identical renders (old exe: tools/aa_audio
#                                                           built from the commit before SFX_1223, e.g. git archive 38a5f3fc8 src/x64 tools/aa_audio); plant: the layer on must differ
#   python -B tools/sfx_layer/sfx_layer.py tables <dir>     writes autoload\zz_weapon_sound.lua (GUNSND_1224, gun_table.py: every gun on the sound of its calibre) and appends the Effects rows / device lines (marker -- SFX_1223) to <dir>\scripts\datatables\...
#                                                           (a staging copy of the game's tables; refuses when the tables are not as expected; twice = no-op)
# LICENCE: the pack (E:\AUDIO\Basic sound effect files, the owner's friend, no licence) is PRIVATE: its sound may go into the owner's local install
# through this layer only, never into git, the web or a public package. This file holds no audio; the built banks stay outside git.
# GUNSND_1224 (owner 24.12: 5" guns hardly audible, MGs that sound like a jet's 30 mm, uneven levels): 'level' = dB against the game bank's own loudness, set with
# loudness.py so that the guns stand in the order of their calibres; tools/checks/gun_sound_ladder.py (run by build and check) keeps it so. 'wave' = the game bank the waves come from.
# Banks marked source 'recipe' are made only from the game's own waves (the style recipe learned from the pack, README section 3).
import json, os, re, sys, hashlib
os.environ.setdefault('OPENBLAS_NUM_THREADS', '1')   # the build runs 3 workers: one thread each (memory)
import numpy as np
from scipy import signal
H = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, H); sys.path.insert(0, os.path.join(H, '..', 'gun_sound'))
import dsp, fsbio
from dsp import SR

GAME = r'C:\BSP\BSP_Source\out\game'
PACK = r'E:\AUDIO\Basic sound effect files'
OUT = r'D:\BSP_work\audio_1223\sfx_layer\overlay\sound_layer'
TAG = 'SFX_1223'; MARKER = '-- SFX_1223'
CEIL_DB = -1.0          # peak ceiling (dBFS, sample peak of the 16-bit wave)
LU_TOL = 1.5            # loudness: within this of the family target
EV = 'planes.fev:planes/muzzle/'

# ---------------------------------------------------------------- what replaces what (README table, verdict column; owner 23.12 "Dung ban moi")
# era of the SOUND: 'ww2' (fits Second World War guns), 'modern' (post-1960 weapons only), 'any' (recipe on the game's own wave)
# kind per subsound: 'one' one-shot, 'loop' (seamless, original rate and length), 'end' (the stop sound of a loop), 'keep' (original bytes)
PLAN = [
    # bank, folder, alias tag, A/B row, era, source, note
    dict(bank='muzzle_bofors', folder='muzzle', row='01-02', era='ww2', source='pack', what='pack Bofors 40MM, 3 variants'),
    dict(bank='muzzle_50calAA', folder='muzzle', tag='m2', row='03', level=-4.5, era='ww2', source='pack', what='pack 12.5mm (Vickers .50 quad, Effects 791)'),
    dict(bank='muzzle_50calAA', folder='muzzle', tag='t96', row='13', level=1.0, era='any', source='recipe', what='Type 96 25 mm single shots from our Oerlikon end wave, recipe aa25 (Effects 747)'),
    dict(bank='muzzle_50calAA', folder='muzzle', tag='mk38', row='21', level=-1.2, era='modern', source='pack', what='pack 30mm, +1 semitone (Mk 38 25 mm, Effects 749)'),
    dict(bank='muzzle_5_inch', folder='muzzle', row='04-05', era='ww2', source='pack', what='pack 127mm, cut at 6 s before the click'),
    dict(bank='muzzle_5_inch', folder='muzzle', tag='3in50', row='11', era='any', source='recipe', what='3"/50: our 5" +4 semitones, recipe mid (Effects 790)'),
    dict(bank='muzzle_8_inch', folder='muzzle', tag='6in', row='06', level=-1.0, era='ww2', source='pack', what='pack 155 MM over the recipe medium (5.25-6.1 inch)'),
    dict(bank='muzzle_8_inch', folder='muzzle', row='06', era='ww2', source='pack', what='recipe medium + pack 155 MM layer -5 dB'),
    dict(bank='muzzle_14_inch', folder='muzzle', tag='12in', wave='muzzle_12_inch', row='07-10', level=-0.8, era='any', source='recipe', what='recipe heavy'),
    dict(bank='muzzle_14_inch', folder='muzzle', row='07', era='any', source='recipe', what='recipe heavy'),
    dict(bank='muzzle_jamato', folder='muzzle', tag='1600', wave='muzzle_1600', row='08', level=0.0, era='any', source='recipe', what='recipe heavy (clip repaired)'),
    dict(bank='muzzle_jamato', folder='muzzle', row='09', era='any', source='recipe', what='recipe heavy (clip repaired)'),
    dict(bank='muzzle_14_inch', folder='muzzle', tag='16in', wave='muzzle_nagato', row='10', level=0.8, era='any', source='recipe', what='recipe heavy'),
    dict(bank='muzzle_oerlikon', folder='muzzle', row='12', era='any', source='recipe', what='recipe aa20 on loop and end'),
    dict(bank='muzzle_torpedolaunch_surface', folder='muzzle', row='14', era='any', source='recipe', what='recipe torp (clip repaired)'),
    dict(bank='muzzle_torpedolaunch_underwater', folder='muzzle', row='14', era='any', source='recipe', what='recipe torp (MPEG source clips: repaired)'),
    dict(bank='muzzle_depthcharge_release', folder='muzzle', row='15', era='any', source='recipe', what='recipe torp'),
    dict(bank='muzzle_depthcharge_splash', folder='muzzle', row='15', era='any', source='recipe', what='recipe torp'),
    dict(bank='impact_medium_depthchargeunderwater', folder='impact', row='15', era='any', source='recipe', what='recipe depth (+ sub)'),
    dict(bank='impact_medium_depthchargesurface', folder='impact', row='15', era='any', source='recipe', what='recipe depth (+ sub)'),
    dict(bank='muzzle_us_fighter_50cal', folder='muzzle', row='16', level=2.3, era='any', source='recipe', what='recipe air on loop and end'),
    dict(bank='muzzle_heavy_fightergun', folder='muzzle', row='17', level=1.4, era='any', source='recipe', what='recipe air on loop and end'),
    dict(bank='muzzle_jp_fighter', folder='muzzle', row='18', level=-1.2, era='any', source='recipe', what='recipe air on loop and end'),
    dict(bank='muzzle_oerlikon', folder='muzzle', tag='ciws', row='19', level=-2.5, era='modern', source='pack', what='pack 20MM CIWS: steady gatling loop + end with tail (Phalanx, Effects 750)'),
    dict(bank='muzzle_oerlikon', folder='muzzle', tag='ak630', row='20', level=-2.0, era='modern', source='pack', what='pack GAU-8: gatling loop + end (AK-630 / H/PJ-11, Effects 751)'),
    dict(bank='muzzle_oerlikon', folder='muzzle', tag='30mm', wave='muzzle_jp_30mm', row='-', level=-2.0, era='any', source='recipe', what='recipe aa20 on the 30 mm loop and end of the game (MK 103 ship mounts: the plane event ends at 500 m)'),
    dict(bank='muzzle_us_20mm', folder='muzzle', tag='m61', row='22', level=4.5, era='modern', source='pack', what='pack 20mm JM-61A1: gatling loop + end (F-14 / F-15 / F-16, Effects of zz_weapon_sound.lua)'),
    dict(bank='muzzle_jp_30mm', folder='muzzle', tag='gsh30', row='22', level=0.5, era='modern', source='pack', what='pack GSH-30-1: loop + end (Su-25, Su-30)'),
    dict(bank='muzzle_jp_gunner', folder='muzzle', row='-', level=-7.2, era='any', source='gain', what='the game wave, turned down 13 dB as heard (a rear gunner was louder than a 14" gun)'),
    dict(bank='muzzle_light_fightergun', folder='muzzle', row='-', level=3.0, era='any', source='recipe', what='recipe air on loop and end'),
    dict(bank='muzzle_rocket_start', folder='muzzle', tag='bgm109', row='23', era='modern', source='pack', what='pack BGM-109 launch, 5 variants (missiles only: Effects 709, 737)'),
    dict(bank='explosion_big_ship', folder='explosions', row='24', era='any', source='recipe', what='recipe heavy on the two explosions, LFE kept'),
]
# not done, on purpose: muzzle_torpedotravel_underwater (decoded: peak
# -1.3 dBFS, no clipping: unchanged); muzzle_depthcharge_underwater_splash (not in the A/B).

# devices whose weapons are post-1960 (deviceclasses comments): the only ones that may play an 'modern' sound
MODERN_DEVICES = {675: 'Phalanx CIWS (Burke)', 684: '30mm CIWS', 787: 'AK-630M (Steregushchiy)', 788: 'H/PJ-11 (Type 055)', 785: 'Mk 38 25 mm (Burke)',
                  783: "Typhoon 25 mm (Sa'ar 5)", 690: 'Mk 75 OTO 76 mm (OHP)', 769: '5V55R (S-300F)', 686: 'P-1000', 687: 'YJ-18', 688: 'P-700', 695: 'Mk 13 GMLS',
                  674: 'SM-2 VLS', 676: 'Harpoon', 678: 'Tomahawk', 681: 'Standard VLS'}

# ---------------------------------------------------------------- the data part: Effects rows and device lines (appended, marker -- SFX_1223)
# alias rows: (Effects row, its Sound entry's old Sample, new Sample). New rows: copies of a row with the Sample changed. Device lines: (device, field, had, new)
ALIAS = [(747, EV + 'muzzle50calAA/muzzle_50calAA', EV + 'muzzle50calAA/muzzle_50calAA~t96'),
         (749, EV + 'muzzle50calAA/muzzle_50calAA', EV + 'muzzle50calAA/muzzle_50calAA~mk38'),
         (750, EV + 'muzzleus20mm/muzzle_us_20mm', EV + 'muzzleus20mm/muzzle_us_20mm~ciws'),
         (751, EV + 'muzzlejp30mm/muzzle_jp_30mm', EV + 'muzzlejp30mm/muzzle_jp_30mm~ak630'),
         (709, EV + 'muzzlerocketstart/muzzle_rocket_start', EV + 'muzzlerocketstart/muzzle_rocket_start~bgm109'),
         (737, EV + 'muzzlerocketstart/muzzle_rocket_start', EV + 'muzzlerocketstart/muzzle_rocket_start~bgm109')]
NEW_ROWS = {790: (5, 'MuzzleAA3in50', '3"/50 and 76 mm DP: its own sound (our 5" made smaller); was on 5 Muzzle5inch', EV + 'muzzle5inch/muzzle_5_inch~3in50'),
            791: (26, 'MuzzleAA50calVickersQuad', 'Vickers .50 quad (RN): the 12.5 mm sound; was on 26 Muzzle50calAA (which the 1.1" quad keeps)', EV + 'muzzle50calAA/muzzle_50calAA~m2')}
# (device, Bullet entry, field, had, new). 352 / 274 shell 2 stays on 501 (muzzle_5_inch2.fsb, a direct bank: no alias for those).
# B20.9 fix (23.12): no (352, 1) line: 352's Bullet[1] is commented out in the game's table (--[[ ]]); the line indexed nil while the class
# table loaded and the game stopped at the main menu ("Lua error outside of a protected call"). The readers are comment-aware now (gun_sound.lua_code).
DEVICE_LINES = [(361, 1, 'FireEfx', 5, 790), (361, 2, 'FireEfx', 5, 790), (395, 1, 'FireEfx', 5, 790), (395, 2, 'FireEfx', 5, 790),
                (690, 1, 'FireEfx', 5, 790), (690, 2, 'FireEfx', 5, 790), (342, 1, 'FireEfx', 26, 791)]
EFFECTS_REL = os.path.join('scripts', 'datatables', 'autoload', 'effects.lua')
ARCADE_REL = os.path.join('scripts', 'datatables', 'classtables', 'arcade', 'deviceclasses.lua')

# ---------------------------------------------------------------- building
rng = np.random.default_rng(1223)
def name_of(p): return (p['bank'] + ('~' + p['tag'] if p.get('tag') else '')).lower()
def path_of(p): return os.path.join(GAME, 'sound', p['folder'], p['bank'] + '.fsb')
def to48(x, rate):
    if x.shape[1] == 1: x = np.repeat(x, 2, 1)
    if rate != SR: g = np.gcd(int(rate), SR); x = signal.resample_poly(x, SR // g, int(rate) // g, axis=0)
    return x
def fixed(x):   # clip repaired at the native rate
    return dsp.declip(x)[0]
_pack = {}
def pack(n):
    if n not in _pack: _pack[n] = dsp.load_fix(os.path.join(PACK, n + '.wav'))[0]
    return _pack[n]
def loud(x, rate=SR):
    if rate != SR: x = to48(x, rate)
    if x.shape[1] == 1: x = np.repeat(x, 2, 1)
    return dsp.lufs(x)
def loop_loud(x, rate):   # a loop as it sounds: tiled to 3 s
    k = int(np.ceil(3.0 * rate / len(x))); return loud(np.tile(x, (k, 1)), rate)
def finish(y, target):
    """gain to the target loudness, sample peak <= CEIL (limiter only if needed); measured again after limiting / gating (quiet tails)"""
    y = dsp.trim_tail(y); c = 10 ** ((CEIL_DB - 0.1) / 20); g = target - dsp.lufs(y)
    for _ in range(5):
        z = dsp.gain_db(y, g)
        if np.abs(z).max() > c: z = dsp.limiter(z, CEIL_DB - 0.15)
        miss = target - dsp.lufs(z)
        if abs(miss) < 0.1: break
        g += min(miss, 3.0)
    return np.clip(z, -c, c)
def finish_loop(y, target, rate):
    """the same for a loop: limiter on the loop tiled 5 times, the middle period kept (seamless)"""
    n = len(y); c = 10 ** ((CEIL_DB - 0.1) / 20); g = target - loop_loud(y, rate)
    for _ in range(5):
        z = dsp.gain_db(y, g)
        if np.abs(z).max() > c: z = dsp.limiter(np.tile(z, (5, 1)), CEIL_DB - 0.15, sr=rate)[2 * n:3 * n]
        miss = target - loop_loud(z, rate)
        if abs(miss) < 0.1: break
        g += min(miss, 3.0)
    return np.clip(z, -c, c)
def loop_period(x, rate, f):
    """f on the loop tiled 3 times at its own rate; the middle period back: seamless, same length"""
    n = len(x); y = f(np.tile(x, (3, 1)), rate); return y[n:2 * n]
def loop_from(seg, n, xf):
    """a seamless loop of n frames from seg (n + xf frames): its end crossfaded into its start"""
    a = seg[:n].copy(); w = np.sin(np.linspace(0, np.pi / 2, xf)) ** 2; a[:xf] = a[:xf] * w[:, None] + seg[n:n + xf] * (1 - w[:, None]); return a
def steady(x, from_s=0.9):
    m = np.abs(x).max(1); env = np.convolve(m, np.ones(2400) / 2400, 'same'); k = int(from_s * SR)
    return k   # the pack gatlings are at full rate from about 0.6-0.8 s

LOOP_BANKS = ('muzzle_oerlikon', 'muzzle_us_fighter_50cal', 'muzzle_heavy_fightergun', 'muzzle_jp_fighter', 'muzzle_us_20mm', 'muzzle_jp_30mm', 'muzzle_jp_gunner', 'muzzle_light_fightergun')
def is_loop(bank, sub_name):   # the looped wave of a loop + end bank (the event loops it while firing; the other one is the stop sound)
    return bank in LOOP_BANKS and '_end' not in sub_name.lower()
def own_waves(subs): return [(to48(fixed(fsbio.decode(s)), s['freq'])) for s in subs]
def rhythm(g, k, about, span):
    """the length near about (frames, +- span) at which g repeats best from k on: a loop of whole shots"""
    m = np.abs(g).max(1); a = m[k:k + about] - m[k:k + about].mean(); n = [(float(np.dot(a, m[k + d:k + d + about] - m[k + d:k + d + about].mean())), d) for d in range(about - span, about + span, 8)]; return max(n)[1]
def build_bank(p, orig, wave=None):
    """-> [(kind, wave float (frames, ch), rate, target LUFS, source note)] one per original subsound"""
    b = p['bank'].lower(); tag = p.get('tag'); subs = orig
    dec = [fsbio.decode(s) for s in subs]; rates = [s['freq'] for s in subs]
    names = [s['name'].lower() for s in subs]
    own = [fixed(x) for x in dec]
    loops = [is_loop(b, nm) for nm in names]
    L = [loop_loud(x, r) if lp else loud(x, r) for x, r, lp in zip(own, rates, loops)]
    lv = p.get('level', 0.0); L = [l + lv for l in L]; fam = float(np.mean(L)); out = []
    def one(w, target, src): out.append(('one', w, SR, target, src))
    if b == 'muzzle_bofors':
        pb = dsp.fade(dsp.lead(pack('Bofors 40MM'))[:int(3.2 * SR)], 0, 0.6)
        for v in (pb, dsp.eq(pb, [('peak', 2600, -1.5, 1)]), dsp.eq(pb, [('low', 90, 1.0)])): one(finish(v, fam), fam, 'pack Bofors 40MM')
    elif b == 'muzzle_50calaa' and tag == 'm2':
        p12 = dsp.fade(dsp.lead(pack('12.5mm'))[:int(1.6 * SR)], 0, 0.5)
        for st in (0.0, -0.3, 0.3): one(finish(dsp.pitch(p12, st), fam), fam, 'pack 12.5mm')
    elif b == 'muzzle_50calaa' and tag == 't96':
        oe = to48(fixed(fsbio.decode(OERLIKON_END)), OERLIKON_END['freq']); shot = dsp.fade(dsp.lead(oe)[:int(0.35 * SR)], 0, 0.15)
        for st in (-0.5, -0.8, -0.2): one(finish(dsp.recipe(dsp.pitch(shot, st), 'aa25'), fam), fam, 'recipe aa25 on muzzle_oerlikon end')
    elif b == 'muzzle_50calaa' and tag == 'mk38':
        p30 = dsp.fade(dsp.lead(pack('30mm'))[:int(2.2 * SR)], 0, 0.6)
        for st in (1.0, 0.8, 1.2): one(finish(dsp.pitch(p30, st), fam), fam, 'pack 30mm')
    elif b in ('muzzle_5_inch', 'muzzle_5_inch2') and not tag:
        p5 = dsp.fade(dsp.lead(pack('127mm'))[:int(6.0 * SR)], 0, 1.5)   # the pack file ends in a click at 8.9 s
        p5 = dsp.impose_decay(p5, 0.3, 1.1, depth_db=45)   # v3 burst check (fletcher: 5" every 4 s a gun): the roll stays, but it gets out of the way of the next salvo
        for st in (0.0, -0.3, 0.3): one(finish(dsp.pitch(p5, st), fam), fam, 'pack 127mm')
    elif b == 'muzzle_5_inch' and tag == '3in50':
        for x, r in zip(own, rates):
            c3 = dsp.pitch(dsp.lead(to48(x, r)), 4)[:int(3.5 * SR)]; one(finish(dsp.recipe(c3, 'mid'), fam - 2.0), fam - 2.0, 'recipe mid on muzzle_5_inch +4 st')
    elif b == 'muzzle_8_inch' and tag == '6in':   # 155 mm = 6.1": the pack's own sample in front, a little of our medium gun a tone higher under it
        for x, r, st in zip(own, rates, (0.0, 0.4)):
            y = dsp.fade(dsp.pitch(dsp.lead(pack('155 MM')), st)[:int(6.0 * SR)], 0, 1.5); under = dsp.recipe(dsp.pitch(dsp.lead(to48(x, r)), 2), 'mid'); n = min(len(y), len(under)); y[:n] += dsp.gain_db(under[:n], dsp.lufs(y) - dsp.lufs(under) - 4)
            y = dsp.impose_decay(y, 0.35, 1.2, depth_db=45); one(finish(y, fam), fam, 'pack 155 MM + recipe mid -4 dB')
    elif b == 'muzzle_8_inch':
        lay = dsp.fade(dsp.eq(dsp.lead(pack('155 MM'))[:int(6.5 * SR)], [('lp', 2500), ('low', 80, 1.5)]), 0, 1.5)
        for x, r in zip(own, rates):
            c8r = dsp.recipe(dsp.lead(to48(x, r)), 'medium'); n = min(len(c8r), len(lay)); y = c8r.copy(); y[:n] += dsp.gain_db(lay[:n], dsp.lufs(c8r) - dsp.lufs(lay) - 5)
            one(finish(y, fam), fam, 'recipe medium + pack 155 MM -5 dB')
    elif b == 'muzzle_oerlikon' and tag == '30mm':
        w = [(is_loop(p['wave'], s['name']), fixed(fsbio.decode(s)), s['freq']) for s in wave]
        for lp, l in zip(loops, L):
            x, r = next((x, r) for k, x, r in w if k == lp)
            if lp: y = loop_period(x if x.shape[1] == 2 else np.repeat(x, 2, 1), r, lambda t, rr: dsp.eq(t, dsp.RECIPES['aa20'][0], sr=rr)); out.append(('loop', finish_loop(y, l, r), r, l, 'recipe aa20 on muzzle_jp_30mm (loop)'))
            else: one(finish(dsp.recipe(to48(x, r), 'aa20'), l), l, 'recipe aa20 on muzzle_jp_30mm')
    elif wave:   # the event of this gun class with the waves of another bank of the game
        w = own_waves(wave)
        for i in range(len(subs)): one(finish(dsp.recipe(dsp.lead(w[i % len(w)]), 'heavy'), fam), fam, 'recipe heavy on %s' % p['wave'])
    elif p['source'] == 'gain':
        for x, r, l, nm in zip(own, rates, L, names):
            y = np.repeat(x, 2, 1) if x.shape[1] == 1 else x
            if is_loop(b, nm): out.append(('loop', finish_loop(y, l, r), r, l, 'the game wave, level only'))
            else: one(finish(to48(x, r), l), l, 'the game wave, level only')
    elif b in ('muzzle_14_inch', 'muzzle_jamato'):
        for x, r in zip(own, rates): one(finish(dsp.recipe(dsp.lead(to48(x, r)), 'heavy'), fam), fam, 'recipe heavy')   # one level for all variants (the game's Yamato: 6.7 LU apart)
    elif not tag and b in ('muzzle_oerlikon', 'muzzle_us_fighter_50cal', 'muzzle_heavy_fightergun', 'muzzle_jp_fighter', 'muzzle_light_fightergun'):
        cls = 'aa20' if b == 'muzzle_oerlikon' else 'air'; e, atk = dsp.RECIPES[cls][0], dsp.RECIPES[cls][1]
        for x, r, l, nm in zip(own, rates, L, names):
            if not is_loop(b, nm):   # the stop sound: its 2 s tail rings after every burst, many mounts stop together (v3 runs): 2 LU under the original
                t = l - (2.0 if b == 'muzzle_oerlikon' else 0.0); one(finish(dsp.recipe(to48(x, r), cls), t), t, 'recipe %s' % cls)
            else:   # the loop: the recipe's EQ on the tiled loop, at its own rate and length (seamless). No transient shaping: the loop is as dense as
                    # the original (RMS -3 to -7 dBFS) and the limiter would take it back; shaped loops also blurred the v3 burst / plant checks (aa_ab.py check)
                y = loop_period(x if x.shape[1] == 2 else np.repeat(x, 2, 1), r, lambda t, rr: dsp.eq(t, e, sr=rr))
                y = finish_loop(y, l, r)
                out.append(('loop', y, r, l, 'recipe %s (loop)' % cls))
    elif b in ('muzzle_torpedolaunch_surface', 'muzzle_torpedolaunch_underwater', 'muzzle_depthcharge_release', 'muzzle_depthcharge_splash'):
        for x, r, l in zip(own, rates, L): one(finish(dsp.recipe(dsp.lead(to48(x, r)) if b.startswith('muzzle_torpedolaunch') else to48(x, r), 'torp'), l), l, 'recipe torp')
    elif b in ('impact_medium_depthchargeunderwater', 'impact_medium_depthchargesurface'):
        for x, r, l in zip(own, rates, L): one(finish(dsp.recipe(to48(x, r), 'depth'), l), l, 'recipe depth')
    elif tag in ('ciws', 'm61', 'ak630', 'gsh30'):
        src = {'ciws': '20MM CIWS', 'm61': '20mm JM-61A1', 'ak630': 'GAU-8', 'gsh30': 'GSH-30-1'}[tag]; g = dsp.lead(pack(src)); k = steady(g)
        n = int(round(0.60 * SR)); xf = int(0.03 * SR)
        if tag == 'gsh30': n = rhythm(g, k, n, int(0.02 * SR))   # single shots are heard at 1800 rpm: whole shots only
        lp = loop_from(g[k:k + n + xf], n, xf)
        end = dsp.fade(g[k + n:k + n + int(0.12 * SR)], 0.004, 0.06); end = dsp.fade(dsp.add_tail(end, 1.6, -16), 0, 0.3)
        for s, x, r, l, nm in zip(subs, own, rates, L, names):
            if not is_loop(b, nm): one(finish(end, l), l, 'pack %s (last shots + tail)' % src)
            else:
                y = finish_loop(lp, l, SR)
                out.append(('loop', y, SR, l, 'pack %s (steady loop, crossfaded)' % src))
    elif b == 'muzzle_rocket_start' and tag == 'bgm109':
        tk = dsp.fade(dsp.lead(pack('BGM 109 tomahawk cruise missile')), 0, 1.0)
        for st in (0.0, -0.4, 0.4, -0.2, 0.2)[:len(subs)]: one(finish(dsp.pitch(tk, st), fam), fam, 'pack BGM-109 launch')
    elif b == 'explosion_big_ship':
        for s, x, r, l, nm in zip(subs, own, rates, L, names):
            if 'lfe' in nm: out.append(('keep', None, r, l, 'original bytes'))
            else: one(finish(dsp.recipe(dsp.lead(to48(x, r)), 'heavy'), l), l, 'recipe heavy')
    else: raise SystemExit('no rule for %s~%s' % (b, tag))
    assert len(out) == len(subs), (b, tag, len(out), len(subs))
    return out

def meta_path(out):   # beside the overlay, not in the game layout
    return os.path.join(os.path.dirname(os.path.dirname(os.path.abspath(out))), 'layer_meta.json')
OERLIKON_END = None
def build_one(a):
    """one bank of the PLAN -> (file name, manifest line, meta, printed line); runs in a worker process"""
    global OERLIKON_END
    p, out = a
    if OERLIKON_END is None: OERLIKON_END = fsbio.parse(open(os.path.join(GAME, 'sound', 'muzzle', 'muzzle_oerlikon.fsb'), 'rb').read())[1][0]
    raw = open(path_of(p), 'rb').read(); bank, subs = fsbio.parse(raw)
    wave = fsbio.parse(open(os.path.join(GAME, 'sound', p['folder'], p['wave'] + '.fsb'), 'rb').read())[1] if p.get('wave') else None
    made = build_bank(p, subs, wave); items = []; info = []
    for s, (kind, w, rate, target, src) in zip(subs, made):
        if kind == 'keep': items.append((s['hdr'], s['data'])); info.append(dict(name=s['name'], kind=kind, src=src)); continue
        if s['ch'] == 1 and w.shape[1] == 2:   # a mono original stays mono: the mixer pans a mono 3D sound; a stereo copy would play up to 3 dB hotter
            m2 = np.repeat(w.mean(1, keepdims=True), 2, 1); w = (finish_loop(m2, target, rate) if kind == 'loop' else finish(m2, target))[:, :1]
        data = fsbio.to_pcm16(w); items.append((fsbio.pcm16_header(s, len(w), w.shape[1], rate), data))
        q = np.frombuffer(data, '<i2').reshape(-1, w.shape[1]).astype(np.float64) / 32768.0
        info.append(dict(name=s['name'], kind=kind, src=src, rate=rate, ch=int(w.shape[1]), seconds=round(len(w) / rate, 3), target=round(target, 2),
                         lufs=round(loop_loud(q, rate) if kind == 'loop' else loud(q, rate), 2), peak_db=round(20 * np.log10(np.abs(q).max() + 1e-12), 2)))
    fn = name_of(p) + '.fsb'; rel = p['folder'] + '/' + fn; data = fsbio.write(bank, items)
    os.makedirs(os.path.join(out, p['folder']), exist_ok=True); open(os.path.join(out, p['folder'], fn), 'wb').write(data)
    meta = dict(plan=p, original=os.path.relpath(path_of(p), GAME), original_md5=hashlib.md5(raw).hexdigest(), md5=hashlib.md5(data).hexdigest(), bytes=len(data), subs=info)
    return fn, rel, meta, '%-44s %2d subs %7.2f MB  %s' % (rel, len(items), len(data) / 1e6, ', '.join('%s %.1f/%.1f LU pk %.1f' % (i['kind'], i.get('lufs', 0), i.get('target', 0), i.get('peak_db', 0)) for i in info))
def build(out=OUT, only=None):
    """only: bank files to make again in an existing layer (a level changed)"""
    from concurrent.futures import ProcessPoolExecutor
    os.makedirs(out, exist_ok=True); plan = [p for p in PLAN if not only or name_of(p) in only]
    old = json.load(open(meta_path(out))) if only else {}
    with ProcessPoolExecutor(3) as ex: got = {fn: (rel, m, text) for fn, rel, m, text in ex.map(build_one, [(p, out) for p in plan])}
    for _, _, text in got.values(): print(text)
    names = [name_of(p) + '.fsb' for p in PLAN]; meta = {n: got[n][1] if n in got else old[n] for n in names}; manifest = ['%s\t%s/%s' % (n, p['folder'], n) for n, p in zip(names, PLAN)]
    open(os.path.join(out, 'layer.tsv'), 'w', newline='\n').write('# SFX_1223 sound layer (tools/sfx_layer/sfx_layer.py): bank file<TAB>path below sound_layer. PRIVATE: holds pack audio, never in git / web / a package.\n' + '\n'.join(manifest) + '\n')
    json.dump(meta, open(meta_path(out), 'w'), indent=1)
    print('layer: %d banks, %.1f MB -> %s' % (len(manifest), sum(m['bytes'] for m in meta.values()) / 1e6, out))

# ---------------------------------------------------------------- checks (each with a plant that it must catch)
def check_bank(fn, data, orig_raw):
    """count / order / format of one layer bank against the original"""
    bad = []
    try: bank, subs = fsbio.parse(data)
    except Exception as e: return ['%s: does not parse (%s)' % (fn, e)]
    _, osubs = fsbio.parse(orig_raw)
    if len(subs) != len(osubs): bad.append('%s: %d subsounds, the original has %d' % (fn, len(subs), len(osubs)))
    for k, (a, b) in enumerate(zip(subs, osubs)):
        if a['name'] != b['name']: bad.append('%s: subsound %d is %r, the original has %r there' % (fn, k, a['name'], b['name']))
        if a['hdr'] != b['hdr'] and (a['mode'] & (fsbio.S_IMA | fsbio.S_MPEG) or not a['mode'] & fsbio.S_16BITS): bad.append('%s: subsound %d is not PCM16' % (fn, k))
        if a['hdr'] != b['hdr'] and not (a['loop0'] == 0 and a['loop1'] == a['frames'] - 1): bad.append('%s: subsound %d loop points' % (fn, k))
        if (b['mode'] & 7) != (a['mode'] & 7) or (b['mode'] & fsbio.S_3D_ANY) != (a['mode'] & fsbio.S_3D_ANY): bad.append('%s: subsound %d loop / 3D flags differ from the original' % (fn, k))
        if a['csize'] != len(a['data']) or not a['frames']: bad.append('%s: subsound %d sizes' % (fn, k))
    return bad

def check_audio(fn, data, meta):
    bad = []; _, subs = fsbio.parse(data)
    for k, s in enumerate(subs):
        m = meta['subs'][k]
        if m['kind'] == 'keep': continue
        x = fsbio.decode(s); pk = 20 * np.log10(np.abs(x).max() + 1e-12)
        if pk > CEIL_DB + 0.01: bad.append('%s/%d: peak %.2f dBFS (> %.1f)' % (fn, k, pk, CEIL_DB))
        if np.sum(np.abs(x) >= 0.999) > 0: bad.append('%s/%d: %d samples at full scale' % (fn, k, int(np.sum(np.abs(x) >= 0.999))))
        l = loop_loud(x, s['freq']) if m['kind'] == 'loop' else loud(x, s['freq'])
        if abs(l - m['target']) > LU_TOL: bad.append('%s/%d: %.1f LUFS, family target %.1f (+-%.1f)' % (fn, k, l, m['target'], LU_TOL))
        if m['kind'] == 'loop':   # seam: the jump end -> start no bigger than the wave's own steps
            j = np.abs(x[0] - x[-1]).max(); st = np.percentile(np.abs(np.diff(x, axis=0)).max(1), 99.9)
            if j > 2 * st + 1e-3: bad.append('%s/%d: loop seam jump %.4f (> 2 x %.4f)' % (fn, k, j, st))
    return bad

def tables_of(root):
    import gun_sound
    e = open(os.path.join(root, EFFECTS_REL), 'rb').read().decode('latin1'); a = open(os.path.join(root, ARCADE_REL), 'rb').read().decode('latin1')
    return e, a, gun_sound.blocks(e, 'Effects'), gun_sound.blocks(a, 'ArcadeTable'), gun_sound.overrides(a, 'ArcadeTable')

def effects_samples(etext):
    """Effects row -> [samples] after the appended one-line changes (Effects[n][k]["Sample"] = "...")"""
    import gun_sound
    rows = {i: [s for s, _ in gun_sound.effect_sounds(b)] for i, b in gun_sound.blocks(etext, 'Effects').items()}
    for i, k, v in re.findall(r'^Effects\[(\d+)\]\[(\d+)\]\["Sample"\]\s*=\s*"([^"]*)"', etext, re.M):
        blk = gun_sound.blocks(etext, 'Effects')[int(i)]; old = sound_entry(blk, int(k))
        if old in rows.get(int(i), []): rows[int(i)][rows[int(i)].index(old)] = v
    return rows

def sound_entry(block, k):
    m = re.search(r'\[%d\]\s*=\s*\{([^{}]*)\}' % k, block)
    s = m and re.search(r'\["Sample"\]\s*=\s*"([^"]*)"', m.group(1)); return s.group(1) if s else None

def bullet_overrides(atext):
    """appended one-line changes ArcadeTable[d]["Bullet"][k]["field"] = v -> {(d, k, field): v} (last wins, like Lua)"""
    import gun_sound
    return {(int(d), int(k), f): (None if v == 'nil' else v) for d, k, f, v in re.findall(r'^ArcadeTable\[(\d+)\]\["Bullet"\]\[(\d+)\]\["(\w+)"\]\s*=\s*([-\w.]+)', gun_sound.lua_code(atext), re.M)}

def device_rows(atext):
    """device -> set of Effects rows it fires (FireEfx / ContFireEfx of every Bullet entry, appended lines win)"""
    import gun_sound
    D, O = gun_sound.blocks(atext, 'ArcadeTable'), bullet_overrides(atext); out = {}
    for d, blk in D.items():
        s = set(); have = dict(gun_sound.bullets(blk))
        for k in set(have) | {k for (dd, k, _) in O if dd == d}:
            for fld in ('FireEfx', 'ContFireEfx'):
                v = O.get((d, k, fld), have.get(k, {}).get(fld))
                if v is not None and re.fullmatch(r'\d+', str(v)): s.add(int(v))
        out[d] = s
    return out

def bank_of_sample(sample, events):
    """the layer bank files a Sample plays: (event banks + ~tag) or a direct .fsb"""
    s = sample.lower()
    if s.endswith('.fsb'): return {os.path.basename(s)}
    if not s.startswith('planes.fev:'): return set()
    path, _, tag = s[len('planes.fev:'):].partition('~'); ev = events.get(path)
    if ev is None: return set()
    return {(b.lower() + ('~' + tag if tag else '') + '.fsb') for b in ev}

def era_check(plan, etext, atext, events):
    """a 'modern' sound may only be played by rows all of whose devices are modern"""
    rows = effects_samples(etext); dev = device_rows(atext); bad = []
    modern_files = {name_of(p) + '.fsb' for p in plan if p['era'] == 'modern'}
    for r, samples in rows.items():
        files = set().union(*[bank_of_sample(s, events) for s in samples]) if samples else set()
        hit = files & modern_files
        if not hit: continue
        users = sorted(d for d, s in dev.items() if r in s)
        ww2 = [d for d in users if d not in MODERN_DEVICES]
        if ww2: bad.append('Effects[%d] plays modern %s but is fired by WW2 devices %s' % (r, sorted(hit), ww2[:8]))
    return bad

def fev_banks():
    """event path (lower, without 'planes/') -> bank names"""
    sys.path.insert(0, os.path.join(H, '..', 'aa_audio')); import fev
    ev, _, sets = fev.read(os.path.join(GAME, 'sound', 'events', 'planes.fev'))
    out = {}
    for k, e in ev.items():
        out[k] = sorted({w['bank'] for l in e['layers'] for s in l['sounds'] for w in sets[s['set']]['waves']})
    return out

def check(out=OUT, tables_dir=None):
    meta = json.load(open(meta_path(out))); bad = []; caught = []
    man = [l.split('\t') for l in open(os.path.join(out, 'layer.tsv')).read().splitlines() if l and not l.startswith('#')]
    if sorted(f for f, _ in man) != sorted(meta): bad.append('layer.tsv and layer_meta.json list different banks')
    for fn, rel in man:
        m = meta[fn]; data = open(os.path.join(out, rel.replace('/', os.sep)), 'rb').read(); orig = open(os.path.join(GAME, m['original']), 'rb').read()
        if hashlib.md5(orig).hexdigest() != m['original_md5']: bad.append('%s: the game bank changed since the build (%s)' % (fn, m['original']))
        if hashlib.md5(data).hexdigest() != m['md5']: bad.append('%s: changed since the build' % fn)
        bad += check_bank(fn, data, orig); bad += check_audio(fn, data, m)
        if fn != fn.lower() or ' ' in fn: bad.append('%s: layer names are lower case, no spaces' % fn)
    print('banks: %d checked (count/order/format, peak <= %.0f dBFS, loudness +-%.1f LU of the family target, loop seams)' % (len(man), CEIL_DB, LU_TOL))
    # plant 1: one subsound dropped -> caught
    fn, rel = man[0]; data = open(os.path.join(out, rel.replace('/', os.sep)), 'rb').read(); bank, subs = fsbio.parse(data)
    planted = fsbio.write(bank, [(s['hdr'], s['data']) for s in subs[:-1]]); orig = open(os.path.join(GAME, meta[fn]['original']), 'rb').read()
    caught.append(('drop the last subsound of %s' % fn, bool(check_bank(fn, planted, orig))))
    # plant 2: a clipped wave -> caught
    s0 = subs[0]; x = fsbio.decode(s0) * 4.0; hot = fsbio.write(bank, [(s0['hdr'], fsbio.to_pcm16(np.clip(x, -1, 1)))] + [(s['hdr'], s['data']) for s in subs[1:]])
    caught.append(('the first wave of %s 12 dB hotter (clipping)' % fn, bool(check_audio(fn, hot, meta[fn]))))
    # tables: era rule on the staged tables (or the game's + our appended text)
    events = fev_banks()
    if tables_dir: etext, atext = (open(os.path.join(tables_dir, r), 'rb').read().decode('latin1') for r in (EFFECTS_REL, ARCADE_REL))
    else: etext, atext = planned_tables(GAME)[1:3]
    bad += era_check(PLAN, etext, atext, events)
    plant = PLAN + [dict(bank='muzzle_oerlikon', folder='muzzle', era='modern', source='pack', what='PLANT: 20MM CIWS as the Oerlikon')]
    caught.append(('CIWS file mapped to the Oerlikon', bool(era_check(plant, etext, atext, events))))
    # aliases: each one's plain event exists (layer off = the event the row played before)
    for r, old, new in ALIAS:
        if not bank_of_sample(new.split('~')[0], events): bad.append('Effects[%d]: %s is not an event of planes.fev' % (r, new))
    for r, (src, *_rest, sample) in NEW_ROWS.items():
        if not bank_of_sample(sample.split('~')[0], events): bad.append('Effects[%d]: %s is not an event of planes.fev' % (r, sample))
        for t in {sample.split('~')[1] if '~' in sample else None} - {None}:
            if not any(name_of(p) + '.fsb' in bank_of_sample(sample, events) for p in PLAN): bad.append('Effects[%d]: alias %s has no layer bank' % (r, t))
    # off = old path: the alias rows' plain samples equal the rows they were copied from
    rows = effects_samples(etext)
    for r, (src, *_r) in NEW_ROWS.items():
        plain = [s.split('~')[0] for s in rows.get(r, [])]
        if plain != rows.get(src): bad.append('Effects[%d]: without the layer it would play %s, the row it replaces (%d) plays %s' % (r, plain, src, rows.get(src)))
    for p, ok in caught:
        print('plant %-60s -> %s' % (p, 'CAUGHT' if ok else 'NOT CAUGHT'))
        if not ok: bad.append('plant not caught: ' + p)
    for b in bad: print('  FAIL ' + b)
    print('SFX LAYER CHECK %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0

# ---------------------------------------------------------------- tables
def planned_tables(root):
    """(changed?, effects text, arcade text) with our rows / lines appended; SystemExit when the tables are not as expected"""
    import gun_sound
    eff = open(os.path.join(root, EFFECTS_REL), 'rb').read().decode('latin1'); arc = open(os.path.join(root, ARCADE_REL), 'rb').read().decode('latin1')
    if MARKER in eff: return False, eff, arc
    E, D, O = gun_sound.blocks(eff, 'Effects'), gun_sound.blocks(arc, 'ArcadeTable'), gun_sound.overrides(arc, 'ArcadeTable'); bad = []
    for i in NEW_ROWS:
        if i in E: bad.append('Effects[%d] is taken' % i)
    lines_e = []
    for r, old, new in ALIAS:
        blk = E.get(r, ''); k = next((k for k in range(1, 9) if sound_entry(blk, k) == old), None)
        if k is None: bad.append('Effects[%d] has no Sound entry %s' % (r, old)); continue
        lines_e.append('Effects[%d][%d]["Sample"] = "%s"   %s event alias (sound layer; plain event without it)' % (r, k, new, MARKER))
    rows_e = []
    for i, (src, name, comment, sample) in sorted(NEW_ROWS.items()):
        blk = E.get(src)
        if not blk: bad.append('Effects[%d] (source of %d) missing' % (src, i)); continue
        old = [s for s, _ in gun_sound.effect_sounds(blk)]
        if len(old) != 1: bad.append('Effects[%d]: %d sounds, expected 1' % (src, len(old))); continue
        body = blk.split('\n', 1)[1].rstrip('\r\n'); body = body.replace('"%s"' % old[0], '"%s"' % sample, 1)
        body = re.sub(r'\["Name"\]\s*=\s*"[^"]*"', '["Name"] = "%s"' % name, body); body = re.sub(r'\["Comment"\]\s*=\s*"[^"]*"', '["Comment"] = "%s"' % comment.replace('"', "'"), body)
        rows_e.append('Effects[%d] = %s: %s\n%s' % (i, MARKER, comment, body.replace('\r\n', '\n').strip('\n')))
    BO = bullet_overrides(arc)
    for d, k, f, had, _ in DEVICE_LINES:
        got = dict(gun_sound.bullets(D.get(d, ''))).get(k, {}).get(f); got = BO.get((d, k, f), got); got = int(got) if got and re.fullmatch(r'\d+', str(got)) else None
        if got != had: bad.append('ArcadeTable[%d] Bullet[%d] %s is %s, expected %s' % (d, k, f, got, had))
    if bad: raise SystemExit('%s: the tables are not as expected, nothing written:\n  %s' % (TAG, '\n  '.join(bad)))
    dev = ['ArcadeTable[%d]["Bullet"][%d]["%s"] = %d   %s %s' % (d, k, f, new, MARKER, NEW_ROWS[new][1]) for d, k, f, _, new in DEVICE_LINES]
    def add(old, text):
        nl = '\r\n' if '\r\n' in old else '\n'; return old.rstrip('\r\n') + nl + text.strip('\n').replace('\n', nl) + nl
    return True, add(eff, '\n\n'.join(rows_e) + '\n' + '\n'.join(lines_e)), add(arc, '\n'.join(dev))

def offcheck(old_exe, new_exe, out=OUT):
    import subprocess, tempfile
    d = tempfile.mkdtemp(prefix='sfx_off_'); bad = []; env0 = {k: v for k, v in os.environ.items() if k not in ('AA_SFX_LAYER', 'AA_SFX_ALIAS', 'G64_AA_PLANT')}
    def render(exe, tag, sc, mix, env):
        o = os.path.join(d, tag); os.makedirs(o, exist_ok=True); subprocess.run([exe, GAME, o, sc, str(mix), '12'], env=env, capture_output=True, check=True)
        return hashlib.md5(open(os.path.join(o, '%s_%s.wav' % (sc, 'new' if mix else 'old')), 'rb').read()).hexdigest()
    for sc in ('fletcher', 'tengo', 'bofors', 'distant'):
        for mix in (0, 1):
            a, b = render(old_exe, 'old', sc, mix, env0), render(new_exe, 'new', sc, mix, env0); same = a == b
            print('layer off %-9s mix %d: %s' % (sc, mix, 'byte-identical' if same else 'DIFFERENT')); bad += [] if same else ['%s mix %d differs with the layer off' % (sc, mix)]
    p = render(new_exe, 'plant', 'fletcher', 1, dict(env0, AA_SFX_LAYER=out, AA_SFX_ALIAS='muzzle_50calaa~t96')); caught = p != render(old_exe, 'old', 'fletcher', 1, env0)
    print('plant layer on (fletcher): %s' % ('CAUGHT (differs)' if caught else 'NOT CAUGHT')); bad += [] if caught else ['plant not caught: the layer on renders the same']
    print('SFX LAYER OFFCHECK %s' % ('FAIL' if bad else 'PASS')); return 1 if bad else 0

def ladder(out):
    """the last step of a build: calibre order, wrong sounds, clipping (tools/checks/gun_sound_ladder.py)"""
    sys.path.insert(0, os.path.join(H, '..', 'checks')); import gun_sound_ladder
    return gun_sound_ladder.run(out)
def tables(root):
    import gun_table; p = os.path.join(root, gun_table.LUA_REL); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'wb').write(open(gun_table.HERE_LUA, 'rb').read()); print('wrote %s' % p)
    changed, eff, arc = planned_tables(root)
    if not changed: print('%s: already in %s, not written' % (TAG, root)); return 0
    for rel, text in ((EFFECTS_REL, eff), (ARCADE_REL, arc)):
        p = os.path.join(root, rel)
        with open(p, 'r+b') as f: f.write(text.encode('latin1')); f.truncate()
        print('appended %s' % p)
    return check(tables_dir=root) if os.path.exists(meta_path(OUT)) else 0

if __name__ == '__main__':
    a = sys.argv[1:] or ['check']
    if a[0] == 'build': build(a[1] if len(a) > 1 else OUT, set(a[2:])); sys.exit(ladder(a[1] if len(a) > 1 else OUT))
    elif a[0] == 'check': sys.exit(check(a[1] if len(a) > 1 else OUT))
    elif a[0] == 'tables': sys.exit(tables(a[1]))
    elif a[0] == 'offcheck': sys.exit(offcheck(a[1], a[2]))
    else: sys.exit(__doc__ if False else 'usage: sfx_layer.py build|check|tables <dir>')
