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
#   Effects[737] MslVlsLaunch  = the two above + the launch sounds of Effects[709]   -> ArcadeTable[678] / [681] FireEfx (Burke Tomahawk VLS, VLS aft)
#   Effects[738] MslSmokeTrail = thick white trail (Tracer, 8 s) + bright core under the nozzle (missile_booster.pes) -> ArcadeTable[178] / [182]
#                                TravelEfx (Tomahawk / Standard rounds of the Burke; the Missile shot is a rocket class, which reads TravelEfx)
# The game has only Sphere, Cone and SmartArea emitters (no line or box), so the "curtain" along the uptake slot is a narrow column at the cell
# (gun_fire.h startCellFire puts the device's FireEfx there). A true wall of flame needs a line emitter in the particle engine.
import datetime, hashlib, os, shutil, subprocess, sys

def param(name, value, rnd=0.0):
    return '\t\t\tParam %s %.4f Const %.4f' % (name, rnd, value)

def curve(name, points, rnd=0.0):                                          # Linear: [(percent of life, value)]
    return '\t\t\tParam %s %.4f Linear %d %s ' % (name, rnd, len(points), ' '.join('%.4f %.4f' % p for p in points))

def particle(name, texture, shader, life, size, alpha, colour, speed, up, wind=0.0, anim=None, rnd_life=20.0, layer='L0'):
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
             '\tLayer L0', '\t{', '\t\tParam MaxParticles 0.0000 Const 400.0000', '\t\tParam Sort %d' % sort, '\t\tParam RenderPriority 0.0000 Const 10.0000',
             '\t\tParam LODFadeIn 0.0000 Const 0.0000', '\t\tParam LODFadeInWidth 0.0000 Const 0.0000', '\t\tParam LODFadeOut 0.0000 Const 6000.0000',
             '\t\tParam LODFadeOutWidth 0.0000 Const 500.0000', '\t}']
    for e in emitters:
        rows += e
    return '\r\n'.join(rows + ['}', 'BoundSphere ', '{', '\tParam Coords 0.0000 10.0000 0.0000 %.4f 1000.0000' % (biggest * 2), '}', ''])

FIRE, GLOW, SMOKE = 'p_fireball_a0000.tga', 'p_glow_add.tga', 'p_animsmoke_0000.tga'   # textures the game's own effects use (missile_booster.pes, smoke_giant.pes)
ORANGE, WHITE_HOT, SMOKE_WHITE, SPARK = (1.0, 0.42, 0.10), (1.0, 0.85, 0.55), (0.92, 0.91, 0.89), (1.0, 0.55, 0.2)   # 18/12 owner: redder flame, less smoke

