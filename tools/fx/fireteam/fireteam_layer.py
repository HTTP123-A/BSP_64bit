"""Fire-team hoses and spray: the data of own/ships/fire_team.h ([crew] fire_teams, game side own/ships/deck_crew.cpp).

  python -B tools/fx/fireteam/fireteam_layer.py stage OUT [--game DIR]   write the layer into OUT (an empty folder; nothing of the game is replaced)
  python -B tools/fx/fireteam/fireteam_layer.py check DIR [--game DIR]   check a staged layer against fire_team.h, kept_effects.h and the game's textures
  python -B tools/fx/fireteam/fireteam_layer.py plants [--game DIR]      stage into a temporary folder, check it, then every planted fault must be caught

OUT gets (all new to the game; delete = undo):
  scripts/datatables/autoload/zz_fire_team.lua   Effects[1170] FireHoseSegment, Effects[1172] FireHoseStream, Effects[1173] FireHoseSplash
                                                  (fire_team.h kHoseRow / kStreamRow / kSplashRow)
  particles/fireteam_hose_segment.pes             one 2 m strip of hose, 70 mm wide (kSegmentM, kHoseWidthM), dark canvas, on the ship (LocalSpace)
  particles/fireteam_hose_stream.pes              one straight 3 m piece (kStreamM) of the nozzle's stream; the C++ lays a chain of them along the arc
  particles/fireteam_hose_splash.pes              drops and a light mist where the stream lands
All are LOOPING effects on the ship's model node (startOnNode, as a gun's steady fire): they play until the C++ stops them (867B10 stops the
parts: the hose strip, made anew every 0.67 s for 1.2 s, is gone 1.2 s after the stop: the hose "is taken in"). The effect frame's UP
row (fire_team.h kConeAxis) is the strip's / jet's direction: a cone blows along its frame's y (own/effects/particle_births.cpp startFromCone), and
the strip follows the direction of its speed. Three things the first version (never flown) had wrong, found by reading the particle code (24.12):
it laid the strips along the front row (the hose and the jet would have stood straight down into the deck); an axial particle with
AxialScaleType Bottom is drawn 2 x Length long and 2 x Width wide (particle_draw.cpp extentOf, shaderfx particleaxialsprite), so a strip was 4 m;
VerticalSpeed acts along the effect's own y in LocalSpace, i.e. along the jet, so the jet never fell. Now the arc is geometry: straight pieces.
Looks (sources: USN damage-control photographs 1942-45 - Franklin, Bunker Hill, Birmingham alongside Princeton, Santa Fe at Franklin, Fletcher-
class destroyers fighting kamikaze fires off Okinawa): 1.5 / 2.5 in canvas hoses, dark grey-brown when wet, lying slack along the weather deck;
the all-purpose nozzle gives a straight stream (a narrow white jet that breaks into drops at its end) or a fog (a wide white cone, mist).
"""
import os
import re
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__))
REPO = os.path.dirname(os.path.dirname(os.path.dirname(HERE)))
HEADER = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships', 'fire_team.h')
KEPT = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'effects', 'kept_effects.h')
sys.path.insert(0, os.path.join(REPO, 'tools', 'checks'))
import kept_effects  # noqa: E402

AUTO = 'scripts/datatables/autoload'
LUA = AUTO + '/zz_fire_team.lua'
TEX_HOSE, TEX_JET, TEX_DROPS, TEX_MIST = 'p_fireball_a0021.tga', 'p_water_0008.tga', 'p_water_0000.tga', 'p_animsmoke_0000.tga'
WANTED = 'own/ships/deck_crew.cpp [crew] fire_teams, number %d (layer tools/fx/fireteam/fireteam_layer.py)'
FILES = {'FireHoseSegment': 'fireteam_hose_segment.pes', 'FireHoseStream': 'fireteam_hose_stream.pes', 'FireHoseSplash': 'fireteam_hose_splash.pes'}
BIRTHS = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'effects', 'particle_births.cpp')
DRAW = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'effects', 'particle_draw.cpp')
LOD_M = 700.0                                                                      # past fire_cull_m (600): the C++ stops them there


