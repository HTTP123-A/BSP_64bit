"""boats.py - do the computer's boats and ships keep off the land in an UNTOUCHED mission? Reads flights of range.sh NAME boats (boatwatch.lua + HELM lines).
  python3 -B boats.py GAMEDATA [until=SECONDS] LOG=scene.scn ...     (on the A40 through range_judge.sh boats NAME..., UNTIL=s: only the first s seconds)
Also said, no verdict: what the guard costs the boats (HARM) and which landing ships reach the beach (LANDING).
Grounding = a point of the TRUE hull (bow, middle, stern) over ground higher than 0.7 of the draft, the rule of HELM GROUND. Torpedo boats: from their own track,
once a second. Other ships: the HELM GROUND lines, each checked against the track (programs before 25.12 04:23 put the bow half a length too far ahead).
PASS: no ship the computer leads runs aground by itself. Apart, but always printed: rammed (a hull within 10 m in the 10 s before, and that other ship itself had
water under it: two boats that hit the shore side by side are two groundings), landing ships, ships that lay on
the ground at their first line, boats that lay still (under 0.5 m/s) for the 5 s before, the ship the player has selected. A boat nearer to the shoal than its own length is listed, it does not fail.
FAIL too: STUCK (a boat that has not moved its length for 60 s with throttle on; where the log says nothing of the throttle: listed as STILL, no failure) and
ASTERN (a ship that is no torpedo boat backs out - HELM B - more than two lengths from land). `boats.py astern GAMEDATA LOG=scene ...` gives only the ASTERN part,
for the flights of the other plans (places from HELM T). plan=turns: open sea, every HELM B fails."""
import math, re, sys

ROW = re.compile(r'BW R ([\d.]+) (\S+) (-?[\d.]+) (-?[\d.]+) (-?[\d.]+) (\S+) (\S+) (-?\d+) (\S+) (\d)')
SHIP = re.compile(r'BW P (\S+) (\S+) (\w+) (\d+) (\d+) (\S+) (\S+)')
GROUND = re.compile(r'HELM GROUND (\d+) cls (\d+) side \d+ t ([\d.]+) .*?draft ([\d.]+) v (-?[\d.]+)')
GUARD = re.compile(r'HELM G (\d+) cls \d+ t ([\d.]+) free (\d+) of (\d+) \(stop (\d+)\) rudder (-?[\d.]+) -> (-?[\d.]+) thr (-?[\d.]+)')
TRACE = re.compile(r'HELM T (\d+) cls \d+ side \d+ t ([\d.]+) mode (-?\d+)/(-?\d+) gear (-?\d+)/(-?\d+) err (-?[\d.]+) .*? lever (-?[\d.]+) hull (-?[\d.]+) thr .*? sect (-?\d+) .*? human (\d) follower (\d)')
BACKS = re.compile(r'HELM B (\d+) cls (\d+) t ([\d.]+) (backs out|has room[^:]*): ahead (-?[\d.]+) of (-?[\d.]+), v (-?[\d.]+)')
PLACE = re.compile(r'HELM T (\d+) cls (\d+) side \d+ t ([\d.]+) .*? hdg (-?[\d.]+) goal -?\d+ -?\d+ at (-?\d+) (-?\d+) .*? hull -?[\d.]+ thr (-?[\d.]+) lever (-?[\d.]+) v (-?[\d.]+)')
# STUCK_LINES: throttle lines a minute needs before it says anything (25.12, BSM03: one line of a boat arriving at the end of its way read as a minute at full throttle)
STUCK_S, STUCK_THR, STUCK_LINES, BACK_MOST, OPEN = 60.0, 0.1, 15, 60.0, 2.0
# keel depth + 1.5 m under which the guard calls the bed shallow (its own draft is not in the log): kept on the low side, a deeper one would call more water "land" and hide harm
SHALLOW = {'TorpedoBoat': 3.0, 'Destroyer': 5.5, 'Submarine': 6.0, 'LandingShip': 4.0, 'Cruiser': 7.5, 'Cargo': 8.0}
# class: type and length of the range's ships (helmrange.lua), whose flights have no BW P lines
CLASSES = {'23': ('Destroyer', 110.0), '18': ('Cruiser', 180.0), '21': ('Cruiser', 175.0), '9': ('BattleShip', 220.0), '2': ('MotherShip', 250.0), '30': ('Submarine', 100.0), '15': ('BattleShip', 220.0), '234': ('Cargo', 180.0)}
BOAT_DRAFT, SHARE, GAP, LOST_S, MIN_ROWS = 3.0, 0.7, 10.0, 20.0, 120   # MIN_ROWS counts seconds UNDER WAY (over 2 m/s)


