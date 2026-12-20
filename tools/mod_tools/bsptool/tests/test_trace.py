"""bsptrace: reads the DX11 trace results (fake r5trace folder)."""
import os
import sys

import pytest

sys.path.insert(0, os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
import bsptool
import bsptrace as R   # noqa: E402


def put(p, text):
    os.makedirs(os.path.dirname(p), exist_ok=True)
    open(p, 'w', encoding='utf-8-sig').write(text)


def test_trace_results(tmp_path, monkeypatch):
    r5 = str(tmp_path / 'r5trace')
    monkeypatch.setattr(R, 'R5', r5)
    monkeypatch.setattr(R, 'SUITE_TXT', str(tmp_path / 'bench_suite.txt'))
    put(str(tmp_path / 'bench_suite.txt'), '# c\n20261207_1_f1 | Zuiryu battle\n')
    os.makedirs(r5)
    open(os.path.join(r5, '20261207_1_f1.bsptrace'), 'wb').write(b'x' * 10)
    put(os.path.join(r5, 'bench', '20261207_1_f1', 'report.md'),
        '# Benchmark\n- D3D9 reference: d3d9: 900 frames, avg 18.38 ms (54.4 fps)\n- DX11 host: dx11: 900 frames, avg 10.81 ms (92 fps)\n'
        '- Frames compared: 30, match 28, differ 2 (tolerance)\n')
    put(os.path.join(r5, 'bench', 'suite_20261207_2152', 'summary.csv'), '"trace","label","frames","match","differ"\n"a","A","60","60","0"\n')
    put(os.path.join(r5, 'bench', 'suite_20261207_2301', 'summary.csv'),
        '"trace","label","frames","match","differ","d3d9_ms","dx11_ms","dx11_p95","note"\n'
        '"a","A","60","60","0","30.2","18.2","19.1",""\n"b","B","60","13","47","18.2","11.9","15.2",""\n')
    put(os.path.join(r5, 'vcmp', 'x_aniso16', 'report.md'), '# V aniso=16 on x\n')
    t = R.traces()
    assert t[0]['suite'] == 'Zuiryu battle' and t[0]['bench']['match'] == 28 and t[0]['bench']['dx11_ms'] == 10.81
    s = R.latest_suite()
    assert s['name'] == 'suite_20261207_2301' and (s['passed'], s['total']) == (1, 2)
    assert R.vcmp_runs()[0]['head'] == 'V aniso=16 on x'

@pytest.fixture
def recorder(tmp_path, monkeypatch):
    monkeypatch.setattr(R, 'R5', str(tmp_path))
    monkeypatch.setattr(R, 'LOCK_PATH', str(tmp_path / 'lock'))
    monkeypatch.setattr(R, 'game_running', lambda: False)
    (tmp_path / 'sample.bsptrace').touch()
    calls = []

    def run(argv, stdout=None):
        calls.append(argv)
        if stdout:
            stdout.write(b'draw,key\r\n')
        return 0

    monkeypatch.setattr(R, '_run', run)
    return calls


@pytest.mark.parametrize('args,script,params', [
    (['bench', 'sample', '--every', '4', '--frames', '20', '--msaa', '8', '--d3d9-dll', "a'b", '--tol', '0.5'],
     R.BENCH, "-Trace '{file}' -Every 4 -Frames 20 -Msaa 8 -D3d9Dll 'a''b' -Tol 0.5"),
    (['bisect', 'sample.bsptrace', '12'], R.BENCH, "-Trace '{file}' -Bisect 12"),
    (['suite', '--every', '2', '--only', 'a b', '--suite', 's.txt'], os.path.join(R.TOOLS, 'bench_all.ps1'),
     "-Every 2 -Only 'a b' -Suite 's.txt'"),
    (['suite'], os.path.join(R.TOOLS, 'bench_all.ps1'), ''),
    (['vcmp', 'x=y', '--trace', 'sample', '--captures', '2,5', '--msaa', '4', '--frames', '8'],
     os.path.join(R.TOOLS, 'v_compare.ps1'), "-V 'x=y' -Trace '{file}' -Captures 2,5 -Msaa 4 -Frames 8"),
    (['gpu', '--msaa', '8,4,1', '--frames', '9', '--only', 'x'], os.path.join(R.TOOLS, 'gpu_bench.ps1'),
     "-Msaa 8,4,1 -Frames 9 -Only 'x'"),
    (['vgrid', '--name', 'N', '--variants', 'a=k=v', "b=k='x", '--traces', 't1,t2', '--captures', '300'],
     os.path.join(R.TOOLS, 'v_grid.ps1'), "-Name 'N' -Variants 'a=k=v','b=k=''x' -Traces 't1','t2' -Captures 300"),
])
def test_script_argv(args, script, params, tmp_path, recorder, capsys):
    path = str(tmp_path / 'sample.bsptrace').replace("'", "''")
    body = ("& '" + script.replace("'", "''") + "' " + params.format(file=path)).rstrip()
    expected = ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-Command', body]
    assert bsptool.main(['trace', *args, '--print']) == 0
    assert capsys.readouterr().out.strip() == R.subprocess.list2cmdline(expected)
    assert not recorder
    assert bsptool.main(['trace', *args]) == 0
    assert recorder == [expected]


def test_cpu_commands(tmp_path, recorder, monkeypatch, capsys):
    monkeypatch.setattr(R, 'game_running', lambda: pytest.fail('CPU command checked the GPU gate'))
    path = str(tmp_path / 'sample.bsptrace')
    output = tmp_path / 'draws.csv'
    assert bsptool.main(['trace', 'stats', path]) == 0
    assert bsptool.main(['trace', 'drawkeys', 'sample', '3', '-o', str(output), '--print']) == 0
    assert not output.exists()
    assert bsptool.main(['trace', 'drawkeys', 'sample', '3', '-o', str(output)]) == 0
    assert output.read_bytes() == b'draw,key\r\n'
    assert recorder == [[R.REPLAY, '--stats', path], [R.REPLAY, '--drawkeys', path, '3']]
    assert bsptool.main(['trace', 'stats', 'absent']) == 1
    assert str(tmp_path / 'absent.bsptrace') in capsys.readouterr().err
    monkeypatch.setattr(R, 'SUITE_TXT', str(tmp_path / 'suite.txt'))
    capsys.readouterr()
    assert bsptool.main(['trace', 'list']) == 0
    listed = capsys.readouterr().out
    assert bsptool.main(['traces']) == 0
    assert 'sample' in listed and listed == capsys.readouterr().out


def test_gate_and_legacy(tmp_path, recorder, monkeypatch, capsys):
    lock = tmp_path / 'lock'
    lock.write_text('busy')
    legacy = ['trace', '-Trace', 'x', '-Every', '60']
    assert bsptool.main(legacy) == 2
    assert capsys.readouterr().err.startswith('BLOCKED:')
    assert not recorder
    lock.write_text('  \n')
    assert bsptool.main(legacy) == 0
    expected = ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass', '-File', R.BENCH, *legacy[1:]]
    assert recorder == [expected]
    monkeypatch.setattr(R, 'game_running', lambda: True)
    assert bsptool.main(['trace', 'gpu']) == 2
    assert capsys.readouterr().err.startswith('BLOCKED:')
    assert bsptool.main([*legacy, '--force']) == 0
    assert recorder == [expected, expected]
    assert bsptool.main(['trace', 'gpu', '--force']) == 0


def test_invalid_array(recorder):
    with pytest.raises(SystemExit) as exc:
        bsptool.main(['trace', 'gpu', '--msaa', '8,no'])
    assert exc.value.code == 2
    assert not recorder


def test_extended_reports(tmp_path, monkeypatch):
    monkeypatch.setattr(R, 'R5', str(tmp_path))
    assert R.latest_gpu() is None
    put(tmp_path / 'bench/suite_1/summary.csv', 'trace,frames,differ\n20261207_161545_f19196,2,1\n'
        '20261207_161637_f22177,2,0\nx,2,1\n')
    suite = R.latest_suite()
    assert (suite['passed'], suite['total'], suite['known']) == (1, 3, 1)
    assert [row['known'] for row in suite['rows']] == ['VTF da biet', 'VTF da biet', None]
    put(tmp_path / 'bench/gpu_1/summary.csv', 'trace\nold\n')
    directory = tmp_path / 'bench/gpu_2'
    put(directory / 'summary.csv', 'trace,label,msaa,fps,frame_ms,gpu_ms,gpu_p95,pass_ms\nx,X,4,60,16,8,9,2\n')
    gpu = R.latest_gpu()
    assert gpu == {'dir': str(directory), 'name': 'gpu_2', 'rows': [
        dict(trace='x', label='X', msaa='4', fps='60', frame_ms='16', gpu_ms='8', gpu_p95='9', pass_ms='2')]}
    put(tmp_path / 'vcmp/run/report.md', '# Compare\n- off: 12 ms\n- on: 8 ms\n')
    run = R.vcmp_runs()[0]
    assert (run['off_gpu'], run['on_gpu']) == ('12 ms', '8 ms')

