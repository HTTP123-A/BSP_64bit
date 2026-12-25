# flaps_judge.py RUN jm07|usn04 [--plant] - judges one flight of flaps_tail.lua by what the game wrote about its flaps ("plane_flaps: ..." lines
# of own/planes/flaps.h) and by the flight's own lines (FLAPS t <clock> phase ...). Same for Linux and Windows.
#   RUN = folder with guest64.log (+ engine.log: on Windows the Lua lines are there). exit 0 PASS, 1 FAIL, 2 INCONCLUSIVE (a phase has no line)
#   --plant: the log is changed in memory, one fault each; every plant must be caught by its own check (needs a run whose checks hold; a check the run
#   itself fails or has no line for is named and left out). The real plant is a flight with [realism] plane_flaps=0 (flaps_fly.sh ... plant).
# Checks, per class of the mission's profile (class numbers differ per run: found by the model names):
#   parts      the model has moving parts                       takeoff   2 s after the deck: flaps 0.25..0.45, dive brakes 0, gear out
#   clean      75 s in the air: flaps 0, dive brakes 0, the model shows 0 degrees ("in flight" line; packages before ng2_flaps have none)
#   dive k     the bomber's k-th dive (sinks faster than 35 m/s): dive brakes out in its first 60 %, nose down
#   shut k     in again within 20 s after the dive ("dive brakes in" line; ng2_flaps)
#   level      no dive brakes opened with the nose above +5 degrees (classes with dive brakes)
#   landing    touchdown on the deck: flaps >= 0.9, gear >= 0.9, dive brakes 0
#   hinge      full flaps: the trailing edge really hangs down by the angle, measured on the posed model ("hinge off N deg"; ng2_flaps)
#   model      no part was left to an animation (B-17, B-25: theirs lowers the flaps)    clean run: no guest fault, no STOP, feature on
import os, re, sys
PROFILES = {'jm07': dict(deck={'Val': 'Val', 'Zero': 'Zero', 'Kate': 'Kate'}, parts={'Val': 4, 'Zero': 2, 'Kate': 2}, brakes='Val', dives=2),
            'usn04': dict(deck={'Dauntless': 'SBD', 'Avenger': 'TBF', 'Wildcat': 'F4F'}, parts={'Dauntless': 5, 'Avenger': 2, 'Wildcat': 2}, brakes='Dauntless', dives=2)}
NUM = r'(-?[\d.]+)'


def read(run):
    def lines(n):
        p = next((q for q in (os.path.join(run, n), os.path.join(run, 'run', n)) if os.path.exists(q)), None)
        return open(p, encoding='utf-8', errors='replace').read().splitlines() if p else []
    return lines('guest64.log'), lines('engine.log')


def parse(guest, engine):
    """-> dict: flaps lines with the mission clock, the tail's per-second lines, faults"""
    marks = []                                                              # (log seconds, mission clock)
    for l in guest:
        m = re.match(r'\[\s*([\d.]+) t\d+\] MISSION first simulated frame: clock ([\d.]+)', l)
        if m: marks.append((float(m[1]), float(m[2])))
        m = re.match(r'\[\s*([\d.]+) t\d+\] MISSION played ([\d.]+) s game time', l)
        if m and marks: marks.append((float(m[1]), marks[0][1] + float(m[2])))

    def clock(s):
        for (a, ca), (b, cb) in zip(marks, marks[1:]):
            if a <= s <= b and b > a: return ca + (cb - ca) * (s - a) / (b - a)
        return marks[-1][1] + (s - marks[-1][0]) if marks and s > marks[-1][0] else 0.0
    out = dict(on=False, models={}, foreign=[], lines=[], tail=[], faults=[], marks=len(marks))
    for l in guest:
        m = re.match(r'\[\s*([\d.]+) t\d+\] (.*)', l)
        if not m: continue
        s, t = float(m[1]), m[2]
        if re.search(r'guest fault|^STOP|\bSTOP:', t): out['faults'].append(t[:160])
        if not t.startswith('plane_flaps: '): continue
        t = t[13:]
        if t.startswith('on,'): out['on'] = True
        m = re.match(r'class ([0-9A-F]{8}) model (.*?): (\d+) moving parts', t)
        if m: out['models'].setdefault(m[2].split('|')[0].strip(), []).append((m[1], int(m[3]))); continue
        m = re.match(r"(.*) moves with the model's animation", t)
        if m:
            if not re.match(r'B_?(17|25)', m[1]): out['foreign'].append(m[1])         # these two bombers' own animation lowers their flaps (split_flaps.py)
            continue
        m = re.match(r'(take-off|touchdown|dive brakes out|dive brakes in|in flight|full flaps) class ([0-9A-F]{8})(.*)', t)
        if not m: continue
        d = dict(kind=m[1], cls=m[2], clock=clock(s), text=t)
        for k, rx in (('flaps', r'flaps ' + NUM), ('dive', r'dive brakes ' + NUM), ('gear', r'gear ' + NUM), ('height', r'height %s m' % NUM), ('nose', r'nose %s deg' % NUM),
                      ('landing', r'landing (\d)'), ('state', r'state (\d+)'), ('down', r'shown %s deg down' % NUM), ('up', r'deg down %s deg up' % NUM), ('off', r'hinge off %s deg' % NUM)):
            q = re.search(rx, m[3]); d[k] = float(q[1]) if q else None
        out['lines'].append(d)
    for l in guest if any('FLAPS t ' in x for x in guest) else engine:
        m = re.search(r'FLAPS t ([\d.]+) phase (\w+) unit (.*?) class (\S+) y (\S+) dy (\S+) ', l)
        if m: out['tail'].append((float(m[1]), m[2], m[3], m[4], float(m[5]), float(m[6])))
    return out


