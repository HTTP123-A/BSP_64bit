"""flak_judge.py RUN [--plant PLANT_RUN] [--job JOBDIR] - [flak_splash]: flak bursts and shell splashes by calibre (own/fx/flak_splash.cpp), one run folder of
either platform. One line PASS / FAIL / INCONCLUSIVE.
 PASS  the settings arrived (enabled 1), >= 20 bursts and >= 40 splashes started, 0 missing (row not loaded), 0 refused, 0 "not loaded" lines, the class table was
       read for >= 3 splash sizes, mission loaded, 0 Lua errors, 0 faults, frame time as in the plant flight (--plant).
 FAIL  anything of that missing; the plant flight (enabled=0) fails: nothing is started and no count line exists.
 INCONCLUSIVE  the settings asked in job.env did not arrive, or no "flak splash: enabled" line, or no mission ran.
The log counts burst / splash, near / far, not the row: per-row starts come from flights whose map holds one row each
(rows.txt in the job: "flak rows|splash row"); such a run prints ROWS with its counts instead of PASS."""
import os
import re
import sys
from fx_judge_common import Run, args, verdict

SIZES = {1074: 'S', 1075: 'M', 1076: 'L', 1077: 'H', 1078: 'X'}


def judge(d, plant=None, job=None):
    r = Run(d, job); log = r.log
    m = re.search(r'flak splash: enabled (\d), near', log)
    bad, f = r.base()
    if not m: return verdict('FLAK', r, 'INCONCLUSIVE', 'no "flak splash: enabled" line', '')
    asked = r.asked('flak_splash.enabled')
    if asked is not None and asked != m[1]: return verdict('FLAK', r, 'INCONCLUSIVE', 'asked enabled=%s, the game has %s' % (asked, m[1]), '')
    if 'mean' not in f: return verdict('FLAK', r, 'INCONCLUSIVE', '; '.join(bad), 'enabled ' + m[1])
    lines = re.findall(r'flak splash: t (\d+) \| flak (.*?) \| splash (.*)', log); n = {'flak': {}, 'splash': {}}
    if lines:
        for k, s in zip(('flak', 'splash'), lines[-1][1:]):
            q = re.search(r'started (\d+)/(\d+) recycled (\d+) refused (\d+) culled (\d+) stock (\d+) missing (\d+)', s)
            n[k] = dict(zip(('near', 'far', 'recycled', 'refused', 'culled', 'stock', 'missing'), map(int, q.groups())))
    z = lambda k, x: n[k].get(x, 0)
    got = {k: z(k, 'near') + z(k, 'far') - z(k, 'missing') for k in n}
    rows = {'FlakBursts': set(), 'Splashes': set()}
    for t, row in re.findall(r'flak splash: bullet \d+ (FlakBursts|Splashes) near (\d+)', log): rows[t].add(int(row))
    absent = sorted(set(re.findall(r'flak splash: Effects\[(\d+)\] is not loaded', log)))
    only = None
    p = os.path.join(d, 'job', 'rows.txt')
    if os.path.exists(p): only = open(p).read().strip()
    if m[1] == '0': bad.append('enabled 0: the game\'s bursts and splashes')
    if not lines: bad.append('no count line')
    if only is None:
        if got['flak'] < 20: bad.append('%d flak bursts started' % got['flak'])
        if got['splash'] < 40: bad.append('%d splashes started' % got['splash'])
        if len(rows['Splashes']) < 3: bad.append('%d splash sizes known' % len(rows['Splashes']))
    for k in n:
        if z(k, 'missing'): bad.append('%d %s not loaded' % (z(k, 'missing'), k))
        if z(k, 'refused'): bad.append('%d %s refused' % (z(k, 'refused'), k))
    if absent: bad.append('Effects %s not loaded' % ','.join(absent))
    cost = 'frame %.1f / worst 10 s %.1f ms' % (f['mean'], f['worst'])
    if plant:
        slow, cost = r.cost(Run(plant))
        if slow: bad.append(slow)
    facts = 'enabled %s | ' % m[1]
    if only is not None: facts += 'map holds only flak rows %s, splash row %s | ' % tuple(only.split('|'))
    facts += ' | '.join('%s started %d (near %d far %d) recycled %d refused %d culled %d stock %d missing %d' % (
        k, got[k], z(k, 'near'), z(k, 'far'), z(k, 'recycled'), z(k, 'refused'), z(k, 'culled'), z(k, 'stock'), z(k, 'missing')) for k in n)
    facts += ' | rows of the loaded classes: flak %s, splash %s | %s | Lua errors %d, faults %d' % (
        ','.join(map(str, sorted(rows['FlakBursts']))) or '-', ','.join('%s=%d' % (SIZES.get(x, '?'), x) for x in sorted(rows['Splashes'])) or '-', cost, f['lua'], f['fault'])
    if only is not None and not bad: return verdict('FLAK', r, 'ROWS', '', facts)      # a count per calibre row, no verdict (0 = nobody fired that calibre)
    return verdict('FLAK', r, 'FAIL' if bad else 'PASS', '; '.join(bad), facts)


if __name__ == '__main__': d, p, j = args(sys.argv[1:], __doc__); sys.exit(judge(d, p, j))
