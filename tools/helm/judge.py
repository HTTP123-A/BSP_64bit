"""judge.py - verdicts of the helm checks from guest64.log files of test runs (tools/helm/range.sh, helmrange.lua; older: helmtest.lua).

  python -B tools/helm/judge.py turns  LOG...    every ordered turn (HT ORDER ... + HT TURN / HT FIN) against the C++ watch of it (HELM O, [helm] trace=1:
                                                 measured to the heading the captain really wants): point / ideal <= RATIO (1.20), overshoot < OVER (5 deg),
                                                 at most one swing. rt-only = the ratio the class's rudder time alone
                                                 would give (explains a miss, does not excuse it). The old Lua numbers (bow against the bearing of the far point) and the numbers against the
                                                 heading the ship settled on stand beside it, for comparison only. Turns with blocked > 0 s (a ship or land in
                                                 the way) are printed, marked and counted apart, not in the verdict; more than a quarter of them = no data.
  python -B tools/helm/judge.py form   LOG...    formation turns (HT FORM): no HELM HIT, no hulls into each other, every follower back in its place in FORM_S.
                                                  formlua: the same without HELM HIT, for programs before 25.12 04:23 (their boxes were twice too long)
  python -B tools/helm/judge.py isles  LOG...    orders past the islands of the range (HT ORDER ... isle): no HELM GROUND of an ordered ship, none stuck, no HELM HIT.
  python -B tools/helm/judge.py island LOG...    the HELM ISLAND lines of the C++ test driver ([helm] test=island): at least MIN_ORDERS (3) ships ordered past
                                                 land, none grounded after its order; LATE (not there in 300 s) is counted, not judged.
  python -B tools/helm/judge.py sweep  LOG...    the last HELM STAT line of each log (no verdict, a table; tools/helm/sweep.py compares two sets).
Harness check (train 1, 24.12: the side's AI overwrote every order, base / fix / plant gave the same FAIL): the goal of each HT ORDER must be the goal
of a HELM O line within ORDER_M metres, begun at the same game time, of the right kind of order (human flag); else that turn has no judgement: exit 2,
never PASS. A program that writes the old HELM O (no ideal) or no hit counter gives no data for what it did not watch.
Exit 0 PASS, 1 FAIL, 2 no data. Planted faults (tools/helm/test_judge.py, and in the game [helm] plant=1 weak rudder / plant=2 no look ahead):
the verdict must turn to FAIL."""
import os, re, sys

TURN = re.compile(r'HT TURN (\S+) (\S+) (\d+) t (-?[\d.]+) ideal ([\d.]+) idealfull ([\d.]+) ratio ([\d.]+) over ([\d.]+) swings (\d+) v0 ([\d.]+) vmin ([\d.]+)')
ISLAND = re.compile(r'HELM ISLAND (\d+) cls (-?\d+) (ORDER|ARRIVED|LATE|GONE)(?: t (\d+))?(?: after (\d+) s)?')
GROUND = re.compile(r'HELM GROUND (\d+) cls (-?\d+) side (-?\d+) t ([\d.]+)')
STAT = re.compile(r'HELM STAT t (\d+) ships (\d+) groundings (\d+) land (\d+) bowdown (\d+) guard turns (\d+) stops (\d+)')
ORDER = re.compile(r'HT ORDER (\S+) (\S+) goal (-?\d+) (-?\d+)')
FIN = re.compile(r'HT FIN (\S+) (\S+) (\d+) speed (\w+) tfin (-?[\d.]+) idealfin (-?[\d.]+) ratio ([\d.]+) overfin (-?[\d.]+)')
FORM = re.compile(r'HT FORM (\S+) (\d+) order (\w+) back (-?\d+) off (\d+) end (\d+) gap (-?\d+)')
ISLE = re.compile(r'HT ISLE (\S+) (\S+) leg (\d+) goal (-?\d+) (-?\d+) (\w+) after (\d+)')
HIT = re.compile(r'HELM HIT (\d+) cls (-?\d+) (\d+) cls (-?\d+) t ([\d.]+) v (-?[\d.]+)')
TRACE_GOAL = re.compile(r'HELM T (\d+) cls -?\d+ side -?\d+ t ([\d.]+) .*? goal (-?\d+) (-?\d+) at ')
RATIO, OVER, SWINGS, MIN_ORDERS, ORDER_M = 1.2, 5.0, 1, 3, 300.0
FORM_S = {45: 240.0, 90: 300.0, 180: 420.0}   # seconds from the order until every follower is back in its place (150 m) of the leader's side


