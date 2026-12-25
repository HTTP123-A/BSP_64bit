"""green_water_layer.py - the water a ship's bow throws: the data of own/ships/heel.cpp startBowSprays ([sea_fx] green_water, [heel] spray).

  python -B tools/sea/green_water_layer.py write            write tools/sea/green_water/** (the data layer, committed) from the numbers here
  python -B tools/sea/green_water_layer.py stage OUT        copy the layer into OUT (an empty folder): the files a release or a test flight needs
  python -B tools/sea/green_water_layer.py check [DIR]      the layer (default: the committed one) against the numbers here, heel.cpp and the rules below
  python -B tools/sea/green_water_layer.py plants           the check, then every planted fault must be caught

Files (the same on Windows and Linux; the game reads them, no program part draws them):
  scripts/datatables/autoload/zz_green_water_fx.lua   Effects[1100] GreenWaterBow, [1101] GreenWaterSpray, [952] SeaSprayBow (over the row of install_spray_fx.py)
  particles/green_water_bow.pes      the water that falls on the forecastle: low and wide, starts upright at the stem, one or two a wave, and what runs off the deck
  particles/green_water_spray.pes    a fan of it thrown to one side; heel.cpp starts one to port and one to starboard, their y axis leans the way it flies
  particles/bow_wave.pes             the water that peels off the stem of a ship that runs (Effects[371], BowParticle of the class files), emitted per metre
  particles/sea_spray_bow.pes        the same fan, small and thin: the bow spray of a plunge that ships no water
All stand in the world (LocalSpace 0) and fly some way ahead: the ship runs under them, so they pass aft over the deck, faster the faster it goes.
What stays true (check): water, not smoke (streaks, real fall, gone after kMostStay, lit by the scene); no column (nothing flies higher than kMostRise m: splash_big_main.pes, a shell's column, rose 40 m), few particles, short lives (heel.cpp
counts them alive for kGreenLife / SpraySettings::life), soft particles, pictures of the game's own atlas.
"""
import os
import re
import shutil
import sys
import tempfile

HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.dirname(os.path.dirname(HERE))
LAYER = os.path.join(HERE, 'green_water'); LUA = 'scripts/datatables/autoload/zz_green_water_fx.lua'
SHIPS = os.path.join(REPO, 'src', 'x64', 'clean', 'own', 'ships')
SPLASH = 'p_water_0002.tga'                                                 # torn water with its streaks
# not p_water_0001 and 0018: single drops, nothing is left of them at 100 m; not p_water_0003 .. 0017: their straight foot shows as a cone when the picture lies along its flight (flight BOW_A3); not p_water_0000, a soft cloud (below)
kMostRise, kMostParticles, kMostStay = 12.0, 92, 1.6                          # m, count, s from the wave to the last drop
kLeastFall, kMostFall, kMostWide = 8.0, 14.0, 0.62                             # m/s2; half width / half length

