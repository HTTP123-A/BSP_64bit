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
# gate1094 19.12 (B10.94 FAST sweep reached them first; same verdicts on the B10.93 judge = old bugs, not regressions). Fixed following the exe, judges built from the fixed tree on big
# showed each row equal with 0 CPP-only heap findings; the unfixed g_45b8123b5 judge is the plant (it fails each row as the gate did). These rows stay STRICT (out of open_baseline and known.tsv):
#  heapfree class (exe's checked-iterator tests, call 00BF6713, missing): 0050E3C0 (+00511F40 through it), 005C5600 (callee 5C3870), 00AE84E0 (AE8517/AE8807), 004C9A70 (Profile::reset 7FDB20 order)
#  008D4EA0 copySizes / 00B30270+00B30340 resizeEntries: Array::resize built/zeroed places below a count < 0 (CPP OVERRUN/OVERWRITTEN); 0085BCE0 categoryNamed null-name length test; 00B2C280 copyName(s, s)
for _va in ('004C9A70', '0050E3C0', '00511F40', '005C5600', '00AE84E0', '008D4EA0', '00B30270', '00B30340', '0085BCE0', '00B2C280'):
    assert _va not in _ob, _va + ' is fixed (gate1094 19.12) and must not be tracked again'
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
# faultsim6 19.12 (B10.94, 0072B2D0): the made-up cases depend on the judge BINARY (any C++ change moves the link layout; the heapfix judge g_hf19, still with the OLD signed resize, gives the same
# 130 seed-2 cases as the B10.94 judge), so a row can lose a branch in seeds 1-3 that another seed still reaches. The confirm run adds fresh seeds 4 5 6 and the union counts; a branch no seed reaches stays a FAIL.
_g1 = ['11110101000011111001111111111111', '11111111101111111001111111101111', '11110101000011111001111111111111']   # real 0072B2D0 seeds 1 2 3 on the B10.94 judge: union 29/32
_g2 = _g1 + ['11111101000011111001111111111111', '11111111010111111001111111111111', '11110101000011111001111111101111']   # + seeds 4 5 6: union 30/32
_gl = lambda S: [HL('A0000001', x.count('1'), 32, 64, x) for x in S]
f, w, r, i = hot_cov.check(_gl(_g1), _hot, {'A0000001': (93, '')})
assert f, 'real B10.94 seeds 1-3 of 0072B2D0 (29/32) under floor 93 look dropped'
f, w, r, i = hot_cov.check(_gl(_g2), _hot, {'A0000001': (93, '')})
assert not f and not i, 'planted case-set change: confirm seeds 4 5 6 reach the lost branch, the row is NOT dropped'
f, w, r, i = hot_cov.check(_gl([x[:9] + '0' + x[10:] for x in _g2]), _hot, {'A0000001': (93, '')})
assert f and not i, 'planted real drop: a branch no seed of 1-6 reaches stays a FAIL'
assert '"1 2 3 4 5 6"' in g, 'gate.py: the U6 confirm must run fresh seeds 4 5 6 (seeds 1 2 3 again cannot undo a case-set change of a deterministic judge)'
assert 'hot_cov.check(' in g and "step('U6'" in g, 'gate.py lost the hot-row coverage step'
assert 'hot_run.sh' in g and 'T6.join()' in g and os.path.exists(os.path.join(os.path.dirname(os.path.abspath(__file__)), 'hot_run.sh')), 'gate.py lost the deterministic hot run (U6 must not be judged from the noisy U3 sample alone)'
_hf = hot_cov.load_floors(); _ht = set(hot_cov.load_hot())
for _va, (_fl_, _why) in _hf.items():
    assert _va in _ht, _va + ' in hot_cov.tsv is not a hot row'
    assert _fl_ >= 50 or _why, _va + ' has neither a floor of 50 nor a reason'
# rdtsc1219 (19.12): the judge gives BOTH sides one deterministic rdtsc (judge/rdtsc/fs_rdtsc.cpp: prctl PR_SET_TSC + SEGV emulation, reset before every run), so 00C57020 (stores rdtsc) is a strict
# row again. Planted old behaviour = a build_judge.sh without the link, or the 00C57020 noise line back in known.tsv: both FAIL here. judge/rdtsc/selftest.sh is the run proof (new rdtsc equal, ORA_RDTSC=0 fails).
_here = os.path.dirname(os.path.abspath(__file__)); _bj = open(os.path.join(_here, '..', 'judge', 'build_judge.sh'), encoding='utf-8').read()
for _t in ('fs_rdtsc.o', '-Wl,--wrap,sigaction', 'fs_tsc_reset();'):
    assert _t in _bj, 'build_judge.sh lost the deterministic rdtsc (' + _t + '): 00C57020 would show rdtsc noise again'
assert os.path.exists(os.path.join(_here, '..', 'judge', 'rdtsc', 'fs_rdtsc.cpp')), 'judge/rdtsc/fs_rdtsc.cpp missing'
assert not any(l.startswith('00C57020\t') for l in open(os.path.join(_here, 'known.tsv'), encoding='utf-8')), '00C57020 is deterministic now (rdtsc1219): a known.tsv noise line must not come back'
# gate1095 19.12 (B10.95 FAST sweep, 3579 rows). Fixed following the exe; the judge built from the fixed tree on big (g_g1095b/c) gives each row equal with 0 CPP-only heap findings,
# the B10.95 judge g_e6b89f134 is the plant (it fails them as the gate did). Strict rows: out of open_baseline.tsv and known.tsv.
#  checked-iterator class (call 00BF6713 missing in the C++): 0050B440 0050B730 (50B47C ..), 00A9E400 (A9E567), 00ABE1D0 (ABE1FB, ABE384 ..: it also WROTE past a block), 004A5B30 (-> 004A6510 004A67C0),
#  0048A5A0 (list walk end() checks), 005806A0 selectedMission (-> 0058C010 and 00592640, call 1 diff); 00549620 setHelpVariant took a bool where the exe passes the word on (-> 005F54F0 diff).
for _va in ('0050B440', '0050B730', '00A9E400', '00ABE1D0', '004A5B30', '004A6510', '0048A5A0', '005806A0', '0058C010', '00592640', '00549620', '005F54F0'):
    assert _va not in _ob and _va not in _kn, _va + ' is fixed (gate1095 19.12) and must not be tracked again'
import subprocess, sys as _sys, re as _re0
_ic = [_sys.executable, '-B', os.path.join(_here, 'iter_check.py'), '--rows', '0050B440,0050B730,00A9E400,00ABE1D0,004A5B30,0048A5A0']
_r0 = subprocess.run(_ic, capture_output=True, text=True); _r1 = subprocess.run(_ic + ['--plant', '0048A5A0'], capture_output=True, text=True)
if _r0.returncode == 2: print('test_rules: iter_check skipped (' + _r0.stdout.strip() + ')')
else:
    assert _r0.returncode == 0, 'iter_check: a fixed row lost its checked-iterator tests: ' + _r0.stdout
    assert _r1.returncode == 1 and '0048A5A0' in _r1.stdout, 'iter_check must FAIL on the planted row (0048A5A0 without its tests): ' + _r1.stdout
    # The bomb-platform thunk tail-jumps into the checked gun setup.
    _thunk = _ic[:-1] + ['006E35A0']
    assert subprocess.run(_thunk, capture_output=True).returncode == 0
    _lost = subprocess.run(_thunk + ['--plant', '0072E6D0'], capture_output=True, text=True)
    assert _lost.returncode == 1 and '006E35A0' in _lost.stdout, _lost.stdout
    for _va in ('0050B440', '0050B730', '00A9E400', '00ABE1D0', '004A5B30', '0048A5A0'):
        assert not any(l.startswith(_va + '\t') for l in open(os.path.join(_here, 'iter_baseline.tsv'), encoding='utf-8')), _va + ' is fixed: it must not sit in iter_baseline.tsv'
# gate1095: the nocase confirm (gate_verdicts.confirm_nocase, planted lines in its selftest) and its use in gate.py
import gate_verdicts; gate_verdicts.selftest()
assert 'badrows, okn = gv.confirm_nocase(badrows, rr)' in g and "('0x8000000', '0xFFFFFFFF')" in g, 'gate.py lost the U3c nocase confirm (alone on big, as the gate and giant filter off)'
# gate1095: a known.tsv waiver 'write-only function-local static' holds only while nothing in the exe reads the static: its address must occur exactly once in the exe image (the store).
def _exe_refs(exe, va):
    import struct as _st; d = open(exe, 'rb').read(); return d.count(_st.pack('<I', va))
_exe = next((c for c in (os.path.join(_here, '..', '..', '..', 'assets', 'ref', 'bsp_hybrid.exe'), r'C:\BSP\BSP_Source\assets\ref\bsp_hybrid.exe') if os.path.exists(c)), None)
if _exe:
    import re as _re
    _wo = [(l.split('\t')[0], int(m[1], 16)) for l in open(os.path.join(_here, 'known.tsv'), encoding='utf-8') for m in [_re.search(r'wostatic=([0-9A-F]{6,8})', l)] if m and not l.startswith('#')]
    assert len(_wo) >= 22, 'known.tsv lost the gate1095 write-only static lines'
    import lua_static_prove as _lsp0
    for _va, _st_ in _wo:
        _n_ = _exe_refs(_exe, _st_)
        if _n_ != 1 and _lsp0._cs() is not None: _n_ = sum(1 for _c in _lsp0.classify_refs(_lsp0.Exe(_exe), _lsp0._cs(), _st_) if _c[1] != 'coincidence')   # LUA-S00: raw hits that are bytes of OTHER operands (80 79 F8 00 = cmp byte [ecx-8], 0) are not references
        assert _n_ == 1, '%s: static %X is read somewhere in the exe now: the known.tsv waiver no longer holds' % (_va, _st_)
    assert _exe_refs(_exe, 0xF87A74) > 1, 'planted: a guard word (read by the atexit stub too) must not pass as write-only'
    # LUA-S00 19.12: the same lines are re-proved from the exe by lua_static_prove (the first-call path of the wrapper holds ONLY the temp String 'luakod' build/free, the static named in the line is the one that
    # the store writes, its address is an instruction operand only there); the gate1095 lines had two wrong static addresses (008AC140, 008B2770) that the raw count alone did not see. Selftest = planted exe edits fail.
    import lua_static_prove as _lsp
    if _lsp._cs() is not None:
        _lp = _lsp.check_known(verbose=False); assert not _lp, 'known.tsv wostatic lines do not match the exe: ' + ' | '.join(_lp[:3])
        assert _lsp.selftest() == 0
    else: print('test_rules: lua_static_prove check skipped (no capstone)')
