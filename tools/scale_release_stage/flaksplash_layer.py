"""Flak bursts and shell splashes by calibre (J6 of docs/proposals/visual_realism_1222.md, rows "Flak" and "Shells / splashes"; C++ own/fx/flak_splash).

  python -B tools/scale_release_stage/flaksplash_layer.py stage GAME OVERLAY OUT   write the layer into OUT (a separate folder)
  python -B tools/scale_release_stage/flaksplash_layer.py check GAME OVERLAY [OUT] classify every flak / shell class, check rows / files / map / kept list
  python -B tools/scale_release_stage/flaksplash_layer.py plants GAME OVERLAY      the check must catch each planted fault
  python -B tools/scale_release_stage/flaksplash_layer.py table GAME OVERLAY [TSV] the class -> look table (tsv) and a rough cost estimate

GAME = the base data (out/game), OVERLAY = the release overlay (read first). OUT gets
  scripts/datatables/autoload/zz_shellflak_fx.lua   Effects[1060..1099], all 40 defined, each with its own particle files (no stock row borrowed)
  scripts/datatables/autoload/zz_shellflak_map.lua  FlakBursts[bullet id] = { Near, Far, Life, SizeM }
                                                    Splashes[bullet id]   = { Near, Far, Life, HeightM, RadiusM, Foam [, Dye] }
  particles/flaksplash/*.pes                        text-edited copies of stock .pes (sizes, colours, life, alpha, wind, SoftParticle 1, LOD)
  before/NOTHING_REPLACED.txt                       the layer adds files and replaces none
Row layout (the contract own/fx/flak_splash.h codes against, kFirstEffect = 1060, kLastEffect = 1099):
  1060..1069 flak bursts near, 1070..1073 flak bursts far (one cheap sprite per size band), 1074..1078 splash columns near S M L H X,
  1079..1083 splash columns far S M L H X (one emitter, <= 6 sprites), 1084..1089 dye columns H, 1090..1095 dye columns X, 1096..1099 dye columns L.
Effect ids 950..1049 are taken, 1050..1059 belong to the rain job: this layer uses 1060..1099 only.

Scale: hulls are 1:1 (realism.py "hulls 1:1"), only distances are compressed (engine m = history x 0.31, 1 shown km = 500 engine m). The stock
splash columns are hull scale too (splash_small_main ~15 m, splash_medium_main ~26 m, splash_big_main ~60 m, used for 5 in / 5 in / 14 in), so
the historical heights are used as they are (machine metres = metres of the hull); LOD distances are engine metres.
Historical basis of the looks (sources: navweaps.com gun and ammunition pages; Campbell, Naval Weapons of World War Two; USN aircrew action
reports of the raids on Yamato 7.4.1945 and of Leyte; Hornfischer, The Last Stand of the Tin Can Sailors, for the coloured splashes at Samar):
  USN 5"/38 AA Common / VT: black-grey burst ~10-15 m that hangs 15-25 s, expands slowly and drifts with the wind; 3"/50: smaller, dark grey.
  IJN 12.7 cm Type 89 / 10 cm Type 98 (Type 0 / Type 1 common AA): grey-white bursts. RN and others: mid grey.
  20-40 mm (Oerlikon / Type 96 / Bofors self-destruct): small dirty puffs, 3-5 s.
  IJN Type 3 "Sanshiki" (incendiary shrapnel, battleship and cruiser main guns): a large burst that throws hundreds of burning (rubber-thermite)
  tubes in a cone: white burning streamers and a white smoke cloud. Coloured AA bursts of the IJN (pink, red, yellow, green, purple) are reported
  by USN aircrews; which guns fired which colour is uncertain, so the coloured burst (1069) is defined but no class is mapped to it.
Splash columns: height by calibre (5 in ~15 m, 6 in ~20 m, 8 in ~30 m, 14-16 in 55-80 m, 18.1 in ~90 m), width by weight, the big ones stand
6-10 s and collapse as a falling curtain, a base surge ring (the float particles) spreads on the water. Dye loads: USN from 1942/43 (a dye bag in the
windscreen of AP shells, one colour per ship of a division), IJN as well (Type 91 / Type 1 AP had dye in the cap; "technicolor" at Samar).
A bullet class gets Dye only when every ship class that fires it has a documented dye of the same colour (DYE_SHIPS; per class, not per shooter).
"""
import math
import os
import re
import sys

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(HERE))
sys.path.insert(0, HERE)
import shelltrail_layer as st                     # the class reading of J2: bullet classes, Shell (Kind, CalibreMm, MassKg), calibre classes S..X

KEPT = os.path.join(REPO, 'src/x64/clean/own/effects/kept_effects.h')
HEADER = os.path.join(REPO, 'src/x64/clean/own/fx/flak_splash.h')      # C++ (agent B): constexpr int kFirstEffect = 1060, kLastEffect = 1099;
FX = 'scripts/datatables/autoload/zz_shellflak_fx.lua'
MAP = 'scripts/datatables/autoload/zz_shellflak_map.lua'
PDIR = 'flaksplash'                                # particles/flaksplash/*.pes; a row's Particle string is relative to particles/
FIRST, LAST = 1060, 1099
CALS = st.CALS
SHIP_TYPES = {'BattleShip', 'Cruiser', 'Destroyer', 'MotherShip', 'Submarine', 'LandingShip', 'Cargo', 'TorpedoBoat'}
WANTED = 'own/fx/flak_splash.cpp flak_splash rows, number %d (layer flaksplash_layer.py)'
FAR_SPRITES = 8                                    # a far row draws at most this many sprites (layer caps)

# ---------------------------------------------------------------- .pes text editing
def cparse(rest):
    f = rest.split()
    if f[1] == 'Const': return [f[0], 'Const', [[float(f[2])]]]
    n, step = int(f[2]), 2 if f[1] == 'Linear' else 6
    v = [float(x) for x in f[3:3 + n * step]]
    return [f[0], f[1], [v[i * step:(i + 1) * step] for i in range(n)]]

def cfmt(c):
    if c[1] == 'Const': return '%s Const %.4f' % (c[0], c[2][0][0])
    return '%s %s %d %s ' % (c[0], c[1], len(c[2]), ' '.join('%.4f' % x for k in c[2] for x in k))

def is_curve(rest):
    f = rest.split()
    return len(f) >= 3 and f[1] in ('Const', 'Linear', 'Hermite')

def cmap(rest, fn):
    c = cparse(rest)
    for k in c[2]: k[0 if c[1] == 'Const' else 1] = fn(k[0 if c[1] == 'Const' else 1])
    return cfmt(c)

def cvals(rest):
    c = cparse(rest)
    return [k[0] for k in c[2]] if c[1] == 'Const' else [k[1] for k in c[2]]

def ckeys(rest):
    c = cparse(rest)
    return [(0.0, c[2][0][0]), (100.0, c[2][0][0])] if c[1] == 'Const' else [(k[0], k[1]) for k in c[2]]

def cat(keys, t):
    for (t0, v0), (t1, v1) in zip(keys, keys[1:]):
        if t0 <= t <= t1: return v0 + (v1 - v0) * ((t - t0) / (t1 - t0) if t1 > t0 else 0.0)
    return keys[-1][1] if t >= keys[-1][0] else keys[0][1]

def cstretch(rest, frac, grow=1.0):
    """the curve's keys moved to frac of the life (the burst keeps its speed), then held to the end (x grow): how explosion_flak_long.pes was made"""
    c = cparse(rest)
    if c[1] == 'Const' or frac >= 1.0: return rest
    for k in c[2]: k[0] *= frac
    last = c[2][-1]
    if c[1] == 'Linear': c[2].append([100.0, last[1] * grow])
    else:
        last[4], last[5] = 1.0, 0.0
        c[2].append([100.0, last[1] * grow, -1.0, 0.0, 0.0, 0.0])
    return cfmt(c)

def pes_walk(text, fn):
    """text with each 'Param NAME REST' line passed to fn(ctx, NAME, REST) -> new REST or None; ctx: {'System', 'Layer', 'Emitter', 'Particle',
    'etype', 'ptype'} of the blocks around the line"""
    out, stack, pending = [], [], None
    for line in text.split('\n'):
        s = line.strip()
        if s == '{':
            stack.append(pending or ('?', '', '')); pending = None
        elif s == '}':
            if stack: stack.pop()
        elif not s.startswith('Param'):
            m = re.match(r'(ParticleSystem|Layer|Emitter|Particle|BoundSphere)\b\s*(\w*)\s*(\w*)', s)
            if m: pending = (m[1], m[2], m[3])
        else:
            pm = re.match(r'(\s*)Param (\S+) ?(.*?)\s*$', line)
            if pm:
                ctx = {}
                for kind, name, ty in stack:
                    ctx[{'ParticleSystem': 'System'}.get(kind, kind)] = name
                    if kind == 'Emitter': ctx['etype'] = ty
                    if kind == 'Particle': ctx['ptype'] = ty
                new = fn(ctx, pm[2], pm[3])
                if new is not None: line = '%sParam %s %s' % (pm[1], pm[2], new)
        out.append(line)
    return '\n'.join(out)

def drop_emitters(text, keep):
    return re.sub(r'(?ms)^\tEmitter (\w+) \w+\n\t\{.*?^\t\}\n', lambda m: m[0] if m[1] in keep else '', text)

