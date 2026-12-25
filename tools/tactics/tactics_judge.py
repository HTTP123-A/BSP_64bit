#!/usr/bin/env python3
# tactics_judge.py GUEST64.LOG "T1,T2,..."  - judges the planted tactics cases of tactics_tail.lua. Exit 0 PASS, 1 FAIL.
# tactics_judge.py GUEST64.LOG MISSION       - an ordinary mission: played to its end, no fault, no script error, switches, cost of the step
# tactics_judge.py --selftest               - an invented good log passes, every planted fault is caught.
# The verdict rests on the script's own "TT" lines (positions, targets), so a build without the rules (BIN=base) is judged by the same measure.
# The C++ "aitactics:" lines are only used for the count of the switches and the cost of the step.
import re, sys
QUICK = 20.0    # s: a decision each 2 s + 4 s grace after an order + what the order needs. History: 1 - 3 min to shift fire, x 0.31 = 20 - 55 s
S = re.compile(r'TT S t ([\d.]+) case (\w+) (\w+) id (\d+) hp ([\d.-]+) at (-?\d+) (-?\d+) v (-?[\d.]+) tgt (\S+) d (-?\d+) spread (-?\d+)')
E = re.compile(r'TT E t ([\d.]+) case (\w+) (.+)')
A = re.compile(r'TT A t ([\d.]+) case (\w+) (\w+) at (-?\d+) (-?\d+) h (-?\d+) lead (-?\d+) foe (-?\d+)')
TURN = re.compile(r'aitactics: t (\d+) side \d group #(\d+) .*?turns onto')
H = re.compile(r'TT H t ([\d.]+) (\S+) hit by (\S+) (\w+) own')
HUNT = re.compile(r'aitactics: t (\d+) side \d group #(\d+) .*?(turns onto SS|back to its plan)')
COST = re.compile(r'COST ([\d.]+) ms a frame on average')
COUNTS = {'turns': r'turns onto', 'guns only': r'with its guns only', 'back': r'back to its plan', 'long enough away': r'long enough away', 'stand off': r'DUEL stand off', 'press': r'DUEL press home',
          'close in': r'DUEL close in', 'hold (land)': r'> hold against', 'air alarm': r'AIR ALARM', 'retreats': r' RETREATS', 'comes back': r'COMES BACK'}
class Log:
    def __init__(self, text):
        self.s, self.e, self.a, self.turns, self.cost, self.errors, self.own, self.hunts, self.open = {}, {}, {}, {}, [], [], [], [], {}
        self.on, self.played, self.fault, self.n = 'aitactics: on' in text, 'MISSION RESULT' in text, re.findall(r'.*(?:STOP:|guest fault).*', text)[:1], {k: len(re.findall(p, text)) for k, p in COUNTS.items()}
        for l in text.splitlines():
            if m := HUNT.search(l):                                            # from the first turn onto a submarine to the way back
                if m[3] != 'back to its plan': self.open.setdefault(m[2], float(m[1]))
                elif m[2] in self.open: self.hunts.append((float(m[1]) - self.open.pop(m[2]), self.t0(m[2]), float(m[1])))
            if m := S.search(l):
                self.s.setdefault(m[3], []).append(dict(t=float(m[1]), id=int(m[4]), hp=float(m[5]), x=float(m[6]), z=float(m[7]), v=float(m[8]), tgt=m[9], d=float(m[10]), spread=float(m[11])))
            elif m := A.search(l): self.a.setdefault(m[3], []).append(dict(t=float(m[1]), lead=float(m[7]), foe=float(m[8])))
            elif m := E.search(l): self.e.setdefault(m[2], {}).setdefault(m[3].strip(), float(m[1]))
            elif m := H.search(l): self.own.append((m[2], m[3], m[4]))
            elif 'TT ERROR' in l or 'Lua error' in l or 'LUA ERR' in l: self.errors.append(l.strip()[:160])
            elif m := TURN.search(l): self.turns.setdefault(int(m[2]), []).append(float(m[1]))
            elif m := COST.search(l): self.cost.append(float(m[1]))
    def t0(self, ship): return next((k for k, r in self.s.items() if str(r[0]['id']) == ship), '')
def span(rows, a, b): return [r for r in rows if a <= r['t'] <= b]
def first(rows, f): return next((r['t'] for r in rows if f(r)), None)
def held(rows, low, high):      # seconds in which the ship is between low and high metres of the enemy and does not close (under 5 m/s over ~6 s)
    n = 0.0
    for a, b, c in zip(rows, rows[1:], rows[2:]):
        if low < b['d'] < high and c['t'] > a['t'] and abs(a['d'] - c['d']) / (c['t'] - a['t']) < 5.0: n += c['t'] - b['t']
    return n
