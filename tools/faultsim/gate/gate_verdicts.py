"""gate_verdicts.py : verdict rules of gate.py as plain functions (18.12 faultsim2), so a planted bug can show each rule working:  python -B gate_verdicts.py selftest
 normalize(lines)  judge result lines (VA, module, name, verdict, cases, ...): a row that says 'equal' with 0 cases ran nothing = 'nocase' (zero_case.py rule, lane E-b 9A71E0)
 BAD = verdicts that can fail the gate: crash / diff / abi, and now nocase (a row that is NEW as nocase, or fell from equal to nocase; the old nocase rows sit in gate_state.tsv)."""
import re, sys
BAD = ('crash', 'diff', 'abi', 'nocase')
# A crash row may only stay open with a written proof in its line of open_baseline.tsv. 008145B0 rested there from 14.12 to 20.12 as 'made-up unit list' although
# it was a real fault (two parameters swapped): nobody had tested the note, and the same verdict as in the build before was enough. Two proofs count:
#   PROOF tame BUILD seed N cases M     the row is equal when the judge fills its made-up objects with sensible values only (ORA_TAME=1), at least 30 cases
#   PROOF writer XXXXXXXX text          the instruction of the game that writes the word the case makes up, and why it never writes such a value
# A case captured in a flight has no made-up objects, so only the second one counts there.
def crash_proof(line):
    m = re.search(r'PROOF tame (\S+) seed \d+ cases (\d+)', line)
    if m and int(m[2]) >= 30: return 'tame'
    m = re.search(r'PROOF writer (00[0-9A-F]{6}) \S+', line)
    return 'writer' if m and 0x401000 <= int(m[1], 16) < 0xCE2000 else ''
# B20.0 triage 21.12 (007F22E0): a flight capture holds only the words its recipe names (faultsim recipes.txt); every other word of the case is the judge's fill
# EEEEEEEE. When an owner's import (own/native64) refuses such a word, the C++ never ran on the game's state: the capture is too small for the row, the
# game is not judged (CAPTURE GAP, counted as nocase; the recipe needs the word). Only a crash whose shown (first) crash case is that stop and
# has no fault of the C++ (the judge shows one case per row: a later case of another kind would hide behind it; the row stays in the U5 text).
def capture_gap(b):
    if len(b) < 6 or b[3] != 'crash': return False
    t = b[5].split(' |')[0]
    return bool(re.match(r'\d+ of \d+:', t)) and 'C++ stops: our owner code' in t and '= EEEEEEEE points into no block' in t and t.count('C++ faults') == 0
def crash_stays(b, proofs, captured=False): return b[3] != 'crash' or proofs.get(b[0], '') in (('writer',) if captured else ('tame', 'writer'))
def normalize(lines):
    out = []
    for l in lines:
        p = l.split('\t')
        if len(p) >= 5 and p[3] == 'equal' and p[4].strip() == '0': p[3] = 'nocase'; p[5:6] = [('equal with 0 cases (taken as nocase)' + ('; ' + p[5] if len(p) > 5 and p[5] else ''))]
        out.append('\t'.join(p))
    return out
def last_installed(log, done):
    """(name, commit) of the package installed last: the name from the newest 'B10.x (exe ..)' line of install_log.txt (since B20.8 '(g6 layout, boot.exe ..)': 25.12, U0 had stayed on B20.7), its commit from auto_done.txt (name commit verdict time). The commit is None when it is not known."""
    import re
    names = [m[1] for l in log.splitlines() for m in [re.search(r'\b(B\d+\.\w+) \((?:[^()]*\bboot\.)?exe [0-9a-f]{6,}', l)] if m]
    if not names: return None, None
    commits = [l.split()[1] for l in done.splitlines() if l.split()[:1] == [names[-1]] and len(l.split()) > 1]
    return names[-1], commits[-1] if commits else None
def contains_installed(log, done, has):
    """(ok, text): a tree without the commit of the last installed package would bring back what that package repaired. has(commit) = the tree contains it. Not known = refused, too"""
    name, commit = last_installed(log, done)
    if not name: return False, 'install_log.txt names no installed package'
    if not commit: return False, 'the commit of the installed package %s is not in auto_done.txt' % name
    return (True, 'contains the installed package %s (%s)' % (name, commit)) if has(commit) else (False, 'does NOT contain %s, the commit of the installed package %s: merge it first' % (commit, name))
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
    # planted: the line 008145B0 really had, the same line with a proof, and proofs that are none
    old = '008145B0\tcrash\tfault\tlaneE\tB10.64; JUDGE1219 20.12 INVALID-INPUT candidate (S1): made-up unit list with garbage members (2 of 374)'
    row = ['008145B0', 'weapon_launch', 'touch', 'crash']
    def stays(line, **k): return crash_stays(row, {'008145B0': crash_proof(line)}, **k)
    assert not stays(old) and not crash_stays(row, {}), 'a crash row without a proof must FAIL, also when the build before had it'
    assert stays(old + '; PROOF tame g_b1104b seed 1 cases 374') and not stays(old + '; PROOF tame g_b1104b seed 1 cases 4') and not stays(old + '; PROOF tame')
    assert stays(old + '; PROOF writer 00421250 sets one reference') and not stays(old + '; PROOF writer unknown') and not stays(old + '; PROOF writer 06030000 a word')
    assert not stays(old + '; PROOF tame g_b1104b seed 1 cases 374', captured=True) and stays(old + '; PROOF writer 00421250 sets one reference', captured=True)
    assert crash_stays(['008145B0', 'm', 'f', 'diff'], {})
    gap = ['007F22E0', 'planes_flock', 'followLeaderPose', 'crash', '20', '20 of 20: case 1, 53 bit: exe returns, C++ stops: our owner code: native64: owner memory stops: home +404 = EEEEEEEE points into no block the judge knows (block at 0xe470ff0, must be at or above 4 GB) (near 7F239A) |branches 1/16']
    assert capture_gap(gap) and not capture_gap(gap[:5] + [gap[5].replace('EEEEEEEE', '0F802000')]) and not capture_gap(gap[:3] + ['diff'] + gap[4:])
    assert not capture_gap(gap[:5] + ['3 of 20: case 1, 24 bit: exe returns, C++ faults at address 00000008 (code 1, last exe block 414E10)']), 'planted: a real fault of a captured case still fails'
    print('gate_verdicts selftest ok: planted zero-case row fails, old nocase row and equal-40 row pass; nocase confirm: equal rerun excused, nocase / equal-0 / diff rows still fail')
if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: selftest()
    else: print(__doc__)