else: print('test_rules: wostatic check skipped (no bsp_hybrid.exe)')
# B10.97: U3w lost ORA_PRESET on a40 / pctest (243-307 of 327 rows 'diff'). 20.12: shard.sh forwards ORA_* (shard/test_shard.sh), the a40 sweep gives the same 327 verdicts as big
import lua_static_prove as _lsp2
assert 'ORA_PRESET|' in open(os.path.join(os.path.dirname(os.path.abspath(_lsp2.__file__)), '..', 'shard', 'shard.sh'), encoding='utf-8').read(), 'shard.sh must forward ORA_PRESET: U3w runs on every host'
# LUA-S00 19.12: judge/eps/patch_preset.py (ORA_PRESET = o4fs33) keeps its rule lines: the preset is not applied while explore / boundary search cases, '|=' sets bits, '?=' fills a zero word (pool singleton 1090AA8)
_pp = open(os.path.join(_here, '..', 'judge', 'eps', 'patch_preset.py'), encoding='utf-8').read()
for _t in ('getenv("ORA_PRESET")', '!ps || !*ps || g_search_', 'struct SG_ { SG_() { ++g_search_; }', 'preset_words_(); if (g_flip)', 'if (!m32((u32)a)) m32((u32)a) = (u32)v;'):
    assert _t in _pp, 'patch_preset.py lost: ' + _t
