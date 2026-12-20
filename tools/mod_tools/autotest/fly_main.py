r"""One test flight on the MAIN PC, in a temporary copy of the game, never in the owner's folder (14/12/2026).
  python fly_main.py STAGED MISSIONS SEC [--keep] [--name N] [--ini SECTION:KEY=VALUE ...] [--wait MIN] [--keys]
STAGED    a folder of pipeline\ (staged_b14) or a full path; '-' = the installed build as it is. 32-bit: files that out\game also has at that place go into the copy (--file).
          A guest64 package (a folder with "Battlestations Pacific x64.exe" and boot.ini) is flown too: own copy, missions through boot.ini, pictures, logs\guest64.log.
MISSIONS  IJN01+USN20      SEC  seconds of play per mission, from control on (the steering and gun test are inside it)
Order: owner plays? (playing.sh) - free RAM >= 4 GB - one-visible-run lock of guest64 (run_lock.alone) - no other game open - save_guard take - copy - flight - MD5 of the saves before / after
(read only) - frame times - one VERDICT line. Exit code 0 = CLEAN. When the owner opens his game during the flight, the test is closed at once.
--keep keeps the copy; --wait = how long to wait for the lock and other games (default 30 min); --keys (guest64) presses A for 3 s in the first mission, only while the game is in front (real keys).
Result: analysis\campaign_matrix\fm_<name>\ (flight.txt, shots with .window sidecars, cases). LOOK AT THE PICTURES: CLEAN does not judge what they show."""
import sys, os, re, time, glob, ctypes, shutil, subprocess, argparse, threading
MOD = r'C:\BSP\Battlestation Pacifics\MOD'; OWN = r'C:\BSP\BSP_Source\out\game'; AT = MOD + r'\tools\autotest'; G64 = MOD + r'\agents\sub\guest64'
BASH = r'C:\Program Files\Git\bin\bash.exe'; PS = ['powershell', '-NoProfile', '-ExecutionPolicy', 'Bypass']
sys.dont_write_bytecode = True; sys.path[:0] = [MOD + r'\tools\bsptool', G64 + r'\boot']
import save_guard, run_lock
from PIL import Image, ImageStat

def say(*a): print(time.strftime('%H:%M:%S'), *a, flush=True)
def stop(why): say('VERDICT NOT FLOWN:', why); sys.exit(2)
def playing(start=True):
    # 14/12: PowerShell can hang when a program is stuck in the kernel; not knowing = no start
    try: return subprocess.run([BASH, (AT + r'\helpers\playing.sh').replace('\\', '/')], timeout=60).returncode == 0
    except subprocess.TimeoutExpired:
        if start: stop('playing.sh gave no answer in 60 s (PowerShell hangs?): not known whether the owner plays')
        return False
def free_gb():
    class M(ctypes.Structure): _fields_ = [('n', ctypes.c_uint32), ('load', ctypes.c_uint32)] + [(x, ctypes.c_uint64) for x in ('total', 'free', 'a', 'b', 'c', 'd', 'e')]
    m = M(); m.n = ctypes.sizeof(m); ctypes.windll.kernel32.GlobalMemoryStatusEx(ctypes.byref(m)); return m.free / 2**30
def games():
    o = subprocess.run(PS + ['-Command', "Get-Process BSP,bsp_hybrid*,battlestationspacific,boot,boot_* -EA 0 | % { \"$($_.Id) $($_.Path)\" }"], capture_output=True, text=True, errors='replace', timeout=90).stdout
    return [l for l in o.splitlines() if l.strip()]
def wait_no_game(minutes):   # twice in a row, 3 s apart: unit tests start a BSP.exe for a second
    t = time.time(); said = False
    while True:
        g = games()
        if not g: return
        time.sleep(3); g = [x for x in games() if x in g]
        if not g: return
        if not said: said = True; say('waiting, a game is open:', '; '.join(g))
        if time.time() - t > minutes * 60: stop('another game stayed open: ' + '; '.join(g))

def watch_owner(done, close):   # the owner opens his game: ours goes away
    def f():
        while not done.wait(10):
            if playing(False): say('the owner opened his game: closing the test'); done.owner = True; close(); return
    done.owner = False; threading.Thread(target=f, daemon=True).start()
def kill_tree(p): subprocess.run(['taskkill', '/F', '/T', '/PID', str(p.pid)], capture_output=True)   # only what we started

