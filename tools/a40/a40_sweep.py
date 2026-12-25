#!/usr/bin/env python3
"""a40_sweep.py LIST [options] - many headless flights AT ONCE on the A40 server (Wine 11 + DXVK on Xvfb; LOGIC ONLY: never judge fps or pictures).
Runs ON the A40 (python3, no pip). The default machine for logic-only count / profile flights (RETIRE census, K4 sweeps) since 23.12.2026.
a40_fly.sh flies one game at a time (flock, one prefix, one display, the package folder itself); this runner gives every parallel flight its own
SLOT: a copy of the package (BSP64, re-synced from the package before each flight, so user/ saves start equal), its own Wine prefix (drive_c/windows
hard-linked to one copy of bspgame/prefix on the slots' disk, registry copied), its own Xvfb display (:130 + slot), its own CPU set (taskset), the A40 GPU with the most free memory.
Game data and tools: G: = ~/bsp_farm/bspgame (game/ = the data, tools/probe.exe, tools/bsp_test.dll); the slot is H:.

LIST: one flight per line, '|' separated:  NAME | test.ini keys;... | boot.ini lines;... | probe steps (shell words)      (# = comment)
   e.g.  M_IJN12 | mission=IJN12;play=180;end=1 | | until:screen open:90 key:13 "until:signed in as:90" key:13 "until:MISSION start:900" "until:MISSION RESULT:1800"
   An empty test.ini field = no bsp_test.dll (menu walks). Steps: probe.exe (src/x64/package/probe.cpp): w:S key:VK[:MS] move:DX:DY click shot:NAME until:TEXT:S
Options:
   --pkg pkgs/NAME     package under bspgame (default pkgs/RETIRE_B2011); its logs_disk/boot/count_calls.txt is used with --count
   --count             count calls (count_calls.cpp): boot\\count_calls.txt of the package ("*" + addresses) -> calls.txt.gz per flight
                       (without it the file is "*" only, as a40_fly.sh does without A40_COUNT_KEEP)
   --jobs N            flights at once (default 16); --cpus K cores per flight (default 4; taskset, slot s gets cores s*K .. s*K+K-1)
   --out DIR           results (default ~/bsp_farm/sweep_YYYYMMDD): runs/NAME/{a40.txt,probe.txt,guest64.log.gz,engine.log.gz,calls.txt.gz}, sweep.tsv
   --slots DIR         slot folders (default /tmp/$USER_bsp/sweep_slots: the local NVMe, not the shared /E)
   --timeout S         per flight (default 2400); --only A,B  only these names; --shots keep the probe pictures
   --again             fly also what sweep.tsv of --out already has (default: a stopped sweep goes on; INFRA rows are flown again)
   --maxload L         no new flight while the 1-minute load is over L (default: number of CPU threads); other people use the A40 too
Guards (before every flight; waits up to 40 min, polling every 3 min, then the flight is INFRA): ~/bsp_farm/bin/disk_guard.sh check (if present,
   exit 0 = go), free space of --out >= 15 GB and of --slots >= 20 GB, MemAvailable >= 16 GB, a GPU with >= 6 GB free.
Verdict per flight (sweep.tsv): PASS (no STOP, no guest fault, every until: hit), STOP (a STOP line in guest64.log), UNTIL (an until: missed),
   FAULT (guest fault without STOP), NOCALLS (--count, clean, but no calls.txt), TIMEOUT, INFRA.  Everything runs under nice 19.
"""
import datetime, gzip, os, re, shlex, shutil, signal, subprocess, sys, threading, time, queue

HOME = os.path.expanduser('~'); F = HOME + '/bsp_farm'; B = F + '/bspgame'
WINE = F + '/wine11/wine-11.0-amd64/bin'


def opt(name, default=None, flag=False):
    a = sys.argv
    if name in a:
        i = a.index(name)
        if flag:
            del a[i]; return True
        v = a[i + 1]; del a[i:i + 2]; return v
    return default


PKG = opt('--pkg', 'pkgs/RETIRE_B2011'); COUNT = opt('--count', flag=True); JOBS = int(opt('--jobs', '16')); CPUS = int(opt('--cpus', '4'))
OUT = opt('--out', F + '/sweep_' + datetime.date.today().strftime('%Y%m%d')); SLOTS = opt('--slots', '/tmp/%s_bsp/sweep_slots' % __import__('getpass').getuser())
TIMEOUT = int(opt('--timeout', '2400')); ONLY = opt('--only'); SHOTS = opt('--shots', flag=True)
AGAIN = opt('--again', flag=True); MAXLOAD = float(opt('--maxload', str(os.cpu_count() or 8)))
if len(sys.argv) < 2:
    sys.exit(__doc__)
