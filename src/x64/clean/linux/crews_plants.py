# crews_plants.py - planted faults for the gun crew test: each one changes a line of a crew's header, the test is built with it and must say DIFF for that crew.
# Runs on the Linux host in the folder of crews.sh:  python3 clean/linux/crews_plants.py [JOBS] [NAME REGEX]      exit 0 = every plant caught
import concurrent.futures, os, re, shutil, subprocess, sys
G, A, M, W = 'gunners.h', 'artillery_crew.h', 'aiming.h', 'aa/ciws_rules.h'
PLANTS = [  # name, crew that must differ, file, text, instead
    ('error correction rate', 'light', G, 'e.yawRate = e.yaw * -0.5f;', 'e.yawRate = e.yaw * -0.4f;'),
    ('size of the error, player and computer', 'light', G, 'ofComputer ? settings()->errorAgainstComputer : settings()->errorAgainstPlayer', 'ofComputer ? settings()->errorAgainstPlayer : settings()->errorAgainstComputer'),
    ('better crews correct sooner', 'light', G, 'ramp(0.0f, 1.0f, 6.0f, 0.2f,', 'ramp(0.0f, 1.0f, 5.0f, 0.2f,'),
    ('low aim halved', 'light', G, 'wanted.pitch *= 0.5f;', 'wanted.pitch *= 1.0f;'),
    ('fires within 5 degrees', 'light', G, '< 5.0f * kDegree;', '< 6.0f * kDegree;'),
    ('over the waves', 'naval', G, 'constexpr float kLow = -0.02f;', 'constexpr float kLow = -0.03f;'),
    ('new error after a shot', 'naval', G, 'gun->lastShotTime > crew->errorSince', 'gun->lastShotTime < crew->errorSince'),
    ('nearest range', 'naval', G, 'aim.distance > shell->minRange && ', ''),
    ('captain forbids the guns', 'naval', G, 'trigger(gun, inRange && onTarget && !isLocked(gun, kLockGuns));', 'trigger(gun, inRange && onTarget);'),
    ('extra lead per km', 'naval', M, 's->leadExtraTimePerKm * reach', 's->leadExtraTimePerKm * 0.5f * reach'),
    ('correction walks 30 m/s', 'artillery', A, 'kCorrectionSpeed = 30.0f', 'kCorrectionSpeed = 25.0f'),
    ('error glides the right way', 'artillery', A, 'ramp(0.0f, crew->errorTo.yaw, crew->errorTime, crew->errorFrom.yaw,', 'ramp(0.0f, crew->errorFrom.yaw, crew->errorTime, crew->errorTo.yaw,'),
    ('flight time on the arc', 'artillery', A, 'arcSine(part) * 0.5f', 'arcSine(part)'),
    ('time factor of the shell', 'artillery', A, ' * shell->timeFactor);', ');'),
    ('the target is led flat', 'artillery', A, 'flat(velocityOf(target))', 'velocityOf(target)'),
    ('on target = 0.1 degree', 'artillery', A, 'kOnTarget = 0.00174532933f', 'kOnTarget = 0.00074532933f'),
    ('delay before the shot', 'artillery', A, 'crew->fireDelay -= dt;', ''),
    ('which lock counts', 'artillery', A, 'kind == kTorpedoShot ? kLockTorpedoes : kLockArtillery', 'kLockArtillery'),
    ('a place has no correction', 'artillery', A, 'crew->corrected = *noVelocity();', ''),
    ('out of reach', 'artillery', A, '<= 1.0f) lay(crew, point);', '<= 1.2f) lay(crew, point);'),
    ('accepts: the low arc', 'artillery crew accepts', A, 'gravityArc(crew->unit->parent, &to, &from, gun->ammunition->shot->speed, &wanted.pitch', 'gravityArc(crew->unit->parent, &from, &to, gun->ammunition->shot->speed, &wanted.pitch'),
    ('accepts: the sectors of the mount', 'artillery crew accepts', A, ' && canReach(gun, wanted);', ';'),
    ('accepts: the line of fire', 'artillery crew accepts', A, 'bears && mayShootAt(gun, target)', 'bears'),
    ('depth charge clearance', 'depth', G, '- weapon_ranges::depthChargeClearance)', ')'),
    ('stop firing beyond 9 degrees', 'spot', G, 'off <= 9.0f * kDegree', 'off <= 7.0f * kDegree'),
    ('ciws: runs at all', 'ciws', G, 'if (gun != nullptr && aafire::settings().ciws && isCiwsGun(gun)) {', 'if (false) {'),
    ('ciws: leaves our own missiles alone', 'ciws', G, '|| !areHostile(crew->side, m.side)) continue;', ') continue;'),
    ('ciws: only living enemies', 'ciws', G, ' || !areHostile(crew->side, other->side)) continue;', ') continue;'),
    ('ciws: the dead are gone', 'ciws', G, 'if (other == nullptr || other->dead != 0 || ', 'if (other == nullptr || '),
    ('ciws: fires only in reach', 'ciws', G, '&& mayTake && distance < reach &&', '&& mayTake &&'),
    ('ciws: turns on what is far', 'ciws', W, 'float track = 3.0f;', 'float track = 0.9f;'),
    ('ciws: does not look past its radar', 'ciws', W, 'float track = 3.0f;', 'float track = 9.0f;'),
    ('ciws: waits after a new target', 'ciws', W, '|| now - m.since < settle ||', '||'),
    ('ciws: the captain forbids the guns', 'ciws', G, 'distance < reach && !isLocked(gun, kLockGuns)', 'distance < reach'),
    ('ciws: what flies away is no target', 'ciws', W, 'return speed > 20.0f && d > 1.0f && ', 'return false && '),
    ('ciws: missiles before planes', 'ciws', W, 'return {kMissileAtUs, ', 'return {kFar, '),
    ('ciws: only in its free sector', 'ciws', G, 'if (!sectorsAllow(sectors, wrapped(a.yaw), wrapped(a.pitch), kMayFire)) return;', ''),
    ('ciws: goes to rest', 'ciws', G, '} else if (ciws::rests(mount, rules, now)) {', '} else if (false) {'),
    ('ciws: a Phalanx leaves boats alone', 'ciws', W, '(t.boat && !w.boats) || ', ''),
    ('ciws: a 30 mm fires at boats', 'ciws', W, 'Weapon{2000, true}', 'Weapon{2000, false}'),
    ('ciws: turns by itself', 'ciws', G, 'const bool turned = setTarget(gun, wanted);', 'const bool turned = true;'),
]
S = 'sight/sight.cpp'
PLANTS += [  # the line of fire of [ddshore], held against what sight_test.cpp writes down
    ('shore: on at all', 'shore', S, 'if (!ddshore::settings().enabled || ', 'if (true || '),
    ('shore: only dual-purpose guns', 'shore', S, 'gun->cls->category != kDualPurpose || ', ''),
    ('shore: only targets on land', 'shore', S, '|| !ddshore::isOnLand([target](s32 kind) { return target->isKindOf(kind); })', ''),
    ('shore: a hill stops it', 'shore', S, 'if (!ddshore::shellClears(', 'if (false && !ddshore::shellClears('),
    ('shore: a friend stops it', 'shore', S, 'if (isFriendBetween(static_cast', 'if (false && isFriendBetween(static_cast'),
    ('shore: off = the exe', 'isLineFree', S, 'if (!ddshore::settings().enabled || ', 'if ('),
]
jobs = int(sys.argv[1]) if len(sys.argv) > 1 else 4
if len(sys.argv) > 2: PLANTS = [p for p in PLANTS if re.search(sys.argv[2], p[0])]
R = os.environ.get('ORA', '../fn_ora_big'); HERE = os.path.basename(os.getcwd())
make = subprocess.run(['make', '-n', '-B', '-f', 'clean/linux/crews.mk', 'R=' + R, 'crews'], capture_output=True, text=True).stdout.split('\n')
compiles = {s: next(l for l in make if 'clean/' + s in l and l.startswith('g++')) for s in ('tests/writer/crews_test.cpp', 'own/weapons/sight/sight.cpp')}; link = next(l for l in make if '-Wl,-Ttext-segment' in l)
def build(command):                                                         # pctest's g++ and ld die now and then of a segmentation fault, each time elsewhere: again then
    for _ in range(4):
        r = subprocess.run(command, shell=True, capture_output=True, text=True)
        if r.returncode == 0 or not re.search(r'internal compiler error|signal 11|Segmentation fault', r.stderr): break
    return r
