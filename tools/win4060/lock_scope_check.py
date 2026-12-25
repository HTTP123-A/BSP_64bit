"""lock_scope_check.py - lockfix 24.12: the machine lock covers ONLY the game run. Static check of the flight runners.

  python -B tools/win4060/lock_scope_check.py [FILE ...]      default: tools/win4060/w4060_run.sh of this tree; exit 0 = clean, 1 = a finding
  python -B tools/win4060/lock_scope_check.py --plant         the runners of slots (f02e6daeb) and t3prep (57442efbd) must be caught

Inside the lock (from the line that takes it - `take_lock` or `... win4060_lock.py" acquire` - to `rel_lock`, or to the end when the lock is only released
at exit) there must be no: package / overlay staging (p.tar, o.tar, stage_room), test dll build (build_testdll), result fetch (GET), sleep / retry loop
(sleep, Start-Sleep N >= 10, while ... sleep), beat loop. These were the three holds of 24.12: win4060 1 h 48 min (staging inside the lock, t3prep copy),
LG 1 h 25 min (scp of the results hung inside the lock), main 45 min (sleep 300 retry loop inside the lock)."""
import os, re, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__))
START = re.compile(r'^(take_lock\s*$|TOK=\$\(python -B "\$HERE/win4060_lock\.py" acquire)')
END = re.compile(r'^\s*rel_lock\s*$')
BAD = [(re.compile(r'\bsleep\b(?!.*PLANT)'), 'sleep / retry loop'), (re.compile(r'Start-Sleep\s+(\d{2,})'), 'Start-Sleep inside the lock'),
       (re.compile(r'\$T/[po]\.tar|stage_room\.py'), 'package / overlay staging'), (re.compile(r'build_testdll'), 'test dll build'),
       (re.compile(r'(^|[;&|{ ]\s*)GET\s'), 'result fetch (GET)'), (re.compile(r'win4060_lock\.py"? refresh'), 'beat loop (refresh)')]


def check(text, name):
    L = text.replace('\r\n', '\n').split('\n'); out = []; start = None
    for i, l in enumerate(L):
        if l.lstrip().startswith('#'): continue
        if start is None and START.search(l) and not l.lstrip().startswith(('take_lock()', 'plant_ok')): start = i; continue
        if start is not None and END.search(l): break
        if start is None: continue
        for rx, why in BAD:
            if rx.search(l): out.append('%s:%d: %s inside the machine lock: %s' % (name, i + 1, why, l.strip()[:120]))
    if start is None: out.append('%s: no lock taken (no take_lock / acquire line found)' % name)
    return out


def main(a):
    if '--plant' in a:
        bad = []
        for rev, what in (('f02e6daeb', 'slots (fetch + beat loop inside)'), ('57442efbd', 't3prep (staging inside)')):
            t = subprocess.run(['git', 'show', rev + ':tools/win4060/w4060_run.sh'], cwd=HERE, capture_output=True, text=True, encoding='utf-8').stdout
            if not t: print('NOT CAUGHT %s: no commit %s in this repository, nothing was checked' % (what, rev)); bad.append(rev); continue    # review4: an empty text gave the finding "no lock taken" = caught
            f = check(t, rev)
            print('%s %s: %d findings%s' % ('caught' if f else 'NOT CAUGHT', what, len(f), (' (' + f[0].split(': ', 1)[1][:80] + ')') if f else ''))
            if not f: bad.append(rev)
        own = check(open(os.path.join(HERE, 'w4060_run.sh'), encoding='utf-8').read(), 'w4060_run.sh')
        print('this tree: %s' % ('clean' if not own else '; '.join(own)))
        return 1 if bad or own else 0
    files = a or [os.path.join(HERE, 'w4060_run.sh')]; n = 0
    for f in files:
        for l in check(open(f, encoding='utf-8').read(), f): print(l); n += 1
    print('lock_scope_check: %s' % ('OK (nothing but the game run inside the lock)' if not n else '%d findings' % n))
    return 1 if n else 0


if __name__ == '__main__':
    sys.exit(main(sys.argv[1:]))