LIST = sys.argv[1]
lock = threading.Lock()


def log(*a):
    with lock:
        print(time.strftime('%H:%M:%S'), *a, flush=True)


def flights():
    r = []
    for l in open(LIST, encoding='utf-8'):
        if not l.strip() or l.lstrip().startswith('#'):
            continue
        p = [x.strip() for x in l.rstrip('\n').split('|', 3)]
        while len(p) < 4:
            p.append('')
        if not re.fullmatch(r'[A-Za-z0-9_.-]+', p[0]):
            sys.exit('bad flight name: %r' % p[0])
        r.append((p[0], p[1], p[2], shlex.split(p[3])))
    if ONLY:
        keep = set(ONLY.split(',')); r = [x for x in r if x[0] in keep]
    return r


def free_gb(path):
    s = os.statvfs(path); return s.f_bavail * s.f_frsize / 2 ** 30


def mem_gb():
    for l in open('/proc/meminfo'):
        if l.startswith('MemAvailable:'):
            return int(l.split()[1]) / 2 ** 20
    return 0


def gpus():
    """[(free MB, index, DRI_PRIME bus id)] best first"""
    try:
        o = subprocess.run(['nvidia-smi', '--query-gpu=index,pci.bus_id,memory.free', '--format=csv,noheader,nounits'], capture_output=True, text=True, timeout=60).stdout
    except Exception:
        return []
    r = []
    for l in o.splitlines():
        i, bus, fr = [x.strip() for x in l.split(',')]
        m = re.match(r'0*([0-9A-Fa-f]{4}):([0-9A-Fa-f]{2}):([0-9A-Fa-f]{2})\.(\d)$', bus)
        if m:
            r.append((int(fr), i, ('pci-%s_%s_%s_%s' % m.groups()).lower()))
    return sorted(r, reverse=True)


gpu_rr = [0]


def pick_gpu():
    g = [x for x in gpus() if x[0] >= 6000]
    if not g:
        return None
    with lock:   # spread the slots over the GPUs that have room (most free first)
        gpu_rr[0] += 1; return g[gpu_rr[0] % len(g)]


def guards():
    why = []
    dg = F + '/bin/disk_guard.sh'
    if os.path.exists(dg):
        r = subprocess.run(['bash', dg, 'check'], capture_output=True, text=True)
        if r.returncode != 0:
            why.append('disk_guard.sh: ' + (r.stdout + r.stderr).strip()[-200:])
    if free_gb(OUT) < 15:
        why.append('%s: %.0f GB free < 15' % (OUT, free_gb(OUT)))
    if free_gb(SLOTS) < 20:
        why.append('%s: %.0f GB free < 20' % (SLOTS, free_gb(SLOTS)))
    if os.getloadavg()[0] > MAXLOAD:
        why.append('load %.0f > %.0f' % (os.getloadavg()[0], MAXLOAD))
    if mem_gb() < 16:
        why.append('MemAvailable %.0f GB < 16' % mem_gb())
    return why


def wait_guards(name):
    for k in range(14):
        why = guards()
        if not why:
            return None
        log(name, 'waits (guard):', '; '.join(why))
        time.sleep(180)
    return '; '.join(why)


def sh(cmd, **kw):
    return subprocess.run(cmd, shell=True, executable='/bin/bash', **kw)


XV = {}


def xvfb_alive(disp):
    """our own Xvfb on :disp (the pid in /tmp/.X<disp>-lock is ours and alive)"""
    try:
        pid = int(open('/tmp/.X%d-lock' % disp).read().strip())
        return os.stat('/proc/%d' % pid).st_uid == os.getuid() and b'Xvfb' in open('/proc/%d/cmdline' % pid, 'rb').read()
    except Exception:
        return False