def pes_info(text):
    """{'layers': {name: cap}, 'parts': [dict(emitter, particle, ptype, layer, life, rnd, born, size, keys...)], 'lod', 'soft'} of one file"""
    info = dict(layers={}, parts=[], lod=None, soft=None, emitters={})
    cur = {}
    def fn(ctx, name, rest):
        if 'Particle' in ctx:
            key = (ctx['Emitter'], ctx['Particle'])
            if key not in cur: cur[key] = dict(emitter=ctx['Emitter'], particle=ctx['Particle'], ptype=ctx.get('ptype'), p={}); info['parts'].append(cur[key])
            cur[key]['p'][name] = rest
        elif 'Emitter' in ctx: info['emitters'].setdefault(ctx['Emitter'], {})[name] = rest
        elif 'Layer' in ctx:
            if name == 'MaxParticles': info['layers'][ctx['Layer']] = cvals(rest)[0]
            if name == 'LODFadeOut': info.setdefault('fadeout', {})[ctx['Layer']] = cvals(rest)[0]
        elif name == 'LODOuterDistance': info['lod'] = cvals(rest)[0]
        elif name == 'SoftParticle': info['soft'] = rest.strip()
        return None
    pes_walk(text, fn)
    return info

def emitted(info, part):
    """particles of one kind born by one emitter run: emission per s x emitter life x born ratio (the stock files fit this reading)"""
    e = info['emitters'].get(part['emitter'], {})
    try:
        return cvals(e['ParticleEmission'])[0] * cvals(e['Lifetime'])[0] * cvals(part['p'].get('BornRatio', '0 Const 1'))[0]
    except (KeyError, IndexError, ValueError):
        return 0.0

def peak_sprites(info):
    """sprites alive at the peak: per layer the smaller of its cap and what its particles are born with"""
    born = {}
    for p in info['parts']: born[p['p'].get('Layer', '?')] = born.get(p['p'].get('Layer', '?'), 0.0) + emitted(info, p)
    return sum(min(cap, math.ceil(born.get(l, 0.0))) for l, cap in info['layers'].items())

def life_bound(info):
    out = 0.0
    for p in info['parts']:
        lt = p['p'].get('Lifetime')
        if not lt: continue
        c = cparse(lt)
        el = cvals(info['emitters'].get(p['emitter'], {}).get('Lifetime', '0 Const 0'))[0]
        out = max(out, max(cvals(lt)) * (1 + float(c[0]) / 100.0) + el)
    return out

def apex(info, parts=None):
    """estimated top of a column: rise from Speed + VerticalSpeed over the life, plus the length / size of the particle at that moment"""
    best = 0.0
    for p in info['parts']:
        if parts and p['particle'] not in parts: continue
        q = p['p']
        if 'Lifetime' not in q or 'Speed' not in q: continue
        life = cvals(q['Lifetime'])[0]
        sp, vs = ckeys(q['Speed']), ckeys(q.get('VerticalSpeed', '0 Const 0'))
        ln = ckeys(q.get('Length') or q.get('Size') or '0 Const 0')
        up = p['ptype'] == 'AxialParticle'
        h = 0.0
        for i in range(100):
            h += life / 100.0 * (cat(sp, i + 0.5) + cat(vs, i + 0.5))
            best = max(best, h + cat(ln, i + 1.0) * (1.0 if up else 0.5))
    return best

def size_max(info, particle):
    for p in info['parts']:
        if p['particle'] == particle: return max(cvals(p['p'].get('Size') or p['p'].get('Length')))
    return 0.0

# ---------------------------------------------------------------- the looks
FLAK_SMOKE = ('body', 'lobe', 'sat', 'shred', 'trail')                  # explosion_flak.pes smoke particles (Alpha shader)
STOCK_END = {'R': 0.115, 'G': 0.1058, 'B': 0.092}                       # explosion_flak.pes body colour at the end of its life
# name: (stock row, size k, body life s, smoke end colour, contrast, alpha, wind, glints (0 = none), drop emitters, LOD outer, comment)
FLAK_NEAR = [
    ('FlakUSN127', 736, 1.00, 20.0, None, 1.0, 1.00, 0.60, 12, (), 2500, 'USN 5 in/38 (127 mm) AA Common / VT: black-grey ~10-15 m burst, hangs 15-25 s, slow expansion, drifts with the wind'),
    ('FlakUSN76', 736, 0.65, 15.0, (0.14, 0.13, 0.12), 1.0, 1.00, 0.60, 8, (), 2200, 'USN 3 in/50 (76 mm) AA: smaller dark grey burst'),
    ('FlakIJN127', 736, 0.90, 16.0, (0.60, 0.60, 0.58), 0.35, 0.95, 0.60, 10, (), 2500, 'IJN 12.7 cm/40 Type 89 (Type 0 common AA): grey-white burst'),
    ('FlakIJN100', 736, 0.80, 15.0, (0.62, 0.62, 0.60), 0.35, 0.95, 0.60, 10, (), 2200, 'IJN 10 cm/65 Type 98 (Akizuki): grey-white burst, a little smaller'),
    ('FlakMidGrey', 736, 0.85, 15.0, (0.30, 0.30, 0.29), 0.60, 0.95, 0.60, 10, (), 2200, 'RN 4.5-5.25 in, German 10.5 cm and others: mid grey burst'),
    ('FlakLight40', 10, 0.22, 4.5, (0.22, 0.19, 0.16), 0.70, 0.90, 0.45, 0, ('e_glint', 'e_debris', 'e_shred', 'e_trail'), 1200, '37-40 mm (Bofors / Type 5) self-destruct: small dirty puff, 4-5 s'),
    ('FlakLight25', 10, 0.16, 3.5, (0.30, 0.27, 0.24), 0.70, 0.85, 0.45, 0, ('e_glint', 'e_debris', 'e_shred', 'e_trail', 'e_sat'), 1000, '20-25 mm (Oerlikon / Type 96) self-destruct: tiny dirty puff, 3-4 s'),
    ('FlakSanshikiL', 21, 2.50, 12.0, (0.80, 0.80, 0.78), 0.30, 0.90, 0.60, 12, (), 5000, 'IJN Type 3 "Sanshiki" from 20-31 cm main guns: large white burst with burning streamers'),
    ('FlakSanshikiX', 21, 5.00, 15.0, (0.82, 0.82, 0.80), 0.30, 0.90, 0.60, 12, (), 6000, 'IJN Type 3 "Sanshiki" from 35-51 cm main guns (Yamato 46 cm: 996 incendiary tubes): huge white burst and streamers'),
    ('FlakIJNColoured', 736, 0.90, 16.0, (0.85, 0.40, 0.55), 0.30, 0.95, 0.60, 10, (), 2500, 'IJN coloured AA burst (pink-red), REPORTED by USN aircrews (Leyte, Okinawa); guns uncertain: no class mapped'),
]
# far: (name, stock row, size k, life s, colour, contrast, LOD outer, comment) - one body sprite of explosion_flak.pes
FLAK_FAR = [
    ('FlakFarDark', 736, 1.30, 20.0, None, 1.0, 7000, 'far LOD of the dark bursts (USN 5 in/38, 3 in/50): one sprite'),
    ('FlakFarPale', 736, 1.15, 16.0, (0.60, 0.60, 0.58), 0.35, 7000, 'far LOD of the grey-white / mid grey bursts (IJN, RN, others): one sprite'),
    ('FlakFarLight', 10, 0.30, 4.5, (0.24, 0.21, 0.18), 0.70, 2500, 'far LOD of the 20-40 mm puffs: one sprite'),
    ('FlakFarSanshiki', 21, 5.50, 15.0, (0.82, 0.82, 0.80), 0.30, 12000, 'far LOD of the Type 3 bursts: one sprite'),
]
FLAK_FAR_OF = {'FlakUSN127': 'FlakFarDark', 'FlakUSN76': 'FlakFarDark', 'FlakIJN127': 'FlakFarPale', 'FlakIJN100': 'FlakFarPale',
               'FlakMidGrey': 'FlakFarPale', 'FlakLight40': 'FlakFarLight', 'FlakLight25': 'FlakFarLight', 'FlakSanshikiL': 'FlakFarSanshiki',
               'FlakSanshikiX': 'FlakFarSanshiki', 'FlakIJNColoured': 'FlakFarPale'}

# splash classes: (main base, float base, stock row, target height m, column life s, width k, LOD near, LOD far, representative)
SPLASH = {
    'S': ('splash_small_main.pes', 'splash_small_float.pes', 9, 10.0, 3.0, 1.00, 2500, 4500, '3-4.5 in, <= 22 kg'),
    'M': ('splash_medium_main.pes', 'splash_medium_float.pes', 9, 17.0, 4.0, 1.00, 3000, 5500, '4.7-6.5 in, 22-90 kg'),
    'L': ('splash_medium_main.pes', 'splash_medium_float.pes', 9, 32.0, 5.5, 1.60, 3500, 7000, '8-10 in, 90-280 kg'),
    'H': ('splash_big_main.pes', 'splash_big_float.pes', 15, 55.0, 7.5, 1.00, 4500, 9000, '11-15 in, 280-1000 kg'),
    'X': ('splash_giga_main.pes', 'splash_big_float.pes', 15, 85.0, 9.0, 1.25, 5500, 10000, '16-20 in, 1000+ kg'),
}
DYES = {'Red': (0.95, 0.18, 0.15), 'Green': (0.20, 0.85, 0.30), 'Yellow': (1.00, 0.90, 0.20), 'Orange': (1.00, 0.55, 0.12),
        'Blue': (0.20, 0.45, 1.00), 'Violet': (0.65, 0.30, 0.90)}
DYE_ROWS = [('H', c) for c in DYES] + [('X', c) for c in DYES] + [('L', c) for c in ('Red', 'Green', 'Yellow', 'Blue')]

