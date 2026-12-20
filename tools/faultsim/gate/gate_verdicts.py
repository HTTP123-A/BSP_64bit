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
# gate1095 19.12: a nocase row that had an earlier 'equal' (coverage lost) is CONFIRMED before it fails: the gate's U3 sample runs under load on 3 hosts, and since
# heapfree 19.12 the giant filter (ORA_GIANT) drops the cases of rows whose made-up starts ask for giant blocks; B10.95 failed on 34 such rows that the same judge
# gives equal when the row runs alone on big (15 rows, 1-6 cases) or with the giant filter off (19 rows, 6-161 cases). The confirm reruns the rows alone, once as
# the gate runs and once with ORA_GIANT=0xFFFFFFFF; a row equal (cases > 0) in either is 'not lost' (reported, not failing). Only nocase rows are excused this way:
# a crash / diff / abi row is never re-judged.
def confirm_nocase(badrows, rerun_lines):
    rerun = [l.split('\t') for l in normalize(rerun_lines) if l.count('\t') >= 4]
    eq = {p[0] for p in rerun if p[3] == 'equal' and p[4].strip().isdigit() and int(p[4]) > 0}
    keep = [b for b in badrows if not (len(b) > 3 and b[3] == 'nocase' and b[0] in eq)]
    return keep, sorted({b[0] for b in badrows if len(b) > 3 and b[3] == 'nocase' and b[0] in eq})
def selftest():
    res = ['00AAAAAA\tm\tf_equal40\tequal\t40\t', '00BBBBBB\tm\tf_equal0\tequal\t0\t', '00CCCCCC\tm\tf_nocase\tnocase\t0\tno case ran', '00DDDDDD\tm\tf_diff\tdiff\t5\t']
    res = normalize(res)
    state = {'00CCCCCC': 'nocase'}                 # an old known nocase row: not new
    bad = bad_rows(res, was=lambda b: state.get(b[0]) == b[3])
    got = sorted(b[0] for b in bad)
    assert res[1].split('\t')[3] == 'nocase', 'equal with 0 cases must count as nocase'
    assert got == ['00BBBBBB', '00DDDDDD'], got      # new zero-case row + the diff; the equal-40 row and the old nocase row pass
    assert bad_rows(res, known={'00BBBBBB'}, was=lambda b: state.get(b[0]) == b[3])[0][0] == '00DDDDDD'
    # gate1095: confirm of nocase rows. Real B10.95 lines: 0052B9B0 nocase in the gate, equal 44 with the giant filter off; 0050B440 nocase in both (still fails);
    # a diff row stays whatever the rerun says; an 'equal 0' rerun line is nocase.
    br = [['0052B9B0', 'auto_menu', 'HudCounters_ShowCountdown', 'nocase'], ['0050B440', 'auto_menu', 'TacticalLibraryScreen_RebuildEntryList', 'nocase'],
          ['00592640', 'auto_menu', 'MainMenu_OnPlayMissionPromptResult', 'diff'], ['005922F0', 'auto_menu', 'MainMenu_PlaySelectedMission', 'nocase']]
    rr = ['0052B9B0\tauto_menu\tHudCounters_ShowCountdown\tequal\t44\t1548 exe faults', '0050B440\tauto_menu\tx\tnocase\t0\t', '00592640\tauto_menu\tx\tequal\t161\t',
          '005922F0\tauto_menu\tx\tequal\t0\t']
    keep, ok = confirm_nocase(br, rr)
    assert [b[0] for b in keep] == ['0050B440', '00592640', '005922F0'] and ok == ['0052B9B0'], (keep, ok)
    print('gate_verdicts selftest ok: planted zero-case row fails, old nocase row and equal-40 row pass; nocase confirm: equal rerun excused, nocase / equal-0 / diff rows still fail')
if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: selftest()
    else: print(__doc__)
