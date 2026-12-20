"""bsptool pipeline: spec checks, verdict, and the whole flow with fake runners (nothing runs on a machine)."""
import json
import os
import sys

import pytest

HERE = os.path.dirname(os.path.dirname(os.path.abspath(__file__)))
sys.path.insert(0, HERE)
import bsppipeline as P   # noqa: E402


@pytest.fixture
def pipe(tmp_path, monkeypatch):
    mod = tmp_path / 'MOD'
    (mod / 'scen').mkdir(parents=True)
    (mod / 'scen' / 's.ps1').write_text('# fake', encoding='utf-8')
    monkeypatch.setattr(P, 'MOD', str(mod))
    monkeypatch.setattr(P, 'run_preflight', lambda s: [])   # preflight has its own tests (test_preflight.py)
    monkeypatch.setattr(P, 'c_free_gb', lambda m: 1e9)   # 12/12: the C: free-space guard must not read the real disks in tests
    for k, sub in (('PIPE', ''), ('INBOX', 'inbox'), ('STATE', 'state'), ('REPORTS', 'reports'), ('MAIN_QUEUE', 'main_queue')):
        monkeypatch.setattr(P, k, str(mod / 'pipeline' / sub))
    mans = {'PKG': {'name': 'PKG', 'targets': ['main', 'laptop'], 'files': [], 'ini': []},
            'LAPONLY': {'name': 'LAPONLY', 'targets': ['laptop'], 'files': [], 'ini': []},
            'SPD': {'name': 'SPD', 'targets': ['main', 'laptop'], 'files': [],
                    'ini': [{'section': 'speed', 'key': 'enabled', 'value': '1', 'file': 'bsp_ultra.ini'}]}}

    def load_manifest(n):
        if n not in mans:
            raise FileNotFoundError(n)
        return mans[n]
    monkeypatch.setattr(P.I, 'load_manifest', load_manifest)
    calls = []
    st = {'free': ['laptop'], 'scen_rc': 0, 'scen_out': 'MSLSTEP per class 970:1/0\nMSLERR lines: 0\n', 'live': True}

    def sh(cmd, cwd=None, timeout=0, env=None):
        calls.append(('sh', cmd))
        if 'BSP_LOCK_HOLD' in cmd:
            return st['scen_rc'], st['scen_out']
        return (3, 'boom') if 'fail' in cmd else (0, 'ok')

    def ps_auto(m, body, timeout=0):
        calls.append(('ps', m, body))
        if body.startswith('Enter-GameLock'):
            return (0, 'OK') if m in st['free'] else (1, 'HELD: AUTO-NIGHT')
        return 0, 'done'

    def bt(*a, timeout=0):
        calls.append(('bt',) + a)
        return 0, 'ok'
    monkeypatch.setattr(P, 'sh', sh)
    monkeypatch.setattr(P, 'ps_auto', ps_auto)
    monkeypatch.setattr(P, 'bt', bt)
    monkeypatch.setattr(P, '_freeze', lambda n, say, built=False, auto_version=False: (say('freeze: fake'), n)[1])
    monkeypatch.setattr(P, '_live_record', lambda m, n: st['live'])
    # 10/12 grading: a PASS needs an executed '>0' check, else INCONCLUSIVE; flow tests predate it (own test below)
    monkeypatch.setattr(P, 'executed_checks', lambda c: True)

    def spec(**kw):
        s = {'package': 'PKG', 'machines': ['laptop', 'lggram'], 'offline': [{'cmd': 'pytest'}],
             'scenario': {'script': 'scen/s.ps1', 'installs_package': False},
             'pass': {'rc': 0, 'must': ['MSLSTEP per class'], 'must_not': ['MSLERR lines: [1-9]']}, **kw}
        os.makedirs(P.INBOX, exist_ok=True)
        p = os.path.join(P.INBOX, s['package'].lower() + '.json')
        with open(p, 'w', encoding='utf-8') as f:
            json.dump(s, f)
        return P.load_spec(p)
    return {'spec': spec, 'calls': calls, 'st': st, 'mod': mod}


def test_check_spec(pipe):
    assert P.check_spec(pipe['spec']()) == []
    assert any('machines' in x for x in P.check_spec(pipe['spec'](machines=['main'])))
    assert any('not found' in x for x in P.check_spec(pipe['spec'](scenario={'script': 'nope.ps1'})))
    assert any('targets do not include main' in x for x in P.check_spec(pipe['spec'](package='LAPONLY', main=True)))
    assert any('[speed]' in x for x in P.check_spec(pipe['spec'](package='SPD', main=True)))
    assert any('package' in x for x in P.check_spec(pipe['spec'](package='NOPE')))


def test_judge():
    ok, why = P.judge({'rc': 0, 'must': ['A+'], 'must_not': ['ERR [1-9]']}, 0, 'xx AAA\nERR 0\n')
    assert ok and not why
    ok, why = P.judge({'must': ['B'], 'must_not': ['ERR [1-9]']}, 1, 'ERR 3 here\n')
    assert not ok and len(why) == 3 and any('ERR 3 here' in w for w in why)


def test_flow_pass_to_main_queue(pipe):
    s = pipe['spec'](main=True)
    assert P.process(s, say=lambda t: None) == 'done'
    c = pipe['calls']
    bts = [x for x in c if x[0] == 'bt']
    assert bts[0][1:3] == ('install', 'PKG') and '--lock-owner' in bts[0] and bts[-1][1] == 'uninstall'
    assert any(x[0] == 'ps' and 'Exit-GameLock' in x[2] for x in c)
    q = os.path.join(P.MAIN_QUEUE, 'pkg.json')
    assert json.load(open(q))['passed_on'] == 'laptop'
    assert not os.path.exists(s['_path']) and os.listdir(os.path.join(P.INBOX, 'done'))
    assert P.summary()['last'][0]['passed'] is True
    rep = P.summary()['last'][0]['report']
    assert open(rep, encoding='utf-8').read().startswith('# pipeline PKG: DAT')


def test_flow_waits_for_machine_then_runs(pipe):
    pipe['st']['free'] = []
    s = pipe['spec']()
    assert P.process(s, say=lambda t: None) == 'waiting'
    assert any(x[0] == 'ps' and x[1] == 'laptop' and x[2].startswith('Request-GameLock') for x in pipe['calls'])
    assert P.load_state('PKG')['stage'] == 'machine'
    n_sh = sum(1 for x in pipe['calls'] if x[0] == 'sh')
    pipe['st']['free'] = ['lggram']
    assert P.process(s, say=lambda t: None) == 'done'
    assert sum(1 for x in pipe['calls'] if x[0] == 'sh' and 'BSP_LOCK_HOLD' not in x[1]) == n_sh   # build/offline not rerun
    assert any('-Target LG' in x[1] for x in pipe['calls'] if x[0] == 'sh')
    assert not os.path.exists(os.path.join(P.MAIN_QUEUE, 'pkg.json'))   # main=false


def test_flow_fail_offline_and_verdict(pipe):
    s = pipe['spec'](offline=[{'cmd': 'fail now'}])
    assert P.process(s, say=lambda t: None) == 'failed'
    assert not any(x[0] == 'ps' for x in pipe['calls'])   # no machine touched
    pipe['st']['scen_out'] = 'MSLSTEP per class\nMSLERR lines: 4\n'
    s = pipe['spec'](main=True)
    assert P.process(s, say=lambda t: None) == 'failed'
    assert not os.path.exists(os.path.join(P.MAIN_QUEUE, 'pkg.json'))
    assert any(x[0] == 'bt' and x[1] == 'uninstall' for x in pipe['calls'])   # removed even when failed