def rows_layout():
    """{number: (name, kind, spec)}; kind: flak / flakfar / splash / splashfar / dye"""
    out, n = {}, FIRST
    for f in FLAK_NEAR: out[n] = (f[0], 'flak', f); n += 1
    for f in FLAK_FAR: out[n] = (f[0], 'flakfar', f); n += 1
    for c in CALS: out[n] = ('Splash' + c, 'splash', c); n += 1
    for c in CALS: out[n] = ('SplashFar' + c, 'splashfar', c); n += 1
    for c, col in DYE_ROWS: out[n] = ('SplashDye%s_%s' % (c, col), 'dye', (c, col)); n += 1
    assert n == LAST + 1, n
    return out

def number_of(name): return next(n for n, r in rows_layout().items() if r[0] == name)
def dye_row(cal, colour): return next((n for n, r in rows_layout().items() if r[1] == 'dye' and r[2] == (cal, colour)), None)

# ---------------------------------------------------------------- particle files
def lod(text, outer, inner=None):
    inner = outer * 0.6 if inner is None else inner
    def fn(ctx, name, rest):
        if 'Layer' in ctx:
            if name == 'LODFadeOut': return '0.0000 Const %.4f' % outer
            if name == 'LODFadeOutWidth': return '0.0000 Const %.4f' % (outer * 0.25)
        elif 'Emitter' not in ctx and 'BoundSphere' not in ctx:
            if name == 'LODOuterDistance': return '0.0000 Const %.4f' % outer
            if name == 'LODInnerDistance': return '0.0000 Const %.4f' % inner
            if name == 'SoftParticle': return '1'                          # depth fade on hulls and the sea
        return None
    return pes_walk(text, fn)

def scale_system(text, k, life_k=1.0):
    def fn(ctx, name, rest):
        if 'Emitter' in ctx or 'Layer' in ctx: return None
        if name == 'MaxParticleSize': return '%.4f' % (float(rest) * k)
        if name == 'MaxEmitters' and life_k > 1.0: return cmap(rest, lambda v: math.ceil(v * life_k))   # live instances may overlap longer
        if name == 'Coords':
            f = [float(x) for x in rest.split()]
            return ' '.join('%.4f' % x for x in f[:3] + [f[3] * k] + f[4:])
        return None
    return pes_walk(text, fn)

def tint(rest, end, contrast, stock_end):
    """colour curve whose end is `end`; contrast 1 keeps the stock darkening of the young burst, 0 is flat"""
    return cmap(rest, lambda v: max(0.0, min(1.0, end * ((1.0 - contrast) + contrast * v / stock_end))))

def flak_pes(stock, spec):
    name, row, k, life, col, contrast, alpha, wind, glints, drop, outer, _ = spec
    t = stock['explosion_flak.pes']
    t = drop_emitters(t, {'e_flash', 'e_glint', 'e_debris', 'e_body', 'e_lobe', 'e_sat', 'e_shred', 'e_trail'} - set(drop))
    lk = life / 9.0                                                       # 9 s = the stock body life
    def fn(ctx, nm, rest):
        p = ctx.get('Particle')
        if 'Layer' in ctx and ctx['Layer'] == 'Lfire' and nm == 'MaxParticles' and glints: return '0.0000 Const %.4f' % (6 + glints)
        if 'Emitter' in ctx and not p:
            if nm in ('OuterRadius', 'InnerRadius'): return cmap(rest, lambda v: v * k)
            return None
        if not p: return None
        if p in FLAK_SMOKE:
            if nm == 'Lifetime': return cmap(rest, lambda v: v * lk)
            if nm in ('Size', 'Length', 'Width'):
                r = cmap(rest, lambda v: v * k)
                return cstretch(r, 1.0 / lk, 1.25 if nm == 'Size' else 1.0) if lk > 1 else r
            if nm in ('Speed', 'VerticalSpeed'):
                r = cmap(rest, lambda v: v * k)
                return cstretch(r, 1.0 / lk) if lk > 1 else r
            if nm.startswith('Color_') and col:
                r = tint(rest, col['RGB'.index(nm[-1])], contrast, STOCK_END[nm[-1]])
                return cstretch(r, 1.0 / lk) if lk > 1 else r
            if nm.startswith('Color_') and lk > 1: return cstretch(rest, 1.0 / lk)
            if nm == 'Alpha' and alpha != 1.0: return cmap(rest, lambda v: v * alpha)     # alpha keeps its stock shape over the whole life
            if nm == 'WindSensitivity': return '0.0000 Const %.4f' % wind
            return None
        if nm in ('Size', 'Length', 'Width', 'Speed', 'VerticalSpeed'): return cmap(rest, lambda v: v * min(max(k, 0.3), 2.0))   # flash, streaks, debris
        if p == 'glint':                                                  # shrapnel streaks: glints count, 0.2 s
            if nm == 'Lifetime': return '40.0000 Const 0.2000'
            if nm == 'BornRatio': return '0.0000 Const %.4f' % (glints / (151.5 * 0.02))
        if p == 'debris' and nm == 'Lifetime': return cmap(rest, lambda v: v * min(max(1.0, k), 2.0))
        return None
    t = pes_walk(t, fn)
    return lod(scale_system(t, max(k, 0.3), lk), outer)

def streamer_pes(stock, spec):
    """Type 3 incendiary streamers: the sparks of airburst_medium.pes, white-yellow, burning ~3.5 s, falling, thrown out with the burst size"""
    name, row, k, life, col, contrast, alpha, wind, glints, drop, outer, _ = spec
    t = drop_emitters(stock['airburst_medium.pes'], {'E_flash', 'E_sparks'})
    sk = k / 2.5
    def fn(ctx, nm, rest):
        p = ctx.get('Particle')
        if 'Layer' in ctx and nm == 'MaxParticles': return '0.0000 Const %.4f' % (72.0 if ctx['Layer'] == 'Ladd' else 4.0)
        if 'Emitter' in ctx and not p:
            if nm == 'OuterRadius': return cmap(rest, lambda v: v * k)
            return None
        if p in ('spark', 'ember'):
            if nm == 'Lifetime': return '30.0000 Const %.4f' % (3.5 if p == 'spark' else 2.5)
            if nm == 'Speed': return cmap(rest, lambda v: v * sk)
            if nm == 'Size': return cmap(rest, lambda v: v * 1.6 * sk)
            if nm == 'Color_R': return '0.0000 Const 1.0000'
            if nm == 'Color_G': return '0.0000 Const 0.9600'
            if nm == 'Color_B': return '0.0000 Const 0.8500'
        if p in ('flash', 'core') and nm == 'Size': return cmap(rest, lambda v: v * sk)
        return None
    return lod(scale_system(pes_walk(t, fn), sk), outer)

def flak_far_pes(stock, spec):
    name, row, k, life, col, contrast, outer, _ = spec
    t = drop_emitters(stock['explosion_flak.pes'], {'e_body'})
    lk = life / 9.0
    def fn(ctx, nm, rest):
        p = ctx.get('Particle')
        if p != 'body': return None
        if nm == 'Lifetime': return cmap(rest, lambda v: v * lk)
        if nm in ('Size', 'Speed', 'VerticalSpeed'):
            r = cmap(rest, lambda v: v * k)
            return cstretch(r, 1.0 / lk, 1.25 if nm == 'Size' else 1.0) if lk > 1 else r
        if nm.startswith('Color_'):
            r = tint(rest, col['RGB'.index(nm[-1])], contrast, STOCK_END[nm[-1]]) if col else rest
            return cstretch(r, 1.0 / lk) if lk > 1 else r
        if nm == 'WindSensitivity': return '0.0000 Const 0.6000'
        return None
    return lod(scale_system(pes_walk(t, fn), k, lk), outer, 0.0)

def splash_factors(stock, cal):
    main, flt, row, h, life, kw, near, far, _ = SPLASH[cal]
    info = pes_info(stock[main])
    viz = next(p for p in info['parts'] if p['particle'] == 'viz')
    return h / apex(info), life / cvals(viz['p']['Lifetime'])[0], kw

def splash_pes(stock, cal, part, colour=None, far=False):
    """a copy of the stock column (part 'main') or base ring (part 'float') scaled to the class: height kh, life kt, width kw"""
    main, flt, row, h, life, kw0, near, faro, _ = SPLASH[cal]
    kh, kt, kw = splash_factors(stock, cal)
    t = stock[main if part == 'main' else flt]
    if far: t = drop_emitters(t, {'e_alap'})
    if part == 'float': kt = min(kt, 2.0)
    def fn(ctx, nm, rest):
        p = ctx.get('Particle')
        if 'Layer' in ctx:
            if far and nm == 'MaxParticles': return '0.0000 Const %.4f' % min(6.0, cvals(rest)[0])
            return None
        if 'Emitter' in ctx and not p:
            if nm in ('Radius', 'InnerDistance', 'OuterDistance', 'OuterRadius', 'InnerRadius'): return cmap(rest, lambda v: v * kw)
            return None
        if not p: return None
        if part == 'float':
            if nm == 'Lifetime': return cmap(rest, lambda v: v * kt)
            if nm == 'Size': return cmap(rest, lambda v: v * kw)
            if nm in ('Speed', 'VerticalSpeed'): return cmap(rest, lambda v: v * kw / kt)
            if colour and nm.startswith('Color_'): return cmap(rest, lambda v: v * (0.8 + 0.2 * colour['RGB'.index(nm[-1])]))  # a faint stain
            return None
        if nm == 'Lifetime': return cmap(rest, lambda v: v * kt)
        if nm in ('Speed', 'VerticalSpeed'): return cmap(rest, lambda v: v * kh / kt)
        if nm == 'Length': return cmap(rest, lambda v: v * kh)
        if nm == 'Width': return cmap(rest, lambda v: v * kw * (1.6 if far else 1.0))
        if nm == 'Size': return cmap(rest, lambda v: v * kw * (1.4 if far else 1.0))
        if colour and nm.startswith('Color_'):
            c = colour['RGB'.index(nm[-1])]
            return cmap(rest, lambda v: v * (0.35 + 0.65 * c))                     # dyed water: the column takes the colour
        return None
    t = pes_walk(t, fn)
    k = max(kh, kw) if part == 'main' else kw
    return lod(scale_system(t, k, kt), faro if far else near, 0.0 if far else None)

