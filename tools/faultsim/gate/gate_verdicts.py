"""gate_verdicts.py : verdict rules of gate.py as plain functions (18.12 faultsim2), so a planted bug can show each rule working:  python -B gate_verdicts.py selftest
 normalize(lines)  judge result lines (VA, module, name, verdict, cases, ...): a row that says 'equal' with 0 cases ran nothing = 'nocase' (zero_case.py rule, lane E-b 9A71E0)
 BAD = verdicts that can fail the gate: crash / diff / abi, and now nocase (a row that is NEW as nocase, or fell from equal to nocase; the old nocase rows sit in gate_state.tsv)."""
import sys
BAD = ('crash', 'diff', 'abi', 'nocase')
def normalize(lines):
    out = []
    for l in lines:
        p = l.split('\t')
        if len(p) >= 5 and p[3] == 'equal' and p[4].strip() == '0': p[3] = 'nocase'; p[5:6] = [('equal with 0 cases (taken as nocase)' + ('; ' + p[5] if len(p) > 5 and p[5] else ''))]
        out.append('\t'.join(p))
    return out
def bad_rows(res, known=(), knownmods=(), is_open=lambda b: False, was=lambda b: False):
    return [b for b in (l.split('\t') for l in res if l.count('\t') >= 3) if b[3] in BAD and b[0] not in known and b[1] not in knownmods and not is_open(b) and not was(b)]
def selftest():
    res = ['00AAAAAA\tm\tf_equal40\tequal\t40\t', '00BBBBBB\tm\tf_equal0\tequal\t0\t', '00CCCCCC\tm\tf_nocase\tnocase\t0\tno case ran', '00DDDDDD\tm\tf_diff\tdiff\t5\t']
    res = normalize(res)
    state = {'00CCCCCC': 'nocase'}                 # an old known nocase row: not new
    bad = bad_rows(res, was=lambda b: state.get(b[0]) == b[3])
    got = sorted(b[0] for b in bad)
    assert res[1].split('\t')[3] == 'nocase', 'equal with 0 cases must count as nocase'
    assert got == ['00BBBBBB', '00DDDDDD'], got      # new zero-case row + the diff; the equal-40 row and the old nocase row pass
    assert bad_rows(res, known={'00BBBBBB'}, was=lambda b: state.get(b[0]) == b[3])[0][0] == '00DDDDDD'
    print('gate_verdicts selftest ok: planted zero-case row fails, old nocase row and equal-40 row pass')
if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: selftest()
    else: print(__doc__)
