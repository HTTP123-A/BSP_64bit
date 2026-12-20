# install_vls_fx.py - MSLVLSFX_1217: the launch look of a Burke VLS missile (owner 17/12, from photos of real Mk41 launches; photos are reference only),
# installed as game data in place (like AASOUND_1216 / GLOSSFIX): the player package has no tables/ or effects/, they live in out\game.
#   python -B tools/msl_groups/fx/install_vls_fx.py stage <empty dir>   writes the changed files there from out\game (no game write; for luac 5.1)
#   python -B tools/msl_groups/fx/install_vls_fx.py install             only when playing.py says 1 (game closed): backup, write in place, both install logs
#   python -B tools/msl_groups/fx/install_vls_fx.py uninstall           only when closed: every touched file back from the backup, the new .pes moved into it
# Files are written with r+b + truncate (hard links of out\game <-> assets stay one file). install twice = "already installed", nothing written.
# What it writes (own slots, nothing borrowed; every effect hangs on a class field, so the game loads it with the class: an effect made in the
# middle of a battle ends the game, exit 1):
#   particles\msl_vls_flame.pes           the exhaust beside the cell: a column of orange-yellow flame as tall as the missile (~6 m), 1.3 s,
#                                         and a short white-yellow flash at its foot
#   particles\msl_vls_smoke.pes           the cloud: white-grey smoke that grows fast to ~25 m, rises and drifts with the wind, 4..8 s; a few sparks
#   Effects[737] MslVlsLaunch  = the two above + the launch sounds of Effects[709]   -> ArcadeTable[678] / [681] / [674] / [676] FireEfx (Burke Tomahawk VLS, VLS aft, SM-2 VLS, Harpoon; 674/676 added 19/12, they still had Effects[709] = dark gun smoke)
#   Effects[738] MslSmokeTrail = thick white trail (Tracer, 8 s) + bright core under the nozzle (missile_booster.pes) -> ArcadeTable[178] / [182]
#                                TravelEfx (Tomahawk / Standard rounds of the Burke; the Missile shot is a rocket class, which reads TravelEfx)
# The game has only Sphere, Cone and SmartArea emitters (no line or box), so the "curtain" along the uptake slot is a narrow column at the cell
# (gun_fire.h startCellFire puts the device's FireEfx there). A true wall of flame needs a line emitter in the particle engine.
import datetime, hashlib, os, re, shutil, subprocess, sys

def param(name, value, rnd=0.0):
    return '\t\t\tParam %s %.4f Const %.4f' % (name, rnd, value)

def curve(name, points, rnd=0.0):                                          # Linear: [(percent of life, value)]
    return '\t\t\tParam %s %.4f Linear %d %s ' % (name, rnd, len(points), ' '.join('%.4f %.4f' % p for p in points))

def particle(name, texture, shader, life, size, alpha, colour, speed, up, wind=0.0, anim=None, rnd_life=20.0, layer='L_alfa'):
    a = anim or (0, 0, 0)
    rows = ['\t\tParticle %s SpriteParticle' % name, '\t\t{',
            curve('Size', size, 20.0), param('InitialRotation', 180.0, 100.0), param('RotationSpeed', 30.0, 60.0),
            '\t\t\tParam RandomRotationDirection 1', '\t\t\tParam EmitLight 0', '\t\t\tParam Distort 0', '\t\t\tParam Layer %s' % layer,
            '\t\t\tParam Shader %s' % shader, '\t\t\tParam Texture %s' % texture, '\t\t\tParam AnimOnOff %d' % (1 if anim else 0),
            param('AnimStartFrame', a[0]), param('AnimEndFrame', a[1]), param('AnimPlaySpeed', a[2], 20.0),
            '\t\t\tParam AnimRndStartFrame 1', '\t\t\tParam AnimRandomPlay 0', '\t\t\tParam AnimLoop 1', '\t\t\tParam AnimFade %d' % (1 if anim else 0),
            '\t\t\tParam Stops 0', param('BornRatio', 1.0), param('Lifetime', life, rnd_life), param('TerminateAfter', 100.0),
            param('WindSensitivity', wind), param('Speed', speed, 30.0), param('VerticalSpeed', up, 25.0), param('InheritedSpeed', 0.0),
            curve('Alpha', alpha), param('Color_R', colour[0]), param('Color_G', colour[1]), param('Color_B', colour[2]), '\t\t}']
    return rows