def pictures(root, bad):
    for f in sorted(glob.glob(root + r'\shots\*.png')):
        s = ImageStat.Stat(Image.open(f).convert('L')); say('picture %s mean %.0f spread %.0f%s' % (f, s.mean[0], s.stddev[0], '' if os.path.exists(f + '.window') else '  NO .window'))
        if s.stddev[0] < 4 and '_prompt' not in f: bad.append('picture without content: ' + os.path.basename(f))
        if not os.path.exists(f + '.window'): bad.append('no .window: ' + os.path.basename(f))

def fly32(o, name, ms, bad, args):
    D = o.src; copy = MOD + r'\hybrid\out\\'.replace('\\\\', '\\') + name; run = name; root = MOD + r'\analysis\campaign_matrix\\'.replace('\\\\', '\\') + run
    a = [sys.executable, '-I', MOD + r'\hybrid\tools\make_test_copy.py', name, '--from', OWN]
    if D:
        for d, _, fs in os.walk(D):
            for f in fs:
                r = os.path.relpath(os.path.join(d, f), D)
                if os.path.exists(os.path.join(OWN, r)): a += ['--file', os.path.join(d, f) + '=' + r]
                else: say('staged file not in the game, left out:', r)
    for x in o.ini: a += ['--ini', x]
    r = subprocess.run(a, capture_output=True, text=True, errors='replace'); print(r.stdout[-1500:].strip())
    if r.returncode: stop('copy failed: ' + (r.stderr or r.stdout)[-400:])
    env = dict(os.environ, BSP_GAME_DIR=copy); done = threading.Event()
    log = lambda f: open(root + '\\' + f, encoding='utf-8-sig', errors='replace').read() if os.path.exists(root + '\\' + f) else ''
    try:
        if playing(): stop('the owner plays')
        quit_ = PS + ['-Command', ". '%s\\analysis\\automation\\bspauto.ps1'; Set-BspTarget Main | Out-Null; try { Quit-Game -Timeout 20 } catch { }; Stop-BspGameProcs 'fly_main' | Out-Null" % MOD]
        p = subprocess.Popen(PS + ['-File', MOD + r'\analysis\automation\scenarios\flight_quick.ps1', '-Target', 'Main', '-Entry', '-Run', run, '-Missions', '+'.join(ms), '-PlaySec', str(o.sec)], env=env, stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, errors='replace')
        watch_owner(done, lambda: subprocess.run(quit_, env=env, capture_output=True)); out = ''
        for l in p.stdout: out += l; print('   ', l.rstrip()[:300], flush=True)
        p.wait()
    finally: done.set()
    t = log('flight.txt'); c = re.search(r'BSPCHECK fl_missions=(\d+) fl_control=(\d+) fl_fire=(\d+) fl_ended=(\d+) fl_gone=(\d+)', out)
    if done.owner: bad.append('closed because the owner opened his game')
    if not c: bad.append('the flight script did not finish')
    else:
        if int(c[1]) < len(ms): bad.append('%s of %d missions flown' % (c[1], len(ms)))
        if int(c[2]) < len(ms): bad.append('control in %s of %d' % (c[2], len(ms)))
        if c[5] != '0': bad.append('game gone')
    for l in t.splitlines():
        if re.search(r' ENDED( by itself|:)| fire=False|no picture|ERROR', l): bad.append(l[9:130])
    q = re.search(r'processes left (\d+), crash folders (\d+) -> (\d+)', t)
    if not q or q[1] != '0' or q[2] != q[3]: bad.append('exit: ' + (q[0] if q else 'no line'))
    if re.search(r'CRASH (AV|UNH|dump)', log(r'cases\bsp_ultra.log')) : bad.append('CRASH line in bsp_ultra.log')
    h = re.findall(r'host_frames=(\d+) host_draws=(\d+)', log(r'cases\bsp_r4host.log'))
    if not h or int(h[-1][1]) < int(h[-1][0]): bad.append('BLACK SCREEN: the renderer drew nothing %s' % (h[-1:] or 'no summary'))
    if os.path.exists(root + r'\cases\bsp_r4host.log'):
        f = subprocess.run([sys.executable, AT + r'\frames.py', run], capture_output=True, text=True); print(f.stdout.strip() or 'no frame times ' + f.stderr[-200:])
        if not f.stdout.strip(): bad.append('no frame times')
    if not o.keep: subprocess.run([sys.executable, '-I', MOD + r'\hybrid\tools\make_test_copy.py', name, '--delete'])
    else: say('copy kept:', copy)
    return root