def lines(paths):
    for p in paths:
        with open(p, encoding='latin1', errors='replace') as f:
            for line in f:
                yield p, line


def fields(line):
    """HELM O in both formats: the new one carries side, human, hull, real, point, ideal, over, swings, blocked, astern; the old one only lever, hull, point, maxrud"""
    w = line[line.index('HELM O ') + 7:].split()
    try:
        r = {'id': w[0], 'how': w[-1]}
        i = 1
        while i < len(w) - 1:
            k = w[i]
            if k == 'goal': r['goal'] = (float(w[i + 1]), float(w[i + 2])); i += 3
            else: r[k] = float(w[i + 1]); i += 2
        return r if 'goal' in r and 't0' in r else None
    except (ValueError, IndexError): return None


def read(paths):
    """per log: the ordered turns {kind, name, goal, deg, speed, t, old = HT TURN, fin = HT FIN}, the HELM O lines, the goals of HELM T, contacts"""
    runs = []
    for p in paths:
        r = {'path': p, 'orders': [], 'helmo': [], 'goals': [], 'ids': [], 'hits': [], 'grounds': [], 'forms': [], 'isles': [], 'skips': [], 'errors': [], 'stat_hits': None, 'plant': 0, 'slots': []}
        last = {}
        for _, line in lines([p]):
            if 'HELM O ' in line:
                h = fields(line)
                if h: r['helmo'].append(h)
            elif 'HELM T ' in line:
                g = TRACE_GOAL.search(line)
                if g: r['goals'].append((float(g.group(3)), float(g.group(4)))); r['ids'].append((g.group(1), float(g.group(2))))
            elif 'HELM HIT ' in line:
                m = HIT.search(line)
                if m: r['hits'].append((m.group(1), m.group(3), float(m.group(5)), float(m.group(6)), line[line.index('HELM HIT'):].strip()))
            elif 'HELM GROUND ' in line:
                m = GROUND.search(line)
                if m: r['grounds'].append((m.group(1), float(m.group(4)), line[line.index('HELM GROUND'):].strip()))
            elif 'HELM STAT ' in line:
                m = re.search(r' hits (\d+)', line)
                if m: r['stat_hits'] = int(m.group(1))
            elif 'helm: law=' in line:
                m = re.search(r'plant=(\d+)', line)
                if m: r['plant'] = int(m.group(1))
            elif 'HT ERROR' in line: r['errors'].append(line[line.index('HT ERROR'):].strip())
            elif 'HT SKIP ' in line: r['skips'].append(line[line.index('HT SKIP '):].strip())   # a kind with no ship on the map (helmtest.lua HT_FAR)
            elif 'HT ORDER ' in line:
                m = ORDER.search(line)
                if not m: continue
                x = re.search(r' deg (\d+) speed (\w+) t ([\d.]+)', line); i = re.search(r' isle (\d+) t ([\d.]+)', line)
                o = {'kind': m.group(1), 'name': m.group(2), 'goal': (float(m.group(3)), float(m.group(4))), 'deg': int(x.group(1)) if x else None, 'speed': x.group(2) if x else 'full',
                     't': float(x.group(3)) if x else float(i.group(2)) if i else None, 'old': None, 'fin': None}
                r['orders'].append(o); last[(o['kind'], o['name'])] = o
            elif 'HT TURN ' in line or 'HT FIN ' in line:
                m = (TURN if 'HT TURN ' in line else FIN).search(line)
                if not m: continue
                o = last.get((m.group(1), m.group(2)))
                if o is None or (o['deg'] is not None and o['deg'] != int(m.group(3))):
                    o = {'kind': m.group(1), 'name': m.group(2), 'goal': None, 'deg': None, 'speed': 'full', 't': None, 'old': None, 'fin': None}; r['orders'].append(o)
                o['deg'] = int(m.group(3))
                if 'HT TURN ' in line: o['old'] = {'t': float(m.group(4)), 'ideal': float(m.group(5)), 'ratio': float(m.group(7)), 'over': float(m.group(8)), 'swings': int(m.group(9))}
                else: o['fin'] = {'t': float(m.group(5)), 'ideal': float(m.group(6)), 'ratio': float(m.group(7)), 'over': float(m.group(8))}
            elif 'HT FORM ' in line:
                m = FORM.search(line)
                if m: r['forms'].append({'name': m.group(1), 'deg': int(m.group(2)), 'order': m.group(3), 'back': float(m.group(4)), 'off': float(m.group(5)), 'end': float(m.group(6)), 'gap': float(m.group(7))})
            elif 'HT ISLE ' in line:
                m = ISLE.search(line)
                if m: r['isles'].append({'kind': m.group(1), 'name': m.group(2), 'leg': int(m.group(3)), 'goal': (float(m.group(4)), float(m.group(5))), 'end': m.group(6), 'after': float(m.group(7))})
        runs.append(r)
    return runs