def emitter(name, radius, seconds, per_second, particles):
    rows = ['\tEmitter %s SphereEmitter' % name, '\t{', param('EmittedSpeed', 1.0).replace('\t\t\t', '\t\t'),
            param('InnerRadius', 0.0).replace('\t\t\t', '\t\t'), param('OuterRadius', radius).replace('\t\t\t', '\t\t'),
            '\t\tParam Looping 0', '\t\tParam FollowDirection 0', '\t\tParam Stops 1', param('BornRatio', 1.0).replace('\t\t\t', '\t\t'),
            param('Lifetime', seconds).replace('\t\t\t', '\t\t'), '\t\tParam PartEmissionType PerSec',
            param('ParticleEmission', per_second).replace('\t\t\t', '\t\t'), '\t\tParam EmitEmissionType PerSec']
    for p in ('EmitterEmission', 'Speed', 'VerticalSpeed', 'InheritedSpeed', 'WindSensitivity'):
        rows.append(param(p, 0.0).replace('\t\t\t', '\t\t'))
    for p in particles:
        rows += p
    return rows + ['\t}']

def system(emitters, biggest, sort=1):
    rows = ['ParticleSystem System0', '{', '\tParam MaxEmitters 0.0000 Const %.4f' % len(emitters), '\tParam FrameRate 0.0000 Const 60.0000',
            '\tParam LocalSpace 0', '\tParam UnderWater 0', '\tParam PerPixelNormal 1', '\tParam SoftParticle 1', '\tParam HasReflection 1',
            '\tParam LODInnerDistance 0.0000 Const 6000.0000', '\tParam LODOuterDistance 0.0000 Const 8000.0000', '\tParam ExtraRadius 0.0000 Const 100.0000',
            '\tParam ColorBurn 0.0000 Const 60.0000']
    for c in ('Ambient', 'Diffuse', 'Background'):
        rows += ['\tParam %s:%s 0.0000 Const 128.0000' % (c, k) for k in 'RGB']
    rows += ['\tParam DiffuseAngle 0.0000 Const 45.0000', '\tParam FogDensity 0.0000 Const 0.0000', '\tParam MaxParticleSize %.4f' % biggest,
             '\tLayer L_alfa', '\t{', '\t\tParam MaxParticles 0.0000 Const 400.0000', '\t\tParam Sort %d' % sort, '\t\tParam RenderPriority 0.0000 Const 10.0000',
             '\t\tParam LODFadeIn 0.0000 Const 0.0000', '\t\tParam LODFadeInWidth 0.0000 Const 0.0000', '\t\tParam LODFadeOut 0.0000 Const 6000.0000',
             '\t\tParam LODFadeOutWidth 0.0000 Const 500.0000', '\t}']
    for e in emitters:
        rows += e
    return '\r\n'.join(rows + ['}', 'BoundSphere ', '{', '\tParam Coords 0.0000 10.0000 0.0000 %.4f 1000.0000' % (biggest * 2), '}', ''])

FIRE, GLOW, SMOKE = 'p_fireball_a0000.tga', 'p_glow_add.tga', 'p_animsmoke_0000.tga'   # textures the game's own effects use (missile_booster.pes, smoke_giant.pes)
ORANGE, WHITE_HOT, SMOKE_WHITE, SPARK = (1.0, 0.27, 0.05), (1.0, 0.57, 0.25), (0.93, 0.93, 0.93), (1.0, 0.12, 0.02)   # 19/12 (additive layers add up: G stays tiny or the sum goes white) owner: red-orange flame (no white blow-out), light grey-white smoke

