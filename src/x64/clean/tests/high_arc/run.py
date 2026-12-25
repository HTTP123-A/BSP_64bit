# run.py - offline test of [scale_fire] high_arc (own/weapons/shots/high_arc.h, own/weapons/gun_path.h): guns that shoot over a hill. No game, no install.
#   python -B src/x64/clean/tests/high_arc/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/high_arc/run.py --plant    the test, then every plant must fail
# Part 1 (the game's exe): who lays a gun by 955630 Gun_SolveGravityArc. gun_path.h reads the gun from the place it is given, so a caller nobody has looked
#   at must not appear. Read from BSP_GAME_EXE (default assets/ref/bsp_hybrid.exe).
# Part 2 (rule, high_arc_test.cpp): a made-up coast; the way is chosen, the shell flown against the ground; the mounts of the data (tests/scale_fire/mounts.tsv).
#   Each plant is a fault in a copy of the header; the test built with it must fail.
# Part 3: the game code uses the rule (WIRING); every place taken out once must be seen.   Windows: MSVC. Linux: g++ (CXX).
import os, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WINDOWS = os.name == 'nt'
if WINDOWS: sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
MOUNTS = os.path.join(os.path.dirname(HERE), 'scale_fire', 'mounts.tsv')
ARC = 0x955630
CALLERS = {0x5476EB, 0x6DEFA8, 0x6DFAD4, 0x85B8DE, 0x95A0AA, 0x95A4E3}       # state of the sight, crew accepts, crew lays, CanBearAtRange (no unit), the player's aim x 2
HA, FF, HUD = 'own/weapons/shots/high_arc.h', 'own/weapons/shots/flat_fire.h', 'own/menu/hud_aim.h'
PLANTS = [                                       # name, header, text, instead
    ('held at the elevation of flat water', HA, 'return sight + flat_fire::clampedPitch(flat_fire::repitched(pitch - sight, aimSpeed, shellSpeed), shellSpeed, shellRange);',
     'return sight * 0.0f + flat_fire::clampedPitch(flat_fire::repitched(pitch, aimSpeed, shellSpeed), shellSpeed, shellRange);'),
    ('the Range is no limit', HA, 'return sight + flat_fire::clampedPitch(flat_fire::repitched(pitch - sight, aimSpeed, shellSpeed), shellSpeed, shellRange);',
     'return sight + flat_fire::repitched(pitch - sight, aimSpeed, shellSpeed) + 0.0f * shellRange;'),
    ('hill does not count', HA, '> shell) return false;', '> shell) height = 0.0;'),
    ('shell flies straight', HA, 'return a.slope * s - a.bend * s * s;', 'return a.slope * s - 0.0 * a.bend;'),
    ('always thrown', HA, 'if (clears(ground, from, to, arc, wasUp ? kSteady : 0.0) && free(arc, way)) return choice(Way::kLow, arc);', '(void)wasUp;'),
    ('thrown by the low root', HA, 'if (other(throwSpeed(gun.range), true))', 'if (other(throwSpeed(gun.range), false))'),
    ('thrown at the full speed', HA, 'if (other(throwSpeed(gun.range), true))', 'if (other(gun.speed * 0.999, true))'),
    ('the mount does not count', HA, '&& reaches(std::atan(arc.slope))', '&& (reaches(std::atan(arc.slope)) || true)'),
    ('thrown into the wall', HA, '&& clears(ground, from, to, arc, 0.0) && free(arc, way);', '&& free(arc, way);'),
    ('friends do not count for the low arc', HA, 'kSteady : 0.0) && free(arc, way)) return', 'kSteady : 0.0)) return'),
    ('friends do not count for the thrown shell', HA, 'arc, 0.0) && free(arc, way);', 'arc, 0.0);'),
    ('every gun has a reduced charge', HA, 'if (gun.canReduce) for (const double share : kChargeShares) if (other(', 'for (const double share : kChargeShares) if (other('),
    ('no reduced charge at all', HA, 'if (gun.canReduce) for (const double share : kChargeShares) if (other(', 'if (gun.speed < 0) for (const double share : kChargeShares) if (other('),
    ('swings at the edge', HA, 'kSteady = 6.0', 'kSteady = 0.0'),
    ('never comes down again', HA, 'kSteady = 6.0', 'kSteady = 60.0'),
    ('each fold lifts the gun', HA, 'kClearance = 3.0, kClearanceGrows = 0.01', 'kClearance = 30.0, kClearanceGrows = 0.5'),
    ('the barrel does not decide', HA, 'if (off < gap)', 'if (off > gap || gap > 1e8)'),
    ('the barrel knows no throw', HA, 'if (laid == Way::kHigh) look(', 'if (laid == Way::kNone) look('),
    ('thrown though laid low', HA, 'if (laid == Way::kHigh) look(laid, laidSpeed, true);', 'look(Way::kHigh, throwSpeed(gun.range), true);'),
    ('the barrel picks the charge', HA, 'if (laid == Way::kReduced) { look(laid, laidSpeed, false); return best; }', 'if (laid == Way::kReduced) look(laid, laidSpeed, false);'),
    ('steps over a ridge', HA, 'kSteepest = 1.5', 'kSteepest = 0.02'),
    ('looks at every metre', HA, 'kStep = 40.0, kNearStep = 10.0', 'kStep = 1.0, kNearStep = 1.0'),
    ('looks in short steps high up', HA, 'std::fmax((shell - height) / (kSteepest + falls), way - s > kNear ? kStep : kNearStep)', 'way - s > kNear ? kStep : kNearStep'),
    ('the lead of a ship is land', HUD, 'return g_lead.is && g_lead.x == x', 'return false && g_lead.x == x'),
    ('every place is a lead', HUD, 'return g_lead.is && g_lead.x == x', 'return g_lead.x == x'),
    ('the time of the way on the ground', HA, 'return way * std::sqrt(1.0 + a.slope * a.slope) / a.speed;', 'return way / a.speed;'),
]
GP, W = 'own/weapons/gun_path.h', 'own/weapons/'
WIRING = [                                       # the places of the game code that use the rule
    (W + 'aiming.h', ['gun_path::decides(unit, target, gun, asker, &over)', 'layingArc(unit, target, gun, speed, pitch, yaw, gun_path::Asker::kSight);', 'if (over.way == gun_path::Way::kNone) reaches = false;', 'else if (over.way != gun_path::Way::kLow) a.pitch = static_cast<float>(over.pitch);']),
    (W + 'shell_fire.h', ['gun_path::launchOver(gun, aimed, normal, fired, &over)', 'launchSpeed = over.speed;', 'pitch = ff::clampedPitch(pitch, fired->speed, fired->range);']),
    (W + 'gun_fire.h', ['shell_fire::shotFor(gun, line, launchSpeed);', 'shot->velocity = shot->velocity * (launchSpeed / fired->speed);']),
    (W + 'artillery_crew.h', ['if (looksAlong) to.y += gun_path::kAboveFoot;', '(looksAlong || mayShootAt(gun, target))',
                             'gun_path::isAfloatOrFlying(target) ? gun_path::Asker::kCrewAtShip', '&wanted.pitch, &wanted.yaw, asker)', '&exact.pitch, &exact.yaw, asker);',
                             'if (!isLaid && target != nullptr && asker == gun_path::Asker::kCrew']),
    ('../../game/units/unit_entity/src/ue_aim.h', ['leads = ship;', 'leads = x != 0.0f', 'hud_aim::noteLead(leads,']),
    (W + 'scale_fire.h', ['ultra::IniInt("scale_fire", "high_arc", 0)', 'ultra::IniInt("scale_fire", "reduced_charge", 0)']),
    (GP, ['if (!isOn() || unit == nullptr || asker == Asker::kCrewAtShip) return false;', 'hud_aim::isLead(target->x, target->y, target->z)) return false;', 'if (!isFlatShell(gun->ammunition->shot) || !isOnLand(*target)) return false;',      # the sea stays as it was
          'return place.y > kLeastGround && gun::worldGround(place.x, place.z, ground) && ground > kLeastGround', 'return canReach(gun, unitAngles(', 'place.y > static_cast<float>(ground) - kDeepest',
          'return isFreeOfFriends(gun, from, to, arc, metres);', 'hud_aim::publishWay(unit,', 'if (!isOn() || !isFlatShell(normal) || !memory().laidOn(gun, gun->shotPlace, gameTime(), &laid)) return false;',
          'if (c.way != Way::kLow) { *out = {barrel, static_cast<float>(c.speed)}; return true; }', 'ha::pitchOverSight(barrel,']),
]