def judge(g, prof):
    """-> [(check, 'ok'|'FAIL'|'NO LINE', text)]"""
    P, res = PROFILES[prof], []
    say = lambda n, s, t: res.append((n, s, t))
    say('feature', 'ok' if g['on'] else 'FAIL', 'plane_flaps on' if g['on'] else 'plane_flaps is off or wrote nothing')
    say('faults', 'FAIL' if g['faults'] else 'ok', '; '.join(g['faults'][:2]) or '0 STOP, 0 guest fault')
    say('model', 'FAIL' if g['foreign'] else 'ok', 'left to an animation: ' + ', '.join(g['foreign'][:4]) if g['foreign'] else 'no part left to an animation')
    ids = {}
    for unit, want in P['parts'].items():
        got = g['models'].get(unit, []); ids[unit] = {c for c, _ in got}
        bad = [n for _, n in got if n < want]
        say('parts ' + unit, 'NO LINE' if not got else 'FAIL' if bad else 'ok', '%d models, moving parts %s (want >= %d)' % (len(got), sorted({n for _, n in got}), want))
    L = lambda kind, unit: [d for d in g['lines'] if d['kind'] == kind and d['cls'] in ids[unit]]

    def each(name, ls, good, none):
        bad = [d for d in ls if not good(d)]
        say(name, 'NO LINE' if not ls else 'FAIL' if bad else 'ok', (none if not ls else '%d of %d wrong: %s' % (len(bad), len(ls), bad[0]['text']) if bad else '%d lines: %s' % (len(ls), ls[0]['text'])))
    for unit in P['deck']:
        each('takeoff ' + unit, [d for d in L('take-off', unit) if 15 <= (d['height'] or 0) < 100], lambda d: 0.25 <= d['flaps'] <= 0.45 and d['dive'] == 0 and d['gear'] >= 0.5, 'no take-off from a deck')
        each('clean ' + unit, L('in flight', unit), lambda d: d['flaps'] == 0 and d['dive'] == 0 and d['down'] <= 0 and d['up'] <= 0, 'no line in clean flight')
        each('landing ' + unit, [d for d in L('touchdown', unit) if d['state'] == 4 and d['landing'] == 1], lambda d: d['flaps'] >= 0.9 and d['gear'] >= 0.9 and d['dive'] == 0, 'no landing')
        each('hinge ' + unit, [d for d in L('full flaps', unit) if d['off'] is not None], lambda d: d['down'] >= 35 and d['off'] <= 10, 'no line measures the hinge: pictures')
    for k in range(1, P['dives'] + 1):
        t = [x for x in g['tail'] if x[2] == 'Bomber %d' % k and x[5] < -35]
        if not t: say('dive %d' % k, 'NO LINE', 'the bomber did not dive'); say('shut %d' % k, 'NO LINE', 'the bomber did not dive'); continue
        a, b = t[0][0], t[-1][0]; note = 'dive %.0f..%.0f s, %.0f -> %.0f m, %.0f m/s' % (a, b, t[0][4], t[-1][4], min(x[5] for x in t))
        cls = {c for c, _ in g['models'].get('Bomber %d' % k, [])}
        out = [d for d in g['lines'] if d['kind'] == 'dive brakes out' and d['cls'] in cls and a - 3 <= d['clock'] <= b + 6]
        inside = [d for d in out if d['clock'] <= a + 0.6 * (b - a) and d['nose'] < -15 and d['dive'] >= 0.5]
        say('dive %d' % k, 'ok' if inside else 'FAIL', note + ': ' + (inside[0]['text'] + ' at %.0f s' % inside[0]['clock'] if inside else 'dive brakes only at the end: %s at %.0f s' % (out[0]['text'], out[0]['clock']) if out else 'dive brakes never opened'))
        shut = [d for d in g['lines'] if d['kind'] == 'dive brakes in' and d['cls'] in cls and b - 3 <= d['clock'] <= b + 20]
        known = any(d['kind'] == 'dive brakes in' for d in g['lines'])
        say('shut %d' % k, 'ok' if shut else 'FAIL' if known and inside else 'NO LINE', shut[0]['text'] + ' at %.0f s' % shut[0]['clock'] if shut else 'no "dive brakes in" line after the dive')
    lv = [d for d in L('dive brakes out', P['brakes']) if d['nose'] > 5]
    say('level', 'FAIL' if lv else 'ok', 'opened with the nose up: ' + lv[0]['text'] if lv else 'no dive brakes opened with the nose above +5 deg')
    return res