FLAME = system([
    emitter('curtain', 0.9, 1.3, 90.0, [                                   # rises ~10 m/s for 0.6 s: a column ~6 m over the cell
        particle('flame', FIRE, 'Additive', 0.7, [(0, 1.8), (60, 3.2), (100, 2.2)], [(0, 0.0), (10, 0.80), (70, 0.65), (100, 0.0)], ORANGE, 0.6, 10.0,
                 anim=(0, 12, 1.0))]),
    emitter('flash', 0.3, 0.35, 40.0, [                                    # the white-yellow foot while the missile clears the deck
        particle('core', GLOW, 'Additive', 0.25, [(0, 3.0), (100, 4.5)], [(0, 1.0), (100, 0.0)], WHITE_HOT, 0.2, 2.0)]),
], 6.0)
SMOKE_CLOUD = system([
    emitter('cloud', 1.6, 1.5, 3.5, [                                     # grows to ~25 m, rises, drifts, 4..8 s
        particle('smoke', SMOKE, 'Alpha', 4.5, [(0, 3.5), (25, 10.0), (100, 15.0)], [(0, 0.0), (8, 0.23), (60, 0.115), (100, 0.0)], SMOKE_WHITE,
                 2.5, 3.5, wind=1.5, anim=(0, 23, 7.0), rnd_life=33.0)]),
    emitter('sparks', 0.4, 0.6, 30.0, [                                    # a few embers thrown out
        particle('spark', GLOW, 'Additive', 0.9, [(0, 0.35), (100, 0.15)], [(0, 1.0), (100, 0.0)], SPARK, 9.0, 6.0)]),
], 26.0, sort=0)

EFFECTS = '''
Effects[737] = -- MSL VLS launch (Burke, make_vls_fx.py): flame column beside the cell, white flash, smoke cloud, sparks, launch sounds of 709
{
	[1] = { ["Autostart"] = true, ["Category"] = "3DEffect", ["Persistent"] = false, ["PitchRnd"] = 0.1, ["Sample"] = "planes.fev:planes/muzzle/muzzlebombardment/muzzle_bombardment", ["SoundType"] = "Air", ["Type"] = "Sound", },
	[2] = { ["Autostart"] = true, ["Category"] = "3DEffect", ["Persistent"] = false, ["PitchRnd"] = 0.1, ["Sample"] = "planes.fev:planes/muzzle/muzzlerocketstart/muzzle_rocket_start", ["SoundType"] = "Air", ["Type"] = "Sound", },
	[3] = { ["Autostart"] = true, ["Particle"] = "msl_vls_flame.pes", ["Type"] = "Particle", },
	[4] = { ["Autostart"] = true, ["Particle"] = "msl_vls_smoke.pes", ["Type"] = "Particle", },
	["Comment"] = "MSL VLS launch (Burke)",
	["Name"] = "MslVlsLaunch",
	["Type"] = "Effect",
}
Effects[738] = -- MSL smoke trail (Burke Tomahawk / Standard rounds, make_vls_fx.py): thick white trail and the bright core under the nozzle
{
	[1] = { ["Autostart"] = true, ["Particle"] = "msl_vls_booster.pes", ["Type"] = "Particle", },
	[2] = { ["Autostart"] = true, ["HeadRadius"] = 2, ["MaxSegmentNum"] = 60, ["MinSegmentLength"] = 20, ["OuterColor"] = { [1] = 225, [2] = 225, [3] = 222, [4] = 60, },
	        ["SegmentLifeTime"] = 8, ["TextureName"] = "cloud_snake_0000.dds", ["Type"] = "Tracer", ["UVTileLength"] = 25, ["Width"] = 6, ["WidthSpeed"] = 1.2, ["WidthSpeedEnd"] = 1.6, },
	["Comment"] = "MSL smoke trail (Burke)",
	["Name"] = "MslSmokeTrail",
	["Type"] = "Effect",
}
'''
OLD_NEW = [   # text edits of an effects.lua that has the 17/12 version of Effects[738] (each applied once, only when the old text is there)
    ('["Particle"] = "missile_booster.pes", ["Type"] = "Particle", },\n\t[2] = { ["Autostart"] = true, ["HeadRadius"] = 2',
     '["Particle"] = "msl_vls_booster.pes", ["Type"] = "Particle", },\n\t[2] = { ["Autostart"] = true, ["HeadRadius"] = 2'),
    ('["OuterColor"] = { [1] = 235, [2] = 235, [3] = 230, [4] = 90, },\n\t        ["SegmentLifeTime"] = 8, ["TextureName"] = "cloud_snake_0000.dds"',
     '["OuterColor"] = { [1] = 225, [2] = 225, [3] = 222, [4] = 60, },\n\t        ["SegmentLifeTime"] = 8, ["TextureName"] = "cloud_snake_0000.dds"'),
]
# own copies of two game particle files (made from the game's file at install time, text edits only; each old text must be there exactly once)
#   msl_vls_booster.pes <- missile_booster.pes (the exhaust core + trail puffs along a flying Tomahawk / Standard: was white-orange, white smoke)
#   msl_vls_exhaust.pes <- missile_standard_exhaust.pes (the Standard's engine flame: orange with a blue-white core, it summed to white)
# additive layers add up: R saturates, G/B must stay tiny or the sum goes white
def rgb(r, g, b):
    return 'Param Color_R 0.0000 Const %.4f\r\n\t\t\tParam Color_G 0.0000 Const %.4f\r\n\t\t\tParam Color_B 0.0000 Const %.4f' % (r, g, b)
