#!/usr/bin/env python3
"""fly_all.py [ID ..] [--slots 2] [--before] [--fault] [--again] [--runs N] - ON the A40: every mission of the layer "altmis" flies by itself (hidden) and is judged. Exit 1 when one FAILs.
  ALT_PKG=dir       the game package (default: the T4 train); ALT_OVERLAY=dir  the data layers over ALT_DATA (default gamedata_t4), with altmis in them
  ALT_WHO=name      folders ~/bsp_ci/altitude2/NAME (this file, altmis_log.lua, autoplay.lua of tools/balance) and /dev/shm/altitude2/NAME (runs)
  --before          the same flights WITHOUT ALT_OVERLAY: the numbers to compare with, nothing about the heights is judged; the verdicts go to results/ID.before.txt
  --fault           planted fault: the scripts get the old height back (every order of the layer x 0.5) and one Lua error; every mission must FAIL, exit 0 when all do
  --again           fly missions that have a verdict already
  --runs N          N flights of each mission (results ID.txt, ID.2.txt ..): fights end differently each time
Judged for each mission (JOBS below): no engine stop, no Lua error (more than the mission has without the layer: errs), the bombers fly at the planned height
(half of them or more within 200 m while they carry bombs), enough squadrons drop, and the mission ends as it did before the layer, or gets as far.
--old-package: a package without own/planes/ceilings.cpp (all planes sink to 1500 m) gets a planeglobals.lua with 3250; otherwise the game's own ceilings by class are flown.
Speaks for the player: autoplay.lua (its two parties are swapped for a US mission). results/ID.txt: one verdict line, then the lines of the flight."""
import fcntl, os, re, shutil, signal, subprocess, sys, threading, time
WHO = os.environ.get('ALT_WHO', 'missions'); R = '/dev/shm/altitude2/' + WHO; H = os.path.expanduser('~/bsp_ci/altitude2/' + WHO); T2 = '/dev/shm/t2home/bsp_ci'
G = os.environ.get('ALT_DATA', T2 + '/gamedata_t4'); PK = os.environ.get('ALT_PKG', T2 + '/agents/t4lx/pkg'); OV = os.environ.get('ALT_OVERLAY', '')
FIGHT = 'tick = function(t) ALTMFighters(%s, %s) end'
US, JP = FIGHT % ('PARTY_ALLIED', 'PARTY_JAPANESE'), FIGHT % ('PARTY_JAPANESE', 'PARTY_ALLIED')
# side = the player's; cls = class ids of the bombers, foe = their side; y = planned height; drops = least number of squadrons that drop; play = game seconds; ends = results that are right, least = seconds a lost mission has to last;
# since = the heights count from there; until = the part with the bombers is over when the log has this (result 'part'); errs = Lua errors the mission has without the layer
JOBS = {
    'USN05': dict(script='usn/usn_5_midway.lua', side='US', cls=[116], foe='US', y=2250, drops=0, play=300, ends=('part',), until=r'ALTM GONE t=\d+ id=\S+ class=116',
                  bal='tick = function(t) if t >= 40 and not BAL.film then BAL.film = true; luaPh1FadeOut() end end'),
    # BSM04 drops=0: five B-17s start and the Zeros leave another number each time. With 4 or 5 left the squadron circles over the airfield before it bombs, with 1 to 3 it
    # drops on the first pass: the released game without the layer does the same (25.12: 0 drops in 2 flights with 5 left, 1 in each of 2 flights with 2 left)
    # 'lost': nobody flies the escort here, so the Zeros sometimes get all five: 1 of 6 flights of the released game (t=159), 2 of 15 with the layer (t=165, 229)
    'BSM04': dict(script='bsm/bsm_04_vengance_at_luzon.lua', side='US', cls=[116], foe='US', y=2250, drops=0, play=600, ends=('part', 'won', 'lost'), least=150, until=r'ALTM GONE t=\d+ id=\S+ class=116|p2=OK',
                  bal='tick = function(t) SetInvincible(Mission.Donald, 0.5); ALTMFighters(PARTY_ALLIED, PARTY_JAPANESE) end'),       # the player's own plane: nobody flies it here, so it may not end the mission
    'BSM08': dict(script='bsm/bsm_08_strike_on_tulagi.lua', side='US', cls=[116], foe='US', y=2250, drops=1, play=600, ends=('part', 'won'), until=r'ALTM GONE t=\d+ id=\S+ class=116', bal=US),
    'CHG05': dict(script='chg/chg_5_tulagi.lua', side='JP', cls=[116], foe='US', y=2250, drops=0, play=1500, ends=('won', 'lost', 'part'), least=500, until=r'p1=OK', bal=JP + ', fighters = {150}, bombers = {158}'),
    'USN18': dict(script='COTP-USN/PRCPUS/prcp_13_iwojima.lua', side='US', cls=[117], foe='US', y=2750, drops=1, play=700, ends=('part',), until=r'p1=OK', bal=US),
    'PRCP08': dict(script='COTP-USN/usn_12_indochina.lua', side='US', cls=[117], foe='US', y=2750, drops=0, play=420, ends=('part',), until=r'p2=OK',
                   bal='tick = function(t) if t >= 40 and not BAL.film then BAL.film = true; luaUS12Primary1CompleteDelay() end; ALTMFighters(PARTY_ALLIED, PARTY_JAPANESE) end'),
    'USNOS': dict(script='COTP-USN/us_osumi.lua', side='US', cls=[340], foe='US', y=2750, drops=1, play=300, ends=('won',),
                  bal='tick = function(t) if t >= 60 and not BAL.film then BAL.film = true; Mission.EndMission = false; luaBombFadeOut() end end'),
    'IJN29': dict(script='ijn/ijn_29_hawaii.lua', side='JP', cls=[117], foe='US', y=2750, drops=1, play=700, ends=('part', 'won', 'lost', 'timeout'), until=r'p3=OK', bal=JP + ', fighters = {312}, bombers = {}'),
    'IJN30': dict(script='ijn/ijn_30_finale.lua', side='JP', cls=[117], foe='US', y=2750, drops=1, play=900, ends=('part', 'won', 'lost', 'timeout'), until=r'p1=OK', bal=JP + ', fighters = {341}, bombers = {341}'),
    'IJN23': dict(script='ijn/ijn_23_def_fiji.lua', side='JP', cls=[116], foe='US', y=2250, drops=1, play=700, ends=('part', 'timeout'), until=r'p1=OK', bal=JP),
    'IJN24': dict(script='ijn/ijn_24_def_gaud.lua', side='JP', cls=[116], foe='US', y=2250, drops=0, play=300, ends=('won',),
                  bal='tick = function(t) if t >= 60 and not BAL.film then BAL.film = true; luaFinal() end end'),
    # JM08: without the layer too the four squadrons circle over the headquarters and keep their bombs; it is lost when the B-25s and dive bombers get the headquarters, nobody launches the player's planes here
    'JM08': dict(script='COTP-IJN/PRCPIJN/prcpjm08.lua', side='JP', cls=[116], foe='US', y=2250, drops=0, play=1000, ends=('part', 'timeout', 'lost'), least=600, until=r'p3=OK',
                 bal='tick = function(t) if t >= 60 and not BAL.film then BAL.film = true; PreparePhase2() end; ALTMFighters(PARTY_JAPANESE, PARTY_ALLIED) end'),
    'JM16': dict(script='COTP-IJN/PRCPIJN/jm14.lua', side='JP', cls=[117], foe='US', y=2750, drops=0, play=2400, ends=('timeout', 'part', 'won', 'lost'), until=r'ALTM DROP',
                 bal='tick = function(t) if t >= 60 and not BAL.film then BAL.film = true; Kill(Mission.EttolFuggHogyKuldERepulotAzUSACarrier, true) end; ALTMFighters(PARTY_JAPANESE, PARTY_ALLIED) end'),   # they start when this carrier is sunk
    'IJN02': dict(script='ijn/ijn_2_force.lua', side='JP', cls=[166], foe='JP', y=1750, drops=1, play=1500, ends=('part', 'won', 'timeout'), until=r'p1=OK', bal=JP),
    'JM02': dict(script='COTP-IJN/PRCPIJN/prcpjm02.lua', side='JP', cls=[167], foe='JP', y=1750, drops=0, play=1800, ends=('won', 'lost', 'timeout'), least=1200, since=r'p3=A', bal=JP),   # without the layer too the bombers under the computer circle over the moving ships and keep their bombs, and Force Z escapes
}
ERR = re.compile(r'BAL ERROR|ALTM ERROR|stack traceback:|attempt to (?:call|index|compare|perform|concatenate)|bad argument #')
OPT = 'Language englishauthentic|Fullscreen 0|Resolution %s %s|Vsync 0|ShaderModel 2|Antialias 0|Clouds 1|Foliage 1|Shadow 1|Reflection 1|TextureDetail 2|ObjectDetail 2|SoundEnabled 0|Firewall 0|HardwareReported 1|'
LOADMAX = float(os.environ.get('LOADMAX', 200)); lock = threading.Lock(); last = [0.0]


