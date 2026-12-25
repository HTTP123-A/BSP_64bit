"""test_lockfix.py - lockfix 24.12: the machine lock's plants, end to end, on FAKE machines of this PC (temp folders; never a real machine or lock).

  python -B tools/win4060/test_lockfix.py [scenario ...]     exit 0 = every plant caught and every normal run clean (about 6 min)

Machines: plantl (M_MODE=local) and plantd (M_MODE=direct through a fake ssh / scp that run PowerShell / copy here). The kit is THIS tree (BSP_KIT).
The driver is a fake hidden_run.ps1 that runs the REAL heartbeat block of hidden_run.ps1 (between '# >>> lockbeat' and '# <<< lockbeat') and a fake game
(a copy of ping.exe named 'Battlestations Pacific x64.exe' under the run folder, no window). BSP_STUCK_S=20 and BSP_BEAT_S=3 make 10 min into 20 s.
  switch   before the kit switch a kit acquire is REFUSED; switch puts the tombstone
  normal   a flight: never STUCK while the game runs, PASS, lock FREE at the end, results fetched
  scp      PLANT hung scp of the results: the lock is released BEFORE the fetch (free while the fetch hangs), the fetch gives up (bounded), INFRA verdict
  sleep    PLANT sleep loop inside the lock: STUCK within STUCK_S, the next acquire kills the holder and reclaims
  dead     PLANT dead holder: HOLDER GONE; not taken while its lease runs; reclaimed after the lease
  stage    PLANT staging inside the lock (slow copy): STUCK while it copies; normal order: the machine stays FREE during the same copy
  retention  storage 24.12: the post-flight retention (kit/current/log_retention.py --light --apply) runs once per flight AFTER the lock is
           released (a fake kit records the lock status it saw); PLANT W4060_PLANT_RET_IN_LOCK=1 runs it inside the lock and must be seen HELD;
           W4060_RETENTION=0 runs none
  stale    PLANT an old copy (slots' lock tools) gets BUSY 'KIT_ONLY'; a new copy outside the kit re-execs the kit's runner, its lock tool is REFUSED;
           no kit copy -> REFUSED
  relay    kitv 24.12 (ng2_lookrender: an Off flight got the pictures and verdict of SLT_OFF1): two flights on two machines behind ONE fake jump host
           end together. PLANT W4060_PLANT_RELAY_FLAT=1 (the old relay name w4060_x_r.tar): a flight that gets the other's result REFUSES it (SWAPPED
           RESULT), none keeps a foreign result; then the real unique names: both get their own result, PASS
  swapped  PLANT W4060_PLANT_SWAP_TAR: the fetched result tar is another run's -> REFUSED (hash), nothing of it in out/w4060/NAME;
           PLANT W4060_PLANT_SWAP_PKG_TAR: another tar arrives in place of the package -> the machine refuses to unpack it, INFRA, no pkg_ folder"""
import os, shutil, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); TREE = os.path.normpath(os.path.join(HERE, '..', '..')).replace('\\', '/')
TMP = tempfile.mkdtemp(prefix='lockfix_').replace('\\', '/'); W = lambda p: p.replace('/', '\\')
PY = sys.executable.replace('\\', '/')
BASH = next((b for b in ('C:/Program Files/Git/bin/bash.exe', 'C:/Program Files/Git/usr/bin/bash.exe') if os.path.exists(b)), 'bash')   # Git Bash, never WSL's
os.makedirs(TMP + '/machines'); os.makedirs(TMP + '/g/out'); os.makedirs(TMP + '/ops/agents/sub'); os.makedirs(TMP + '/state')
for m, mode in (('plantl', 'local'), ('plantd', 'direct'), ('plantj1', 'jump'), ('plantj2', 'jump')):
    open('%s/machines/%s.env' % (TMP, m), 'w').write("M_NAME=%s\nM_ROOT='%s'\nM_MODE=%s\nM_SSHFILE=%s_ssh.txt\nM_WAITERS=%s_waiters\nM_GUARD=0\nM_PY=1\n" % (m, W(TMP + '/root_' + m), mode, m if mode != 'jump' else 'plantj', m))