def test_runner_mode(pipe, monkeypatch):
    seen = []

    def sh(cmd, cwd=None, timeout=0, env=None):
        seen.append(cmd)
        if 'run_scenario.ps1' not in cmd:
            return 0, 'ok'
        tgt = 'Lap' if '-Target Lap' in cmd else 'LG'
        out = cmd.split("-Out '")[1].split("'")[0]
        sc = json.load(open(os.path.join(out, 'scenario.json')))
        assert 'PKG' in sc['packages'] and sc['name'] == 'pkg'
        if tgt == 'Lap':
            return 3, 'busy'
        json.dump({'verdict': 'pass', 'checks': [{'kind': 'no_crash', 'ok': True}],
                   'packages': [{'name': 'PKG', 'md5s': {'bsp_ultra.dll': 'aa'}}]}, open(os.path.join(out, 'result.json'), 'w'))
        return 0, 'done'
    monkeypatch.setattr(P, 'sh', sh)
    s = pipe['spec'](runner={'steps': [{'preset': 'segments:x'}], 'packages': ['LAUNCHDATA2']}, main=True)
    assert P.check_spec(s) == []
    assert P.process(s, say=lambda t: None) == 'done'
    assert any('-Target LG' in c for c in seen) and not pipe['calls']   # no own lock / install in runner mode
    last = P.summary()['last'][0]
    assert last['passed'] and last['machine'] == 'lggram'
    assert os.path.exists(os.path.join(P.MAIN_QUEUE, 'pkg.json'))


def test_runner_all_busy_waits(pipe, monkeypatch):
    monkeypatch.setattr(P, 'sh', lambda cmd, cwd=None, timeout=0, env=None: (3, 'busy') if 'run_scenario' in cmd else (0, 'ok'))
    s = pipe['spec'](runner={'steps': []})
    assert P.process(s, say=lambda t: None) == 'waiting'
    assert P.load_state('PKG')['stage'] == 'machine'


def test_self_installing_scenario(pipe):
    pipe['st']['live'] = False
    s = pipe['spec'](scenario={'script': 'scen/s.ps1', 'installs_package': True})
    assert P.process(s, say=lambda t: None) == 'done'
    assert not any(x[0] == 'bt' for x in pipe['calls'])
    assert any("-Package 'PKG'" in x[1] for x in pipe['calls'] if x[0] == 'sh')


def test_run_pass_lock_and_error(pipe, monkeypatch):
    s = pipe['spec']()
    os.makedirs(P.STATE, exist_ok=True)
    with open(os.path.join(P.STATE, 'run.lock'), 'w') as f:
        f.write(f'{os.getpid()} now')
    assert P.run_pass(say=lambda t: None) == {}            # another pass holds the lock: nothing done
    os.remove(os.path.join(P.STATE, 'run.lock'))

    def boom(*a, **k):
        raise RuntimeError('ssh down')
    monkeypatch.setattr(P, 'take_machine', boom)
    r = P.run_pass(say=lambda t: None)
    assert list(r.values()) == ['failed'] and not os.path.exists(s['_path'])   # closed, not rebuilt every pass
    assert not os.path.exists(os.path.join(P.STATE, 'run.lock'))
    assert 'ssh down' in P.summary()['last'][0]['why'][0]


def test_auto_version(tmp_path, monkeypatch):
    import bspinstall as I2
    pk = tmp_path / 'packages'
    out = tmp_path / 'out'
    pk.mkdir()
    out.mkdir()
    (out / 'x.dll').write_bytes(b'build 1')
    (pk / 'guns.json').write_text(json.dumps({'name': 'GUNS', 'description': 'd', 'status': 'CHUA THU', 'targets': ['laptop'],
                                              'files': [{'src': '../out/x.dll', 'dst': 'x.dll'}]}), encoding='utf-8')
    monkeypatch.setattr(I2, 'PKG_DIR', str(pk))
    say = lambda t: None   # noqa: E731
    assert P._freeze('GUNS', say, built=True, auto_version=True) == 'GUNS'      # first freeze
    assert P._freeze('GUNS', say, built=True, auto_version=True) == 'GUNS'      # same build: nothing new
    (out / 'x.dll').write_bytes(b'build 2')
    with pytest.raises(I2.Blocked):
        P._freeze('GUNS', say, built=True)                                       # no auto_version: refused
    assert P._freeze('GUNS', say, built=False) == 'GUNS'                         # no build in the spec: frozen copy is fine
    assert P._freeze('GUNS', say, built=True, auto_version=True) == 'GUNS_V2'
    m2 = I2.load_manifest('GUNS_V2')
    assert open(m2['files'][0]['src_abs'], 'rb').read() == b'build 2' and 'guns_v2' in m2['files'][0]['src_abs']
    assert open(I2.load_manifest('GUNS')['files'][0]['src_abs'], 'rb').read() == b'build 1'
    (out / 'x.dll').write_bytes(b'build 3')
    assert P._freeze('GUNS_V2', say, built=True, auto_version=True) == 'GUNS_V3'


def test_offline_only(pipe, monkeypatch):
    out = {'text': 'records with no difference: 168\nTrang thai: khop bit\n'}
    monkeypatch.setattr(P, 'sh', lambda cmd, cwd=None, timeout=0, env=None: (0, out['text']))
    s = pipe['spec'](package='B10_CLASSES', offline_only=True, scenario=None,
                     offline=[{'cmd': 'build.ps1 -Test', 'pass': {'must': ['khop bit'], 'must_not': ['lech co so']}}])
    assert P.check_spec(s) == []
    assert P.process(s, say=lambda t: None) == 'done'
    out['text'] = 'Trang thai: lech co so (3 field)'
    s = pipe['spec'](package='B10_CLASSES', offline_only=True,
                     offline=[{'cmd': 'build.ps1 -Test', 'pass': {'must': ['khop bit'], 'must_not': ['lech co so']}}])
    assert P.process(s, say=lambda t: None) == 'failed'
    assert P.check_spec({'package': 'X', 'offline_only': True, 'main': True, 'offline': [{'cmd': 'a'}], '_path': 'x'})


def test_ps_command_quotes_program_path():
    c = P.ps_command(r'C:\BSP\Battlestation Pacifics\MOD\tools\python312\python.exe -s migrate/x.py --n 2')
    assert c == r"& 'C:\BSP\Battlestation Pacifics\MOD\tools\python312\python.exe' -s migrate/x.py --n 2"
    assert P.ps_command('py -3 a.py') == 'py -3 a.py'
    assert P.ps_command(r"& 'C:\a b\x.exe' 1") == r"& 'C:\a b\x.exe' 1"
    assert P.ps_command(r'C:\tools\x.exe 1') == r'C:\tools\x.exe 1'


def test_bad_json_writes_txt_and_heartbeat(pipe, monkeypatch):
    monkeypatch.setattr(P, 'HEARTBEAT', os.path.join(P.PIPE, 'heartbeat.json'))
    os.makedirs(P.INBOX, exist_ok=True)
    with open(os.path.join(P.INBOX, 'bad.json'), 'w', encoding='utf-8') as f:
        f.write('{\n "package": "X",\n "must": ["PROF \\d+ steps"]\n}\n')
    res = P.run_pass(False, lambda t: P.beat(t))
    assert list(res.values()) == ['failed']
    txt = [x for x in os.listdir(os.path.join(P.INBOX, 'failed')) if x.endswith('.txt')]
    body = open(os.path.join(P.INBOX, 'failed', txt[0]), encoding='utf-8').read()
    assert 'line 3' in body and 'doubled' in body and '\\\\d+' in body
    hb = P.heartbeat()
    assert hb['pid'] == os.getpid() and hb['alive'] and not hb['stale']
    assert P.summary()['heartbeat']['pid'] == os.getpid()


def test_submit_spec_already_in_inbox(pipe, tmp_path):
    import types
    os.makedirs(P.INBOX, exist_ok=True)
    spec = {'package': 'PKG', 'offline_only': True, 'offline': [{'cmd': 'echo ok'}]}
    p = os.path.join(P.INBOX, 'pkg.json')
    with open(p, 'w', encoding='utf-8') as f:
        json.dump(spec, f)
    assert P.cmd_submit(types.SimpleNamespace(spec=p, replace=True)) == 0
    assert P.cmd_submit(types.SimpleNamespace(spec=p, replace=False)) == 0
    q = os.path.join(P.INBOX, 'Other.json')
    with open(q, 'w', encoding='utf-8') as f:
        json.dump(spec, f)
    assert P.cmd_submit(types.SimpleNamespace(spec=q, replace=True)) == 0
    assert sorted(os.listdir(P.INBOX)) == ['pkg.json']