def read(path):
    r = {'ships': {}, 'rows': {}, 'grounds': [], 'guard': {}, 'trace': {}, 'backs': [], 'places': {}, 'errors': [], 'end': 0.0, 'plant': 0}
    with open(path, encoding='latin1', errors='replace') as f:
        for l in f:
            if 'BW R ' in l:
                m = ROW.search(l)
                if m:
                    t = float(m[1]); r['end'] = max(r['end'], t)
                    r['rows'].setdefault(m[2], []).append({'t': t, 'x': float(m[3]), 'z': float(m[4]), 'h': math.radians(float(m[5])), 'cmd': m[6], 'target': m[7], 'far': float(m[8]), 'leader': m[9], 'player': m[10] == '1'})
            elif 'BW P ' in l:
                m = SHIP.search(l)
                if m: r['ships'][m[1]] = {'cls': m[2], 'type': m[3], 'len': float(m[4]) or 24.0, 'wide': float(m[5]) or 6.0, 'name': m[7]}
            elif 'BW ERROR' in l: r['errors'].append(l.strip()[-160:])
            elif 'HELM GROUND ' in l:
                m = GROUND.search(l)
                if m: r['grounds'].append({'id': m[1], 'cls': m[2], 't': float(m[3]), 'draft': float(m[4]), 'v': float(m[5])})
            elif 'HELM G ' in l:
                m = GUARD.search(l)
                if m: r['guard'].setdefault(m[1], []).append({'t': float(m[2]), 'free': float(m[3]), 'reach': float(m[4]), 'stop': float(m[5]), 'to': float(m[7]), 'thr': float(m[8])})
            elif 'HELM B ' in l:
                m = BACKS.search(l)
                if m: r['backs'].append({'id': m[1], 'cls': m[2], 't': float(m[3]), 'on': m[4] == 'backs out', 'best': float(m[5]), 'needs': float(m[6]), 'v': float(m[7])})
            elif 'HELM T ' in l:
                p = PLACE.search(l)
                if p: r['places'].setdefault(p[1], []).append({'t': float(p[3]), 'h': math.radians(float(p[4])), 'x': float(p[5]), 'z': float(p[6]), 'thr': float(p[8]), 'v': float(p[9])})
                m = TRACE.search(l)
                if m: r['trace'].setdefault(m[1], []).append({'t': float(m[2]), 'mode': int(m[3]), 'gear': int(m[5]), 'ahead': int(m[6]), 'err': float(m[7]), 'lever': float(m[8]), 'hull': float(m[9]), 'sect': int(m[10]), 'follower': m[12] == '1'})
            elif 'plant=' in l and 'helm: law=' in l: r['plant'] = int(re.search(r'plant=(\d+)', l)[1])
    for rows in r['rows'].values():   # speed over ground from the track
        for a, b in zip(rows, rows[1:]): b['v'] = math.hypot(b['x'] - a['x'], b['z'] - a['z']) / max(0.1, b['t'] - a['t'])
        rows[0]['v'] = rows[1]['v'] if len(rows) > 1 else 0.0
    return r


def hull_ground(height, row, length):
    """the highest ground under bow, middle and stern of the true hull"""
    k = (-0.45, 0.0, 0.45)
    return max(height([row['x'] + math.sin(row['h']) * length * q for q in k], [row['z'] + math.cos(row['h']) * length * q for q in k]))