open(TMP + '/g/out/plantd_ssh.txt', 'w').write('plant@localhost\n'); open(TMP + '/g/out/plantj_ssh.txt', 'w', newline='\n').write('plant@jump alias\n'); os.makedirs(TMP + '/jumphome')
open(TMP + '/fake_ssh.py', 'w').write(r'''import os, subprocess, sys, time
a = sys.argv[1:]; i = 0
while i < len(a) and a[i].startswith('-'): i += 2 if a[i] == '-o' else 1
line = ' '.join(a[i + 1:]); cmd = line.split(); J = os.environ.get('FAKE_JUMP_HOME', '')
def jp(p): return p.split(':', 1)[1] if ':' in p and p[1:2] != ':' else (p if os.path.isabs(p) else os.path.join(J, p))   # alias:PATH / a name in the jump's home
if cmd[:1] in (['timeout'], ['rm']):          # kitv: the fake JUMP host: 'timeout N scp ... SRC DST; r=$?; rm -f X; exit $r' and 'rm -f X'
    import shutil; rc = 0
    for seg in line.split(';'):
        t = seg.split()
        if 'scp' in t:
            r = [x for x in t[t.index('scp') + 1:] if not x.startswith('-') and x != 'BatchMode=yes']
            if not os.path.exists(jp(r[-2])): rc = 1; continue
            shutil.copyfile(jp(r[-2]), jp(r[-1]))
        elif t[:2] == ['rm', '-f']:
            for x in t[2:]:
                try: os.remove(jp(x))
                except OSError: pass
    sys.exit(rc)
if cmd[:1] == ['ssh'] and 'powershell' in line: cmd = ['powershell', cmd[-1].strip('"')]      # jump mode: ssh JUMP "ssh ... ALIAS \"powershell ... ENC\""
if cmd[:1] != ['powershell']: sys.exit('fake ssh: only powershell: %r' % cmd)
e = dict(os.environ, PATH=r'C:\Windows\System32;' + os.environ.get('PATH', ''))   # a real Windows machine: 'tar' is Windows tar
sys.exit(subprocess.run(['powershell', '-NoProfile', '-NonInteractive', '-EncodedCommand', cmd[-1]], stdin=subprocess.DEVNULL, creationflags=0x08000000, env=e).returncode)
''')
open(TMP + '/fake_scp.py', 'w').write(r'''import os, shutil, sys, time
a = [x for x in sys.argv[1:]]; i = 0; r = []
while i < len(a):
    if a[i] == '-o': i += 2; continue
    if a[i].startswith('-'): i += 1; continue
    r.append(a[i]); i += 1
src, dst = r[-2], r[-1]; J = os.environ.get('FAKE_JUMP_HOME', '')
def strip(p):
    if '@' not in p.split(':')[0]: return p
    q = p.split(':', 1)[1]; return q if os.path.isabs(q) else os.path.join(J, q)       # kitv: plant@jump:w4060_x_... = a file in the fake jump's home
for k, how in (('FAKE_SCP_HANG', 'hang'), ('FAKE_SCP_SLOW', 'slow')):
    if os.environ.get(k) and os.path.basename(strip(src)).startswith(os.environ[k]): time.sleep(3600 if how == 'hang' else float(os.environ.get('FAKE_SCP_SLOW_S', '45')))
shutil.copyfile(strip(src), strip(dst))
''')
open(TMP + '/fake_hr.ps1', 'w').write(r'''param([string]$Name, [string]$Pkg, [string]$Mission, [string]$Play = '5', [int]$Limit = 60, [string]$Steps = '', [int]$Guard = 0, [string]$Beat = '', [string]$RunId = '', [Parameter(ValueFromRemainingArguments = $true)]$Rest)
$W = Split-Path -Parent $MyInvocation.MyCommand.Path; $R = Join-Path $W "runs\$Name"; New-Item -ItemType Directory -Force "$R\logs", "$R\BSP64" | Out-Null
$log = "$R\hidden_run.txt"; function say($t) { $l = (Get-Date -Format HH:mm:ss) + ' ' + $t; Add-Content $log $l; $l }
say "run $Name (plant driver) play $Play; id $RunId"
$src = Get-Content $env:BSP_REAL_HR -Raw; $blk = [regex]::Match($src, '(?s)# >>> lockbeat.*?# <<< lockbeat').Value; if (-not $blk) { 'no lockbeat block'; exit 9 }; Invoke-Expression $blk
$lua = "$Pkg\BSP64\user\scripts\variant.lua"; if (Test-Path $lua) { say ("lua " + (Get-FileHash $lua -Algorithm SHA256).Hash) }   # kitfix: what the run really got
$g = "$R\BSP64\Battlestations Pacific x64.exe"; Copy-Item "$env:SystemRoot\System32\PING.EXE" $g
$si = New-Object Diagnostics.ProcessStartInfo $g, ('-n ' + ([int]$Play + 1) + ' 127.0.0.1'); $si.UseShellExecute = $false; $si.CreateNoWindow = $true; $si.RedirectStandardOutput = $true
$p = [Diagnostics.Process]::Start($si); $null = $p.StandardOutput.ReadToEnd(); $p.WaitForExit(); say "game ended"
Set-Content "$R\VERDICT.txt" "PASS $Name : plant driver, game $Play s" -Encoding UTF8; Set-Content "$R\logs\guest64.log" 'plant' ; say 'VERDICT PASS'
''')
PK = TMP + '/pkg'; os.makedirs(PK + '/BSP64/bin')
open(PK + '/BSP64/Battlestations Pacific x64.exe', 'wb').write(os.urandom(2048)); open(PK + '/SHA256.txt', 'w').write('plant package %f\n' % time.time())
open(TMP + '/bsp_test.dll', 'wb').write(b'MZ plant dll' + os.urandom(64))
ENV = dict(os.environ, FAKE_JUMP_HOME=TMP + '/jumphome', BSP_KIT=TREE, BSP_LOCK_STATE=TMP + '/state', W4060_MACHINES_DIR=TMP + '/machines', G=TMP + '/g', BSP_OPS_ROOT=TMP + '/ops',
           SSHGUARD_OFF='1', W4060_SSH_BIN='%s -B %s/fake_ssh.py' % (PY, TMP), W4060_SCP_BIN='%s -B %s/fake_scp.py' % (PY, TMP), BSP_TESTDLL=TMP + '/bsp_test.dll',
           W4060_PLANT_HR=TMP + '/fake_hr.ps1', BSP_REAL_HR=W(HERE + '/hidden_run.ps1'), BSP_STUCK_S='20', BSP_BEAT_S='3', BSP_NOOWNER_S='6', TMPDIR=TMP, W4060_HR_ARGS='', PYTHONUTF8='1')
