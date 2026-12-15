# compare.py - step 5: the new build against the last installed one, same missions, 300 s at x2. Two equal runs never give the same battle (worker threads), so the installed build flies twice and
# only what lies outside both of its runs by a clear margin is reported. Sources: world.txt (every 40 steps one line per unit and shot), engine.log (losses), the RESULT line (frame time).
import collections, concurrent.futures, os, re, shutil, statistics
from common import INSTALLED, ROOT, read, sha, write
import cache, game

WINDOW = 400                                                                # steps of one window (20 s of game time)


def installed(train):
    """own copy of the installed build (out\\game64 is only read); None when there is none"""
    if not os.path.exists(INSTALLED + r'\boot.exe'):
        return None
    folder = ROOT + '/obj/base/' + sha(INSTALLED + r'\boot.exe')[:12]
    for name, at in (('boot.exe', 'boot.exe'), ('boot.pdb', 'boot.pdb'), ('bsp_guest.exe', 'bsp_guest.exe'), ('replace.ini', r'clean\replace.ini'), ('bsp_r4.dll', r'renderer\bsp_r4.dll')):
        cache.copy_if_changed(os.path.join(INSTALLED, at), folder + '/' + name)
    shutil.copytree(INSTALLED + r'\renderer\analysis', folder + '/analysis', dirs_exist_ok=True)
    return folder


def records(path):
    """[(step, {(kind, id): (side, dead, position, hp)})]"""
    out = []
    for l in read(path).split('\n'):
        f = l.split()
        if not f:
            continue
        if f[0] == 'STEP':
            out.append((int(f[1]), {}))
        elif f[0] != 'END' and out and len(f) >= 12:
            out[-1][1][int(f[0], 16), f[1]] = (f[3], f[5] != '0', tuple(map(float, f[7:10])), float(f[11]))
    return out