def read(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''


class Token:                                             # at most 6 flights of all altitude2 helpers together; a killed runner frees its token by itself
    def __enter__(self):
        d = '/dev/shm/altitude2/slots'; os.makedirs(d, exist_ok=True)
        while True:
            for i in range(6):
                f = open('%s/%d' % (d, i), 'w')
                try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); self.f = f; return i
                except OSError: f.close()
            time.sleep(0.2)                              # the others take a free slot at once again
    def __exit__(self, *a): self.f.close()


def card():
    q = subprocess.run(['nvidia-smi', '--query-gpu=uuid,memory.free', '--format=csv,noheader,nounits'], capture_output=True, text=True).stdout
    m, u = max((int(f), u) for u, f in [[y.strip() for y in l.split(',')] for l in q.splitlines() if ',' in l])
    return u.replace('GPU-', '').replace('-', '') if m > 8000 else None


def find(rel, roots):
    for r in roots:
        p = r
        for part in rel.split('/'):
            hit = [x for x in (os.listdir(p) if os.path.isdir(p) else []) if x.lower() == part.lower()]
            if not hit: break
            p = os.path.join(p, hit[0])
        else: return p, os.path.relpath(p, r)
    raise SystemExit('no file ' + rel)


def numbers(j, text):
    """{squadron: [(t, y, ammo)]} of the watched bombers, squadrons that dropped"""
    sq = {}
    for t, i, c, p, y, a in re.findall(r'ALTM t=(\d+) id=(\S+) class=(\d+) party=(\w+) name=\S+ x=\S+ y=(\S+) z=\S+ n=\S+ ammo=(\S+)', text):
        if int(c) in j['cls'] and p == j['foe']: sq.setdefault(i, []).append((int(t), float(y), a))
    drop = {i for i, c, p in re.findall(r'ALTM DROP t=\d+ id=(\S+) class=(\d+) party=(\w+)', text) if int(c) in j['cls'] and p == j['foe']}
    return sq, drop