for k in ('W4060_LOCK_TOKEN', 'LENOVO_LOCK_TOKEN', 'BSP_KIT_REEXEC', 'BSP_TESTDLL_TREE', 'W4060_OVERLAY'): ENV.pop(k, None)
bad, ok = [], []


def lock(m, *a, env=None, timeout=120):
    r = subprocess.run([sys.executable, '-B', HERE + '/win4060_lock.py', *a], env=dict(env or ENV, W4060_MACHINE=m), capture_output=True, text=True, timeout=timeout, stdin=subprocess.DEVNULL)
    return r.returncode, (r.stdout or '').strip(), (r.stderr or '').strip()


def run(m, name, play, limit=90, extra=None, script=None, pkg=None):
    """the runner in the background -> Popen (stdout to TMP/<name>.out)"""
    e = dict(ENV, W4060_MACHINE=m, **(extra or {})); f = open('%s/%s.out' % (TMP, name), 'w')
    return subprocess.Popen([BASH, script or HERE + '/w4060_run.sh', name, pkg or PK, 'NONE', str(play), '', str(limit)], env=e, stdout=f, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, creationflags=0x08000000)


def out(name): return open('%s/%s.out' % (TMP, name), encoding='utf-8', errors='replace').read()
def check(c, good, badmsg): (ok if c else bad).append(good if c else badmsg)
def status(m): return lock(m, 'status')[1]


