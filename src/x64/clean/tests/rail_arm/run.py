# run.py - builds and runs the offline test of the arm launcher (own/weapons/missiles/rail_arm.h), then the same test against planted copies of
# rail_arm.h, each of which must FAIL (the test would catch that fault).
#   python -B src/x64/clean/tests/rail_arm/run.py      no game, no install
import os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
SRC = os.path.join(C, 'own', 'weapons', 'missiles')
# fault -> (text in rail_arm.h, planted text)
PLANTS = {
    'the missile leaves abeam whatever the arm was told (the old row of the Harpoon)': ('return {b, std::fmax(kLowestDeg, seen)}; }', 'return {b < 0.0f ? -90.0f : 90.0f, std::fmax(kLowestDeg, seen)}; }'),
    'fired before the arm is there': ('        d.fire = std::fabs(turnTo(s.now.yaw, d.to.yaw)) <= kThereDeg && std::fabs(d.to.pitch - s.now.pitch) <= kThereDeg;', '        d.fire = true;'),
    'no blocked sector': ('constexpr float kSectorDeg = 145.0f;', 'constexpr float kSectorDeg = 180.0f;'),
    'no loading time': ('a.sinceShot >= loadedAt - kRiseSeconds)', 'a.sinceShot >= 0.0f * loadedAt)'),
    'the missile stays on the rail after its shot': ('        a.onRail = 0;\n        a.below = 1.0f;\n        a.sinceShot', '        a.sinceShot'),
    'a second order is lost': ('    if (a.count > 0) --a.count;', '    a.count = 0;'),
    'an order outlives its target': ('(!s.targetLives || ', '(false || '),
    'a refused shot costs the missile': ('    } else enter(a, State::Return);\n    dropFirst(a);', '    } else { a.onRail = 0; enter(a, State::Return); }\n    dropFirst(a);'),
    'a second press while the order runs': ('    case State::Aim: return cycleOf(a.orders[0].vehicle);', '    case State::Aim: return 0.0f;'),
    'the HUD counts the wrong seconds': ('(1.0f - a.below) * kRiseSeconds + kSwapPauseSeconds + kRiseSeconds', '(1.0f - a.below) * kRiseSeconds + kSwapPauseSeconds'),
    'the arm swings from side to side astern': ('if (side == 0 || off < kSideKeptDeg)', 'if (true)'),
    'the choice does not fetch the missile': ('    if (s.chosen != 0 && ', '    if (s.chosen < 0 && '),
}
# where the game calls it: file -> (function, line). turret::step runs in every picture again from the last fixed step: there the seconds counted several times
def sites(read):
    bad = []
    def body(rel, head):
        t = read(rel); a = t.index(head); return t[a:t.index('\n}\n', a)]
    if 'rail_arms::drive(gun, dt);' not in body('gun.h', 'inline void __fastcall step(uint32_t* tickPart'): bad.append('gun.h step (the fixed step) does not drive the arm')
    if 'rail_arms::drive' in read('turret.h'): bad.append('turret.h drives the arm: its step runs in every picture')
    if 'rail_arms::takes(gun' not in body('gun_fire.h', 'inline void __fastcall fire(Gun* gun'): bad.append('gun_fire.h fire does not ask the arm')
    if 'rail_arms::showFor(gun, dt);' not in read('gun.h'): bad.append('gun.h updateBarrels does not show the missile')
    for head in ('inline bool wantsToFire(const SpotCrew* crew', 'inline void __fastcall shellCrewStep(ShellCrew* crew'):   # the crews a launcher can have (gun.h kCrewOf)
        if 'rail_arms::isAimedFor(' not in body('gunners.h', head): bad.append('gunners.h ' + head.split('(')[0].split()[-1] + ' waits until the arm points at the target: it never does before the order')
    for rel, name in (('missiles/rail_arm_nodes.h', '"rail arms"'), ('missiles/vls_lid_nodes.h', '"missile lids"')):   # nodes of the finished mission: read by the first picture of the next one
        if 'mission_end::Registered kMissionEnd(' + name not in read(rel) or 'lastNow' in read(rel): bad.append(rel + ' is not cleared at the mission end')
    return bad
def sites_test():
    read = lambda rel: open(os.path.join(C, 'own', 'weapons', rel), encoding='utf-8').read()
    bad = sites(read)
    if bad: print('FAIL ' + '; '.join(bad)); return 1
    line = '    rail_arms::drive(gun, dt);'
    planted = lambda rel: read(rel).replace(line, '') if rel == 'gun.h' else read(rel).replace('    Gun* const gun = gunOf(tickPart);', '    Gun* const gun = gunOf(tickPart);\n' + line, 1) if rel == 'turret.h' else read(rel)
    if len(sites(planted)) != 2: print('plant "driven in every picture": NOT CAUGHT'); return 1
    print('plant "driven in every picture": caught')
    planted = lambda rel: read(rel).replace('rail_arms::isAimedFor(gun, onTarget)', 'onTarget')
    if len(sites(planted)) != 1: print('plant "the crew waits for the arm": NOT CAUGHT'); return 1
    print('plant "the crew waits for the arm": caught')
    planted = lambda rel: read(rel).replace('mission_end::Registered', 'mission_end::Nobody') if rel.startswith('missiles/') else read(rel)
    if len(sites(planted)) != 2: print('plant "kept over the mission end": NOT CAUGHT'); return 1
    print('plant "kept over the mission end": caught'); return 0
def build(name, include):
    out = os.path.join(C, 'obj', 't', 'rail_arm', name); os.makedirs(out, exist_ok=True)
    exe = os.path.join(out, 'rail_arm_test.exe')
    flags = ['/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', '/WX']
    r = subprocess.run([toolchain.tool('cl.exe')] + flags + ['/I' + include, '/Fo' + out + '\\', '/Fe' + exe, os.path.join(HERE, 'rail_arm_test.cpp')],
                       env=toolchain.env(), capture_output=True)
    if r.returncode: print(r.stdout.decode('mbcs', 'replace')[-3000:]); return None
    return exe
def main():
    if sites_test(): return 1
    exe = build('real', SRC)
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: return r.returncode
    text = open(os.path.join(SRC, 'rail_arm.h'), encoding='utf-8').read()
    for i, (fault, (good, planted)) in enumerate(PLANTS.items()):
        assert text.count(good) == 1, 'plant %r: its line is not in rail_arm.h any more' % fault
        d = os.path.join(C, 'obj', 't', 'rail_arm', 'plant%d' % i); os.makedirs(d, exist_ok=True)
        open(os.path.join(d, 'rail_arm.h'), 'w', encoding='utf-8').write(text.replace(good, planted))
        pexe = build('plant%d_bin' % i, d)
        if not pexe: return 1
        try:
            p = subprocess.run([pexe], capture_output=True, text=True, timeout=20)
            caught, why = p.returncode != 0, next((l for l in p.stdout.splitlines() if l.startswith('FAIL')), 'exit %d' % p.returncode)
        except subprocess.TimeoutExpired:
            caught, why = True, 'no end within 20 s'
        print('plant "%s": %s' % (fault, 'caught (%s)' % why if caught else 'NOT CAUGHT'))
        if not caught: return 1
    print('rail_arm: PASS, %d plants caught' % len(PLANTS))
    return 0
if __name__ == '__main__':
    sys.exit(main())
