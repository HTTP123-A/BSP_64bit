"""test_judge.py - planted cases for tools/helm/judge.py: good logs pass, every planted fault fails.  python -B tools/helm/test_judge.py"""
import os, re, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import judge, boats

SHIPS = (('DD', 25, 1), ('CA', 40, 1), ('BB', 60, 0), ('CV', 50, 0))


def flight(human=True, watch='new', goals=True, old_harness=False, cut=()):
    """a good flight: 4 ships, 45 / 90 / 180 deg at two speeds; each turn = HT ORDER, HELM T, HELM O, HT TURN, HT FIN. watch: new | old | none"""
    out = ['helm: law=1 look=1 trace=1 stat=1 test=turns plant=0']; n = 0
    for j, (k, s, player) in enumerate(SHIPS):
        name = 'X_class_19%d%s' % (40 + j, '' if old_harness else '#p' if player else '#c')
        for speed in ('full', 'half'):
            for deg in (45, 90, 180):
                n += 1; x, z, t0 = 1000 * j, 700 * n, 100.0 + 200 * n; ideal = s * deg / 90.0; pt = ideal * 1.1
                out.append('lua: HT ORDER %s %s goal %d %d' % (k, name, x, z) + ('' if old_harness else ' deg %d speed %s t %.1f v 15.0 side 1' % (deg, speed, t0)))
                if goals: out.append('HELM T %d cls 5 side 0 t %.1f mode 2/1 gear 1/1 err 80.0 want 1 hdg 1 goal %d %d at 0 0 next 1000 rud 1' % (j, t0 + 1, x + 40, z - 30))
                if watch == 'new': out.append('HELM O %d cls 5 side 0 human %d t0 %.1f err0 -%d.0 v0 15.0 goal %d %d lever 0.6 hull 1.9 real 2.0 point %.1f ideal %.1f over 2.0 swings 0 turned %d.0 vmin 11.0 maxrud 1.00 rt 1.5 blocked 0.0 astern 0.0 POINTED'
                                              % (j, player if human else 1 - player, t0 + 0.1, deg, x + 40, z - 30, pt, ideal, deg))
                if watch == 'old': out.append('HELM O %d cls 5 t0 %.1f err0 -%d.0 v0 15.0 goal %d %d lever 0.6 hull 1.9 point %.1f maxrud 1.00 POINTED' % (j, t0 + 0.1, deg, x + 40, z - 30, pt))
                out.append('lua: HT TURN %s %s %d t %.1f ideal %.1f idealfull %.1f ratio 1.10 over 2.0 swings 0 v0 15.0 vmin 11.0 turned %d.0 rudmax -1.00' % (k, name, deg, pt, ideal, ideal, deg))
                if not old_harness: out.append('lua: HT FIN %s %s %d speed %s tfin %.1f idealfin %.1f ratio 1.10 overfin 2.0 turned %d.0 v0 15.0 vmin 11.0 goal %d %d' % (k, name, deg, speed, pt, ideal, deg, x, z))
    return out


GOOD = flight()


def planted(what, by, nth=1, lines_=None):
    """the nth HELM O line of the flight with one thing changed"""
    out = list(lines_ or GOOD); k = [i for i, l in enumerate(out) if l.startswith('HELM O')][nth - 1]
    new = re.sub(what, by, out[k]); assert new != out[k], what
    out[k] = new; return '\n'.join(out)


def drop(word, nth):
    out = list(GOOD); k = [i for i, l in enumerate(out) if word in l][nth - 1]; del out[k]; return '\n'.join(out)