def make_slot(k):
    """slot k: prefix (once), Xvfb display, drive letters"""
    S = '%s/slot%02d' % (SLOTS, k); os.makedirs(S, exist_ok=True)
    pf = S + '/prefix'
    if not os.path.exists(pf + '/.slot_ok'):   # made whole or made again
        shutil.rmtree(pf, ignore_errors=True); os.makedirs(pf + '/drive_c')
        M = SLOTS + '/prefix_master'   # one copy of bspgame/prefix on the slots' disk (hard links cannot cross to /E), made once
        with lock:
            if not os.path.exists(M + '/.slot_ok'):
                shutil.rmtree(M, ignore_errors=True); sh('cp -a %s/prefix %s && rm -rf %s/dosdevices && touch %s/.slot_ok' % (shlex.quote(B), shlex.quote(M), shlex.quote(M), shlex.quote(M)), check=True)
        sh('cd %s && for x in *.reg .update-timestamp; do cp -a "$x" %s/; done && for d in drive_c/*; do if [ "$d" = drive_c/windows ]; then cp -al "$d" %s/drive_c/; else cp -a "$d" %s/drive_c/; fi; done'
           % (shlex.quote(M), shlex.quote(pf), shlex.quote(pf), shlex.quote(pf)), check=True)
        open(pf + '/.slot_ok', 'w').close()
    dd = pf + '/dosdevices'; os.makedirs(dd, exist_ok=True)
    for drv, tgt in (('c:', '../drive_c'), ('g:', B), ('h:', S), ('z:', '/')):
        p = dd + '/' + drv
        if os.path.islink(p) or os.path.exists(p):
            os.remove(p)
        os.symlink(tgt, p)
    disp = 130 + k
    if not xvfb_alive(disp):
        if os.path.exists('/tmp/.X%d-lock' % disp):
            sys.exit('display :%d is held by someone else: choose other slots' % disp)
        XV[disp] = subprocess.Popen(['nice', '-n19', 'Xvfb', ':%d' % disp, '-screen', '0', '1920x1080x24', '-nolisten', 'tcp'], stdout=open(S + '/xvfb.log', 'w'), stderr=subprocess.STDOUT, start_new_session=True)
        time.sleep(2)
    return S, disp


def crlf(lines):
    return ''.join(l.rstrip('\r') + '\r\n' for l in lines)


def summary(name, S, rc, sec, mission):
    L = S + '/BSP64/logs'; g = L + '/guest64.log'
    t = open(g, encoding='latin-1').read() if os.path.exists(g) else ''
    pr = open(S + '/out/probe.txt', encoding='latin-1').read() if os.path.exists(S + '/out/probe.txt') else ''
    stop = len(re.findall(r'STOP', t)); faults = t.count('guest fault'); k2 = t.count('K2_DEAD_CALL'); k4 = t.count('K4_COLD_CALL')
    miss = len(re.findall(r'until ".*": NO', pr)); res = re.findall(r'MISSION RESULT (\S+):', t)
    first = re.search(r'STOP: .*', t); stopline = first.group(0)[:160] if first else ''
    clean = re.search(r'clean: (\S+)', t[t.find('STOP:'):] if 'STOP:' in t else '')
    if not t:
        v = 'INFRA'    # the game never wrote guest64.log (wine did not start: wine_stdout.txt of the slot)
    elif rc == 124 or rc == 137:
        v = 'TIMEOUT'
    elif stop:
        v = 'STOP'
    elif miss:
        v = 'UNTIL'
    elif faults:
        v = 'FAULT'
    else:
        v = 'PASS'
    calls = os.path.exists(L + '/boot/calls.txt')
    if COUNT and not calls and v == 'PASS':
        v = 'NOCALLS'  # a clean flight that left no counts is no census flight
    return v, dict(rc=rc, sec=sec, lines=t.count('\n'), faults=faults, stop=stop, k2=k2, k4=k4, until_missed=miss, result=','.join(res),
                   calls=int(calls), stopline=stopline + (' | ' + clean.group(1) if clean else ''))


def end_launcher(prefix):
    """a menu walk goes on after its last step: probe.exe looks for the stop event under the game's pid, but runtime/quit.cpp names it by the start file's
    (G64_FIRST). The game also quits in order when its start file is gone, so end that one process: it must be ours, a .exe of this slot's prefix"""
    n = 0
    for p in os.listdir('/proc'):
        if not p.isdigit():
            continue
        try:
            if os.stat('/proc/' + p).st_uid != os.getuid():
                continue
            cmd = open('/proc/%s/cmdline' % p, 'rb').read()
            if b'Battlestations Pacific x64.exe' not in cmd or b'probe.exe' in cmd or b'paths.txt' in cmd:   # paths.txt = the game itself
                continue
            if ('WINEPREFIX=' + prefix).encode() in open('/proc/%s/environ' % p, 'rb').read().split(b'\0'):
                os.kill(int(p), signal.SIGKILL); n += 1
        except OSError:
            pass
    return n


