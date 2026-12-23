"""Burning oil on the sea and smoke columns of burning ships: the data of own/fx/fire_fx.h ([fire_fx] of bsp_ultra.ini).

  python -B tools/fx/fire/fire_layer.py stage OUT [--game DIR]   write the layer into OUT (an empty folder; nothing of the game is replaced)
  python -B tools/fx/fire/fire_layer.py check DIR [--game DIR]   check a staged layer against fire_fx.h, kept_effects.h and the game's textures
  python -B tools/fx/fire/fire_layer.py plants [--game DIR]      stage into a temporary folder, check it, then every planted fault must be caught

OUT gets (all new to the game; delete = undo):
  scripts/datatables/autoload/zz_fire_fx.lua   Effects[1120..1130] (fire_fx.h kLooks: name, life, sizes, alpha), one particle file each
  particles/firefx_*.pes                        written here from kLooks (no stock file copied): soft particles, game textures of atl_all
The C++ is the one source of the numbers: this script reads kLooks, kFlameRadius, Settings (near_m, cull_m) from fire_fx.h, so the fill guard
of the C++ counts the sizes the particles really have. Row layout (kFirstEffect 1120 .. kLastEffect 1130; 1131-1139 reserved, not in the C++ range):
  1120 FireColumnBase / 1121 FireColumnNear / 1122 FireColumnTop   near column puffs (2 sprites each, animated smoke, dark grey to grey)
  1123 FireColumnFar                                              one big sprite (impostor-like), LOD out to cull_m
  1124-1126 OilFilmS/M/L                                          floating film: dark brown film + a faint additive violet-green sheen
  1127-1129 OilFlamesS/M/L                                        patchy flames over kFlameRadius + low dark smoke (3 s of emission)
  1130 OilSmokeFar                                                one dark sprite above a burning patch seen from afar
Column puffs do not move with the game's wind (WindSensitivity 0): the C++ places every puff on the wind-bent line (fire_fx.h columnPuffs).
Looks (sources: photographs of burning ships and oil 1942-45: Lexington at Coral Sea, Yorktown at Midway, Arizona at Pearl Harbor; the
WoWS / Midway (2019) look of the proposal): fuel-oil smoke is black at the base, dark grey higher up, it widens and turns brownish-grey at the
top; burning bunker oil on water burns in patches with low orange flames and thick black smoke; the unburnt film is dark brown with a
rainbow sheen at its thin edge.
"""
import os
import re
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
HEADER = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'fx', 'fire_fx.h')
KEPT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'effects', 'kept_effects.h')
sys.path.insert(0, os.path.join(REPO, 'tools', 'checks'))
import kept_effects

AUTO = 'scripts/datatables/autoload'
LUA = AUTO + '/zz_fire_fx.lua'
FIRST, LAST = 1120, 1130
TEX_SMOKE, TEX_FILM, TEX_FIRE = 'p_animsmoke_0000.tga', 'p_smoke_small.tga', 'p_fireball_a0000.tga'
WANTED = 'own/fx/fire_fx.cpp [fire_fx] oil_fire / smoke_column, number %d (layer tools/fx/fire/fire_layer.py)'


# ---------------------------------------------------------------- the contract read from fire_fx.h
def header(text=None):
    t = text if text is not None else open(HEADER, encoding='utf-8').read()
    rows = dict((m[0], int(m[1])) for m in re.findall(r'\b(k\w+) = (\d{4})\b', t.split('enum Row')[1].split('};')[0]))
    looks = []
    for m in re.finditer(r'\{(k\w+), "(\w+)", ([\d.]+)f, ([\d.]+)f, ([\d.]+)f, ([\d.]+)f, (true|false)\}', t):
        looks.append({'row': rows[m[1]], 'name': m[2], 'life': float(m[3]), 'size0': float(m[4]), 'size1': float(m[5]), 'alpha': float(m[6]), 'flat': m[7] == 'true'})
    radius = [float(x) for x in re.search(r'kFlameRadius\[3\] = \{([^}]*)\}', t)[1].replace('f', '').split(',')]
    near = float(re.search(r'float nearM = ([\d.]+)f', t)[1]); cull = float(re.search(r'float cullM = ([\d.]+)f', t)[1])
    first, last = (int(x) for x in re.search(r'kFirstEffect = (\d+), kLastEffect = (\d+)', t).groups())
    return {'looks': looks, 'radius': radius, 'near': near, 'cull': cull, 'first': first, 'last': last}