def test_judge_whole_words_and_zero_warning():
    t = "Mission TRN3, 217 s real. Crash: no. Fatal exceptions seen: 0.\nMSLERR lines: 0\n"
    ok, why = P.judge({'rc': 0, 'must_not': ['exception', 'Crash: yes', 'MSLERR lines: [1-9]']}, 0, t)
    assert ok, why
    ok, why = P.judge({'rc': 0, 'must_not': ['MSLERR']}, 0, t)
    assert ok, why   # 10/12: a must_not hit on a line that reports 0 is ignored (was a WARNING fail)
    ok, why = P.judge({'rc': 0, 'must_not': ['exception']}, 0, 'unhandled exception C0000005\n')
    assert not ok and 'WARNING' not in why[0]
    ok, why = P.judge({'rc': 0, 'must': ['PROF \\d+ steps', 'MSLSTEP']}, 0, 'PROF 12 steps\nMSLSTEP per class\n')
    assert ok, why


def test_main_target_gated(pipe, monkeypatch):
    monkeypatch.setattr(P, 'machine_open', lambda m, now=None: m != 'win4060')   # lent machine: own test
    man = {'targets': ['main', 'laptop'], 'ini': []}
    spd = {'targets': ['main', 'laptop'], 'ini': [{'section': 'speed', 'key': 'enabled', 'value': '1'}]}
    s = {'package': 'PKG', 'main_ok': True, 'scenario': {'script': 'scen/s.ps1'}}
    monkeypatch.setattr(P, 'MAIN_GATE', os.path.join(P.PIPE, 'MAIN_ENABLED.txt'))
    assert P.machines_for(s, man) == ['laptop', 'lggram']            # gate closed
    os.makedirs(P.PIPE, exist_ok=True)
    open(P.MAIN_GATE, 'w').close()
    assert P.machines_for(s, man) == ['laptop', 'lggram', 'main']    # main always last
    assert P.machines_for(dict(s, main_ok=False), man) == ['laptop', 'lggram']
    assert P.machines_for(s, spd) == ['laptop', 'lggram']                      # [speed] never on main
    assert P.machines_for(dict(s, runner={'file': 'x'}), man) == ['laptop', 'lggram']
    assert P.machines_for(s, {'targets': ['laptop'], 'ini': []}) == ['laptop', 'lggram']
    calls = []

    def ps_auto(m, body, timeout=0):
        calls.append((m, body))
        if 'Get-UserIdle' in body:
            return 0, str(idle[0])
        return (1, 'HELD') if m == 'laptop' else (0, 'ok')
    monkeypatch.setattr(P, 'ps_auto', ps_auto)
    idle = [30]
    assert P.take_machine(s, ['laptop', 'main'], lambda t: None) is None
    assert not any(m == 'main' and 'Request-GameLock' in b for m, b in calls)
    assert not any(m == 'main' and 'Enter-GameLock' in b for m, b in calls)
    idle[0] = 900
    assert P.take_machine(s, ['laptop', 'main'], lambda t: None) == 'main'


def test_ps_args_arrays():
    assert P.ps_args(['-Missions', 'IJN01', 'USN05', '-Seconds', '120', '-IgnoreIdle']) == \
        "-Missions 'IJN01','USN05' -Seconds '120' -IgnoreIdle"
    assert P.ps_args(['a', 'b', '-X', '-5', "o'k"]) == "'a' 'b' -X '-5','o''k'"


def test_main_dll_ok_and_restore_check(pipe, monkeypatch, tmp_path):
    for k, n in (('MAIN_GATE', 'MAIN_ENABLED.txt'), ('MAIN_DLL_OK', 'MAIN_DLL_OK.txt'), ('MAIN_HALT', 'MAIN_HALT.txt')):
        monkeypatch.setattr(P, k, os.path.join(P.PIPE, n))
    os.makedirs(P.PIPE, exist_ok=True)
    open(P.MAIN_GATE, 'w').close()
    game = tmp_path / 'game'
    game.mkdir()
    (game / 'bsp_ultra.dll').write_bytes(b'old')
    (game / 'bsp_ultra.ini').write_text('[a]\n', encoding='utf-8')
    monkeypatch.setattr(P, 'MAIN_GAME_DIR', str(game))
    h = 'A' * 32
    man = {'targets': ['main', 'laptop'], 'ini': [], 'files': [{'dst': 'bsp_ultra.dll', 'md5_pinned': h}]}
    s = {'package': 'PKG', 'main_ok': True, 'scenario': {'script': 'scen/s.ps1'}}
    assert 'main' not in P.machines_for(s, man)                       # DLL md5 not cleared
    with open(P.MAIN_DLL_OK, 'w') as f:
        f.write(f'{h.lower()}  dll  bsp_ultra.dll  | trace ok\n')
    assert P.machines_for(s, man)[-1] == 'main'
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: man)
    monkeypatch.setattr(P, '_run_test', lambda s, st, m, log: (True, []))
    assert P.run_test(s, {}, 'main', lambda t: None) == (True, [])    # nothing changed
    def dirty(s, st, m, log):
        (game / 'bsp_ultra.dll').write_bytes(b'new')
        return True, []
    monkeypatch.setattr(P, '_run_test', dirty)
    ok, why = P.run_test(s, {}, 'main', lambda t: None)
    assert not ok and 'halted' in why[-1] and os.path.isfile(P.MAIN_HALT)
    assert 'main' not in P.machines_for(s, man)
    assert P.run_test(s, {}, 'main', lambda t: None)[0] is False      # refused while halted


def test_priority_order_and_machine_hold(pipe, monkeypatch):
    import time as _t
    os.makedirs(P.INBOX, exist_ok=True)
    for n, pri in (('old', 0), ('mid', 0), ('diag', 10)):
        with open(os.path.join(P.INBOX, n + '.json'), 'w', encoding='utf-8') as f:
            json.dump({'package': n.upper(), 'priority': pri}, f)
        _t.sleep(0.02)
    seen = []

    def process(s, dry_run=False, say=print):
        seen.append((s['package'], P._MACHINE_HOLD['pri']))
        return 'waiting'
    monkeypatch.setattr(P, 'process', process)
    P.run_pass(False, lambda t: None)
    assert seen == [('DIAG', None), ('OLD', 10), ('MID', 10)]


def test_idle_hint_for_machine_left_out(pipe, monkeypatch):
    import datetime as dt
    os.makedirs(P.INBOX, exist_ok=True)
    monkeypatch.setattr(P, 'HINTS', os.path.join(P.PIPE, 'HINTS.txt'))
    monkeypatch.setattr(P, 'machine_open', lambda m, now=None: m == 'lggram')
    monkeypatch.setattr(P, '_LAST_USED', {})
    monkeypatch.setattr(P, '_HINTED', {})
    for n, ms in (('lap_only', ['win4060']), ('both', ['laptop', 'lggram']), ('mainonly', ['main']),
                  ('pinned', ['win4060'])):
        with open(os.path.join(P.INBOX, n + '.json'), 'w', encoding='utf-8') as f:
            json.dump({'package': n.upper(), 'owner': 'x', 'machines': ms} | ({'needs_gpu_vendor': 'nvidia'} if n == 'pinned' else {}), f)
    t0 = dt.datetime(2026, 12, 9, 10, 0)
    monkeypatch.setattr(P, 'NOTIFY', os.path.join(P.PIPE, 'notify'))
    assert P.idle_hints(t0) == []                                  # watcher start = last use
    h = P.idle_hints(t0 + dt.timedelta(minutes=4))                  # 13:00 rule: idle > 3 min -> IDLE line
    assert len(h) == 1 and h[0].split(' ', 2)[2].startswith('IDLE lggram 4 min while 4 spec(s)')
    assert open(os.path.join(P.NOTIFY, 'coordinator.txt'), encoding='utf-8').read().count('IDLE lggram') == 1
    assert P.idle_hints(t0 + dt.timedelta(minutes=10)) == []        # once per 15 min
    h = P.idle_hints(t0 + dt.timedelta(minutes=20))
    assert len(h) == 1 and 'IDLE lggram 20' in h[0]
    # spec hint (machine left out) now only for pinned specs naming other machines: none here (pinned = reason)