def closed_in_order(L, prefix, most=45):
    """the game writes calls.txt while it closes (QUIT: ... in guest64.log): wait for its last line before wineserver -k.
    24.12: without this no menu walk had a calls.txt"""
    def closing():
        with open(L + '/guest64.log', 'rb') as f:
            f.seek(0, 2); f.seek(max(0, f.tell() - 20000)); return f.read()
    t = time.time(); asked = False
    while time.time() - t < most:
        try:
            z = closing()
        except OSError:
            return False
        if b'QUIT: ExitProcess' in z or b'QUIT: not finished' in z:
            return True
        if b'QUIT: code' not in z and not asked:
            asked = True
            if not end_launcher(prefix):
                return False
        time.sleep(1)
    return False


def fly(k, S, disp, f):
    name, tini, bini, steps = f
    why = wait_guards(name)
    if why:
        return 'INFRA', dict(why=why)
    g = pick_gpu()
    if not g:
        return 'INFRA', dict(why='no A40 with 6 GB free')
    P = B + '/' + PKG + '/BSP64'
    # the package, fresh (user/ saves equal at every start); logs is a real folder of the slot
    sh('nice -n19 rsync -a --delete --exclude=/logs --exclude=/logs_disk --exclude=/boot.ini --exclude=/bin/test %s/ %s/BSP64/' % (shlex.quote(P), shlex.quote(S)), check=True)
    Q = S + '/BSP64'; L = Q + '/logs'
    shutil.rmtree(L, ignore_errors=True); shutil.rmtree(S + '/out', ignore_errors=True); shutil.rmtree(Q + '/bin/test', ignore_errors=True)
    os.makedirs(L + '/boot/captures')
    base = P + '/boot.ini.base' if os.path.exists(P + '/boot.ini.base') else P + '/boot.ini'
    bl = [re.sub(r'^game=.*', r'game=G:\\game', x.rstrip('\r\n')) for x in open(base, encoding='utf-8-sig', errors='replace')]
    open(Q + '/boot.ini', 'w', encoding='utf-8', newline='').write(crlf(bl + ['', 'box=0'] + [x for x in bini.split(';') if x.strip()]))
    for x in ('capture_calls.txt', 'cpp_globals.txt'):
        if os.path.exists(P + '/logs_disk/boot/' + x):
            shutil.copy(P + '/logs_disk/boot/' + x, L + '/boot/')
    if COUNT:
        shutil.copy(P + '/logs_disk/boot/count_calls.txt', L + '/boot/count_calls.txt')
    else:
        open(L + '/boot/count_calls.txt', 'w', newline='').write('*\r\n')
    if tini:
        os.makedirs(Q + '/bin/test'); shutil.copy(B + '/tools/bsp_test.dll', Q + '/bin/test/')
        open(Q + '/bin/test/test.ini', 'w', newline='').write(crlf(['enabled=1'] + [x for x in tini.split(';') if x.strip()]))
    env = dict(os.environ, PATH=WINE + ':' + os.environ['PATH'], WINEPREFIX=S + '/prefix', WINEDEBUG='-all', DXVK_HUD='0', DXVK_LOG_PATH=S,
               WINEDLLOVERRIDES='d3dcompiler_47=n;d3d11,dxgi,d3d10core=n,b;winemenubuilder.exe=d;mscoree,mshtml=', DISPLAY=':%d' % disp,
               DRI_PRIME=g[2], MESA_VK_DEVICE_SELECT_FORCE_DEFAULT_DEVICE='1')
    cpus = '%d-%d' % (k * CPUS, k * CPUS + CPUS - 1)
    cmd = ['timeout', '-k', '30', str(TIMEOUT), 'nice', '-n19', 'taskset', '-c', cpus, 'wine', 'G:\\tools\\probe.exe', 'H:\\BSP64\\Battlestations Pacific x64.exe', 'H:\\out'] + steps
    log('%s start: slot %d, display :%d, GPU %s (%d MB free), cpus %s' % (name, k, disp, g[1], g[0], cpus))
    t0 = time.time()
    with open(S + '/wine_stdout.txt', 'w') as o:
        rc = subprocess.run(cmd, env=env, stdout=o, stderr=subprocess.STDOUT, cwd=S).returncode
    sec = int(time.time() - t0)
    if rc not in (124, 137):
        closed_in_order(L, S + '/prefix')
    subprocess.run(['wineserver', '-k'], env=env, capture_output=True); time.sleep(2)
    v, d = summary(name, S, rc, sec, bool(tini))
    R = OUT + '/runs/' + name; shutil.rmtree(R, ignore_errors=True); os.makedirs(R)
    for src, dst in ((L + '/guest64.log', 'guest64.log.gz'), (L + '/engine.log', 'engine.log.gz'), (L + '/boot/calls.txt', 'calls.txt.gz')):
        if os.path.exists(src):
            with open(src, 'rb') as a, gzip.open(R + '/' + dst, 'wb', 6) as b:
                shutil.copyfileobj(a, b)
    for x in ('probe.txt',):
        if os.path.exists(S + '/out/' + x):
            shutil.copy(S + '/out/' + x, R)
    if tini:
        shutil.copy(Q + '/bin/test/test.ini', R)
    if SHOTS and os.path.isdir(S + '/out'):
        for x in os.listdir(S + '/out'):
            if x.endswith('.jpg'):
                shutil.copy(S + '/out/' + x, R)
    open(R + '/LABEL.txt', 'w').write('Wine/DXVK - logic only: never judge fps or pictures of this run, never compare its images with the Lenovo\n')
    open(R + '/a40.txt', 'w').write('%s %s package %s, slot %d, GPU %s, cpus %s, steps: %s\n%s\n' % (name, v, PKG, k, g[1], cpus, ' '.join(shlex.quote(s) for s in steps), d))
    log('%s %s after %d s: %s' % (name, v, sec, d))
    return v, d