def one(item):
    i, (name, crew, file, old, new) = item
    d = 'plants/%d' % i; shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/own')
    shutil.copytree('clean/own/weapons', d + '/own/weapons')                # copy2 keeps the times: #pragma once knows the unchanged files again
    for f in os.listdir('clean/own'):                                       # the rest of own/ beside it, for the relative includes
        if f != 'weapons': os.symlink(os.path.abspath('clean/own/' + f), d + '/own/' + f)
    path = d + '/own/weapons/' + file; text = open(path, encoding='utf-8').read()
    if text.count(old) != 1: return name, 'INFRA: the text to change is there %d times' % text.count(old)
    open(path, 'w', encoding='utf-8').write(text.replace(old, new))
    unit = 'own/weapons/' + S if file == S else 'tests/writer/crews_test.cpp'  # a header is compiled into the test, sight.cpp is a unit of its own
    source = path if file == S else 'clean/' + unit
    c = re.sub(r'-c clean/%s -o \S+' % re.escape(unit), '-MF %s/t.d -c %s -o %s/t.o' % (d, source, d), compiles[unit]).replace('-Iclean ', '-I%s -Iclean ' % d, 1).replace(' -O2 ', ' -O1 ')
    r = build(c)
    if r.returncode: return name, 'INFRA: does not compile: ' + r.stderr[:300]
    rsp = open('o/crews.rsp').read().replace('o/' + unit.replace('/', '_')[:-4] + '.o', d + '/t.o'); open(d + '/link.rsp', 'w').write(rsp)
    l = link.replace('-o ../%s/crews ' % HERE, '-o ../%s/%s/crews ' % (HERE, d)).replace('@../%s/o/crews.rsp' % HERE, '@../%s/%s/link.rsp' % (HERE, d))
    r = build(l)
    if r.returncode: return name, 'INFRA: does not link: ' + r.stderr[-300:]
    env = dict(os.environ, ROUNDS=os.environ.get('ROUNDS', '1500'))
    if crew == 'ciws': env['CIWS'] = '1'
    if crew == 'shore': env['DDSHORE'] = '1'
    ask = {'ciws': ['ciws'], 'shore': ['shore'], 'isLineFree': ['sight', 'isLineFree']}.get(crew, ['crews', crew])
    out = subprocess.run(['setarch', '-R', d + '/crews'] + ask, capture_output=True, text=True, env=env, timeout=300).stdout
    os.remove(d + '/crews')
    line = r'^(%s)\s.*?(\d+) rounds(?:, (\d+) differ)?'
    m = re.search(line % 'DIFF', out, re.M) or re.search(line % 'equal|NOCASE', out, re.M)
    return name, 'caught (%s of %s)' % (m[3], m[2]) if m and m[1] == 'DIFF' else 'MISSED: ' + out[:200]
bad = 0
with concurrent.futures.ThreadPoolExecutor(jobs) as pool:
    for name, verdict in pool.map(one, enumerate(PLANTS)):
        ok = verdict.startswith('caught'); bad += not ok; print('%-42s %s' % (name, verdict), flush=True)
print('PLANTS %s: %d of %d caught' % ('PASS' if not bad else 'FAIL', len(PLANTS) - bad, len(PLANTS)))
sys.exit(bad != 0)