def build_files(stock):
    """{row number: [(file name under particles/flaksplash, text)]}"""
    out = {}
    for n, (name, kind, spec) in rows_layout().items():
        base = name.lower()
        if kind == 'flak':
            fs = [(base + '.pes', flak_pes(stock, spec))]
            if 'Sanshiki' in name: fs.append((base + '_streamers.pes', streamer_pes(stock, spec)))
        elif kind == 'flakfar': fs = [(base + '.pes', flak_far_pes(stock, spec))]
        elif kind == 'splash': fs = [(base + '_main.pes', splash_pes(stock, spec, 'main')), (base + '_float.pes', splash_pes(stock, spec, 'float'))]
        elif kind == 'splashfar': fs = [(base + '.pes', splash_pes(stock, spec, 'main', far=True))]
        else:
            cal, colour = spec
            fs = [(base + '_main.pes', splash_pes(stock, cal, 'main', DYES[colour])), (base + '_float.pes', splash_pes(stock, cal, 'float', DYES[colour]))]
        out[n] = [(PDIR + '/' + f, t if t.endswith('\n') else t + '\n') for f, t in fs]
    return out

STOCK_PES = sorted({'explosion_flak.pes', 'airburst_medium.pes'} | {s[0] for s in SPLASH.values()} | {s[1] for s in SPLASH.values()})

# ---------------------------------------------------------------- Effects rows
def row_parts(text):
    """[(index, inner text)] of one Effects row"""
    return [(int(m[1]), m[2]) for m in re.finditer(r'(?ms)^\t\[(\d+)\]\s*=\s*\n\t\{\n(.*?)^\t\},?\n', text)]

def stock_row(effects_text, n):
    m = re.search(r'(?ms)^Effects\[%d\]\s*=.*?^\}' % n, effects_text)
    if not m: raise SystemExit('INFRA: stock Effects[%d] not found' % n)
    return m[0]

def scaled(inner, k):
    """Shake / SlopeRumble / Splash / Waterdrops numbers scaled for a smaller or bigger effect"""
    if k == 1.0: return inner
    return re.sub(r'(\["(?:Radius|Strength|StartMagnitude|Amplitude|Range)"\]\s*=\s*)([\d.]+)', lambda m: m[1] + ('%.3g' % (float(m[2]) * k)), inner)

def row_text(n, name, comment, stock_text, pes, keep, k=1.0):
    """our row: the kept parts of the stock row (its sound and shake, same Sample strings), then our particle parts"""
    parts = [inner for i, inner in sorted(row_parts(stock_text)) if re.search(r'\["Type"\]\s*=\s*"(\w+)"', inner)[1] in keep]
    parts = [scaled(p, k) if '"Sound"' not in p else p for p in parts]
    parts += ['\t\t["Autostart"] = true,\n\t\t["Particle"] = "%s",\n\t\t["Type"] = "Particle",\n' % f for f in pes]
    out = ['Effects[%d] =\n{' % n]
    for i, inner in enumerate(parts, 1): out.append('\t[%d] =\n\t{\n%s\t},' % (i, inner))
    out.append('\t["Comment"] = "%s",\n\t["Name"] = "%s",\n\t["Type"] = "Effect",\n}\n' % (comment.replace('"', "'"), name))
    return '\n'.join(out)

FLAK_KEEP = {'Sound', 'Shake', 'SlopeRumble'}
SPLASH_KEEP = {'Sound', 'Shake', 'SlopeRumble', 'Waterdrops', 'Splash'}

def base_row(n):
    name, kind, spec = rows_layout()[n]
    if kind in ('flak', 'flakfar'): return spec[1]
    return SPLASH[spec if kind in ('splash', 'splashfar') else spec[0]][2]

def fx_lua(effects_text, files):
    out = ['-- Flak bursts and shell splashes by calibre (J6; own/fx/flak_splash.h rows 1060..1099; generated by tools/scale_release_stage/flaksplash_layer.py).',
           '-- Kept by name (own/effects/kept_effects.h), never named by a class field: the C++ picks the row for each burst / splash from',
           '-- zz_shellflak_map.lua. Each row has its own particle files (particles/flaksplash); the sound / shake parts are those of the stock row named.', '']
    for n, (name, kind, spec) in sorted(rows_layout().items()):
        stock = stock_row(effects_text, base_row(n))
        pes = [f for f, _ in files[n]]
        if kind == 'flak':
            k = 0.4 if 'Light' in name else 1.0
            comment = '%s (sound / shake of stock %d)' % (spec[11], spec[1])
            out.append(row_text(n, name, comment, stock, pes, FLAK_KEEP, k))
        elif kind == 'flakfar':
            out.append(row_text(n, name, '%s (sound of stock %d)' % (spec[7], spec[1]), stock, pes, {'Sound'}))
        elif kind == 'splash':
            s = SPLASH[spec]
            out.append(row_text(n, name, 'splash column %s %s: ~%.0f m, stands %.1f s (sound / shake / drops of stock %d)' % (spec, s[8], s[3], s[4], s[2]),
                                stock, pes, SPLASH_KEEP, {'S': 0.8, 'M': 1.0, 'L': 1.3, 'H': 1.0, 'X': 1.2}[spec]))
        elif kind == 'splashfar':
            s = SPLASH[spec]
            out.append(row_text(n, name, 'far LOD of the %s column: one emitter, <= 6 sprites (sound of stock %d)' % (spec, s[2]), stock, pes, {'Sound'}))
        else:
            cal, colour = spec
            s = SPLASH[cal]
            out.append(row_text(n, name, 'dye load %s, %s column (sound / shake / drops of stock %d)' % (colour.lower(), cal, s[2]),
                                stock, pes, SPLASH_KEEP, {'L': 1.3, 'H': 1.0, 'X': 1.2}[cal]))
    return '\n'.join(out)

# ---------------------------------------------------------------- the data: classes, devices, ships
def blocks(text, head):
    parts = re.split(r'(?m)^' + head + r'\[(\d+)\]\s*=([^\n]*)\n', text)
    return {int(n): (c.strip(), re.split(r'(?m)^\}', b)[0]) for n, c, b in zip(parts[1::3], parts[2::3], parts[3::3])}

def load(game, overlay):
    roots = [overlay, game]
    bullets, _ = st.load(game, overlay)
    raw = {}
    for rel, head in (('classtables/arcade/bulletclasses.lua', 'ArcadeTable'), ('classtables/one_mode_bullets.lua', 'T'), ('classtables/one_mode_shells.lua', 'T')):
        p = st.find(roots, 'scripts/datatables/' + rel)
        if p: raw.update(blocks(st.read(p), head))
    for i, b in bullets.items():
        head, body = raw.get(i, ('', ''))
        b['Head'] = head
        b['Rocket'] = bool(re.search(r'\["Acceleration"\]', body)) or bool(re.search(r'rocket|RIM-|missile', b['Name'] + ' ' + b['Comment'], re.I))
        b['ExplAirEfx'] = st.field(body, 'ExplAirEfx')
        b['ExplWaterEfx'] = st.field(body, 'ExplWaterEfx')
    sh = st.read(st.find(roots, 'scripts/datatables/classtables/one_mode_shells.lua'))
    for m in re.finditer(r'(?ms)^M\((\d+), \{(.*?)^\}\)', sh):
        if int(m[1]) in bullets and bullets[int(m[1])].get('Shell'):
            bullets[int(m[1])]['Shell']['Nation'] = (re.search(r'\["Nation"\]\s*=\s*"([^"]*)"', m[2]) or [0, ''])[1]
            bullets[int(m[1])]['Shell']['Gun'] = (re.search(r'\["Gun"\]\s*=\s*"([^"]*)"', m[2]) or [0, ''])[1]
    for i, (head, body) in raw.items():
        if i in bullets and bullets[i].get('Shell') and 'Nation' not in bullets[i]['Shell']:
            bullets[i]['Shell']['Nation'] = (re.search(r'\["Nation"\]\s*=\s*"([^"]*)"', body) or [0, ''])[1]
            bullets[i]['Shell']['Gun'] = (re.search(r'\["Gun"\]\s*=\s*"([^"]*)"', body) or [0, ''])[1]
    families = {int(m[1]): [int(x) for x in re.findall(r'= (\d+)', m[2])] for m in re.finditer(r'(?m)^ShellFamilies\[(\d+)\] = \{(.*)\}', sh)}
    # devices: arcade/deviceclasses.lua, zz_iowa_abl_devices.lua (806 = copy of 770), one_mode_devices.lua B(id, slot, old, new)
    dev = blocks(st.read(st.find(roots, 'scripts/datatables/classtables/arcade/deviceclasses.lua')), 'ArcadeTable')
    devb = {i: [int(x) for x in re.findall(r'\["Bullet"\]\s*=\s*(\d+)', b)] for i, (c, b) in dev.items()}
    p = st.find(roots, 'scripts/datatables/classtables/zz_iowa_abl_devices.lua')
    if p:
        for m in re.finditer(r'ArcadeTable\[(\d+)\] = copy\(ArcadeTable\[(\d+)\]\)', st.read(p)): devb[int(m[1])] = list(devb.get(int(m[2]), []))
    for m in re.finditer(r'(?m)^B\((\d+), (\d+), (\d+), (\d+)\)', st.read(st.find(roots, 'scripts/datatables/classtables/one_mode_devices.lua'))):
        i, s, o, nw = map(int, m.groups())
        if i in devb and len(devb[i]) >= s and devb[i][s - 1] == o: devb[i][s - 1] = nw
    ships = {}
    for i, (c, b) in blocks(st.read(st.find(roots, 'scripts/datatables/autoload/vehicleclasses.lua')), 'VehicleClass').items():
        ty = (re.search(r'(?m)^\t\["Type"\]\s*=\s*"(\w+)"', b) or [0, ''])[1]
        name = (re.search(r'(?m)^\t\["Name"\]\s*=\s*"([^"]*)"', b) or [0, c.lstrip('- ')])[1]
        guns = set()
        for g in re.finditer(r'\["Gun"\]\s*=\s*\{([^}]*)\}', b): guns |= {int(x) for x in re.findall(r'=\s*(\d+)', g[1])}
        ships[i] = dict(Name=name, Type=ty, Devices=sorted(guns))
    effects_text = st.read(st.find(roots, 'scripts/datatables/autoload/effects.lua'))
    return dict(bullets=bullets, devices=devb, ships=ships, families=families, effects_text=effects_text, roots=roots)