def header(text=None):
    t = text if text is not None else open(HEADER, encoding='utf-8').read()
    g = lambda pat: re.search(pat, t)[1]
    return {'hose': int(g(r'kHoseRow = (\d+)')), 'stream': int(g(r'kStreamRow = (\d+)')), 'splash': int(g(r'kSplashRow = (\d+)')), 'axis': int(g(r'kConeAxis = (\d)')), 'piece': float(g(r'kStreamM = ([\d.]+)f')), 'first': int(g(r'kRowFirst = (\d+)')),
            'last': int(g(r'kRowLast = (\d+)')), 'seg': float(g(r'kSegmentM = ([\d.]+)f')), 'width': float(g(r'kHoseWidthM = ([\d.]+)f'))}


def system(soft):
    return ('ParticleSystem System0\n{\n'
            '\tParam MaxEmitters 0.0000 Const 3.0000\n\tParam FrameRate 0.0000 Const 30.0000\n\tParam LocalSpace 1\n\tParam UnderWater 0\n'
            '\tParam PerPixelNormal 0\n\tParam SoftParticle %d\n\tParam HasReflection 0\n'
            '\tParam LODInnerDistance 0.0000 Const %.4f\n\tParam LODOuterDistance 0.0000 Const %.4f\n\tParam ExtraRadius 0.0000 Const 0.0000\n'
            '\tParam ColorBurn 0.0000 Const 60.0000\n'
            '\tParam Ambient:R 0.0000 Const 128.0000\n\tParam Ambient:G 0.0000 Const 128.0000\n\tParam Ambient:B 0.0000 Const 128.0000\n'
            '\tParam Diffuse:R 0.0000 Const 128.0000\n\tParam Diffuse:G 0.0000 Const 128.0000\n\tParam Diffuse:B 0.0000 Const 128.0000\n'
            '\tParam DiffuseAngle 0.0000 Const 45.0000\n'
            '\tParam Background:R 0.0000 Const 128.0000\n\tParam Background:G 0.0000 Const 128.0000\n\tParam Background:B 0.0000 Const 128.0000\n'
            '\tParam FogDensity 0.0000 Const 0.0000\n\tParam MaxParticleSize 6.0000\n') % (soft, LOD_M, LOD_M + 100.0)


def layer(name, most):
    return ('\tLayer %s\n\t{\n\t\tParam MaxParticles 0.0000 Const %.4f\n\t\tParam Sort 0\n\t\tParam RenderPriority 0.0000 Const 10.0000\n'
            '\t\tParam LODFadeIn 0.0000 Const 0.0000\n\t\tParam LODFadeInWidth 0.0000 Const 0.0000\n'
            '\t\tParam LODFadeOut 0.0000 Const %.4f\n\t\tParam LODFadeOutWidth 0.0000 Const 100.0000\n\t}\n') % (name, most, LOD_M - 100.0)


def cone(name, angle, rate):
    return ('\tEmitter %s ConeEmitter\n\t{\n\t\tParam InnerEmitSpeed 0.0000 Const 1.0000\n\t\tParam OuterEmitSpeed 0.0000 Const 1.0000\n'
            '\t\tParam MaxAngle 0.0000 Const %.4f\n\t\tParam InnerDistance 0.0000 Const 0.0000\n\t\tParam OuterDistance 0.0000 Const 0.0000\n'
            '\t\tParam Looping 1\n\t\tParam FollowDirection 1\n\t\tParam Stops 1\n\t\tParam BornRatio 0.0000 Const 1.0000\n'
            '\t\tParam Lifetime 0.0000 Const 1.0000\n\t\tParam PartEmissionType PerSec\n\t\tParam ParticleEmission 0.0000 Const %.4f\n'
            '\t\tParam EmitEmissionType PerSec\n\t\tParam EmitterEmission 0.0000 Const 0.0000\n'
            '\t\tParam Speed 0.0000 Const 0.0000\n\t\tParam VerticalSpeed 0.0000 Const 0.0000\n\t\tParam InheritedSpeed 0.0000 Const 0.0000\n'
            '\t\tParam WindSensitivity 0.0000 Const 0.0000\n') % (name, angle, rate)