def near(a, b): return (a[0] - b[0]) ** 2 + (a[1] - b[1]) ** 2 <= ORDER_M ** 2


def watch_of(run, o):
    """the HELM O line of an order: goal within ORDER_M, and (both clocks are the game's) begun within 5 s of it when the order says its time"""
    if o['goal'] is None: return None
    mine = [h for h in run['helmo'] if near(h['goal'], o['goal'])]
    if o['t'] is not None: mine = [h for h in mine if -2.0 <= h['t0'] - o['t'] <= 5.0]
    else: mine = [h for h in mine if abs(h.get('err0', 0)) >= 30.0] or mine
    return mine[0] if mine else None


def rudder_ratio(h):
    """what the class's rudder time alone makes of the ratio: the ideal has the rudder hard over at once, the real one runs over in rt seconds (the
    yaw grows with it), all else ideal. Run-in only, the run-out costs more. An explanation beside a miss, never an excuse: the limit stays RATIO"""
    i, rt = h.get('ideal', 0.0), h.get('rt', 0.0)
    if i <= 0 or rt <= 0: return 1.0
    return (i + rt / 2 if i >= rt / 2 else (2 * rt * i) ** 0.5) / i


def judge_turn(h):
    """(ratio, faults) of one HELM O line of the new format"""
    ratio = h['point'] / h['ideal'] if h['point'] > 0 and h['ideal'] > 0 else 99.0
    why = []
    if h['how'] == 'LATE' or h['point'] < 0: why.append('never pointed')
    elif ratio > RATIO: why.append('ratio %.2f > %.2f (rudder time %.1f s alone: %.2f)' % (ratio, RATIO, h.get('rt', 0.0), rudder_ratio(h)))
    if h['over'] >= OVER: why.append('overshoot %.1f >= %.0f deg' % (h['over'], OVER))
    if h['swings'] > SWINGS: why.append('%d swings' % h['swings'])
    return ratio, why