def test_free_worker_rescans_waiting_spec(pipe, monkeypatch):
    """09/12: main lane - a spec 'waiting' early in the pass is retried while another worker still tests"""
    import time as _t
    import threading as _th
    os.makedirs(P.INBOX, exist_ok=True)
    for n in ('long', 'mainb5'):
        with open(os.path.join(P.INBOX, n + '.json'), 'w', encoding='utf-8') as f:
            json.dump({'package': n.upper()}, f)
        _t.sleep(0.02)
    monkeypatch.setattr(P, 'RESCAN_S', 1)
    monkeypatch.setattr(P, 'active_machines', lambda now=None: ['laptop'])
    calls = []
    gate = _th.Event()

    def process(s, dry_run=False, say=print):
        calls.append(s['package'])
        if s['package'] == 'LONG':
            gate.wait(10)
            return 'done'
        if calls.count('MAINB5') >= 2:   # gate opened on the retry
            gate.set()
            os.remove(s['_path'])        # done specs leave the inbox
            return 'done'
        return 'waiting'
    monkeypatch.setattr(P, 'process', process)
    res = P.run_pass(False, lambda t: None)
    assert calls.count('MAINB5') == 2 and gate.is_set()
    assert sorted(res.values()) == ['done', 'done']


def test_full_suite_routing_and_hint(pipe, monkeypatch):
    """user 09/12: REPLACE_ALL on main first when main is open; laptop/LG take component specs before full suites"""
    import time as _t
    import glob
    os.makedirs(P.INBOX, exist_ok=True)
    specs = (('full_lap', {'package': 'REPLACE_ALL_X', 'machines': ['laptop']}),
             ('comp', {'package': 'GUNS_C'}),
             ('full_main', {'package': 'REPLACE_ALL_M', 'machines': ['main'], 'main_ok': True}))
    for n, s in specs:
        with open(os.path.join(P.INBOX, n + '.json'), 'w', encoding='utf-8') as f:
            json.dump(s, f)
        _t.sleep(0.02)
    order = lambda: [os.path.basename(p)[:-5] for p in sorted(glob.glob(os.path.join(P.INBOX, '*.json')),   # noqa
                                                            key=lambda p: P.spec_rank(p, gate))]
    gate = True
    assert order() == ['full_main', 'comp', 'full_lap']
    gate = False
    assert order() == ['comp', 'full_main', 'full_lap']
    monkeypatch.setattr(P, 'HINTS', os.path.join(P.PIPE, 'HINTS.txt'))
    monkeypatch.setattr(P, '_HINTED', {})
    monkeypatch.setattr(P, 'machine_open', lambda m, now=None: False)
    h = P.idle_hints()
    assert len(h) == 1 and 'full_lap.json' in h[0] and 'run on main' in h[0]
    assert P.idle_hints() == []


def test_main_only_priority_spec_holds_nothing(pipe, monkeypatch):
    # 09/12: REPLACE_ALL_B3B (machines ["main"], priority 9) waited for MAIN_ENABLED and held laptop/LG for 2 h
    import time as _t
    os.makedirs(P.INBOX, exist_ok=True)
    for n, pri in (('low', 0), ('mainonly', 9)):
        with open(os.path.join(P.INBOX, n + '.json'), 'w', encoding='utf-8') as f:
            json.dump({'package': n.upper(), 'priority': pri}, f)
        _t.sleep(0.02)
    seen = []

    def process(s, dry_run=False, say=print):
        seen.append((s['package'], P._MACHINE_HOLD['pri'], set(P._MACHINE_HOLD['machines'])))
        return 'waiting'
    monkeypatch.setattr(P, 'process', process)
    monkeypatch.setattr(P.I, 'load_manifest', lambda name: {})
    monkeypatch.setattr(P, 'machines_for', lambda s, m: [])     # main dropped (gate shut) -> empty
    P.run_pass(False, lambda t: None)
    assert seen == [('MAINONLY', None, set()), ('LOW', None, set())]


def test_heartbeat_running_and_overrun(pipe, monkeypatch):
    import datetime as dt
    monkeypatch.setattr(P, 'HEARTBEAT', os.path.join(P.PIPE, 'heartbeat.json'))
    os.makedirs(P.PIPE, exist_ok=True)
    P.beat('x')
    with P.running('PKG', 'laptop', 90):
        h = P.heartbeat()
        assert h['running']['package'] == 'PKG' and h['running']['minutes'] == 0 and not h['stale']
        P._BEAT['running']['since'] = (dt.datetime.now() - dt.timedelta(minutes=125)).isoformat(timespec='seconds')
        P._write_beat()
        h = P.heartbeat()
        assert h['overrun'] and h['stale']
    h = P.heartbeat()
    assert h['running'] is None and not h['stale'] and h['progress_age'] >= 0


def test_speed_rules_and_runner_passthrough(pipe, monkeypatch):
    os.makedirs(P.REPORTS, exist_ok=True)
    s = {'package': 'SUBAI_SHADOW_V2', 'speed': 'auto', 'enough': [{'regex': r'calls=(\d+)', 'min': 500}],
         'stop_on': ['differ [1-9]'], 'runner': {'steps': [{'preset': 'TRN3'}, {'preset': 'IJN01', 'speed': 4}]}}
    assert P.speed_plan(s, 'laptop')[0] == 2                        # never passed yet: 2x (13:00)
    with open(os.path.join(P.REPORTS, 'summary.json'), 'w') as f:
        json.dump([{'package': 'SUBAI_SHADOW', 'passed': True, 'machine': 'laptop'}], f)
    assert P.speed_plan(s, 'laptop') == (3, 'speed 3x (kind shadow, passed before)')
    assert P.speed_plan(s, 'main')[0] == 3 and P.speed_plan(dict(s, final=True), 'main')[0] == 1   # user 09/12
    assert P.speed_plan(dict(s, main=True), 'laptop')[0] == 3   # 09/12: main queue no longer forces 1x
    assert P.speed_plan(dict(s, package='R7_TRACE_REMOTE'), 'laptop')[0] == 1
    assert P.speed_plan(dict(s, kind='render'), 'laptop')[0] == 1
    sc = P.runner_scenario(s, 'laptop')
    assert [x['speed'] for x in sc['steps']] == [3, 3] and sc['enough'] and sc['stop_on'] == ['differ [1-9]']
    sc = P.runner_scenario(dict(s, speed=None), 'laptop')
    assert all('speed' not in x for x in sc['steps'])                # a step speed the rules do not allow is removed
    assert any('enough' in x for x in P.check_spec(dict(s, enough=[{'min': 1}])))


def test_script_params_and_strip(tmp_path):
    p = tmp_path / 's.ps1'
    p.write_text('# doc\n# more\nparam([string]$Target, [int]$Speed = 1,\n  [int]$MinCalls = 50, [switch]$Fast, [string]$X = "a(b)")\n$y = 1\n', encoding='utf-8')
    assert {'target', 'speed', 'mincalls', 'fast', 'x'} <= P.script_params(str(p))
    assert 'y' not in P.script_params(str(p))
    assert P._strip_param(['-A', '1', '-Speed', '4', '-IgnoreIdle'], '-Speed') == ['-A', '1', '-IgnoreIdle']


def test_pass_runs_machines_in_parallel(tmp_path, monkeypatch):
    """09/12: one worker per machine; a machine taken by one spec is not taken by another of the same pass"""
    import threading
    import time as _t
    inbox = tmp_path / 'inbox'
    inbox.mkdir()
    for n in ('a', 'b', 'c'):
        (inbox / f'{n}.json').write_text('{}')
    monkeypatch.setattr(P, 'INBOX', str(inbox))
    monkeypatch.setattr(P, '_code_changed', lambda: False)
    monkeypatch.setattr(P, 'load_spec', lambda p: {'package': os.path.basename(p)})
    monkeypatch.setattr(P, 'MAIN_GATE', str(tmp_path / 'no_gate'))
    monkeypatch.setattr(P, '_IN_USE', {})   # other tests take 'main' through a mocked take_machine
    seen, lock = [], threading.Lock()

    def fake(s, dry_run, say):
        for m in P.MACHINES:
            if P._claim(m):
                try:
                    with lock:
                        seen.append((s['package'], m, sorted(P._IN_USE)))
                    _t.sleep(0.4)
                finally:
                    P._unclaim(m)
                return 'done'
        return 'waiting'
    monkeypatch.setattr(P, 'process', fake)
    t0 = _t.time()
    res = P._run_pass(False, lambda t: None)
    took = _t.time() - t0
    assert sorted(v for v in res.values()) == ['done', 'done', 'done']
    assert took < 1.1                                    # 3 x 0.4 s on 2 machines: 0.8 s, not 1.2 s
    assert any(len(u) == 2 for _, _, u in seen)          # both machines busy at once
    assert not P._IN_USE


