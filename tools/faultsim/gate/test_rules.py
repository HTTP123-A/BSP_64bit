"""test_rules.py : planted-case check of the 18.12 faultsim3 gate rules (python -B test_rules.py). Same code as gate.py (SEV / is_open / untested), kept as plain lines here: a copy that drifts
fails the 'grep' check at the end (the gate.py lines must contain these exact rule texts)."""
import os
SEV = {'nocase': 1, 'diff': 2, 'abi': 3, 'crash': 3}
OPEN = {'AAAAAAAA': SEV['diff'], 'BBBBBBBB': SEV['crash'], 'CCCCCCCC': 0}   # diff tracked, crash tracked, heap-only tracked
def is_open(b): return b[0] in OPEN and SEV.get(b[3], 99) <= OPEN[b[0]]
STATE = {'DDDDDDDD': ['DDDDDDDD', 'equal']}; CHANGED = {'EEEEEEEE'}
def untested(b): return b[3] == 'nocase' and STATE.get(b[0], [b[0], ''])[1] != 'equal' and b[0] not in CHANGED
assert is_open(['AAAAAAAA', 'm', 'f', 'diff']) and is_open(['AAAAAAAA', 'm', 'f', 'nocase'])
assert not is_open(['AAAAAAAA', 'm', 'f', 'crash']), 'diff -> crash must FAIL'
assert is_open(['BBBBBBBB', 'm', 'f', 'diff'])
assert not is_open(['CCCCCCCC', 'm', 'f', 'diff']), 'a heap-only row that now diffs must FAIL'
assert not is_open(['ZZZZZZZZ', 'm', 'f', 'diff']), 'a new diff row must FAIL'
assert not untested(['DDDDDDDD', 'm', 'f', 'nocase']), 'nocase after an equal (coverage lost) must FAIL'
assert not untested(['EEEEEEEE', 'm', 'f', 'nocase']), 'nocase of a changed row must FAIL'
assert untested(['FFFFFFFF', 'm', 'f', 'nocase'])
import heap_rules
FS = lambda va, side, kind: '%s\t3\t%s\t%s\ttext\t' % (va, side, kind)
assert heap_rules.heap_fail([FS('AAAAAAAA', 'CPP', 'OVERRUN')], set(), set()) == ['AAAAAAAA'], 'a new C++ overrun must FAIL'
assert heap_rules.heap_fail([FS('AAAAAAAA', 'CPP', 'OVERRUN')], set(), {'AAAAAAAA'}) == ['AAAAAAAA'], 'a TRACKED row that overruns must FAIL (planted: open_baseline does not excuse a write past a block end)'
assert heap_rules.heap_fail([FS('AAAAAAAA', 'CPP', 'OVERWRITTEN')], set(), {'AAAAAAAA'}) == ['AAAAAAAA'], 'a header overwrite must FAIL'
assert heap_rules.heap_fail([FS('AAAAAAAA', 'CPP', 'OVERRUN')], {'AAAAAAAA'}, set()) == [], 'a row explained in known.tsv passes'
assert heap_rules.heap_fail([FS('AAAAAAAA', 'BOTH', 'OVERRUN')], set(), set()) == [], 'the exe does it too: not a finding of ours'
assert heap_rules.heap_fail([FS('AAAAAAAA', 'CPP', 'NOT A LIVE GUEST BLOCK')], set(), {'AAAAAAAA'}) == [], 'a tracked free-kind row passes'
assert heap_rules.heap_fail([FS('ZZZZZZZZ', 'CPP', 'NOT A LIVE GUEST BLOCK')], set(), {'AAAAAAAA'}) == ['ZZZZZZZZ'], 'a new free-kind row must FAIL'
g = open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'gate.py'), encoding='utf-8').read()
for t in ("import heap_rules; return heap_rules.heap_fail(fs, knownrows, set(OPEN))", "def is_open(b): return b[0] in OPEN and SEV.get(b[3], 99) <= OPEN[b[0]]", "def untested(b): return b[3] == 'nocase' and STATE.get(b[0], [b[0], ''])[1] != 'equal' and b[0] not in CHANGED", "SEV = {'nocase': 1, 'diff': 2, 'abi': 3, 'crash': 3}"):
    assert t in g, 'gate.py drifted from test_rules.py: ' + t[:50]