def rows_of(runs):
    """every ordered turn with its C++ watch: dict(kind, name, deg, speed, order, state = OK | BAD | HARNESS, why, ratio, h, blocked, old, fin)"""
    out = []
    for run in runs:
        for o in run['orders']:
            if o['deg'] is None or (o['old'] is None and o['fin'] is None): continue   # a straight leg, or the flight ended in the turn (counted by turns())
            h = watch_of(run, o)
            row = {'kind': o['kind'], 'name': o['name'], 'deg': o['deg'], 'speed': o['speed'], 'old': o['old'], 'fin': o['fin'], 'h': h, 'ratio': None, 'why': [], 'state': 'OK', 'blocked': 0.0, 'run': run['path'],
                   'order': 'player' if h and h.get('human', 1) else 'computer' if h else 'player' if not o['name'].endswith('#c') else 'computer'}
            if h is None:
                row['state'] = 'HARNESS'; seen = o['goal'] is not None and any(near(g, o['goal']) for g in run['goals'])
                row['why'] = ['no HELM O line for its order, though the captain had the goal' if seen else 'its order is the goal of no ship in the trace (the AI kept it?)']
            elif 'ideal' not in h: row['state'] = 'OLD'; row['why'] = ['HELM O of the old format: no judgement']
            elif h['how'] == 'NEW' and h['point'] < 0: row['state'] = 'HARNESS'; row['why'] = ['another order came before the bow pointed']
            elif h['how'] == 'STRAIGHT' or abs(h['err0']) < 0.5 * o['deg']: row['state'] = 'HARNESS'; row['why'] = ['the captain wanted no such turn (err0 %.0f deg, %s)' % (h['err0'], h['how'])]
            else:
                if o['name'].endswith('#p') != bool(h.get('human', 0)) and '#' in o['name']: row['state'] = 'HARNESS'; row['why'] = ['order kind and human flag differ']
                row['ratio'], why = judge_turn(h); row['blocked'] = h.get('blocked', 0.0)
                if row['state'] == 'OK' and why: row['state'], row['why'] = 'BAD', why
            out.append(row)
    return out


def turns(paths):
    runs = read(paths); rows = rows_of(runs); open_, blocked, lost = [], [], []
    for r in runs:
        for s in r['skips'] + r['errors']: print('  ' + s)
    if not rows: print('NO DATA: no ordered turns (HT TURN / HT FIN lines)'); return 2
    print('  kind class                          deg speed order    | C++ watch: point ideal ratio  over sw  lever   rt rt-only blocked astern | old Lua: t ratio over | settled: t ratio over')
    for r in rows:
        h, old, fin = r['h'], r['old'], r['fin']
        text = '  %-4s %-30s %3d %-5s %-8s |' % (r['kind'], r['name'][:30], r['deg'], r['speed'], r['order'])
        text += ' %6.1f %6.1f  %5.2f %5.1f %2d %5.1f %4.1f  %5.2f %5.1f %5.1f |' % (h['point'], h['ideal'], r['ratio'], h['over'], h['swings'], h.get('lever', -1), h.get('rt', 0), rudder_ratio(h), r['blocked'], h.get('astern', 0)) if r['ratio'] is not None else ' (none) |'
        text += ' %6.1f %5.2f %4.1f |' % (old['t'], old['ratio'], old['over']) if old else ' - |'
        text += ' %6.1f %5.2f %4.1f' % (fin['t'], fin['ratio'], fin['over']) if fin else ' -'
        print(text + ('  ' + ('BLOCKED ' if r['blocked'] > 0 else '') + r['state'] + ': ' + ', '.join(r['why']) if r['why'] or r['blocked'] > 0 else ''))
        (lost if r['state'] in ('HARNESS', 'OLD') else blocked if r['blocked'] > 0 else open_).append(r)
    unfinished = sum(1 for run in runs for o in run['orders'] if o['deg'] is not None and o['old'] is None and o['fin'] is None)
    if unfinished: print('  %d turns not finished when the flight ended (not judged)' % unfinished)
    for r in lost: print('  HARNESS %s %s %d %s: %s' % (r['kind'], r['name'], r['deg'], r['speed'], ', '.join(r['why'])))
    bad, bb = [r for r in open_ if r['state'] == 'BAD'], [r for r in blocked if r['state'] == 'BAD']
    if blocked:
        print('BLOCKED turns (a ship or land stood in the way: judged apart, not in the verdict): %d, of them %d over the limits' % (len(blocked), len(bb)))
        for r in bb: print('  BLOCKED-BAD %s %s %d %s %s: blocked %.0f s, %s' % (r['kind'], r['name'], r['deg'], r['speed'], r['order'], r['blocked'], ', '.join(r['why'])))
    for r in bad: print('  BAD %s %s %d %s %s: %s' % (r['kind'], r['name'], r['deg'], r['speed'], r['order'], ', '.join(r['why'])))
    if bad: print('FAIL turns: %d of %d turns (%d blocked apart, %d without data)' % (len(bad), len(open_), len(blocked), len(lost))); return 1
    if lost: print('NO DATA (HARNESS): %d of %d turns have no judgement, %d good' % (len(lost), len(rows), len(open_))); return 2
    if len(blocked) * 4 > len(rows): print('NO DATA: %d of %d turns were blocked: not the open sea this check needs' % (len(blocked), len(rows))); return 2
    print('PASS turns: %d turns, worst ratio %.2f, worst overshoot %.1f (%d blocked apart)' % (len(open_), max(r['ratio'] for r in open_), max(r['h']['over'] for r in open_), len(blocked))); return 0