def verdict(res): return 'FAIL' if any(s == 'FAIL' for _, s, _ in res) else 'INCONCLUSIVE' if any(s == 'NO LINE' for _, s, _ in res) else 'PASS'


def plants(guest, engine, prof):
    P = PROFILES[prof]; base = {n: s for n, s, _ in judge(parse(guest, engine), prof)}
    g0 = parse(guest, engine); unit = list(P['deck'])[0]; ids = {c for c, _ in g0['models'].get(unit, [])}; bomb = {c for c, _ in g0['models'].get('Bomber 1', [])}

    def edit(kind, classes, rx, to):
        def f(l): return re.sub(rx, to, l, count=1) if 'plane_flaps: ' + kind in l and any(c in l for c in classes) else l
        return [f(l) for l in guest]
    drop = lambda *words: [l for l in guest if not any(w in l for w in words)]
    B = P['brakes']; bid = {c for c, _ in g0['models'].get(B, [])}
    late = []                                                               # the dive brakes open only in the pull-out: the line comes at the end of the dive
    for k in (1,):
        t = [x for x in g0['tail'] if x[2] == 'Bomber 1' and x[5] < -35]
        if t: late = [l for l in guest if not ('plane_flaps: dive brakes out' in l and any(c in l for c in bomb))]
    cases = [('take-off flaps in', 'takeoff ' + unit, edit('take-off', ids, r'flaps [\d.]+', 'flaps 0.00')),
             ('take-off with full flaps', 'takeoff ' + unit, edit('take-off', ids, r'flaps [\d.]+', 'flaps 1.00')),
             ('cruise with full flaps', 'clean ' + unit, edit('in flight', ids, r'flaps [\d.]+', 'flaps 1.00')),
             ('cruise, the model shows 45 deg', 'clean ' + unit, edit('in flight', ids, r'shown \S+ deg', 'shown 45 deg')),
             ('no dive brakes in the dive', 'dive 1', late),
             ('dive brakes stay out', 'shut 1', [l for l in guest if not ('plane_flaps: dive brakes in' in l and any(c in l for c in bomb))]),
             ('dive brakes in a climb', 'level', edit('dive brakes out', bid | bomb, r'nose -?\d+ deg', 'nose 30 deg')),
             ('landing flaps in', 'landing ' + unit, edit('touchdown', ids, r'flaps [\d.]+', 'flaps 0.00')),
             ('landing with dive brakes', 'landing ' + unit, edit('touchdown', ids, r'dive brakes [\d.]+', 'dive brakes 0.60')),
             ('a flap on a wrong hinge', 'hinge ' + unit, edit('full flaps', ids, r'hinge off \d+ deg', 'hinge off 38 deg')),
             ('no moving part', 'parts ' + unit, [re.sub(r': \d+ moving parts', ': 0 moving parts', l) if ' model %s|' % unit in l else l for l in guest]),
             ('a flap left to an animation', 'model', guest + ["[  999.000 t1] plane_flaps: Val:Flap_L moves with the model's animation, left to it"]),
             ('a guest fault', 'faults', guest + ['[  999.000 t1] guest fault C0000005 at address 0000001C']),
             ('plane_flaps=0', 'feature', drop('plane_flaps: '))]
    missed = left = 0
    for name, check, text in cases:
        if base.get(check) != 'ok': left += 1; print('plant %-32s left out: this run has "%s" for %s' % (name, base.get(check), check)); continue
        r = judge(parse(text, engine), prof); s = {n: s for n, s, _ in r}[check]; ok = s == 'FAIL' and verdict(r) == 'FAIL'
        missed += not ok; print('plant %-32s -> %s (%s %s)' % (name, 'caught' if ok else 'NOT CAUGHT', check, s))
    print('PLANTS: %d of %d caught, %d left out' % (len(cases) - missed - left, len(cases) - left, left))
    return 1 if missed or left == len(cases) else 0


def main(a):
    prof = a[1]; guest, engine = read(a[0])
    if not guest: print('INCONCLUSIVE no guest64.log in ' + a[0]); return 2
    if '--plant' in a: return plants(guest, engine, prof)
    res = judge(parse(guest, engine), prof); v = verdict(res)
    for n, s, t in res: print('  %-18s %-8s %s' % (n, s, t))
    print('%s %s (%s): %d ok, %d FAIL, %d without a line' % (v, os.path.basename(os.path.normpath(a[0])), prof, *[sum(s == w for _, s, _ in res) for w in ('ok', 'FAIL', 'NO LINE')]))
    return {'PASS': 0, 'FAIL': 1}.get(v, 2)


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