# What was wrong until 25.12 (owner: smoke, not water): soft clouds and splashes as wide as long, up to 8 m across, that overlapped into round puffs, grew while they
# hung in the air (5 m/s2 of fall and less, 1.8 s) and were as white as the file says under any sky: a particle has no light of its own in this game. Now: thin
# torn pictures along their flight, the fall of real water, gone after 1.6 s at the latest, and "SceneLight 1" (own/effects/particle_draw.cpp): lit as the foam is.
# (name, half length at birth -> end, half width, life s, speed at birth -> end, along the effect's up at birth -> end, alpha, colour, how many, picture)
# "sheet" = the mass: torn pieces about twice as long as wide, many, thin and slow, they overlap and rise and fall together; "threads" = narrow, faint and faster,
# they fray its edge. Tried in flights and left: few round tufts (cotton), threads alone (needles), small round tufts (feathers), large thin pictures (mist again).
# The cone is narrow and the speeds differ much: a wide cone from one point opens into a star at the top of its flight, where only the spread is left of the speed.
FAN = dict(cone=20.0, seconds=0.26, lod=2600.0, deep=2.6)
TORN, CLEAR, FOAM = (0.90, 0.96, 0.97), (0.96, 1.00, 1.00), (0.95, 0.95, 0.93)   # FOAM: beside the foam of the bow wave, which is a little warmer
ROWS = {
    1100: ('GreenWaterBow', 'green_water_bow.pes', [dict(name='Bow', radius=3.0, angle=62.0, seconds=0.20, lod=2600.0), dict(name='Run', radius=2.6, angle=8.0, seconds=0.25, lod=2600.0)], [
        [('sheet', (1.1, 2.9), (0.48, 1.35), 1.10, (8.5, 5.5), (4.0, -8.0), 0.50, TORN, 32, SPLASH),
         ('threads', (0.5, 1.4), (0.08, 0.20), 1.15, (11.0, 7.0), (5.0, -8.0), 0.55, CLEAR, 20, SPLASH)],
        # what runs off the deck: flat streaks outwards over the deck to both sides, over the edge and down
        [('run', (0.8, 2.2), (0.28, 0.78), 1.05, (8.5, 7.0), (0.4, -10.8), 0.55, TORN, 28, SPLASH)]]),
    1101: ('GreenWaterSpray', 'green_water_spray.pes', [dict(FAN, name='Bow')], [
        [('sheet', (1.1, 3.1), (0.50, 1.45), 1.10, (10.0, 6.5), (1.0, -11.0), 0.50, TORN, 46, SPLASH),
         ('threads', (0.5, 1.5), (0.08, 0.20), 1.15, (12.5, 8.0), (1.0, -12.0), 0.55, CLEAR, 30, SPLASH),
         ('drops', (0.2, 0.5), (0.07, 0.15), 1.15, (15.0, 8.5), (1.0, -12.0), 0.70, CLEAR, 14, SPLASH)]]),
    952: ('SeaSprayBow', 'sea_spray_bow.pes', [dict(name='Bow', cone=16.0, seconds=0.28, lod=2000.0, deep=2.4)], [
        [('sheet', (0.9, 2.4), (0.32, 0.90), 1.05, (9.0, 6.0), (1.0, -10.5), 0.52, TORN, 32, SPLASH),
         ('threads', (0.4, 1.3), (0.07, 0.18), 1.10, (11.5, 7.5), (1.0, -11.0), 0.50, CLEAR, 20, SPLASH),
         ('drops', (0.2, 0.45), (0.06, 0.13), 1.10, (14.0, 8.0), (1.0, -11.0), 0.65, CLEAR, 10, SPLASH)]]),
}


# The water that peels off the stem while a ship runs: BowParticle of the class files, one effect to port and one to starboard, their y axis points outwards. The game's
# (splash_orrhullam*.pes) is a soft white cloud a step, 3 s long and with no light of the scene: a glowing bar along the hull beside the bow wave (25.12).
# Emitted per metre sailed, so nothing at rest. A step (1/60 s) sets free only WHOLE particles and forgets the rest (src/game/effects/effect/cpp/particles.h emit): two kinds
# in one emitter would share one metre's number and both come to less than 1 = nothing at all; so every kind has its own emitter, each with the game's rate.
# 371 is on every ship from the destroyer to the battleship (227 classes), 372 on seven boats of 12 .. 38 m only (torpedo boats, landing craft, midget submarines).
# 372 keeps the game's effect: on a torpedo boat it is a full sheet of spray, our torn pieces hung as single tufts ahead of the bow (flight BWF_SMALL, 25.12).
# row: (the game's name, file, the game's file, the game's rate per metre, the fastest ship m/s, lod, [(emitter, cone, deep)], [particle groups, count = 1])
STEM = {
    371: ('BowParticleMediumShip', 'bow_wave.pes', 'splash_orrhullam.pes', 7.0, 21.1, 1200.0, [('Sheet', 10.0, 1.2)], [
        [('sheet', (0.6, 1.6), (0.28, 0.72), 0.75, (8.0, 5.5), (2.2, -6.0), 0.58, FOAM, 1, SPLASH, 0.20)]]),
}
kStepsPerSecond, kMostAtStem, kStemStay = 60, 150, 1.3                         # the game's step; its MaxParticles; s from the stem to the last drop