# ---------------------------------------------------------------- .pes text
def system(name_lod_in, lod_out, size):
    return ('ParticleSystem System0\n{\n'
            '\tParam MaxEmitters 0.0000 Const 1.0000\n\tParam FrameRate 0.0000 Const 30.0000\n\tParam LocalSpace 0\n\tParam UnderWater 0\n'
            '\tParam PerPixelNormal 0\n\tParam SoftParticle 1\n\tParam HasReflection 0\n'
            '\tParam LODInnerDistance 0.0000 Const %.4f\n\tParam LODOuterDistance 0.0000 Const %.4f\n\tParam ExtraRadius 0.0000 Const 0.0000\n'
            '\tParam ColorBurn 0.0000 Const 60.0000\n'
            '\tParam Ambient:R 0.0000 Const 128.0000\n\tParam Ambient:G 0.0000 Const 128.0000\n\tParam Ambient:B 0.0000 Const 128.0000\n'
            '\tParam Diffuse:R 0.0000 Const 128.0000\n\tParam Diffuse:G 0.0000 Const 128.0000\n\tParam Diffuse:B 0.0000 Const 128.0000\n'
            '\tParam DiffuseAngle 0.0000 Const 45.0000\n'
            '\tParam Background:R 0.0000 Const 50.0000\n\tParam Background:G 0.0000 Const 84.0000\n\tParam Background:B 0.0000 Const 91.0000\n'
            '\tParam FogDensity 0.0000 Const 0.0000\n\tParam MaxParticleSize %.4f\n') % (name_lod_in, lod_out, size)


def layer(name, most, lod_out):
    return ('\tLayer %s\n\t{\n\t\tParam MaxParticles 0.0000 Const %.4f\n\t\tParam Sort 0\n\t\tParam RenderPriority 0.0000 Const 10.0000\n'
            '\t\tParam LODFadeIn 0.0000 Const 0.0000\n\t\tParam LODFadeInWidth 0.0000 Const 0.0000\n'
            '\t\tParam LODFadeOut 0.0000 Const %.4f\n\t\tParam LODFadeOutWidth 0.0000 Const %.4f\n\t}\n') % (name, most, lod_out, max(200.0, 0.1 * lod_out))


def emitter(kind, radius, life, rate):
    shape = ('\t\tParam InnerRadius 0.0000 Const 0.0000\n\t\tParam OuterRadius 0.0000 Const %.4f\n' % radius if kind == 'SphereEmitter' else
             '\t\tParam Radius 0.0000 Const %.4f\n\t\tParam RadiusSpeed 0.0000 Const 1.0000\n\t\tParam RadiusAngle 0.0000 Const 0.0000\n' % radius)
    return ('\tEmitter Emitter0 %s\n\t{\n\t\tParam EmittedSpeed 0.0000 Const 1.0000\n%s'
            '\t\tParam Looping 0\n\t\tParam FollowDirection 0\n\t\tParam Stops 1\n\t\tParam BornRatio 0.0000 Const 1.0000\n'
            '\t\tParam Lifetime 0.0000 Const %.4f\n\t\tParam PartEmissionType PerSec\n\t\tParam ParticleEmission 0.0000 Const %.4f\n'
            '\t\tParam EmitEmissionType PerSec\n\t\tParam EmitterEmission 0.0000 Const 0.0000\n'
            '\t\tParam Speed 0.0000 Const 0.0000\n\t\tParam VerticalSpeed 0.0000 Const 0.0000\n\t\tParam InheritedSpeed 0.0000 Const 0.0000\n'
            '\t\tParam WindSensitivity 0.0000 Const 0.0000\n') % (kind, shape, life, rate)