# heapfree 19.12: the rows whose frees of made-up pointers were fixed (the C++ lacked the exe's checked-iterator tests, call 00BF6713) stay OUT of open_baseline.tsv:
# a tracked free-kind row passes the gate whatever it frees, so these rows are strict on purpose; a new CPP-only free there FAILS (planted run 19.12: the pre-fix judge found 97 findings, gate fail rows 004DC4E0 005638F0 0062C2C0 00AA3F70; the fixed judge 0).
_ob = set(l.split('\t')[0] for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'open_baseline.tsv')) if l.strip() and not l.startswith('#'))
for _va in ('004DC4E0', '005638F0', '0062C2C0', '00801B70', '00AA3F70'):
    assert _va not in _ob, _va + ' is fixed (heapfree 19.12) and must not be tracked again'
# u3regress 19.12: 005B9760 VoiceManager_BeginSoundFade -> String::assign -> String::resize (own/shared/strings.cpp) took min(old length, new length) SIGNED; the exe (41DDA0 cmp/jbe) takes it
# UNSIGNED. An old length of -1 made the C++ copy size_t(-1) bytes (wild copy past the block), the exe copies the new length. Not a B10.89..B10.93 regression: the same 12 C++ findings on
# the B10.89, heapfix (g_hf19) and B10.93 judges; heapfix had only dropped the row from open_baseline, so the strict heap rule showed it from B10.89 on. Fixed judge: equal, 0 findings
# (seeds 1-6, real and --calls). The row stays strict (out of open_baseline and known.tsv) and the planted lines below are the pre-fix judge's real res.fs lines (g_dd436be28 seed 1).
_kn = set(l.split('\t')[0] for l in open(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'known.tsv'), encoding='utf-8') if l.strip() and not l.startswith('#'))
# The same bug was behind 004CACA0 (appendInteger) and 00781740 (appendFloat), which known.tsv had called a judge artifact (heapfix 18.12): fixed judge 004CACA0 equal, both 0 findings.
for _va in ('005B9760', '004CACA0'):
    assert _va not in _ob and _va not in _kn, _va + ' is fixed (u3regress 19.12): a C++ overrun there must FAIL the gate again'
assert '00781740' not in _kn, '00781740: its overrun was the resize bug, not a judge artifact; known.tsv must not excuse an overrun there'
_pre = ['005B9760\t801\tCPP\tOVERRUN\tOVERRUN: red zone of the block 0E46FDA0 (32 bytes, made at 00BF9F94) written at +32 = 00\trip 0 at 00000000 (5 writes on the page) stack',
        '005B9760\t1514\tCPP\tOVERWRITTEN\theader of the block at 0D001FB0 OVERWRITTEN: 0F802800 00000002 0F802800 0F801C00\t']