DERIVED = {
    os.path.join('particles', 'msl_vls_booster.pes'): ('missile_booster.pes', [
        (rgb(1.0, 0.8, 0.6), rgb(0.85, 0.015, 0.0)), (rgb(0.5, 0.5, 0.25), rgb(0.5, 0.05, 0.0)), ('Param Alpha 0.0000 Const 0.3378', 'Param Alpha 0.0000 Const 0.2200'),
        ('Param ParticleEmission 0.0000 Const 2.2000', 'Param ParticleEmission 0.0000 Const 0.9000'), ('Param ParticleEmission 0.0000 Const 1.1000', 'Param ParticleEmission 0.0000 Const 0.6000'),
        (rgb(1.0, 1.0, 1.0), rgb(0.95, 0.95, 0.95))]),
    os.path.join('particles', 'msl_vls_exhaust.pes'): ('missile_standard_exhaust.pes', [
        (rgb(1.0, 0.45, 0.22), rgb(0.85, 0.04, 0.0)), (rgb(0.35, 0.55, 1.0), rgb(0.5, 0.06, 0.0)), (rgb(0.7, 0.18, 0.08), rgb(0.5, 0.04, 0.0)), (rgb(1.0, 0.55, 0.3), rgb(0.85, 0.05, 0.0)),
        ('Param ParticleEmission 0.0000 Const 2.6000', 'Param ParticleEmission 0.0000 Const 1.2000'), ('Param ParticleEmission 0.0000 Const 45.0000', 'Param ParticleEmission 0.0000 Const 20.0000')]),
}

def derived_text(game, rel):
    src, edits = DERIVED[rel]
    t = open(os.path.join(game, 'particles', src), 'rb').read().decode('ascii').replace('\r\n', '\n').replace('\n', '\r\n')
    for old, new in edits:
        assert t.count(old) == 1, '%s edit not unique (%d): %s' % (rel, t.count(old), old[:50])
        t = t.replace(old, new)
    return t