def anim_off():
    return ('\t\t\tParam AnimOnOff 0\n\t\t\tParam AnimStartFrame 0.0000 Const 0.0000\n\t\t\tParam AnimEndFrame 0.0000 Const 0.0000\n'
            '\t\t\tParam AnimPlaySpeed 0.0000 Const 0.0000\n\t\t\tParam AnimRndStartFrame 0\n\t\t\tParam AnimRandomPlay 0\n\t\t\tParam AnimLoop 0\n\t\t\tParam AnimFade 0\n')


def axial(name, layer_name, shader, texture, length, width0, width1, life, speed, fall, alpha, fade_in, colour):
    return ('\t\tParticle %s AxialParticle\n\t\t{\n\t\t\tParam FollowDirection 1\n\t\t\tParam AxialScaleType Bottom\n'
            '\t\t\tParam AngleElevation 0.0000 Const 0.0000\n\t\t\tParam AngleHeading 0.0000 Const 0.0000\n'
            '\t\t\tParam Length 0.0000 Const %.4f\n\t\t\tParam Width 0.0000 Linear 2 0.0000 %.4f 100.0000 %.4f\n'
            '\t\t\tParam Layer %s\n\t\t\tParam Shader %s\n\t\t\tParam Texture %s\n') % (name, length, width0, width1, layer_name, shader, texture) + anim_off() + (
            '\t\t\tParam Stops 0\n\t\t\tParam BornRatio 0.0000 Const 1.0000\n\t\t\tParam Lifetime 0.0000 Const %.4f\n\t\t\tParam TerminateAfter 0.0000 Const 100.0000\n'
            '\t\t\tParam WindSensitivity 0.0000 Const 0.0000\n\t\t\tParam Speed 0.0000 Const %.4f\n'
            '\t\t\tParam VerticalSpeed 0.0000 Linear 2 0.0000 0.0000 100.0000 %.4f\n\t\t\tParam InheritedSpeed 0.0000 Const 0.0000\n'
            '\t\t\tParam Alpha 0.0000 Linear 4 0.0000 0.0000 %.4f %.4f %.4f %.4f 100.0000 0.0000\n'
            '\t\t\tParam Color_R 0.0000 Const %.4f\n\t\t\tParam Color_G 0.0000 Const %.4f\n\t\t\tParam Color_B 0.0000 Const %.4f\n\t\t}\n') % (
            life, speed, fall, fade_in, alpha, 100.0 - fade_in, alpha, colour[0], colour[1], colour[2])


def sprite(name, layer_name, shader, texture, size0, size1, life, speed, fall, alpha, colour, anim=False):
    a = ('\t\tParticle %s SpriteParticle\n\t\t{\n\t\t\tParam Size 15.0000 Linear 2 0.0000 %.4f 100.0000 %.4f\n'
         '\t\t\tParam InitialRotation 100.0000 Const 180.0000\n\t\t\tParam RotationSpeed 50.0000 Const 0.5000\n\t\t\tParam RandomRotationDirection 1\n'
         '\t\t\tParam EmitLight 0\n\t\t\tParam Distort 0\n\t\t\tParam Layer %s\n\t\t\tParam Shader %s\n\t\t\tParam Texture %s\n') % (
        name, size0, size1, layer_name, shader, texture)
    a += ('\t\t\tParam AnimOnOff 1\n\t\t\tParam AnimStartFrame 0.0000 Const 0.0000\n\t\t\tParam AnimEndFrame 0.0000 Const 23.0000\n'
          '\t\t\tParam AnimPlaySpeed 10.0000 Const 12.0000\n\t\t\tParam AnimRndStartFrame 1\n\t\t\tParam AnimRandomPlay 0\n\t\t\tParam AnimLoop 1\n'
          '\t\t\tParam AnimFade 1\n') if anim else anim_off()
    a += ('\t\t\tParam Stops 0\n\t\t\tParam BornRatio 0.0000 Const 1.0000\n\t\t\tParam Lifetime 10.0000 Const %.4f\n\t\t\tParam TerminateAfter 0.0000 Const 100.0000\n'
          '\t\t\tParam WindSensitivity 0.0000 Const 0.5000\n\t\t\tParam Speed 20.0000 Const %.4f\n'
          '\t\t\tParam VerticalSpeed 0.0000 Linear 2 0.0000 0.0000 100.0000 %.4f\n\t\t\tParam InheritedSpeed 0.0000 Const 0.0000\n'
          '\t\t\tParam Alpha 0.0000 Linear 3 0.0000 %.4f 30.0000 %.4f 100.0000 0.0000\n'
          '\t\t\tParam Color_R 0.0000 Const %.4f\n\t\t\tParam Color_G 0.0000 Const %.4f\n\t\t\tParam Color_B 0.0000 Const %.4f\n\t\t}\n') % (
        life, speed, fall, alpha, alpha, colour[0], colour[1], colour[2])
    return a