FORM_GOOD = '''HELM STAT t 600 ships 40 groundings 0 land 0 bowdown 0 guard turns 0 stops 0 law 1 otherside 0 hits 0
lua: HT FORM F1#p 45 order player back 80 off 300 end 20 gap 380 F1#p-F1#p.2
lua: HT FORM F1#p 90 order player back 120 off 500 end 20 gap 300 F1#p-F1#p.2
lua: HT FORM F1#p 180 order player back 200 off 900 end 20 gap 90 F1#p-F1#p.2'''
ISLES_GOOD = '\n'.join(['HELM GROUND 1 cls 5 side 0 t 20.0 bow -3 mid -9 draft 9 v 10 pitch 0 avoid 1'] + [
    'lua: HT ORDER K%d X#p goal %d 5 isle 1 t 60.0\nHELM O %d cls 5 side 0 human 1 t0 60.1 err0 1.0 v0 5.0 goal %d 5 lever -1 hull -1 real -1 point 0.0 ideal 0.0 over 0.0 swings 0 turned 0.0 vmin 5.0 maxrud 0.1 rt 1.0 blocked 0.0 astern 0.0 STRAIGHT\n'
    'lua: HT ISLE K%d X#p leg 1 goal %d 5 ARRIVED after 700 nearest 400 at 0 0' % (j, 3000 * j, j, 3000 * j, j, 3000 * j) for j in range(4)] + ['HELM STAT t 900 ships 4 groundings 1 land 0 bowdown 0 guard turns 9 stops 0 law 1 otherside 0 hits 0'])


ISL = '''HELM ISLAND 11 cls 5 ORDER t 30 land at 900 m, water at 2400 m, goal 1 2
HELM ISLAND 12 cls 6 ORDER t 30 land at 900 m, water at 2400 m, goal 1 2
HELM ISLAND 13 cls 7 ORDER t 150 land at 900 m, water at 2400 m, goal 1 2
HELM GROUND 13 cls 7 side 0 t 20.0 bow -3 mid -9 draft 9 v 10 pitch 0 avoid 1
HELM ISLAND 11 cls 5 ARRIVED after 200 s, nearest 100 m, grounded 0
HELM ISLAND 12 cls 6 ARRIVED after 210 s, nearest 100 m, grounded 0
HELM ISLAND 13 cls 7 LATE after 300 s, nearest 900 m, grounded 0'''


def run(kind, text):
    with tempfile.NamedTemporaryFile('w', suffix='.log', delete=False) as f: f.write(text + '\n')
    try:
        return judge.main([kind, f.name])
    finally:
        os.unlink(f.name)