EFFECTS_STANDARD = '''
Effects[767] = -- MSL Standard exhaust (Burke SAM, 19/12): own copy of 713 StandardExhaust, red-orange instead of orange + blue-white core
{
	[1] = { ["Autostart"] = true, ["Particle"] = "msl_vls_exhaust.pes", ["Type"] = "Particle", },
	["Comment"] = "MSL Standard exhaust (Burke)",
	["Name"] = "MslStandardExhaust",
	["Type"] = "Effect",
}
'''
VEHICLE_LINES = ['VehicleClass[973]["EngineEfxes"][%d] = 767   -- MSL Standard exhaust (19/12, own copy of 713: red-orange)' % k for k in range(1, 9)]
FIELDS = {                                                                 # table file -> lines appended once
    'deviceclasses.lua': ['ArcadeTable[678]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch (make_vls_fx.py)',
                          'ArcadeTable[681]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch (make_vls_fx.py)',
                          'ArcadeTable[674]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch, Burke SM-2 VLS (19/12: was 709 = dark gun smoke)',
                          'ArcadeTable[676]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch, Burke Harpoon (19/12: was 709 = dark gun smoke)'],
    'bulletclasses.lua': ['ArcadeTable[178]["TravelEfx"] = 738   -- MSL smoke trail (make_vls_fx.py)',
                          'ArcadeTable[182]["TravelEfx"] = 738   -- MSL smoke trail (make_vls_fx.py)',
                          'ArcadeTable[176]["TimeOutEfx"] = nil   -- Harpoon bullet (copy of Ohka): no smokescreen_300m dark puff at launch (19/12)',
                          'ArcadeTable[176]["WaterSplashEfx"] = nil   -- Harpoon bullet: no smokescreen_release dark smoke on water (19/12)'],
}

GAME = r'C:\BSP\BSP_Source\out\game'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_MSLVLSFX_20261217'
LOGS = [r'C:\BSP\Battlestation Pacifics\MOD\install_log.txt', os.path.join(GAME, r'_ultra_tools\docs\install_log.txt')]
PLAYING = r'C:\BSP\BSP_Source\tools\build\playing.py'
TAG = 'MSLVLSFX_1217'
TABLES = {os.path.join('scripts', 'datatables', 'autoload', 'effects.lua'): (EFFECTS, 'Effects[737] = -- MSL VLS launch')}   # game paths (assets\layout.tsv)
for table, lines in FIELDS.items():
    TABLES[os.path.join('scripts', 'datatables', 'classtables', 'arcade', table)] = ('\n'.join(lines), lines[0])   # arcade: the realistic tables have no Burke
TABLES[os.path.join('scripts', 'datatables', 'autoload', 'vehicleclasses.lua')] = ('\n'.join(VEHICLE_LINES), VEHICLE_LINES[0])
PARTICLES = {os.path.join('particles', 'msl_vls_flame.pes'): FLAME, os.path.join('particles', 'msl_vls_smoke.pes'): SMOKE_CLOUD}


def md5(data): return hashlib.md5(data).hexdigest().upper()

def appended(old, text, marker):
    """the table with our lines at its end, or None when they are there already (bytes in, bytes out; latin1 keeps every byte)"""
    s = old.decode('latin1')
    if marker in s:
        return None
    nl = '\r\n' if '\r\n' in s else '\n'
    return (s.rstrip('\r\n') + nl + text.strip('\n').replace('\r\n', '\n').replace('\n', nl) + nl).encode('latin1')

def updated(rel, old, text, marker):
    """the table after our lines are appended (if missing) and the 19/12 text edits are applied; None when nothing changes"""
    if rel.endswith('effects.lua'):
        new = appended(old, text, marker) or old
        new = appended(new, EFFECTS_STANDARD, 'Effects[767] = -- MSL Standard exhaust') or new
    else:                                                                   # field lines: each one appended when it is not there yet
        new = old
        for line in text.split('\n'):
            new = appended(new, line, line) or new
    if rel.endswith('effects.lua'):
        s = new.decode('latin1')
        for a, b in OLD_NEW:
            a, b = a.replace('\n', '\r\n' if '\r\n' in s else '\n'), b.replace('\n', '\r\n' if '\r\n' in s else '\n')
            if a in s:
                assert s.count(a) == 1, 'effects.lua: edit text not unique'
                s = s.replace(a, b)
        new = s.encode('latin1')
    return None if new == old else new