def particle(name, kind, layer_name, shader, texture, life, size0, size1, alpha, colour, vertical=0.0, wind=0.0, anim=False, speed=0.0):
    a = ('\t\tParticle %s %s\n\t\t{\n'
         '\t\t\tParam Size 15.0000 Linear 2 0.0000 %.4f 100.0000 %.4f\n'
         '\t\t\tParam InitialRotation 100.0000 Const 180.0000\n\t\t\tParam RotationSpeed 50.0000 Const %.4f\n\t\t\tParam RandomRotationDirection 1\n'
         '\t\t\tParam EmitLight 0\n\t\t\tParam Distort 0\n\t\t\tParam Layer %s\n\t\t\tParam Shader %s\n\t\t\tParam Texture %s\n') % (
        name, kind, size0, size1, 0.15 if kind == 'FloatingParticle' else 0.4, layer_name, shader, texture)
    if anim: a += ('\t\t\tParam AnimOnOff 1\n\t\t\tParam AnimStartFrame 0.0000 Const 0.0000\n\t\t\tParam AnimEndFrame 0.0000 Const 23.0000\n'
                   '\t\t\tParam AnimPlaySpeed 10.0000 Const %.4f\n\t\t\tParam AnimRndStartFrame 1\n\t\t\tParam AnimRandomPlay 0\n\t\t\tParam AnimLoop 1\n'
                   '\t\t\tParam AnimFade 1\n') % (24.0 / max(life, 1.0) * 1.5)
    else: a += ('\t\t\tParam AnimOnOff 0\n\t\t\tParam AnimStartFrame 0.0000 Const 0.0000\n\t\t\tParam AnimEndFrame 0.0000 Const 0.0000\n'
                '\t\t\tParam AnimPlaySpeed 0.0000 Const 0.0000\n\t\t\tParam AnimRndStartFrame 0\n\t\t\tParam AnimRandomPlay 0\n\t\t\tParam AnimLoop 0\n\t\t\tParam AnimFade 0\n')
    a += ('\t\t\tParam Stops 0\n\t\t\tParam BornRatio 0.0000 Const 1.0000\n'
          '\t\t\tParam Lifetime 10.0000 Const %.4f\n\t\t\tParam TerminateAfter 0.0000 Const %.4f\n'
          '\t\t\tParam WindSensitivity 0.0000 Const %.4f\n\t\t\tParam Speed 30.0000 Const %.4f\n\t\t\tParam VerticalSpeed 30.0000 Const %.4f\n'
          '\t\t\tParam InheritedSpeed 0.0000 Const 0.0000\n'
          '\t\t\tParam Alpha 0.0000 Linear 4 0.0000 0.0000 20.0000 %.4f 70.0000 %.4f 100.0000 0.0000\n'
          '\t\t\tParam Color_R 0.0000 Const %.4f\n\t\t\tParam Color_G 0.0000 Const %.4f\n\t\t\tParam Color_B 0.0000 Const %.4f\n\t\t}\n') % (
        life / 1.1, life * 1.5, wind, speed, vertical, alpha, 0.8 * alpha, colour[0], colour[1], colour[2])
    return a


def pes_of(look, radius, near, cull):
    """the .pes text of one row; the life of the longest particle = look life (Lifetime is const x (1 +- 10 %) -> life / 1.1 x 1.1)"""
    n, life, s0, s1, al = look['name'], look['life'], look['size0'], look['size1'], look['alpha']
    far = n in ('FireColumnFar', 'OilSmokeFar')
    lod = cull + 2000.0 if far else max(near * 1.5, 4000.0)
    if n.startswith('FireColumn'):
        grey = {'FireColumnBase': (0.10, 0.09, 0.08), 'FireColumnNear': (0.17, 0.16, 0.15), 'FireColumnTop': (0.30, 0.28, 0.26), 'FireColumnFar': (0.24, 0.23, 0.22)}[n]
        count = 1 if far else 2
        body = layer('L_smoke', 4, lod) + emitter('SphereEmitter', 0.15 * s0, 0.1, count / 0.1)
        body += particle('smoke', 'SpriteParticle', 'L_smoke', 'Alpha', TEX_SMOKE, life, s0, s1, al, grey, vertical=1.5, anim=True, speed=1.0)
    elif n == 'OilSmokeFar':
        body = layer('L_smoke', 2, lod) + emitter('SphereEmitter', 10.0, 0.1, 10.0)
        body += particle('smoke', 'SpriteParticle', 'L_smoke', 'Alpha', TEX_SMOKE, life, s0, s1, al, (0.12, 0.11, 0.10), vertical=3.0, anim=True)
    elif n.startswith('OilFilm'):
        body = layer('L_oil', 6, lod) + emitter('SmartAreaEmitter', 0.3 * s0, 0.1, 30.0)
        body += particle('oil', 'FloatingParticle', 'L_oil', 'Alpha', TEX_FILM, life, s0, s1, al, (0.07, 0.055, 0.04))
        body += particle('sheen', 'FloatingParticle', 'L_oil', 'Additive', TEX_FILM, life, 0.8 * s0, 0.9 * s1, 0.22, (0.10, 0.07, 0.14))
    else:                                                                          # OilFlames S / M / L
        k = {'OilFlamesS': 0, 'OilFlamesM': 1, 'OilFlamesL': 2}[n]
        r = radius[k]; rate = (4.0, 7.0, 10.0)[k]
        body = layer('L_fire', 40 + 30 * k, lod) + emitter('SmartAreaEmitter', r, 3.0, rate)
        body += particle('flame', 'SpriteParticle', 'L_fire', 'Additive', TEX_FIRE, 2.5, 0.35 * s0 + 2.0, 0.45 * s1, al, (1.0, 0.62, 0.30), vertical=3.0, wind=1.0)
        body += particle('smoke', 'SpriteParticle', 'L_fire', 'Alpha', TEX_SMOKE, life, s0, s1, 0.6, (0.09, 0.085, 0.08), vertical=4.0, wind=2.0, anim=True)
    return system(lod, lod + 500.0, s1 * 1.2) + body + '}\n'


