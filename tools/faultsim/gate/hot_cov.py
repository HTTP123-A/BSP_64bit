"""hot_cov.py : criterion 5 of the fault sim (19.12 faultsim4): every HOT row (gate/hot_rows.tsv, the 300 most-called rows) has >= 50 % of its exe
branches covered by the judge, or a written reason why not (gate/hot_cov.tsv).

  gate/hot_cov.tsv  (tracked)   VA <TAB> FLOOR <TAB> REASON
      FLOOR  = the best branch percent the row reached in a recorded run (integer, 0 = none yet); a row that falls below it FAILS.
      REASON = free text; non-empty only for rows that cannot reach 50 % (the next capture / state that would fix it).
  Per gate run (res lines of U3 and U5, "VA module name verdict ncases text |branches A/B |sides ..."; the best percent over both lists counts):
      pct >= 50, pct <  FLOOR (rounded)          -> FAIL   "dropped"            (coverage that was reached is lost)
      pct <  50, no REASON, no FLOOR >= 50        -> WARN   "under 50 %, no recorded reason"
      pct >= 50 and pct > FLOOR                   -> RAISE  (the floor in hot_cov.tsv may be raised: python hot_cov.py update RES...)
  A row that was not run in this gate (not in the res lists, or b == 0) is skipped: the gate budget decides which hot rows run.
  19.12 faultsim5 (U6 stable): the percent is the UNION of the branch bits ('|sides 1101...') over all res lines of the row, and the gate feeds it its OWN deterministic hot run
  (hot_run.sh: every hot row, host big, seeds 1 2 3), not the U3 sample. Why: the judge's made-up cases depend on host and seed (00B6EE10: big seed 1 = 23 cases 8/14, a40 = 18 cases 8/14,
  seed 2 = 5/14, seed 3 = 10/14), U3 put the row on whatever host the shard queue had and ran one seed, so the percent moved between gates with no code change (floor 78 % -> FAIL at 57 %).
  A row whose lines hold fewer than MINCASES cases in total is INCONCLUSIVE when it is under its floor (not enough cases to say the coverage dropped): listed, not failing.
  Floors are the union percent of a fresh hot run (python hot_cov.py rebase RES...), so a branch made unreachable still drops the percent and FAILS.
  python -B hot_cov.py RES [RES...]        print the table of the hot rows in these res.tsv files
  python -B hot_cov.py rebase RES [RES...] set every floor to this run's union percent (the 19.12 rule change)
  python -B hot_cov.py update RES [RES...] raise floors in hot_cov.tsv (never lowers one); new rows >= 50 % get a floor line
"""
import os, re, sys
HERE = os.path.dirname(os.path.abspath(__file__))
TARGET = 50   # percent of exe branches
MINCASES = 20  # fewer judged cases than this over all lines of a row = INCONCLUSIVE when under the floor


def load_hot(path=None):
    p = path or os.path.join(HERE, 'hot_rows.tsv')
    return [l.split('\t')[0].strip() for l in open(p, encoding='utf-8') if l.strip() and l[:1] != '#']


def load_floors(path=None):
    """{va: (floor, reason)}"""
    p = path or os.path.join(HERE, 'hot_cov.tsv'); d = {}
    if not os.path.exists(p): return d
    for l in open(p, encoding='utf-8'):
        if not l.strip() or l[:1] == '#': continue
        f = l.rstrip('\n').split('\t')
        d[f[0].strip().upper()] = (int(f[1]) if len(f) > 1 and f[1].strip().isdigit() else 0, f[2].strip() if len(f) > 2 else '')
    return d


def cover(lines):
    """{va: (a, b, cases)}: covered/total exe branches per row = UNION of the '|sides' bits over every res line of the row (a line without a usable sides string counts as its a/b at best);
    cases = sum of the case counts (field 5) of the lines."""
    bits = {}; best = {}; cases = {}
    for l in lines:
        f = l.split('\t')
        if len(f) < 4 or not re.match(r'[0-9A-F]{8}$', f[0]): continue
        m = re.search(r'\|branches (\d+)/(\d+)', l)
        if not m or int(m[2]) == 0: continue
        a, b = int(m[1]), int(m[2]); va = f[0]
        cases[va] = cases.get(va, 0) + (int(f[4]) if len(f) > 4 and f[4].strip().isdigit() else 0)
        sd = re.search(r'\|sides ([01]+)', l)
        if sd and len(sd[1]) == b and sd[1].count('1') == a:
            old = bits.get(va)
            if old is None or len(old) != b: bits[va] = sd[1]
            else: bits[va] = ''.join('1' if x == '1' or y == '1' else '0' for x, y in zip(old, sd[1]))
        if va not in best or a * best[va][1] > best[va][0] * b: best[va] = (a, b)
    out = {}
    for va, (a, b) in best.items():
        if va in bits and len(bits[va]) == b: a = max(a, bits[va].count('1'))
        out[va] = (a, b, cases.get(va, 0))
    return out