def write_in_place(path, data):                                            # r+b: the same file (its hard links keep pointing at it)
    with open(path, 'r+b') as f:
        f.write(data)
        f.truncate()

def closed():
    r = subprocess.run([sys.executable, '-B', PLAYING])
    return r.returncode == 1

def log(lines):
    for path in LOGS:
        with open(path, 'a', encoding='utf-8') as f:
            f.write('\n'.join(lines) + '\n')
    print('\n'.join(lines))

def stage(out):
    for rel, (text, marker) in TABLES.items():
        new = updated(rel, open(os.path.join(GAME, rel), 'rb').read(), text, marker)
        os.makedirs(os.path.dirname(os.path.join(out, rel)), exist_ok=True)
        open(os.path.join(out, rel), 'wb').write(new if new is not None else open(os.path.join(GAME, rel), 'rb').read())
        print('staged', rel, '(already installed in the game)' if new is None else '')
    for rel, text in list(PARTICLES.items()) + [(rel, derived_text(GAME, rel)) for rel in DERIVED]:
        os.makedirs(os.path.dirname(os.path.join(out, rel)), exist_ok=True)
        open(os.path.join(out, rel), 'wb').write(text.encode('ascii'))
        print('staged', rel)

def install():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel, (text, marker) in TABLES.items():
        dst = os.path.join(GAME, rel)
        old = open(dst, 'rb').read()
        new = updated(rel, old, text, marker)
        if new is None:
            lines.append('%s %s: %s already installed, not written' % (stamp, TAG, rel))
            continue
        b = os.path.join(BACKUP, rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b):
            shutil.copy2(dst, b)
        write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: + %s. %s -> %s. Backup %s. Undo: install_vls_fx.py uninstall.' % (stamp, TAG, rel, marker.split('=')[0].strip(), md5(old), md5(new), b))
    for rel, text in list(PARTICLES.items()) + [(rel, derived_text(GAME, rel)) for rel in DERIVED]:
        dst = os.path.join(GAME, rel)
        data = text.encode('ascii')
        if os.path.exists(dst) and open(dst, 'rb').read() == data:
            lines.append('%s %s: %s already installed, not written' % (stamp, TAG, rel))
            continue
        if os.path.exists(dst):
            b = os.path.join(BACKUP, rel)
            os.makedirs(os.path.dirname(b), exist_ok=True)
            if not os.path.exists(b):
                shutil.copy2(dst, b)
            write_in_place(dst, data)
        else:
            open(dst, 'wb').write(data)
        lines.append('%s %s (CHUA THU): %s written (new particle file, %s).' % (stamp, TAG, rel, md5(data)))
    lines.append('%s %s: Effects[737] MslVlsLaunch -> FireEfx of devices 678/681 (Burke VLS), Effects[738] MslSmokeTrail -> TravelEfx of bullets 178/182. '
                 'Needs B10.42+ (msl_fix 63f2a6104: the FireEfx stands at the cell). Source tools/msl_groups/fx/install_vls_fx.py.' % (stamp, TAG))
    bad = check(GAME)
    lines.append('%s %s check after install: %s' % (stamp, TAG, 'OK' if not bad else 'FAIL ' + '; '.join(bad)))
    log(lines)
    if bad:
        sys.exit(1)

def uninstall():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel in TABLES:
        b, dst = os.path.join(BACKUP, rel), os.path.join(GAME, rel)
        if not os.path.exists(b):
            lines.append('%s %s uninstall: no backup of %s, left as it is' % (stamp, TAG, rel))
            continue
        write_in_place(dst, open(b, 'rb').read())
        lines.append('%s %s uninstall: %s back from %s' % (stamp, TAG, rel, b))
    for rel in list(PARTICLES) + list(DERIVED):
        b, dst = os.path.join(BACKUP, rel), os.path.join(GAME, rel)
        if os.path.exists(b):
            write_in_place(dst, open(b, 'rb').read())
            lines.append('%s %s uninstall: %s back from %s' % (stamp, TAG, rel, b))
        elif os.path.exists(dst):
            moved = os.path.join(BACKUP, 'removed', rel)
            os.makedirs(os.path.dirname(moved), exist_ok=True)
            shutil.move(dst, moved)
            lines.append('%s %s uninstall: %s was new, moved to %s' % (stamp, TAG, rel, moved))
    log(lines)

