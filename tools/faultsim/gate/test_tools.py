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
    source = (here / 'gate.py').read_text(encoding='utf-8')
    tail = source[source.index('import gate_linux'):source.index('if badrows: rep +=')]
    for bash, reason in [(None, 'bash not found'), ('bash', 'no game data')]:
        sh = Mock(return_value=Mock(stdout='C:/main/.git', returncode=0))
        ctx = dict(TREE='E:/lane', sh=sh, lines=[], bad=[], time=time, BUILD='g_rev', REV='rev',
                   SW='', T0=time.time(), playing_wait=Mock(WAITED=[0]), SMALLTXT='; 3 rows in "open, small" (+1): new 00401000 nocase')
        with patch.object(gate_linux, 'find_bash', return_value=bash), patch('os.path.isfile', side_effect=lambda p: p.endswith('.sh')), patch('os.path.isdir', return_value=False):
            exec(tail, ctx)
        marker = 'U4 NOT RUN: ' + reason
        assert '3 rows in "open, small" (+1): new 00401000 nocase' in ctx['rep'].splitlines()[0], 'the first line must name the small rows'
        assert marker in ctx['rep'].splitlines()[0] and ctx['verdict'].startswith('INFRA')
        reports = tmp / 'faultsim_data/gate'
        reports.mkdir(parents=True, exist_ok=True)
        (reports / 'g_rev.txt').write_text(ctx['rep'])
        result = Mock(stdout=ctx['rep'], returncode=2)
        with patch.multiple(auto_gate, SUB=str(tmp), DONE=str(tmp / 'done'), post=Mock()), patch.object(auto_gate, 'gate', auto_gate.gate1), patch.object(sys, 'argv', ['gate_on_pack.py', 'label', '--out', str(tmp)]), patch('subprocess.run', side_effect=[Mock(stdout='rev'), result]):
            try: runpy.run_path(str(here / 'gate_on_pack.py'))
            except SystemExit as e: assert e.code != 0
            assert marker in auto_gate.post.call_args[0][0]
            assert marker in (tmp / 'FAULTSIM_GATE.txt').read_text().splitlines()[0]
    sh = Mock(side_effect=[Mock(stdout='C:/main/.git', returncode=0), Mock(stdout='ok', returncode=0)])
    with patch.object(gate_linux, 'find_bash', return_value='bash'), patch('os.path.isfile', return_value=True), patch('os.path.isdir', return_value=False), patch('os.path.abspath', side_effect=lambda p: p):
        assert gate_linux.run('E:/lane', sh) == (0, 'ok')
        assert sh.call_args.kwargs['env']['GAME'] == 'C:/main/out/game'

def check_shell(tmp):
    bash = gate_linux.find_bash()
    script = (root / 'src/x64/clean/linux/linux_sim.sh').read_text()
    setup = script[script.index('if [ -z "$MOD"'):script.index('[ -f "$GAME/')]
    for mod in ('', '/override'):
        cmd = 'git() { echo C:/main/.git; }; R=E:/lane\n' + setup + 'echo "$MSL"'
        out = subprocess.check_output([bash, '-c', cmd], env=dict(os.environ, MOD=mod), text=True)
        assert out.strip() == (mod or 'C:/Battlestation Pacifics/MOD') + '/native/test/msl/step', out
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