def form(paths, lua_hulls=False):
    runs = read(paths); bad = []; n = 0; crashes = 0; blind = False
    for run in runs:
        for f in run['forms']:
            n += 1; why = []
            if f['back'] < 0: why.append('not back in place (%.0f m off)' % f['end'])
            elif f['back'] > FORM_S[f['deg']]: why.append('back only after %.0f s > %.0f' % (f['back'], FORM_S[f['deg']]))
            if f['gap'] <= 0: why.append('two hulls %.0f m into each other (Lua)' % -f['gap'])
            print('  %-6s %3d deg %-8s back in place %4.0f s, farthest %5.0f m, nearest hulls %4.0f m %s' % (f['name'], f['deg'], f['order'], f['back'], f['off'], f['gap'], ' '.join(why)))
            if why: bad.append('%s %d %s: %s' % (f['name'], f['deg'], f['order'], ', '.join(why)))
        if lua_hulls:   # a program before 25.12 04:23: its HELM HIT boxes are twice as long as the hulls, only the harness's own hull distance counts
            print('  %d HELM HIT lines not counted (hull boxes twice too long)' % len(run['hits']))
            crashes += sum(1 for f in run['forms'] if f['gap'] <= 0); continue
        for h in run['hits']: bad.append('collision: ' + h[4])
        crashes += len(run['hits'])
        if run['stat_hits'] is None: blind = True
        elif run['stat_hits'] > len(run['hits']): bad.append('HELM STAT counts %d hits, %d HELM HIT lines' % (run['stat_hits'], len(run['hits'])))
    for b in bad: print('  BAD ' + b)
    if n < MIN_ORDERS: print('NO DATA: %d formation turns (need %d)' % (n, MIN_ORDERS)); return 2
    if bad and lua_hulls: print('FAIL form: %d of %d formation turns, hulls into each other (Lua) in %d' % (len(bad), n, crashes)); return 1
    if bad: print('FAIL form: %d collisions, %d other faults in %d formation turns' % (crashes, len(bad) - crashes, n)); return 1
    if blind: print('NO DATA: no hit counter in HELM STAT (a program without HELM HIT): collisions were not watched'); return 2
    print('PASS form: %d formation turns, 0 collisions' % n); return 0