def watch(p, m, secs, every=2):
    """status lines while p runs (at most secs)"""
    seen, t0 = [], time.time()
    while p.poll() is None and time.time() - t0 < secs:
        seen.append((round(time.time() - t0), status(m))); time.sleep(every)
    return seen


def s_switch():
    for m in ('plantl', 'plantd'):
        rc, o, e = lock(m, 'acquire', 'early', '--wait', '2')
        check(rc == 2 and 'not switched in' in e, '%s: kit acquire before the switch REFUSED' % m, '%s: acquire before the switch: rc %d %s' % (m, rc, e[-120:]))
        rc, o, e = lock(m, 'switch')
        check(rc == 0 and 'SWITCHED' in o, '%s: switched (tombstone in the old folder)' % m, '%s: switch failed: %s %s' % (m, o, e))


def s_normal():
    p = run('plantd', 'NORMAL', 30); seen = watch(p, 'plantd', 240); p.wait(120)
    stuck = [s for s in seen if 'STUCK' in s[1]]; held = [s for s in seen if s[1].startswith('HELD')]
    check(held and not stuck, 'normal: held %d looks, never STUCK while the game ran (progress heartbeat)' % len(held), 'normal: stuck=%s held=%d' % (stuck[:1], len(held)))
    o = out('NORMAL'); v = open(TMP + '/g/out/w4060/NORMAL/VERDICT.txt', encoding='utf-8-sig').read() if os.path.exists(TMP + '/g/out/w4060/NORMAL/VERDICT.txt') else ''
    check(p.returncode == 0 and 'PASS' in v and status('plantd').startswith('FREE'), 'normal: PASS, results fetched, lock FREE', 'normal: rc %s verdict %r tail %s' % (p.returncode, v[:80], o[-300:]))


def s_scp():
    t0 = time.time(); p = run('plantd', 'HUNGSCP', 5, extra={'FAKE_SCP_HANG': 'r_HUNGSCP', 'W4060_FETCH_T': '10'})
    freed_while_running = None
    while p.poll() is None and time.time() - t0 < 600:
        o = out('HUNGSCP')
        if 'released' in o and freed_while_running is None and p.poll() is None: freed_while_running = status('plantd').startswith('FREE'); t_rel = time.time() - t0
        time.sleep(2)
    p.wait(60); o = out('HUNGSCP'); dt = time.time() - t0
    check(bool(freed_while_running), 'scp: lock FREE at %.0f s while the hung fetch still ran' % (t_rel if freed_while_running else 0), 'scp: lock not freed before the fetch: %s' % o[-400:])
    check('INFRA the result fetch failed' in o and dt < 660, 'scp: the fetch gave up after %.0f s (bounded), verdict INFRA, machine free meanwhile' % dt, 'scp: %.0f s, tail %s' % (dt, o[-300:]))


def s_sleep():
    p = run('plantl', 'SLEEPIN', 5, extra={'W4060_PLANT_SLEEP_IN_LOCK': '300'}); t0 = time.time(); st = ''
    while time.time() - t0 < 90 and 'STUCK' not in st: time.sleep(3); st = status('plantl')
    check('STUCK' in st, 'sleep: STUCK after %.0f s: %s' % (time.time() - t0, st[:150]), 'sleep: no STUCK in 90 s: %s' % st)
    rc, tok, e = lock('plantl', 'acquire', 'second', '--wait', '60', '--holder', str(os.getpid()))
    time.sleep(2); gone = p.poll() is not None
    check(rc == 0 and gone and 'reclaimed' in e, 'sleep: the next acquire killed the stuck holder and took the lock', 'sleep: rc %d holder gone %s %s' % (rc, gone, e[-200:]))
    if rc == 0: lock('plantl', 'release', tok)
    if p.poll() is None: p.kill()