def fly64(o, name, ms, bad, args):
    root = MOD + '\\analysis\\campaign_matrix\\' + name; R = MOD + '\\hybrid\\out\\' + name; B = 'Battlestations Pacific x64.exe'; L = R + r'\logs\guest64.log'
    shutil.rmtree(root, ignore_errors=True); os.makedirs(root + r'\shots'); os.makedirs(root + r'\cases'); shutil.rmtree(R, ignore_errors=True)
    shutil.copytree(o.src, R, ignore=lambda d, n: ['logs'] if os.path.normcase(d) == os.path.normcase(o.src) else [])
    t = open(R + r'\boot.ini', encoding='utf-8-sig').read(); t = re.sub(r'(?m)^(mission|play|end|limit|game)=.*\n?', '', t); lim = 150 + len(ms) * (o.sec + 90)
    open(R + r'\boot.ini', 'w', encoding='utf-8-sig').write(t.rstrip() + f'\ngame={OWN}\nmission={",".join(ms)}\nplay={o.sec}\nend=2\nlimit={lim}\n')
    note = lambda s: (say(s), open(root + r'\flight.txt', 'a', encoding='utf-8').write(time.strftime('%H:%M:%S ') + s + '\n'))
    if playing(): stop('the owner plays')
    cmd = [R + '\\' + B]
    if o.keys: cmd = [G64 + r'\obj\pkg\probe.exe', R + '\\' + B, root + r'\cases', 'until:first simulated:200', 'w:15', 'front', 'key:65:3000', 'w:%d' % lim]
    p = subprocess.Popen(cmd, cwd=R); done = threading.Event(); watch_owner(done, lambda: kill_tree(p)); t0 = time.time(); seen = 0; todo = []; n = 0
    read = lambda: open(L, 'rb').read().decode('mbcs', 'replace') if os.path.exists(L) else ''
    def shot(w):
        x = subprocess.run(PS + ['-Command', "$b = Get-Process boot -EA 0 | ? { $_.Path -like '%s\\*' -and $_.MainWindowHandle -ne 0 } | Select -First 1; if ($b) { & '%s\\migrate\\r4host\\screen_grab.ps1' -Out '%s\\shots\\%s.png' -GamePid $b.Id } else { 'NOSHOT no window' }" % (R, MOD, root, w)], capture_output=True, text=True, errors='replace').stdout.strip()
        if 'NOSHOT' in x or not x: note('no picture %s: %s' % (w, x)); bad.append('no picture ' + w)
    while p.poll() is None:
        time.sleep(1); g = read(); hit = re.findall(r'MISSION loaded: id (\w*)', g)
        for m in hit[seen:]: seen += 1; note('%s loaded' % m); now = time.time(); todo += [(now + min(15, o.sec / 3), m + '_hud'), (now + o.sec * .85, m + '_later')]
        for x in [x for x in todo if x[0] <= time.time()]: todo.remove(x); shot(x[1])
        if time.time() - t0 > lim + 120: bad.append('still open after %d s, closed' % (time.time() - t0)); kill_tree(p); break
    rc = p.wait(); done.set(); g = read(); note('closed, exit code %s' % rc)
    for f in glob.glob(R + r'\logs\*.*'): shutil.copy2(f, root + r'\cases')
    if done.owner: bad.append('closed because the owner opened his game')
    if rc: bad.append('exit code %s' % rc)
    if seen < len(ms): bad.append('%d of %d missions loaded' % (seen, len(ms)))
    for m in re.findall(r'STOP: [^\r\n]{0,160}', g)[:2]: bad.append(m)
    # every 600 frames: "ring: frame N: F frames a second, X ms a frame, slowest Y, ..., D draws ..., mission clock T" (-1 = no mission)
    ids = [(m.start(), m[1]) for m in re.finditer(r'MISSION loaded: id (\w*)', g)]; B2 = [(m.start(), float(m[1]), float(m[2]), int(m[3])) for m in re.finditer(r'ring: frame \d+: [\d.]+ frames a second, ([\d.]+) ms a frame, slowest ([\d.]+),.*? (\d+) draws .*?mission clock (-?[\d.]+)', g) if float(m[4]) > 0]
    for i, (at, m) in enumerate(ids):
        X = [b for b in B2 if b[0] > at and (i + 1 == len(ids) or b[0] < ids[i + 1][0])]
        if X: note('%s avg %.1f ms | slowest %.0f ms | %d draws a frame | %d blocks of 600 frames' % (m, sum(b[1] for b in X) / len(X), max(b[2] for b in X), sum(b[3] for b in X) / len(X), len(X)))
        else: bad.append('no frame times for ' + m)
        if X and max(b[3] for b in X) < 50: bad.append(m + ' BLACK SCREEN: almost nothing drawn')
    note('steering and guns are not measured in a guest64 flight%s' % ('; A was pressed 3 s, see cases\\probe.txt' if o.keys else ''))
    if not o.keep: shutil.rmtree(R, ignore_errors=True)
    else: say('copy kept:', R)
    return root

