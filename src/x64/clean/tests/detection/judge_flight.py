# judge_flight.py - did the detection rules work in a flight? Reads the "detection: t ..." lines of bsp_ultra.log ([realism] detection_log=1).
#   python -B judge_flight.py <bsp_ultra.log> day|night [--least N]     exit 0 PASS, 1 FAIL, 2 no such line (the row or the key is off)
#   python -B judge_flight.py --selftest
# PASS: at least N first detections (default 4), both sides among the observers, no detection beyond its reach, and
#   night: every sighting by eye has the night factor (0.30 x lookout x light, a gun flash at most 2 x that), Japanese lookouts 1.25; radar unchanged by the hour
#   day:   a sighting by eye reaches as far as the table says (x weather)
#   A script that cut every sensor itself ("script 0.50", in both reaches already): of its cut and the night the eye has the stronger one, not both.
#   night, a surfaced submarine: the class's share of tools/sub/fx/zz_realism_x_sub_night.lua on top ([realism] night_size); without the file in the game's data it FAILS
#   Always: the line "realism: open fire" stands in the log: the C++ got ShipGlobals from the mission's Lua state (autoload/shipglobals.lua of tools/sub/fx).
#   Until 24.12 it never did; lookouts, radar sizes, night sizes and open-fire shares were 1 in every flight, and this judge passed them (it read the 1 from the log).
#   night: once Japanese eyes (side 1) made 10 sightings, one of them has a lookout above 1.
import os, re, sys
TABLES = re.compile(r'realism: open fire DD ([\d.]+)')
NIGHT_SIZE = dict(re.findall(r'(?m)^\s*\[(\d+)\] = ([\d.]+),', open(os.path.join(os.path.dirname(os.path.abspath(__file__)), *['..'] * 5, 'tools', 'sub', 'fx', 'zz_realism_x_sub_night.lua'), encoding='utf-8').read()))
LINE = re.compile(r'detection: t ([\d.]+) s: side (\d) class (\d+) sees side (\d) class (\d+)( \(submerged\))? by (eye|radar|sonar) at (\d+) m; reach (\d+) m, day reach (\d+) m; '
                  r'hour ([\d.]+) night ([\d.]+) weather ([\d.]+) lookout ([\d.]+) light ([\d.]+)(?: script ([\d.]+))?')
def judge(text, when, least=4):
    rows = [m.groups() for m in LINE.finditer(text)]; bad = []; first = {}
    if not TABLES.search(text): bad.append('no line "realism: open fire": the tables of ShipGlobals never reached the C++ (autoload/shipglobals.lua missing?)')
    japan = [float(r[13]) for r in rows if r[1] == '1' and r[3] != '1' and r[6] == 'eye' and (float(r[10]) <= 4 or float(r[10]) >= 22)]
    if when == 'night' and len(japan) >= 10 and max(japan) <= 1.0: bad.append('%d sightings by Japanese eyes at night, no lookout above 1.00' % len(japan))
    if not rows: return 2, ['no "detection: t" line'], first
    for t, side, watch, other, target, sub, by, at, reach, day, hour, night, weather, lookout, light, script in rows:
        at, reach, day, hour, night, weather, lookout, light = map(float, (at, reach, day, hour, night, weather, lookout, light)); what = 't %s class %s sees %s by %s' % (t, watch, target, by)
        cut = min(1.0, float(script or 1)); first[(side, watch, target, by)] = (at, reach, day)
        dark = hour <= 4 or hour >= 22
        if at > reach * 1.01 + 2: bad.append('%s at %d m, beyond its reach of %d m' % (what, at, reach))
        if dark != (when == 'night'): bad.append('%s: hour %.2f in a %s flight' % (what, hour, when)); continue
        if by == 'radar' and not sub and reach > day * 1.01: bad.append('%s: radar reaches %d m, its table says %d' % (what, reach, day))
        if by != 'eye' or sub: continue
        boat = dark and target in NIGHT_SIZE                                 # first seen because it fired its deck gun: reported, too (the log cannot tell that from a missing night size)
        if boat: light *= float(NIGHT_SIZE[target])
        want = min(1.0, (night if dark else 1.0) * weather / cut) * lookout * light; share = reach / day if day else 0
        if dark and night > 0.99: bad.append('%s: no night factor at %.2f h' % (what, hour))
        if not (want * 0.98 <= share <= min(1.0, want * (2.0 if dark and not boat else 1.0)) * 1.02): bad.append('%s: reach %.2f of the day, wanted %.2f' % (what, share, want))
    if len(first) < least: bad.append('%d first detections, at least %d wanted' % (len(first), least))
    if len({k[0] for k in first}) < 2: bad.append('only one side detects anything')
    return (1 if bad else 0), bad, first
