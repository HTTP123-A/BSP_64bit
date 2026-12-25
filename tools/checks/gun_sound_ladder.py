# gun_sound_ladder.py - GUNSND_1224: does every weapon play a sound of its own calibre, and do the guns stand in the order of their calibres as the player hears them?
# Runs from the tables of the game (run by the real Lua) and the banks of the sound layer; the last step of "sfx_layer.py build".
#   python -B tools/checks/gun_sound_ladder.py [sound_layer folder] [data root ...]    the check, then its plants (each must be caught)
# 1 MAP     every gun slot and plane gun plays a sound allowed for its real calibre (gun_table.py SOUNDS, gun_calibres.tsv; exceptions by name in ALLOW); modern sounds only on modern weapons;
#           no gun on a direct .fsb (flat 2D: no distance, +11 dB)
# 2 SOURCE  no wave is shared by banks of different calibres; a sample of the pack only under a sound of its own calibre
# 3 LADDER  highest 400 ms at 60 and 300 m through the game's own gains and curves (loudness.py): a bigger gun is never more than TOL quieter than a smaller one; the 5-inch
#           stands clear of every gun up to 57 mm, of every machine gun and plane gun, and clear below the 14-18 inch
# 4 LEVEL   bank peaks <= -1 dBFS, one shot at 60 m stays under full scale; four guns of a loop at once (the voice cap of aa_mix.h) stay under a single 14-inch shot
import os, re, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__)); S = os.path.join(H, '..', 'sfx_layer')
for p in (S, os.path.join(H, '..', 'gun_sound'), os.path.join(H, '..', 'aa_audio')): sys.path.insert(0, os.path.normpath(p))
import numpy as np
import fsbio, gun_table as G, loudness as L, sfx_layer as X
BANDS = (15, 30, 60, 95, 131, 160, 245, 330, 395, 440)   # mm: guns inside one band (20 mm Oerlikon, 30 mm AK-630) are not ordered among themselves
band = lambda mm: sum(mm > b for b in BANDS)
NEAR, FAR = 60, 300; TOL = 0.5; OVER_AA = 3.0; UNDER_BIG = 2.0; CEIL = -1.0
PACK_MM = {'Bofors 40MM': 40, '12.5mm': 12.7, '127mm': 127, '155 MM': 155, '30mm': 30, '20MM CIWS': 20, '20mm JM-61A1': 20, 'GAU-8': 30, 'GSH-30-1': 30}
SOURCE_ALLOW = {('muzzle_8_inch', '155 MM'): 'a layer 5 dB under the 8-inch wave of the game'}
MODERN_PLANES = {n for n, (_, _, s) in G.REAL_PLANES.items() if '~' in s}

def check_map(T):
    cal = G.calibres(); bad = []; n = 0
    for d, k, f, r in G.shots(T):
        s = G.row_samples(T, r); c = cal.get(d)
        if c is None:
            if any(G.SOUNDS.get(G.short(x), {}).get('group') in ('gun', 'mg', 'plane') for x in s): bad.append('MAP device %d fires a gun sound but has no line in gun_calibres.tsv' % d)
            continue
        n += 1; w = G.device_fault(d, c, f, s)
        if w: bad.append('MAP device %d/%d (%s): %s (Effects %d)' % (d, k, c['gun'], w, r))
        for x in s:
            if G.SOUNDS.get(G.short(x), {}).get('modern') and d not in X.MODERN_DEVICES and d not in G.ALLOW: bad.append('MAP device %d (%s) plays the modern %s' % (d, c['gun'], G.short(x)))
            if x.lower().endswith('.fsb') and c['kind'] != 'none': bad.append('MAP device %d plays the direct bank %s (no distance)' % (d, x))
    for v, u, r in G.planes(T):
        n += 1; s = G.row_samples(T, r); w = G.plane_fault(v, G.plane_guns(T, u, cal), s)
        if w: bad.append('MAP plane %d (%s): %s (Effects %d)' % (v, u.get('Name'), w, r))
        if any(G.SOUNDS.get(G.short(x), {}).get('modern') for x in s) and v not in MODERN_PLANES: bad.append('MAP plane %d (%s) plays a modern sound' % (v, u.get('Name')))
    return n, bad