def curves(path):
    """{name: {window: value}}: units alive, their hit points and shots in the air per side"""
    sums = collections.defaultdict(lambda: collections.defaultdict(list))
    for step, units in records(path):
        now = collections.Counter({'shots in the air': 0})
        for (kind, _), (side, dead, _, hp) in units.items():
            if 0x29 <= kind <= 0x34:
                now['shots in the air'] += 1
            elif not dead:
                now['units alive, side ' + side] += 1
                now['hit points, side ' + side] += hp
        for k in now:
            sums[k][step // WINDOW].append(now[k])
    return {k: {w: statistics.fmean(v) for w, v in d.items()} for k, d in sums.items()}


def apart(a, b):
    """{window: median distance of the same units in two runs}"""
    A, B, out = dict(records(a)), dict(records(b)), collections.defaultdict(list)
    for step in A.keys() & B.keys():
        both = [k for k in A[step] if k[0] < 0x29 and k in B[step] and not A[step][k][1] and not B[step][k][1]]
        if both:
            out[step // WINDOW].append(statistics.median(sum((p - q) ** 2 for p, q in zip(A[step][k][2], B[step][k][2])) ** .5 for k in both))
    return {w: statistics.fmean(v) for w, v in out.items()}


def losses(path):
    n = collections.Counter()
    for m in re.finditer(r'Entity \d+ killed: .*\((\w+)\)', read(path)):
        n[m[1]] += 1
    return n


def outside(value, low, high, part, least):
    margin = max(part * max(abs(low), abs(high)), least)
    return value < low - margin or value > high + margin


def judge(new, olds):
    """new, olds = path beginnings (..._world.txt, ..._engine.log). Text lines of unusual differences"""
    say = []
    c, o = curves(new + 'world.txt'), [curves(x + 'world.txt') for x in olds]
    for name in sorted(set(c) | {k for x in o for k in x}):
        least = {'u': 2, 'h': 3000, 's': 15}[name[0]]
        windows = sorted(set(c.get(name, {})) & set(o[0].get(name, {})) & set(o[-1].get(name, {})))
        bad = [w for w in windows if outside(c[name][w], min(x[name][w] for x in o), max(x[name][w] for x in o), .25, least)]
        if len(bad) >= 3 and len(bad) * 4 >= len(windows):
            w = bad[len(bad) // 2]
            say.append('%s: %d of %d windows outside, e.g. after %d s %.0f, installed build %s' % (name, len(bad), len(windows), w * WINDOW // 20, c[name][w], ' / '.join('%.0f' % x[name][w] for x in o)))
        elif not windows and (c.get(name) or any(name in x for x in o)):
            say.append('%s: only in one of the two builds' % name)
    if len(olds) > 1:
        own, others = apart(olds[0] + 'world.txt', olds[1] + 'world.txt'), apart(new + 'world.txt', olds[0] + 'world.txt')
        bad = [w for w in others if w in own and others[w] > 3 * own[w] + 300]
        if len(bad) >= 3:
            w = bad[len(bad) // 2]
            say.append('positions: after %d s the same units are %.0f m apart, two runs of the installed build %.0f m' % (w * WINDOW // 20, others[w], own[w]))
    k, q = losses(new + 'engine.log'), [losses(x + 'engine.log') for x in olds]
    for cls in sorted(set(k) | {n for x in q for n in x}):
        low, high = min(x[cls] for x in q), max(x[cls] for x in q)
        if outside(k[cls], low, high, .5, 4):
            say.append('losses of %s: %d, installed build %s' % (cls, k[cls], ' / '.join(str(x[cls]) for x in q)))
    return say


def baseline(train, flights):
    """the installed build in every mission, kept for all later trains"""
    from gate import MISSIONS, LONG
    base = train.get('installed')

    def fly(job):
        mission, n = job
        at = '%s/world/%s_%d_%d_' % (base, mission, LONG, n)
        if os.path.exists(at + 'result.txt'):
            return
        r = game.play(train.say, 'B%d_%s' % (n, mission), base, base + '/replace.ini', mission, LONG)
        train.say('installed build', mission, n, r['kind'], r['why'], r['result'].get('mean'))
        os.makedirs(base + '/world', exist_ok=True)
        for f in ('world.txt', 'engine.log'):
            if os.path.exists(ROOT + '/obj/run/B%d_%s/%s' % (n, mission, f)):
                shutil.copy2(ROOT + '/obj/run/B%d_%s/%s' % (n, mission, f), at + f)
        write(at + 'result.txt', '%s %s %s' % (r['kind'], r['result'].get('mean', 0), r['result'].get('worst', 0)))
    if base:
        with concurrent.futures.ThreadPoolExecutor(3) as pool:
            list(pool.map(fly, [(m, n) for n in flights for m in MISSIONS]))


def base_means(base):
    """{mission: frame time of the installed build}"""
    from gate import MISSIONS, LONG
    out = {}
    for m in MISSIONS:
        c = read('%s/world/%s_%d_1_result.txt' % (base, m, LONG)).split()
        if c and c[0] == 'ok':
            out[m] = float(c[1])
    return out


def step(train):
    base = train.get('installed')
    if not base:
        train.set(compare={'all': ['no installed build to compare with']})
        return
    from gate import MISSIONS, LONG
    baseline(train, (1, 2))
    out, times = {}, {}
    for m in MISSIONS:
        new = train.path('world', '%s_%d_' % (m, LONG))
        olds = [x for x in ('%s/world/%s_%d_%d_' % (base, m, LONG, n) for n in (1, 2)) if read(x + 'result.txt').startswith('ok') and os.path.exists(x + 'world.txt')]
        out[m] = judge(new, olds) if olds and os.path.exists(new + 'world.txt') else ['not compared: the installed build did not finish this mission' if not olds else 'not compared: no world.txt']
        times[m] = [train.get('runs')['%s/%d' % (m, LONG)]['result'].get('mean')] + [float(read(x + 'result.txt').split()[1]) for x in olds]
    train.set(compare=out, frame_times=times)
    train.say('compared:', {m: len(v) for m, v in out.items()})