FLAME = system([
    emitter('curtain', 0.9, 1.3, 120.0, [                                   # rises ~10 m/s for 0.6 s: a column ~6 m over the cell
        particle('flame', FIRE, 'Additive', 0.7, [(0, 1.8), (60, 3.2), (100, 2.2)], [(0, 0.0), (10, 1.0), (70, 0.85), (100, 0.0)], ORANGE, 0.6, 10.0,
                 anim=(0, 12, 1.0))]),
    emitter('flash', 0.3, 0.35, 40.0, [                                    # the white-yellow foot while the missile clears the deck
        particle('core', GLOW, 'Additive', 0.25, [(0, 3.0), (100, 4.5)], [(0, 1.0), (100, 0.0)], WHITE_HOT, 0.2, 2.0)]),
], 6.0)
SMOKE_CLOUD = system([
    emitter('cloud', 1.6, 1.5, 12.0, [                                     # grows to ~25 m, rises, drifts, 4..8 s
        particle('smoke', SMOKE, 'Alpha', 4.5, [(0, 3.5), (25, 11.0), (100, 18.0)], [(0, 0.0), (8, 0.40), (60, 0.22), (100, 0.0)], SMOKE_WHITE,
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
	[1] = { ["Autostart"] = true, ["Particle"] = "missile_booster.pes", ["Type"] = "Particle", },
	[2] = { ["Autostart"] = true, ["HeadRadius"] = 2, ["MaxSegmentNum"] = 60, ["MinSegmentLength"] = 20, ["OuterColor"] = { [1] = 235, [2] = 235, [3] = 230, [4] = 90, },
	        ["SegmentLifeTime"] = 8, ["TextureName"] = "cloud_snake_0000.dds", ["Type"] = "Tracer", ["UVTileLength"] = 25, ["Width"] = 6, ["WidthSpeed"] = 1.2, ["WidthSpeedEnd"] = 1.6, },
	["Comment"] = "MSL smoke trail (Burke)",
	["Name"] = "MslSmokeTrail",
	["Type"] = "Effect",
}
'''
FIELDS = {                                                                 # table file -> lines appended once
    'deviceclasses.lua': ['ArcadeTable[678]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch (make_vls_fx.py)',
                          'ArcadeTable[681]["Bullet"][1]["FireEfx"] = 737   -- MSL VLS launch (make_vls_fx.py)'],
    'bulletclasses.lua': ['ArcadeTable[178]["TravelEfx"] = 738   -- MSL smoke trail (make_vls_fx.py)',
                          'ArcadeTable[182]["TravelEfx"] = 738   -- MSL smoke trail (make_vls_fx.py)'],
}

GAME = r'C:\BSP\BSP_Source\out\game'
BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_MSLVLSFX_20261217'
LOGS = [r'C:\BSP\Battlestation Pacifics\MOD\install_log.txt', os.path.join(GAME, r'_ultra_tools\docs\install_log.txt')]
PLAYING = r'C:\BSP\BSP_Source\tools\build\playing.py'
TAG = 'MSLVLSFX_1217'
TABLES = {os.path.join('scripts', 'datatables', 'autoload', 'effects.lua'): (EFFECTS, 'Effects[737] = -- MSL VLS launch')}   # game paths (assets\layout.tsv)
for table, lines in FIELDS.items():
    TABLES[os.path.join('scripts', 'datatables', 'classtables', 'arcade', table)] = ('\n'.join(lines), lines[0])   # arcade: the realistic tables have no Burke
PARTICLES = {os.path.join('particles', 'msl_vls_flame.pes'): FLAME, os.path.join('particles', 'msl_vls_smoke.pes'): SMOKE_CLOUD}

def md5(data): return hashlib.md5(data).hexdigest().upper()

def appended(old, text, marker):
    """the table with our lines at its end, or None when they are there already (bytes in, bytes out; latin1 keeps every byte)"""
    s = old.decode('latin1')
    if marker in s:
        return None
    nl = '\r\n' if '\r\n' in s else '\n'
    return (s.rstrip('\r\n') + nl + text.strip('\n').replace('\r\n', '\n').replace('\n', nl) + nl).encode('latin1')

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
        new = appended(open(os.path.join(GAME, rel), 'rb').read(), text, marker)
        os.makedirs(os.path.dirname(os.path.join(out, rel)), exist_ok=True)
        open(os.path.join(out, rel), 'wb').write(new if new is not None else open(os.path.join(GAME, rel), 'rb').read())
        print('staged', rel, '(already installed in the game)' if new is None else '')
    for rel, text in PARTICLES.items():
        os.makedirs(os.path.dirname(os.path.join(out, rel)), exist_ok=True)
        open(os.path.join(out, rel), 'wb').write(text.encode('ascii'))
        print('staged', rel)

def install():
    stamp = datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel, (text, marker) in TABLES.items():
        dst = os.path.join(GAME, rel)
        old = open(dst, 'rb').read()
        new = appended(old, text, marker)
        if new is None:
            lines.append('%s %s: %s already installed, not written' % (stamp, TAG, rel))
            continue
        b = os.path.join(BACKUP, rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b):
            shutil.copy2(dst, b)
        write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: + %s. %s -> %s. Backup %s. Undo: install_vls_fx.py uninstall.' % (stamp, TAG, rel, marker.split('=')[0].strip(), md5(old), md5(new), b))
    for rel, text in PARTICLES.items():
        dst = os.path.join(GAME, rel)
        data = text.encode('ascii')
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
    log(lines)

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
    for rel in PARTICLES:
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

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'stage' and len(sys.argv) == 3:
        return stage(sys.argv[2])
    if what in ('install', 'uninstall'):
        if not closed():
            sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else uninstall()
    sys.exit('usage: install_vls_fx.py stage <dir> | install | uninstall')

if __name__ == '__main__':
    main()