def selftest():
    row = 'detection: t %.1f s: side %d class %d sees side %d class %d by %s at %d m; reach %d m, day reach %d m; hour %.2f night %.2f weather 1.00 lookout %.2f light 1.00\n'
    night = ''.join(row % x for x in ((5, 0, 26, 1, 69, 'radar', 4600, 4650, 4650, 1, .3, 1), (6, 1, 69, 0, 26, 'eye', 3800, 3886, 10362, 1, .3, 1.25), (9, 0, 26, 1, 69, 'eye', 3100, 3109, 10362, 1, .3, 1), (9, 0, 23, 1, 73, 'eye', 4000, 4715, 7858, 1, .3, 1), (12, 1, 73, 0, 30, 'eye', 1000, 1094, 5833, 1, .3, 1.25)))
    night = 'realism: open fire DD 0.80 CL 0.75 CA 0.75 BB 0.70, 14 submerged speeds\n' + night; dull = ''.join(row % (20 + i, 1, 69, 0, 40 + i, 'eye', 3000, 3109, 10362, 1, .3, 1) for i in range(10))
    plain = night.replace('lookout 1.25', 'lookout 1.00').replace('at 3800 m; reach 3886', 'at 3100 m; reach 3109').replace('at 1000 m; reach 1094', 'at 800 m; reach 875') + dull
    good = judge(night, 'night')[0] == 0 and judge(night + dull, 'night')[0] == 0; missed = []
    for what, text, when in (('the row is off', '', 'night'), ('no night in the reach', night.replace('reach 3109 m, day', 'reach 10362 m, day'), 'night'), ('seen beyond the reach', night.replace('at 3100 m', 'at 5200 m'), 'night'),
                             ('night flight judged as day', night, 'day'), ('the tables never reached the C++', night.split('\n', 1)[1], 'night'), ('no good lookouts', plain, 'night'), ('one side only', night.replace('side 1 class', 'side 0 class').replace('sees side 0', 'sees side 1'), 'night'), ('a boat as large as by day', night.replace('at 1000 m; reach 1094', 'at 1000 m; reach 2187'), 'night'), ('the clock has no night value', night.replace('night 0.30', 'night 1.00'), 'night')):
        if judge(text, when)[0] == 0: missed.append(what)
    print('judge_flight selftest: %s' % ('ok, 9 plants caught' if good and not missed else 'FAILED: ' + '; '.join(missed or judge(night, 'night')[1]))); return 0 if good and not missed else 1
if __name__ == '__main__':
    if '--selftest' in sys.argv: sys.exit(selftest())
    code, bad, first = judge(open(sys.argv[1], encoding='utf-8', errors='replace').read(), sys.argv[2], int(sys.argv[sys.argv.index('--least') + 1]) if '--least' in sys.argv else 4)
    for (side, watch, target, by), (at, reach, day) in sorted(first.items()): print('side %s class %-5s -> class %-5s by %-5s at %6d m (reach %d, by day %d)' % (side, watch, target, by, at, reach, day))
    print('\n'.join(bad[:20])); print('detection %s: %s' % (sys.argv[2], ('PASS', 'FAIL', 'NO LINES')[code])); sys.exit(code)