def main():
    a = argparse.ArgumentParser(description=__doc__, formatter_class=argparse.RawDescriptionHelpFormatter)
    a.add_argument('staged'); a.add_argument('missions'); a.add_argument('sec', type=int); a.add_argument('--keep', action='store_true'); a.add_argument('--name'); a.add_argument('--ini', action='append', default=[]); a.add_argument('--wait', type=float, default=30); a.add_argument('--keys', action='store_true')
    o = a.parse_args(); ms = [m for m in re.split(r'[+,]', o.missions.upper()) if m]; o.src = None
    if o.staged != '-':
        o.src = next((os.path.abspath(p) for p in (o.staged, MOD + '\\pipeline\\' + o.staged) if os.path.isdir(p)), None)
        if not o.src: stop('no folder ' + o.staged)
    if not ms or any(not re.fullmatch(r'\w+', m) for m in ms): stop('missions: IJN01+USN20')
    g64 = bool(o.src and os.path.exists(o.src + r'\Battlestations Pacific x64.exe')); name = 'fm_' + re.sub(r'\W', '_', o.name or (os.path.basename(o.src).replace('staged_', '') if o.src else 'installed') + time.strftime('_%H%M')).lower()
    if playing(): stop('the owner plays')
    if free_gb() < 4: stop('only %.1f GB RAM free, 4 needed' % free_gb())
    bad = []; say('%s, %s, %s s each, %.1f GB free -> %s' % ('guest64 package' if g64 else '32-bit', '+'.join(ms), o.sec, free_gb(), name))
    k = run_lock.Lock(['screen'], wait=o.wait * 60); k.__enter__()   # the lock of run_lock.alone(); its run slot and folder check are taken below
    if not k.f: stop('the one-visible-run lock stayed taken for %.0f min' % o.wait)
    try:
        wait_no_game(o.wait)
        if playing(): stop('the owner plays')
        if free_gb() < 4: stop('only %.1f GB RAM free, 4 needed' % free_gb())
        say('saves:', save_guard.take('flymain')); before = save_guard.now(); t0 = time.time()
        with run_lock.Lock(['run%d' % i for i in range(run_lock.RUNS)]): root = (fly64 if g64 else fly32)(o, name, ms, bad, a)
        after = save_guard.now(); d = [x + '\\' + f for x in before for f in set(before[x]) | set(after.get(x, {})) if before[x].get(f) != after.get(x, {}).get(f)]
        say('saves of the owner: %s' % ('CHANGED ' + ', '.join(d) if d else 'unchanged (%d files, MD5)' % sum(map(len, before.values()))))
        if d: bad.append('SAVES CHANGED: ' + ', '.join(d) + ' (save_guard.py list / back)')
        c = run_lock.changed(t0)
        if c and not playing(False): bad.append('written in the game folder of the owner: ' + ', '.join(c[:4]))
        pictures(root, bad)
    finally: k.__exit__()
    v = 'VERDICT %s %s: %s' % (name, 'NOT CLEAN' if bad else 'CLEAN', '; '.join(dict.fromkeys(bad)) or 'all flown, closed normally, saves unchanged; look at the pictures'); say(v)
    open(root + r'\flight.txt', 'a', encoding='utf-8').write(time.strftime('%H:%M:%S ') + v + '\n'); sys.exit(1 if bad else 0)
if __name__ == '__main__': main()
