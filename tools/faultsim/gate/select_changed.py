"""select_changed.py - the rows a release gate judges by default (owner 21.12: "judge only what is needed or suspicious, not a full regression").
  changed     rows whose own C++ object code differs from the installed package's judge build (fastlist.py: object bytes + fnidx.py function names)
  impact      rows that call a changed row (recipes.txt, depth 2): their callees changed; fastlist runs them with fewer cases
  suspicious  rows the state ever saw crash / diff / abi / died, and the rows of open_baseline.tsv (do the open findings still hold?)
  smoke       a small fixed set: the first SMOKE rows of hot_rows.tsv (the most-called rows of the flights)
Every other row is unchanged against what the player has installed: the gate does not judge it again. A full run stays available: gate.py --full (or --select fast,
the old changed-vs-previous-gate + 700 critical rows). The verdict rules and the exact comparison are not touched here: only which rows run.
  python -B select_changed.py selftest"""
import sys
SMOKE = 60

def selection(all_rows, changed, impact, suspicious, hot, smoke=SMOKE):
    """-> {va: why} for the default gate. all_rows = the rows the game runs (judge list); the others are dropped (a row the switches turn off is not judged)."""
    keep = set(all_rows); out = {}
    for group, why in ((changed, 'changed'), (impact, 'impact'), (suspicious, 'suspicious'), (list(hot)[:smoke], 'smoke')):
        for v in group:
            if v in keep and v not in out: out[v] = why
    return out

def only(sel):
    """the difference gate: what changed and its direct callers, nothing else"""
    return {v: w for v, w in sel.items() if w in ('changed', 'impact')}

def selftest():
    rows = ['00400000', '00400100', '00400200', '00400300', '00400400', '00400500']
    s = selection(rows, changed={'00400100'}, impact={'00400200'}, suspicious=['00400300'], hot=['00400400', '00400500'], smoke=1)
    assert s.get('00400100') == 'changed', 'planted: a changed row must be in the set: %s' % s
    assert '00400000' not in s, 'planted: an unchanged row (not impact, not suspicious, not smoke) must NOT be in the set: %s' % s
    assert s.get('00400200') == 'impact' and s.get('00400300') == 'suspicious' and s.get('00400400') == 'smoke' and '00400500' not in s, 'impact, suspicious and the first smoke row are in; the smoke set is cut at its size: %s' % s
    assert '00499999' not in selection(rows, {'00499999'}, set(), [], []), 'a changed row the game does not run (not in judge list) is not judged'
    assert only(s) == {'00400100': 'changed', '00400200': 'impact'}, 'planted: the difference gate must hold the changed row and its caller, and not the suspicious or smoke rows: %s' % only(s)
    print('select_changed selftest ok: a changed row is in, an unchanged one is out (2 plants), impact / suspicious / smoke sized'); return 0

if __name__ == '__main__':
    sys.exit(selftest() if sys.argv[1:] == ['selftest'] else (print(__doc__), 2)[1])