def rows_of(h): return ((h['hose'], 'FireHoseSegment', '%.1f m hose strip, %.0f mm' % (h['seg'], h['width'] * 1000)),
                        (h['stream'], 'FireHoseStream', '%.1f m piece of the stream' % h['piece']), (h['splash'], 'FireHoseSplash', 'drops and mist where the stream lands'))


def drawn():
    "how much longer than its Length an axial particle (Bottom) is drawn, and the frame row a cone blows along: from the game's own particle code"
    d = re.search(r'case AxialKind::kBottom: return \{([\d.]+)f \* along, 0\.0f, across, -across\};', open(DRAW, encoding='utf-8').read())
    c = re.search(r'Vec3\* startFromCone\(.*?turned\(\*from, \{([^{}]*)\}\)', open(BIRTHS, encoding='utf-8').read(), re.S)
    way = [w.strip() for w in c[1].split(', ')] if c else []
    return float(d[1]) if d else None, way.index('std::cos(away)') if 'std::cos(away)' in way else None


HOSE_RGB = (0.80, 0.74, 0.62)                                                      # x the tile's own 0.70 0.68 0.63: undyed canvas, seen on a dark deck and on a light one


def hose_pes(h):
    """one strip: a new one every 0.67 s lives 1.2 s (two overlap, both opaque but for 0.1 s at each end): the hose never blinks"""
    body = layer('L_hose', 4) + cone('E_hose', 0.0, 1.5)
    body += axial('hose', 'L_hose', 'Alpha', TEX_HOSE, h['seg'] / 2, h['width'] / 2, h['width'] / 2, 1.2, 0.02, 0.0, 1.0, 8.0, HOSE_RGB) + '\t}\n'
    return system(0) + body + '}\n'


JET_M, JET_SPEED, JET_RATE, JET_W = 1.2, 8.0, 25.0, 0.18                             # one jet as drawn (long, wide), along the piece
JET_LAP = 0.15                                                                       # the tile's far end is empty (12 % of its rows): the jets reach this far past their piece, else a gap shows at every joint


def stream_pes(h):
    """a piece: jets JET_M long, one behind the other, fly from its beginning until the first of them stands at its end"""
    life = (h['piece'] + JET_LAP - JET_M) / JET_SPEED
    body = layer('L_jet', 24)
    body += cone('E_jet', 0.0, JET_RATE) + axial('jet', 'L_jet', 'Alpha', TEX_JET, JET_M / 2, JET_W / 2, JET_W / 2 * 1.15, life, JET_SPEED, 0.0, 0.60, 12.0, (0.92, 0.94, 0.96)) + '\t}\n'
    body += cone('E_drops', 2.0, 12.0) + sprite('drops', 'L_jet', 'Alpha', TEX_DROPS, 0.16, 0.34, 0.35, 8.0, 0.0, 0.25, (0.95, 0.96, 0.98)) + '\t}\n'
    return system(1) + body + '}\n'


def splash_pes(h):
    body = layer('L_drops', 24) + layer('L_mist', 24)
    body += cone('E_drops', 65.0, 25.0) + sprite('drops', 'L_drops', 'Alpha', TEX_DROPS, 0.45, 1.6, 0.7, 3.5, -4.0, 0.7, (0.95, 0.96, 0.98)) + '\t}\n'
    body += cone('E_mist', 50.0, 6.0) + sprite('mist', 'L_mist', 'Alpha', TEX_MIST, 1.0, 3.5, 2.5, 1.2, 0.3, 0.30, (0.85, 0.87, 0.90), anim=True) + '\t}\n'
    return system(0) + body + '}\n'                                                  # not soft: a splash lies against what it hits, soft particles fade out there


