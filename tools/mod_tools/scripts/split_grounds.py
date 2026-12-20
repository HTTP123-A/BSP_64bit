# 2026-12-05 SPLIT_GROUNDS: split the two heaviest sea training grounds in two (32-bit memory: ~4 GB peak in IJN_SeaTraining3).
# Part 1 keeps the original files (other group's PrepareClass / AddShipyardStock lines commented "-- SPLIT2:"),
# part 2 = copies named <base>_2 (scene, .nav, radar shot, script) with the first group commented "-- SPLIT1:".
# missiontree.lua: the entry is cloned (id <id>_2, name + " (2/2)", sceneFile _2, Pos nudged); the original gets " (1/2)".
# Usage: python split_grounds.py <game dir>
import re, sys, shutil, os
GD = sys.argv[1]
JOBS = [  # (scene base, script base, mission id, part-2 class ids = moved out of part 1)
    ('IJN_SeaTraining3', 'ijn_seatraining3', 'TRN5', [292, 311, 388, 346, 287, 284, 305, 358, 372, 386, 274]),
    ('USN_SeaTraining', 'usn_seatraining', 'TRN4', [10, 9, 13, 7, 321, 15, 389, 382, 387, 31, 30]),
]
def rd(p): return open(p, encoding='latin-1', newline='').read()
def wr(p, s): open(p, 'w', encoding='latin-1', newline='').write(s)
SC = GD + r'\universe\scenes\traininggrounds'; SP = GD + r'\scripts\missions\traininggrounds'; RS = GD + r'\interface\textures\gui\radarshots'
mtp = GD + r'\scripts\datatables\missiontree.lua'; mt = rd(mtp)

def own_ids(src):
    ids = set(int(x) for x in re.findall(r'(?m)^\s*(?:--)?\s*AddShipyardStock\(Mission\.SY,\s*(\d+)', src))
    return ids
def comment(src, ids, tag):
    n = 0
    def f(m):
        nonlocal n
        cid = int(m.group(3))
        if cid in ids and not m.group(1).lstrip().startswith('--'): n += 1; return m.group(1) + '-- ' + tag + ' ' + m.group(2)
        return m.group(0)
    src = re.sub(r'(?m)^([ \t]*)((?:PrepareClass\(|AddShipyardStock\(Mission\.SY,\s*)(\d+)[^\r\n]*)', f, src)
    return src, n

for scene, script, mid, part2 in JOBS:
    s = rd(SP + '\\' + script + '.lua')
    stock = own_ids(s); part2 = set(part2) & stock; part1 = stock - part2 - {0}
    if not part2 or not part1: raise SystemExit(scene + ': empty group')
    s1, n1 = comment(s, part2, 'SPLIT2:'); s2, n2 = comment(s, part1, 'SPLIT1:')
    wr(SP + '\\' + script + '.lua', s1); wr(SP + '\\' + script + '_2.lua', s2)
    sc = rd(SC + '\\' + script + '.scn')
    old = 'StageScript = S "TrainingGrounds\\\\%s" ;' % scene
    if old not in sc: raise SystemExit(scene + ': StageScript line not found')
    wr(SC + '\\' + script + '_2.scn', sc.replace(old, 'StageScript = S "TrainingGrounds\\\\%s_2" ;' % scene))
    shutil.copyfile(SC + '\\' + script + '.nav', SC + '\\' + script + '_2.nav')
    if os.path.exists(RS + '\\' + scene + '.dds'): shutil.copyfile(RS + '\\' + scene + '.dds', RS + '\\' + scene + '_2.dds')
    # missiontree: clone the entry
    k = mt.index('["id"] = "%s"' % mid); st = mt.rfind('\n', 0, mt.rfind('{', 0, k)) + 1
    depth = 0; i = mt.index('{', st)
    while True:
        c = mt[i]
        if c == '{': depth += 1
        elif c == '}':
            depth -= 1
            if depth == 0: break
        elif c == '"':
            i = mt.index('"', i + 1)
        i += 1
    en = mt.index('\n', i) + 1
    blk = mt[st:en]
    nm = re.search(r'\["name"\] = "([^"]*)"', blk).group(1)
    b1 = blk.replace('["name"] = "%s"' % nm, '["name"] = "%s (1/2)"' % nm, 1)
    b2 = (blk.replace('["id"] = "%s"' % mid, '["id"] = "%s_2"' % mid, 1)
             .replace('["name"] = "%s"' % nm, '["name"] = "%s (2/2) - 2026-12-05 SPLIT_GROUNDS"' % nm, 1)
             .replace('TrainingGrounds/%s.scn' % scene, 'TrainingGrounds/%s_2.scn' % scene, 1))
    b2 = re.sub(r'\["Pos"\] = \{ ([-\d.]+), ([-\d.]+),', lambda m: '["Pos"] = { %.6f, %.6f,' % (float(m.group(1)) + 0.03, float(m.group(2)) + 0.03), b2, count=1)
    b2 = b2.replace('["name"] = "%s (2/2) - 2026-12-05 SPLIT_GROUNDS"' % nm, '["name"] = "%s (2/2)"' % nm)
    mt = mt[:st] + b1 + '\t\t\t\r\n' + b2 + mt[en:]
    print('%s: part1 %d classes (%d lines off), part2 %d classes (%d lines off)' % (scene, len(part1), n1, len(part2), n2))
wr(mtp, mt)