def usage(data):
    """{bullet: set of ship class ids} (ships only), {bullet: {partner bullet: uses}} (other shells of the same devices, weighted by vehicles)"""
    shooters, partners = {}, {}
    for v, s in data['ships'].items():
        for d in s['Devices']:
            bl = data['devices'].get(d, [])
            for b in bl:
                if s['Type'] in SHIP_TYPES: shooters.setdefault(b, set()).add(v)
                for o in bl:
                    if o != b: partners.setdefault(b, {}).setdefault(o, 0); partners[b][o] += 1
    for b in list(shooters):                                            # the other kinds of a ship's default shell (C++ may switch ammunition)
        for o in data['families'].get(b, []):
            if o != b: shooters.setdefault(o, set()).update(shooters[b])
    return shooters, partners

# ---------------------------------------------------------------- dye loads (per ship class of the game; one game class = several real ships)
# (regex on the game ship class name, colour or None, status, note). Status: documented / reported / uncertain. Only "documented" gives a Dye.
DYE_SHIPS = [
    (r'^Iowa 1984 \(New Jersey\)', 'Blue', 'uncertain', 'USS New Jersey: blue is the colour usually given for 1944/45; not documented for 1984'),
    (r'^Iowa class', None, 'uncertain', 'four ships, one colour each (Iowa orange?, New Jersey blue?, Missouri red?, Wisconsin green?): uncertain'),
    (r'^North Carolina class', None, 'uncertain', 'North Carolina / Washington: dye colours not found'),
    (r'^South Dakota class', None, 'uncertain', 'South Dakota / Indiana / Massachusetts / Alabama: dye colours not found'),
    (r'^(Colorado|Tennessee|Pennsylvania|Nevada|New York) class', None, 'uncertain', 'older USN battleships (Surigao Strait): dye colours not found'),
    (r'^Yamato class', None, 'uncertain', 'Yamato / Musashi: Samar accounts give the colours inconsistently'),
    (r'^Kongo class', None, 'reported', 'Kongo / Haruna / Kirishima / Hiei: red and yellow splashes reported at Samar (Kongo, Haruna), per ship uncertain'),
    (r'^Nagato class', None, 'uncertain', 'Nagato / Mutsu: pink or violet reported, uncertain'),
]
DYE_ACCEPT = {'documented'}

def dye_of(data, shooters, cal):
    """(row or None, note): a Dye row only when every ship class that fires the class has a documented dye of one colour"""
    if cal not in ('L', 'H', 'X') or not shooters: return None, ''
    cols, why = set(), []
    for v in sorted(shooters):
        name = data['ships'][v]['Name']
        e = next((x for x in DYE_SHIPS if re.search(x[0], name)), None)
        if not e or e[2] not in DYE_ACCEPT or not e[1]:
            why.append('%s: %s' % (name, e[3] if e else 'no dye known'))
            continue
        cols.add(e[1])
    if why or len(cols) != 1: return None, '; '.join(sorted(set(why))[:4]) + (' ...' if len(set(why)) > 4 else '')
    c = cols.pop()
    return dye_row(cal, c), 'documented %s for %s' % (c, ', '.join(sorted(data['ships'][v]['Name'] for v in shooters)))

# ---------------------------------------------------------------- the class -> row rules (the C++ reads only their result)
def height_of(mm):
    pts = [(76, 8), (102, 11), (127, 15), (152, 20), (203, 30), (260, 38), (280, 42), (305, 46), (356, 57), (381, 63), (406, 75), (460, 90), (510, 100)]
    if mm <= pts[0][0]: return pts[0][1] * mm / pts[0][0]
    for (a, ha), (b, hb) in zip(pts, pts[1:]):
        if mm <= b: return ha + (hb - ha) * (mm - a) / (b - a)
    return pts[-1][1]

def flak_gun(i, b, partners, bullets):
    """(nation, calibre mm, mass kg, sanshiki, how) of a flak class: the surface shell of the same devices (most used), else its name"""
    text = ' '.join((b.get('Head', ''), b['Comment'], b['Name']))
    sanshiki = bool(re.search(r'Sanshiki|Type 3', text))
    cand = [(n, o) for o, n in partners.get(i, {}).items() if bullets.get(o, {}).get('Shell') and bullets[o]['Shell'].get('CalibreMm')]
    if cand:
        n, o = max(cand, key=lambda x: (x[0], bullets[x[1]]['Shell']['CalibreMm']))
        s = bullets[o]['Shell']
        return s.get('Nation', ''), s['CalibreMm'], s['MassKg'], sanshiki, 'gun of shell %d (%s %s)' % (o, s.get('Nation', ''), s.get('Gun', ''))
    m = re.search(r'(\d{2,4})\s*mm', b.get('Head', ''))
    if m: mm, nation = float(m[1]), 'JP' if sanshiki or 'IJN' in text else ''
    elif re.search(r"5inch|5''|Atlanta|US Flak", text): mm, nation = 127.0, 'US'
    elif 'Akizuki' in text: mm, nation = 100.0, 'JP'
    elif re.search(r'Jap|JP', text): mm, nation = 127.0, 'JP'
    else: return None
    mm = min(mm, 510.0)                                                 # '1600mm Sanshiki' (163, no device): the biggest real gun
    return nation, mm, 25.0 * (mm / 127.0) ** 3, sanshiki, 'no device: by its name (%s)' % text.strip()[:60]

def flak_look(nation, mm, sanshiki):
    if mm < 50: return 'FlakLight40' if mm >= 30 else 'FlakLight25'
    if sanshiki: return 'FlakSanshikiX' if mm >= 340 else 'FlakSanshikiL'
    if nation in ('US', 'MODERN'): return 'FlakUSN127' if mm >= 100 else 'FlakUSN76'
    if nation == 'JP': return 'FlakIJN127' if mm >= 115 else 'FlakIJN100'
    return 'FlakMidGrey'

def build(game, overlay, data=None):
    data = data or load(game, overlay)
    stock = {}
    for f in STOCK_PES:
        p = st.find([os.path.join(r, 'particles') for r in data['roots']], f)
        if not p: raise SystemExit('INFRA: no particles/%s' % f)
        stock[f] = st.read(p)
    files = build_files(stock)
    fx = fx_lua(data['effects_text'], files)
    infos = {n: [pes_info(t) for _, t in fs] for n, fs in files.items()}
    layout = rows_layout()
    bullets = data['bullets']
    shooters, partners = usage(data)
    flak, splash, table = {}, {}, []
    for i, b in sorted(bullets.items()):
        ty = b['Type']
        if ty not in ('Artillery', 'Flak', 'Bullet'): continue
        used = shooters.get(i, set())
        row = dict(id=i, type=ty, name=b['Name'], used=len(used), flak=None, splash=None, why_flak='', why_splash='', nation='', mm=0.0, kg=0.0, dye_note='')
        if ty == 'Bullet':
            row['why_splash'] = row['why_flak'] = 'Bullet: MG / light AA round, no air burst in the game; its stock water hit stays (rows 1065 / 1066 are ready for a self-destruct puff)'
            table.append(row); continue
        if b.get('Rocket'):
            row['why_splash'] = row['why_flak'] = 'rocket / missile (motor, warhead): not a gun shell; keeps its stock bursts'
            table.append(row); continue
        gun = None
        if ty == 'Flak':
            gun = flak_gun(i, b, partners, bullets)
            if not gun: row['why_flak'] = row['why_splash'] = 'FALLBACK: flak class without a device or a known name'; table.append(row); continue
            nation, mm, kg, sanshiki, how = gun
            look = flak_look(nation, mm, sanshiki)
            near = number_of(look)
            far = number_of(FLAK_FAR_OF[look])
            ni = infos[near]
            flak[i] = dict(Near=near, Far=far, Life=round(max(life_bound(x) for x in ni), 1), SizeM=round(size_max(ni[0], 'body'), 1), Look=look, How=how)
        else:
            s = b.get('Shell')
            if not s or not s.get('CalibreMm'):
                row['why_splash'] = 'FALLBACK: artillery without Shell data'; table.append(row); continue
            nation, mm, kg = s.get('Nation', ''), s['CalibreMm'], s['MassKg']
        cal = CALS[st.calibre_class(mm, kg)]
        near, far = number_of('Splash' + cal), number_of('SplashFar' + cal)
        dye, note = dye_of(data, used, cal)
        e = dict(Near=near, Far=far, Life=round(max(life_bound(x) for x in infos[near]), 1), HeightM=round(height_of(mm), 1),
                 RadiusM=round(4.0 * max(kg, 1.0) ** (1.0 / 3.0), 1), Foam=round(min(1.0, 0.25 + 0.75 * math.sqrt(max(kg, 0.0) / 1460.0)), 2), Cal=cal)
        if dye: e['Dye'] = dye
        splash[i] = e
        row.update(nation=nation, mm=mm, kg=kg, dye_note=note)
        table.append(row)
    return dict(data=data, files=files, fx=fx, infos=infos, layout=layout, flak=flak, splash=splash, table=table, shooters=shooters, stock=stock)