def threat(L, n, need, back):
    lead, ev = L.s.get(n + 'lead', []), L.e.get(n, {})
    a, g = ev.get('threat'), ev.get('threat gone')
    if a is None or g is None or not lead or lead[-1]['t'] < g + 60: return need(False, 'the case did not run to its end')
    foe, plan = n + 'foe', back
    need(all(r['tgt'] == plan for r in span(lead, a - 20, a)), f'before the threat: on its order (target {plan})')
    t = first(span(lead, a, g), lambda r: r['tgt'] == foe)
    need(t is not None and t - a <= QUICK, f'turns onto the threat after {"never" if t is None else round(t - a)} s (<= {QUICK:.0f})')
    seq = [r['tgt'] for r in span(lead, a, g)]
    n_sw = sum(x != y for x, y in zip(seq, seq[1:]))
    need(n_sw <= 1, f'no flicker: {n_sw} changes of target in {(g - a) / 60:.1f} min of the threat (<= 1)')
    after = span(lead, g + QUICK, 1e9)
    need(after and all(r['tgt'] == plan for r in after), f'T3 threat gone: back on its order within {QUICK:.0f} s and stays there')
    return lead, a, g
def drift(rows, a, b):            # how far a ship leaves its course (north) between a and b
    r = span(rows, a, b)
    return max((abs(q['x'] - r[0]['x']) for q in r), default=0)