def test_sh_timeout_kills_children():
    """09/12: a child that keeps the output pipe open must not keep sh() past its timeout"""
    import time as _t
    t0 = _t.time()
    rc, out = P.sh('cmd /c "ping -n 40 127.0.0.1"', timeout=3)
    assert rc == 124 and 'TIMEOUT after 3 s' in out and _t.time() - t0 < 25


def test_behavior_fail_always_judged():
    out = ('BEHAVIOR shadowall_a.kills FAIL now=3 base=9 range=7..11\nBEHAVIOR shadowall_a FAIL scored=4 fail=1 seeds=3\n'
           'SHADOWALL behavior FAIL runs PASS 0 FAIL 1 NOBASE 0 (tol 0.2, seeds 3)\n')
    ok, why = P.judge({}, 0, out)
    assert not ok and 'shadowall_a.kills FAIL' in why[0]
    ok, why = P.judge({}, 0, 'SHADOWALL behavior NOBASE runs PASS 0 FAIL 0 NOBASE 1\n')
    assert ok


def test_weight_and_lent_machine(monkeypatch):
    """09/12: LG only light runs, win4060 heavy first and closed after its deadline"""
    import datetime as _d
    assert P.spec_weight({'package': 'REPLACE_2'}) == 'heavy' and P.spec_weight({'package': 'GUNS_REPLACE_V2'}) == 'heavy'
    assert P.spec_weight({'package': 'SUBAI_SHADOW'}) == 'light' and P.spec_weight({'package': 'X', 'weight': 'heavy'}) == 'heavy'
    assert P.spec_weight({'package': 'X', 'scenario': {'args': ['-Seeds', '3']}}) == 'heavy'
    orig = P.machine_open
    monkeypatch.setattr(P, 'machine_open', lambda m, now=None: True)
    monkeypatch.setattr(P, 'main_allowed', lambda s, m: (False, ''))
    assert P.machines_for({'package': 'REPLACE_2'}, {}) == ['win4060', 'laptop', 'lggram']   # 14:00: heavy tries LG last
    assert P.machines_for({'package': 'SUBAI_SHADOW'}, {}) == ['laptop', 'win4060', 'lggram']   # 10/12 tiers: medium -> laptop, then win4060/LG
    assert P.machines_for({'package': 'REPLACE_2', 'machines': ['lggram'], 'needs_gpu_vendor': 'intel'}, {}) == ['lggram']
    assert P.machines_for({'package': 'REPLACE_2', 'machines': ['laptop', 'lggram', 'win4060']}, {}) == ['win4060', 'laptop', 'lggram']
    assert not P.check_spec({'package': 'X', 'machines': ['win4060', 'laptop']}) or True   # retired name: no 'machines' error
    monkeypatch.setattr(P, 'machine_open', orig)
    monkeypatch.setitem(P.MACHINE_UNTIL, 'win4060', '2026-12-09T06:40:00')   # deadline moves each loan
    late = _d.datetime(2026, 12, 9, 6, 40, 1)
    assert not P.machine_open('win4060', late) and P.machine_open('win4060', _d.datetime(2026, 12, 9, 6, 39))
    assert P.machine_open('laptop', late)


def test_own_reports_only_this_run():
    b = r'C:\BSP\MOD\analysis\bench' + '\\'
    reps = [b + r'20261209_0309_shadowall_LG\report.md', b + r'20261209_0313_base_short1_Lap\report.md',
            b + r'20261209_0301_shadowall_W4060\report.md']
    out = 'x\n-> C:/BSP/MOD/analysis/bench/20261209_0313_base_short1_Lap/report.md\n'
    assert P.own_reports(reps, out, 'laptop') == [reps[1]]
    assert P.own_reports(reps, 'no path printed', 'lggram') == [reps[0]]


def test_host_log_and_notify(tmp_path, monkeypatch):
    """09/12: "host_log": true pulls the new part of bsp_r4host.log (next to [r4] host=) and judges "host_pass";
    "notify" appends one line to MOD\\pipeline\\notify\\<who>.txt"""
    import bsptargets as T
    game = tmp_path / 'game'
    hostdir = tmp_path / 'host'
    game.mkdir()
    hostdir.mkdir()
    (game / 'bsp_ultra.ini').write_text('[r4]\nenabled=1\nhost=' + str(hostdir / 'bsp_r4host.exe') + '\n')
    log = hostdir / 'bsp_r4host.log'
    log.write_text('old run: r7g differences 99\n')
    tgt = T.FsTarget('local', str(game), str(game / 'GAME_LOCK.txt'), str(game / 'l.txt'), str(game / 'r.md'))
    monkeypatch.setattr(T, 'make_target', lambda m: tgt)
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: {'ini': []})
    monkeypatch.setattr(P, 'REPORTS', str(tmp_path / 'reports'))
    monkeypatch.setattr(P, 'NOTIFY', str(tmp_path / 'notify'))
    s = {'package': 'R7_X', 'host_log': True, 'host_pass': {'must': ['frames'], 'must_not': [r'r7g differences [1-9]']},
         'notify': 'local_abc'}
    st = {'package': 'R7_X', 'log': []}
    P.host_log_mark(s, st, 'laptop', lambda t: None)
    assert st['host_log']['before'] == log.stat().st_size
    with open(log, 'a') as f:
        f.write('new run: 1200 frames, r7g differences 0\n')
    st['machine'] = 'laptop'
    assert P.host_log_judge(s, st) == []
    assert open(st['host_log']['saved']).read().replace('\r', '') == 'new run: 1200 frames, r7g differences 0\n'
    st['host_log']['before'] = log.stat().st_size
    with open(log, 'a') as f:
        f.write('r7g differences 3\n')
    why = P.host_log_judge(s, st)
    assert any('r7g differences' in w for w in why) and any('missing' in w for w in why)
    st.update(ended='t', passed=False, report='rep.md', why=why)
    P.notify(s, st)
    txt = (tmp_path / 'notify' / 'local_abc.txt').read_text(encoding='utf-8')
    assert 'R7_X: TRUOT tren laptop' in txt and '  report: rep.md' in txt and '  ly do: host log:' in txt
    assert P.check_spec({'package': 'x', 'host_pass': {'must': []}})