def map_lua(flak, splash):
    out = ['-- FlakBursts[bullet id] = { Near, Far, Life, SizeM } (own/fx/flak_splash: the burst of a flak class, instead of its ExplAirEfx)',
           '-- Splashes[bullet id] = { Near, Far, Life, HeightM, RadiusM, Foam [, Dye] } (the splash of a shell in the sea, instead of its ExplWaterEfx)',
           '-- Generated by tools/scale_release_stage/flaksplash_layer.py; a bullet without a line keeps its class effect. Life = upper bound of the',
           '-- near row (s), SizeM = burst sprite size, HeightM = historical column height of the calibre, RadiusM = base surge / foam disc radius,',
           '-- Foam = foam strength 0..1; all machine metres (hull scale 1:1). Dye = the dyed column row (only when every ship class firing it has a',
           '-- documented dye). Near rows draw up to the LODOuterDistance of their .pes, far rows from 0 (switch at the near row distance).',
           'FlakBursts = FlakBursts or {}', 'Splashes = Splashes or {}']
    for i in sorted(flak):
        e = flak[i]
        out.append('FlakBursts[%d] = { Near = %d, Far = %d, Life = %.1f, SizeM = %.1f }  -- %s, %s' % (i, e['Near'], e['Far'], e['Life'], e['SizeM'], e['Look'], e['How']))
    for i in sorted(splash):
        e = splash[i]
        dye = ', Dye = %d' % e['Dye'] if e.get('Dye') else ''
        out.append('Splashes[%d] = { Near = %d, Far = %d, Life = %.1f, HeightM = %.1f, RadiusM = %.1f, Foam = %.2f%s }  -- %s' % (
            i, e['Near'], e['Far'], e['Life'], e['HeightM'], e['RadiusM'], e['Foam'], dye, e['Cal']))
    return '\n'.join(out) + '\n'

def kept_lines():
    return ['    {"%s", "%s"},' % (name, WANTED % n) for n, (name, _, _) in sorted(rows_layout().items())]

# ---------------------------------------------------------------- checks (each returns a list of faults)
def parse_rows(text):
    out = {}
    parts = re.split(r'(?m)^Effects\[(\d+)\]\s*=', text)
    for n, b in zip(parts[1::2], parts[2::2]):
        body = re.split(r'(?m)^\}', b)[0]
        if body.count('{') != body.count('}') + 1: out[int(n)] = None; continue
        name = re.search(r'(?m)^\t\["Name"\]\s*=\s*"([^"]+)"', body)
        out[int(n)] = dict(name=name[1] if name else None, pes=re.findall(r'\["Particle"\]\s*=\s*([^\n,]*)', body),
                           samples=re.findall(r'\["Sample"\]\s*=\s*"([^"]+)"', body), types=re.findall(r'\["Type"\]\s*=\s*"(\w+)"', body))
    return out

def stock_names(data):
    """names and particle files of every Effects row of the game and the overlay outside this layer"""
    names, pes, numbers = {}, set(), {}
    for r in reversed(data['roots']):
        d = os.path.join(r, 'scripts/datatables/autoload')
        for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
            if not f.endswith('.lua') or f == os.path.basename(FX): continue
            t = st.read(os.path.join(d, f))
            parts = re.split(r'(?m)^Effects\[(\d+)\]\s*=', t)
            for n, b in zip(parts[1::2], parts[2::2]):
                b = re.split(r'(?m)^\}', b)[0]
                m = re.search(r'(?m)^\t\["Name"\]\s*=\s*"([^"]+)"', b)
                if m: names[m[1].lower()] = int(n)
                numbers[int(n)] = f
    for r in data['roots']:
        d = os.path.join(r, 'particles')
        if os.path.isdir(d): pes |= {f.lower() for f in os.listdir(d) if f.lower().endswith('.pes')}
    return names, pes, numbers

def check(b, fx_text=None, map_text=None, files=None, kept=None, header=None, flak=None, splash=None, table=None):
    bad = []
    data = b['data']
    fx_text = b['fx'] if fx_text is None else fx_text
    files = {f: t for fs in b['files'].values() for f, t in fs} if files is None else files
    flak = b['flak'] if flak is None else flak
    splash = b['splash'] if splash is None else splash
    table = b['table'] if table is None else table
    layout = b['layout']
    parsed = parse_rows(fx_text)
    want = set(range(FIRST, LAST + 1))
    if set(parsed) != want: bad.append('rows: %s missing, %s outside %d..%d' % (sorted(want - set(parsed)), sorted(set(parsed) - want), FIRST, LAST))
    snames, spes, snumbers = stock_names(data)
    owner, names = {}, {}
    for n, p in sorted(parsed.items()):
        if p is None or not p['name']: bad.append('Effects[%d] does not parse' % n); continue
        name = p['name']
        if name in names: bad.append('Effects[%d] name %s also row %d' % (n, name, names[name]))
        names[name] = n
        if name.lower() in snames: bad.append('Effects[%d] %s: borrowed stock row name (stock Effects[%d])' % (n, name, snames[name.lower()]))
        if n in layout and name != layout[n][0]: bad.append('layout: Effects[%d] is %s, the contract says %s' % (n, name, layout[n][0]))
        if not re.match(r'(Flak|Splash)', name): bad.append('Effects[%d] %s: name without the Flak / Splash prefix' % (n, name))
        if not p['pes']: bad.append('Effects[%d] %s has no particle part' % (n, name))
        for raw in p['pes']:
            f = raw.strip().strip('"')
            if raw.strip().startswith('efxPath') or not raw.strip().startswith('"') or not f.startswith(PDIR + '/'):
                bad.append('Effects[%d] %s: particle %s is not one of particles/%s (borrowed stock particle)' % (n, name, raw.strip(), PDIR)); continue
            if f.split('/')[-1].lower() in spes: bad.append('Effects[%d] %s: particle %s has the name of a stock particle' % (n, name, f))
            if f not in files: bad.append('Effects[%d] %s: particle file particles/%s is missing' % (n, name, f))
            if f in owner and owner[f] != n: bad.append('Effects[%d] %s: particle %s is also used by row %d' % (n, name, f, owner[f]))
            owner[f] = n
        if n in layout:
            stock = parse_rows(stock_row(data['effects_text'], base_row(n)) + '\n')[base_row(n)]
            if p['samples'] != stock['samples']: bad.append('Effects[%d] %s: sound %s, stock row %d has %s' % (n, name, p['samples'], base_row(n), stock['samples']))
    for n in sorted(want):                                             # nothing else of the game / overlay in our numbers
        if n in snumbers: bad.append('Effects[%d] is also defined in %s' % (n, snumbers[n]))
    # the particle files: soft particles, LOD, far rows cheap, heights by calibre
    for n, (name, kind, spec) in sorted(layout.items()):
        fs = [x.strip().strip('"') for x in (parsed.get(n) or {}).get('pes', [])]
        infos = [pes_info(files[f]) for f in fs if f in files]
        if not infos: continue
        for f, i in zip(fs, infos):
            if i['soft'] != '1': bad.append('particles/%s: SoftParticle is not 1' % f)
            if not i['lod'] or i['lod'] <= 0: bad.append('particles/%s: no LODOuterDistance' % f)
            if not i['parts']: bad.append('particles/%s: no particle' % f)
        sprites = sum(peak_sprites(i) for i in infos)
        if kind in ('flakfar', 'splashfar') and sprites > FAR_SPRITES: bad.append('far row %d %s draws %d sprites (> %d)' % (n, name, sprites, FAR_SPRITES))
        if kind == 'flak' and spec[8]:
            g = sum(emitted(i, p) for i in infos for p in i['parts'] if p['particle'] == 'glint')
            if not 8 <= round(g) <= 12: bad.append('row %d %s: %.1f shrapnel streaks (want 8-12)' % (n, name, g))
        if kind in ('splash', 'dye'):
            cal = spec if kind == 'splash' else spec[0]
            h = apex(infos[0])
            if abs(h - SPLASH[cal][3]) > 0.15 * SPLASH[cal][3]: bad.append('row %d %s: column ~%.0f m, class %s wants %.0f m' % (n, name, h, cal, SPLASH[cal][3]))
    # the map: every flak class and every ship-used shell class
    shooters = b['shooters']
    for r in table:
        i = r['id']
        if 'FALLBACK' in r['why_flak'] or 'FALLBACK' in r['why_splash']: bad.append('bullet %d (%s): no rule: %s' % (i, r['name'], r['why_flak'] or r['why_splash']))
        if r['type'] == 'Flak' and i not in flak and not r['why_flak']: bad.append('flak class %d (%s) is not in FlakBursts and has no reason' % (i, r['name']))
        if r['type'] in ('Artillery', 'Flak') and shooters.get(i) and i not in splash and not r['why_splash']:
            bad.append('ship-used shell class %d (%s, %d ship classes) is not in Splashes and has no reason' % (i, r['name'], len(shooters[i])))
    kinds = {n: k for n, (_, k, _) in layout.items()}
    for i, e in flak.items():
        if kinds.get(e['Near']) != 'flak' or kinds.get(e['Far']) != 'flakfar': bad.append('FlakBursts[%d]: rows %s / %s are not a near / far flak row' % (i, e['Near'], e['Far']))
        if not (0 < e['Life'] <= 60 and 0 < e['SizeM'] <= 200): bad.append('FlakBursts[%d]: life %.1f size %.1f' % (i, e['Life'], e['SizeM']))
    for i, e in splash.items():
        if kinds.get(e['Near']) != 'splash' or kinds.get(e['Far']) != 'splashfar': bad.append('Splashes[%d]: rows %s / %s are not a near / far splash row' % (i, e['Near'], e['Far']))
        if e.get('Dye') and (kinds.get(e['Dye']) != 'dye' or layout[e['Dye']][2][0] != layout[e['Near']][2]): bad.append('Splashes[%d]: Dye %s is not a dye row of class %s' % (i, e.get('Dye'), e.get('Cal')))
        if not (0 < e['Life'] <= 60 and 0 < e['HeightM'] <= 150 and 0 < e['RadiusM'] <= 100 and 0 <= e['Foam'] <= 1): bad.append('Splashes[%d]: numbers out of range %s' % (i, e))
        if e['Near'] in layout:
            h = SPLASH[layout[e['Near']][2]][3]
            if abs(e['HeightM'] - h) > 0.4 * e['HeightM']: bad.append('Splashes[%d]: %.0f m of the calibre, row %d column %.0f m' % (i, e['HeightM'], e['Near'], h))
    map_text = map_lua(b['flak'], b['splash']) if map_text is None else map_text
    gf = {int(m[1]): (int(m[2]), int(m[3])) for m in re.finditer(r'(?m)^FlakBursts\[(\d+)\] = \{ Near = (\d+), Far = (\d+)', map_text)}
    gs = {int(m[1]): (int(m[2]), int(m[3]), int(m[4]) if m[4] else 0) for m in re.finditer(r'(?m)^Splashes\[(\d+)\] = \{ Near = (\d+), Far = (\d+)[^}]*?(?:Dye = (\d+))? \}', map_text)}
    if gf != {i: (e['Near'], e['Far']) for i, e in flak.items()}: bad.append('map: FlakBursts of zz_shellflak_map.lua differ from the classes')
    if gs != {i: (e['Near'], e['Far'], e.get('Dye', 0)) for i, e in splash.items()}: bad.append('map: Splashes of zz_shellflak_map.lua differ from the classes')
    # kept list, feature range, the C++ header, borrows
    kept = st.read(KEPT) if kept is None else kept
    listed = dict(re.findall(r'(?m)^\s*\{"([^"]+)", "([^"]+)"\},', kept))
    for n, p in parsed.items():
        if p and p['name'] and (p['name'] not in listed or 'flak_splash' not in listed[p['name']] or 'number %d ' % n not in listed[p['name']] + ' '):
            bad.append('kept_effects.h: %s (%d) is not kept as a flak_splash row' % (p['name'], n))
    rows = {p['name'] for p in parsed.values() if p}
    for k, v in listed.items():
        if 'flak_splash' in v and k not in rows: bad.append('kept_effects.h: %s is kept as a flak_splash row but the layer has no such row' % k)
    f = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept)
    if not f or FIRST < int(f[1]) or LAST > int(f[2]): bad.append('rows %d..%d leave the feature range of kept_effects.h' % (FIRST, LAST))
    header = (st.read(HEADER) if os.path.isfile(HEADER) else None) if header is None else header
    if header:
        m = re.search(r'kFirstEffect = (\d+), kLastEffect = (\d+)', header)
        if not m or (int(m[1]), int(m[2])) != (FIRST, LAST): bad.append('C++: flak_splash.h rows %s, layer %d..%d' % (m and m.groups(), FIRST, LAST))
    for r in data['roots']:
        for sub in ('scripts/datatables/classtables', 'scripts/datatables/autoload'):
            d = os.path.join(r, sub)
            for dp, _, fs in os.walk(d):
                for fn in fs:
                    if not fn.endswith('.lua') or fn in (os.path.basename(FX), os.path.basename(MAP), 'effects.lua'): continue
                    for m in re.finditer(r'\["(\w*Efx\w*)"\]\s*=\s*(\d+)', st.read(os.path.join(dp, fn))):
                        if FIRST <= int(m[2]) <= LAST: bad.append('borrow: %s %s = %s names a flak_splash row' % (fn, m[1], m[2]))
    return bad

