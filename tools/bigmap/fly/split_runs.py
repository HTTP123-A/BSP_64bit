"""split_runs.py FLIGHT_DIR LOG_ID  - a Windows checkpoint flight plays the mission twice in one process: cuts run/engine.log and run/guest64.log at the second start into run/ and run2/."""
import os, re, sys


def cut(p, q, rx):
    t = open(p, encoding='latin-1', newline='').read() if os.path.exists(p) else ''; m = list(re.finditer(rx, t, re.M))
    if len(m) < 2: return False
    i = m[1].start(); os.makedirs(os.path.dirname(q), exist_ok=True); open(q, 'w', encoding='latin-1', newline='').write(t[i:]); open(p, 'w', encoding='latin-1', newline='').write(t[:i]); return True


d, i = sys.argv[1:3]
a = cut(d + '/run/engine.log', d + '/run2/engine.log', r'^.*\bMK %s init .*$' % re.escape(i)); b = cut(d + '/run/guest64.log', d + '/run2/guest64.log', r'^.*MISSION start\b.*$')
print('split_runs: engine.log %s, guest64.log %s' % tuple('cut at the second start' if x else 'has only one start' for x in (a, b)))