def s_dead():
    d = subprocess.Popen([sys.executable, '-c', 'import time; time.sleep(3)'])
    rc, tok, e = lock('plantl', 'acquire', 'deadholder', '--wait', '5', '--lease', '35', '--holder', str(d.pid)); d.wait(); time.sleep(1)
    st = status('plantl'); rc2, _, e2 = lock('plantl', 'acquire', 'early', '--wait', '5', '--holder', str(os.getpid()))
    check(rc == 0 and 'HOLDER GONE' in st and rc2 == 3, 'dead: HOLDER GONE shown, not taken while the lease runs', 'dead: rc %d, %s, early rc %d' % (rc, st[:160], rc2))
    rc3, tok3, e3 = lock('plantl', 'acquire', 'after', '--wait', '90', '--holder', str(os.getpid()))
    check(rc3 == 0 and 'lease over' in e3, 'dead: reclaimed after the lease (%s)' % e3.strip()[-70:], 'dead: after the lease rc %d %s' % (rc3, e3[-200:]))
    if rc3 == 0: lock('plantl', 'release', tok3)


def s_stage():
    sl = {'FAKE_SCP_SLOW': 'p_', 'FAKE_SCP_SLOW_S': '45'}
    for f in ('root_plantd',): shutil.rmtree(TMP + '/' + f + '/pkg_x', ignore_errors=True)
    def fresh():   # a package the machine has not staged yet
        open(PK + '/SHA256.txt', 'w').write('plant package %f\n' % time.time())
    fresh(); p = run('plantd', 'STAGEOK', 5, extra=sl); t0 = time.time(); free_during = []
    while p.poll() is None and time.time() - t0 < 40:
        if 'package' not in out('STAGEOK'): free_during.append(status('plantd').startswith('FREE'))
        time.sleep(3)
    p.wait(240)
    check(free_during and all(free_during), 'stage: normal order: the machine stayed FREE during a 45 s package copy (%d looks)' % len(free_during), 'stage: normal order looks %s' % free_during)
    fresh(); p = run('plantd', 'STAGEIN', 5, extra=dict(sl, W4060_PLANT_STAGE_IN_LOCK='1')); t0 = time.time(); st = ''
    while time.time() - t0 < 44 and 'STUCK' not in st and p.poll() is None: time.sleep(3); st = status('plantd')
    check('STUCK' in st, 'stage: PLANT staging inside the lock: STUCK after %.0f s' % (time.time() - t0), 'stage: no STUCK: %s' % st)
    p.wait(240)
    r = subprocess.run([sys.executable, '-B', HERE + '/lock_scope_check.py', '--plant'], capture_output=True, text=True)
    check(r.returncode == 0, 'stage: static check: ' + ' / '.join(l for l in r.stdout.splitlines()), 'stage: lock_scope_check --plant: ' + r.stdout)