assert heap_rules.heap_fail(_pre, _kn, _ob) == ['005B9760'], 'planted (pre-fix judge lines of 005B9760): the gate must FAIL'
# faultsim4 19.12, criterion 5: hot rows >= 50 % of branches or a recorded reason (hot_cov.py). Planted runs on synthetic res lines.
import hot_cov
HL = lambda va, a, b, nc=40, sides=None: '%s\tmod\tname\tequal\t%d\tx |branches %d/%d |sides %s' % (va, nc, a, b, sides or ('1' * a + '0' * (b - a)))
_hot = ['A0000001', 'A0000002', 'A0000003', 'A0000004', 'A0000005']
_fl = {'A0000001': (60, ''), 'A0000002': (0, 'needs a combat capture'), 'A0000004': (50, '')}
f, w, r, i = hot_cov.check([HL('A0000001', 5, 10)], _hot, _fl)
assert f and not w and not i, 'planted drop 60 -> 50 %% must FAIL (floor 60)'
f, w, r, i = hot_cov.check([HL('A0000001', 6, 10), HL('A0000004', 7, 14)], _hot, _fl)
assert not f and not w and not r and not i, 'at the floor passes (50 % of 14 = 7)'
f, w, r, i = hot_cov.check([HL('A0000004', 6, 14)], _hot, _fl)
assert f, 'a floor of 50 reached before, now 43 %: FAIL'
f, w, r, i = hot_cov.check([HL('A0000003', 1, 8)], _hot, _fl)
assert not f and w, 'under 50 % with no reason only WARNs'
f, w, r, i = hot_cov.check([HL('A0000002', 1, 8)], _hot, _fl)
assert not f and not w, 'under 50 % WITH a recorded reason is quiet'
f, w, r, i = hot_cov.check([HL('A0000005', 9, 10)], _hot, _fl)
assert not f and not w and r, 'a new row at 90 % may raise its floor'
f, w, r, i = hot_cov.check([HL('A0000001', 1, 10)], ['A0000009'], _fl)
assert not f and not w, 'a row that is not hot is not judged; a hot row that was not run is skipped'
f, w, r, i = hot_cov.check([HL('A0000001', 1, 10), HL('A0000001', 7, 10)], _hot, _fl)
assert not f, 'the best percent over the U3 and U5 lines counts'
# faultsim5 19.12 (U6 stable): union of the branch bits over seeds / hosts, minimum case count, planted noisy run / real drop / too few cases.
# Floor of the row = what the fixed hot run (host big, seeds 1 2 3) reaches: the union of three seeds that each cover only part of the 14 branches (the real 00B6EE10 lines: 8, 5 and 10 of 14).
_S = ('11101001110100', '11010100010000', '11111101110100')   # real seed 1 / 2 / 3 sides of 00B6EE10 on big (dd436be28)
_u = ''.join('1' if any(x[k] == '1' for x in _S) else '0' for k in range(14)); _un = _u.count('1')
assert (_un, 14) == hot_cov.branches([HL('A0000001', x.count('1'), 14, 20, x) for x in _S])['A0000001'], 'union of the seeds'
_fu = {'A0000001': (int(100.0 * _un / 14), '')}
# planted NOISY run, same code: a gate that got only the weak seed (5/14) in its sample but ALSO has the fixed hot run lines must not fail; the fixed run alone must pass
noisy = [HL('A0000001', x.count('1'), 14, 20, x) for x in _S] + [HL('A0000001', 5, 14, 18, '11010100010000')]
f, w, r, i = hot_cov.check(noisy, _hot, _fu)
assert not f and not i, 'planted noisy run (same code, a weak sample next to the fixed hot run) must NOT fail'
# the same sample alone (18 cases, seed 2 only) with the floor of the union: too few cases to call it a drop -> INCONCLUSIVE, not FAIL
f, w, r, i = hot_cov.check([HL('A0000001', 5, 14, 18, '11010100010000')], _hot, _fu)
assert not f and i, 'planted row with too few cases (18 < %d) under its floor must be INCONCLUSIVE, not FAIL' % hot_cov.MINCASES
f, w, r, i = hot_cov.check([HL('A0000001', 5, 14, 0, '11010100010000')], _hot, _fu)
assert not f and i, 'a row with 0 cases is INCONCLUSIVE'
# planted REAL drop: a branch made unreachable = its bit is 0 in every seed -> the union loses it -> FAIL with the full case count
drop = [HL('A0000001', x.count('1') - (1 if x[2] == '1' else 0), 14, 20, x[:2] + '0' + x[3:]) for x in _S]
_ud = hot_cov.branches(drop)['A0000001'][0]
assert _ud < _un, 'planted drop must lose a branch'
f, w, r, i = hot_cov.check(drop, _hot, {'A0000001': (int(100.0 * _un / 14), '')})
assert f and not i, 'planted real drop (one branch unreachable in all seeds, 60 cases) must FAIL'
# a drop in one seed only is NOT a drop of the row (the union keeps the branch from the other seeds)
f, w, r, i = hot_cov.check([HL('A0000001', _S[0].count('1'), 14, 20, _S[0]), HL('A0000001', _S[1].count('1'), 14, 20, _S[1]), HL('A0000001', _S[2].count('1'), 14, 20, _S[2])], _hot, _fu)
assert not f and not i, 'the three real seeds at the floor pass'
assert 'hot_cov.check(' in g and "step('U6'" in g, 'gate.py lost the hot-row coverage step'
assert 'hot_run.sh' in g and 'T6.join()' in g and os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hot_run.sh')), 'gate.py lost the deterministic hot run (U6 must not be judged from the noisy U3 sample alone)'
_hf = hot_cov.load_floors(); _ht = set(hot_cov.load_hot())
for _va, (_fl_, _why) in _hf.items():
    assert _va in _ht, _va + ' in hot_cov.tsv is not a hot row'
    assert _fl_ >= 50 or _why, _va + ' has neither a floor of 50 nor a reason'
print('test_rules ok: new heap overrun, tracked row that overruns, new diff, diff->crash, heap-only->diff, nocase after equal, nocase of a changed row all fail; tracked rows and first-sight nocase pass')