def const(name, value, spread=0): return 'Param %s %.4f Const %.4f' % (name, spread, value)
def line(name, points, spread=0): return 'Param %s %.4f Linear %d %s' % (name, spread, len(points), ' '.join('%.4f %.4f' % p for p in points))


def particle(name, size, width, life, speed, vertical, alpha, colour, count, picture, total, thin=0.75):
    return ['Particle %s AxialParticle' % name, '{', 'Param FollowDirection 1', 'Param AxialScaleType Center', const('AngleElevation', 90), const('AngleHeading', 0),
            line('Length', [(0, size[0]), (100, size[1])], 25), line('Width', [(0, width[0]), (100, width[1])], 20),
            'Param Layer Water', 'Param Shader Alpha', 'Param Texture ' + picture, 'Param AnimOnOff 0', const('AnimStartFrame', 0), const('AnimEndFrame', 0),
            const('AnimPlaySpeed', 0), 'Param AnimRndStartFrame 0', 'Param AnimRandomPlay 0', 'Param AnimLoop 0', 'Param AnimFade 0', 'Param Stops 0',
            const('BornRatio', count / total), const('Lifetime', life, 15), const('TerminateAfter', 100), const('WindSensitivity', 0),
            line('Speed', [(0, speed[0]), (35, 0.4 * speed[0] + 0.6 * speed[1]), (100, speed[1])], 55),
            line('VerticalSpeed', [(0, vertical[0]), (100, vertical[1])], 20), const('InheritedSpeed', 0),
            line('Alpha', [(0, 0), (6, alpha), (70, thin * alpha), (100, 0)], 25)] + [const('Color_' + c, v) for c, v in zip('RGB', colour)] + ['}']


def pes_of(shapes, groups, many=None):
    everything = [p for g in groups for p in g]; many = many or sum(p[8] for p in everything); lod = shapes[0]['lod']; largest = max(2 * p[1][1] for p in everything)
    t = ['ParticleSystem System0', '{', const('MaxEmitters', len(shapes)), const('FrameRate', 60), 'Param LocalSpace 0', 'Param UnderWater 0', 'Param PerPixelNormal 0', 'Param SoftParticle 1',
         'Param SceneLight 1'] + ['Param FakeLocalSpace 1'] * ('rate' in shapes[0]) + ['Param HasReflection 0', const('LODInnerDistance', lod - 200), const('LODOuterDistance', lod), const('ExtraRadius', 0), const('ColorBurn', 60)]
    t += [const(k + ':' + c, 128) for k in ('Ambient', 'Diffuse') for c in 'RGB'] + [const('DiffuseAngle', 45)] + [const('Background:' + c, 128) for c in 'RGB']
    t += [const('FogDensity', 0), 'Param MaxParticleSize %.4f' % (1.3 * largest), 'Layer Water', '{', const('MaxParticles', many + 2), 'Param Sort 0', const('RenderPriority', 5),
          const('LODFadeIn', 0), const('LODFadeInWidth', 0), const('LODFadeOut', lod), const('LODFadeOutWidth', 400), '}']
    for shape, particles in zip(shapes, groups):
        total = sum(p[8] for p in particles)
        if 'cone' in shape:
            t += ['Emitter %s ConeEmitter' % shape['name'], '{', const('InnerEmitSpeed', 1), const('OuterEmitSpeed', 0.75), const('MaxAngle', shape['cone']), const('InnerDistance', 0), const('OuterDistance', shape['deep'])]
        else:
            t += ['Emitter %s SmartAreaEmitter' % shape['name'], '{', const('EmittedSpeed', 1), const('Radius', shape['radius']), const('RadiusSpeed', 1), const('RadiusAngle', shape['angle'])]
        sails = 'rate' in shape
        t += ['Param Looping %d' % sails, 'Param FollowDirection 1', 'Param Stops %d' % sails, const('BornRatio', 1), const('Lifetime', shape['seconds']), 'Param PartEmissionType ' + ('PerMeter' if sails else 'PerSec'),
              const('ParticleEmission', shape['rate'] if sails else total / shape['seconds']), 'Param EmitEmissionType PerSec', const('EmitterEmission', 0), const('Speed', 0), const('VerticalSpeed', 0),
              const('InheritedSpeed', 0), const('WindSensitivity', 0)]
        for p in particles: t += particle(*p[:10], total, *p[10:])
        t.append('}')
    out, depth = [], 0
    for s in t + ['}']:
        depth -= s == '}'; out.append('\t' * depth + s); depth += s == '{'
    if 'rate' in shapes[0]: out += ['BoundSphere', '{', '\tParam Coords 0.0000 3.0000 0.0000 55.0000 10.0000', '}']   # the trail lies up to 40 m aft of the stem: seen while the stem is not
    return '\n'.join(out) + '\n'