def judge(L, cases):
    out = []
    for n in cases:
        def need(ok, text): out.append((bool(ok), n, text)); return ok
        ev, W = L.e.get(n, {}), lambda k: L.s.get(n + k, [])
        lost = [k for k in ev if k.startswith('LOST')]
        need(not lost, 'no watched ship lost' + (': ' + ', '.join(lost) if lost else ''))
        if n == 'MISSION':
            need(L.on, 'the module is on'); need(L.played, 'the mission played to the end of the test'); need(not L.fault, 'no STOP, no guest fault' + ''.join(L.fault)[:160])
            need(True, 'seen: ' + ', '.join(f'{k} {v}' for k, v in L.n.items()))
        if n == 'T1': threat(L, n, need, n + 'far')
        elif n in ('T2', 'T2A'):
            r = threat(L, n, need, 'none')
            if not isinstance(r, tuple): continue
            lead, a, g = r
            x0 = span(lead, a - 10, a)[-1]['x']
            aside = max(abs(q['x'] - x0) for q in span(lead, a, g))
            if n == 'T2A': need(aside < 150, f'enemy astern: sails on, {aside:.0f} m off its course (< 150)')
            else: need(aside >= 100, f'leaves its course towards the threat: {aside:.0f} m (>= 100)')
            z = [q['z'] for q in span(lead, g + QUICK, 1e9)]
            need(z[-1] - z[0] >= 500 and lead[-1]['v'] > 5, f'the move order goes on: {z[-1] - z[0]:.0f} m towards the place (>= 500), {lead[-1]["v"]:.0f} m/s at the end')
        elif n in ('T4', 'T4N'):
            r = W('cl')
            if not need(len(r) > 20, 'the case ran'): continue
            h = held(r, 13029, 14400)                                          # 13029 m: the reach of the Yamato's guns
            most = 70 if n == 'T4' else 100                                    # T4: the help that arrives ends the wait before its bound of 90 s
            need(15 <= h <= most, f'stands off outside the enemy\'s reach for {h:.0f} s (15 .. {most})')
            need(min(q['d'] for q in r) < 12500, f'then goes in: {min(q["d"] for q in r):.0f} m (< 12500)')
        elif n == 'T4S':
            r = W('bb')
            if not need(len(r) > 20, 'the case ran'): continue
            low = min(q['d'] for q in r)
            need(low <= 5500, f'the stronger one closes in: {low:.0f} m (<= 5500, half its reach)')
            f = [q for q in r if q['t'] > 30]; share = sum(q['tgt'] == 'T4Sca' for q in f) / max(len(f), 1)
            need(share >= 0.9, f'its guns are on the enemy {share:.0%} of the time (>= 90 %)')
        elif n in ('T5', 'T5N'):
            r, air = W('ca'), W('ca') and L.a.get(n + 'air', [])
            if not need(len(r) > 20 and air, 'the case ran, with bombers'): continue
            h = held(r, 9114, 10700)
            need(15 <= h <= 100, f'waits outside the enemy\'s reach for its bombers {h:.0f} s (15 .. 100; the bound is 90)')
            need(min(q['d'] for q in r) < 9000, f'then goes in: {min(q["d"] for q in r):.0f} m (< 9000)')
            near = min(q['foe'] for q in air)
            if n == 'T5':
                there, top, went = first(air, lambda q: q['foe'] < 2500), 0, None      # (a ship broadside on needs its time to turn: when it closes again)
                for q in span(r, there or 1e9, 1e9):
                    top = max(top, q['d'])
                    if q['d'] < top - 100: went = q['t']; break
                need(there and went and went <= there + 60 and top > 9114, f'goes in when they are there: bombers at {there} s, closes again at {went} s (within 60 s) from {top:.0f} m (outside 9114)')
            need(near < 2500 if n == 'T5' else near > 2500, f'the bombers {"were there" if n == "T5" else "never came"} ({near:.0f} m)')
        elif n == 'T6':
            lead, sick, well = W('lead'), W('sick'), W('well')
            a = ev.get('hurt')
            if not need(a and sick and well and lead and sick[-1]['t'] > a + 320, 'the case ran'): continue
            d0 = span(sick, a - 10, a)[-1]['d']; far = max(span(sick, a, a + 280), key=lambda q: q['d'])
            need(min(q['hp'] for q in sick) < 0.3, 'the hurt ship is hurt')
            need(far['d'] - d0 >= 800, f'the hurt ship leaves: {far["d"] - d0:.0f} m further from the enemy (>= 800)')
            last = span(sick, a + 320, 1e9)
            need(last[-1]['d'] < far['d'] - 300, f'and comes back: {far["d"] - last[-1]["d"]:.0f} m nearer again at the end (>= 300)')
            had = [q['tgt'] for q in span(sick, a - 8, a)]; keeps = [q['tgt'] == 'T6bb' for q in span(sick, a, a + 60)]
            need('T6bb' in had and sum(keeps) >= 0.8 * len(keeps), f'on its way out it keeps its target: {sum(keeps)} of {len(keeps)} samples (>= 80 %)')
            L6 = {q['t']: q for q in lead}
            off = max(((q['x'] - L6[q['t']]['x']) ** 2 + (q['z'] - L6[q['t']]['z']) ** 2) ** 0.5 for q in well if q['t'] in L6 and q['t'] > a)
            need(off < 1500, f'the healthy one stays with the leader: at most {off:.0f} m away (< 1500)')
        elif n in ('T6D', 'T6M'):
            lead, sick, a = {q['t']: q for q in W('lead')}, W('sick'), ev.get('hurt')
            if not need(a and lead and sick and sick[-1]['t'] > a + 200, 'the case ran'): continue
            need(min(q['hp'] for q in sick) < 0.3, 'the hurt ship is hurt')
            off = max(((q['x'] - lead[q['t']]['x']) ** 2 + (q['z'] - lead[q['t']]['z']) ** 2) ** 0.5 for q in sick if q['t'] in lead and a < q['t'] < a + 200)
            need(off < 1500, f'{"it cannot get away" if n == "T6D" else "the group is on a move order"}: it stays with its leader, at most {off:.0f} m away (< 1500)')
        elif n == 'T7':
            r = W('lead'); a, g = ev.get('bombers'), ev.get('bombers gone')
            if not need(a and g and r and r[-1]['t'] > g + 100, 'the case ran'): continue
            before = [q['spread'] for q in span(r, a - 20, a)]; during = min(q['spread'] for q in span(r, a, g + 20)); after = [q['spread'] for q in r[-5:]]
            b, c = sum(before) / len(before), sum(after) / len(after)
            need(during <= 0.8 * b, f'the formation closes up: {b:.0f} -> {during:.0f} m to the leader (<= 80 %)')
            need(c >= 0.85 * b, f'and opens again: {c:.0f} m (>= 85 % of before)')
            need(all(abs(q['x'] - r[0]['x']) < 500 for q in r) and all(q['tgt'] == 'none' for q in r), 'the leader keeps its course and does not chase planes')
        elif n == 'T8':
            us, jp, free, end = [W(f'us{i}') for i in range(1, 6)], [W(f'jp{i}') for i in range(1, 9)], ev.get('free'), ev.get('end')
            if not need(free and end and all(us) and all(jp), 'the case ran to its end'): continue
            need(all(q['tgt'] == 'none' for r in us for q in span(r, 20, free - 1)), 'told to hold its fire: no ship of the column gets a target before it is freed')
            at = {}
            for r in us:
                for q in span(r, free + 10, end): at.setdefault(round(q['t'], 1), []).append(q['tgt'])
            top = [max([v.count(k) for k in set(v) if k != 'none'] or [0]) for v in at.values()]
            all5 = sum(k >= 4 for k in top) / max(len(top), 1)
            need(sum(k > 0 for k in top) >= 0.5 * len(top), f'freed, it shoots back in {sum(k > 0 for k in top)} of {len(top)} samples (>= half)')
            need(all5 <= 0.2, f'5 against 8: 4 or more on one ship in {all5:.0%} of the time (<= 20 %)')
            off = drift(jp[0], 30, end)
            need(off < 300, f'the column of 8 keeps its course: its leader {off:.0f} m aside (< 300)')
            bad = [h for h in L.own if h[2] == 'TORPEDO' and h[0].startswith('T8')]
            need(not bad, f'no torpedo hits the own side: {len(bad)}' + (f' ({bad[0][0]} by {bad[0][1]})' if bad else ''))
        elif n in ('T9', 'T9L'):
            ships, a, over, end = [W(f's{i}') for i in range(1, 15)], ev.get('submarine'), ev.get('submarine gone'), ev.get('end')
            if not need(a and over and end and all(ships), 'the case ran to its end'): continue
            need(all(r[-1]['z'] - r[0]['z'] > 500 for r in ships), 'every ship of the rings sails (> 500 m)')
            on = lambda rows: {i for i, r in enumerate(rows) if any(q['tgt'] == n + 'boat' for q in span(r, a, end))}
            off = [drift(r, a, end) for r in ships]
            need(max(off[:6]) < 200, f'no battleship or cruiser leaves its place: at most {max(off[:6]):.0f} m aside (< 200)')
            need(not on(ships[:6]), f'none of them is given the submarine as target: {len(on(ships[:6]))}')
            at = {}
            for i, r in enumerate(ships[6:]):
                for q in span(r, a, end): at.setdefault(round(q['t'], 1), []).append(q['tgt'] == n + 'boat')
            most = max(sum(v) for v in at.values())
            need(1 <= most <= 2, f'destroyers on the submarine at once: {most} (1 .. 2)')
            longest = max((sum(c['t'] - b['t'] for b, c in zip(span(r, a, end), span(r, a, end)[1:]) if b['tgt'] == n + 'boat') for r in ships[6:]), default=0)
            need(longest <= 200, f'none hunts for more than {longest:.0f} s in {end - a:.0f} s (<= 200: 90 s, 60 s back, 90 s)')
            stints = [h[0] for h in L.hunts if re.fullmatch(n + r's\d+', h[1]) and not over - 3 <= h[2] <= over + 9]      # (not those the end of the submarine cut short)
            need(stints and min(stints) >= 40, f'no flick: the shortest of {len(stints)} hunts {min(stints, default=0):.0f} s (>= 40)')
            ring = ships[0]; place = lambda r, t: next(((q['x'] - g['x'], q['z'] - g['z'], q['v'] - g['v']) for q, g in zip(span(r, t, 1e9), span(ring, t, 1e9))), None)
            gap = []
            for r in ships[6:]:
                p, q = place(r, a - 6), place(r, end - 6)
                gap.append((((p[0] - q[0]) ** 2 + (p[1] - q[1]) ** 2) ** 0.5, abs(q[2])) if p and q else (1e9, 0))
            need(max(g[0] for g in gap) <= 400, f'after it every destroyer is in its place in the ring again: at most {max(g[0] for g in gap):.0f} m off (<= 400)')
            need(max(g[1] for g in gap) <= 1.5, f'and sails at its speed: at most {max(g[1] for g in gap):.1f} m/s off (<= 1.5)')
    worst = max([sum(1 for u in ts if t <= u < t + 60) for ts in L.turns.values() for t in ts] or [0])
    out.append((worst <= 3, 'all', f'at most {worst} turns of one group in a minute (<= 3)'))
    if L.cost: out.append((sum(L.cost) / len(L.cost) <= 0.2, 'all', f'the step costs {sum(L.cost) / len(L.cost):.4f} ms a frame on average (<= 0.2)'))
    out.append((not L.errors, 'all', 'no script error' + (': ' + L.errors[0] if L.errors else '')))
    return out