def file_of(name):
    return 'firefx_' + re.sub(r'(?<!^)(?=[A-Z])', '_', name).lower() + '.pes'


def lua_of(looks):
    out = ['-- zz_fire_fx.lua: Effects of [fire_fx] (own/fx/fire_fx.h, started by own/fx/fire_fx.cpp; kept for every mission by own/effects/kept_effects.h).',
           '-- Written by tools/fx/fire/fire_layer.py from fire_fx.h kLooks: do not edit by hand. Loaded after effects.lua (which starts with Effects = {}).',
           'Effects = Effects or {}', '']
    for l in looks:
        out += ['Effects[%d] =' % l['row'], '{', '\t[1] =', '\t{', '\t\t["Autostart"] = true,', '\t\t["Particle"] = "%s",' % file_of(l['name']),
                '\t\t["Type"] = "Particle",', '\t},', '\t["Comment"] = "fire_fx %s: %.0f s, %.0f -> %.0f m (own/fx/fire_fx.cpp)",' % (l['name'], l['life'], l['size0'], l['size1']),
                '\t["Name"] = "%s",' % l['name'], '\t["Type"] = "Particle",', '}']
    return '\n'.join(out) + '\n'


def stage(out, h=None):
    h = h or header()
    if os.path.exists(out) and os.listdir(out): sys.exit('fire_layer: %s is not empty: nothing staged' % out)
    os.makedirs(os.path.join(out, AUTO), exist_ok=True); os.makedirs(os.path.join(out, 'particles'), exist_ok=True)
    open(os.path.join(out, LUA), 'w', newline='\n').write(lua_of(h['looks']))
    for l in h['looks']:
        open(os.path.join(out, 'particles', file_of(l['name'])), 'w', newline='\n').write(pes_of(l, h['radius'], h['near'], h['cull']))
    return 1 + len(h['looks'])


# ---------------------------------------------------------------- the check
def game_of(argv):
    given = argv[argv.index('--game') + 1] if '--game' in argv else None
    return kept_effects.game_dir(given)


def pes_numbers(text):
    """the largest particle's size at birth and at the end, the longest particle life (x 1.1, the random share), SoftParticle, LOD, wind of particles"""
    sizes = re.findall(r'Param Size [\d.]+ Linear 2 0\.0000 ([\d.]+) 100\.0000 ([\d.]+)', text)
    lives = [float(r) * (1 + float(p) / 100.0) for p, r in re.findall(r'\t\t\tParam Lifetime ([\d.]+) Const ([\d.]+)', text)]
    winds = [float(x) for x in re.findall(r'\t\t\tParam WindSensitivity [\d.]+ Const ([\d.]+)', text)]
    lod = [float(x) for x in re.findall(r'Param LODFadeOut [\d.]+ Const ([\d.]+)', text)]
    big = max(sizes, key=lambda s: float(s[1])) if sizes else None              # the largest particle: what the fill guard of the C++ counts
    return {'size0': float(big[0]) if big else None, 'size1': float(big[1]) if big else None, 'life': max(lives) if lives else 0.0,
            'soft': 'Param SoftParticle 1' in text, 'winds': winds, 'lod': min(lod) if lod else 0.0,
            'textures': re.findall(r'Param Texture (\S+)', text)}


def atlas_names(game):
    p = os.path.join(game, 'particles', 'textures', 'atl_all.ats') if game else None
    if not p or not os.path.isfile(p): return None
    return {m.lower() for m in re.findall(r'TextureItem particles/textures/(\S+)', open(p, encoding='latin-1').read())}