def lua_of(h):
    out = ['-- zz_fire_team.lua: Effects of [crew] fire_teams (own/ships/fire_team.h, started by own/ships/deck_crew.cpp; kept for every mission by',
           '-- own/effects/kept_effects.h). Written by tools/fx/fireteam/fireteam_layer.py: do not edit by hand. Loaded after effects.lua.',
           'Effects = Effects or {}', '']
    for row, name, what in rows_of(h):
        out += ['Effects[%d] =' % row, '{', '\t[1] =', '\t{', '\t\t["Autostart"] = true,', '\t\t["Particle"] = "%s",' % FILES[name],
                '\t\t["Type"] = "Particle",', '\t},', '\t["Comment"] = "fire_teams %s: %s (own/ships/deck_crew.cpp)",' % (name, what),
                '\t["Name"] = "%s",' % name, '\t["Type"] = "Particle",', '}']
    return '\n'.join(out) + '\n'


def stage(out, h=None):
    h = h or header()
    if os.path.exists(out) and os.listdir(out): sys.exit('fireteam_layer: %s is not empty: nothing staged' % out)
    os.makedirs(os.path.join(out, AUTO), exist_ok=True); os.makedirs(os.path.join(out, 'particles'), exist_ok=True)
    open(os.path.join(out, LUA), 'w', newline='\n').write(lua_of(h))
    open(os.path.join(out, 'particles', FILES['FireHoseSegment']), 'w', newline='\n').write(hose_pes(h))
    open(os.path.join(out, 'particles', FILES['FireHoseStream']), 'w', newline='\n').write(stream_pes(h))
    open(os.path.join(out, 'particles', FILES['FireHoseSplash']), 'w', newline='\n').write(splash_pes(h))
    return 4


def atlas_names(game):
    p = os.path.join(game, 'particles', 'textures', 'atl_all.ats') if game else None
    if not p or not os.path.isfile(p): return None
    return {m.lower() for m in re.findall(r'TextureItem particles/textures/(\S+)', open(p, encoding='latin-1').read())}