def report(out, quiet=False):
    bad = [o for o in out if not o[0]]
    if not quiet:
        for ok, n, text in out: print(f'  {"ok  " if ok else "FAIL"} {n}: {text}')
    if not quiet: print(f'TACTICS {"FAIL" if bad else "PASS"}: {len(out) - len(bad)} of {len(out)} checks; failed cases: {" ".join(sorted({b[1] for b in bad})) or "none"}')
    return not bad

def invented(plant=''):         # an ideal flight of every case, one fault planted
    o = ['aitactics: t 60 COST 0.0030 ms a frame on average, 0.2 ms at most' if plant != 'slow' else 'aitactics: t 60 COST 0.4 ms a frame on average, 2 ms at most']
    s = lambda t, n, k, tgt='none', d=-1, x=0, z=0, v=16, hp=1, spread=-1: o.append(f'TT S t {t:.1f} case {n} {n}{k} id {dict(T9=900, T9L=950).get(n, 0) + int(k[1:]) if n in ("T9", "T9L") else 7} hp {hp:.2f} at {x:.0f} {z:.0f} v {v:.1f} tgt {tgt} d {d:.0f} spread {spread:.0f}')
    e = lambda t, n, w: o.append(f'TT E t {t:.1f} case {n} {w}')
    for n, plan in (('T1', 'T1far'), ('T2', 'none'), ('T2A', 'none')):
        e(57, n, 'threat'); e(156, n, 'threat gone')
        for t in range(18, 274, 3):
            on = (57 + (24 if plant == 'late' else 7)) <= t <= (190 if plant == 'noback' else 160) and plant != 'blind'
            if plant == 'flick' and on and t % 18 == 0: on = False
            x = 0 if n == 'T2A' and plant != 'drawn' or t < 60 or plant == 'straight' else min(t - 57, 100) * 7
            s(t, n, 'lead', f'{n}foe' if on else plan, 5000, x, (160 if plant == 'stuck' and t > 160 else t) * 16)
    for n in ('T4', 'T4N'):
        for t in range(0, 420, 3): s(t, n, 'cl', n + 'bb', 15000 - 16 * (t if plant == 'nowait' or t < 85 else 85 if t < (125 if n == 'T4' and plant != 'nohelp' else 175) or plant == 'forever' else t - (40 if n == 'T4' and plant != 'nohelp' else 90)))
    for t in range(0, 600, 3): s(t, 'T4S', 'bb', 'none' if plant == 'noguns' else 'T4Sca', 9500 - (3 if plant == 'afar' else 8) * t)
    for n in ('T5', 'T5N'):
        for t in range(0, 300, 3):
            s(t, n, 'ca', n + 'foe', 10700 - 16 * (t if plant == 'nowait' or t < 60 else 60 if t < 120 or plant == 'forever' or plant == 'dawdle' and t < 240 else t - (180 if plant == 'dawdle' else 60)))
            o.append(f'TT A t {t:.1f} case {n} {n}air at 0 0 h 900 lead 5000 foe {7000 if n == "T5N" or plant == "noplanes" else max(500, 8000 - 50 * t)}')
    e(72, 'T6', 'hurt')
    for t in range(0, 480, 3):
        z = 16 * t; s(t, 'T6', 'lead', 'T6bb', 12000 - z, 0, z)
        away = t - 72 if 72 < t < 220 else 148 if 72 < t < 340 or plant == 'nocomeback' else 0 if t <= 72 else 148 - (t - 340)
        s(t, 'T6', 'sick', 'none' if plant == 'ceasefire' and t > 72 else 'T6bb', 11000 + (0 if plant == 'stays' else 14 * away), 0, 0, hp=1 if t < 72 else 0.18)
        s(t, 'T6', 'well', 'none', 11000, 700, z - (0 if plant != 'wellgoes' else max(0, t - 72) * 16))
    for n in ('T6D', 'T6M'):
        e(42, n, 'hurt')
        for t in range(0, 300, 3): s(t, n, 'lead', 'none', 7000, 0, 16 * t); s(t, n, 'sick', 'none', 7000, 400, 16 * t - (16 * max(0, t - 42) if plant == 'runs' + n[2] else 0), hp=1 if t < 42 else 0.18)
    e(200, 'T7', 'bombers'); e(330, 'T7', 'bombers gone')
    for t in range(0, 500, 3): s(t, 'T7', 'lead', 'none', 9000, (t - 200) * 8 if plant == 'chase' and t > 200 else 0, 16 * t, spread=890 if not 240 < t < (999 if plant == 'tight' else 360) or plant == 'open' else 560)
    e(75, 'T8', 'free'); e(260, 'T8', 'end'); [e(50, n, 'submarine') or e(200, n, 'submarine gone') or e(330, n, 'end') for n in ('T9', 'T9L')]
    for t in range(12, 262, 3):
        for i in range(1, 9): s(t, 'T8', f'jp{i}', 'T8us1', 3400, 4 * t if plant == 'breaks' and i == 1 else 0, 16 * t)
        for i in range(1, 6): s(t, 'T8', f'us{i}', f'T8jp{1 if plant == "allonone" else i}' if t > 78 or plant == 'nothold' else 'none', 3400, 3400, 16 * t)
    if plant == 'owntorpedo': o.append('TT H t 90.0 T8jp3 hit by T8jp5 TORPEDO own')
    for t in range(12, 332, 3):
        for i in range(1, 15):
            hunts = i in (7, 8, 9)[:3 if plant == 'three' else 2] and (60 < t < 150 or plant == 'nevercomes') or plant == 'ringturns' and i > 6 and t > 60
            if plant == 'strayed' and i == 7 and t > 60: s(t, 'T9L', 's7', 'none', 3000, 0, 14 * t - 360, 14); continue
            s(t, 'T9L', f's{i}', 'T9Lboat' if i in (7, 8) and 60 < t < 122 else 'none', 3000, 0, 8 * t, 8)
            s(t, 'T9', f's{i}', 'T9boat' if hunts or plant == 'heavytarget' and i == 3 and t > 60 else 'none', 3000, 5 * t if plant == 'heavyleaves' and i == 1 else 0, 8 * t)
    for n, ship, back in (('T9', 907, 66 if plant == 'flickhunt' else 150), ('T9L', 957, 122)):
        o += [f'aitactics: t 60 side 1 group #{ship} (DD, 1 ships) turns onto SS #9: x', f'aitactics: t {back} side 1 group #{ship} back to its plan #0 (its order goes on): x']
    if plant == 'busy': o += [f'aitactics: t {t} side 0 group #7 (CA, 2 ships) turns onto CA #9: x' for t in (100, 110, 120, 130)]
    if plant == 'lua': o.append('lua: TT ERROR boom')
    if plant == 'lost': e(200, 'T6', 'LOST T6well')
    return '\n'.join(o)