def bank_of(name): return name + '.fsb'
def check_source(layer):
    bad = []; seen = {}; idx = L.layer_index(layer)
    for p in X.PLAN:
        n = X.name_of(p); s = G.SOUNDS.get(n)
        if not s or s['group'] in ('rocket', 'mortar'): continue
        for k in PACK_MM:
            if re.search(r'pack %s\b' % re.escape(k), p['what']) and not s['lo'] <= PACK_MM[k] <= s['hi'] and (n, k) not in SOURCE_ALLOW: bad.append('SOURCE %s (%g-%g mm) is made from the pack\'s %s' % (n, s['lo'], s['hi'], k))
        for w in fsbio.parse(open(idx[bank_of(n)], 'rb').read())[1]:
            o = seen.setdefault(bytes(w['data']), n)
            if o != n and not (G.SOUNDS[o]['lo'] <= s['hi'] and s['lo'] <= G.SOUNDS[o]['hi']): bad.append('SOURCE %s and %s hold the same wave' % (o, n))
    return bad

def levels(layer, only=None):
    """{sound: {distance: measure()}} of the guns"""
    return {n: {d: L.measure(s['sample'], d, layer=layer) for d in (NEAR, FAR)} for n, s in G.SOUNDS.items() if s['group'] in ('gun', 'plane', 'mg') and (only is None or n in only)}
def check_ladder(M):
    bad = []; lv = lambda n, d: M[n][d]['lufs_short']
    for d in (NEAR, FAR):
        for a in M:
            for b in M:
                A, B = G.SOUNDS[a], G.SOUNDS[b]
                if A['group'] == B['group'] and band(A['hi']) < band(B['lo']) and lv(a, d) > lv(b, d) + TOL: bad.append('LADDER %d m: %s (%.1f) is louder than the bigger %s (%.1f)' % (d, a, lv(a, d), b, lv(b, d)))
        five = lv('muzzle_5_inch', d)
        for n in M:
            s = G.SOUNDS[n]; small = s['group'] != 'gun' or s['hi'] <= 57
            if small and five < lv(n, d) + OVER_AA: bad.append('LADDER %d m: the 5-inch (%.1f) is not %.0f dB over %s (%.1f)' % (d, five, OVER_AA, n, lv(n, d)))
            if s['group'] == 'gun' and s['lo'] >= 330 and five > lv(n, d) - UNDER_BIG: bad.append('LADDER %d m: the 5-inch (%.1f) is not %.0f dB under %s (%.1f)' % (d, five, UNDER_BIG, n, lv(n, d)))
    return bad
LOOPS = ('muzzle_oerlikon', 'muzzle_oerlikon~ciws', 'muzzle_oerlikon~30mm', 'muzzle_oerlikon~ak630', 'muzzle_us_fighter_50cal', 'muzzle_jp_fighter', 'muzzle_us_20mm', 'muzzle_jp_30mm', 'muzzle_us_20mm~m61', 'muzzle_jp_30mm~gsh30', 'muzzle_heavy_fightergun')
def check_peaks(layer):
    bad = []
    for fn, p in L.layer_index(layer).items():
        for k, w in enumerate(fsbio.parse(open(p, 'rb').read())[1]):
            if w['mode'] & (fsbio.S_IMA | fsbio.S_MPEG): continue   # a wave of the game kept byte for byte
            pk = 20 * np.log10(np.abs(np.frombuffer(w['data'], '<i2').astype(np.int32)).max() / 32768 + 1e-12)
            if pk > CEIL + 0.01: bad.append('LEVEL %s/%d: peak %.2f dBFS (over %.0f: clipping)' % (fn, k, pk, CEIL))
    return bad
def check_mix(M):
    bad = ['LEVEL %s: one shot at %d m peaks at %+.1f dB on the mix' % (n, NEAR, m[NEAR]['peak_db']) for n, m in M.items() if m[NEAR]['peak_db'] > 0]
    top = M['muzzle_14_inch'][NEAR]['lufs_short']
    return bad + ['LEVEL %s: four at once %.1f, over one 14-inch shot (%.1f)' % (n, M[n][NEAR]['lufs_short'] + 6, top) for n in LOOPS if M[n][NEAR]['lufs_short'] + 6 > top]

