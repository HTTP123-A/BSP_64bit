# run.py - offline test of [ddshore] (own/ai/dd_shore.h): destroyers bombard the shore. No game, no install.
#   python -B src/x64/clean/tests/dd_shore/run.py            the test (exit 0 = all hold)
#   python -B src/x64/clean/tests/dd_shore/run.py --plant    the test, then every plant must fail
# Part 1 (data, the game's exe): the gunnery AI ranks targets per gun category from the lists at 0xE092C8 (12 categories x 97 unit kinds,
#   a kind's place in its list = its rank, 0 = never; weapons/parts/permissions.cpp rankTargets). The dual-purpose category 6
#   (LIGHTARTILLERYFLAK: every destroyer gun) must rank the shore (fort 27, headquarters 28, coast gun 69, airfield 70) and rank it after every
#   plane and every ship it ranks (air and ships first). Read from BSP_GAME_EXE (default assets/ref/bsp_hybrid.exe).
# Part 2 (rule, dd_shore_test.cpp): which guns fire at what on a made-up coast: land in and out of range and arc, behind a ridge and a hill, a friend in
#   between, flak and dual-purpose mounts, planes that attack. Each plant is a fault in a copy of the header; the test built with it must fail.
# Part 3: the game code uses the rule (the places in own/).   Windows: MSVC. Linux: g++ (CXX).
import os, shutil, struct, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WINDOWS = os.name == 'nt'
if WINDOWS: sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
TARGET_ORDERS, CATS, KINDS = 0xE092C8, 12, 97
LIGHT_ART, MEDIUM_ART, HEAVY_ART, DUAL = 2, 3, 4, 6
SHORE = (27, 28, 69, 70)                         # isKind numbers as own/ships/assault.h: fort, headquarters, coast gun, airfield
AIR = (16, 17, 18, 19, 20, 21, 22, 23)           # what the flak category 5 takes (planes, squadrons, kamikaze, missiles ...)
SHIPS = (7, 8, 9, 10, 11, 12, 13, 14)            # what the light artillery category 2 takes before the shore (ships, submarines, boats)
TABLE_PLANTS = ['dual_no_shore', 'shore_before_ships']
DD, GC = 'own/ai/dd_shore.h', 'own/ai/gunnery_candidates.h'
RULE_PLANTS = [                                  # name, header, text, instead
    ('hill does not count', DD, 'if (height + std::fmin(kClearance, kClearanceGrows * (way - s)) > from.y + s * slope - bend * s * s) return false;', ''),
    ('shell flies straight', DD, 'from.y + s * slope - bend * s * s', 'from.y + s * (to.y - from.y) / way'),
    ('high arc', DD, '(way - std::sqrt(inner))', '(way + std::sqrt(inner))'),
    ('range of the shell', DD, 'if (!(inner >= 0.0)) return false;', 'if (!(inner >= 0.0)) return true;'),
    ('no clearance', DD, 'kClearance = 3.0', 'kClearance = 0.0'),
    ('full clearance to the target', DD, 'kClearanceGrows = 0.01', 'kClearanceGrows = 9.0'),
    ('its own mound hides the battery', DD, 'kEmplacement = 75.0', 'kEmplacement = 1.0'),
    ('forts are not land', DD, 'return is(kFort) || is(kCoastGun)', 'return is(kCoastGun)'),
    ('shore before planes', DD, 'const int plane = attackers > 0', 'const int plane = attackers > 99'),
    ('every plane attacks', DD, 'return isPlane && secondsToArrive <= s.planeSeconds;', 'return isPlane;'),
    ('ships attack too', DD, 'return isPlane && secondsToArrive <= s.planeSeconds;', 'return secondsToArrive <= s.planeSeconds || !isPlane;'),
    ('planes stay behind the order', GC, 'rest.insert(rest.end(), picked.begin(), picked.end());', 'rest.insert(rest.begin(), picked.begin(), picked.end());'),
    ('trace of the first 80 only', DD, 'r->count[e].fetch_add(1);', 'if (r->count[e] < 80) r->count[e].fetch_add(1);'),
]
WIRING = [                                       # the places of the game code that use the rule
    ('own/weapons/sight/sight.cpp', ['ddshore::shellClears(ground,', 'return target && isShellWayFree(line, muzzle, target);', 'gun->cls->category != kDualPurpose']),
    ('own/ai/gunnery_step.cpp', ['c.attackers = c.candidates.putFirst(c.orders.sighted,', '::ddshore::pickTarget(count, c.attackers,', '::ddshore::report(']),
    ('own/weapons/artillery_crew.h', ['ddshore::kNoFreeLine : ddshore::kOutOfArc', 'ddshore::count(target, ddshore::kShot)']),
    ('own/weapons/gun.h', ['ddshore::count(target, ddshore::kOutOfRange)']),
]


def read_orders(path):
    d = open(path, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3C)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
    n = struct.unpack_from('<H', d, pe + 6)[0]; at = pe + 24 + struct.unpack_from('<H', d, pe + 20)[0]
    for i in range(n):
        vs, va, rs, rp = struct.unpack_from('<IIII', d, at + 40 * i + 8)
        rva = TARGET_ORDERS - base
        if va <= rva < va + vs and rva - va + CATS * KINDS * 4 <= rs:
            t = struct.unpack_from('<%di' % (CATS * KINDS), d, rp + rva - va)
            return [list(t[c * KINDS:(c + 1) * KINDS]) for c in range(CATS)]
    raise SystemExit('dd_shore: 0x%X is not in the file data of %s' % (TARGET_ORDERS, path))


