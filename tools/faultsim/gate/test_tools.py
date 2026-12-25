"""Offline plants for U4, shard transport and the ops root."""
import os, runpy, subprocess, sys, tempfile, time
from pathlib import Path
from unittest.mock import patch, Mock
import auto_gate, gate_linux

here = Path(__file__).resolve().parent
root = here.parents[2]
sys.path.insert(0, str(root / 'tools/checks'))
import ops_check

def check_gate(tmp):
    if os.name == 'nt':
        with patch.dict(os.environ, PATH=r'C:\Windows\System32;D:\Git\bin', ProgramFiles=r'C:\Programs'), patch('os.path.isfile', return_value=True):
            assert gate_linux.find_bash().lower() == r'd:\git\bin\bash.exe'
            os.environ['PATH'] = r'C:\Windows\System32'
            assert gate_linux.find_bash().lower() == r'c:\programs\git\usr\bin\bash.exe'
    # 25.12: what the gate says when a part did not run (planted: no judge, one part without a result, a crash of the tools, nothing missing)
    source = (here / 'gate.py').read_text(encoding='utf-8'); part = source[source.index("BUILD = 'g_unknown'"):source.index('sys.excepthook = _infra')]
    class Ended(Exception): pass
    def ended(rc): raise Ended(rc)
    def gate(play):
        reports = tmp / 'faultsim_data/gate'; ctx = dict(TREE='E:/lane', REV='rev', SW='', OUTD=str(reports), time=time, sys=sys, os=Mock(path=os.path, makedirs=os.makedirs, _exit=ended), print=lambda *a, **k: None)
        exec(part, ctx); ctx['BUILD'] = 'g_rev'; ctx['SMALLTXT'] = '; 3 rows in "open, small" (+1): new 00401000 nocase'
        try: play(ctx)
        except Ended as e: return e.args[0], (reports / 'g_rev.txt').read_text(encoding='utf-8')
    def done(c, *names): c['DONE'].update(names)
    def no_judge(c): done(c, 'U0', 'L1', 'L2', 'L3', 'U4'); c['not_run']('U1', 'compile failed'); c['finish']('compile failed')
    def no_u4(c): done(c, *(n for n in c['PARTS'] if n != 'U4')); c['not_run']('U4', 'bash not found'); c['finish']()
    def red_and_no_u4(c): c['bad'].append('U3'); no_u4(c)
    def broke(c): c['CUR'][0] = 'U3'; done(c, 'U0', 'U3'); c['_infra'](ValueError, ValueError('plant'), None)
    def whole(c): done(c, *c['PARTS']); c['finish']()
    for play, rc, texts in ((no_judge, 2, [': NOT RUN 11 of 16 parts (this is no pass): U1 U1c U1p U1h U1L U2 U3 U3w U3k U5 U6: compile failed']), (no_u4, 2, [': NOT RUN 1 of 16 parts (this is no pass): U4: bash not found']),
                            (red_and_no_u4, 1, [': FAIL (U3) + NOT RUN 1 of 16 parts: U4: bash not found']), (broke, 2, ['NOT RUN 15 of 16', 'U3', 'broke in step U3: ValueError: plant']), (whole, 0, [': PASS'])):
        code, rep = gate(play); first = rep.splitlines()[0]
        assert code == rc and all(t in first for t in texts), (play.__name__, code, first)
        assert 'INFRA' not in rep and '3 rows in "open, small" (+1): new 00401000 nocase' in first, first
        result = Mock(stdout=rep, stderr='', returncode=code)
        with patch.multiple(auto_gate, SUB=str(tmp), DONE=str(tmp / 'done'), post=Mock()), patch.object(auto_gate, 'gate', auto_gate.gate1), patch.object(sys, 'argv', ['gate_on_pack.py', 'label', '--out', str(tmp)]), patch('subprocess.run', side_effect=[Mock(stdout='rev'), result]):
            try: runpy.run_path(str(here / 'gate_on_pack.py'))
            except SystemExit as e: assert (e.code == 0) == (rc == 0)
            said = auto_gate.post.call_args[0][0]; word = (tmp / 'FAULTSIM_GATE.txt').read_text(encoding='utf-8').splitlines()[0]
            if 'NOT RUN' in first: assert 'NOT RUN' in said and 'NOT RUN' in word and 'PASS' not in said + word, (said, word)
            assert word.split()[0] == {0: 'PASS', 1: 'FAIL', 2: 'INFRA'}[rc], word   # the word release.py reads
    sh = Mock(side_effect=[Mock(stdout='C:/main/.git', returncode=0), Mock(stdout='ok', returncode=0)])
    with patch.object(gate_linux, 'find_bash', return_value='bash'), patch('os.path.isfile', return_value=True), patch('os.path.isdir', return_value=False), patch('os.path.abspath', side_effect=lambda p: p):
        assert gate_linux.run('E:/lane', sh) == (0, 'ok')
        assert sh.call_args.kwargs['env']['GAME'] == 'C:/main/out/game'

def check_shell(tmp):
    bash = gate_linux.find_bash()
    script = (root / 'src/x64/clean/linux/linux_sim.sh').read_text()
    setup = script[script.index('if [ -z "$MOD"'):script.index('[ -f "$GAME/')]
    for mod in ('', '/override'):
        cmd = 'git() { echo C:/main/.git; }; R=E:/lane\n' + setup + 'echo "$MOD"'
        out = subprocess.check_output([bash, '-c', cmd], env=dict(os.environ, MOD=mod), text=True)
        assert out.strip() == (mod or 'C:/Battlestation Pacifics/MOD'), out
    shard = here.parent / 'shard'
    for plant in (False, True):
        folder = tmp / str(plant)
        folder.mkdir()
        path = shard / 'shard.sh'
        if plant:
            copy = folder / 'plant.sh'
            copy.write_bytes(path.read_bytes().replace(b'ORA_TWIN|', b''))
            path = copy
        r = subprocess.run([bash, (shard / 'test_shard.sh').as_posix(), path.as_posix()], cwd=folder,
                           env={k:v for k,v in os.environ.items() if not k.startswith('ORA_')},
                           capture_output=True, text=True)
        print(r.stdout + r.stderr, end='')
        if plant: assert r.returncode == 2 and 'unsupported ORA_TWIN' in r.stderr
        else: assert r.returncode == 0

if __name__ == '__main__':
    ops_check.main()
    for line in (b'"""_OPS = 1"""', b'# _OPS = 1'):
        error = ops_check.check('plant.py', line + b'\nprint(_OPS)')
        assert error
        print(error)
    with tempfile.TemporaryDirectory(dir=root) as d:
        check_gate(Path(d))
        check_shell(Path(d))