def faults(d, h, kept_text, game):
    bad = []
    lua_p = os.path.join(d, LUA)
    lua = kept_effects.lua_code(open(lua_p, encoding='latin-1').read()) if os.path.isfile(lua_p) else ''
    if not lua: bad.append('L1 %s missing' % LUA)
    m = re.search(r'kFeatureEffectFirst = (\d+), kFeatureEffectLast = (\d+)', kept_text)
    atlas = atlas_names(game)
    times, axis = drawn()
    if times is None or axis is None: bad.append('L6 the particle code reads otherwise than this tool knows it (particle_draw.cpp extentOf, particle_births.cpp startFromCone)'); times = times or 2.0
    elif axis != h['axis']: bad.append('L6 a cone blows along row %d of its frame, fire_team.h kConeAxis says %d: hoses and streams would point elsewhere' % (axis, h['axis']))
    for row, name, _ in rows_of(h):
        if not h['first'] <= row <= h['last']: bad.append('L4 %s row %d outside %d-%d' % (name, row, h['first'], h['last']))
        if not m or not int(m[1]) <= row <= int(m[2]): bad.append('L4 kept_effects.h feature range does not hold %d' % row)
        if '{"%s", "%s"}' % (name, WANTED % row) not in kept_text: bad.append('L4 %s (%d) not kept in kept_effects.h' % (name, row))
        block = re.search(r'(?ms)^Effects\[%d\]\s*=\s*\{(.*?)^\}' % row, lua)
        if not block: bad.append('L1 Effects[%d] %s not defined' % (row, name)); continue
        nm = re.search(r'\["Name"\]\s*=\s*"([^"]+)"', block[1]); part = re.search(r'\["Particle"\]\s*=\s*"([^"]+)"', block[1])
        if not nm or nm[1] != name: bad.append('L1 Effects[%d] is named %s, want %s' % (row, nm and nm[1], name))
        if not part: bad.append('L1 Effects[%d] has no particle file' % row); continue
        pp = os.path.join(d, 'particles', part[1])
        if not os.path.isfile(pp): bad.append('L1 Effects[%d]: particles/%s missing' % (row, part[1])); continue
        text = open(pp, encoding='latin-1').read()
        if 'Param LocalSpace 1' not in text: bad.append('L2 %s is not in the ship\'s space (LocalSpace 1): it would trail behind a moving ship' % name)
        if text.count('Param Looping 1') != text.count('ConeEmitter'): bad.append('L2 %s: an emitter does not loop (the C++ starts it once)' % name)
        if name == 'FireHoseSegment':
            ln = re.findall(r'Param Length 0\.0000 Const ([\d.]+)', text); wd = re.findall(r'Param Width 0\.0000 Linear 2 0\.0000 ([\d.]+)', text)
            if not ln or abs(times * float(ln[0]) - h['seg']) > 1e-3: bad.append('L3 hose strip %s x %s m drawn, fire_team.h kSegmentM %.2f (gaps or overlaps in the hose)' % (times, ln and ln[0], h['seg']))
            if not wd or abs(2 * float(wd[0]) - h['width']) > 1e-3: bad.append('L3 hose width 2 x %s m drawn, fire_team.h kHoseWidthM %.3f' % (wd and wd[0], h['width']))
            life = re.findall(r'\t\t\tParam Lifetime 0\.0000 Const ([\d.]+)', text); rate = re.findall(r'Param ParticleEmission 0\.0000 Const ([\d.]+)', text)
            if not life or not rate or float(life[0]) * float(rate[0]) < 1.5: bad.append('L3 hose strips do not overlap (life x rate < 1.5): the hose blinks')
        if name == 'FireHoseStream':                                               # the jets fill the piece and end where it ends (past it they would be in the ship)
            jet = text[text.index('Emitter E_jet'):text.index('Emitter E_drops')]; one = lambda k: float((re.findall(r'\t\t\tParam %s 0\.0000 Const (-?[\d.]+)' % k, jet) or ['nan'])[0])
            ln, sp, li = times * one('Length'), one('Speed'), one('Lifetime'); rate = float(re.search(r'Param ParticleEmission 0\.0000 Const ([\d.]+)', jet)[1])
            if not abs(ln + sp * li - h['piece'] - JET_LAP) < 0.02: bad.append('L3 the jets reach %.2f m, a piece is %.2f m + %.2f (fire_team.h kStreamM, JET_LAP)' % (ln + sp * li, h['piece'], JET_LAP))
            if not (rate * li >= 2.0 and sp / rate <= 0.5 * ln): bad.append('L3 gaps between the jets of a piece')
            if not re.search(r'Param VerticalSpeed 0\.0000 Linear 2 0\.0000 0\.0000 100\.0000 0\.0000', jet): bad.append('L3 the jets have a VerticalSpeed: in the ship\'s space it acts along the stream')
        lod = [float(x) for x in re.findall(r'Param LODOuterDistance 0\.0000 Const ([\d.]+)', text)]
        if not lod or lod[0] < 600.0: bad.append('L3 %s fades out before fire_cull_m 600' % name)
        for t in re.findall(r'Param Texture (\S+)', text):
            if atlas is not None and t.lower() not in atlas: bad.append('L5 %s texture %s is not in atl_all.ats' % (name, t))
    return bad


def check(d, game, h=None, kept_text=None, quiet=False):
    h = h or header()
    bad = faults(d, h, kept_text if kept_text is not None else open(KEPT, encoding='utf-8').read(), game)
    if not quiet:
        for b in bad: print('fireteam_layer:', b)
        print('fireteam_layer: rows %d / %d / %d, files, ship space, looping, strip and stream piece = fire_team.h, frame row, LOD, textures%s: %s' % (
            h['hose'], h['stream'], h['splash'], '' if atlas_names(game) is not None else ' (no game: textures not looked at)', 'FAIL (%d)' % len(bad) if bad else 'PASS'))
    return bad