def ranks(orders):                               # as permissions.cpp rankTargets: the place in the list, from 1; 0 = never
    out = []
    for row in orders:
        r = [0] * KINDS; nxt = 1
        for k in row:
            if 0 < k < KINDS: r[k] = nxt   # (row 0 holds only 97, past the kinds)
            if k: nxt += 1
        out.append(r)
    return out


def plant_table(orders, plant):
    o = [list(r) for r in orders]
    if plant == 'dual_no_shore': o[DUAL] = [k if k not in SHORE else 0 for k in o[DUAL]]
    if plant == 'shore_before_ships': o[DUAL] = [k for k in o[DUAL] if k in SHORE] + [k for k in o[DUAL] if k not in SHORE]
    return o


def check_table(orders):
    bad, r = [], ranks(orders)
    for cat in (LIGHT_ART, MEDIUM_ART, HEAVY_ART, DUAL):
        for k in SHORE:
            if not r[cat][k]: bad.append('category %d does not rank shore kind %d' % (cat, k))
    shore = [r[DUAL][k] for k in SHORE if r[DUAL][k]]
    other = [r[DUAL][k] for k in AIR + SHIPS if r[DUAL][k]]
    if shore and other and min(shore) < max(other): bad.append('category 6 ranks the shore (from %d) before a plane or ship (to %d)' % (min(shore), max(other)))
    air = [r[DUAL][k] for k in AIR if r[DUAL][k]]
    if not air: bad.append('category 6 ranks no plane')
    return bad


def build_rule(name='test', plant=None):         # with a plant: the changed header in a folder that is searched first
    out = os.path.join(os.environ.get('DD_SHORE_OUT', os.path.join(C, 'obj', 't', 'dd_shore')), name); shutil.rmtree(out, ignore_errors=True); os.makedirs(out)
    exe = os.path.join(out, 'dd_shore_test.exe'); inc = [C]
    if plant:
        _, header, old, new = plant
        text = open(os.path.join(C, header), encoding='utf-8').read()
        if text.count(old) != 1: print('plant text is there %d times: %s' % (text.count(old), old)); return None
        to = os.path.join(out, 'inc', header); os.makedirs(os.path.dirname(to)); open(to, 'w', encoding='utf-8').write(text.replace(old, new)); inc.insert(0, os.path.join(out, 'inc'))
    src = os.path.join(HERE, 'dd_shore_test.cpp')
    if WINDOWS: cmd, env = [toolchain.tool('cl.exe'), '/nologo', '/std:c++20', '/EHsc', '/O1', '/W4', *([] if plant else ['/WX']), *['/I' + i for i in inc], '/Fo' + out + '\\', '/Fe' + exe, src], toolchain.env()
    else: cmd, env = [os.environ.get('CXX', 'g++'), '-std=c++20', '-O1', '-Wall', '-Wextra', '-Wno-unknown-pragmas', *([] if plant else ['-Werror']), *['-I' + i for i in inc], '-o', exe, src], None
    r = subprocess.run(cmd, env=env, capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return None
    return exe


def check_wiring():
    bad = []
    for path, texts in WIRING:
        text = open(os.path.join(C, path), encoding='utf-8', errors='replace').read()
        bad += ['%s does not have: %s' % (path, t) for t in texts if t not in text]
    return bad


def main():
    path = os.environ.get('BSP_GAME_EXE', os.path.join(REPO, 'assets', 'ref', 'bsp_hybrid.exe'))
    if not os.path.isfile(path): path = 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe'
    orders = read_orders(path)
    bad = check_table(orders) + check_wiring()
    r = ranks(orders)
    print('dd_shore table: category 6 ranks planes %s, ships %s, shore %s' % (
        sorted(r[DUAL][k] for k in AIR if r[DUAL][k]), sorted(r[DUAL][k] for k in SHIPS if r[DUAL][k]),
        [r[DUAL][k] for k in SHORE]))
    for b in bad: print('FAIL ' + b)
    exe = build_rule()
    if exe is None: return 1
    q = subprocess.run([exe], capture_output=True, text=True); print(q.stdout.strip())
    if bad or q.returncode: return 1
    if '--plant' not in sys.argv: return 0
    missed = []
    for p in TABLE_PLANTS:
        caught = bool(check_table(plant_table(orders, p)))
        print('plant %-20s -> %s' % (p, 'caught' if caught else 'NOT CAUGHT'))
        if not caught: missed.append(p)
    for i, p in enumerate(RULE_PLANTS):
        exe = build_rule('plant%d' % i, p)
        q = subprocess.run([exe], capture_output=True, text=True) if exe else None
        first = next((l for l in q.stdout.split('\n') if l.startswith('FAIL')), '') if q else ''
        ok = q is not None and q.returncode == 1 and bool(first)
        print('plant %-34s -> %s' % (p[0], 'caught: ' + first[5:] if ok else 'NOT CAUGHT'))
        if not ok: missed.append(p[0])
    if missed: print('FAIL: plants not caught: ' + ' '.join(missed)); return 1
    print('dd_shore: %d plants caught' % (len(TABLE_PLANTS) + len(RULE_PLANTS))); return 0


if __name__ == '__main__':
    sys.exit(main())