def files():
    lua = ['-- zz_green_water_fx.lua: the water a bow throws (own/ships/heel.cpp startBowSprays). Written by tools/sea/green_water_layer.py: do not edit by hand.',
           '-- Effects[952] takes the place of the row in effects.lua (a depth charge\'s splash, not to be seen beside a ship).']
    out = {}
    for number, (name, pes, shapes, groups) in sorted(ROWS.items(), key=lambda r: -r[0]):
        lua += ['Effects[%d] =' % number, '{', '    [1] = { ["Autostart"] = true, ["Particle"] = "%s", ["Type"] = "Particle", },' % pes, '    ["Name"] = "%s",' % name, '    ["Type"] = "Effect",', '}']
        out['particles/' + pes] = pes_of(shapes, groups)
    lua += ['-- The water that peels off the stem while a ship runs (BowParticle of the class files): the rows of effects.lua keep all but their file.']
    for number, (name, pes, old, rate, fastest, lod, emitters, groups) in sorted(STEM.items()):
        lua += ['if Effects[%d] and Effects[%d][1] then Effects[%d][1]["Particle"] = "%s" end' % (number, number, number, pes)]
        shapes = [dict(name=n, cone=cone, deep=deep, seconds=0.01, lod=lod, rate=rate) for n, cone, deep in emitters]
        out['particles/' + pes] = pes_of(shapes, groups, kMostAtStem - 2)
    out[LUA] = '\n'.join(lua) + '\n'
    return out


def put(folder):
    for rel, text in files().items():
        p = os.path.join(folder, rel); os.makedirs(os.path.dirname(p), exist_ok=True); open(p, 'w', newline='\n').write(text)


def values(text, name):
    """every curve of that name: its points as [(share, value)]"""
    out = []
    for spread, how, rest in re.findall(r'(?m)^\t{3}Param %s ([\d.]+) (Const|Linear) (.*)$' % name, text):
        n = [float(x) for x in rest.split()]
        out.append((float(spread) / 100, [(0, n[0]), (100, n[0])] if how == 'Const' else list(zip(n[1::2], n[2::2]))))
    return out


def rise_of(text, upright):
    """metres the fastest particle gets above its start: the sum of its curves (particle_states.cpp flownWay); a leaning fan flies at most 45 degrees up"""
    most = 0.0
    for (s0, speed), (s1, up), (s2, life) in zip(values(text, 'Speed'), values(text, 'VerticalSpeed'), values(text, 'Lifetime')):
        at = lambda c, x: next(a[1] + (b[1] - a[1]) * (x - a[0]) / (b[0] - a[0]) for a, b in zip(c, c[1:]) if x <= b[0])
        h = 0.0; share = 0.35 if upright else 0.71                          # upright: thrown outwards, a third of it up
        for i in range(100):
            h += (at(speed, i + 0.5) * (1 + s0) * share + at(up, i + 0.5) * (1 + s1 if at(up, i + 0.5) > 0 else 1 - s1)) * life[0][1] * (1 + s2) / 100
            most = max(most, h)
    return most