def ahead(height, row, length, shallow, most=1500.0):
    """metres from the bow along the course to the first ground above `shallow`"""
    d = [length * 0.5 + 8.0 * i for i in range(int(most / 8))]
    for x, g in zip(d, height([row['x'] + math.sin(row['h']) * q for q in d], [row['z'] + math.cos(row['h']) * q for q in d])):
        if g > shallow: return x - length * 0.5
    return most


def around(height, row, length, shallow):
    """metres from the hull to the nearest shoal in 24 directions, up to three lengths"""
    best = 3.0 * length
    p = [(best * n / 24.0, math.pi * 2 * i / 24) for n in range(1, 25) for i in range(24)]
    g = height([row['x'] + math.sin(q) * (d + length * 0.5) for d, q in p], [row['z'] + math.cos(q) * (d + length * 0.5) for d, q in p])
    return min([d for (d, _), h in zip(p, g) if h > shallow], default=best)


def rammed(run, ident, t, height, land):
    """another ship's hull within GAP metres of this one in the 10 s before; not a ship that ran onto the same shore (25.12, BSM03: both harbour boats read as rammed)"""
    me = run['ships'].get(ident); mine = [r for r in run['rows'].get(ident, []) if t - 10 <= r['t'] <= t + 1]
    if not me or not mine: return None
    for other, rows in run['rows'].items():
        if other == ident or other not in run['ships']: continue
        o = run['ships'][other]; ashore = False
        for b in rows:
            if ashore: break
            if not t - 10 <= b['t'] <= t + 1: continue
            for a in mine:
                if abs(a['t'] - b['t']) > 1.5 or math.hypot(a['x'] - b['x'], a['z'] - b['z']) > (me['len'] + o['len']) / 2 + 20: continue
                best = 1e9
                for i in range(-4, 5):
                    ax, az = a['x'] + math.sin(a['h']) * me['len'] * i / 8, a['z'] + math.cos(a['h']) * me['len'] * i / 8
                    s = max(-o['len'] / 2, min(o['len'] / 2, (ax - b['x']) * math.sin(b['h']) + (az - b['z']) * math.cos(b['h'])))
                    best = min(best, math.hypot(b['x'] + math.sin(b['h']) * s - ax, b['z'] + math.cos(b['h']) * s - az))
                if best - (me['wide'] + o['wide']) / 2 < GAP:
                    if any(abs(q['t'] - t) <= 10 and hull_ground(height, q, o['len']) > land for q in rows): ashore = True; break
                    return o['name']
    return None


def activity(run, ident, t):
    rows = [r for r in run['rows'].get(ident, []) if r['t'] <= t + 0.5]
    if not rows: return 'no track'
    r = rows[-1]
    if r['leader'] not in ('-', ident): return 'follower' + (' with target' if r['target'] != '-' else '')
    if r['target'] != '-': return 'attack %s at %.0f m' % (r['target'], r['far'])
    if any(q['target'] != '-' for q in rows if q['t'] >= t - LOST_S): return 'lost its target'
    return 'order ' + r['cmd']


def cause(run, ident, t, far):
    """what the captain's guard did in the 15 s before: numbers for the report, no verdict"""
    g = [q for q in run['guard'].get(ident, []) if t - 15 <= q['t'] <= t]
    h = [q for q in run['trace'].get(ident, []) if t - 6 <= q['t'] <= t + 1]
    text = 'guard %d looks, first %.1f s before, free %.0f of %.0f, then rudder %.1f thr %.1f' % (len(g), t - g[0]['t'], g[0]['free'], g[0]['reach'], g[-1]['to'], g[-1]['thr']) if g else 'guard silent for 15 s'
    if h: text += '; mode %d gear %d/%d err %.0f lever %.2f hull %.2f sector %d%s' % (h[-1]['mode'], h[-1]['gear'], h[-1]['ahead'], h[-1]['err'], h[-1]['lever'], h[-1]['hull'], h[-1]['sect'], ' follower' if h[-1]['follower'] else '')
    return text + '; land ahead ' + ', '.join('%.0f m at -%d s' % (d, s) for s, d in far)