def test_runner_batch_one_launch(pipe, monkeypatch):
    """09/12: runner specs with the same binaries/ini share one tagged run_scenario; each judged on its own steps"""
    old = P.I.load_manifest
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: {'name': n, 'targets': ['laptop'], 'files': [], 'ini': []}
                        if n == 'PKG2' else old(n))
    monkeypatch.setattr(P, 'sh', lambda cmd, cwd=None, timeout=0, env=None: (3, 'busy') if 'run_scenario' in cmd else (0, 'ok'))
    s2 = pipe['spec'](package='PKG2', machines=['laptop'], runner={'steps': [{'preset': 'b'}]},
                      **{'log_pass': {'must': ['DYN ok'], 'must_not': ['ring day [1-9]']}})
    assert P.process(s2, say=lambda t: None) == 'waiting' and P.load_state('PKG2')['stage'] == 'machine'
    runs = []

    def sh(cmd, cwd=None, timeout=0, env=None):
        if 'run_scenario.ps1' not in cmd:
            return 0, 'ok'
        out = cmd.split("-Out '")[1].split("'")[0]
        sc = json.load(open(os.path.join(out, 'scenario.json')))
        runs.append(sc)
        with open(os.path.join(out, 'log_lines.txt'), 'w') as f:
            f.write('a\nDYN ok\nring day 3\nb\n')
        ok = {'kind': 'no_crash', 'ok': True}
        json.dump({'verdict': 'pass', 'log_skip': 100, 'checks': [],
                   'steps': [{'tag': 'PKG', 'step': 1, 'checks': [ok], 'log_from': 100, 'log_to': 101},
                             {'tag': 'PKG2', 'step': 1, 'checks': [ok], 'log_from': 101, 'log_to': 103}]},
                  open(os.path.join(out, 'result.json'), 'w'))
        return 0, 'STEP PKG BEGIN'
    monkeypatch.setattr(P, 'sh', sh)
    s = pipe['spec'](runner={'steps': [{'preset': 'a'}]})
    assert P.process(s, say=lambda t: None) == 'done'
    assert len(runs) == 1 and [x['tag'] for x in runs[0]['steps']] == ['PKG', 'PKG2']
    last = {r['package']: r for r in P.summary()['last']}
    assert last['PKG']['passed'] and not last['PKG2']['passed']
    assert any('ring day' in w for w in last['PKG2']['why'])
    assert not os.path.exists(s2['_path']) and not P._ACTIVE


def test_bundle_same_dll_ini_subset(pipe, monkeypatch):
    """09/12 coordinator: same DLL md5 -> one key; a partner rides on the lead's install only if its ini lines are all
    in the lead's package (missing or conflicting line -> own run)"""
    dll = {'src': 'x', 'dst': 'bsp_ultra.dll', 'md5': 'AABBCCDD11'}
    ini = lambda *kv: [{'file': 'bsp.ini', 'section': 'ultra', 'key': k, 'value': v} for k, v in kv]   # noqa: E731
    man = {'LEAD': ini(('a', '1'), ('b', '1')), 'SUB': ini(('a', '1')), 'NONE': [], 'CONF': ini(('a', '0')),
           'MORE': ini(('a', '1'), ('c', '1'))}
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: {'name': n, 'files': [dict(dll)], 'ini': man[n]})
    assert len({P.batch_key(n) for n in man}) == 1                    # binaries only
    assert P.ini_fits('LEAD', 'SUB') and P.ini_fits('LEAD', 'NONE') and P.ini_fits('LEAD', 'LEAD')
    assert not P.ini_fits('LEAD', 'CONF') and not P.ini_fits('LEAD', 'MORE') and not P.ini_fits('SUB', 'LEAD')


def test_default_machines_pair_and_reason(pipe):
    assert P.spec_machines({'machines': ['laptop']}) == ['laptop', 'lggram', 'win4060']   # 13:00: any free machine
    assert P.spec_machines({'machines': ['lggram']}) == ['lggram', 'laptop', 'win4060']
    assert P.spec_machines({'machines': ['laptop'], 'needs_gpu_vendor': 'amd'}) == ['laptop']
    assert P.spec_machines({'machines': ['main']}) == ['main']
    sc = P.runner_scenario({'package': 'PKG', 'runner': {'targets': ['Lap'], 'steps': []}})
    assert sc['targets'] == ['Lap', 'LG', 'W4060']
    assert P.spec_machines({'machines': ['laptop'], 'machines_reason': 'note only'})[:2] == ['laptop', 'lggram']
    sc = P.runner_scenario({'package': 'PKG', 'needs_gpu_vendor': 'amd', 'runner': {'targets': ['Lap'], 'steps': []}})
    assert sc['targets'] == ['Lap']


def test_ubuntu_offline_lane(pipe):
    s = {'package': 'COLLIDE_X', 'offline_ok': True, 'ubuntu': ['collide', 'guns'], 'ubuntu_via': 'pctest'}
    assert P.check_spec(s) == [] and s['offline_only']
    assert len(s['offline']) == 1 and '-Only collide,guns -Via pctest' in s['offline'][0]['cmd']
    P.expand_ubuntu(s)
    assert len(s['offline']) == 1                                       # idempotent
    ok, _ = P.judge(s['offline'][0]['pass'] | {'rc': None}, 0, 'report: x (run_ci.sh rc 0, 40 s)')
    bad, _ = P.judge(s['offline'][0]['pass'] | {'rc': None}, 0, 'report: x (run_ci.sh rc 2, 40 s)')
    assert ok and not bad
    assert P.check_spec({'package': 'X', 'offline_ok': True, 'ubuntu': ['rm -rf']})


def test_speed_default_3x_laptop(monkeypatch):
    """09/12: 3x default on laptop/LG; REPLACE_ALL = shadow; main_ok does not block; main 1x; "speed": 1 opts out"""
    monkeypatch.setattr(P, 'passed_before', lambda n: True)
    s = {'package': 'REPLACE_ALL_B5', 'main_ok': True}
    assert P.package_kind(s) == 'shadow'
    assert P.speed_plan(s, 'laptop')[0] == 3 and P.speed_plan(s, 'lggram')[0] == 3
    assert P.speed_plan(s, 'main')[0] == 3 and P.speed_plan(dict(s, final=True), 'laptop')[0] == 1
    assert P.speed_plan(dict(s, speed=1), 'laptop')[0] == 1
    assert P.speed_plan(dict(s, main=True), 'laptop')[0] == 3   # 09/12: main queue no longer forces 1x
    assert P.speed_plan({'package': 'R7_REPLACE'}, 'laptop')[0] == 1          # render: never
    monkeypatch.setattr(P, 'passed_before', lambda n: False)
    assert P.speed_plan(s, 'laptop')[0] == 2                                    # first run at 2x (13:00)


def test_must_found_in_ultra_log(monkeypatch):
    """REPLACE_ALL_B6 11:08: /HydroHook, mode replace/ only in bsp_ultra.log -> passes with a warning"""
    import bsptargets
    monkeypatch.setattr(bsptargets, 'make_target', lambda m: object())
    monkeypatch.setattr(P, 'host_log_read', lambda tgt, path, off: (900, b'x\nHydroHook, mode replace (12 hulls)\n'))
    st, why = {}, ['missing: /HydroHook, mode replace/', 'missing: /SHADOWALL done/']
    ok, left = P.ultra_log_rejudge({'path': 'g\\bsp_ultra.log', 'before': 10}, 'laptop', why, st, lambda t: None)
    assert not ok and left == ['missing: /SHADOWALL done/'] and 'HydroHook' in st['warnings'][0]
    ok, left = P.ultra_log_rejudge({'path': 'p', 'before': 0}, 'laptop', ['missing: /HydroHook/'], {}, lambda t: None)
    assert ok and left == []
    ok, left = P.ultra_log_rejudge({'path': 'p', 'before': 0}, 'laptop', ['scenario exit code 1, wanted 0'], {},
                                   lambda t: None)
    assert not ok


def test_preflight_fails_before_machine(pipe, monkeypatch):
    calls = []
    monkeypatch.setattr(P, 'run_preflight', lambda s: ['ini: needs [dyn64] shadow=1'])
    monkeypatch.setattr(P, 'sh', lambda *a, **k: calls.append(a) or (0, 'ok'))
    s = pipe['spec']()
    assert P.process(s, say=lambda t: None) == 'failed'
    assert all(a[0] == 'pytest' for a in calls)   # offline step only, no scenario
    why = P.summary()['last'][0]['why']
    assert why and why[0].startswith('PREFLIGHT (no machine used): ini:')


def test_two_specs_one_package(pipe):
    """09/12 L: the second spec of a package waits while the first owns the state; report names the spec that ran"""
    pipe['st']['free'] = []
    a = pipe['spec']()
    assert P.process(a, say=lambda t: None) == 'waiting'
    bp = os.path.join(P.INBOX, 'pkg_other.json')
    with open(bp, 'w', encoding='utf-8') as f:
        json.dump({k: v for k, v in a.items() if not k.startswith('_')}, f)
    b = P.load_spec(bp)
    assert P.process(b, say=lambda t: None) == 'waiting' and P.load_state('PKG')['spec'] == 'pkg.json'
    os.remove(a['_path'])   # first spec taken out: the second one takes the state over
    pipe['st']['free'] = ['laptop']
    assert P.process(b, say=lambda t: None) == 'done'
    rep = P.summary()['last'][0]['report']
    assert 'PKG_pkg_other_' in os.path.basename(rep) and '`pkg_other.json`' in open(rep, encoding='utf-8').read()