def selftest():
    cases = 'T1 T2 T2A T4 T4N T4S T5 T5N T6 T6D T6M T7 T8 T9 T9L'.split()
    good = judge(Log(invented()), cases)
    ok = report(good, True)
    if not ok: report(good)
    whole = 'aitactics: on\nMISSION RESULT\n'
    for p, text, want in (('mission ok', whole, True), ('mission cut', 'aitactics: on\n', False), ('mission stop', whole + 'STOP: x\n', False), ('module off', 'MISSION RESULT\n', False),
                          ('mission lua', whole + 'lua: Lua error: x\n', False)):
        right = report(judge(Log(text), ['MISSION']), True) == want
        print(f'  {p:17s} {"as wanted" if right else "WRONG"}'); ok &= right
    for p, where in dict(blind='T1', late='T1', flick='T1', noback='T1', drawn='T2A', straight='T2', stuck='T2', nowait='T4N', forever='T4N', nohelp='T4', dawdle='T5', afar='T4S', noguns='T4S', noplanes='T5',
                         breaks='T8', allonone='T8', nothold='T8', owntorpedo='T8', heavyleaves='T9', heavytarget='T9', three='T9', ringturns='T9', nevercomes='T9', flickhunt='T9', strayed='T9L',
                         ceasefire='T6', runsD='T6D', runsM='T6M', stays='T6', nocomeback='T6', wellgoes='T6', open='T7', tight='T7', chase='T7', busy='all', slow='all', lua='all', lost='T6').items():
        caught = any(not r[0] and r[1] == where for r in judge(Log(invented(p)), cases))
        print(f'  plant {p:11s} {"caught" if caught else "MISSED"}'); ok &= caught
    print('selftest', 'PASS' if ok else 'FAIL'); return ok
if __name__ == '__main__':
    if sys.argv[1:] == ['--selftest']: sys.exit(not selftest())
    sys.exit(not report(judge(Log(open(sys.argv[1], encoding='utf-8', errors='replace').read()), re.findall(r'\w+', sys.argv[2]))))