def cut(run, until):
    """the first `until` seconds only, so that two flights are compared over the same time"""
    run['rows'] = {i: q for i, q in ((i, [r for r in rows if r['t'] <= until]) for i, rows in run['rows'].items()) if q}
    run['ships'] = {i: s for i, s in run['ships'].items() if i in run['rows']}; run['grounds'] = [g for g in run['grounds'] if g['t'] <= until]
    run['backs'] = [b for b in run['backs'] if b['t'] <= until]
    for k in ('guard', 'trace', 'places'): run[k] = {i: [r for r in rows if r['t'] <= until] for i, rows in run[k].items()}
    run['end'] = min(run['end'], until)
    return run


def harm(run, boats):
    """does the guard keep the boats from their work: its looks and stops, seconds with a target but nearly still, how near they came to a target"""
    looks = [g for i in boats for g in run['guard'].get(i, [])]; rows = [r for i in boats for r in run['rows'].get(i, [])]; armed = [r for r in rows if r['target'] != '-']
    near = sorted(min(r['far'] for r in run['rows'][i] if r['target'] != '-' and r['far'] >= 0) for i in boats if any(r['target'] != '-' and r['far'] >= 0 for r in run['rows'].get(i, [])))
    return '  HARM guard looks %d, of them stops %d; boat seconds with a target %d, nearly still (under 2 m/s) %d; sailed %.1f km; nearest to a target per boat: %s m' % (
        len(looks), sum(1 for g in looks if g['thr'] < 0), len(armed), sum(1 for r in armed if r['v'] < 2.0), sum(r['v'] for r in rows) / 1000, ' '.join('%.0f' % n for n in near) or '-')


BEACH = -2.0    # metres: the bow of a landing ship over ground higher than this = on the beach


def landings(run, height):
    """(landing ships that sailed 300 m or more, [(name, class, seconds from its first move to the beach or None)])"""
    out = []
    for i, s in run['ships'].items():
        rows = run['rows'].get(i, [])
        if s['type'] != 'LandingShip' or len(rows) < 5: continue
        if sum(math.hypot(b['x'] - a['x'], b['z'] - a['z']) for a, b in zip(rows, rows[1:])) < 300: continue
        there = next((r['t'] for r in rows if height([r['x'] + math.sin(r['h']) * s['len'] * 0.45], [r['z'] + math.cos(r['h']) * s['len'] * 0.45])[0] > BEACH), None)
        out.append((s['name'], s['cls'], None if there is None else there - rows[0]['t'], rows[-1]['t']))
    return out


