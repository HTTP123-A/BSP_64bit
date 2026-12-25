# test_lenovo_lock.py [plant|selfcheck]: lenovo_lock.py CLI against a FAKE ssh (the "Lenovo" is this PC: a local powershell runs the script, lock folder in a temp dir).
#   an ssh that hangs must not hang status / acquire / release; a release that fails must be retried.
#   plant: the old behaviour is put back in a temp copy (no per-call timeout, one release try): the scenarios must FAIL.   selfcheck: normal PASS and planted FAIL -> exit 0
import json, os, shutil, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__))
PLANT = len(sys.argv) > 1 and sys.argv[1] == 'plant'
TMP = tempfile.mkdtemp(prefix='lenovolock_test_')
FAKE = r'''
import base64, json, os, subprocess, sys, time
a = sys.argv[1:]; script = base64.b64decode(a[-1].split()[-1]).decode('utf-16le')
cfg = json.load(open(os.environ['FAKE_CFG'])); st = json.load(open(cfg['state'])) if os.path.exists(cfg['state']) else {}
do = None
for i, r in enumerate(cfg['rules']):
    if r['match'] in script:
        n = st.get(str(i), 0); st[str(i)] = n + 1
        if r.get('times', 0) == 0 or n < r['times']: do = r['do']; break
json.dump(st, open(cfg['state'], 'w'))
if do == 'hang': time.sleep(float(os.environ.get('FAKE_HANG', '600')))
if do == 'fail': sys.stderr.write('ssh: Connection timed out\n'); sys.exit(255)
sys.exit(subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-EncodedCommand', a[-1].split()[-1]]).returncode)
'''
open(os.path.join(TMP, 'fake.py'), 'w').write(FAKE)
open(os.path.join(TMP, 'fakessh.cmd'), 'w').write('@echo off\r\n"%s" -B "%s" %%*\r\n' % (sys.executable, os.path.join(TMP, 'fake.py')))
LOCK = os.path.join(TMP, 'lenovo_lock.py')
src = open(os.path.join(HERE, 'lenovo_lock.py'), encoding='utf-8').read()
if PLANT:
    assert 'rc = p.wait(timeout)' in src and 'time.time() - t0 > 120' in src
    src = src.replace('rc = p.wait(timeout)', 'rc = p.wait()').replace('time.time() - t0 > 120', 'True')
open(LOCK, 'w', encoding='utf-8').write(src)
shutil.copy(os.path.join(HERE, 'sshguard.py'), TMP); os.environ['SSHGUARD_DIR'] = os.path.join(TMP, 'rate')   # 22/12: lenovo_lock imports sshguard
ENV = dict(os.environ, LENOVO_SSH='t@fake', LENOVO_SSH_BIN=os.path.join(TMP, 'fakessh.cmd'), LENOVO_LOCK_DIR=os.path.join(TMP, 'lenovo.lock'), FAKE_CFG=os.path.join(TMP, 'cfg.json'),
           FAKE_HANG='20', LENOVO_SSH_TIMEOUT='4', PYTHONUTF8='1', BSP_KIT=TMP, BSP_LOCK_STATE=os.path.join(TMP, 'state'))   # lockfix 24.12: the copy in TMP is 'the kit'
os.makedirs(os.path.join(TMP, 'state'), exist_ok=True)
ENV.pop('LENOVO_LOCK_TOKEN', None)


def rules(*rs):
    json.dump({'state': os.path.join(TMP, 'state.json'), 'rules': list(rs)}, open(ENV['FAKE_CFG'], 'w'))
    if os.path.exists(os.path.join(TMP, 'state.json')): os.remove(os.path.join(TMP, 'state.json'))


def cli(*a):
    r = subprocess.run([sys.executable, '-B', LOCK, *a], capture_output=True, text=True, env=ENV, timeout=300)
    return r.returncode, r.stdout.strip()


def expect(c, m):
    if not c: raise AssertionError(m)


def s_status_ssh_hang():
    rules({'match': 'owner.txt', 'do': 'hang'})
    rc, out = cli('status')
    expect(rc == 2 and 'UNKNOWN' in out, 'status with a hanging ssh must say UNKNOWN (rc 2), got %s %r' % (rc, out))


def s_acquire_ssh_hang():
    rules({'match': 'mkdir', 'do': 'hang'})
    rc, out = cli('acquire', 'test', '--wait', '5')
    expect(rc == 3, 'acquire with a hanging ssh must give up with 3, got %s' % rc)


def s_release_retried():
    rules()
    rc, tok = cli('acquire', 'test', '--wait', '0')
    expect(rc == 0 and tok, 'acquire failed: %s %s' % (rc, tok))
    rules({'match': 'Remove-Item', 'times': 2, 'do': 'fail'})
    rc, out = cli('release', tok)
    expect(rc == 0 and not os.path.exists(ENV['LENOVO_LOCK_DIR'] + '2'), 'release must succeed after 2 dropped calls: %s %s' % (rc, out))


def s_roundtrip():
    rules()
    rc, tok = cli('acquire', 'test', '--wait', '0')
    expect(rc == 0 and tok, 'acquire failed')
    expect('HELD' in cli('status')[1], 'status must show HELD')
    expect(cli('refresh', tok)[0] == 0, 'refresh failed')
    expect(cli('acquire', 'other', '--wait', '0')[0] == 3, 'second acquire must be busy')
    expect(cli('release', tok)[0] == 0 and cli('status')[1].startswith('FREE'), 'release/FREE')


SCEN = [(s_status_ssh_hang, 30), (s_acquire_ssh_hang, 40), (s_release_retried, 60), (s_roundtrip, 60)]


def run():
    bad = []
    for fn, bound in SCEN:
        shutil.rmtree(ENV['LENOVO_LOCK_DIR'], ignore_errors=True); shutil.rmtree(ENV['LENOVO_LOCK_DIR'] + '2', ignore_errors=True)
        rules(); cli('switch')                                                   # lockfix 24.12: the tombstone (kit switched in) before each scenario
        t0 = time.time()
        try: fn(); err = None
        except Exception as e: err = '%s: %s' % (type(e).__name__, e)
        dt = time.time() - t0
        if err is None and dt > bound: err = 'took %.0f s, bound %d' % (dt, bound)
        print('%-4s %-22s %5.1f s (bound %d)%s' % ('FAIL' if err else 'ok', fn.__name__, dt, bound, '  ' + err if err else ''), flush=True)
        bad += [fn.__name__] if err else []
    shutil.rmtree(TMP, ignore_errors=True)
    print('%d of %d failed%s' % (len(bad), len(SCEN), ' (planted old behaviour)' if PLANT else ''))
    return 1 if bad else 0


if __name__ == '__main__':
    if len(sys.argv) > 1 and sys.argv[1] == 'selfcheck':
        a = subprocess.run([sys.executable, '-B', __file__]).returncode
        b = subprocess.run([sys.executable, '-B', __file__, 'plant']).returncode
        print('SELFCHECK: normal %s, planted %s -> %s' % ('PASS' if a == 0 else 'FAIL', 'caught' if b else 'NOT caught', 'OK' if a == 0 and b else 'BAD'))
        sys.exit(0 if a == 0 and b else 1)
    sys.exit(run())
