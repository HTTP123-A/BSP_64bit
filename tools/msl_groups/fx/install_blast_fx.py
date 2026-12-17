# install_blast_fx.py - MSLBLASTFX_1217: the missiles' own explosions (owner 17/12 on B10.50: "the missile explosion looks dull; make the fire
# brighter and more vivid: a hotter core, a short bright flash, more saturated orange/yellow"), installed as game data in place like
# install_vls_fx.py (same helpers, same backup / log / playing.py rules):
#   python -B tools/msl_groups/fx/install_blast_fx.py stage <empty dir>   writes the changed files there from out\game (no game write)
#   python -B tools/msl_groups/fx/install_blast_fx.py install             only when playing.py says 1 (game closed): backup, write in place, both logs
#   python -B tools/msl_groups/fx/install_blast_fx.py uninstall           only when closed: every touched file back from the backup, new .pes moved out
# Own slots, nothing borrowed: until now the missile rounds used the Ohka's rows (165 ExplosionKamikazeArmour, 160 water, 71 building). Every row
# hangs on a field of the missile rounds' classes, so the game loads it with the class (an effect made in the middle of a battle ends the game):
#   particles\msl_blast_fire.pes   white-hot flash (0.3 s), saturated orange fireball (~18 m, 1.1 s) with a yellow core, sparks, dark smoke column
#   particles\msl_air_burst.pes    the same flash and fireball, smaller, a grey smoke puff that hangs in the air, sparks (no debris)
#   Effects[739] MslBlastShip   = kamikaze blast sound + stock debris (explosion_big_onwater_main.pes) + msl_blast_fire + shake  -> ExplArmorEfx,
#                                 ExplLightArmorEfx (also what the C++ fuze shows on a hit: msl_step.h MissileFuze -> ShotHost::Blast)
#   Effects[740] MslBlastWater  = big water impact sound + torpedo splash + msl_blast_fire + shake                               -> ExplWaterEfx
#   Effects[741] MslBlastGround = kamikaze blast sound + stock building blast + msl_blast_fire + shake                           -> ExplGroundEfx
#   Effects[742] MslAirBurst    = kamikaze blast sound + msl_air_burst                                                          -> ExplAirEfx
#                                 (a missile that lost its target climbs to 150 m and bursts: msl_step.h LostClimb -> ShotHost::Burst)
# Rounds: 176 Harpoon, 178 Tomahawk, 182 Standard (Burke), 184 P-1000, 186 YJ-18, 188 P-700, 198 5V55R (arcade tables; realistic has none).
import os, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import install_vls_fx as vls                                              # particle / emitter / system writers, backup + log helpers
from install_vls_fx import particle, emitter, system, FIRE, GLOW, SMOKE

WHITE_HOT, ORANGE, YELLOW, SPARK = (1.0, 0.97, 0.85), (1.0, 0.52, 0.10), (1.0, 0.80, 0.28), (1.0, 0.72, 0.30)
SMOKE_DARK, SMOKE_GREY = (0.24, 0.22, 0.21), (0.55, 0.54, 0.52)

def blast(scale, smoke_colour, smoke_life, smoke_up):
    s = scale
    return system([
        emitter('flash', 1.0 * s, 0.12, 120.0, [                           # the white-hot core: big, short, additive
            particle('core', GLOW, 'Additive', 0.3, [(0, 8.0 * s), (100, 30.0 * s)], [(0, 1.0), (100, 0.0)], WHITE_HOT, 0.0, 0.0)]),
        emitter('fireball', 3.0 * s, 0.35, 160.0, [                        # saturated orange, rolls out and up
            particle('fire', FIRE, 'Additive', 1.1, [(0, 6.0 * s), (35, 18.0 * s), (100, 14.0 * s)], [(0, 0.0), (8, 1.0), (60, 0.8), (100, 0.0)],
                     ORANGE, 14.0 * s, 8.0 * s, anim=(0, 12, 1.0)),
            particle('hot', FIRE, 'Additive', 0.6, [(0, 4.0 * s), (100, 10.0 * s)], [(0, 1.0), (70, 0.9), (100, 0.0)], YELLOW, 6.0 * s, 4.0 * s,
                     anim=(0, 12, 1.5))]),
        emitter('sparks', 1.0 * s, 0.3, 60.0, [                            # embers thrown out
            particle('spark', GLOW, 'Additive', 1.2, [(0, 0.6), (100, 0.2)], [(0, 1.0), (100, 0.0)], SPARK, 45.0 * s, 25.0 * s)]),
        emitter('smoke', 4.0 * s, 0.8, 30.0, [                             # what is left: rises and drifts
            particle('smoke', SMOKE, 'Alpha', smoke_life, [(0, 6.0 * s), (30, 18.0 * s), (100, 30.0 * s)], [(0, 0.0), (15, 0.8), (70, 0.5), (100, 0.0)],
                     smoke_colour, 3.0 * s, smoke_up, wind=1.2, anim=(0, 23, 7.0), rnd_life=30.0)]),
    ], 30.0 * s, sort=0)

FIRE_PES = blast(1.0, SMOKE_DARK, 6.0, 6.0)
AIR_PES = blast(0.7, SMOKE_GREY, 4.0, 1.0)

SOUND_BLAST = '"planes.fev:planes/explosion/explosionkamikaze/explosion_kamikaze"'
SOUND_WATER = '"planes.fev:planes/impact/impactbigwater/impact_big_water"'
def sound(sample):
    return '{ ["Autostart"] = true, ["Category"] = "3DEffect", ["Persistent"] = false, ["PitchRnd"] = 0.1, ["Sample"] = %s, ["SoundType"] = "AirSpecial", ["Type"] = "Sound", }' % sample
