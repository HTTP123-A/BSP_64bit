"""subspeed_judge.py LOG [--global] [--seen GUEST64_LOG] | --selftest : the verdict of SUBSPEED flights (subspeed_tail.lua) from engine.log / guest64.log.
PASS: the boat is as fast as its class on the surface and as ShipGlobals.RealismSubmergedKnots says below (each level: the fastest of its last six lines, 6 %: a Gato at 0.45 of its speed is only 8 % off);
stage 4: at periscope depth with an order of 2.5 m/s the boat makes 2.5 m/s (10 %; the exe divides by the surface speed: 0.9 to 1.1 m/s; own/ships/depth_speed.h);
every question to GetBorderCross from a place on the map was answered with a place on the border (big_map). --seen: stage 5, a surfaced boat at 1:00: the first sightings by eye reach the night factor x the boat's night size (tests/detection/judge_flight.py), at least one.
--global: the package has sub_speed=0 or the old data
(the submerged speed is 0.45 of the surface): the run that must be told apart."""
import os, re, sys
KN = 0.514444; HERE = os.path.dirname(os.path.abspath(__file__))
ROWS = os.path.join(HERE, '..', '..', 'sub', 'fx', 'zz_realism_x_sub_speed.lua')
def knots(): return {int(a): float(b) for a, b in re.findall(r'^\s*\[(\d+)\]\s*=\s*([\d.]+)', open(ROWS, encoding='utf-8').read(), re.M)}
def judge(text, by_global=False):
    bad, told = [], []
    m = re.search(r'SBS boat (.*) class (.*) id (\d+) MaxSpeed ([\d.]+)', text)
    if not m: return ['no boat line'], told
    cls, top = int(m[3]), float(m[4]); below = 0.45 * top if by_global else knots()[cls] * KN; levels = {}
    for lv, now, y, v in re.findall(r'SBS t \d+ ordered (\d) level (\S+) y (-?[\d.]+) speed (-?[\d.]+)', text): levels.setdefault(int(lv), []).append((float(y), abs(float(v))))
    for lv in range(4):
        rows = levels.get(lv, [])[-6:]
        if len(rows) < 6: bad.append('level %d: %d lines' % (lv, len(rows))); continue
        y, v = rows[-1][0], max(r[1] for r in rows); want = below if y < -3 else top
        told.append('level %d (%.0f m): %.1f kn' % (lv, y, v / KN))
        if (lv > 0) != (y < -3): bad.append('level %d at %.1f m' % (lv, y))
        if abs(v / want - 1) > 0.06: bad.append('level %d: %.1f kn, want %.1f' % (lv, v / KN, want / KN))
    rows = levels.get(4, [])[-6:]; v = sorted(r[1] for r in rows)[len(rows) // 2] if rows else 0.0; slow = 2.5 * (0.45 if by_global else 1)
    told.append('2.5 m/s ordered below: %.2f' % v)
    if len(rows) < 6 or not all(r[0] < -3 for r in rows): bad.append('stage 4: %d lines, or not submerged' % len(rows))
    elif abs(v / slow - 1) > 0.1: bad.append('stage 4: %.2f m/s, ordered 2.5' % v)
    asked = re.findall(r'SBS border (\w+) (crosses|\S+)', text)
    if len(asked) != 5: bad.append('%d of 5 border answers' % len(asked))
    bad += ['border from %s: %s' % a for a in asked if a[1] != 'crosses']
    if 'SBS ERROR' in text or 'SBS boat lost' in text: bad.append('script error or boat lost')
    return bad, told
def sample(below, border='crosses 0 0 -50000', top=12.14, cls=93, slow=2.5):
    t = 'SBS boat JapSub1 class X id %d MaxSpeed %.2f\n' % (cls, top) + ''.join('SBS border p%d %s\n' % (i, border if i == 1 else 'crosses 1 0 2') for i in range(5))
    return t + ''.join('SBS t %d ordered %d level %d y %.1f speed %.2f\n' % (lv * 180 + 5 * i, lv, lv, (-0.5, -11, -40, -80)[lv], (below if lv else top)) for lv in range(4) for i in range(36)) + ''.join('SBS t %d ordered 4 level 1 y -11.0 speed %.2f\n' % (720 + 5 * i, slow) for i in range(36))
def seen(text):
    sys.path.insert(0, os.path.join(HERE, '..', '..', '..', 'src', 'x64', 'clean', 'tests', 'detection')); import judge_flight
    rows = [m for m in judge_flight.LINE.finditer(text) if m[5] in judge_flight.NIGHT_SIZE and not m[6] and m[7] == 'eye' and float(m[11]) <= 4]
    if not rows: return ['night: nobody sees the surfaced boat by eye at 700 m'], []
    bad = [b for b in judge_flight.judge('\n'.join(re.findall(r'realism: open fire DD.*', text) + [m[0] for m in rows]), 'night', 1)[1] if 'only one side' not in b]
    return bad, ['surfaced boat at night by eye at ' + ', '.join('%s m (reach %s, by day %s)' % (m[8], m[9], m[10]) for m in rows[:3])]
def main():
    if '--selftest' in sys.argv:
        ok = not judge(sample(8 * KN))[0] and not judge(sample(8.75 * KN, top=10.8, cls=30))[0]; row = 'realism: open fire DD 0.80 CL\ndetection: t 950.0 s: side 0 class 23 sees side 1 class 93 by eye at %d m; reach %d m, day reach 5833 m; hour 1.00 night 0.30 weather 1.00 lookout 1.00 light 1.00'
        ok = ok and not seen(row % (700, 875))[0]; caught = [bool(seen(row % (1500, 1750))[0]), bool(seen('')[0]), bool(seen((row % (700, 875)).split('\n', 1)[1])[0])] + [bool(judge(s)[0]) for s in (sample(8 * KN, slow=0.85), sample(8 * KN).split('SBS t 720')[0], sample(0.45 * 12.14), sample(0.45 * 10.8, top=10.8, cls=30), sample(8 * KN, 'nil'), sample(12.14), sample(8 * KN).replace('ordered 3', 'ordered 2'), '')]
        print('subspeed_judge selftest %s: good run %s, %d of %d plants caught' % ('PASS' if ok and all(caught) else 'FAIL', ok, sum(caught), len(caught))); return 0 if ok and all(caught) else 1
    bad, told = judge(open(sys.argv[1], encoding='latin-1').read(), '--global' in sys.argv)
    if '--seen' in sys.argv:
        more, line = seen(open(sys.argv[sys.argv.index('--seen') + 1], encoding='latin-1').read()); bad += more; told += line
    print('SUBSPEED %s | %s%s' % ('FAIL' if bad else 'PASS', '; '.join(told), ' | ' + '; '.join(bad) if bad else '')); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