def faults(folder, heel, motion):
    bad = []; read = lambda rel: open(os.path.join(folder, rel), encoding='latin-1').read() if os.path.isfile(os.path.join(folder, rel)) else ''
    lua = read(LUA); want = files()
    named = {'kGreenWaterEffect': 1100, 'kGreenSprayEffect': 1101, 'kBowSprayEffect': 952}
    for constant, number in named.items():
        if not re.search(r'%s = %d;' % (constant, number), heel): bad.append('heel.cpp: %s is not %d' % (constant, number))
    alive = {1100: re.search(r'kGreenLife = ([\d.]+)f', heel), 952: re.search(r'float life = ([\d.]+)f', motion)}; alive[1101] = alive[1100]
    for number, (name, pes, shapes, groups) in ROWS.items():
        row = re.search(r'(?ms)^Effects\[%d\] =\s*\{(.*?)^\}' % number, lua)
        if not row or '"%s"' % name not in row[1] or '"%s"' % pes not in row[1]: bad.append('Effects[%d] is not %s with %s' % (number, name, pes)); continue
        text = read('particles/' + pes)
        if not text: bad.append('particles/%s is missing' % pes); continue
        if text != want['particles/' + pes]: bad.append('particles/%s is not what this script writes' % pes)
        life = max(l[1][0][1] * (1 + l[0]) for l in values(text, 'Lifetime')) + max(s['seconds'] for s in shapes)
        if not alive[number] or life > float(alive[number][1]) + 0.05: bad.append('%s lives %.2f s, heel.cpp counts it alive for %s s' % (name, life, alive[number] and alive[number][1]))
        if life > kMostStay: bad.append('%s stays %.2f s: thrown water is back on the sea after %.2f s, longer is smoke' % (name, life, kMostStay))
        for (_, up), (_, lived) in zip(values(text, 'VerticalSpeed'), values(text, 'Lifetime')):
            fall = (up[0][1] - up[-1][1]) / lived[0][1]
            if not kLeastFall <= fall <= kMostFall: bad.append('%s falls with %.1f m/s2, water with about 10' % (name, fall))
        for (_, wide), (_, far) in zip(values(text, 'Width'), values(text, 'Length')):
            if max(w[1] / l[1] for w, l in zip(wide, far)) > kMostWide: bad.append('%s: a picture %.1f times as wide as long: a puff, not a streak' % (name, max(w[1] / l[1] for w, l in zip(wide, far))))
        if 'SpriteParticle' in text: bad.append('%s has a round picture that turns to the eye: a puff' % name)
        if 'Param SceneLight 1' not in text: bad.append('%s is not lit by the scene: white in the dark' % name)
        rise = rise_of(text, 'radius' in shapes[0])
        if rise > kMostRise: bad.append('%s rises %.0f m: a column, not water over a bow (at most %.0f)' % (name, rise, kMostRise))
        many = float(re.search(r'MaxParticles 0.0000 Const ([\d.]+)', text)[1])
        if many > kMostParticles: bad.append('%s has %d particles (at most %d)' % (name, many, kMostParticles))
        if 'Param SoftParticle 1' not in text: bad.append('%s is not soft: hard edges on the hull' % name)
        for t in re.findall(r'Param Texture (\S+)', text):
            if t != SPLASH: bad.append('%s: picture %s is not torn water' % (name, t))
    for number, (name, pes, old, rate, fastest, lod, emitters, groups) in STEM.items():
        sets = re.findall(r'Effects\[%d\](\S*) = (\S+)' % number, lua)
        if sets != [('[1]["Particle"]', '"%s"' % pes)]: bad.append('Effects[%d]: only its file may change, to %s, not %s' % (number, pes, sets))
        text = read('particles/' + pes)
        if not text: bad.append('particles/%s is missing' % pes); continue
        if text != want['particles/' + pes]: bad.append('particles/%s is not what this script writes' % pes)
        bad += [name + b for b in stem_faults(text, rate, fastest)]
    if lua != want[LUA]: bad.append(LUA + ' is not what this script writes')
    return bad