CASES = [
    ('turns good', 'turns', '\n'.join(GOOD), 0),
    ('turns good, 2 of 24 blocked and over the limits: apart, not in the verdict', 'turns', planted(r'point [\d.]+ (.*) blocked 0.0', r'point 200.0 \1 blocked 31.0', 3, planted('blocked 0.0', 'blocked 4.0', 9).split('\n')), 0),
    ('turns planted: too many blocked turns', 'turns', '\n'.join(l.replace('blocked 0.0', 'blocked 9.0') if ' cls 5 side 0 human 1' in l else l for l in GOOD), 2),
    ('turns planted slow (weak rudder)', 'turns', planted(r'ideal ([\d.]+)', 'ideal 10.0'), 1),
    ('turns planted slow: just over 1.20', 'turns', planted(r'point [\d.]+ ideal [\d.]+', 'point 48.4 ideal 40.0', 5), 1),
    ('turns planted slow: a slow rudder (rt 20 s) explains it but does not excuse it', 'turns', planted(r'point [\d.]+ ideal [\d.]+ (.*) rt 1.5', r'point 25.0 ideal 15.0 \1 rt 20.0', 5), 1),
    ('turns planted never pointed (LATE)', 'turns', planted(r'point [\d.]+ (.*) POINTED', r'point -1.0 \1 LATE', 4), 1),
    ('turns planted overshoot 5.0', 'turns', planted('over 2.0', 'over 5.0', 7), 1),
    ('turns planted oscillation', 'turns', planted('swings 0', 'swings 2', 24), 1),
    ('turns: the old Lua numbers alone do not fail a turn (goal 10 deg off the way)', 'turns', '\n'.join(GOOD).replace('ratio 1.10 over 2.0 swings 0 v0', 'ratio 99.00 over 0.0 swings 0 v0', 1), 0),
    ('turns no data', 'turns', 'nothing', 2),
    ('turns planted: no watch at all', 'turns', '\n'.join(flight(watch='none')), 2),
    ('turns planted: the watch of the old program (no ideal)', 'turns', '\n'.join(flight(watch='old')), 2),
    ('turns planted: one order lost (the AI kept the ship)', 'turns', drop('HELM O', 6), 2),
    ('turns planted: the goal of the watch is another one', 'turns', planted(r'goal \d+ \d+', 'goal -2500 -9177', 2), 2),
    ('turns planted: same goal, but the watch of an older order', 'turns', planted(r't0 [\d.]+', 't0 20.0', 2), 2),
    ('turns planted: another order came before the bow pointed (NEW)', 'turns', planted(r'point [\d.]+ (.*) POINTED', r'point -1.0 \1 NEW', 4), 2),
    ('turns planted: the captain wanted no turn (STRAIGHT)', 'turns', planted('POINTED', 'STRAIGHT', 4), 2),
    ('turns planted: err0 only 10 of 45 deg', 'turns', planted('err0 -45.0', 'err0 -10.0', 1), 2),
    ('turns planted: player and computer mixed up', 'turns', '\n'.join(flight(human=False)), 2),
    ('turns planted: one lost AND one slow still FAILs', 'turns', '\n'.join(l for l in planted('over 2.0', 'over 9.0', 7).split('\n') if 'HELM O 0' not in l), 1),
    ('turns good, old helmtest.lua orders (no deg in HT ORDER)', 'turns', '\n'.join(flight(old_harness=True)), 0),
    ('turns planted slow, old helmtest.lua orders', 'turns', planted(r'ideal ([\d.]+)', 'ideal 10.0', 2, flight(old_harness=True)), 1),
    ('form good', 'form', FORM_GOOD, 0),
    ('formlua: HELM HIT of an old program is not counted', 'formlua', FORM_GOOD + '\nHELM HIT 5 cls 9 7 cls 23 t 300.5 v 6.1', 0),
    ('formlua planted: hulls overlap in Lua', 'formlua', FORM_GOOD.replace('gap 90', 'gap -4'), 1),
    ('formlua planted: follower never back', 'formlua', FORM_GOOD.replace('back 200', 'back -1'), 1),
    ('form planted collision', 'form', FORM_GOOD + '\nHELM HIT 5 cls 9 7 cls 23 t 300.5 v 6.1', 1),
    ('form planted: the counter knows a hit without a line', 'form', FORM_GOOD.replace('hits 0', 'hits 2'), 1),
    ('form planted: follower never back', 'form', FORM_GOOD.replace('back 200', 'back -1'), 1),
    ('form planted: follower back late', 'form', FORM_GOOD.replace('back 120', 'back 410'), 1),
    ('form planted: hulls overlap in Lua', 'form', FORM_GOOD.replace('gap 90', 'gap -4'), 1),
    ('form no hit counter', 'form', FORM_GOOD.replace(' hits 0', ''), 2),
    ('form no data', 'form', 'nothing', 2),
    ('isles good (grounding before the order does not count)', 'isles', ISLES_GOOD, 0),
    ('isles planted grounding', 'isles', ISLES_GOOD + '\nHELM GROUND 2 cls 6 side 0 t 95.0 bow 1 mid -2 draft 9 v 8 pitch -3 avoid 1', 1),
    ('isles planted: one order had not ended', 'isles', '\n'.join(l for l in ISLES_GOOD.split('\n') if 'ISLE K3' not in l), 2),
    ('isles planted stuck', 'isles', ISLES_GOOD.replace('ARRIVED', 'STUCK', 1), 1),
    ('isles planted collision', 'isles', ISLES_GOOD + '\nHELM HIT 1 cls 9 2 cls 23 t 300.5 v 6.1', 1),
    ('isles good: a ship that arrived but has no number', 'isles', ISLES_GOOD.replace('HELM O 2 ', 'HELM X 2 '), 0),
    ('isles planted: no number and not arrived', 'isles', ISLES_GOOD.replace('HELM O 2 ', 'HELM X 2 ').replace('K2 X#p leg 1 goal 6000 5 ARRIVED', 'K2 X#p leg 1 goal 6000 5 LATE'), 1),
    ('isles planted: no number, a grounding of a ship nobody can name', 'isles', ISLES_GOOD.replace('HELM O 2 ', 'HELM X 2 ') + '\nHELM GROUND 2 cls 6 side 0 t 95.0 bow 1 mid -2 draft 9 v 8 pitch -3 avoid 1', 1),
    ('isles planted grounding of a ship known only from HELM T', 'isles', ISLES_GOOD.replace('HELM O 2 ', 'HELM X 2 ') + '\nHELM T 2 cls 5 side 0 t 90.0 mode 2/1 goal 6000 5 at 0 0 next 9\nHELM GROUND 2 cls 6 side 0 t 95.0 bow 1 mid -2 draft 9 v 8 pitch -3 avoid 1', 1),
    ('isles good, one ship known only from HELM T', 'isles', ISLES_GOOD.replace('HELM O 2 ', 'HELM X 2 ') + '\nHELM T 2 cls 5 side 0 t 90.0 mode 2/1 goal 6000 5 at 0 0 next 9', 0),
    ('isles no hit counter', 'isles', ISLES_GOOD.replace(' hits 0', ''), 2),
    ('isles no data', 'isles', 'nothing', 2),
    ('island good (grounding before the order does not count)', 'island', ISL, 0),
    ('island planted grounding', 'island', ISL + '\nHELM GROUND 12 cls 6 side 0 t 95.0 bow 1 mid -2 draft 9 v 8 pitch -3 avoid 1', 1),
    ('island planted too few orders', 'island', '\n'.join(l for l in ISL.split('\n') if 'ISLAND 13' not in l), 1),
    ('island no data', 'island', 'nothing', 2),
]