def faults(d, h, kept_text, game):
    bad = []
    lua_p = os.path.join(d, LUA)
    lua = kept_effects.lua_code(open(lua_p, encoding='latin-1').read()) if os.path.isfile(lua_p) else ''
    if not lua: bad.append('L1 %s missing' % LUA)
    if not (h['first'] == FIRST and h['last'] == LAST): bad.append('L4 fire_fx.h range %d-%d, want %d-%d' % (h['first'], h['last'], FIRST, LAST))
    m = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept_text)
    if not m or not (int(m[1]) <= FIRST and int(m[2]) >= LAST): bad.append('L4 kept_effects.h feature range does not hold %d-%d' % (FIRST, LAST))
    atlas = atlas_names(game)
    for l in h['looks']:
        if not FIRST <= l['row'] <= LAST: bad.append('L4 %s row %d outside %d-%d' % (l['name'], l['row'], FIRST, LAST))
        if '{"%s", "%s"}' % (l['name'], WANTED % l['row']) not in kept_text: bad.append('L4 %s (%d) not kept in kept_effects.h' % (l['name'], l['row']))
        block = re.search(r'(?ms)^Effects\[%d\]\s*=\s*\{(.*?)^\}' % l['row'], lua)
        if not block: bad.append('L1 Effects[%d] %s not defined' % (l['row'], l['name'])); continue
        name = re.search(r'\["Name"\]\s*=\s*"([^"]+)"', block[1]); part = re.search(r'\["Particle"\]\s*=\s*"([^"]+)"', block[1])
        if not name or name[1] != l['name']: bad.append('L1 Effects[%d] is named %s, want %s' % (l['row'], name and name[1], l['name']))
        if not part: bad.append('L1 Effects[%d] has no particle file' % l['row']); continue
        pp = os.path.join(d, 'particles', part[1])
        if not os.path.isfile(pp): bad.append('L1 Effects[%d]: particles/%s missing' % (l['row'], part[1])); continue
        n = pes_numbers(open(pp, encoding='latin-1').read())
        if n['size0'] != l['size0'] or n['size1'] != l['size1']: bad.append('L2 %s sizes %s -> %s, fire_fx.h %s -> %s' % (l['name'], n['size0'], n['size1'], l['size0'], l['size1']))
        if abs(n['life'] - l['life']) > 0.05: bad.append('L2 %s lives %.2f s, fire_fx.h %.2f s (the fill guard counts the wrong life)' % (l['name'], n['life'], l['life']))
        if not n['soft']: bad.append('L3 %s is not a soft particle' % l['name'])
        if l['name'].startswith('FireColumn') and any(w != 0.0 for w in n['winds']): bad.append('L3 %s moves with the game wind: the C++ bends the column' % l['name'])
        want = h['cull'] if l['name'] in ('FireColumnFar', 'OilSmokeFar') else h['near']
        if n['lod'] < want: bad.append('L3 %s fades out at %.0f m, the C++ starts it out to %.0f m' % (l['name'], n['lod'], want))
        for t in n['textures']:
            if atlas is not None and t.lower() not in atlas: bad.append('L5 %s texture %s is not in atl_all.ats' % (l['name'], t))
    if game:                                                                       # kept_effects on the game seen through the layer, only our rows
        tmp = tempfile.mkdtemp(prefix='fire_fx_')
        try:
            shutil.copyfile(os.path.join(game, 'gamemode.lua'), os.path.join(tmp, 'gamemode.lua'))
            a = os.path.join(tmp, AUTO); os.makedirs(a)
            for root in (game, d):
                q = os.path.join(root, AUTO)
                for f in (os.listdir(q) if os.path.isdir(q) else []):
                    if f.lower().endswith('.lua'): shutil.copyfile(os.path.join(q, f), os.path.join(a, f))
            k = kept_effects.load(game)
            k['defs'] = kept_effects.definitions(tmp.replace('\\', '/'))
            k['have'] = set(k['have']) | {'particles/' + f.lower() for f in os.listdir(os.path.join(d, 'particles'))} if os.path.isdir(os.path.join(d, 'particles')) else set(k['have'])
            names = {l['name'].lower() for l in h['looks']}
            ours = [b for b in kept_effects.judge(k)[0] if any(x in b.lower() for x in names) or any(str(l['row']) in b for l in h['looks'])]
            bad += ['L6 kept_effects: ' + b for b in ours]
        finally: shutil.rmtree(tmp, ignore_errors=True)
    return bad