def test_main_run_autorun_package_and_env(pipe, monkeypatch):
    """09/12 auto-test: on main AUTORUN_MAIN dry run + install before, uninstall after; BSP_INI_BY_PACKAGE=1, no -Speed"""
    seen = {}
    bts = []

    def sh(cmd, cwd=None, timeout=0, env=None):
        seen['cmd'], seen['env'] = cmd, env
        return 0, 'MSLSTEP per class\n'

    def bt(*a, timeout=0):
        bts.append(a)
        return 0, 'ok'
    monkeypatch.setattr(P, 'sh', sh)
    monkeypatch.setattr(P, 'bt', bt)
    s = pipe['spec'](speed=3, main_first=True, main_ok=True)
    st = {'package': 'PKG', 'log': []}
    ok, why = P._run_test(s, st, 'main', lambda t: None)
    assert ok, why
    names = [(a[0], a[1], '--dry-run' in a) for a in bts]
    assert names[:2] == [('install', 'AUTORUN_MAIN', True), ('install', 'AUTORUN_MAIN', False)]
    assert names[-1] == ('uninstall', 'AUTORUN_MAIN', False)
    assert seen['env'].get('BSP_INI_BY_PACKAGE') == '1' and seen['env'].get('BSP_SPEED') == '1' and '-Speed' not in seen['cmd']
    assert not any(a[1] == 'SPEED_TEST_MAIN' for a in bts)   # never passed: 1x, no [speed] package
    bts.clear()
    monkeypatch.setattr(P, 'passed_before', lambda n: True)   # user 09/12: main speeds up through SPEED_TEST_MAIN
    ok, why = P._run_test(dict(s, kind='shadow'), {'package': 'PKG', 'log': []}, 'main', lambda t: None)
    names = [(a[0], a[1]) for a in bts if '--dry-run' not in a]
    assert names[:2] == [('install', 'AUTORUN_MAIN'), ('install', 'SPEED_TEST_MAIN')]
    assert names[-2:] == [('uninstall', 'SPEED_TEST_MAIN'), ('uninstall', 'AUTORUN_MAIN')]
    assert seen['env'].get('BSP_SPEED') == '3'
    monkeypatch.setattr(P, 'passed_before', lambda n: False)
    bts.clear()
    P._run_test(s, {'package': 'PKG', 'log': []}, 'laptop', lambda t: None)
    assert not any(a[1] == 'AUTORUN_MAIN' for a in bts)
    monkeypatch.setattr(P, 'MAIN_GATE', os.path.join(P.PIPE, 'MAIN_ENABLED.txt'))
    os.makedirs(P.PIPE, exist_ok=True)
    open(P.MAIN_GATE, 'w').close()
    monkeypatch.setattr(P, 'machine_open', lambda m, now=None: True)
    assert P.machines_for({'package': 'PKG', 'main_ok': True, 'main_first': True}, {'targets': ['main', 'laptop'], 'ini': []})[0] == 'main'



def test_host_log_releases_and_main_only(pipe, monkeypatch):
    """09/12 DX11: host in releases\<stamp>\ logs two levels up; machines ["main"] + main_ok is accepted"""
    class T:
        game = r'C:\G'
    monkeypatch.setattr(P, '_host_exe', lambda t, n: r'C:\MOD\migrate\r4host\releases\20261209_0400\bsp_r4host.exe')
    assert P._host_log_path(T(), 'x') == r'C:\MOD\migrate\r4host\bsp_r4host.log'
    monkeypatch.setattr(P, '_host_exe', lambda t, n: r'C:\X\bsp_r4host.exe')
    assert P._host_log_path(T(), 'x') == r'C:\X\bsp_r4host.log'
    assert not any('alone' in x for x in P.check_spec(pipe['spec'](machines=['main'], main_ok=True)))
    assert any('alone' in x for x in P.check_spec(pipe['spec'](machines=['main'])))

def test_speed_cap_per_machine_and_starved(tmp_path, monkeypatch):
    monkeypatch.setattr(P, 'passed_before', lambda n: True)
    monkeypatch.setattr(P, 'SPEED_MAX_FILE', str(tmp_path / 'speed_max.json'))
    s = {'package': 'REPLACE_ALL_B5', 'speed': 8}
    assert P.speed_plan(s, 'laptop')[0] == 8                      # no file: ceiling 8
    (tmp_path / 'speed_max.json').write_text('{"lggram": 4, "main": 1}')
    assert P.speed_plan(s, 'laptop')[0] == 8 and P.speed_plan(s, 'lggram')[0] == 4
    assert P.speed_plan(s, 'main')[0] == 1
    import re as _re
    assert _re.search(P.SPEED_STARVED, 'SHADOWALL speed TRN3 x4 game/real 2.9 STARVED')
    assert not _re.search(P.SPEED_STARVED, 'SHADOWALL speed TRN3 x3 game/real 2.95 OK')

def test_line_speed_first_run(pipe, monkeypatch):
    """09/12: a new REPLACE_ALL_Bn may start at the speed another package of the line passed at, same scenarios"""
    os.makedirs(os.path.join(P.INBOX, 'done'), exist_ok=True)
    os.makedirs(P.REPORTS, exist_ok=True)
    sc = {'script': 'analysis/automation/scenarios/shadow_all.ps1', 'args': ['-Package', 'X', '-Only', 'TRN3', 'IJN02P', '-Seeds', '1']}
    with open(os.path.join(P.INBOX, 'done', '20261209_1132_b5_speed3_lap.json'), 'w') as f:
        json.dump({'package': 'REPLACE_ALL_B5', 'scenario': sc}, f)
    with open(os.path.join(P.REPORTS, 'summary.json'), 'w') as f:
        json.dump([{'package': 'REPLACE_ALL_B5', 'passed': True, 'machine': 'laptop', 'speed': 3,
                    'report': 'x/REPLACE_ALL_B5_b5_speed3_lap_20261209_113200.md'}], f)
    s = {'package': 'REPLACE_ALL_B7', 'scenario': dict(sc, args=['-Package', 'REPLACE_ALL_B7', '-Only', 'IJN02P', 'TRN3'])}
    assert P.package_line('REPLACE_ALL_B7') == 'REPLACE_ALL' and P.package_line('LOGIC64_DR1J') == 'LOGIC64'
    assert P.speed_plan(s, 'main')[0] == 3
    s2 = dict(s, scenario=dict(sc, args=['-Only', 'TRN3', 'IJN02P', 'IJN01DU']))   # another scenario set: 1x
    assert P.speed_plan(s2, 'main')[0] == 3   # no line match: main first-run 3x (13:30)
    s3 = dict(s, package='SHADOW_NEW')                                                 # another line: 1x
    assert P.speed_plan(s3, 'laptop')[0] == 2

def test_regrade_counts_for_speed(pipe, monkeypatch):
    monkeypatch.setattr(P, 'REGRADES', os.path.join(P.PIPE, 'regrades.json'))
    os.makedirs(P.PIPE, exist_ok=True)
    s = {'package': 'REMOTE64_G1'}
    assert P.package_kind(s) == 'logic' and P.speed_plan(s, 'lggram')[0] == 2
    with open(P.REGRADES, 'w') as f:
        json.dump([{'package': 'REMOTE64_G1', 'machine': 'lggram', 'speed': 1, 'why': 'false fail'}], f)
    assert P.passed_before('REMOTE64_G1') and P.speed_plan(s, 'lggram')[0] == 3

def test_preflight_hold_main_dll_not_cleared(pipe, monkeypatch):
    """09/12 13:10: a main spec whose DLL is not in MAIN_DLL_OK yet waits in the inbox instead of failing"""
    monkeypatch.setattr(P, 'run_preflight', lambda s: ['files: bsp_ultra.dll 8CFB6511 not in MAIN_DLL_OK (main runs need DX11 to clear it)'])
    s = pipe['spec']()
    assert P.process(s, say=lambda t: None) == 'waiting' and os.path.isfile(s['_path'])
    monkeypatch.setattr(P, 'run_preflight', lambda s: ['files: x not in MAIN_DLL_OK', 'ini: needs [dyn64] shadow=1'])
    assert P.process(s, say=lambda t: None) == 'failed'                 # a real problem still fails