def sweep_case(before, after):
    import shutil, sweep
    root = tempfile.mkdtemp()
    try:
        for name, rows in (('b', before), ('f', after)):
            os.makedirs(os.path.join(root, name))
            for m, (g, l) in rows.items():
                with open(os.path.join(root, name, m + '.log'), 'w') as f:
                    f.write('HELM STAT t 600 ships 40 groundings %d land %d bowdown 1 guard turns 0 stops 0 law 0 otherside 0\nMISSION RESULT %s: 600 s\n' % (g, l, m))
        return sweep.main([os.path.join(root, 'b'), os.path.join(root, 'f')])
    finally:
        shutil.rmtree(root)


SWEEPS = [
    ('sweep fewer groundings after', {'IJN20': (5, 2), 'USN10': (1, 0)}, {'IJN20': (1, 0), 'USN10': (0, 0)}, 0),
    ('sweep planted: more groundings after', {'IJN20': (1, 0)}, {'IJN20': (4, 1)}, 1),
]


# a boat of 24 m that sails east at 20 m/s towards land at x > 1000 (boats.py); stop = where it turns back
def boat_flight(stop, extra='', target='-', kind='TorpedoBoat', leader='-', player=0, start=0, first=-1e9):
    out = ['lua: BW P 7 14 %s 24 6 0 Elco_1' % kind, 'lua: BW P 8 23 Destroyer 115 12 1 Fletcher_1', 'helm: law=1 look=1 trace=1 stat=1 test= plant=0']
    for t in range(200):
        x = start + 20.0 * t; x, h = (x, 90.0) if x <= stop else (max(first, 2 * stop - x), 270.0)
        out.append('lua: BW R %.1f 7 %.1f 0.0 %.1f move %s 300 %s %d' % (t, x, h, target, leader, player))
        out.append('lua: BW R %.1f 8 -5000.0 0.0 0.0 move - -1 - 0' % t)
    return '\n'.join(out) + '\n' + extra