def plants(game):
    h = header(); kept = open(KEPT, encoding='utf-8').read()
    tmp = tempfile.mkdtemp(prefix='fireteam_layer_')
    try:
        stage(os.path.join(tmp, 'base'), h)
        if check(os.path.join(tmp, 'base'), game, h, kept): return 1
        same = lambda t: t
        def edit(rel, fn):
            d = os.path.join(tmp, 'plant'); shutil.rmtree(d, ignore_errors=True); shutil.copytree(os.path.join(tmp, 'base'), d)
            p = os.path.join(d, rel); was = open(p, encoding='latin-1').read(); now = fn(was)      # read first: open(.., 'w') empties the file
            if now == was and fn is not same: raise SystemExit('fireteam_layer: a plant changes nothing in ' + rel)
            open(p, 'w', newline='\n').write(now); return d
        seg, spr = 'particles/' + FILES['FireHoseSegment'], 'particles/' + FILES['FireHoseStream']
        cases = {
            'row not defined': lambda: check(edit(LUA, lambda t: t.replace('Effects[1172] =', 'Effects[1177] =')), game, h, kept, True),
            'pes missing': lambda: (lambda d: (os.remove(os.path.join(d, spr)), check(d, game, h, kept, True))[1])(edit(LUA, same)),
            'strip length': lambda: check(edit(seg, lambda t: t.replace('Param Length 0.0000 Const 1.0000', 'Param Length 0.0000 Const 2.0000')), game, h, kept, True),
            'world space': lambda: check(edit(spr, lambda t: t.replace('Param LocalSpace 1', 'Param LocalSpace 0')), game, h, kept, True),
            'not looping': lambda: check(edit(seg, lambda t: t.replace('Param Looping 1', 'Param Looping 0')), game, h, kept, True),
            'hose blinks': lambda: check(edit(seg, lambda t: t.replace('Param ParticleEmission 0.0000 Const 1.5000', 'Param ParticleEmission 0.0000 Const 0.5000')), game, h, kept, True),
            'not kept': lambda: check(os.path.join(tmp, 'base'), game, h, kept.replace('{"FireHoseSplash", ', '{"FireHoseSplashX", '), True),
            'front row': lambda: check(os.path.join(tmp, 'base'), game, dict(h, axis=2), kept, True),
            'jet past its piece': lambda: check(edit(spr, lambda t: t.replace('Param Lifetime 0.0000 Const 0.2437', 'Param Lifetime 0.0000 Const 0.8000')), game, h, kept, True),
            'jet falls': lambda: check(edit(spr, lambda t: t.replace('Param VerticalSpeed 0.0000 Linear 2 0.0000 0.0000 100.0000 0.0000', 'Param VerticalSpeed 0.0000 Linear 2 0.0000 0.0000 100.0000 -7.0000', 1)), game, h, kept, True),
        }
        if atlas_names(game) is not None:
            cases['texture unknown'] = lambda: check(edit(seg, lambda t: t.replace(TEX_HOSE, 'p_no_such_hose.tga')), game, h, kept, True)
        missed = []
        for name, f in cases.items():
            caught = bool(f())
            print('fireteam_layer: plant %-16s -> %s' % (name, 'caught' if caught else 'NOT CAUGHT')); missed += [] if caught else [name]
        if missed: print('fireteam_layer: FAIL plants not caught:', ', '.join(missed)); return 1
        print('fireteam_layer: %d plants caught' % len(cases)); return 0
    finally: shutil.rmtree(tmp, ignore_errors=True)


def main():
    a = [x for i, x in enumerate(sys.argv[1:]) if not x.startswith('--') and (i == 0 or sys.argv[i] != '--game')]
    given = sys.argv[sys.argv.index('--game') + 1] if '--game' in sys.argv else None
    game = kept_effects.game_dir(given) or given
    if a[:1] == ['stage'] and len(a) == 2:
        n = stage(a[1]); print('fireteam_layer: staged %d new files into %s' % (n, a[1])); return 0
    if a[:1] == ['check'] and len(a) == 2: return 1 if check(a[1], game) else 0
    if a[:1] == ['plants']: return plants(game)
    sys.exit(__doc__)


if __name__ == '__main__':
    sys.exit(main())