def callers(path):                               # E8 calls of ARC in the code section
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3C)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]; at = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    _, va, rs, rp = struct.unpack_from('<IIII', d, at + 8)
    out, i = set(), d.find(b'\xe8', rp, rp + rs)
    while i >= 0:
        a = base + va + i - rp
        if (a + 5 + struct.unpack_from('<i', d, i + 1)[0]) & 0xFFFFFFFF == ARC: out.add(a)
        i = d.find(b'\xe8', i + 1, rp + rs)
    return out


def check_callers(found):
    return ['0x%X calls Gun_SolveGravityArc and is not known: does it give the place inside the gun?' % a for a in sorted(found - CALLERS)] + \
           ['the known caller 0x%X is gone' % a for a in sorted(CALLERS - found)]


def build(name='test', plant=None):              # with a plant: the changed header in a folder that is searched first
    out = os.path.join(os.environ.get('HIGH_ARC_OUT', os.path.join(C, 'obj', 't', 'high_arc')), name); shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    exe = os.path.join(out, 'high_arc_test.exe'); inc = [C]
    if plant:
        _, header, old, new = plant
        text = open(os.path.join(C, header), encoding='utf-8').read()
        if text.count(old) != 1: print('plant text is there %d times: %s' % (text.count(old), old)); return None
        folder = os.path.join(out, 'inc', os.path.dirname(header)); os.makedirs(folder); inc.insert(0, os.path.join(out, 'inc'))
        for h in (HA, FF):                                                    # these two include each other by name
            if os.path.dirname(h) == os.path.dirname(header): shutil.copy(os.path.join(C, h), folder)
        open(os.path.join(out, 'inc', header), 'w', encoding='utf-8').write(text.replace(old, new))
    src = os.path.join(HERE, 'high_arc_test.cpp')
    if WINDOWS: cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', *([] if plant else ['/WX']), *['/I' + i for i in inc], '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    else: cmd, env = [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-Wall', '-Wextra', '-Wno-unknown-pragmas', *(['-w'] if plant else ['-Werror']), *['-I' + i for i in inc], '-o', exe, src], None
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return None
    return exe


def run(exe):
    q = subprocess.run([exe, MOUNTS], capture_output=True, text=True, timeout=60)
    return q.returncode, q.stdout.strip()


def check_wiring(read):
    return ['%s does not have: %s' % (path, t) for path, texts in WIRING for t in texts if t not in read(path)]


def main():
    path = os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.isfile(path): path = 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'
    found = callers(path)
    source = {p: open(os.path.join(C, p), encoding='utf-8', errors='replace').read() for p, _ in WIRING}
    bad = check_callers(found) + check_wiring(source.get)
    for b in bad: print('FAIL ' + b)
    exe = build()
    if exe is None: return 1
    code, text = run(exe); print(text)
    if bad or code: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    if not check_callers(found | {0x95FFFF}) or not check_callers(found - {0x5476EB}): missed.append('a new caller of 955630')
    for p, texts in WIRING:
        for t in texts:
            if not check_wiring(lambda q: source[q].replace(t, '') if q == p else source[q]): missed.append('%s without %s' % (p, t))
    def one(job):
        i, p = job; exe = build('plant%d' % i, p)
        code, text = run(exe) if exe else (0, '')
        return next((l for l in text.split('\n') if l.startswith('FAIL')), '')[5:] if code == 1 else ''
    with ThreadPoolExecutor(2) as pool:
        for p, first in zip(PLANTS, pool.map(one, enumerate(PLANTS))):
            print('plant %-42s -> %s' % (p[0], 'caught: ' + first if first else 'NOT CAUGHT'))
            if not first: missed.append(p[0])
    if missed: print('FAIL: plants not caught: ' + '; '.join(missed)); return 1
    print('high_arc: %d plants caught' % (1 + sum(len(t) for _, t in WIRING) + len(PLANTS))); return 0


if __name__ == '__main__':
    sys.exit(main())