def pes(name):
    return '{ ["Autostart"] = true, ["Particle"] = "%s", ["Type"] = "Particle", }' % name
def shake(radius):
    return '{ ["Autostart"] = true, ["Persistent"] = false, ["Radius"] = %d, ["Strength"] = 0.5, ["Type"] = "Shake", }' % radius
RUMBLE = '{ ["Autostart"] = true, ["PowerType"] = 1, ["Radius"] = 400, ["StartMagnitude"] = 1, ["TimeTotal"] = 0.5, ["Type"] = "SlopeRumble", }'

def row(number, name, comment, parts):
    lines = ['Effects[%d] = -- %s (install_blast_fx.py)' % (number, comment), '{']
    lines += ['\t[%d] = %s,' % (i + 1, p) for i, p in enumerate(parts)]
    lines += ['\t["Comment"] = "%s",' % comment, '\t["Name"] = "%s",' % name, '\t["Type"] = "Effect",', '}']
    return '\n'.join(lines)

EFFECTS = '\n'.join([
    row(739, 'MslBlastShip', 'MSL blast on a ship', [sound(SOUND_BLAST), pes('explosion_big_onwater_main.pes'), pes('msl_blast_fire.pes'), shake(200), RUMBLE]),
    row(740, 'MslBlastWater', 'MSL blast on the water', [sound(SOUND_WATER), pes('splash_torpedo_main.pes'), pes('msl_blast_fire.pes'), shake(100)]),
    row(741, 'MslBlastGround', 'MSL blast on the ground', [sound(SOUND_BLAST), pes('explosion_building_large.pes'), pes('msl_blast_fire.pes'), shake(100), RUMBLE]),
    row(742, 'MslAirBurst', 'MSL air burst', [sound(SOUND_BLAST), pes('msl_air_burst.pes')]),
]) + '\n'

ROUNDS = [176, 178, 182, 184, 186, 188, 198]
FIELDS = [('ExplArmorEfx', 739), ('ExplLightArmorEfx', 739), ('ExplWaterEfx', 740), ('ExplGroundEfx', 741), ('ExplAirEfx', 742)]
BULLETS = '\n'.join('ArcadeTable[%d]["%s"] = %d   -- MSL own blast (install_blast_fx.py)' % (r, f, e) for r in ROUNDS for f, e in FIELDS)

TAG = 'MSLBLASTFX_1217'
vls.TAG = TAG
vls.BACKUP = r'C:\BSP\Battlestation Pacifics\MOD\_backup_KK_original\pre_MSLBLASTFX_20261217'
vls.TABLES = {
    os.path.join('scripts', 'datatables', 'autoload', 'effects.lua'): (EFFECTS, 'Effects[739] = -- MSL blast on a ship'),
    os.path.join('scripts', 'datatables', 'classtables', 'arcade', 'bulletclasses.lua'): (BULLETS, BULLETS.split('\n')[0]),
}
vls.PARTICLES = {os.path.join('particles', 'msl_blast_fire.pes'): FIRE_PES, os.path.join('particles', 'msl_air_burst.pes'): AIR_PES}

def install():                                                              # install_vls_fx.install with this tool's rows and last log line
    stamp = vls.datetime.datetime.now().strftime('%Y-%m-%d %H:%M')
    lines = []
    for rel, (text, marker) in vls.TABLES.items():
        dst = os.path.join(vls.GAME, rel)
        old = open(dst, 'rb').read()
        new = vls.appended(old, text, marker)
        if new is None:
            lines.append('%s %s: %s already installed, not written' % (stamp, TAG, rel))
            continue
        b = os.path.join(vls.BACKUP, rel)
        os.makedirs(os.path.dirname(b), exist_ok=True)
        if not os.path.exists(b):
            vls.shutil.copy2(dst, b)
        vls.write_in_place(dst, new)
        lines.append('%s %s (CHUA THU): %s: + %s. %s -> %s. Backup %s. Undo: install_blast_fx.py uninstall.' % (stamp, TAG, rel, marker.split('=')[0].strip(), vls.md5(old), vls.md5(new), b))
    for rel, text in vls.PARTICLES.items():
        dst = os.path.join(vls.GAME, rel)
        data = text.encode('ascii')
        if os.path.exists(dst):
            b = os.path.join(vls.BACKUP, rel)
            os.makedirs(os.path.dirname(b), exist_ok=True)
            if not os.path.exists(b):
                vls.shutil.copy2(dst, b)
            vls.write_in_place(dst, data)
        else:
            open(dst, 'wb').write(data)
        lines.append('%s %s (CHUA THU): %s written (new particle file, %s).' % (stamp, TAG, rel, vls.md5(data)))
    lines.append('%s %s: Effects[739..742] MslBlastShip / MslBlastWater / MslBlastGround / MslAirBurst -> ExplArmorEfx, ExplLightArmorEfx, '
                 'ExplWaterEfx, ExplGroundEfx, ExplAirEfx of rounds %s. The C++ fuze / air burst show them from mslctl (salvo plan commit) on; '
                 'older DLLs show them only on a direct hit. Source tools/msl_groups/fx/install_blast_fx.py.' % (stamp, TAG, ', '.join(map(str, ROUNDS))))
    vls.log(lines)

def main():
    what = sys.argv[1] if len(sys.argv) > 1 else ''
    if what == 'stage' and len(sys.argv) == 3:
        return vls.stage(sys.argv[2])
    if what in ('install', 'uninstall'):
        if not vls.closed():
            sys.exit('%s: the game runs (playing.py is not 1): nothing written' % TAG)
        return install() if what == 'install' else vls.uninstall()
    sys.exit('usage: install_blast_fx.py stage <dir> | install | uninstall')

if __name__ == '__main__':
    main()
