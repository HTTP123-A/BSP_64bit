#!/usr/bin/env python3
"""lx_sweep_a40.py - every mission headless on the A40 with a RELEASE Linux package (a lane's pkg folder), a few at once.
   python3 -I lx_sweep_a40.py TAG PKG DATA PLAY_S LIST OUT [JOBS]     flies (missions that have an rc.txt already are kept: start it again to go on)
   python3 -I lx_sweep_a40.py --table OUT/TAG LIST                    results.tsv again from the logs
   python3 -I lx_sweep_a40.py --plant                                 the judge against planted logs; the last line is 'JUDGE PASS'
Sister of memguard's asan_sweep_a40.py (same bsp.sh, options, data and mission list), without the sanitizers and with what a release sweep needs: how far
each mission came, its Lua errors and its frame times. xvfb-run -a -n 200 (never :99), nice 19, 8 CPUs for each flight.
A flight: title -> mission start -> loaded -> PLAY_S s of game time -> EndScene (the pause menu's way out) -> debrief -> menu -> exit 0.
The card is chosen for each flight: the lowest load, one step worse for each flight of ours on it, and 8 GB must stay free (shared server).
OUT/jobs.txt (a number up to JOBS) is read before each start: fewer flights at once while other work needs the slots.
LX_SPEED=2: the game clock runs twice as fast (a second sweep of a program that already flew all missions at speed 1; its frame times are not comparable).
LX_OVERLAY=DIR: a data layer laid over DATA (copied into each flight's save folder, which the game reads first).
Files: OUT/TAG/MISSION/ (out.txt, run/guest64.log, run/engine.log, rc.txt, meta.txt); OUT/TAG/results.tsv, written after each flight.
verdict: OK | LUA (played to the end, but Lua errors) | LOST (the script ended it, the game asks "restart mission?") | CRASH | STOP_LUA | STOP | HANG |
         NO_UNIT (the player had no unit in any frame: a player could do nothing there; 25.12: 4 missions) | EXIT (gone without a STOP) | NOT_IN_TREE | RUNNING
stage:   none < title < start < loaded < played < result < menu (debrief done, back at the menu) < end"""
import os, re, signal, subprocess, sys, tempfile, threading, time
STALL = 240                                                           # s without a new log line = HANG
COLS = 'mission verdict stage game_s wall_s load_s ms_mean ms_worst10s ms_longest entities unit_pct maps_max lua_errors first_fault first_lua gpu'.split()
OPTIONS = 'Language englishauthentic|Fullscreen 0|Resolution 640 360|Vsync 0|ShaderModel 2|Antialias 0|Clouds 1|Foliage 1|Shadow 1|Reflection 1|TextureDetail 2|ObjectDetail 2|SoundEnabled 1|Firewall 0|HardwareReported 1|'
STAMP = re.compile(r'^\d{4}-\d\d-\d\d [\d:,]+ INFO \[engine\] ')