SHOAL = lambda x, z: [5.0 if q > 1000 else -50.0 for q in x]
GROUND_DD = 'HELM GROUND 8 cls 23 side 1 t 50.0 bow -1.0 mid -9.0 draft 4.0 v 9.0 pitch 0.0 avoid 1\n'
BACKS_DD = 'HELM B 8 cls 23 t 50.0 backs out: ahead 90 of 260, v 0.4\nHELM B 8 cls 23 t 70.0 has room or no way astern: ahead 500 of 260, v -2.0\n'


def twins(stop):
    """two boats 8 m apart on the same course"""
    one = boat_flight(stop); return one + re.sub(r'(BW R \S+ )7 (\S+) \S+', r'\g<1>9 \2 14.0', re.sub(r'BW P 7', 'BW P 9', '\n'.join(l for l in one.split('\n') if ' 7 ' in l)))


def jammed(throttle, until=150):
    """boat 9 lies in one place with an order to move; the HELM T lines say its throttle (None: no such line)"""
    out = ['lua: BW P 9 27 TorpedoBoat 24 4 1 PT'] + ['lua: BW R %d.0 9 %.1f 0.0 90.0 moveonpath - -1 - 0' % (t, 100 + t % 9) for t in range(150)]
    if throttle is not None: out += ['HELM T 9 cls 27 side 1 t %d.9 mode 2/1 gear 1/1 err 156.7 want 77.0 hdg -79.6 goal 356 1500 at 100 0 next 466 rud 1.00/1.00 lever 1.00 hull 0.60 thr 0.50 lever %.2f v -1.8 yaw -4.47 lim -1.00/1.00/1.00' % (t, throttle) for t in range(0, until, 2)]
    return boat_flight(700) + '\n'.join(out)