def s_stale():
    old = TMP + '/old/tools'
    for f in ('tools/lenovo/lenovo_lock.py', 'tools/lenovo/sshguard.py', 'tools/win4060/win4060_lock.py'):
        os.makedirs(os.path.dirname(old + '/' + f[6:]), exist_ok=True)
        open(old + '/' + f[6:], 'wb').write(subprocess.run(['git', 'show', 'f02e6daeb:' + f], cwd=HERE, capture_output=True).stdout)
    os.makedirs(old + '/win4060/machines'); shutil.copy(TMP + '/machines/plantl.env', old + '/win4060/machines/')
    e = dict(ENV, W4060_MACHINE='plantl'); e.pop('BSP_KIT')
    r = subprocess.run([sys.executable, '-B', old + '/win4060/win4060_lock.py', 'acquire', 'oldcopy', '--wait', '8'], env=e, capture_output=True, text=True, timeout=120)
    check(r.returncode == 3 and 'KIT_ONLY' in r.stderr, 'stale: an OLD copy of the lock tools gets BUSY (held by KIT_ONLY)', 'stale: old copy rc %d %s' % (r.returncode, r.stderr[-200:]))
    shutil.rmtree('C:/BSP/g2d_wt/out/plantl_waiters', ignore_errors=True)                    # the old tool's waiter folder is fixed there
    wt = TMP + '/wt/tools'; shutil.copytree(HERE, wt + '/win4060', ignore=shutil.ignore_patterns('__pycache__', 'flights')); shutil.copytree(HERE + '/../lenovo', wt + '/lenovo', ignore=shutil.ignore_patterns('__pycache__'))
    r = subprocess.run([sys.executable, '-B', wt + '/win4060/win4060_lock.py', 'acquire', 'copy', '--wait', '2'], env=dict(ENV, W4060_MACHINE='plantl'), capture_output=True, text=True)
    check(r.returncode == 2 and 'REFUSED' in r.stderr, 'stale: a NEW copy outside the kit: lock acquire REFUSED', 'stale: copy acquire rc %d %s' % (r.returncode, r.stderr[-200:]))
    p = run('plantl', 'STALECOPY', 5, script=wt + '/win4060/w4060_run.sh', extra={}); p.wait(240); o = out('STALECOPY')
    check("running the kit's" in o and 'PASS' in o, "stale: a runner copy outside the kit re-exec'ed the kit's runner (flight PASS)", 'stale: copy runner: %s' % o[-300:])
    p = run('plantl', 'NOKIT', 5, script=wt + '/win4060/w4060_run.sh', extra={'BSP_KIT': TMP + '/nokit'}); p.wait(60); o = out('NOKIT')
    check(p.returncode == 2 and 'REFUSED' in o, 'stale: no kit there -> REFUSED', 'stale: no kit rc %s %s' % (p.returncode, o[-200:]))


def s_retention():
    kit = TMP + '/kit/current'; os.makedirs(kit, exist_ok=True); seen = TMP + '/retention_seen.txt'
    open(kit + '/log_retention.py', 'w').write(r'''import os, subprocess, sys
a = sys.argv[1:]; m = a[a.index('--machine') + 1]
st = subprocess.run([sys.executable, '-B', %r, 'status'], env=dict(os.environ, W4060_MACHINE=m), capture_output=True, text=True, stdin=subprocess.DEVNULL).stdout.strip()
open(%r, 'a').write('%%s|%%s|%%s\n' %% (m, ' '.join(a), st)); print('plant SLIM fake retention, lock ' + st)
''' % (HERE + '/win4060_lock.py', seen))
    def lines(): return open(seen).read().splitlines() if os.path.exists(seen) else []
    for m in ('plantd', 'plantl'):
        if os.path.exists(seen): os.remove(seen)
        p = run(m, 'RETN_' + m, 5); p.wait(240); l = lines(); f = l[0].split('|') if l else ['', '', '']
        rt = open(TMP + '/g/out/w4060/RETN_%s/retention.txt' % m, errors='replace').read() if os.path.exists(TMP + '/g/out/w4060/RETN_%s/retention.txt' % m) else ''
        check(len(l) == 1 and f[0] == m and '--light' in f[1] and '--apply' in f[1] and f[2].startswith('FREE') and 'SLIM fake' in rt and p.returncode == 0,
              'retention %s: once per flight, --light --apply, lock FREE when it ran, output in retention.txt, flight PASS' % m,
              'retention %s: rc %s seen %s retention.txt %r tail %s' % (m, p.returncode, l, rt[-120:], out('RETN_' + m)[-200:]))
    os.remove(seen); p = run('plantd', 'RETN_PLANT', 5, extra={'W4060_PLANT_RET_IN_LOCK': '1'}); p.wait(240); l = lines()
    check(bool(l) and l[0].split('|')[2].startswith('HELD'), 'retention PLANT: a retention inside the lock is seen HELD (the check catches it)', 'retention PLANT: not caught: %s' % l)
    if os.path.exists(seen): os.remove(seen)
    p = run('plantl', 'RETN_OFF', 5, extra={'W4060_RETENTION': '0'}); p.wait(240)
    check(not lines() and p.returncode == 0, 'retention: W4060_RETENTION=0 runs none', 'retention off: %s rc %s' % (lines(), p.returncode))