def check(d, game, h=None, kept_text=None, quiet=False):
    h = h or header()
    bad = faults(d, h, kept_text if kept_text is not None else open(KEPT, encoding='utf-8').read(), game)
    if not quiet:
        for b in bad: print('fire_layer:', b)
        print('fire_layer: %d rows (%d-%d), files, sizes / lives = fire_fx.h, soft, column bend by the C++, LOD, textures%s: %s' % (
            len(h['looks']), FIRST, FIRST + len(h['looks']) - 1, ', kept_effects on the game' if game else ' (no game data: kept_effects not run)',
            'FAIL (%d)' % len(bad) if bad else 'PASS'))
    return bad


def plants(game):
    h = header(); kept = open(KEPT, encoding='utf-8').read()
    tmp = tempfile.mkdtemp(prefix='fire_layer_')
    try:
        stage(os.path.join(tmp, 'base'), h)
        if check(os.path.join(tmp, 'base'), game, h, kept): return 1
        def edit(rel, fn):
            d = os.path.join(tmp, 'plant'); shutil.rmtree(d, ignore_errors=True); shutil.copytree(os.path.join(tmp, 'base'), d)
            p = os.path.join(d, rel); open(p, 'w', newline='\n').write(fn(open(p, encoding='latin-1').read())); return d
        cases = {
            'row not defined': lambda: check(edit(LUA, lambda t: t.replace('Effects[1125] =', 'Effects[1135] =')), game, h, kept, True),
            'pes missing': lambda: (lambda d: (os.remove(os.path.join(d, 'particles', file_of('OilFlamesM'))), check(d, game, h, kept, True))[1])(edit(LUA, lambda t: t)),
            'size drift': lambda: check(edit('particles/' + file_of('FireColumnTop'), lambda t: re.sub(r'(Param Size [\d.]+ Linear 2 0\.0000 [\d.]+ 100\.0000 )[\d.]+', r'\g<1>999.0000', t, 1)), game, h, kept, True),
            'life drift': lambda: check(edit('particles/' + file_of('FireColumnNear'), lambda t: re.sub(r'(\t\t\tParam Lifetime 10\.0000 Const )[\d.]+', r'\g<1>30.0000', t, 1)), game, h, kept, True),
            'column in game wind': lambda: check(edit('particles/' + file_of('FireColumnFar'), lambda t: t.replace('\t\t\tParam WindSensitivity 0.0000 Const 0.0000', '\t\t\tParam WindSensitivity 0.0000 Const 2.0000', 1)), game, h, kept, True),
            'far LOD short': lambda: check(edit('particles/' + file_of('FireColumnFar'), lambda t: re.sub(r'(Param LODFadeOut 0\.0000 Const )[\d.]+', r'\g<1>3000.0000', t)), game, h, kept, True),
            'not soft': lambda: check(edit('particles/' + file_of('OilFilmL'), lambda t: t.replace('Param SoftParticle 1', 'Param SoftParticle 0')), game, h, kept, True),
            'not kept': lambda: check(os.path.join(tmp, 'base'), game, h, kept.replace('{"OilSmokeFar", ', '{"OilSmokeFarX", '), True),
        }
        if atlas_names(game) is not None:
            cases['texture unknown'] = lambda: check(edit('particles/' + file_of('OilFlamesS'), lambda t: t.replace(TEX_FIRE, 'p_no_such_fire.tga', 1)), game, h, kept, True)
        missed = []
        for name, f in cases.items():
            caught = bool(f())
            print('fire_layer: plant %-20s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT')); missed += [] if caught else [name]
        if missed: print('fire_layer: FAIL plants not caught:', ', '.join(missed)); return 1
        print('fire_layer: %d plants caught' % len(cases)); return 0
    finally: shutil.rmtree(tmp, ignore_errors=True)


def main():
    a = [x for i, x in enumerate(sys.argv[1:]) if not x.startswith('--') and (i == 0 or sys.argv[i] != '--game')]
    game = game_of(sys.argv)
    if a[:1] == ['stage'] and len(a) == 2:
        n = stage(a[1]); print('fire_layer: staged %d new files into %s' % (n, a[1])); return 0
    if a[:1] == ['check'] and len(a) == 2: return 1 if check(a[1], game) else 0
    if a[:1] == ['plants']: return plants(game)
    sys.exit(__doc__)


if __name__ == '__main__':
    sys.exit(main())