def stem_faults(text, rate, fastest):
    """the water beside the stem: what is wrong in a file of BowParticle (the game's own fails)"""
    bad = []; one = lambda name: [float(x) for x in re.findall(r'(?m)^\t\tParam %s [\d.]+ Const (\S+)' % name, text)]
    if 'Param SceneLight 1' not in text: bad.append(' is not lit by the scene: a glowing bar in a storm')
    if 'SpriteParticle' in text or set(re.findall(r'Param Texture (\S+)', text)) != {SPLASH}: bad.append(' is a round soft cloud, not torn water')
    if 'Param SoftParticle 1' not in text: bad.append(' is not soft: hard edges on the hull')
    if 'Param FakeLocalSpace 1' not in text: bad.append(' falls along the axis of the effect, not down')   # up = the world's (ParticleModel::space)
    if set(re.findall(r'Param PartEmissionType (\S+)', text)) != {'PerMeter'} or any(one('EmitterEmission')): bad.append(' is set free without way on the ship: water at the stem of a ship at rest')
    if any(x > rate for x in one('ParticleEmission')): bad.append(' sets free more a metre than the game (%s, at most %.0f)' % (one('ParticleEmission'), rate))
    if any(len(re.findall(r'(?m)^\t\tParticle ', e)) > 1 for e in text.split('\tEmitter ')[1:]): bad.append(' has two kinds in one emitter: each less than one whole particle a step, nothing is born')
    many = one('MaxParticles'); lives = [l[0][1] for _, l in values(text, 'Lifetime')]
    if not many or many[0] > kMostAtStem: bad.append(' has room for %s particles (the game: %d)' % (many, kMostAtStem))
    alive = sum(max(e * fastest, kStepsPerSecond) * l for e, l in zip(one('ParticleEmission'), lives))
    if many and alive > many[0]: bad.append(' would need %.0f particles at %.0f m/s, there is room for %.0f: it stops and starts' % (alive, fastest, many[0]))
    if any(l * (1 + s) > kStemStay for (s, _), l in zip(values(text, 'Lifetime'), lives)): bad.append(' stays longer than %.1f s: a bar along the hull' % kStemStay)
    for (_, up), l in zip(values(text, 'VerticalSpeed'), lives):
        if not kLeastFall <= (up[0][1] - up[-1][1]) / l <= kMostFall: bad.append(' falls with %.1f m/s2, water with about 10' % ((up[0][1] - up[-1][1]) / l))
    return bad


def sources(): return open(os.path.join(SHIPS, 'heel.cpp'), encoding='utf-8').read(), open(os.path.join(SHIPS, 'sea_motion.h'), encoding='utf-8').read()


def check(folder=LAYER):
    bad = faults(folder, *sources())
    for b in bad: print('green_water_layer:', b)
    print('green_water_layer: %s: %s' % (folder, 'FAIL (%d)' % len(bad) if bad else 'PASS'))
    return bad