assert any(l.startswith('o4fs40\t') and 'patch_preset.py' in l for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8')), 'judge/o4fs.txt: the o4fs40 recipe lost patch_preset.py (merged into one line at B10.97)'
# poison1219 19.12: the gate's judge carries the TREE's judge rules (judge_pin: objects dir = build_judge.sh default, SOURCE.txt = the tree's eps patches; 5 planted stale judges fail)
import judge_pin as _jp; _jp_r = subprocess.run([_sys.executable, '-B', os.path.join(_here, 'judge_pin.py'), '--selftest'], capture_output=True, text=True); assert _jp_r.returncode == 0, 'judge_pin selftest: ' + _jp_r.stdout + _jp_r.stderr
for _t in ("BJ = os.path.join(os.environ.get('TEMP', '.'), 'bj_%s.sh' % rev)", "bash bj_%s.sh %s 14 > /dev/null 2>&1", "PIN = judge_pin.problems(_bj, _jc, _src, _exp, judge_pin.starts_sum(_sf))", "    if PIN: okj = False"):
    assert _t in g, 'gate.py lost the judge pin (U1 builds with the tree\'s build_judge.sh and checks it): ' + _t[:50]
# poison1219: the fresh-memory poison rule of o4fs31 judges like for like (patch_poisonexe.py). Its rule lines must stay in the patch named by the recipe; the run proof
# (plants M2 dropped isNil -> 71 rows flagged, M3 C++-only read of a fresh word -> 71 rows flagged, 0 excused; the 23 gate1095 rows equal) is in MOD/agents/claude2/poison1219/REPORT.md.
_pe = open(os.path.join(_here, '..', 'judge', 'eps', 'patch_poisonexe.py'), encoding='utf-8').read()
for _t in ("xp = exe_fill_(0x5A)", "xb_ != yb_ || bx_->n != by_->n) continue;", "if (!py_ || qb_ != xb_ || py_->n != xn_) continue;", "ex_ = !same_beh_(xz.st, xz.eax, xz.log, xp.st, xp.eax, xp.log, w_, \"0x5A\")", "memset(&m8(c.eax), fs_alloc_fill, n);"):
    assert _t in _pe, 'patch_poisonexe.py lost a rule line: ' + _t[:50]
assert 'patch_poisonexe.py' in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8').read(), 'judge/o4fs.txt recipe lost patch_poisonexe.py'
# the 23 gate1095 POISON-RDTSC rows are equal on o4fs31 (0 real): strict, no POISON-RDTSC / alloc-time-poison waivers come back; 005E74B0 got its checked iterator (5E760F) back
_P23 = '0044C970 00518B90 00528920 005E74B0 005FD890 0067CB40 006AEA00 006AEDC0 006B1870 006B2D30 006B2E90 00776930 008082A0 008B0E10 008B1010 008F67B0 00914270 009481A0 009758E0 00B2C8E0 00B6A020 00BBC900 00BD7000'.split()
_ob = [l.split('\t')[0] for l in open(os.path.join(_here, 'open_baseline.tsv'), encoding='utf-8') if not l.startswith('#')]
_kn = open(os.path.join(_here, 'known.tsv'), encoding='utf-8').read()
assert '004A67C0' not in _ob, '004A67C0: its C++-only frees are fixed (library_trees.h checked iterators): strict'
for _va in _P23: assert _va not in _ob and ('\n' + _va + '\t') not in _kn, _va + ': equal on o4fs31, must stay strict (not in open_baseline / known.tsv)'
assert '\tPOISON-RDTSC\t' not in open(os.path.join(_here, 'open_baseline.tsv'), encoding='utf-8').read() and 'alloc-time poison (o4fs30 default' not in _kn, 'the old poison waivers came back'
# LUA-G 19.12 (LUA-G01 / LUA-G02): the dead-word rule of o4fs36 (judge/eps/patch_luapad.py): the dead half of a collectable Lua TValue (garbage of lua_setfield's local key, A6FB26) and the Lua
# stack above L->top / the CallInfo entries above L->ci are not compared. Planted on big (g_luag5, ORA_LUAPAD=0 = the o4fs31 rule): the 20 rows below fail again with their old first diffs.
_lp = open(os.path.join(_here, '..', 'judge', 'eps', 'patch_luapad.py'), encoding='utf-8').read()
for _t in ("static bool lua_pad_(u32 w)", "static bool lua_dead_(u32 w)", "tt < 4 || tt > 8 || (s == 2 && tt != t0)", "(word(s, lo + 4) & 0xFF) != tt", "ci < baseci || ci >= endci || (ci - baseci) % 0x18",
           "(w >= top && w < last + 0x50) || (w >= ci + 0x18 && w < endci + 0x18)", "(lua_pad_(w) || lua_dead_(w))", 'getenv("ORA_LUAPAD")'):
    assert _t in _lp, 'patch_luapad.py lost a rule line: ' + _t[:50]
assert any(l.startswith('o4fs40\t') and 'patch_luapad.py' in l for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8')), 'judge/o4fs.txt recipe lost patch_luapad.py in o4fs40 (o4fs36 merged into the one line at B10.97)'
_LUAG_EQ = '0088DC10 00898C60 00899300 0089A480 0089B4E0 008A7CB0 008A7E60 008AF260 008B1EC0 008B21A0 008B7D30 008B8640 008C03B0 008C3170 008C6990 008CA010 008CA1F0'.split()   # equal on o4fs36 (LUA-G 19.12)
for _va in _LUAG_EQ: assert _va not in _ob, _va + ': equal on o4fs36 (dead-word rule, first diff A6FB26 / dead stack gone), must not be tracked as a diff again (a write-only luakod static waiver in known.tsv is allowed: other seeds show it)'
_LUAG_KN = '008A2BC0 0089CC50 008A3E70 008B07C0 008B0940 008B1210 008B28C0 008BAA10 008BD340 008BD900 008D0EA0 008D24F0 008BC740 008B8FF0 0088F1D0 008ADE00 008A8070 00A6B840'.split()   # waived with evidence (LUA-G 19.12)
for _va in _LUAG_KN: assert ('\n' + _va + '\t') in _kn and _va not in _ob, _va + ': LUA-G 19.12 waiver (known.tsv) lost, or the row is tracked twice'
# GetSquadronPlanes / GetPayloads / GetGuns read their argument before the table (the exe order, 888AA0 then B67930): else the freed blocks the table takes differ (fresh-memory diff at +146FFA4 on o4fs36)
_pl = open(os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own', 'script', 'planes.cpp'), encoding='utf-8').read(); _dv = open(os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own', 'script', 'devices.cpp'), encoding='utf-8').read()
assert 'Squadron* const squadron = call.object<Squadron>(0);' in _pl and 'forEachPlane(squadron, [&](const Plane* plane) {' in _pl, 'getSquadronPlanes lost its argument-before-table order (exe 89CD4F 888AA0, then 89CD70 B67930)'
assert 'Unit* const unit = call.object(0);' in _dv.split('void listParts')[1].split('}')[0] if 'void listParts' in _dv else False, 'listParts (GetGuns / GetPayloads) lost its argument-before-table order'
assert not any(l.startswith('005E74B0\t') for l in open(os.path.join(_here, 'iter_baseline.tsv'), encoding='utf-8')), '005E74B0 is fixed: not in iter_baseline.tsv'
# rows1219 (19.12): 00BC40F0 scatterPuffs is fixed (addPuff's index loop BC3F0D, the exe's NaN order of 481C90/481D40/BC4053): equal on seeds 1-5,
# strict. 00729D30 makePatterns: the MOD guard is narrowed to the cases that read behind the table; its remaining diffs are exactly those (known.tsv ON PURPOSE line).
assert '00BC40F0' not in _ob and '\n00BC40F0\t' not in _kn, '00BC40F0 is fixed (rows1219): strict, not in open_baseline / known.tsv'
assert '00729D30' not in _ob and '\n00729D30\tON PURPOSE (MOD_CHANGES 00729D30' in _kn, '00729D30: ON PURPOSE line in known.tsv only (rows1219)'
_gs = open(os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own', 'weapons', 'guns', 'gun_setup.cpp'), encoding='utf-8').read()
assert 'if (place >= guns && all > 0) continue;' in _gs and 'groupPlace >= guns) return;' not in _gs, 'makePatterns: the MOD guard must stay per mode and only where the copy reads behind the table'
# HUD-DOTS (20.12): 0x547A20 draws no icon for a missile launcher in a stock group. Both C++ bodies (weapon module = the one that runs, own/lanec_scene twin = the one the
# judge compares) call weapon_groups::isMissileLauncher before the icon is made; tools/checks/hud_group_dots.py (+ --selftest with its plants) runs in player.py names;
# the change is registered in MOD_CHANGES.tsv.
_root = os.path.join(_here, '..', '..', '..')
_wm4 = open(os.path.join(_root, 'src', 'game', 'weapons', 'weapon', 'src', 'weapon_more4.h'), encoding='utf-8').read()
_tw = open(os.path.join(_root, 'src', 'x64', 'clean', 'own', 'lanec_scene', 'xscene428d30_01.cpp'), encoding='utf-8').read()
_hp = open(os.path.join(_root, 'tools', 'build', 'player.py'), encoding='utf-8').read()
assert 'if (!match || ::weapon_groups::isMissileLauncher(gun)) continue;' in _wm4, '0x547A20 (weapon module, the body that runs): a missile launcher must get no icon (HUD-DOTS)'
assert 'weapon_groups::isMissileLauncher(addressOf(gun_48))' in _tw, '0x547A20 twin row (own/lanec_scene): a missile launcher must get no icon (HUD-DOTS)'
assert "'/tools/checks/hud_group_dots.py', '--selftest'" in _hp and "'/tools/checks/hud_group_dots.py']" in _hp, 'player.py names must run hud_group_dots.py and its --selftest (HUD-DOTS)'
assert '\n00547A20\tweapon\tbugfix\t' in open(os.path.join(_root, 'src', 'x64', 'clean', 'MOD_CHANGES.tsv'), encoding='utf-8').read(), '00547A20 is an on-purpose MOD change: MOD_CHANGES.tsv row (HUD-DOTS)'
if _r0.returncode != 2:
    _r2 = subprocess.run([_sys.executable, '-B', os.path.join(_here, 'iter_check.py'), '--rows', '005E74B0'], capture_output=True, text=True); assert _r2.returncode == 0, '005E74B0 lost its checked-iterator test: ' + _r2.stdout
    # library_trees.inc template rows are scanned too: insert(hint) 4A49B0 (4A67C0's frees), ++ 449000, -- 47DD10, valueOfName 8CFB20 keep their tests; a planted template row fails
    _r3 = subprocess.run([_sys.executable, '-B', os.path.join(_here, 'iter_check.py'), '--rows', '004A49B0,00449000,0047DD10,008CFB20'], capture_output=True, text=True); assert _r3.returncode == 0 and ' 4 rows' in _r3.stdout, 'library_trees rows lost their checked-iterator tests: ' + _r3.stdout
    _r4 = subprocess.run([_sys.executable, '-B', os.path.join(_here, 'iter_check.py'), '--rows', '004A49B0', '--plant', '004A49B0'], capture_output=True, text=True); assert _r4.returncode == 1 and '004A49B0' in _r4.stdout, 'iter_check must FAIL on a planted template row: ' + _r4.stdout
# crit5_1219 19.12: the 14 hot rows under 50 %. (1) judge/starts = hand start states the TREE owns (fake renderer + device for the render rows, pass/packet model, mesh pool, gun nodes ...);
# build_judge.sh compiles and links them, gate U1 uploads them, judge_pin compares their md5 with judge.cmd (starts=). (2) o4fs32 = o4fs31 + patch_capwrap.py (judge segfault at 00424C40:
# an object whose end passes 4 GB counted as a global of the image). (3) the C++ of 00B43410 / 00B44750 (game render_core, not in clean/own) is linked into the judge (it was fs_unlinked).
_bjs = open(os.path.join(_here, '..', 'judge', 'build_judge.sh'), encoding='utf-8').read()
assert '$(ls o_starts/*.o 2>/dev/null) $JD/fsset/*.o' in _bjs, 'build_judge.sh must link the tree starts BEFORE fsset/*.o (the oldest registered hand setup of a row wins: 00902920 has an old fsset one)'
for _t in ("o_starts", "starts/setup_*.cpp", "starts=$STARTSUM", "exit 4", "render_core/apply_state render_core/bind_geometry render_core/bind_geometry_runtime render_misc/render_fields"):
    assert _t in _bjs, 'build_judge.sh lost the hand start states / game sources of the judge: ' + _t
for _t in ("('starts', REV + ':tools/faultsim/judge/starts')", "judge_pin.starts_sum(_sf)"):
    assert _t in g, 'gate.py U1 lost the upload / pin of judge/starts: ' + _t
import re as _re
_sd = os.path.join(_here, '..', 'judge', 'starts'); _hotv = set(hot_cov.load_hot())
_setups = sorted(f for f in os.listdir(_sd) if f.startswith('setup_') and f.endswith('.cpp'))
assert len(_setups) >= 11, 'judge/starts: the crit5_1219 / crit5_1219b hand setups are gone: ' + str(_setups)
assert os.path.exists(os.path.join(_sd, 'crew_model.h')), 'judge/starts/crew_model.h (the crew model of 00902920 / 009030C0) is gone'
_owner = {}   # zerocase1219: one hand setup per row (the judge takes the LAST registered for an address, silently): a row in two files fails here
def _start_rows(_f, _t):   # setup_VA.cpp: SETUP(0xVA) with VA = the file name; setup_<group>.cpp (zerocase1219): Many({0x..., ...}, fn) lists of rows sharing one start
    if _re.fullmatch(r'setup_[0-9A-Fa-f]{8}\.cpp', _f):
        _m = _re.search(r'SETUP\(0x([0-9A-Fa-f]+)\)', _t)
        assert _m and '%08X' % int(_m[1], 16) == _f[6:14].upper(), _f + ': SETUP address does not match the file name'
        return ['%08X' % int(_m[1], 16)]
    _g = [x for _l in _re.findall(r'(?:Many\s+|,\s*)\w+\(\{([^}]*)\}', _t) for x in _re.findall(r'0x([0-9A-Fa-f]{8})', _l)]
    assert _g and 'SETUP(' not in _t, _f + ': a group start file registers its rows with Many({0x........, ...}, fn), not SETUP'
    return ['%08X' % int(x, 16) for x in _g]
def _check_owners(files):
    own = {}
    for _f, _t in files:
        for _v in _start_rows(_f, _t):
            assert _v not in own, _v + ': two hand setups (' + own[_v] + ', ' + _f + '): the judge would keep one of them silently'
            own[_v] = _f
    return own
_owner = _check_owners([(_f, open(os.path.join(_sd, _f), encoding='utf-8').read()) for _f in _setups])
try: _check_owners([('setup_zero_a.cpp', 'static Many m1({0x00A619A0}, f);'), ('setup_00A619A0.cpp', 'SETUP(0x00A619A0) {}')]); raise SystemExit('planted: a row with two hand setups must FAIL')
except AssertionError: pass
for _f in _setups:
    assert b'\r' not in open(os.path.join(_sd, _f), 'rb').read(), _f + ': CR in a start file (judge_pin hashes LF)'
assert 'o4fs32' in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8').read() and 'patch_capwrap.py' in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8').read(), 'o4fs.txt: o4fs32 + patch_capwrap.py'
_cw = open(os.path.join(_here, '..', 'judge', 'eps', 'patch_capwrap.py'), encoding='utf-8').read()
for _t in ("(u64)o.at + o.len > 0x100000000ull", "(u64)o.at + o.len <= IMAGE_END"):
    assert _t in _cw, 'patch_capwrap.py lost its 64-bit range test: ' + _t
# planted: a judge without the starts (STARTS=0 / a stale upload) drops 00B43410 from 27/28 to 0/28, 00AF63A0, 00B44750, 00B74280, 00AB1150, 00B0CA40 likewise: the real floors FAIL
_fl2 = hot_cov.load_floors(); _hot2 = hot_cov.load_hot()
for _va, _b in (('00B43410', 28), ('00AF63A0', 44), ('00B44750', 32), ('00B74280', 2), ('00AB1150', 6), ('00B0CA40', 12), ('00901C20', 30), ('0085A270', 16), ('00424C40', 8), ('00902920', 72), ('009030C0', 56)):
    assert _fl2.get(_va, (0, ''))[0] >= 50, _va + ': the floor of the crit5_1219 row must be >= 50 in hot_cov.tsv'
    _f2, _w2, _r2, _i2 = hot_cov.check([HL(_va, 0, _b, 60)], _hot2, _fl2)
    assert any(x.startswith(_va) for x in _f2), 'planted: %s without its hand start (0/%d) must FAIL the floor' % (_va, _b)
subprocess.check_call([_sys.executable, '-B', os.path.join(_here, 'test_tools.py')])
# misc1219 19.12: the rows fixed after the exe (judge o4fs40, g_misc_t3 equal, base g_misc_base diff) keep the exe's form in the C++; the rows waived as init-zero keep their words in init_fields.tsv.
# A planted old text (the C++ before the fix) makes each pin FAIL; the fixed rows stay strict (out of open_baseline / known.tsv).
_own = os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own')
def _txt(rel): return open(os.path.join(_own, rel), encoding='utf-8', newline='').read()
for _rel, _needles in (
        ('weapons/racks/racks.cpp', ('if (!(s.reloads[i] >= 0.0f)) continue;', 'if (!(s.reloads[i] < 0.0f)) continue;')),
        ('ai/submarine_attack.cpp', ('!(submarine->wantedHeight > kDeep)',)),
        ('weapons/vector_math.h', ('inline float wrappedByTurns(float angle)',)),
        ('weapons/turret.h', ('return wrappedByTurns(a - b);', 'return wrappedByTurns(a + b);')),
        ('weapons/sectors.h', ('if (begin == end) return false;', 'at != end; at +=')),
        ('scene/visibility.cpp', ('u8 updateSoldier(Soldier* self, const Vec3* at)', 'if (!camera) return self->isShown;')),
        ('ai/ship_steering.cpp', ('!(std::fabs(turnRate) > 0.0001f) || !(std::fabs(speed) > 1.0f)', 'return squares > 1e-10 ? std::sqrt(squares) : 0.0f;')),
        ('planes/air_traffic.cpp', ('QueuedSquadron* joinQueue(',)),
        ('planes/airfield.cpp', ('if (a->targetCount >= kMostTargets) return;', 'place != end; place += sizeof(Hangar)')),
        ('planes/deck_spots.cpp', ('at != end; at += sizeof(Ref<Plane>)',)),
        ('planes/plane_steps.cpp', ('if (p->dead) return;                                                     // 7CA50F',)),
        ('ships/ship_life.cpp', ('return begin != 0 && static_cast<s32>(end - begin) / size != 0;',)),
        ('scene/nodes.cpp', ('return list.first ? static_cast<s32>(list.last.address - list.first.address) >> 3 : 0;',)),
        ('ships/buildings.cpp', ('static_cast<s32>(model->looksEnd.address - model->looks.address) >> 4',))):
    _t = _txt(_rel)
    for _n in _needles: assert _n in _t, 'misc1219: %s lost the exe form of its fix: %s' % (_rel, _n[:60])
_MISC_FIXED = '00438AA0 00438B10 0048A010 006BF720 006D0530 006D2980 006E44C0 0072AB10 007F5FC0 007F60A0 0080F9F0 009DACD0 009DB820 009E4D00 009E4D90 00B87200 007CA3F0'.split()
_ob2 = [l.split('\t')[0] for l in open(os.path.join(_here, 'open_baseline.tsv'), encoding='utf-8') if not l.startswith('#')]
_kn2 = open(os.path.join(_here, 'known.tsv'), encoding='utf-8').read()
for _va in _MISC_FIXED: assert _va not in _ob2 and ('\n' + _va + '\t') not in _kn2, _va + ': fixed after the exe (misc1219), must stay strict (not in open_baseline / known.tsv)'
_if = [l.split('\t') for l in open(os.path.join(_here, 'init_fields.tsv'), encoding='utf-8') if l.strip() and not l.startswith('#')]
_INIT_ROWS = '00A1EE50 00A1F0F0 00A1F220 00A1F390 00A1F630 00A1F760 00A1F890 00B33FC0 00B34020 00B340A0 00B34120 00B34230 00B34280 00B342D0 00C30470 00B85EF0 00B860E0 00BA3A60 00BA43B0 00B73270'.split()
for _va in _INIT_ROWS:   # misc1219b: strict now (no known.tsv waiver): the judge gets init_fields.tsv as ORA_MOVED, the words below are what makes each row equal
    assert ('\n' + _va + '\tON PURPOSE (misc1219') not in _kn2, _va + ': the init-zero row is strict since misc1219b (init_fields.tsv words), no known.tsv line'
    assert _va not in _ob2, _va + ': equal with the init_fields.tsv words, not in open_baseline'
    assert any(len(r) > 5 and _va[2:] in r[4].split() for r in _if), _va + ': init_fields.tsv lost the words of this row (the judge would show the zero-init as a diff again)'
_g = open(os.path.join(_here, 'gate.py'), encoding='utf-8').read(); _bj2 = open(os.path.join(_here, '..', 'judge', 'build_judge.sh'), encoding='utf-8').read()
_sh = open(os.path.join(_here, '..', 'shard', 'shard.sh'), encoding='utf-8').read(); _hr = open(os.path.join(_here, 'hot_run.sh'), encoding='utf-8').read()
for _t, _src, _w in (("('gatedata', REV + ':tools/faultsim/gate')", _g, 'gate.py U1 upload of gate/ (moved_fields.tsv, init_fields.tsv)'), ("cat gatedata/moved_fields.tsv gatedata/init_fields.tsv", _bj2, 'build_judge.sh moved_all.tsv'), ("moved=$MOVSUM", _bj2, 'judge.cmd moved= field'),
                     ("$B/zdata/moved_fields.tsv", _sh, 'shard.sh: moved_all.tsv into the bundle'), ("ORA_MOVED=$b/moved_all.tsv", _hr, 'hot_run.sh ORA_MOVED')):
    assert _t in _src, 'misc1219b: the judge no longer gets init_fields.tsv (' + _w + ')'
# diffs1219 UNK01 (20.12): rows fixed following the exe; the judge built from the fixed tree (zerocase 3595d919c + this tree) gives each equal on seeds 1-5 (N=120) with 0 CPP-only heap
# findings; the base judge g_d1219base (same tree without the fix) is the plant (it fails each). New classes, each pinned to its fixed C++ and planted below (the old line put back must FAIL):
#  element release order (5B8FE0 / 8672E0: the users first, then the slot) -> 0086FA90; x87 precision + NaN compare of a float sum (71E27B ja) -> 0071E200; no local-player range guard, the
#  target read again (8E4615 / 8E4631) -> 008E45D0; a virtual's al passed on as it is (A2C941) -> 00A2C8D0; an inline resize(0) reserves first when the capacity is below 0 (ABC931 -> 86A350,
#  B51D83 -> B51B50 at least 0x100) -> 00ABC920 00B51D50; the copy constructor copies 0x11 bytes and IterateNext leaves +0C (B66FA0, B67227) -> 00B68D70 (00B66FA0 equal too); unsigned movement test (B77367 jbe) -> 00B77360
_U01 = [('src/game/effects/effect/cpp/effect_objects.h', 'if (T* const object = slot) { release(object); slot = nullptr; }', 'releaseField((*self)[--self->count]);'),
        ('src/x64/clean/own/weapons/director/director_queue.cpp', 'return !(distance2 > 1.0f);', 'flatDistance2(p, q) + (p.y - q.y) * (p.y - q.y) <= 1.0f'),
        ('src/x64/clean/own/mission/powerups.cpp', 'const s32 now = target;', 'selected && theGame().hasLocalPlayer() && selected->side'),
        ('src/x64/clean/own/mission/powerups.cpp', 'const s32 now = target;', 'selected && (*owners::game<Ref<Game>>().get()).hasLocalPlayer() && selected->side'),
        ('src/x64/clean/own/ai/group.cpp', 'callVirtual<u8>(other->command.get(), 5, {group})', 'acceptsMerge(other->command.get(), group)'),
        ('src/x64/clean/own/menu/widgets/shapes.cpp', 'if (w->points.capacity < 0) reservePoints(w->points, 0);', 'void curveClear(Curve* w) { w->points.count = 0;'),
        ('src/x64/clean/own/render/batches.cpp', 'if (self->entries.capacity < 0) self->entries.reserve(kFirstRoom);', 'self->entries.destroy();'),
        ('src/game/script/lua_cpp/lua_object.h', 'self->tracked = from->tracked;', '    *self = *from;'),
        ('src/game/script/lua_cpp/lua_object.h', 'placeOnStack(value, luaGetTop(L));', 'becomePlace(value, self->owner, top, true);'),
        ('src/x64/clean/own/scene/animation.cpp', 'if (static_cast<u32>(animator.groups.count) <= static_cast<u32>(movement)) return nullptr;', 'movement >= 0 && movement < animator.groups.count ? animator.groups[movement].get()')]
def _u01_bad(text, new, old): return new not in text or old in text
_root = os.path.join(_here, '..', '..', '..')
for _f, _new, _old in _U01:
    _t = open(os.path.join(_root, _f), encoding='utf-8').read()
    assert not _u01_bad(_t, _new, _old), '%s lost the diffs1219 UNK01 fix (%s)' % (_f, _new[:50])
    assert _u01_bad(_t.replace(_new, _old), _new, _old), 'planted: the old line in %s must FAIL' % _f
for _va in ('0071E200', '0086FA90', '008E45D0', '00A2C8D0', '00ABC920', '00B51D50', '00B68D70', '00B77360', '00407000', '00AF9F00'):
    assert _va not in _ob, _va + ' is equal (diffs1219 UNK01 20.12) and must not be tracked again'
print('test_rules ok: new heap overrun, tracked row that overruns, new diff, diff->crash, heap-only->diff, nocase after equal, nocase of a changed row all fail; tracked rows and first-sight nocase pass')
# diffs1219 LUA-M01 19.12: Lua wrappers that must read their arguments as the exe does. (a) bodies the publisher took out still read every argument (SetPump 893240,
# SetBeachFight 89ADB0, AddFire 8ACD10: the reads of 888AA0 take pool blocks); (b) arguments read one by one in the exe's order before the work, never as several reads in
# one argument list (MSVC evaluates those right to left): SetBorderZoneParty 8AEB20, MovCam_SetPosRotZoom 8BFA70, HackPressInput 8D0430, PickSnittDeckPosition 8B6AD0;
# (c) calls the exe makes twice / three times (IsUnitUntouchable 8AC420 slot +140, PilotMoveToRange 8A4590 world matrix), (d) PrepareClass 8C8F70 by the dot path,
# (e) appendLanguage 8D6AF0 / the Language copy 8D5890 (no test for an element of the list, the new text emptied first, same place = nothing read). Plant: the old body fails.
_own = os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own')
_M01 = [   # file, text that must be there, old text (the plant)
    ('script/ships.cpp', 'ROW(0x893240, "SetPump", setPump)', 'ROW(0x893240, "SetPump", nothing)'),
    ('script/ships.cpp', '    (void)call.object(0);\n    (void)call.boolean(1);\n', None),
    ('script/world.cpp', 'ROW(0x89ADB0, "SetBeachFight", setBeachFight)', 'ROW(0x89ADB0, "SetBeachFight", nothing)'),
    ('script/placing.cpp', 'ROW(0x8ACD10, "AddFire", addFire)', 'ROW(0x8ACD10, "AddFire", nothing)'),
    ('script/placing.cpp', '    (void)call.integer(2);\n    (void)call.number(3);\n', None),
    ('script/placing.cpp', '    const Vec3 place = call.vector(0);\n    const int32_t side = call.integer(1);\n    if (BorderZone* const zone = borderZoneAt(place)) zone->side = side;', 'if (BorderZone* const zone = borderZoneAt(call.vector(0))) zone->side = call.integer(1);'),
    ('script/placing.cpp', 'call.push(targetInfo(unit) != nullptr && targetInfo(unit)->untouchable != 0);', 'call.push(info != nullptr && info->untouchable != 0);'),
    ('script/screens.cpp', '    const Vec3 place = call.vector(0), turn = call.vector(1);\n    const float zoom = call.number(2);\n', 'setPositionAndTurn(movieCamera(), call.vector(0), call.vector(1));'),
    ('script/screens.cpp', '    const int32_t input = call.integer(0);\n    const float value = call.number(1, 1.0f);\n', 'pressInput(call.integer(0), call.number(1, 1.0f), game::OwnedString(call.has(2) ? call.text(2) : ""), call.number(3, 0.0f));'),
    ('script/camera.cpp', '    Unit* const ship = call.object(1);\n    Unit* const target = unitOrNone(call, 2);\n    goToDeck(movieCamera(), name, ship, target);', 'goToDeck(movieCamera(), Text(call, 0), call.object(1), unitOrNone(call, 2));'),
    ('script/orders.cpp', 'for (int32_t i = 0; i < 3; ++i) (void)unit->matrix();', None),
    ('script/setup.cpp', 'BSP_LuaObject_ResolveDotPath>(&globals, &nation, &path, &found);', 'lua_cpp::getByName(&globals, &classes, "VehicleClass");'),
    ('script/setup.cpp', '    const int32_t local = owners::game<Ref<Game>>().get()->localPlayer;\n    pushPowerupNames(call.has(0) ? call.integer(0) : local, &call.frame);', 'pushPowerupNames(call.integer(0, theGame()->localPlayer), &call.frame);'),
    ('script/setup.cpp', '    const int32_t local = owners::game<Ref<Game>>().get()->localPlayer;\n    pushPowerupNames(call.has(0) ? call.integer(0) : local, &call.frame);', 'pushPowerupNames(call.integer(0, owners::game<Ref<Game>>().get()->localPlayer), &call.frame);'),
    ('mission/languages.cpp', '    if (Language* const to = list->place(list->count)) game::Element<Language>::copy(*to, *language);\n    ++list->count;', 'void appendLanguage(Languages* list, const Language* language) { list->append(*language); }'),
    ('mission/languages.h', '        to.construct();\n        if (&to == &from) return;\n        to.resize(from.length, true);', 'to.textFile.construct(from.textFile.view());'),
]
def _m01_problems(read):
    return ['%s: %s' % (f, (old or need)[:60]) for f, need, old in _M01 if need not in read(f) or (old is not None and old in read(f))]
_m01_text = {f: open(os.path.join(_own, *f.split('/')), encoding='utf-8').read().replace('\r\n', '\n') for f in {x[0] for x in _M01}}
assert _m01_problems(_m01_text.get) == [], 'LUA-M01 wrappers lost the exe\'s argument reads / order: ' + '; '.join(_m01_problems(_m01_text.get))
for _f, _need, _old in _M01:   # planted: each fixed body put back to the old code (or the pinned lines taken out) must FAIL
    _pl = dict(_m01_text); _pl[_f] = _pl[_f].replace(_need, _old if _old is not None else '')
    assert _m01_problems(_pl.get), 'planted old code in %s not caught: %s' % (_f, (_old or _need)[:50])
print('test_rules: LUA-M01 argument-order pins ok (%d pins, %d plants caught)' % (len(_M01), len(_M01)))

# zerocase1219 19.12: gate step U3z (report only) = grade/zero_case.zero_rows over U3 + U5 + U6 lines. Planted: equal-0 and nocase rows listed, a row with a real capture case not.
import sys as _zsys; _zsys.path.insert(0, os.path.join(os.path.dirname(os.path.abspath(__file__)), '..', 'grade')); import zero_case as _zc; _zc.selftest()
assert "_zc.zero_rows(list(res) + list(U5.get('res5') or []) + list(U6R.get('res') or [])" in g, 'gate.py U3z step drifted from zero_case.zero_rows'
# zerocase1219 19.12: o4fs40 = every 19.12 judge patch in ONE recipe line (capwrap crit5_1219, preset LUA-S00, luapad LUA-G, crtio + exitstop zerocase1219); the default of build_judge.sh
_rc = [l.split('\t') for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs40\t')]
assert _rc and all(p_ in _rc[0][2] for p_ in ('patch_capwrap.py', 'patch_preset.py', 'patch_luapad.py', 'patch_crtio.py', 'patch_exitstop.py')), 'o4fs.txt: o4fs40 must carry every 19.12 patch'
for _p, _t in (('patch_crtio.py', 'm32(0x109EDA0) = b; m32(0x109ED84) = 32;'), ('patch_exitstop.py', 'put_fn(0xBFBDBB,'), ('patch_exitstop.py', 'q >= 0xE16830 && q < 0xE16840')):
    assert _t in open(os.path.join(_here, '..', 'judge', 'eps', _p), encoding='utf-8').read(), _p + ' lost its rule: ' + _t
# JUDGE1219 20.12: o4fs42 = o4fs40 + patch_callmatch (calls to no-code addresses matched for st0/pops, Windows text arguments compared as texts, own pops of 3 forwarders,
# never-written out vectors); the default of build_judge.sh. Plant on big: ORA_CALLMATCH=0 = the o4fs40 answers (71D550 7B9080 A18570 AB6A70 are abi again)
_rc42 = [l.split('\t') for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs42\t')]
assert _rc42 and all(p_ in _rc42[0][2].split() for p_ in _rc[0][2].split()) and 'patch_callmatch.py' in _rc42[0][2], 'o4fs.txt: o4fs42 must carry o4fs40 and patch_callmatch'
_rc43 = [l.split('\t')[2].split() for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs43\t')]
assert len(_rc43) == 1 and set(_rc42[0][2].split()) | {'patch_twin.py', 'patch_caseshow.py', 'patch_onetext.py'} <= set(_rc43[0]), 'o4fs.txt: o4fs43 must carry o4fs42, the twin judge and patch_onetext'
_rc44 = [l.split('\t')[2].split() for l in open(os.path.join(_here, '..', 'judge', 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs44\t')]
assert len(_rc44) == 1 and _rc44[0] == _rc43[0] + ['patch_twinshared.py'], 'o4fs.txt: o4fs44 must be o4fs43 + patch_twinshared.py'
# 20.12 B10.101: rows of a shared pool's twin keep the init_fields.tsv words of their own `this` (BA3A60, BA43B0). Plant on big: the o4fs43 judge of the same tree says diff for both.
assert '!(g_twin->mode & 4)' in open(os.path.join(_here, '..', 'judge', 'eps', 'patch_twinshared.py'), encoding='utf-8').read(), 'patch_twinshared.py lost its rule'
_cp = open(os.path.join(_here, '..', '..', '..', 'src', 'x64', 'clean', 'own', 'effects', 'curve_pool_twin.cpp'), encoding='utf-8').read()
assert 'native64::kTwinImport | native64::kTwinExport | native64::kTwinShared' in _cp, 'curve_pool_twin.cpp: the rows of a shared pool must say kTwinShared'
assert 'if ((u64)b + i >= image_end_) return false;' in open(os.path.join(_here, '..', 'judge', 'eps', 'patch_onetext.py'), encoding='utf-8').read(), 'patch_onetext.py lost its rule'
_cm = open(os.path.join(_here, '..', 'judge', 'eps', 'patch_callmatch.py'), encoding='utf-8').read()
for _t in ('ORA_CALLMATCH', '0xFEFEFEFEu && callmatch_()'):
    assert _t in _cm, 'patch_callmatch.py lost its rule: ' + _t
assert 'O=${O4FS:-$JD/o4fs44}' in open(os.path.join(_here, '..', 'judge', 'build_judge.sh'), encoding='utf-8').read(), 'build_judge.sh: the default judge is not o4fs44'
# zerocase1219 ZEROCASE2: constructor starts (judge/starts/exe_call.h + setup_zero_ctor.cpp: 'this' built by the exe's own operator new + class constructor). Plant = the judge
# of the same tree without the file: the 6 rows are nocase again (out/zc2a vs zc2c on big).
_zc = open(os.path.join(_sd, 'setup_zero_ctor.cpp'), encoding='utf-8').read()
for _v in ('004E1A50', '00590600', '0066FB00', '00784D60', '00AAFEF0', '00ABDE90'):
    assert _owner.get(_v) == 'setup_zero_ctor.cpp', _v + ': the constructor start of ZEROCASE2 is gone'
assert 'enter(x32::find(va), c, budget)' in open(os.path.join(_sd, 'exe_call.h'), encoding='utf-8').read(), 'exe_call.h must run the exe function itself (lifted core), not a hand model'
# s2a_s1 20.12 (Buoc 2a S1): the TWIN judge. o4fs41 = o4fs40 + patch_twin.py (rows of own/native64 type tables run as import -> row -> export, shell compared with the exe,
# INVALID-INPUT = a case whose shell holds a pointer into no known block: counted, not compared, never a real case) + patch_caseshow.py (ORA_CASE_SHOW=VA:K one-case dump).
_jd = os.path.join(_here, '..', 'judge'); _root = os.path.normpath(os.path.join(_here, '..', '..', '..'))
_r41 = [l.rstrip('\n').split('\t') for l in open(os.path.join(_jd, 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs41\t')]
_r40 = [l.rstrip('\n').split('\t') for l in open(os.path.join(_jd, 'o4fs.txt'), encoding='utf-8') if l.startswith('o4fs40\t')]
assert len(_r41) == 1 and _r41[0][2].split() == _r40[0][2].split() + ['patch_twin.py', 'patch_caseshow.py'], 'o4fs.txt: o4fs41 must be o4fs40 + patch_twin.py patch_caseshow.py (one line, never reused)'
def _recipe_ok(_name, _text):   # the DEFAULT recipe (whatever number lane B gives the merged line) carries every o4fs41 patch
    _l = [l.rstrip('\n').split('\t') for l in _text.splitlines() if l.startswith(_name + '\t')]
    return len(_l) == 1 and set(_r41[0][2].split()) <= set(_l[0][2].split())
_dn = _jp.tree_default(open(os.path.join(_jd, 'build_judge.sh'), encoding='utf-8').read()); _o4 = open(os.path.join(_jd, 'o4fs.txt'), encoding='utf-8').read()
assert _recipe_ok(_dn, _o4), 'build_judge.sh default %s lacks patches of o4fs41 (twin judge / case show): merge them into ONE recipe line' % _dn
assert not _recipe_ok('o4fs42x', _o4 + '\no4fs42x\tora_fs28\t' + _r40[0][2] + ' patch_callmatch.py\n'), 'planted: a default recipe without patch_twin.py must FAIL'
assert _recipe_ok('o4fs43x', _o4 + '\no4fs43x\tora_fs28\t' + _r41[0][2] + ' patch_callmatch.py\n'), 'a merged line with every patch must pass'
_pt = open(os.path.join(_jd, 'eps', 'patch_twin.py'), encoding='utf-8').read()
for _t in ('static bool moved_word_(u32 w) { if (g_twin) return false;', 'g_twin->check_shell(g_twin_self, fs_twin_known', 'if (twin_ck_ == 0) { if (s == OK) ++g_twin_ran; if (!g_twin_invalid++)', 'if (twin_ck_ != 1 && !fs_giant_ask)', 'twin round trip export(import(shell)) != shell',
           '|invalid-input %u (exe returned in %u, stopped in %u; first ', 'if (!skip && twin_masked_(w)) { skip = true; ++g_twin_masked; }', 'getenv("ORA_TWIN_ACCEPT")', '!getenv("ORA_TWIN") || atoi(getenv("ORA_TWIN")) != 0', 'body = twin_body_;',
           'if (a >= HEAP + 16 && e <= (u64)(u32)m32(HEAP)) return 1;'):
    assert _t in _pt, 'patch_twin.py lost its rule: ' + _t
# FsTwinRow: the judge's copy (patch_twin.py) and the tree's (own/native64/marshal.h) must have the same fields in the same order
_mh = open(os.path.join(_root, 'src', 'x64', 'clean', 'own', 'native64', 'marshal.h'), encoding='utf-8').read()
_sj = _pt[_pt.index('struct FsTwinRow {'):]; _sj = _sj[:_sj.index('};')]; _st = _mh[_mh.index('struct FsTwinRow {'):]; _st = _st[:_st.index('\n};')]
_norm = lambda s: _re.sub(r'\s+', ' ', _re.sub(r'//[^\n]*', '', s).replace('std::uint32_t', 'u32')).replace('struct FsTwinRow { ', '').strip()
assert _norm(_sj) == _norm(_st), 'FsTwinRow differs between judge/eps/patch_twin.py and own/native64/marshal.h:\n  %s\n  %s' % (_norm(_sj), _norm(_st))
# marshallers: the committed headers are what marshal_gen.py writes, every table passes the static round trip; generator plants (ignore without a reason, dropped field ...)
_mg = os.path.join(_root, 'tools', 'native64', 'marshal_gen.py')
_r = subprocess.run([_sys.executable, '-B', _mg, 'check'], capture_output=True, text=True); assert _r.returncode == 0, 'marshal_gen check: ' + _r.stdout + _r.stderr
_r = subprocess.run([_sys.executable, '-B', _mg, 'selftest'], capture_output=True, text=True); assert _r.returncode == 0, 'marshal_gen selftest: ' + _r.stdout + _r.stderr
# the pilot: OcclusionQuery's 8 rows are twins, the game adopts through the generated import (one path), no hand import left
_ps = open(os.path.join(_root, 'src', 'x64', 'clean', 'own', 'render', 'passes.cpp'), encoding='utf-8').read()
assert 'native64::OcclusionQueryMarshal::importFrom(*self, o, game)' in _ps and 'native64::registerTwin<Query, QueryOwner, native64::OcclusionQueryMarshal, &queries>()' in _ps, 'passes.cpp: the query no longer goes through its twin marshaller'
assert 'self->oldState' not in _ps and 'self->oldMade' not in _ps, 'passes.cpp: a hand import of the query shell is back (the marshaller is the one path)'
_oq = open(os.path.join(_root, 'tools', 'native64', 'types', 'OcclusionQuery.tsv'), encoding='utf-8').read()
assert sorted(l.split('\t')[1] for l in _oq.splitlines() if l.startswith('row\t')) == sorted(['B5FE90', 'B5FDA0', 'B5FE20', 'B5FE60', 'B5FC30', 'B5FC60', 'B5FCA0', 'B5FCE0']), 'OcclusionQuery.tsv: the 8 query rows must stay twins'
# case show (coordinator 20.12): the dump checker and its plants; the patch prints every section the checker wants
_r = subprocess.run([_sys.executable, '-B', os.path.join(_jd, 'case_show_check.py'), '--selftest'], capture_output=True, text=True); assert _r.returncode == 0, 'case_show_check selftest: ' + _r.stdout + _r.stderr
print('test_rules twin ok: o4fs41 recipe + default, patch_twin rules, FsTwinRow judge == tree, marshal_gen check + plants, OcclusionQuery pilot, case show checker')
# native64 ratchet 19.12 (Step 2a S0): player.py runs tools/checks/native64_ratchet.py as a fatal check next to host_locals; a dropped line = counts may rise unseen. Plants: tools/checks/native64_ratchet.py --self-test
_pl = open(os.path.join(_here, '..', '..', 'build', 'player.py'), encoding='utf-8').read()
assert "REPO + '/tools/checks/native64_ratchet.py'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)" in _pl and "if r.returncode: sys.exit('native64_ratchet.py failed:" in _pl, 'player.py lost the native64_ratchet fatal check'
assert _pl.index('native64_ratchet.py') > _pl.index('host_locals.py') and _pl.index('native64_ratchet.py') < _pl.index('test_utf8_widen.py'), 'native64_ratchet must run next to host_locals'
# S3a 20.12 (Step 2a, the first native object): player.py builds and runs the unit test of the marshal rules and of OceanLife with its plants; the settings are filled where the exe sets the word
assert "REPO + '/tools/checks/native64_unit.py', '--selftest'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)" in _pl and "if r.returncode: sys.exit('native64_unit.py --selftest failed:" in _pl, 'player.py lost the native64_unit fatal check'
_own = os.path.join(_root, 'src', 'x64', 'clean', 'own')
# 20.12 (B10.99 stopped at every start): the functions with a boot marker / the engine log run as TRANSLATED code (set_fn "refused: belongs to mark"), their C++ body never runs.
# So nothing made by hand may live in such a body. Planted: the old fillSettings line of 73D410.
import re as _re
_boot = [open(os.path.join(_root, 'src', 'x64', 'boot', f), encoding='utf-8').read() for f in ('hooks.cpp', 'engine_log.cpp')]
_hooked = sorted({int(v, 16) for t in _boot for v in _re.findall(r'(?:\bON|\bset_fn)\(0x([0-9A-Fa-f]+)', t)}); assert 0x73D410 in _hooked and len(_hooked) >= 14, 'boot markers not found: %d' % len(_hooked)
def _by_hand(text, va):
    m = _re.search(r'^// 0*%X\b.*?$(.*?)(?=^// [0-9A-F]{6}\b|\Z)' % va, text, _re.S | _re.M); return bool(m) and 'by hand' in m.group(1)
_seen = 0
for _d, _, _fs in os.walk(_own):
    if not os.path.basename(_d).startswith(('generated_', 'lanec_')): continue
    for _f in _fs:
        if not _f.endswith('.cpp'): continue
        _t = open(os.path.join(_d, _f), encoding='utf-8').read()
        for _va in _hooked:
            if '// %X' % _va not in _t: continue
            _seen += 1; assert not _by_hand(_t, _va), '%s: hand-made code in the body of %X, which a boot marker owns: it never runs (boot/hooks.cpp)' % (_f, _va)
            if _va == 0x73D410: assert 'g_F8D398 = g_F88A0C;' in _t and _by_hand(_t.replace('g_F8D398 = g_F88A0C;', 'fillSettings(g_F8D398 = g_F88A0C);   // by hand'), _va), 'planted: hand-made code in 73D410 must FAIL'
assert _seen >= 6, 'bodies of marked functions found: %d' % _seen
assert 'bridge::takeSettings();' in open(os.path.join(_own, 'ocean', 'field_life.cpp'), encoding='utf-8').read(), 'a sea no longer takes F8D398 when it is made'
_br = open(os.path.join(_own, 'ocean', 'field_life_bridge.cpp'), encoding='utf-8').read()
assert 'OceanLifeMarshal::importFrom(*shell, taken, game)' in _br and 'native64::registerTwin<Legacy32_OceanLife, OceanLife, OceanLifeMarshal, &seas, native64::FixedTwin<' in _br, 'field_life_bridge.cpp: the sea no longer goes through its twin marshaller, or its rows lost the settings twin'
_dn = open(os.path.join(_root, 'tools', 'checks', 'native64_done.tsv'), encoding='utf-8').read()
assert all('\n' + f + '\t' in _dn for f in ('ocean/field_life.cpp', 'ocean/ocean_life.h', 'ocean/ocean_settings.h')), 'native64_done.tsv lost a file of the OceanLife pilot'
print('test_rules S3a ok: native64_unit in player.py, OceanSettings taken when a sea is made, no hand-made code under a boot marker, OceanLife twin + settings twin registered, done list')
# DIFFS1219 20.12: bug classes found by the fault sim in the script / effects / Lua library bodies. Each is a rule on the source text with the old code planted once.
# (a) RULES over whole folders: a double of the game pushed through a FLOAT (luaL_checknumber -> float -> lua_pushnumber lost 29 bits); Lua's buffer not the exe's 512 bytes;
#     a hand-written CRT / x87 float constant as a short decimal in a double (131.946899 is not the float 131.9468994140625)
# (b) PINS of fixed bodies: index loops with the exe's signed span / unsigned compare (no `begin < end` pointer walk), read order, fields the exe does not clear.
import re as _re
_shared = os.path.join(_own, 'lanec_shared')
def _float_number(name, text):      # a float that goes into lowWord / highWord of lua_pushnumber
    t = _re.sub(r'//[^\n]*', '', text)
    return ['%s: %s' % (name, v) for v in _re.findall(r'const\s+float\s+(\w+)\s*=[^;]*;(?=[^}]*function_A679D0\(\w+, lowWord\(\1\), highWord\(\1\)\))', t)]
def _short_double(name, text):      # constexpr double = a decimal of 9 digits or fewer that is a rounded float
    out = []
    for n, v in _re.findall(r'\b(k\w+) = (\d+\.\d{4,})(?![\df])', ' '.join(_re.findall(r'constexpr double[^;]*;', text))):
        import struct as _s
        f = _s.unpack('f', _s.pack('f', float(v)))[0]
        if len(v.replace('.', '').lstrip('0')) <= 9 and f != float(v) and float('%.9g' % f) == float(v): out.append('%s: %s = %s' % (name, n, v))
    return out
_lua_files = {f: open(os.path.join(_shared, f), encoding='utf-8').read() for f in os.listdir(_shared) if f.endswith('.cpp')}
_bad = [x for f, t in _lua_files.items() for x in _float_number(f, t)]
assert _bad == [], 'a Lua number (double) goes through a float: ' + '; '.join(_bad)
assert _float_number('planted', 's32 f(s32 value) {\n    const float x = std::fabs(exe::luaL_checknumber(value, 1));\n    exe::function_A679D0(value, lowWord(x), highWord(x));\n    return 1;\n}'), 'planted float number not caught'
_scripts = {f: open(os.path.join(_own, 'script', f), encoding='utf-8').read() for f in os.listdir(os.path.join(_own, 'script')) if f.endswith('.cpp')}
_bad = [x for f, t in _scripts.items() for x in _short_double(f, t)]
assert _bad == [], 'a float constant written as a short decimal in a double: ' + '; '.join(_bad)
assert _short_double('planted', 'constexpr double kManyTurns = 131.946899, kTurn = 6.28318548;'), 'planted short double not caught'
_D19 = [   # file, text that must be there, old text (the plant; None = the lines taken out)
    ('lua64/luaconf.h', '#define LUAL_BUFFERSIZE\t\t512', '#define LUAL_BUFFERSIZE\t\tBUFSIZ'),
    ('script/ships.cpp', 'if (i >= static_cast<uint32_t>(points)) break;', 'for (const HullPoint* point = kind->hullPoints.get(); point < kind->hullPointsEnd.get(); ++point)'),
    ('script/ships.cpp', 'call.count() == 2 && call.isNumber(1)', 'CatapultMessage(call.isNumber(1) ? call.number(1) : 0.0f)'),
    ('script/placing.cpp', 'for (uint32_t i = 0; i < count(); ++i) {', 'fire < unit->firesEnd.get(); ++fire'),
    ('script/devices.cpp', '(static_cast<uint32_t>(i) <= 4 ? squadron->planes[i].get() : nullptr)', 'for (const Ref<Plane>& plane : *squadron)'),
    ('script/devices.cpp', '    nameTrigger(trigger, function, hasFunction, name);\n    Unit* const unit = call.object(0);\n', 'nameTrigger(trigger, function, hasFunction, Text(call, 2));'),
    ('script/mission.cpp', 'static_cast<uint32_t>(slot) * 4u)->get();', None),
    ('script/screens.cpp', '    const Vec3 to = sceneCamera().world.place;\n    const Vec3& from = unit->place();\n', 'const Vec3 &from = unit->place(), &to = sceneCamera().world.place;'),
    ('script/units.cpp', 'return static_cast<float>(T(v.x) * inverse.right[2] + T(v.y) * inverse.up[2]', 'return speed(unit) + v.x * inverse.right[2]'),
    ('script/units.cpp', 'if (!(speed > 0.001)) return', 'if (!(speed > 0.001f)) return'),
    ('script/camera.cpp', '    const WhenDone done(call, 3);\n    setSecondTarget(movieCamera(), unit, flag, number, done.function, done.values);', 'setSecondTarget(movieCamera(), unitOrNone(call, 0)'),
    ('render/vertices.cpp', 'return static_cast<float>(static_cast<double>(size) * part + start);', 'range.size.x * part.x + range.start.x'),
    ('scene/pools.h', 'std::has_single_bit(size) ? bytes >> std::countr_zero(size)', 'static_cast<u16>(bytes / static_cast<s32>(sizeof(*place)))'),
    ('effects/particle_looks.cpp', '    forgetModelsOf(kind);  ', 'kind->models.destroy();'),
    ('effects/particle_looks.cpp', '    giveBackCurve(kind->length);', 'endCurves(kind, kAxialCurves);'),
    ('effects/particle_looks.cpp', '    pictures.count = 0; ', 'pictures.destroy();'),
    ('effects/particle_files.cpp', '        else giveBackCurve(kind->*c.place);', 'endCurves(kind, Description<KIND>::kCurves);'),
]
def _d19_problems(read): return ['%s: %s' % (f, (old or need)[:60]) for f, need, old in _D19 if need not in read(f) or (old is not None and old in read(f))]
_d19_text = {f: open(os.path.join(_own, *f.split('/')), encoding='utf-8').read().replace('\r\n', '\n') for f in {x[0] for x in _D19}}
assert _d19_problems(_d19_text.get) == [], 'DIFFS1219 bodies lost the exe\'s behaviour: ' + '; '.join(_d19_problems(_d19_text.get))
for _f, _need, _old in _D19:
    _pl = dict(_d19_text); _pl[_f] = _pl[_f].replace(_need, _old or '')
    assert _d19_problems(_pl.get), 'planted old code in %s not caught: %s' % (_f, (_old or _need)[:50])
print('test_rules: DIFFS1219 ok (2 source rules, %d pins, %d plants caught)' % (len(_D19), len(_D19) + 2))
# S3b 20.12 (Step 2a, the second native object: the puffs of a cloud kind): the list lives in CloudPuffs (effects/cloud_puffs.cpp, native, in the done list); clouds.cpp, sky.cpp and the judge reach it only through its owner
_cp = open(os.path.join(_own, 'effects', 'cloud_puffs.cpp'), encoding='utf-8').read()
assert 'crt2008::qsort_ctx(puffs.data()' in _cp and 'std::sort' not in _cp, 'cloud_puffs.cpp: the puffs are sorted with the game\'s own qsort (BC3430 pushes BC2FE0 to BFC350), not std::sort'
assert 'higherOf(shell->radius' in _cp and 'lowerOf(shell->lowest.x' in _cp and 'std::max(shell->radius' not in _cp, 'cloud_puffs.cpp: the exe\'s order of smaller / larger of two (481C90, 481D40, BC4053), not std::min / std::max'
_cl = open(os.path.join(_own, 'effects', 'clouds.cpp'), encoding='utf-8').read()
assert 'registerTwin<Legacy32_CloudKind, CloudPuffs, Marshal, &cloudKinds>()' in _cl and '"cloud")' in _cl and '"sky")' in _cl and 'puffsOf(cloud->kind.get())' in _cl, 'clouds.cpp: the kind goes through its twin marshaller (the rows of a Cloud and of a Sky, too) and its owner'
assert '{0xBC4660, "weather_clouds", "destructBody"' in _cl and '00BC4660:auto_effects=0' in open(os.path.join(_root, 'config', 'game', 'replace.ini'), encoding='utf-8').read(), 'BC4660 (the end of a kind) is the readable row and the generated text is pinned off'
_sk = open(os.path.join(_own, 'ocean', 'sky.cpp'), encoding='utf-8').read()
assert '::effects::puffsOf(self).writeQuads(buffer)' in _sk and 'struct Layer' not in _sk, 'sky.cpp: BC33B0 / BC3410 read the puffs of the kind from its owner, not from the shell'
_dn = open(os.path.join(_root, 'tools', 'checks', 'native64_done.tsv'), encoding='utf-8').read()
assert all('\n' + f + '\t' in _dn for f in ('effects/cloud_puffs.cpp', 'effects/cloud_puffs.h')), 'native64_done.tsv lost a file of the CloudPuffs pilot'
_tb = open(os.path.join(_root, 'tools', 'native64', 'types', 'CloudPuffs.tsv'), encoding='utf-8').read()
assert all(('\nrow\t' + v) in _tb for v in ('BC3EF0\t', 'BC40F0\t', 'BC3430\t', 'BC3930\t', 'BC33B0\t', 'BC3100\t', 'BC4660\t', 'BBE640\t', 'BC4D20\t', 'BBD310\t')), 'CloudPuffs.tsv lost a row of the pilot'
_hh = open(os.path.join(_own, 'shared', 'handles.h'), encoding='utf-8').read()
assert 'for (const auto& one : all) f(one.first, *one.second);' in _hh and 'for (const auto& entry : byAddress_) if (T* owner = at(entry.second)) f(entry.first, *owner);' not in _hh, 'handles.h: Owners::each must call f with the lock let go (a callback that stops the case by a jump left the lock held and the next case waited for ever, judge 20.12)'
_ck = open(os.path.join(_own, 'native64', 'marshal.h'), encoding='utf-8').read()
assert 'static_cast<std::uint64_t>(count) * each' in _ck and 'check.block(' in open(os.path.join(_root, 'tools', 'native64', 'marshal_gen.py'), encoding='utf-8').read(), 'marshal: the size of a list is worked out in 64 bits (Check::block), and the generator uses it'
print('test_rules S3b ok: Owners::each without the lock, Check::block in 64 bits, CloudPuffs sorted with the game qsort, exe larger-of-two order, twin + through rows registered, BC4660 readable, done list, type table rows')
# S4 20.12 (Step 2a, pool 1 of the fixed pools: the curves' pool F8D344): the book lies in the effects owner (effects/curve_pool.cpp, native, in the done list); nothing of the rest of the program
# names the exe's pool object any more except retire() and the twin judge (through kCurvePoolShell); every retired range has a plant result (tools/checks/retired_ranges.tsv)
_cu = open(os.path.join(_own, 'effects', 'curves.cpp'), encoding='utf-8').read()
assert 'CurvePool& pool() { return effectsOwner().curves; }' in _cu and 'global<Pool128x16>' not in _cu and _cu.count('exe::var::effects::curvePool') == 1, 'curves.cpp: the curves are taken from and given to the effects owner; the exe\'s pool object at F8D344 is named once (curvePoolShell()) and never read'
assert 'retire(curvePoolShell(), sizeof(Pool128x16), "effects::curvePool")' in _cu and '{0xCD78B0, "particle_curves", "startCurvePool"' in _cu and '{0xB00090, "particle_curves", "giveCurve"' in _cu and '{0xB004A0, "particle_curves", "takeCurve"' in _cu, 'curves.cpp: the pool range is retired, and its four exe functions are rows (CE0BE0 is dead: CD78B0 no longer registers it)'
_cpp = open(os.path.join(_own, 'effects', 'curve_pool.cpp'), encoding='utf-8').read()
assert 'slab.life[index] = nextFree(slab.life[index]);' in _cpp and 'return refuse("this place is free already")' in _cpp and 'nextLife(life)' in _cpp, 'curve_pool.cpp: a generation per place: a place that is given back moves its life on, and is refused when given twice'
assert 'registerRows()' in open(os.path.join(_own, 'effects', 'curve_pool_twin.cpp'), encoding='utf-8').read() and 'x32::cur()' in open(os.path.join(_own, 'effects', 'curve_pool_twin.cpp'), encoding='utf-8').read(), 'curve_pool_twin.cpp: the rows of the pool are twin rows, and the export keeps the registers of the row'
_dn = open(os.path.join(_root, 'tools', 'checks', 'native64_done.tsv'), encoding='utf-8').read()
assert all('\n' + f + '\t' in _dn for f in ('effects/curve_pool.cpp', 'effects/curve_pool.h')), 'native64_done.tsv lost a file of the curves\' pool'
_ini = open(os.path.join(_root, 'config', 'game', 'replace.ini'), encoding='utf-8').read()
assert '00CE0BE0:lanef_plain' not in _ini and '00CE0BE0:lanec_effects' not in _ini and '00CD78B0=1' in _ini, 'replace.ini: CE0BE0 has no text left; CD78B0 is the readable row'
_rw = open(os.path.join(_own, 'shared', 'retired_watch.cpp'), encoding='utf-8').read()
assert 'PAGE_NOACCESS' in _rw and 'PROT_NONE' in _rw and 'bool retiredStopNow(' in _rw and 'TerminateProcess(GetCurrentProcess(), kStopCode)' in _rw and '_exit(kStopCode)' in _rw, 'retired_watch.cpp: stop mode (no access to the pages of a retired range, exit 86 naming the function) on Windows and Linux'
_rt = [l.rstrip('\n').split('\t') for l in open(os.path.join(_root, 'tools', 'checks', 'retired_ranges.tsv'), encoding='utf-8') if l.strip() and l[0] != '#']
_un = open(os.path.join(_root, 'tools', 'checks', 'native64_unit.py'), encoding='utf-8').read()
assert _rt and all(len(r) == 7 and all(x.strip() for x in r) for r in _rt), 'retired_ranges.tsv: every line has all seven fields, the two plant results among them'
assert all(r[6] in _un for r in _rt), 'retired_ranges.tsv: plant 2 names a plant of native64_unit.py'
_pl = open(os.path.join(_root, 'tools', 'build', 'player.py'), encoding='utf-8').read()
assert "REPO + '/tools/checks/retired_ranges.py', '--selftest'], cwd=REPO, capture_output=True, creationflags=HIDDEN | IDLE)" in _pl and "if r.returncode: sys.exit('retired_ranges.py failed:" in _pl, 'player.py lost the retired_ranges fatal check'
print('test_rules S4 ok: curves from the effects owner, a generation per place, the range retired once, stop mode, twin rows, retired_ranges.tsv with its plants, player.py runs it')

# S4 pool 2. Both bridges use the same book and different owners.
_weak = open(os.path.join(_own, 'shared', 'weak_owner.cpp'), encoding='utf-8').read()
_weak_pool = open(os.path.join(_own, 'shared', 'weak_pool.h'), encoding='utf-8').read()
_pool_twin = open(os.path.join(_own, 'effects', 'curve_pool_twin.cpp'), encoding='utf-8').read()
assert 'WeakPool : game::PlacePool' in _weak_pool and 'CurvePool : game::PlacePool' in open(os.path.join(_own, 'effects', 'curve_pool.h'), encoding='utf-8').read()
assert all('shared/' + f + '\t' in _dn for f in ('weak_pool.h', 'place_pool.h'))
assert _weak.count('data_109CE94') == 1 and 'retire(weakPoolShell(), sizeof(GuestPool), "shared::weakHandlePool")' in _weak
assert all('WeakHandleOwner::get().pool.' + op in _weak for op in ('take()', 'give(slot)'))
assert 'Slot* slot = takeWeakSlot();' in _weak and 'if (flags & 1) giveWeakSlot(slot);' in _weak
assert 'startWeakPool() { WeakHandleOwner::get(); return 0; }' in _weak and '00CE1040' not in _ini
assert all('{0x' + v in _weak and '{0x' + v in _pool_twin for v in ('924D20','924D30','925470','925490','925540'))
assert 'PoolTwin<WeakSlots>::registerRows(weakRows)' in _pool_twin
assert any(r[0] == '109CE94' and r[4].split() == '924D20 924D30 925470 925490 CD8A60 CE1040=dead'.split() and r[5:] == ['takeWeakSlot', 'stale weak handle finds nothing'] for r in _rt)
assert all('WithWeakPool<game::exe::fn::ocean::' + fn + '>::add()' in _pool_twin for fn in ('BSP_OceanWaveFieldBase_Destruct', 'constructField', 'createField'))
assert '00CD8A60=1' in _ini and '{0xCD8A60,' in _weak
for _file in ('appc_init.h', 'appc_game32.cpp'):
    _app = open(os.path.join(_root, 'src', 'game', 'core', 'app_core', 'src', _file), encoding='utf-8').read()
    assert 'weakhandle_pool_init_cd8a60' not in _app and 'WeakHandlePool_DestroyStatic' not in _app
assert 'enter_CE1040' not in open(os.path.join(_own, 'auto_lanef', 'lanec_fix.cpp'), encoding='utf-8').read()
assert not os.path.exists(os.path.join(_own, 'lanec_shared', 'xphysicsce1040_lc2_01.cpp'))
# 20.12 (gate of B10.101, 925470 on flight captures): a row that gives its own `this` back is a case only when `this` is a place in use of the pool; the judge asks check_shell before the case and import_shell in it, so both must know it
def _gives_ok(_t):
    return (all(_x in _t for _x in ('{0xB00090, "giveCurve", true}', '{0xAF81C0, "ParticleParameter_ScalarDeletingDtor", true}', '{0x924D30, "giveWeakSlot", true}', '{0x925470, "deleteWeakSlot", true}'))
            and 'entries[i].givesSelf ? &importGive : &importRow' in _t and 'entries[i].givesSelf ? &checkGive : &checkRow' in _t
            and '(givesSelf && !isPlaceInUse(probe, given, check))' in _t and '(!givesSelf || isPlaceInUse(Binding::pool(), given, check))' in _t)
assert _gives_ok(_pool_twin), 'curve_pool_twin.cpp: a row that gives `this` back must refuse a place that is not in use, in the check and in the import'
for _a, _b in (('? &checkGive : &checkRow', '? &checkRow : &checkRow'), ('"deleteWeakSlot", true}', '"deleteWeakSlot"}')):
    assert not _gives_ok(_pool_twin.replace(_a, _b)), 'planted: the pool twin without its give rule must FAIL: ' + _a
print('test_rules S4 pool 2 ok: weak owner, shared book, retired range, twin rows and plants')

# S5. An old read must fail even in a folder whose dependency counts fell.
_sys.path.insert(0, os.path.join(_root, 'tools', 'checks'))
import native64_ratchet as _ratchet
_slots = _ratchet.singleton_slots(_root)
_owners = open(os.path.join(_own, 'shared', 'owners.h'), encoding='utf-8').read()
_places = [_slots[name] for name in _re.findall(r'\bslots::([\w:]+)', _ratchet.strip(_owners))]
assert sorted(_places) == sorted(set(_slots.values())), 'each protected slot must appear once in owners.h'
_menu = 'menu/screens/menu_screens.cpp'
_clean = open(os.path.join(_own, _menu), encoding='utf-8').read()
assert not _ratchet.singleton_findings(_menu, _clean, _slots)
for _plant in (
    'auto g = global<Ref<Game>>(exe::var::theGame);',
    'auto g = x32::m32(0x%08Xu);' % _slots['theGame'],
    'static Game* game() { return global<Ref<Game>>(::game::exe::var::theGame).get(); }',
):
    _hits = _ratchet.singleton_findings(_menu, _clean + '\n' + _plant, _slots)
    assert len(_hits) == 1 and _hits[0].startswith('singleton %s:%d:' % (_menu, _clean.count('\n') + 2)), (_plant, _hits)
assert not _ratchet.check_singletons(_root), 'singleton outside shared/owners.h'
print('test_rules S5 ok: clean tree and singleton plants by name, number and local wrapper')