BOATS = [
    ('boats good: turns 300 m before the land', boat_flight(700), 0, 'PASS'),
    ('boats good, but near: listed, no failure', boat_flight(985), 0, 'NEAR'),
    ('boats planted: a boat runs onto the land in an attack', boat_flight(1100, target='Cargo'), 1, 'attack Cargo'),
    ('boats planted: a follower runs onto the land', boat_flight(1100, leader='9'), 1, 'follower'),
    ('boats planted: a grounding of another ship that its track confirms', boat_flight(700, GROUND_DD).replace('8 -5000.0', '8 1010.0'), 1, 'Fletcher'),
    ('boats good: a HELM GROUND line the true hull does not confirm', boat_flight(700, GROUND_DD), 0, 'not confirmed'),
    ('boats good: rammed onto the land, apart', boat_flight(1100).replace('8 -5000.0 0.0', '8 985.0 8.0'), 0, 'APART rammed by Fletcher'),
    ('boats good: the player\'s own boat, apart', boat_flight(1100, player=1), 0, 'APART the player'),
    ('boats good: it lay on the land from the start, apart', boat_flight(1200, start=1100), 0, 'APART aground'),
    ('boats good: a boat that lies still and drifts over the line, apart', boat_flight(700) + '\n'.join('lua: BW P 9 27 TorpedoBoat 24 4 1 PT' if t == 0 else 'lua: BW R %d.0 9 %.1f 0.0 90.0 stop - -1 - 0' % (t, 960 + 0.3 * t) for t in range(190)), 0, 'APART lay still'),
    ('boats planted: a slow boat that runs onto the land', boat_flight(700) + '\n'.join('lua: BW P 9 27 TorpedoBoat 24 4 1 PT' if t == 0 else 'lua: BW R %d.0 9 %.1f 0.0 90.0 move - -1 - 0' % (t, 900 + 1.0 * t) for t in range(190)), 1, 'BAD test TorpedoBoat PT'),
    ('landing: a landing ship on its beach is counted there, no grounding', boat_flight(700).replace('BW P 8 23 Destroyer 115 12', 'BW P 8 91 LandingShip 40 8') + '\n'.join('lua: BW P 9 91 LandingShip 40 8 1 LST' if t == 0 else 'lua: BW R %d.0 9 %d 0.0 90.0 land - -1 - 0' % (t, 10 * t) for t in range(110)) + '\nHELM GROUND 9 cls 91 side 1 t 100.0 bow 1.0 mid -2.0 draft 3.0 v 9.0 pitch 0.0 avoid 1', 0, 'LANDING 1 of 1'),
    ('landing planted: one never comes to the beach', boat_flight(700) + '\n'.join('lua: BW P 9 91 LandingShip 40 8 1 LST' if t == 0 else 'lua: BW R %d.0 9 %d 0.0 90.0 land - -1 - 0' % (t, 5 * t) for t in range(110)), 0, 'LANDING 0 of 1'),
    ('boats planted: two boats hit the shore side by side, both count', twins(1100), 1, 'FAIL boats test: 2 groundings by themselves, 0 apart'),
    ('boats planted: stuck with throttle on', jammed(0.5), 1, '1 stuck'),
    ('boats planted: the same boat backing and filling (throttle both ways)', jammed(-0.6), 1, '1 stuck'),
    ('boats good: it lies still with the throttle off', jammed(0.0), 0, 'PASS'),
    ('boats good: still, the log has no throttle: listed only', jammed(None), 0, 'STILL'),
    ('boats good: it came to rest, one throttle line of the arrival: listed only', jammed(1.0, 2), 0, 'STILL'),
    ('boats planted: stuck, the throttle known for 40 s of the minute', jammed(1.0, 40), 1, '1 stuck'),
    ('astern planted: a destroyer backs out in open water', boat_flight(700, BACKS_DD), 1, '1 astern in open water'),
    ('astern good: a destroyer backs out close to land', boat_flight(700, BACKS_DD).replace('8 -5000.0 0.0 0.0', '8 850.0 0.0 0.0'), 0, 'Destroyer cls 23: 1 times, longest at most 20 s, in open water 0'),
    ('astern good: a torpedo boat backs out', boat_flight(700, BACKS_DD.replace('8 cls 23', '7 cls 14')), 0, 'TorpedoBoat cls 14: 1 times'),
    ('boats no data: no boats in the mission', boat_flight(700, kind='Cargo'), 2, 'NO DATA'),
    ('boats no data: the boats never leave the pier', re.sub(r'(BW R \S+ 7) \S+', r'\1 100.0', boat_flight(700)), 2, 'NO DATA'),
    ('boats no data: the recorder broke', boat_flight(700, 'lua: BW ERROR x'), 2, 'NO DATA'),
    ('boats no data: an empty log', 'nothing', 2, 'NO DATA'),
]


def boat_case(text):
    with tempfile.NamedTemporaryFile('w', suffix='.log', delete=False) as f: f.write(text)
    try: code, lines = boats.judge(boats.read(f.name), SHOAL, 'test')
    finally: os.unlink(f.name)
    return code, '\n'.join(lines)


def main():
    bad = 0
    for name, text, want, word in BOATS:
        got, said = boat_case(text); ok = got == want and word in said
        bad += not ok
        print('%s %s (exit %d, want %d)' % ('ok  ' if ok else 'BAD ', name, got, want) + ('' if ok else '\n' + said))
    for name, before, after, want in SWEEPS:
        got = sweep_case(before, after)
        ok = got == want
        bad += not ok
        print('%s %s (exit %d, want %d)' % ('ok  ' if ok else 'BAD ', name, got, want))
    for name, kind, text, want in CASES:
        got = run(kind, text)
        ok = got == want
        bad += not ok
        print('%s %s (exit %d, want %d)' % ('ok  ' if ok else 'BAD ', name, got, want))
    print('test_judge: %d of %d cases right' % (len(CASES) + len(SWEEPS) + len(BOATS) - bad, len(CASES) + len(SWEEPS) + len(BOATS)))
    return 1 if bad else 0


if __name__ == '__main__':
    sys.exit(main())