def pes_values(text, particle, name):
    """the Const value of Param <name> inside Particle <particle> of a .pes text, or its Linear points as a list"""
    body = text.split('Particle %s ' % particle, 1)[1].split('\n\t\t}', 1)[0]
    m = re.search(r'Param %s [-\d.]+ (Const|Linear)( \d+)? ([-\d. ]+)' % name, body)
    v = [float(x) for x in m.group(3).split()]
    return v[0] if m.group(1) == 'Const' else v[1::2]

def check(root):
    try:
        return _check(root)
    except OSError as e:
        return ['missing file: %s' % e]

def _check(root):
    """the retune ranges (owner 19/12: red-orange flame, no white blow-out, less and lighter smoke, no dark puffs) against the files under root;
    returns the list of problems (empty = ok)"""
    bad = []
    def need(ok, what):
        if not ok:
            bad.append(what)
    rd = lambda rel: open(os.path.join(root, rel), 'rb').read().decode('latin1')
    try:
        fl, sm, bo, ef = rd(r'particles\msl_vls_flame.pes'), rd(r'particles\msl_vls_smoke.pes'), rd(r'particles\msl_vls_booster.pes'), rd(r'scripts\datatables\autoload\effects.lua')
    except OSError as e:
        return ['missing file: %s' % e]
    r, g, b = (pes_values(fl, 'flame', 'Color_' + c) for c in 'RGB')       # round 2 (owner 19/12): warm orange, between the old white-yellow and the pink round 1
    need(r >= 0.9 and 0.18 <= g <= 0.35 and b <= 0.08, 'flame colour (%.2f %.2f %.2f) is not warm orange (G 0.18-0.35, B <= 0.08)' % (r, g, b))
    r, g, b = (pes_values(fl, 'core', 'Color_' + c) for c in 'RGB')
    need(r >= 0.9 and 0.45 <= g <= 0.70 and 0.15 <= b <= 0.32, 'flash colour (%.2f %.2f %.2f) is not deep orange (G 0.45-0.70, B 0.15-0.32)' % (r, g, b))
    need(max(pes_values(fl, 'flame', 'Alpha')) <= 0.85, 'flame alpha peak %.2f > 0.85 (white blow-out)' % max(pes_values(fl, 'flame', 'Alpha')))
    need(max(pes_values(fl, 'core', 'Alpha')) <= 1.0, 'flash alpha peak > 1.0')
    em = [float(x) for x in re.findall(r'Param ParticleEmission [-\d.]+ Const ([-\d.]+)', fl)]
    need(len(em) == 2 and em[0] <= 100 and em[1] <= 45, 'flame emission %s above 100 / 45 per second' % em)
    need(bool(re.search(r'Param Lifetime [-\d.]+ Const 1\.3000', fl)), 'flame column time changed (timing must stay 1.3 s)')
    c = [pes_values(sm, 'smoke', 'Color_' + k) for k in 'RGB']                 # smoke: light grey-white, thin, bright lighting (no dark shading)
    need(min(c) >= 0.90 and max(c) - min(c) <= 0.06, 'smoke colour %s is not light grey-white' % c)
    need(max(pes_values(sm, 'smoke', 'Alpha')) <= 0.26, 'smoke alpha peak %.2f > 0.30' % max(pes_values(sm, 'smoke', 'Alpha')))
    need(max(pes_values(sm, 'smoke', 'Size')) <= 16.0, 'smoke size above 16 m')
    sem = [float(x) for x in re.findall(r'Param ParticleEmission [-\d.]+ Const ([-\d.]+)', sm)]
    need(sem and sem[0] <= 4, 'smoke emission %s above 4 per second' % sem[:1])
    need('Layer L_alfa' in sm and 'Layer L_alfa' in fl, 'particle layer must be L_alfa like the game\'s own smoke (unknown layer name = dark smoke)')
    need(re.search(r'Lifetime [-\d.]+ Const 4\.5000', sm) is not None, 'smoke lifetime changed (must stay 4.5 s, 4..8 s with random)')
    r, g, b = (pes_values(bo, 'P0_lang', 'Color_' + k) for k in 'RGB')       # the booster core along the flying missile
    need(r >= 0.8 and g <= 0.12 and b <= 0.03, 'booster core colour (%.2f %.2f %.2f) is not red-orange' % (r, g, b))
    k = [pes_values(bo, 'P3_fust', 'Color_' + x) for x in 'RGB']
    need(min(k) >= 0.90, 'booster smoke colour %s is not light' % k)
    blk = ef.split('Effects[738] = ', 1)[1].split('\nEffects[', 1)[0] if 'Effects[738] = ' in ef else ''
    need('"msl_vls_booster.pes"' in blk and 'missile_booster.pes' not in blk, 'Effects[738] does not use msl_vls_booster.pes')
    m = re.search(r'"OuterColor"\] = \{ \[1\] = (\d+), \[2\] = (\d+), \[3\] = (\d+), \[4\] = (\d+)', blk)
    need(bool(m) and min(map(int, m.groups()[:3])) >= 215 and int(m.group(4)) <= 70, 'trail colour/alpha not light-grey with alpha <= 70: %s' % ((m.groups() if m else None),))
    dv = rd(r'scripts\datatables\classtables\arcade\deviceclasses.lua')
    for d in (678, 681, 674, 676):
        need('ArcadeTable[%d]["Bullet"][1]["FireEfx"] = 737' % d in dv, 'device %d FireEfx is not 737 (still the dark gun smoke of 709)' % d)
    vc = rd(r'scripts\datatables\autoload\vehicleclasses.lua')
    need(all('VehicleClass[973]["EngineEfxes"][%d] = 767' % k in vc for k in range(1, 9)), 'Standard (973) engine effects are not all 767 (white-blue exhaust)')
    need('ArcadeTable[176]["TimeOutEfx"] = nil' in rd(r'scripts\datatables\classtables\arcade\bulletclasses.lua'), 'Harpoon bullet 176 still has the smokescreen TimeOutEfx (dark puff)')
    xh = rd(r'particles\msl_vls_exhaust.pes')
    for part in ('P0_flame', 'P1_core', 'P2_halo', 'P3_slow'):
        r, g, b = (pes_values(xh, part, 'Color_' + k) for k in 'RGB')
        need(g <= 0.12 and b <= 0.03 and r <= 0.9, 'exhaust %s colour (%.2f %.2f %.2f) is not red-orange (no blue, G <= 0.12)' % (part, r, g, b))
    need('Effects[767] =' in ef and '"msl_vls_exhaust.pes"' in ef, 'Effects[767] MslStandardExhaust missing')
    need('"msl_vls_flame.pes"' in ef and '"msl_vls_smoke.pes"' in ef, 'Effects[737] lost its particles')
    return bad

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'check' and len(sys.argv) in (2, 3):                      # no game write; python install_vls_fx.py check [root]
        bad = check(sys.argv[2] if len(sys.argv) == 3 else GAME)
        print('%s check: %s' % (TAG, 'OK' if not bad else 'FAIL\n  ' + '\n  '.join(bad)))
        sys.exit(1 if bad else 0)
    if what == 'stage' and len(sys.argv) == 3:
        return stage(sys.argv[2])
    if what in ('install', 'uninstall'):
        if not closed():
            sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else uninstall()
    sys.exit('usage: install_vls_fx.py stage <dir> | check [root] | install | uninstall')

if __name__ == '__main__':
    main()