def staged(out):
    """(fx text, map text, files) read back from OUT"""
    fx, mp = os.path.join(out, FX), os.path.join(out, MAP)
    files = {}
    d = os.path.join(out, 'particles', PDIR)
    for f in sorted(os.listdir(d)) if os.path.isdir(d) else []:
        files[PDIR + '/' + f] = st.read(os.path.join(d, f))
    return (st.read(fx) if os.path.isfile(fx) else ''), (st.read(mp) if os.path.isfile(mp) else ''), files

def plants(game, overlay):
    b = build(game, overlay)
    base = check(b)
    if base: print('\n'.join(base)); return False
    fx = b['fx']
    files = {f: t for fs in b['files'].values() for f, t in fs}
    used = next(i for i in sorted(b['splash']) if b['shooters'].get(i) and b['data']['bullets'][i]['Type'] == 'Artillery')
    fl = next(iter(sorted(b['flak'])))
    pes1 = next(f for f in sorted(files) if 'splashm_main' in f)
    kept = st.read(KEPT)
    cases = [
        ('(a) a ship-used shell class missing from Splashes', dict(splash={i: e for i, e in b['splash'].items() if i != used}, map_text=None), 'not in Splashes'),
        ('(b) a flak class missing from FlakBursts', dict(flak={i: e for i, e in b['flak'].items() if i != fl}), 'not in FlakBursts'),
        ('(c) a row outside 1060..1099', dict(fx_text=fx + '\n' + fx[fx.index('Effects[1099]'):].replace('Effects[1099]', 'Effects[1100]').replace('"SplashDyeL_Blue"', '"SplashDyeL_Blue2"')), 'outside'),
        ('(c) a gap in 1060..1099', dict(fx_text=re.sub(r'(?s)Effects\[1081\] =.*?\n\}\n', '', fx)), 'missing'),
        ('(d) a kept line missing', dict(kept=kept.replace('{"SplashFarM", ', '{"SplashFarMx", ')), 'is not kept'),
        ('(d) a kept line names another number', dict(kept=kept.replace('number %d (layer flaksplash' % number_of('SplashL'), 'number 1001 (layer flaksplash')), 'is not kept'),
        ('(e) a missing .pes file', dict(files={f: t for f, t in files.items() if f != pes1}), 'is missing'),
        ('(f) a borrowed stock particle', dict(fx_text=fx.replace('"%s"' % pes1, '"splash_medium_main.pes"', 1)), 'borrowed stock particle'),
        ('(f) a borrowed stock particle via efxPath', dict(fx_text=fx.replace('"%s"' % pes1, 'efxPath.."gunshot_6inch.pes"', 1)), 'borrowed stock particle'),
        ('(f) a borrowed stock row name', dict(fx_text=fx.replace('"FlakUSN127"', '"Impact5InchFlak"', 1)), 'borrowed stock row name'),
        ('a lost stock sound', dict(fx_text=fx.replace('splash/splashbig/splash_big"', 'splash/splashmedium/splash_medium"', 1)), 'sound'),
        ('a column of the wrong height', dict(files=dict(files, **{pes1: pes_walk(files[pes1], lambda c, n, r: cmap(r, lambda v: v * 2) if n == 'Length' else None)})), 'column'),
        ('a hard-edged sprite (SoftParticle 0)', dict(files=dict(files, **{pes1: files[pes1].replace('Param SoftParticle 1', 'Param SoftParticle 0')})), 'SoftParticle'),
        ('a map line that differs', dict(map_text=re.sub(r'(Splashes\[\d+\] = \{ Near = )(\d+)', lambda m: m[1] + str(int(m[2]) + 1), map_lua(b['flak'], b['splash']), count=1)), 'map:'),
        ('a dye on a column of another class', dict(splash={**b['splash'], used: dict(b['splash'][used], Dye=dye_row('X' if b['splash'][used]['Cal'] != 'X' else 'H', 'Red'))}), 'is not a dye row'),
        ('C++ rows moved', dict(header='constexpr int kFirstEffect = 1060, kLastEffect = 1098;'), 'C++:'),
        ('feature range too short', dict(kept=re.sub(r'kFeatureEffectLast = \d+', 'kFeatureEffectLast = 1049', kept)), 'feature range'),
    ]
    ok = True
    for what, change, expect in cases:
        hit = any(expect in x for x in check(b, **change))
        ok &= hit
        print('plant: %-52s %s' % (what, 'caught' if hit else 'NOT CAUGHT'))
    # a flak class without a device or a known name, a shell without Shell data, a class field that names our row
    t2 = [dict(r, why_flak='FALLBACK: flak class without a device or a known name') if r['id'] == fl else r for r in b['table']]
    hit = any('no rule' in x for x in check(b, table=t2)); ok &= hit
    print('plant: %-52s %s' % ('a flak class the rules do not know', 'caught' if hit else 'NOT CAUGHT'))
    t3 = [dict(r, why_splash='') for r in b['table']]
    s3 = {i: e for i, e in b['splash'].items() if i != used}
    hit = any('not in Splashes' in x for x in check(b, table=t3, splash=s3)); ok &= hit
    print('plant: %-52s %s' % ('a ship-used class dropped without a reason', 'caught' if hit else 'NOT CAUGHT'))
    return ok