def judge(mid, d, before, note=''):
    mid = mid.split('.')[0]; j = JOBS[mid]; size = [int(x) for x in read(d + '/endsize.txt').split()] or [1 << 40] * 3        # nothing after our own order to quit counts
    out, log, g = (read(d + n)[:s] for n, s in zip(('/out.txt', '/run/engine.log', '/run/guest64.log'), size)); g = out + g
    end = re.search(r'BAL %s (won|lost) t=(\d+)' % mid, out); pre = out[:end.start()] if end else out; stop = re.search(r'STOP: [^\n]*|guest fault [^\n]*', g)
    since = re.search(j.get('since', ''), pre); sq, drop = numbers(j, pre[since.start() if since else 0:]); loaded = [y for s in sq.values() for t, y, a in s if a not in ('0', 'nil')]; level = [y for y in loaded if abs(y - j['y']) <= 200]
    result = end[1] if end else 'part' if j.get('until') and re.search(j['until'], pre) else 'timeout'; errs = len(ERR.findall(pre)) + len(ERR.findall(log)); bad = []
    if 'BAL %s start' % mid not in out: bad.append('the mission did not start')
    if stop: bad.append(stop[0][:100])
    if errs > j.get('errs', 0): bad.append('%d Lua errors: %s' % (errs, (re.search(r'[^\n]*(?:attempt to|bad argument|ERROR)[^\n]*', pre + log) or ['?'])[0][:140]))
    if not before:
        if not loaded: bad.append('no bomber with bombs was seen')
        elif len(level) * 2 < len(loaded): bad.append('only %d of %d places near %d m' % (len(level), len(loaded), j['y']))
        if len(drop) < j['drops']: bad.append('%d squadrons dropped, wanted %d' % (len(drop), j['drops']))
        if result == 'lost' and int(end[2]) < j.get('least', 0): bad.append('lost after %s s, wanted %d or more' % (end[2], j['least']))
        if result not in j['ends']: bad.append('ended as %s, wanted %s' % (result, ' or '.join(j['ends'])))
    ys = sorted(loaded) or [0]; state = re.findall(r'BAL (t \d+ [^\n]*)', pre)
    return '%s %s | %s t=%s | %d squadrons, height %.0f..%.0f..%.0f, dropped %d | Lua errors %d | %s | %s%s' % ('PASS' if not bad else 'FAIL', mid, result, end[2] if end else '-', len(sq), ys[0], ys[len(ys) // 2], ys[-1],
            len(drop), errs, '; '.join(bad) or 'ok', state[-1] if state else 'no status line', note)


def fault(text, j):
    return re.sub(r'\b%d\b' % j['y'], str(j['y'] // 2), text)


def fly(slot, mid, mode):
    name, mid = mid, mid.split('.')[0]; j = JOBS[mid]; before = mode == 'before'; d = '%s/runs/%s.%s' % (R, name, mode); shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/run/boot'); os.makedirs(d + '/save')
    if OV and not before: shutil.copytree(OV, d + '/save', dirs_exist_ok=True)
    roots = ([OV] if OV and not before else []) + [G]; src, at = find('scripts/missions/' + j['script'], roots); auto = read(H + '/autoplay.lua'); text = read(src)
    if j['side'] == 'US': auto = auto.replace('PARTY_JAPANESE', 'PARTY_X').replace('PARTY_ALLIED', 'PARTY_JAPANESE').replace('PARTY_X', 'PARTY_ALLIED')
    if mode == 'fault': text = fault(text, j); [os.remove(os.path.join(b, f)) for b, _, fs in os.walk(d + '/save/universe') for f in fs]
    tail = 'BAL = { id = "%s", %s }\n%s\nALTM = { watch = { %s } }\n%s' % (mid, j.get('bal', ''), auto, ', '.join('[%d] = true' % c for c in j['cls']), read(H + '/altmis_log.lua'))
    if mode == 'fault': tail += '\nlocal look = ALTMLook; function ALTMLook() look(); local x = nil; x = x.fault end\n'
    os.makedirs(os.path.dirname(d + '/save/' + at), exist_ok=True); open(d + '/save/' + at, 'w', encoding='latin-1', newline='').write(text + '\n' + tail)
    pg = 'scripts/datatables/planeglobals.lua'; p, rel = find(pg, [d + '/save', G]); t, n = re.subn(r'(\["Ceiling"\]\s*=\s*)1500\b', r'\g<1>3250', read(p)); raised = ''
    if n and '--old-package' in sys.argv: raised = ' | own planeglobals: Ceiling 3250'; os.makedirs(d + '/save/' + os.path.dirname(rel), exist_ok=True); open(d + '/save/' + rel, 'w', encoding='latin-1', newline='').write(t)
    res = os.environ.get('ALT_RES', '640x360').split('x'); shot = os.environ.get('ALT_SHOT', '')
    u = d + '/save/user_folders/csidl_5/Battlestations-Pacific'; os.makedirs(u); open(u + '/options.txt', 'w', newline='').write((OPT % tuple(res)).replace('|', '\r\n')); open(d + '/save/antialias_by_player', 'w').close()
    open(d + '/run/boot/bsp_user.ini', 'w').write('[realism]\ntorpedo_wake=0\n')     # as Options > Realism > Torpedo wakes: Off (foam only), as the balance flights of ng2 have it
    with lock:
        while os.getloadavg()[0] > LOADMAX or time.time() - last[0] < 6 or not (gpu := card()): time.sleep(4)
        last[0] = time.time()
    play, speed = j['play'], j.get('speed', 6); limit = play * 3 // speed + 400
    env = {k: v for k, v in os.environ.items() if k not in ('G64_GUEST', 'G64_INI', 'G64_BASE', 'G64_OVERLAY', 'G64_D3D9_INI', 'DISPLAY', 'WAYLAND_DISPLAY')}
    env.update(HOME=R + '/home', TMPDIR=R + '/tmp', BSP_GAME_DIR=G, BSP_OFFSCREEN='1', SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='x11', VK_ICD_FILENAMES='/usr/share/vulkan/icd.d/nvidia_icd.json', DXVK_FILTER_DEVICE_UUID=gpu, DXVK_LOG_LEVEL='none',
               CUDA_VISIBLE_DEVICES='', G64_LIVE_window='0', G64_LIVE_films='0', G64_LIVE_sound='0', XDG_DATA_HOME=d + '/state', BSP_RUN_DIR=d + '/run', BSP_SAVE_DIR=d + '/save', G64_LIMIT=str(limit),
               G64_ARGS='skipLogos skipTitle', G64_TEST='mission=%s;play=%d;end=1;speed=%d' % (mid, play, speed))
    if shot: os.makedirs(d + '/shots'); env['BSP_D3D9_EXTRA'] = 'shot_clock=%s\nshot_dir=%s/shots' % (shot, d)
    c0 = 40 + slot * 6; t0 = time.time(); done = None
    cmd = ['nice', '-n', '19', 'taskset', '-c', '%d-%d' % (c0, c0 + 5), 'timeout', '-k', '20', str(limit + 60), 'xvfb-run', '-a', '-n', '200', '-s', '-screen 0 %sx%sx24' % tuple(res), PK + '/bsp.sh']
    with open(d + '/out.txt', 'wb') as o: p = subprocess.Popen(cmd, env=env, stdout=o, stderr=subprocess.STDOUT, start_new_session=True, stdin=subprocess.DEVNULL)
    open(d + '/pid.txt', 'w').write(str(p.pid))
    while p.poll() is None:
        time.sleep(2); t = read(d + '/out.txt')
        if done is None and (re.search(r'BAL %s (won|lost)' % mid, t) or j.get('until') and re.search(j['until'], t)):
            done = time.time()
        if done and time.time() - done > 8:
            open(d + '/endsize.txt', 'w').write(' '.join(str(os.path.getsize(d + n) if os.path.exists(d + n) else 0) for n in ('/out.txt', '/run/engine.log', '/run/guest64.log')))
            for s in (signal.SIGTERM, signal.SIGKILL):
                try: os.killpg(p.pid, s); time.sleep(2)
                except ProcessLookupError: break
            p.wait(); break
    v = judge(mid, d, before, ' | %d s real%s' % (time.time() - t0, raised)); log = [l[m.start():] for l in read(d + '/out.txt').splitlines() for m in [re.search(r'(BAL|ALTM)\w* ', l)] if m]
    err = [l for l in (read(d + '/out.txt') + read(d + '/run/engine.log')).splitlines() if ERR.search(l)][:20]
    for x in ('save', 'state'): shutil.rmtree(d + '/' + x, ignore_errors=True)
    os.makedirs(H + '/results', exist_ok=True); open('%s/results/%s%s.txt' % (H, name, '' if mode == 'after' else '.' + mode), 'w').write('\n'.join([v] + err + log) + '\n'); print(v, flush=True); return v


def main():
    a = sys.argv[1:]; slots = 2
    if '--slots' in a: i = a.index('--slots'); slots = int(a[i + 1]); del a[i:i + 2]
    runs = 1
    if '--runs' in a: i = a.index('--runs'); runs = int(a[i + 1]); del a[i + 1]
    mode = 'before' if '--before' in a else 'fault' if '--fault' in a else 'after'; again = '--again' in a; ids = [x for x in a if not x.startswith('--')] or list(JOBS)
    if '--runs' in a: ids = [m if k == 1 else '%s.%d' % (m, k) for k in range(1, runs + 1) for m in ids]
    if mode != 'before' and not OV: sys.exit('fly_all: set ALT_OVERLAY (the data layers with altmis)')
    for x in ('home', 'tmp'): os.makedirs('%s/%s' % (R, x), exist_ok=True)
    got = {m: read('%s/results/%s%s.txt' % (H, m, '' if mode == 'after' else '.' + mode)).split('\n')[0] for m in ids}; jobs = iter([m for m in ids if again or not got[m]])
    def work():
        while True:
            with lock: m = next(jobs, None)
            if m is None: return
            try:
                with Token() as tok: got[m] = fly(tok, m, mode)
            except BaseException as e: got[m] = 'FAIL %s | the runner stopped: %r' % (m, e); print(got[m], flush=True)
    T = [threading.Thread(target=work) for _ in range(slots)]; [t.start() for t in T]; [t.join() for t in T]
    bad = [m for m in ids if not got[m].startswith('PASS')]; ok = len(bad) == len(ids) if mode == 'fault' else not bad
    print('finished %s: %d of %d PASS%s -> %s' % (mode, len(ids) - len(bad), len(ids), ', the planted fault was caught in %d' % len(bad) if mode == 'fault' else '', 'PASS' if ok else 'FAIL ' + ' '.join(bad)), flush=True); return 0 if ok else 1


if __name__ == '__main__': sys.exit(main())