def s_noowner():
    """review4 item 12: a lock folder without owner.txt (a take that failed half way, disk full) is moved aside after BSP_NOOWNER_S, never 'busy' for ever"""
    d2 = TMP + '/root_plantl/w4060.lock2'; os.makedirs(d2, exist_ok=True)
    st = status('plantl'); time.sleep(int(ENV['BSP_NOOWNER_S']) + 2); st2 = status('plantl')
    rc, tok, e = lock('plantl', 'acquire', 'after_noowner', '--wait', '30', '--holder', str(os.getpid()))
    check('no owner file yet' in st and 'NO OWNER' in st2 and rc == 0, 'noowner: a lock folder without owner.txt was shown, then moved aside and taken', 'noowner: %s / %s / rc %d %s' % (st[:90], st2[:120], rc, e[-150:]))
    if rc == 0: lock('plantl', 'release', tok)


def s_variant():
    """review4 item 1: two variant packages, same SHA256.txt and the same file names, one Lua file differs: each flight must get ITS package (keys differ)"""
    import hashlib
    got = {}
    for v, text in (('A', 'side = 1  -- variant A\n'), ('B', 'side = 2  -- variant B\n')):
        d = TMP + '/var' + v; shutil.copytree(PK, d, dirs_exist_ok=True); os.makedirs(d + '/BSP64/user/scripts', exist_ok=True)
        open(d + '/SHA256.txt', 'w').write('plant variant base\n'); open(d + '/BSP64/user/scripts/variant.lua', 'w', newline='\n').write(text)
        e = dict(ENV, W4060_MACHINE='plantl'); f = open('%s/VAR%s.out' % (TMP, v), 'w')
        p = subprocess.Popen([BASH, HERE + '/w4060_run.sh', 'VAR' + v, d, 'NONE', '3', '', '90'], env=e, stdout=f, stderr=subprocess.STDOUT, stdin=subprocess.DEVNULL, creationflags=0x08000000); p.wait(300)
        want = hashlib.sha256(text.encode()).hexdigest().upper()
        hr = open(TMP + '/g/out/w4060/VAR%s/hidden_run.txt' % v, encoding='utf-8-sig', errors='replace').read() if os.path.exists(TMP + '/g/out/w4060/VAR%s/hidden_run.txt' % v) else ''
        key = subprocess.run([sys.executable, '-B', HERE + '/pkg_key.py', d], capture_output=True, text=True).stdout.strip()
        got[v] = (key, want in hr)
    check(got['A'][0] != got['B'][0] and got['A'][1] and got['B'][1], 'variant: same names, one Lua changed: keys %s / %s differ, each flight flew its own Lua' % (got['A'][0], got['B'][0]),
          'variant: %s (keys must differ, each run must see its own Lua)' % got)
    old = subprocess.run(['git', 'show', '0f8aaf459:tools/win4060/w4060_run.sh'], cwd=HERE, capture_output=True, text=True, encoding='utf-8').stdout
    line = next((l for l in old.splitlines() if l.startswith('VAR=$(cd "$PK/BSP64"')), '')
    check('sha256sum' in line.split('#', 1)[1] if '#' in line else False, 'variant plant: the old runner (0f8aaf459) had the content hash behind a "#" (names-only key) - test_pkg_key.py finds such lines',
          'variant plant: could not show the old line')