def read(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''


def size(p):
    try: return os.stat(p).st_size
    except OSError: return 0


def lua_errors(e):
    """{text: times} of the Lua errors in an engine.log: the game's handler writes the message, then a stamped line with 'stack traceback:' and the frames"""
    out, L = {}, e.split('\n')
    for i, l in enumerate(L):
        if 'stack traceback:' not in l: continue
        msg = STAMP.sub('', L[i - 1]).strip() if i and STAMP.match(L[i - 1]) else ''; at = ''
        for f in L[i + 1:i + 12]:
            if STAMP.match(f): break
            m = re.search(r'\[string "([^"]+)"\]:(\d+): in function (?:\'([^\']*)\')?', f)
            if m and (not at or at.startswith('commandhelpers')): at = '%s:%s%s' % (re.split(r'[\\/]', m[1])[-1], m[2], ' ' + m[3] if m[3] else '')      # the first frame that is not a helper names the script
        msg = re.sub(r'\[string "([^"]+)"\]', lambda m: re.split(r'[\\/]', m[1])[-1], msg)
        k = (msg or 'stack traceback') + (' <- ' + at if at else ''); out[k] = out.get(k, 0) + 1
    return out


def verdict(d):
    g = read(d + '/run/guest64.log'); t = read(d + '/out.txt') + '\n' + g; e = read(d + '/run/engine.log'); rc = read(d + '/rc.txt')
    meta = dict(l.split('=', 1) for l in read(d + '/meta.txt').split('\n') if '=' in l); x = dict.fromkeys(COLS, ''); x['mission'] = os.path.basename(d.rstrip('/'))
    x['gpu'] = meta.get('gpu', ''); x['maps_max'] = meta.get('maps', '')
    w = re.search(r'sec=(\d+)', rc); x['wall_s'] = w[1] if w else ''; code = re.search(r'rc=(-?\d+)', rc); code = code[1] if code else ''
    steps = [('title', r'MISSION game state -1 -> '), ('start', r'MISSION start '), ('loaded', r'MISSION loaded: '), ('played', r'MISSION played |MISSION RESULT '), ('result', r'MISSION RESULT '),
             ('menu', r'MISSION back at the menu'), ('end', r'MISSION all missions done')]
    x['stage'] = 'none'
    for n, p in steps:
        if re.search(p, t): x['stage'] = n
    if re.search(r'MISSION \S+ is not in the mission tree', t): x['stage'] = 'title'
    a, b = re.search(r'\[\s*([\d.]+) t\d+\] MISSION start ', t), re.search(r'\[\s*([\d.]+) t\d+\] MISSION loaded: ', t)
    if a and b: x['load_s'] = '%.1f' % (float(b[1]) - float(a[1]))
    pl = re.findall(r'MISSION played ([\d.]+) s game time', t); x['game_s'] = pl[-1] if pl else ''
    r = re.search(r'MISSION RESULT \S+: (\d+) s game time in (\d+) s real, \d+ frames, frame time mean ([\d.]+) ms, worst 10 s ([\d.]+) ms, longest frame (\d+) ms, entities now \d+, most (\d+)', t)
    alive = re.search(r'MISSION RESULT [^\n]*player unit alive in (\d+) %', t); x['unit_pct'] = alive[1] if alive else ''
    if r: x.update(game_s=r[1], ms_mean=r[3], ms_worst10s=r[4], ms_longest=r[5], entities=r[6])
    lua = lua_errors(e); x['lua_errors'] = sum(lua.values()); x['first_lua'] = '; '.join('%s (x%d)' % z for z in list(lua.items())[:3])[:500]
    s = re.search(r'STOP: ([^\n]*)', t); f = re.search(r'guest fault [^\n]*', t); clock = re.search(r'KUSER_SHARED_DATA: [^\n]*', t); sig = re.search(r'(?:SIGSEGV|SIGABRT|SIGBUS|SIGILL|SIGFPE|Segmentation fault|terminate called|core dumped)[^\n]*', t)
    fault = '; '.join(z[0][:200] for z in (s, f, sig, clock) if z)
    prompt = re.search(r'MISSION prompt open at ([\d.]+) s', t)
    if os.path.exists(d + '/HANG'): v = 'LOST' if prompt and not (s or f) else 'HANG'
    elif s and re.search(r'\blua\b|\.lua', s[1], re.I) and 'code C0' not in s[1]: v = 'STOP_LUA'
    elif f or sig or (s and 'code C0' in s[1]): v = 'CRASH'
    elif s: v = 'STOP'
    elif re.search(r'is not in the mission tree', t): v = 'NOT_IN_TREE'
    elif not rc: v = 'RUNNING'
    elif clock: v = 'NO_CLOCK'                                         # the game's clock page was taken: it flies on, with a clock that stands still
    elif x['stage'] == 'end' and r and code == '0': v = 'LUA' if x['lua_errors'] else 'OK' if x['unit_pct'] not in ('', '0') else 'NO_UNIT'
    elif prompt: v = 'LOST'
    else: v = 'EXIT'; fault = 'rc %s at stage %s: %s' % (code, x['stage'], (t.strip().split('\n') or [''])[-1][:160])
    x['verdict'] = v; x['first_fault'] = fault or ('the player had a unit in %s %% of the frames' % (x['unit_pct'] or '?') if v == 'NO_UNIT' else '') or ('mission lost at %s s, "restart mission?" is open' % prompt[1] if v == 'LOST' else '')
    return {k: re.sub(r'[\t\r\n]+', ' ', str(z)) for k, z in x.items()}


def table(D, ids):
    rows = [verdict(D + '/' + m) for m in ids if os.path.isdir(D + '/' + m)]
    with open(D + '/results.tmp', 'w') as o: o.write('\n'.join(['\t'.join(COLS)] + ['\t'.join(r[c] for c in COLS) for r in rows]) + '\n')
    os.replace(D + '/results.tmp', D + '/results.tsv')
    n = {}
    for r in rows: n[r['verdict']] = n.get(r['verdict'], 0) + 1
    return n


def cards():
    q = subprocess.run(['nvidia-smi', '--query-gpu=index,uuid,utilization.gpu,memory.free', '--format=csv,noheader,nounits'], capture_output=True, text=True).stdout
    return [(c[0], c[1].replace('GPU-', '').replace('-', ''), int(c[2]), int(c[3])) for c in ([y.strip() for y in l.split(',')] for l in q.splitlines())]


def pick(ours):
    s = {}
    for _ in range(4):                                                # one sample of the load says little
        for i, u, load, free in cards(): z = s.setdefault(i, [u, 0, free]); z[1] += load / 4; z[2] = min(z[2], free)
        time.sleep(0.4)
    ok = [(z[1] + 25 * ours.count(i), i, z[0]) for i, z in s.items() if z[2] > 11000]      # a flight takes 2 to 3 GB
    return min(ok)[1:] if ok else (None, None)


def maps(pg):                                                         # most memory mappings of the flight's game process (Linux ends it at 65530)
    n = 0
    for p in os.listdir('/proc'):
        if p.isdigit():
            try:
                if open('/proc/%s/comm' % p).read().startswith('bsp_native') and os.getsid(int(p)) == pg: n = max(n, open('/proc/%s/maps' % p).read().count('\n'))
            except OSError: pass
    return n


def sweep(tag, pkg, data, play, lst, out, jobs=6):
    D = os.path.join(out, tag); os.makedirs(D, exist_ok=True); ids = [l.split()[0] for l in open(lst) if l.strip() and l[0] != '#']; T = int(play); jobs = int(jobs)
    lock = threading.Lock(); slots = list(range(jobs)); on = {}

    def fly(m, slot, gpu, uuid):
        d = D + '/' + m; subprocess.run(['rm', '-rf', d]); u = d + '/save/user_folders/csidl_5/Battlestations-Pacific'; os.makedirs(d + '/run'); os.makedirs(u)
        if os.environ.get('LX_OVERLAY'): subprocess.run(['cp', '-r', os.environ['LX_OVERLAY'] + '/.', d + '/save/'], check=True)
        open(u + '/options.txt', 'w', newline='').write(OPTIONS.replace('|', '\r\n'))
        env = {k: v for k, v in os.environ.items() if k not in ('G64_GUEST', 'G64_INI', 'G64_BASE', 'G64_OVERLAY', 'G64_D3D9_INI', 'DISPLAY', 'WAYLAND_DISPLAY')}
        env.update(BSP_GAME_DIR=data, BSP_OFFSCREEN='1', SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='x11', VK_ICD_FILENAMES='/usr/share/vulkan/icd.d/nvidia_icd.json', DXVK_FILTER_DEVICE_UUID=uuid,
                   DXVK_LOG_LEVEL='warn', DXVK_LOG_PATH=d, CUDA_VISIBLE_DEVICES='', G64_LIVE_window='0', G64_LIVE_films='0', G64_LIVE_sound='0', XDG_DATA_HOME=d + '/state', BSP_RUN_DIR=d + '/run',
                   BSP_SAVE_DIR=d + '/save', G64_LIMIT=str(T * 5 + 600), G64_ARGS='skipLogos', G64_TEST='mission=%s;play=%d;end=1%s' % (m, T, ';speed=%s' % os.environ['LX_SPEED'] if os.environ.get('LX_SPEED') else ''))
        c = slot * 8 % (os.cpu_count() or 8); t0 = time.time(); most = 0
        cmd = ['nice', '-n', '19', 'taskset', '-c', '%d-%d' % (c, c + 7), 'timeout', '-k', '20', str(T * 5 + 900), 'xvfb-run', '-a', '-n', '200', '-s', '-screen 0 1280x720x24', pkg + '/bsp.sh']
        with open(d + '/out.txt', 'wb') as o: p = subprocess.Popen(cmd, env=env, stdout=o, stderr=subprocess.STDOUT, start_new_session=True, stdin=subprocess.DEVNULL)
        last, tl = -1, time.time()
        while p.poll() is None:
            time.sleep(3); s = size(d + '/out.txt') + size(d + '/run/guest64.log'); most = max(most, maps(p.pid)); open(d + '/meta.txt', 'w').write('gpu=%s\nmaps=%d\n' % (gpu, most))
            if s != last: last, tl = s, time.time()
            elif time.time() - tl > STALL:
                open(d + '/HANG', 'w').write('no log line for %d s\n' % STALL)
                try: os.killpg(p.pid, signal.SIGTERM); time.sleep(4); os.killpg(p.pid, signal.SIGKILL)      # the flight's own session only
                except ProcessLookupError: pass
                p.wait(); break
        open(d + '/rc.txt', 'w').write('rc=%s sec=%d\n' % (p.returncode, time.time() - t0)); v = verdict(d)
        with lock:
            on.pop(m, None); slots.append(slot); slots.sort(); n = table(D, ids)
            print(time.strftime('%H:%M:%S'), tag, m, v['verdict'], v['stage'], 'ms', v['ms_mean'], v['first_fault'][:120], v['first_lua'][:120], '|', n, flush=True)

    todo = [m for m in ids if not os.path.exists(D + '/' + m + '/rc.txt')]; print(time.strftime('%H:%M:%S'), 'sweep', tag, len(todo), 'of', len(ids), 'missions,', jobs, 'at once', flush=True)
    while todo or on:
        try: now = min(jobs, int(read(out + '/jobs.txt')))
        except ValueError: now = jobs
        with lock: free = slots.pop(0) if slots and todo and len(on) < now else None
        if free is None: time.sleep(2); continue
        gpu, uuid = pick([g for g in on.values()])
        if gpu is None:
            with lock: slots.append(free)
            print(time.strftime('%H:%M:%S'), 'no card has 11 GB free: waiting', flush=True); time.sleep(30); continue
        m = todo.pop(0); on[m] = gpu; threading.Thread(target=fly, args=(m, free, gpu, uuid), daemon=True).start(); time.sleep(4)
    print(time.strftime('%H:%M:%S'), tag, 'all done', table(D, ids), flush=True)


GOOD = """[    9.0 t1] MISSION game state -1 -> 2  (clock 0.000)
[   10.000 t1] MISSION start X1 (3:4) universe/Scenes/x.scn
[   30.500 t1] MISSION loaded: id X1
[   40.0 t1] MISSION played 10.0 s game time, 297 frames, 10.1 s real, 29.4 frames/s
[  120.0 t1] MISSION RESULT X1: 90 s game time in 91 s real, 4000 frames, frame time mean 21.5 ms, worst 10 s 30.1 ms, longest frame 300 ms, entities now 9, most 12, player unit alive in 100 %
[  125.0 t1] MISSION back at the menu
[  126.0 t1] MISSION all missions done, 120 frames of the menu after the last one: end of the test
"""


def plant():
    cut = lambda n: ''.join(GOOD.splitlines(True)[:n]); C5 = '[ 28.8 t1] STOP: UnhandledExceptionFilter: code C0000005 at 0000C0DE\n'
    st_ = '2026-12-24 03:26:03,799 INFO [engine] '; tb = st_ + '[string "scripts/global/commandhelpers.lua"]:1588: bad argument #1\n' + st_ + '"<Function>""stack traceback:\n\t[C]: ?\n\t[string "scripts/global/commandhelpers.lua"]:1588: in function \'h\'\n\t[string "Scripts/missions/USN\\a.lua"]:920: in function \'think\'"\n'
    # name, guest log, engine log, rc, HANG file, wanted verdict, stage, Lua errors
    cases = [('no unit for the player', GOOD.replace('alive in 100 %', 'alive in 0 %'), '', '0', 0, 'NO_UNIT', 'end', '0'), ('no word about the unit', GOOD.replace('player unit alive', '?'), '', '0', 0, 'NO_UNIT', 'end', '0'), ('clean flight', GOOD, '', '0', 0, 'OK', 'end', '0'), ('sound errors are no Lua errors', GOOD, 'ERROR: SOUND NOT FOUND:click_01.fsb\n', '0', 0, 'OK', 'end', '0'),
             ('Lua error, played on', GOOD, tb, '0', 0, 'LUA', 'end', '1'), ('the same Lua error twice', GOOD, tb * 2, '0', 0, 'LUA', 'end', '2'), ('traceback alone', GOOD, 'stack traceback:\n', '0', 0, 'LUA', 'end', '1'),
             ('crash while loading', cut(2) + C5, '', '3', 0, 'CRASH', 'start', '0'), ('fault in the debrief', cut(5) + '[ 1 t1] guest fault C0000005 at address 00000008, host 1\n', '', '3', 0, 'CRASH', 'result', '0'),
             ('host signal', cut(4) + 'Segmentation fault (core dumped)\n', '', '139', 0, 'CRASH', 'played', '0'), ('STOP by Lua', cut(4) + '[ 1 t1] STOP: Lua error in a.lua\n', '', '3', 0, 'STOP_LUA', 'played', '0'),
             ('other STOP', cut(3) + '[ 1 t1] STOP: import missing\n', '', '3', 0, 'STOP', 'loaded', '0'), ('silent exit in the debrief', cut(5), '', '0', 0, 'EXIT', 'result', '0'), ('bad exit code', GOOD, '', '1', 0, 'EXIT', 'end', '0'),
             ('hang', cut(4), '', '-15', 1, 'HANG', 'played', '0'), ('hang with a fault', cut(4) + C5, '', '-9', 1, 'HANG', 'played', '0'),
             ('lost', cut(4) + '[ 60.0 t1] MISSION prompt open at 47.7 s (frame 9): the mission waits for an answer\n', '', '124', 0, 'LOST', 'played', '0'),
             ('not in the tree', cut(1) + '[ 1 t1] MISSION X1 is not in the mission tree: A B\n', '', '0', 0, 'NOT_IN_TREE', 'title', '0'), ('still flying', cut(3), '', None, 0, 'RUNNING', 'loaded', '0'),
             ('no clock page', '[ 0.0 t1] KUSER_SHARED_DATA: 7FFE0000 not free\n' + GOOD, '', '0', 0, 'NO_CLOCK', 'end', '0')]
    bad = 0
    for n, g, e, rc, hang, v, st, lu in cases:
        with tempfile.TemporaryDirectory() as d:
            os.makedirs(d + '/run'); open(d + '/run/guest64.log', 'w').write(g); open(d + '/run/engine.log', 'w').write(e); open(d + '/out.txt', 'w').write(g)
            if rc is not None: open(d + '/rc.txt', 'w').write('rc=%s sec=150\n' % rc)
            if hang: open(d + '/HANG', 'w').write('x')
            r = verdict(d); ok = (r['verdict'], r['stage'], r['lua_errors']) == (v, st, lu); bad += not ok
            print('ok  ' if ok else 'FAIL', n, '->', r['verdict'], r['stage'], r['lua_errors'], '' if ok else '(wanted %s %s %s)' % (v, st, lu))
            if n == 'Lua error, played on' and r['first_lua'] != 'commandhelpers.lua:1588: bad argument #1 <- a.lua:920 think (x1)': bad += 1; print('FAIL text', r['first_lua'])
            if n == 'clean flight' and (r['ms_mean'], r['ms_worst10s'], r['ms_longest'], r['load_s'], r['entities']) != ('21.5', '30.1', '300', '20.5', '12'): bad += 1; print('FAIL numbers', r)
    print('JUDGE FAIL %d' % bad if bad else 'JUDGE PASS (%d cases)' % len(cases)); return 1 if bad else 0


if __name__ == '__main__':
    a = sys.argv[1:]
    if a[:1] == ['--plant']: sys.exit(plant())
    if a[:1] == ['--table'] and len(a) == 3: print(table(a[1].rstrip('/'), [l.split()[0] for l in open(a[2]) if l.strip() and l[0] != '#'])); sys.exit(0)
    if len(a) < 6: print(__doc__); sys.exit(2)
    sweep(*a[:7])