def isles(paths):
    """plan island of helmrange.lua: every order past the islands; a grounding of an ordered ship after its order fails"""
    runs = read(paths); n = arrived = late = 0; bad, hits, blind = [], [], False
    for run in runs:
        ships, nameless = {}, []
        for o in run['orders']:
            h = watch_of(run, o)
            n += 1
            # a computer's ship whose way begins straight writes no HELM O: its number from the trace lines with this goal
            own = h['id'] if h else next((i for (i, t), g in zip(run['ids'], run['goals']) if near(g, o['goal']) and t >= o['t'] - 2), None)
            if own is None:
                # it sailed there (HT ISLE ARRIVED) but no line gives its number: then every grounding of a ship nobody can name counts as its own
                if any((i['kind'], i['name']) == (o['kind'], o['name']) and i['end'] == 'ARRIVED' for i in run['isles']): nameless.append((o['t'], o['kind'], o['name']))
                else: bad.append('%s %s: neither HELM O nor HELM T shows its order, and it did not arrive' % (o['kind'], o['name']))
                continue
            ships.setdefault(own, (o['t'], o['kind'], o['name']))
        arrived += sum(1 for i in run['isles'] if i['end'] == 'ARRIVED')
        for i in run['isles']:
            if i['end'] == 'STUCK': bad.append('%s %s leg %d: stuck after %.0f s' % (i['kind'], i['name'], i['leg'], i['after']))
            if i['end'] == 'LATE': late += 1
        for i, t, text in run['grounds']:
            if i in ships and t >= ships[i][0]: bad.append('grounded %s %s: %s' % (ships[i][1], ships[i][2], text))
            elif i not in ships and any(t >= q[0] for q in nameless): bad.append('grounded one of %s: %s' % (', '.join(q[2] for q in nameless if t >= q[0]), text))
        hits += [h[4] for h in run['hits']]
        if run['stat_hits'] is None: blind = True
    if n < MIN_ORDERS: print('NO DATA: only %d orders past land (need %d)' % (n, MIN_ORDERS)); return 2
    print('  %d orders past the islands: %d arrived, %d late; ship contacts %s' % (n, arrived, late, 'not watched (old program)' if blind else len(hits)))
    for h in hits: print('  BAD ' + h)
    for b in bad: print('  BAD ' + b)
    if bad or hits: print('FAIL isles: %d groundings / stuck, %d collisions in %d orders' % (len(bad), len(hits), n)); return 1
    ended = sum(len(r['isles']) for r in runs)
    if ended < n: print('NO DATA: %d of %d orders had not ended when the flight ended' % (n - ended, n)); return 2
    if arrived < MIN_ORDERS: print('NO DATA: only %d ships arrived' % arrived); return 2
    if blind: print('NO DATA: no hit counter in HELM STAT'); return 2
    print('PASS isles: %d orders past land, 0 groundings, 0 collisions' % n); return 0


def island(paths):
    orders, ends, grounds = {}, {}, []
    for p, line in lines(paths):
        m = ISLAND.search(line)
        if m:
            key = (p, m.group(1))
            if m.group(3) == 'ORDER': orders[key] = float(m.group(4) or 0)
            else: ends[key] = m.group(3)
            continue
        g = GROUND.search(line)
        if g: grounds.append(((p, g.group(1)), float(g.group(4))))
    if not orders: print('NO DATA: no HELM ISLAND ORDER lines'); return 2
    bad = [(k, t) for k, t in grounds if k in orders and t >= orders[k]]
    arrived = sum(1 for k in orders if ends.get(k) == 'ARRIVED')
    late = [k for k in orders if ends.get(k) == 'LATE']
    print('  %d ships ordered past land: %d arrived, %d late, %d gone, %d not finished; groundings of ordered ships: %d'
          % (len(orders), arrived, len(late), sum(1 for k in orders if ends.get(k) == 'GONE'), sum(1 for k in orders if k not in ends), len(bad)))
    for (p, ship), t in bad: print('  BAD grounded: ship %s at %.0f s (%s)' % (ship, t, p))
    if len(orders) < MIN_ORDERS: print('FAIL island: only %d orders (need %d)' % (len(orders), MIN_ORDERS)); return 1
    if bad: print('FAIL island: %d groundings' % len(bad)); return 1
    print('PASS island: %d ships past land, 0 groundings' % len(orders)); return 0


def sweep(paths, quiet=False):
    last = {}
    for p, line in lines(paths):
        m = STAT.search(line)
        if m: last[p] = tuple(int(x) for x in m.groups())
    if not quiet:
        for p, r in sorted(last.items()): print('  %-60s t %5d ships %4d groundings %4d land %4d bowdown %4d guard %d/%d' % ((p[-60:],) + r))
        tot = [sum(r[i] for r in last.values()) for i in range(7)]
        print('TOTAL %d logs: ships %d groundings %d land %d bowdown %d guard turns %d stops %d' % (len(last), tot[1], tot[2], tot[3], tot[4], tot[5], tot[6]))
    return last


def main(a):
    if len(a) < 2 or a[0] not in ('turns', 'form', 'formlua', 'isles', 'island', 'sweep'): print(__doc__); return 2
    gone = [p for p in a[1:] if not os.path.isfile(p)]
    if gone: print('NO DATA: no log %s' % ' '.join(gone)); return 2
    if a[0] == 'sweep': return 0 if sweep(a[1:]) else 2
    return {'turns': turns, 'form': form, 'formlua': lambda p: form(p, True), 'isles': isles, 'island': island}[a[0]](a[1:])


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