def stage(game, overlay, out):
    if os.path.abspath(out) in (os.path.abspath(game), os.path.abspath(overlay)): raise SystemExit('use a separate overlay folder')
    b = build(game, overlay)
    bad = check(b)
    if bad: print('\n'.join(bad)); raise SystemExit('flaksplash_layer: check failed, nothing written')
    d = os.path.join(out, 'particles', PDIR)
    if os.path.isdir(d):
        for f in os.listdir(d):
            if f.endswith('.pes'): os.remove(os.path.join(d, f))             # the folder is ours: no stale file
    written = [(FX, b['fx']), (MAP, map_lua(b['flak'], b['splash']))] + [('particles/' + f, t) for fs in b['files'].values() for f, t in fs]
    written.append(('before/NOTHING_REPLACED.txt', 'flaksplash_layer adds %s, %s and particles/%s/*.pes (%d files); it replaces no file of the game or overlay.\n'
                    % (FX, MAP, PDIR, sum(len(fs) for fs in b['files'].values()))))
    for rel, text in written:
        p = os.path.join(out, rel)
        os.makedirs(os.path.dirname(p), exist_ok=True)
        open(p, 'w', encoding='latin1', newline='\r\n' if rel.endswith('.pes') else '\n').write(text)   # .pes with CRLF as the stock files
    print('flaksplash_layer: %d rows, %d particle files, %d flak classes, %d shell classes mapped -> %s' % (
        len(b['layout']), sum(len(fs) for fs in b['files'].values()), len(b['flak']), len(b['splash']), out))

# ---------------------------------------------------------------- table and cost estimate
def coverage(info, d, t_frac=0.5):
    """quad pixels of one effect at distance d (1080p, 50 deg vertical FOV), each particle kind at t_frac of its life, counts by layer caps"""
    ppm = 1080.0 / (2.0 * d * math.tan(math.radians(25.0)))
    born = {}
    for p in info['parts']: born[p['p'].get('Layer', '?')] = born.get(p['p'].get('Layer', '?'), 0.0) + emitted(info, p)
    px = 0.0
    for p in info['parts']:
        layer = p['p'].get('Layer', '?')
        n = emitted(info, p)
        cap = info['layers'].get(layer, n)
        if born.get(layer): n = min(n, cap * n / born[layer])
        sz = p['p'].get('Size')
        if sz: w = h = cat(ckeys(sz), t_frac * 100)
        else: w, h = cat(ckeys(p['p'].get('Width', '0 Const 0')), t_frac * 100), cat(ckeys(p['p'].get('Length', '0 Const 0')), t_frac * 100)
        px += n * (w * ppm) * (h * ppm)
    return px

def print_table(game, overlay, tsv=None):
    b = build(game, overlay)
    data, layout = b['data'], b['layout']
    lines = ['class\ttype\tname\tnavy\tcalibre_mm\tmass_kg\tships\tflak_near\tflak_far\tflak_life_s\tflak_size_m\tsplash_cal\tsplash_near\tsplash_far\tsplash_dye\tsplash_life_s\theight_m\tradius_m\tfoam\twhy / dye note']
    for r in b['table']:
        i = r['id']
        f, s = b['flak'].get(i), b['splash'].get(i)
        lines.append('\t'.join(str(x) for x in (
            i, r['type'], r['name'], r['nation'], '%.1f' % r['mm'] if r['mm'] else '', '%.1f' % r['kg'] if r['kg'] else '', r['used'],
            layout[f['Near']][0] if f else '', layout[f['Far']][0] if f else '', f['Life'] if f else '', f['SizeM'] if f else '',
            s['Cal'] if s else '', layout[s['Near']][0] if s else '', layout[s['Far']][0] if s else '', layout[s['Dye']][0] if s and s.get('Dye') else '',
            s['Life'] if s else '', s['HeightM'] if s else '', s['RadiusM'] if s else '', s['Foam'] if s else '',
            (r['why_flak'] or r['why_splash'] or (f and f['How']) or '') + ((' | dye: ' + r['dye_note']) if r['dye_note'] else ''))))
    lines.append('')
    lines.append('row\tname\tfiles\tsprites_peak\tlife_s\tlod_outer_m\tquad_px_1km\tquad_px_3km\tscreens_1km\tlook')
    cost = {}
    for n, (name, kind, spec) in sorted(layout.items()):
        infos = b['infos'][n]
        sp = sum(peak_sprites(i) for i in infos)
        c1 = sum(coverage(i, 1000.0) for i in infos)
        c3 = sum(coverage(i, 3000.0) for i in infos)
        cost[name] = (sp, c1, c3)
        look = spec[11] if kind == 'flak' else spec[7] if kind == 'flakfar' else SPLASH[spec if kind in ('splash', 'splashfar') else spec[0]][8]
        lines.append('%d\t%s\t%d\t%d\t%.1f\t%.0f\t%.0f\t%.0f\t%.3f\t%s' % (n, name, len(infos), sp, max(life_bound(i) for i in infos), max(i['lod'] for i in infos), c1, c3, c1 / 2073600.0, look))
    # worst salvo: 9 x 16 in columns (near X) + 96 lingering 5 in puffs, at engine distances (1 shown km = 500 engine m)
    lingering = [p for p in b['infos'][number_of('FlakUSN127')][0]['parts'] if p['p'].get('Layer') in ('Lbody', 'Lsmoke')]
    linfo = dict(b['infos'][number_of('FlakUSN127')][0], parts=lingering)
    sprites = 9 * cost['SplashX'][0] + 96 * sum(c for l, c in linfo['layers'].items() if l in ('Lbody', 'Lsmoke'))
    lines.append('')
    lines.append('ESTIMATE (not measured, quad area of every sprite at mid life, 1080p, 50 deg vertical FOV): worst salvo = 9 x SplashX + 96 lingering FlakUSN127 puffs')
    lines.append('sprites at the peak\t%d (9 x %d column + 96 x %d puff)' % (sprites, cost['SplashX'][0], sum(c for l, c in linfo['layers'].items() if l in ('Lbody', 'Lsmoke'))))
    lines.append('case\tcolumns_px\tpuffs_px\tscreens_overdraw\tGPU_ms_1650 (~8 Gpix/s blended)\tGPU_ms_3080 (~40 Gpix/s)')
    for label, dc, dp in (('columns 1000 m, puffs 1000 / 3000 m (engine)', 1000.0, (1000.0, 3000.0)), ('columns 500 m = 1 shown km, puffs 500 / 1500 m (3 shown km)', 500.0, (500.0, 1500.0)),
                          ('camera 250 m from the columns, puffs 500 / 1500 m', 250.0, (500.0, 1500.0))):
        c = 9 * sum(coverage(i, dc) for i in b['infos'][number_of('SplashX')])
        q = 48 * coverage(linfo, dp[0]) + 48 * coverage(linfo, dp[1])
        lines.append('%s\t%.0f\t%.0f\t%.2f\t%.2f\t%.2f' % (label, c, q, (c + q) / 2073600.0, (c + q) / 8e9 * 1000.0, (c + q) / 40e9 * 1000.0))
    text = '\n'.join(lines) + '\n'
    if tsv: open(tsv, 'w', encoding='utf-8', newline='\n').write(text)
    print(text)
    print('dye check: %d of %d shell classes have a Dye (rule: every ship class firing it has a documented dye; DYE_SHIPS):' % (
        sum(1 for e in b['splash'].values() if e.get('Dye')), len(b['splash'])))
    for pat, col, status, note in DYE_SHIPS: print('  %-48s %-7s %-10s %s' % (pat, col or '-', status, note))

def main():
    a = sys.argv[1:]
    if not a: print(__doc__); return 2
    if a[0] == 'stage': stage(a[1], a[2], a[3]); return 0
    if a[0] == 'table': print_table(a[1], a[2], a[3] if len(a) > 3 else None); return 0
    if a[0] == 'plants': return 0 if plants(a[1], a[2]) else 1
    if a[0] == 'check':
        b = build(a[1], a[2])
        bad = check(b)
        if len(a) > 3:                                                  # the staged files must be what the data gives now
            fx, mp, files = staged(a[3])
            mine = {f: t for fs in b['files'].values() for f, t in fs}
            bad += ['staged: %s differs from the build (stage again)' % x for x, same in ((FX, fx == b['fx']), (MAP, mp == map_lua(b['flak'], b['splash'])),
                    ('particles/' + PDIR, files == mine)) if not same]
            bad += check(b, fx_text=fx, map_text=mp, files=files)
        reasons = [r for r in b['table'] if r['type'] in ('Artillery', 'Flak') and r['id'] not in b['splash'] and r['id'] not in b['flak']]
        print('flaksplash_layer: %d rows, %d flak classes in FlakBursts, %d shell classes in Splashes, %d gun classes keep their stock effects (named reasons, table lists them)'
              % (len(b['layout']), len(b['flak']), len(b['splash']), len(reasons)))
        for x in bad: print('flaksplash_layer:', x)
        print('flaksplash_layer:', 'FAIL (%d)' % len(bad) if bad else 'OK')
        return 1 if bad else 0
    print(__doc__); return 2

if __name__ == '__main__':
    sys.exit(main())