def scaled(src, dst, name, gain):
    """a copy of one layer bank with every sample x gain, in a folder that borrows the other banks of the layer"""
    bank, subs = fsbio.parse(open(src[bank_of(name)], 'rb').read()); os.makedirs(dst, exist_ok=True)
    out = [(s['hdr'], np.clip(np.frombuffer(s['data'], '<i2') * gain, -32768, 32767).astype('<i2').tobytes()) for s in subs]
    open(os.path.join(dst, bank_of(name)), 'wb').write(fsbio.write(bank, out)); open(os.path.join(dst, 'layer.tsv'), 'w').write('%s\t%s\n' % (bank_of(name), bank_of(name))); return dst
def run(layer=X.OUT, roots=(G.DATA, G.GAME)):
    if not os.path.exists(G.HERE_LUA): print('gun_sound_ladder: %s is missing (gun_table.py make)' % G.HERE_LUA); return 2
    T = G.load(roots, extra=G.HERE_LUA); T0 = G.load(roots, extra=''); idx = L.layer_index(layer)
    n, bad = check_map(T); bad += [] if G.lua(T0) == open(G.HERE_LUA).read() else ['MAP zz_weapon_sound.lua is not what the tables ask for: gun_table.py make again']; bad += check_source(layer) + check_peaks(layer); M = levels(layer); bad += check_ladder(M) + check_mix(M)
    print('%-27s %-11s %8s %8s %8s   highest 400 ms (LUFS) / peak on the mix' % ('sound', 'calibre mm', '%d m' % NEAR, '%d m' % FAR, 'peak'))
    for k in M: print('%-27s %4g-%-6g %8.1f %8.1f %8.1f' % (k, G.SOUNDS[k]['lo'], G.SOUNDS[k]['hi'], M[k][NEAR]['lufs_short'], M[k][FAR]['lufs_short'], M[k][NEAR]['peak_db']))
    print('%d weapons, %d banks; allowed by name: %s' % (n, len(idx), ', '.join(map(str, sorted(G.ALLOW)))))
    for b in bad: print('  FAIL ' + b)
    # the plants: B20.11 as it was, one wrong plane, one wrong ship gun, a quiet 5-inch, a clipped bank, a borrowed wave
    plants = []; plant = lambda what, got, want: plants.append((what, sum(want in b for b in got)))
    plant('the tables without zz_weapon_sound.lua (B20.11)', check_map(T0)[1], 'MAP')
    s = T['VehicleClass'][1952]['SoundEfx']; had = s['ContFireEfx']; s['ContFireEfx'] = 40; plant('F-86F (.50) on the 30 mm cannon', check_map(T)[1], 'plane 1952'); s['ContFireEfx'] = had
    s = T['DeviceClass'][40]['Bullet']['1']; had = s['ContFireEfx']; s['ContFireEfx'] = 5; plant('20 mm Oerlikon on the 5-inch', check_map(T)[1], 'device 40/'); s['ContFireEfx'] = had
    with tempfile.TemporaryDirectory(prefix='ladder_') as t:
        q = levels(scaled(idx, os.path.join(t, 'q'), 'muzzle_5_inch', 10 ** (-6 / 20)), {'muzzle_5_inch'}); plant('the 5-inch bank 6 dB quieter', check_ladder(dict(M, **q)), 'the 5-inch')
        plant('the 5-inch bank 12 dB hotter', check_peaks(scaled(idx, os.path.join(t, 'h'), 'muzzle_5_inch', 4.0)), 'clipping')
    keep = X.PLAN[:]; X.PLAN.append(dict(bank='muzzle_oerlikon', folder='muzzle', row='-', era='any', source='pack', what='pack GAU-8')); plant('the Oerlikon made from the GAU-8', check_source(layer), 'SOURCE muzzle_oerlikon'); X.PLAN[:] = keep
    for w, k in plants: print('plant %-50s -> %s' % (w, 'CAUGHT (%d)' % k if k else 'NOT CAUGHT')); bad += [] if k else ['plant']
    print('GUN SOUND LADDER %s' % ('FAIL (%d)' % len(bad) if bad else 'PASS')); return 1 if bad else 0
if __name__ == '__main__': sys.exit(run(*( [sys.argv[1]] if len(sys.argv) > 1 else []), *([tuple(sys.argv[2:]) + (G.GAME,)] if len(sys.argv) > 2 else [])))