def s_relay():
    for m in ('plantj1', 'plantj2'): lock(m, 'switch')
    for flat in ('1', ''):
        tag = 'PLANT flat relay name' if flat else 'unique relay names'; ps = []
        for m, n in (('plantj1', 'RELA' + ('F' if flat else 'U')), ('plantj2', 'RELB' + ('F' if flat else 'U'))):
            ps.append((m, n, run(m, n, 5, extra={'W4060_PLANT_RELAY_FLAT': flat, 'FAKE_SCP_SLOW': 'w4060_x_', 'FAKE_SCP_SLOW_S': '40'})))
        for m, n, p in ps: p.wait(400)
        res = {}
        for m, n, p in ps:
            h = TMP + '/g/out/w4060/%s/hidden_run.txt' % n; l1 = open(h, encoding='utf-8', errors='replace').readline() if os.path.exists(h) else ''
            res[n] = (p.returncode, l1, 'SWAPPED RESULT refused' in out(n))
        foreign = [n for n, (rc, l1, sw) in res.items() if l1 and ' run %s ' % n not in l1]
        check(not foreign, 'relay (%s): no flight kept a foreign result' % tag, 'relay (%s): foreign results kept: %s' % (tag, foreign))
        if flat: check(any(sw for _, _, sw in res.values()), 'relay: PLANT two flights through ONE relay name ended together: the swap was REFUSED (%s)' %
                       ', '.join('%s %s' % (n, 'refused' if sw else 'own') for n, (_, _, sw) in res.items()), 'relay: the flat plant gave no refusal: %s' % res)
        else: check(all(rc == 0 and not sw for rc, _, sw in res.values()), 'relay: unique names: both flights PASS with their own results',
                     'relay: unique names: %s | %s' % (res, out('RELAU')[-300:]))


def s_swapped():
    import tarfile, io
    o = TMP + '/other.tar'
    with tarfile.open(o, 'w') as t:
        for n, b in (('hidden_run.txt', b'00:00:01 run OTHER (plant driver) play 5; id plantl_x\r\n'), ('VERDICT.txt', b'PASS OTHER : not this flight\r\n')):
            i = tarfile.TarInfo(n); i.size = len(b); t.addfile(i, io.BytesIO(b))
    p = run('plantl', 'SWAPR', 5, extra={'W4060_PLANT_SWAP_TAR': o}); p.wait(300); v = out('SWAPR')
    check(p.returncode == 2 and 'SWAPPED RESULT refused' in v and not os.path.exists(TMP + '/g/out/w4060/SWAPR/VERDICT.txt') and status('plantl').startswith('FREE'),
          'swapped: PLANT another run\'s result tar -> REFUSED (hash), nothing of it kept, INCONCLUSIVE', 'swapped: rc %s tail %s' % (p.returncode, v[-300:]))
    pk2 = TMP + '/pkg2'; shutil.copytree(PK, pk2); open(pk2 + '/SHA256.txt', 'w').write('another package %f\n' % time.time())
    p = run('plantd', 'SWAPP', 5, extra={'W4060_PLANT_SWAP_PKG_TAR': o}, pkg=pk2); p.wait(300); v = out('SWAPP')
    sys.path.insert(0, HERE); import pkg_key; k2 = pkg_key.key(pk2)
    check(p.returncode == 2 and 'is not the tar sent' in v and not os.path.exists(TMP + '/root_plantd/pkg_' + k2),
          'swapped: PLANT another tar in place of the package -> the machine refuses to unpack it (INFRA)', 'swapped pkg: rc %s tail %s' % (p.returncode, v[-300:]))


ALL = [('switch', s_switch), ('noowner', s_noowner), ('variant', s_variant), ('normal', s_normal), ('scp', s_scp), ('sleep', s_sleep), ('dead', s_dead), ('stage', s_stage), ('retention', s_retention), ('stale', s_stale), ('relay', s_relay), ('swapped', s_swapped)]
if __name__ == '__main__':
    want = sys.argv[1:] or [n for n, _ in ALL]
    if 'switch' not in want: want = ['switch'] + want
    for n, f in ALL:
        if n not in want: continue
        t0 = time.time()
        try: f()
        except Exception as e: bad.append('%s: %s: %s' % (n, type(e).__name__, e))
        print('-- %s %.0f s' % (n, time.time() - t0), flush=True)
    print('\n'.join(['ok   ' + x for x in ok] + ['FAIL ' + x for x in bad]))
    print('test_lockfix: %s (temp %s)' % ('FAIL' if bad else 'PASS, %d checks, every plant caught' % len(ok), TMP))
    if not bad: shutil.rmtree(TMP, ignore_errors=True)
    sys.exit(1 if bad else 0)
