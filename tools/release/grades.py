"""grades.py - verdicts of the standard flights from their logs (one place; before 20/12 copied with every release script).

  python grades.py usn10 FLIGHT_FOLDER      python grades.py msl3 FLIGHT_FOLDER"""
import os, re, sys


def lines(path): return open(path, encoding='latin1').read().split('\n') if os.path.exists(path) else []


def usn10(folder):
    """Guadalcanal: the Burke fires torpedoes, the effects the scripts ask for are kept"""
    g, e = '\n'.join(lines(folder + '/guest64.log')), '\n'.join(lines(folder + '/engine.log'))
    if not g: return 'INCONCLUSIVE', 'no guest64.log'
    bad = [l[17:140] for l in g.split('\n') if re.search('guest fault|STOP:|nobody kept', l)]
    if bad: return 'FAIL', ' '.join(bad[:2])
    miss = [p for p in ('MISSION loaded: id USN10',) if p not in g] + [p for p in ('TORPTEST spawned 969', 'TORPTEST luaTorpStep back true', 'TORPTEST all done true') if p not in e]
    n = re.findall(r'effects: (\d+) of (\d+) asked for', g)                    # the numbers grow with the mod: all of them, not a fixed count
    if not n: miss.append('effects: N of N asked for')
    elif n[-1][0] != n[-1][1]: return 'FAIL', 'effects kept %s of %s' % n[-1]
    return ('INCONCLUSIVE', 'missing: ' + ', '.join(miss)) if miss else ('PASS', 'torpedo script done, effects %s of %s' % n[-1])


def msl3(folder):
    """a launch counts only as an "MSL shot" line of the group's vehicle (group 7: 973, group 6: 970/972) whose launch time lies from 0.5 s before to 8 s after
    a "weapon groups: fire group N" press that released a missile (rule of 17/12)"""
    press, shots = {6: [], 7: []}, []; L = lines(folder + '/guest64.log')
    if not any('MISSION start TRN9' in l for l in L): return 'INCONCLUSIVE', 'TRN9 never started'
    for l in L:
        m = re.match(r'^\[\s*([0-9.]+) ', l)
        if not m: continue
        t = float(m[1]); p = re.search(r'weapon groups: fire group ([67]) ', l)
        if p and ('launcher ' in l or 'held cell loaded' in l) and 'no launcher ready' not in l: press[int(p[1])].append(t)
        s = re.search(r'MSL shot \S+ vehicle (\d+) .*?([0-9.]+) s after launch', l)
        if s: shots.append((t - float(s[2]), int(s[1])))

    def count(g, veh):
        used = set()
        for tp in press[g]:
            k = next((i for i, (tl, v) in enumerate(shots) if i not in used and v in veh and tp - 0.5 <= tl <= tp + 8), None)
            if k is not None: used.add(k)
        return len(used)
    a, b = count(6, {970, 972}), count(7, {973}); t = 'launches: group 6 %d of %d, group 7 %d of %d' % (a, len(press[6]), b, len(press[7]))
    return ('PASS' if a and b else 'FAIL' if not a else 'INCONCLUSIVE'), t


if __name__ == '__main__':
    v = {'usn10': usn10, 'msl3': msl3}[sys.argv[1]](sys.argv[2]); print(*v); sys.exit(v[0] != 'PASS')