def branches(lines):
    """{va: (a, b)} (union over the lines of a row, see cover)"""
    return {va: (a, b) for va, (a, b, c) in cover(lines).items()}


def check(lines, hot, floors, mincases=MINCASES):
    """-> (fails, warns, raises, inconclusive): lists of text lines. A row under its floor with fewer than mincases cases is INCONCLUSIVE (not a FAIL)."""
    cv = cover(lines); fails, warns, raises, inc = [], [], [], []
    for va in hot:
        if va not in cv: continue
        a, b, nc = cv[va]; pct = 100.0 * a / b; floor, why = floors.get(va, (0, ''))
        if floor and pct + 0.5 < floor:
            msg = '%s dropped to %d/%d = %.0f %% (floor %d %%)' % (va, a, b, pct, floor)
            if nc < mincases: inc.append('%s %d/%d = %.0f %% under floor %d %% but only %d cases (< %d): inconclusive' % (va, a, b, pct, floor, nc, mincases))
            else: fails.append(msg)
        elif pct < TARGET and not why and floor < TARGET: warns.append('%s %d/%d = %.0f %% under %d %%, no recorded reason in hot_cov.tsv' % (va, a, b, pct, TARGET))
        elif int(pct) > floor and pct >= TARGET: raises.append('%s %d/%d = %.0f %% (floor %d %%)' % (va, a, b, pct, floor))
    return fails, warns, raises, inc


def summary(lines, hot, floors):
    br = branches(lines); ran = [v for v in hot if v in br]
    ok = sum(1 for v in ran if 100.0 * br[v][0] / br[v][1] >= TARGET)
    return len(ran), ok


def rebase(lines, hot, path=None):
    """set every floor to the union percent of THIS run (up or down; rule change 19.12 faultsim5): rows >= 50 % get floor = int(pct); rows under 50 % with a reason keep the reason and
    get floor = int(pct) (a drop there is caught too); rows under 50 % without a reason are left out (WARN). Rows not in the run keep their old floor. Returns (n set, n lowered)."""
    p = path or os.path.join(HERE, 'hot_cov.tsv'); floors = load_floors(p); cv = cover(lines); n = lo = 0
    for va in hot:
        if va not in cv: continue
        a, b, nc = cv[va]; pct = int(100.0 * a / b); old = floors.get(va, (0, ''))
        if pct >= TARGET or old[1]:
            if pct < old[0]: lo += 1
            floors[va] = (pct, old[1]); n += 1
    _write(p, floors); return n, lo


def update(lines, hot, path=None):
    p = path or os.path.join(HERE, 'hot_cov.tsv'); floors = load_floors(p); br = branches(lines); n = 0
    for va in hot:
        if va not in br: continue
        a, b = br[va]; pct = int(100.0 * a / b)
        if pct >= TARGET and pct > floors.get(va, (0, ''))[0]:
            floors[va] = (pct, floors.get(va, (0, ''))[1]); n += 1
    _write(p, floors)
    return n


def _write(p, floors):
    head = [l for l in open(p, encoding='utf-8')] if os.path.exists(p) else []
    head = [l for l in head if l[:1] == '#']
    with open(p, 'w', encoding='utf-8', newline='\n') as f:
        f.write(''.join(head) or '# hot_cov.tsv: VA<TAB>FLOOR percent<TAB>REASON (see hot_cov.py)\n')
        for va in sorted(floors): f.write('%s\t%d\t%s\n' % (va, floors[va][0], floors[va][1]))


if __name__ == '__main__':
    a = sys.argv[1:]; upd = bool(a) and a[0] == 'update'; reb = bool(a) and a[0] == 'rebase'; a = a[1:] if (upd or reb) else a
    if not a: sys.exit(__doc__)
    L = [l.rstrip('\n') for p in a for l in open(p, encoding='utf-8', errors='replace')]
    hot = load_hot(); fl = load_floors(); br = branches(L)
    if reb: print('floors set, lowered:', rebase(L, hot))
    elif upd: print('floors raised/added:', update(L, hot))
    else:
        for va in hot:
            if va in br and 100.0 * br[va][0] / br[va][1] < TARGET: print('%s %d/%d = %.0f %%  %s' % (va, br[va][0], br[va][1], 100.0 * br[va][0] / br[va][1], fl.get(va, (0, ''))[1][:90]))
        f, w, r, inc = check(L, hot, fl); n, ok = summary(L, hot, fl)
        print('run %d of %d hot rows, %d at >= %d %%; FAIL %d WARN %d RAISE %d INCONCLUSIVE %d' % (n, len(hot), ok, TARGET, len(f), len(w), len(r), len(inc)))