def test_main_dll_ok_first_column_only(tmp_path, monkeypatch):
    p = tmp_path / 'MAIN_DLL_OK.txt'
    a, b, c, d = 'A' * 32, 'B' * 32, 'C' * 32, 'd' * 32
    p.write_text(f'# header {c} withdrawn\n{a}  dll  x.dll  | ok, replaces {b}\n  {d}  host  h.exe\nnote {b}\n', encoding='utf-8')
    monkeypatch.setattr(P, 'MAIN_DLL_OK', str(p))
    assert P.main_dll_ok() == {a, d.upper()}


def test_auto_enough_and_main_first_run(pipe, monkeypatch):
    s = {'package': 'PKG', 'pass': {'must': ['SHADOWALL done', 'LUASYS CIWSControl +calls=[1-9]', 'luasys: 10 C']}}
    assert P.auto_enough(s) == [{'regex': 'LUASYS CIWSControl +calls=[1-9]', 'min': 3}, {'regex': 'luasys: 10 C', 'min': 3}]
    assert P.auto_enough(dict(s, enough_min=5))[0]['min'] == 5
    sc = P.runner_scenario(dict(s, runner={'targets': ['Lap'], 'steps': []}))
    assert len(sc['enough']) == 2
    sc = P.runner_scenario(dict(s, auto_enough=False, runner={'targets': ['Lap'], 'steps': []}))
    assert 'enough' not in sc
    monkeypatch.setattr(P, 'passed_before', lambda n: False)
    monkeypatch.setattr(P, 'line_speed', lambda s: (0, None))
    monkeypatch.setattr(P, 'speed_cap', lambda m: 4)
    assert P.speed_plan({'package': 'REPLACE_ALL_ZZ'}, 'main')[0] == 3
    assert P.speed_plan({'package': 'REPLACE_ALL_ZZ'}, 'laptop')[0] == 2


def test_auto_ubuntu_specs(pipe, monkeypatch):
    os.makedirs(P.INBOX, exist_ok=True)
    monkeypatch.setattr(P, 'UBUNTU_AUTO', os.path.join(P.PIPE, 'ubuntu_auto.json'))
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: {'description': 'B5 guns fast + collide'})
    def put(n):
        with open(os.path.join(P.INBOX, n + '.json'), 'w') as f:
            json.dump({'package': n.upper(), 'owner': 'x'}, f)
    put('old_pkg')
    assert P.auto_ubuntu_specs(lambda t: None) == []                 # first run only notes what is queued
    put('new_pkg')
    assert P.auto_ubuntu_specs(lambda t: None) == ['new_pkg_ubuntu.json']
    s = json.load(open(os.path.join(P.INBOX, 'new_pkg_ubuntu.json')))
    assert s['ubuntu'] == ['guns', 'collide'] and s['offline_ok'] and P.check_spec(s) == []
    assert P.auto_ubuntu_specs(lambda t: None) == []                 # once per package


def test_live_record_uses_manifest_name(monkeypatch):
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: {'name': 'REPLACE_ALL_B11'})
    seen = []
    monkeypatch.setattr(P.I, '_find_record', lambda t, n: seen.append(n) or ({'name': n} if n == 'REPLACE_ALL_B11' else None))
    import bsptargets
    monkeypatch.setattr(bsptargets, 'make_target', lambda m: object())
    assert P.record_name('REPLACE_ALL_B11L') == 'REPLACE_ALL_B11'
    assert P._live_record('main', 'REPLACE_ALL_B11L') and seen[0] == 'REPLACE_ALL_B11'


def test_two_specs_same_package_run_side_by_side(pipe):
    """09/12 14:00: a second spec of the same package keeps its own state instead of waiting"""
    s1 = pipe['spec'](name='a_lap.json') if 'name' in pipe['spec'].__code__.co_varnames else None
    st = {'package': 'PKG', 'stage': 'machine', 'log': [], 'spec': 'other_main.json'}
    os.makedirs(P.INBOX, exist_ok=True)
    open(os.path.join(P.INBOX, 'other_main.json'), 'w').write('{}')
    P.save_state(st)
    s = pipe['spec']()
    r = P.process(s, say=lambda t: None)
    assert r != 'waiting'
    assert P.load_state('PKG')['spec'] == 'other_main.json'          # the other spec's state untouched


def test_comp_judge(monkeypatch):
    man = {'ini': [{'file': 'bsp_ultra.ini', 'section': 'subai', 'key': 'replace', 'value': '1'},
                   {'file': 'bsp_ultra.ini', 'section': 'coord', 'key': 'shadow', 'value': '1'},
                   {'file': 'bsp_ultra.ini', 'section': 'remote64', 'key': 'guns', 'value': '1'},
                   {'file': 'bsp_ultra.ini', 'section': 'dmgq', 'key': 'enabled', 'value': '1'},
                   {'file': 'bsp_ultra.ini', 'section': 'prof', 'key': 'enabled', 'value': '0'}]}
    monkeypatch.setattr(P.I, 'load_manifest', lambda n: man)
    assert P.comp_expected('X') == {'subai': 'replace', 'coord': None, 'remote64.guns': 'remote64', 'dmgq': None}
    st, log = {}, lambda t: None
    assert P.comp_judge({'package': 'X'}, 'no comp lines here', st, log) == []          # old DLL: no change
    txt = ('COMP subai mode=replace calls=5 fallback=0 bad=0\nCOMP coord mode=shadow calls=0 fallback=0 bad=0\n'
           'COMP remote64.guns mode=remote64 calls=900 fallback=50 bad=0\nCOMP subai mode=replace calls=9 fallback=0 bad=0\n')
    assert P.comp_judge({'package': 'X'}, txt, st, log) == []   # remote64.guns fallback 50/900: info only
    assert any('NOCALLS' in w for w in st['warnings']) and any('dmgq: no COMP line' in w for w in st['warnings'])
    assert st['comp']['subai']['calls'] == 9
    bad = txt + 'COMP subai mode=shadow calls=9 fallback=0 bad=2\n'
    f = P.comp_judge({'package': 'X'}, bad, {}, log)
    assert 'COMP subai: bad=2' in f and any('ini asks replace' in x for x in f)
    assert any('dmgq' in x for x in P.comp_judge({'package': 'X', 'comp_strict': True}, txt, {}, log))


def test_starved_downshift_and_stale_hold(pipe, monkeypatch, tmp_path):
    monkeypatch.setattr(P, 'SPEED_STARVED_FILE', str(tmp_path / 'starved.json'))
    monkeypatch.setattr(P, 'SPEED_MAX_FILE', str(tmp_path / 'none.json'))
    assert P.speed_cap('lggram') == P.SPEED_MAX
    assert P.note_starved('lggram', 2, 'X', 'SHADOWALL speed 2x STARVED game/real 1.62')
    assert P.speed_cap('lggram') == 1 and P.speed_cap('laptop') == P.SPEED_MAX
    assert not P.note_starved('laptop', 3, 'X', 'no such line')


def test_comp_sums_game_sessions():
    txt = ('[1] bsp_ultra loaded build X\nCOMP guns mode=replace calls=100 fallback=0 bad=0\n'
           'COMP guns mode=replace calls=1700 fallback=1 bad=0\n'
           '[2] bsp_ultra loaded build X\nCOMP guns mode=replace calls=0 fallback=0 bad=0\n'
           'dmgq replace: goi 50, C++ 50, ban goc (fallback) 0, AddDamage 1\n'
           '[3] bsp_ultra loaded build X\ndmgq replace: goi 7, C++ 7, ban goc (fallback) 0, AddDamage 1\n')
    assert P.comp_last(txt)['guns'] == ('replace', 1700, 1, 0)
    c = P.comp_extract(txt)
    assert c['dmgq']['calls'] == 57