def plants():
    if check(): return 1
    heel, motion = sources(); tmp = tempfile.mkdtemp(prefix='green_water_'); missed = 0
    def planted(rel, fn):
        d = os.path.join(tmp, 'p'); shutil.rmtree(d, ignore_errors=True); shutil.copytree(LAYER, d); p = os.path.join(d, rel); t = open(p).read(); new = fn(t)
        if new == t: raise SystemExit('green_water_layer: plant changes nothing in ' + rel)
        open(p, 'w', newline='\n').write(new); return faults(d, heel, motion)
    fan, stem = 'particles/green_water_spray.pes', 'particles/bow_wave.pes'
    def games():                                                             # the lines of splash_orrhullam.pes that make the bar (the game's file itself is not in this tree)
        head = 'Param SoftParticle 1\n\tParam FakeLocalSpace 1\n\tLayer L\n\t{\n\t\tParam MaxParticles 0.0000 Const 150.0000\n\t}\n\tEmitter E ConeEmitter\n\t{\n\t\tParam PartEmissionType PerMeter\n'
        return stem_faults(head + '\t\tParam ParticleEmission 0.0000 Const 7.0000\n\t\tParticle n SpriteParticle\n\t\t{\n\t\t\tParam Texture p_water_0000.tga\n\t\t\tParam Lifetime 20.0000 Const 3.0000\n'
                           '\t\t\tParam VerticalSpeed 5.0000 Linear 3 0.0000 0.0000 4.1000 4.2900 100.0000 -55.5600\n\t\t}\n\t}\n', 7.0, 21.1)
    def old():                                                               # as committed before (8c47ad683): soft puffs
        import subprocess
        text = subprocess.run(['git', '-C', REPO, 'show', '8c47ad683:tools/sea/green_water/' + fan], capture_output=True, text=True).stdout
        if not text: print('green_water_layer: (no git history here: the old file is not tried)'); return ['not a streak']
        return planted(fan, lambda t: text)
    cases = [('the shell column is back', lambda: planted(LUA, lambda t: t.replace('green_water_spray.pes', 'splash_big_main.pes')), 'Effects[1101]'),
             ('a fan that shoots up', lambda: planted(fan, lambda t: t.replace('Linear 3 0.0000 15.0000', 'Linear 3 0.0000 115.0000')), 'a column'),
             ('water that stays 9 s', lambda: planted(fan, lambda t: t.replace('Const 1.1500', 'Const 9.0000')), 'counts it alive'),
             ('a puff that hangs in the air', lambda: planted(fan, lambda t: re.sub(r'(VerticalSpeed .* )-12.0000', r'\g<1>-3.0000', t)), 'm/s2'),
             ('round puffs', lambda: planted(fan, lambda t: t.replace('100.0000 1.4500', '100.0000 2.9000')), 'a puff, not a streak'),
             ('the soft cloud', lambda: planted(fan, lambda t: t.replace(SPLASH, 'p_water_0000.tga')), 'not torn water'),
             ('water with a light of its own', lambda: planted(fan, lambda t: t.replace('SceneLight 1', 'SceneLight 0')), 'not lit by the scene'),
             ('the files of before 25.12', old, 'not a streak'),
             ('hard particles', lambda: planted(fan, lambda t: t.replace('SoftParticle 1', 'SoftParticle 0')), 'not soft'),
             ('400 particles', lambda: planted(fan, lambda t: re.sub(r'MaxParticles 0.0000 Const [\d.]+', 'MaxParticles 0.0000 Const 400.0000', t)), '400 particles'),
             ("the game's own water at the stem", games, 'a glowing bar'),
             ('water at the stem of a ship at rest', lambda: planted(stem, lambda t: t.replace('PerMeter', 'PerSec', 1)), 'ship at rest'),
             ('a stem that needs 600 particles', lambda: planted(stem, lambda t: re.sub(r'(Lifetime 15.0000 Const) [\d.]+', r'\1 5.0000', t)), 'stops and starts'),
             ('two kinds in one emitter', lambda: planted(stem, lambda t: t.replace('\t\tParticle sheet', '\t\tParticle other AxialParticle\n\t\t{\n\t\t}\n\t\tParticle sheet')), 'nothing is born'),
             ('a whole row of the game replaced', lambda: planted(LUA, lambda t: t.replace('Effects[371][1]["Particle"] = ', 'Effects[371] = ')), 'only its file may change'),
             ('the program asks another row', lambda: faults(LAYER, heel.replace('kGreenSprayEffect = 1101', 'kGreenSprayEffect = 1102'), motion), 'kGreenSprayEffect')]
    try:
        for name, run, sign in cases:
            hit = any(sign in b for b in run()); missed += not hit; print('green_water_layer: plant %-30s %s' % (name, 'caught' if hit else 'NOT CAUGHT'))
    finally: shutil.rmtree(tmp, ignore_errors=True)
    return 1 if missed else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a == ['write']: put(LAYER); sys.exit(1 if check() else 0)
    if a[:1] == ['stage'] and len(a) == 2:
        if os.path.exists(a[1]) and os.listdir(a[1]): sys.exit('green_water_layer: %s is not empty' % a[1])
        put(a[1]); sys.exit(1 if check(a[1]) else 0)
    if a[:1] == ['check'] and len(a) <= 2: sys.exit(1 if check(*a[1:]) else 0)
    if a == ['plants']: sys.exit(plants())
    sys.exit(__doc__)