def stuck(run, i):
    """[(from, to, highest throttle in it or None when the log has none)]: the boat stays within its own length of one place for STUCK_S or more"""
    rows, s, out, a = run['rows'].get(i, []), run['ships'][i], [], 0
    while a < len(rows):
        b = a
        while b + 1 < len(rows) and math.hypot(rows[b + 1]['x'] - rows[a]['x'], rows[b + 1]['z'] - rows[a]['z']) < s['len']: b += 1
        t0, t1 = rows[a]['t'], rows[b]['t']
        if t1 - t0 < STUCK_S: a += 1; continue
        # throttle on = on for a whole minute, not one touch of the lever while it moors: the lines of a turning boat come every 2 s
        on = [p for p in run['places'].get(i, []) if t0 <= p['t'] <= t1]; best = None
        for p in on:
            w = [abs(q['thr']) for q in on if p['t'] <= q['t'] <= p['t'] + STUCK_S]
            if p['t'] + STUCK_S <= t1 + 2 and len(w) >= STUCK_LINES: best = max(best or 0.0, sorted(w)[len(w) // 2])
        out.append((t0, t1, best)); a = b + 1
    one = []    # a boat that creeps along in the same jam is one event
    for q in out:
        if one and q[0] - one[-1][1] <= 5 and (q[2] is None or q[2] <= STUCK_THR) == (one[-1][2] is None or one[-1][2] <= STUCK_THR): one[-1] = (one[-1][0], q[1], max((v for v in (q[2], one[-1][2]) if v is not None), default=None))
        else: one.append(q)
    return one


def astern(run, height, open_sea=False):
    """(faults, lines): the ships that back out by HELM B: per class how many times and the longest, and how far from land"""
    by, faults, n = {}, [], len(run['backs'])
    for k, b in enumerate(run['backs']):
        if not b['on']: continue
        s = run['ships'].get(b['id']) or dict(zip(('type', 'len'), CLASSES.get(b['cls'], ('?', 150.0)))); end = next((q['t'] for q in run['backs'][k + 1:] if q['id'] == b['id']), None)
        rows = run['rows'].get(b['id']) or run['places'].get(b['id']) or []
        last = b['t'] + min(BACK_MOST, (end if end is not None else run['end'] or b['t'] + BACK_MOST) - b['t'])
        q = by.setdefault((s['type'], b['cls']), [0, 0.0, 0]); q[0] += 1; q[1] = max(q[1], last - b['t'])
        here = min(rows, key=lambda r: abs(r['t'] - b['t'])) if rows else None
        far = around(height, here, s['len'], -SHALLOW.get(s['type'], 9.5)) if here and abs(here['t'] - b['t']) <= 10 else None
        if open_sea or s['type'] != 'TorpedoBoat' and (far is None or far > OPEN * s['len']):
            q[2] += 1; faults.append('astern in open water: %s cls %s id %s t %.0f, %s, free %.0f of %.0f, v %.1f' % (s['type'], b['cls'], b['id'], b['t'], 'open sea' if open_sea else 'place unknown' if far is None else 'land %.0f m (2 lengths = %.0f; %.0f = none seen)' % (far, 2 * s['len'], 3 * s['len']), b['best'], b['needs'], b['v']))
    return faults, ['  ASTERN %s cls %s: %d times, longest at most %.0f s, in open water %d' % (t, c, q[0], q[1], q[2]) for (t, c), q in sorted(by.items())] or ['  ASTERN none']


def judge(run, height, name=''):
    """(verdict 0 PASS 1 FAIL 2 NO DATA, lines)"""
    out, bad, apart, near, still, jam = [], [], [], [], [], []
    boats = [i for i, s in run['ships'].items() if s['type'] == 'TorpedoBoat']
    # 25.12: the two boats of BSM03 lay at their pier for 1500 s and that read as PASS: only seconds under way count
    count = sum(1 for i in boats for r in run['rows'].get(i, []) if r['v'] > 2.0)
    draft = {}
    for g in run['grounds']: draft.setdefault(g['cls'], g['draft'])
    def event(ident, t, v, land):
        s = run['ships'].get(ident, {'name': '?', 'type': '?', 'cls': '?', 'len': 24.0}); rows = run['rows'].get(ident, [])
        far = [(q, ahead(height, min(rows, key=lambda r: abs(r['t'] - (t - q))), s['len'], land)) for q in (10, 5, 3)] if rows else []
        hit = rammed(run, ident, t, height, land); sel = any(r['player'] for r in rows if abs(r['t'] - t) <= 2)
        why = 'landing ship' if s['type'] == 'LandingShip' else 'rammed by ' + hit if hit else 'the player\'s own' if sel else 'aground from its first line' if rows and t - rows[0]['t'] < 3 else 'lay still already' if rows and v < 0.5 and max((r['v'] for r in rows if t - 5 <= r['t'] <= t), default=9.0) < 0.5 else None
        text = '%s %s %s (cls %s) t %.0f v %.1f, %s; %s' % (name, s['type'], s['name'], s['cls'], t, v, activity(run, ident, t), cause(run, ident, t, far))
        apart.append(why + ': ' + text) if why else bad.append(text)
    for i in boats:
        s = run['ships'][i]; land = -SHARE * draft.get(s['cls'], BOAT_DRAFT); on = close = False; clear = 0.0
        for r in run['rows'].get(i, []):
            if hull_ground(height, r, s['len']) > land:
                if not on: event(i, r['t'], r['v'], land)
                on = True; clear = r['t']
            elif on and r['t'] - clear > 10: on = False     # ten seconds afloat before it counts again
            d = around(height, r, s['len'], land)
            if d < s['len'] and not close and not on: near.append('%s %s t %.0f v %.1f, %.0f m, %s' % (name, s['name'], r['t'], r['v'], d, activity(run, i, r['t']))); close = True
            elif d > 2 * s['len']: close = False
        for t0, t1, thr in stuck(run, i):
            text = '%s %s (cls %s) t %.0f-%.0f within its length, throttle %s, %s' % (name, s['name'], s['cls'], t0, t1, 'not logged' if thr is None else '%.2f' % thr, activity(run, i, t1))
            if thr is None: still.append(text)
            elif thr > STUCK_THR: (apart if any(r['player'] for r in run['rows'][i] if t0 <= r['t'] <= t1) else jam).append('stuck: ' + text)
    ghosts = 0
    for g in run['grounds']:
        s = run['ships'].get(g['id'])
        if s and s['type'] == 'TorpedoBoat': continue       # judged from its own track
        rows = [r for r in run['rows'].get(g['id'], []) if g['t'] - 2.5 <= r['t'] <= g['t'] + 30]
        if s and rows and max(hull_ground(height, r, s['len']) for r in rows) <= -SHARE * g['draft']: ghosts += 1; continue
        event(g['id'], g['t'], g['v'], -SHARE * g['draft'])
    out.append('%s: %d ships, %d torpedo boats, %d boat seconds under way, %.0f s of the mission, plant %d' % (name, len(run['ships']), len(boats), count, run['end'], run['plant']))
    out += ['  BAD ' + b for b in bad] + ['  APART ' + b for b in apart] + ['  NEAR ' + b for b in near] + ['  ' + e for e in run['errors']]
    if ghosts: out.append('  %d HELM GROUND lines not confirmed by the true hull (counted as nothing)' % ghosts)
    if boats: out.append(harm(run, boats))
    out += ['  STILL ' + q for q in still]; back, said = astern(run, height); out += said + ['  BAD ' + q for q in jam + back]
    land = landings(run, height); there = sorted(q[2] for q in land if q[2] is not None)
    if land: out.append('  LANDING %d of %d landing ships under way reached the beach, after %s s' % (len(there), len(land), ' '.join('%.0f' % t for t in there) or '-'))
    tail = '%d groundings by themselves, %d apart, %d approaches under one length' % (len(bad), len(apart), len(near))
    tail += ', %d stuck, %d astern in open water' % (len(jam), len(back))
    if bad or jam or back: out.append('FAIL boats %s: %s' % (name, tail)); return 1, out
    if run['errors'] or not boats or count < MIN_ROWS: out.append('NO DATA boats %s: %d boats, %d boat seconds under way (need %d)' % (name, len(boats), count, MIN_ROWS)); return 2, out
    out.append('PASS boats %s: %s' % (name, tail)); return 0, out


def main(a):
    if len(a) < 2: print(__doc__); return 2
    only = a[0] == 'astern'; a = a[only:]
    import inspect
    from pathlib import Path
    import mklib as mk
    mk.GAME, mk.SUB = Path(a[0]), 1
    World = next(c for _, c in inspect.getmembers(mk, inspect.isclass) if hasattr(c, 'from_scene')); worst = []
    until = float(next((q[6:] for q in a[1:] if q.startswith('until=')), 'inf')); a = [q for q in a if not q.startswith('until=')]
    for pair in a[1:]:
        log, scene = pair.split('=', 1); world = None if scene == 'sea' else World.from_scene(mk.parse_scene(scene)); run = cut(read(log), until)
        height = (lambda x, z: [-200.0 for _ in x]) if world is None else lambda x, z: [float(q) for q in world.height(x, z)]; name = log.split('/')[-3] if log.count('/') > 2 else log
        if only:
            faults, lines = astern(run, height, world is None); lines += ['  BAD ' + f for f in faults]
            # a flight without the look ahead or without one watched ship says nothing
            code = 1 if faults else 0 if run['places'] else 2; lines.append('%s astern %s: %d in open water, %d in all' % (('PASS', 'FAIL', 'NO DATA')[code], name, len(faults), sum(1 for b in run['backs'] if b['on'])))
        else: code, lines = judge(run, height, name)
        print('\n'.join(lines)); worst.append(code)
    return 1 if 1 in worst else 2 if 2 in worst else 0


if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
