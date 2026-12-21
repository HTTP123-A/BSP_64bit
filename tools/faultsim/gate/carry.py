"""carry.py BUILD OLD VA... (on big, in ~/bsp_ci/agents/faultsim, from builds/BUILD/gatedata; 22.12, B20.0 0072E6D0): may the bad verdict that gate_state.tsv keeps from the
gated build OLD stand for these rows of BUILD ("the same as the previous build", gate.py was())? Only when the row's code did not change: the body the judge runs there is the same
(`judge list` under each build's sw.ini: module and name, or no body of ours in both) and its machine code and callees are the same (unchanged.py). Anything not proven the same is
'changed', so its verdict is judged fresh: a row that got a new body, or whose body was switched on or off, can not hide behind the verdict of its old code.
Why: the U5 capture of g_2da0fc9c3 kept cap:0072E6D0 'diff' (the World twin row ran the exe's code on the shell); the next gate would have passed the new body's diff as old.
Prints VA<TAB>same|changed<TAB>why per row.     python3 carry.py selftest"""
import os, re, subprocess, sys

def listing(text):
    """{VA: (module, name)} of `judge list` output"""
    return {p[0]: (p[1], p[2]) for p in (l.split('\t') for l in text.splitlines()) if len(p) >= 3 and re.match(r'[0-9A-F]{8}$', p[0])}

def decide(vas, now, old, same_code):
    """now / old: listing() of BUILD and OLD, None = no judge of that build; same_code: {VA: 'same' | 'changed' | 'unknown'} of unchanged.py"""
    out = {}
    for va in vas:
        if now is None or old is None: out[va] = ('changed', 'no judge of %s to compare with' % ('this build' if now is None else 'the old build')); continue
        a, b = now.get(va), old.get(va)
        if a != b: out[va] = ('changed', 'the body the judge runs is %s, before %s' % ('%s %s' % a if a else 'none (the exe code)', '%s %s' % b if b else 'none (the exe code)')); continue
        if a is None: out[va] = ('same', 'no body of ours in either build: the exe code'); continue
        c = same_code.get(va, 'unknown')
        out[va] = ('same', 'same body, same machine code') if c == 'same' else ('changed', 'the machine code of the body or of a callee is %s' % c)
    return out

def selftest():
    now = {'0072E6D0': ('lanec_scene', 'Gun_SetupFromDescriptor'), '00481640': ('scene_entity_manager_update', 'EntityManager_Update'), '00A00000': ('m', 'f')}
    old = {'00481640': ('scene_entity_manager_update', 'EntityManager_Update'), '00A00000': ('m', 'f')}
    d = decide(['0072E6D0', '00481640', '00A00000', '00B00000'], now, old, {'00481640': 'changed', '00A00000': 'same'})
    assert d['0072E6D0'][0] == 'changed', 'planted: a row whose body was switched on (B20.0 72E6D0) must not keep its old verdict'
    assert d['00481640'][0] == 'changed', 'planted: a row whose machine code changed must not keep its old verdict'
    assert d['00A00000'][0] == 'same' and d['00B00000'][0] == 'same', 'an unchanged row (and an exe-only one) keeps its verdict'
    assert decide(['00A00000'], now, {'00A00000': ('m2', 'f')}, {'00A00000': 'same'})['00A00000'][0] == 'changed', 'planted: another module runs the row'
    assert decide(['00A00000'], now, old, {})['00A00000'][0] == 'changed', 'planted: unchanged.py said nothing'
    assert decide(['00A00000'], now, None, {'00A00000': 'same'})['00A00000'][0] == 'changed', 'planted: the old judge is gone'
    print('carry ok: 6 plants caught'); return 0

def judge_list(build):
    d = 'builds/' + build
    if not os.path.isfile(d + '/judge'): return None
    r = subprocess.run([d + '/judge', 'list'], capture_output=True, text=True, errors='replace', env=dict(os.environ, ORA_SWITCHES=d + '/sw.ini'))
    return listing(r.stdout) if r.returncode == 0 else None

if __name__ == '__main__':
    if sys.argv[1:] == ['selftest']: sys.exit(selftest())
    if len(sys.argv) < 3: print(__doc__); sys.exit(2)
    os.chdir(os.path.expanduser('~/bsp_ci/agents/faultsim')); build, old, vas = sys.argv[1], sys.argv[2], sys.argv[3:]
    now_l, old_l = judge_list(build), judge_list(old); code = {}
    ask = [v for v in vas if now_l is not None and old_l is not None and now_l.get(v) and now_l.get(v) == old_l.get(v)]
    if ask:
        r = subprocess.run([sys.executable, '-B', os.path.join(os.path.dirname(os.path.abspath(__file__)), 'unchanged.py'), build, old] + ask, capture_output=True, text=True, errors='replace')
        code = {p[0]: p[1] for p in (l.split('\t') for l in r.stdout.splitlines()) if len(p) >= 2}
    for va, (verdict, why) in sorted(decide(vas, now_l, old_l, code).items()): print('%s\t%s\t%s' % (va, verdict, why))