def main():
    fl = flights(); os.makedirs(OUT + '/runs', exist_ok=True); os.makedirs(SLOTS, exist_ok=True); tsv = OUT + '/sweep.tsv'
    if os.path.exists(tsv) and not AGAIN:
        done = {l.split('\t')[0]: l.split('\t')[1] for l in open(tsv) if l.count('\t') > 1}
        fl = [f for f in fl if done.get(f[0], 'INFRA') == 'INFRA']
    if not fl:
        log('sweep: nothing left to fly'); return
    if COUNT and not os.path.exists(B + '/' + PKG + '/BSP64/logs_disk/boot/count_calls.txt'):
        sys.exit('--count: no %s/BSP64/logs_disk/boot/count_calls.txt' % PKG)
    jobs = min(JOBS, len(fl), max(1, (os.cpu_count() or 8) // CPUS))
    log('sweep: %d flights, %d at once, package %s, count %s, out %s, slots %s' % (len(fl), jobs, PKG, bool(COUNT), OUT, SLOTS))
    if not os.path.exists(tsv):
        open(tsv, 'w').write('name\tverdict\tsec\trc\tguest_lines\tfaults\tstop\tk2_dead\tk4_cold\tuntil_missed\tresult\tcalls\tstop_line\n')
    work = queue.Queue()
    for f in fl:
        work.put(f)

    def worker(k):
        S, disp = make_slot(k)
        while True:
            try:
                f = work.get_nowait()
            except queue.Empty:
                break
            try:
                v, d = fly(k, S, disp, f)
            except Exception as e:
                v, d = 'INFRA', dict(why=repr(e)[:200])
            with lock:
                open(tsv, 'a').write('\t'.join(str(x) for x in (f[0], v, d.get('sec', ''), d.get('rc', ''), d.get('lines', ''), d.get('faults', ''), d.get('stop', ''),
                                     d.get('k2', ''), d.get('k4', ''), d.get('until_missed', ''), d.get('result', ''), d.get('calls', ''), d.get('stopline', d.get('why', '')))) + '\n')
        if disp in XV:
            XV[disp].terminate()
    th = [threading.Thread(target=worker, args=(k,)) for k in range(jobs)]
    for i, t in enumerate(th):
        t.start(); time.sleep(5)    # staggered starts: not all games load at once
    for t in th:
        t.join()
    log('sweep done:', tsv)


if __name__ == '__main__':
    main()
