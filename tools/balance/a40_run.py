#!/usr/bin/env python3
"""a40_run.py JOB PLAY_S,PLAY_S.. SPEED RUNS ID.. - ON the A40, started by fly.py: hidden flights of missions with the auto-play script (autoplay.lua).
Each flight: ROOT/pkg + game data + ROOT/base (data layer) + JOB/var (the changed files) + JOB/tail/ID (the script with auto-play) in its own save folder;
xvfb-run -a -n 200, nice 19, 8 CPUs, clock x SPEED. At most 12 flights of this tool on the machine (slot locks), whoever started them.
A flight ends 15 s after "BAL <id> won|lost" or at PLAY_S of game time. JOB/out/ID_rN/: out.txt (the script's lines), run/engine.log, done.txt (one verdict line)."""
import fcntl, os, re, signal, subprocess, sys, threading, time
ROOT = '/dev/shm/ng2bal'; DATA = '/dev/shm/memguard/data_game_data_b2011'; SLOTS = 12
OPT = 'Language englishauthentic|Fullscreen 0|Resolution 640 360|Vsync 0|ShaderModel 2|Antialias 0|Clouds 1|Foliage 1|Shadow 1|Reflection 1|TextureDetail 2|ObjectDetail 2|SoundEnabled 0|Firewall 0|HardwareReported 1|'
ERR = re.compile(r'BAL ERROR|stack traceback:|attempt to (?:call|index|compare|perform)')


def read(p):
    try: return open(p, encoding='latin-1').read()
    except OSError: return ''


def judge(d, mid, note=''):
    """one line: ID run WON|LOST|TIMEOUT|FAULT ... ; Lua errors count up to the end of the mission (size of engine.log then: endsize.txt).
    The script's print goes to out.txt, the game's Lua errors to engine.log"""
    e = read(d + '/out.txt'); g = e + read(d + '/run/guest64.log'); size = read(d + '/endsize.txt'); log = read(d + '/run/engine.log')
    end = re.search(r'BAL %s (won|lost) t=(\d+)([^\n]*)' % mid, e); pre = e[:end.start()] if end else e
    errs = len(ERR.findall(pre)) + len(ERR.findall(log[:int(size)] if size else log)); last = re.findall(r'BAL (t \d+ [^\n]*)', pre); stop = re.search(r'STOP: [^\n]*|guest fault [^\n]*', g)
    if 'BAL %s start' % mid not in e: v = 'FAULT no start line'
    elif end: v = end[1].upper() + ' t=' + end[2]
    elif stop: v = 'FAULT ' + stop[0][:120]
    else: v = 'TIMEOUT'
    return '%s %s | lua_errors %d | %s%s%s' % (os.path.basename(d), v, errs, last[-1] if last else 'no status line', ' |' + end[3] if end else '', note)


def card():
    q = subprocess.run(['nvidia-smi', '--query-gpu=uuid,utilization.gpu,memory.free', '--format=csv,noheader,nounits'], capture_output=True, text=True).stdout
    c = [[y.strip() for y in l.split(',')] for l in q.splitlines()]; c = [(int(u) - int(m) / 1000, i) for i, u, m in c if int(m) > 11000]
    return min(c)[1].replace('GPU-', '').replace('-', '') if c else None


def slot():
    while True:
        for i in range(SLOTS):
            f = open('%s/slot%d' % (ROOT, i), 'w')
            try: fcntl.flock(f, fcntl.LOCK_EX | fcntl.LOCK_NB); return i, f
            except OSError: f.close()
        time.sleep(3)


def fly(job, mid, n, play, speed):
    d = '%s/out/%s_r%d' % (job, mid, n)
    if os.path.exists(d + '/done.txt'): return
    i, lock = slot(); gpu = card()
    while gpu is None: time.sleep(20); gpu = card()
    subprocess.run(['rm', '-rf', d]); u = d + '/save/user_folders/csidl_5/Battlestations-Pacific'; os.makedirs(d + '/run'); os.makedirs(u)
    for s in (ROOT + '/base', job + '/var', job + '/tail/' + mid): subprocess.run(['cp', '-r', s + '/.', d + '/save/'], check=True)
    open(u + '/options.txt', 'w', newline='').write(OPT.replace('|', '\r\n'))
    os.makedirs(d + '/run/boot'); open(d + '/run/boot/bsp_user.ini', 'w').write('[realism]\ntorpedo_wake=0\n' + read(job + '/var/flight.ini'))      # as Options > Realism > Torpedo wakes: Off. Foam only. With it on the engine stops in long gun battles (job pool full; cured by branch crash2, not in this package)
    env = {k: v for k, v in os.environ.items() if k not in ('G64_GUEST', 'G64_INI', 'G64_BASE', 'G64_OVERLAY', 'G64_D3D9_INI', 'DISPLAY', 'WAYLAND_DISPLAY')}
    limit = play * 3 // speed + 400                            # heavy scenes run slower than the clock asks for
    env.update(BSP_GAME_DIR=DATA, BSP_OFFSCREEN='1', SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='x11', VK_ICD_FILENAMES='/usr/share/vulkan/icd.d/nvidia_icd.json', DXVK_FILTER_DEVICE_UUID=gpu, DXVK_LOG_LEVEL='none',
               CUDA_VISIBLE_DEVICES='', G64_LIVE_window='0', G64_LIVE_films='0', G64_LIVE_sound='0', XDG_DATA_HOME=d + '/state', BSP_RUN_DIR=d + '/run', BSP_SAVE_DIR=d + '/save', G64_LIMIT=str(limit),
               G64_ARGS='skipLogos skipTitle', G64_TEST='mission=%s;play=%d;end=1;speed=%d' % (mid.split('@')[0], play, speed))
    c = i * 8; t0 = time.time(); end = None
    cmd = ['nice', '-n', '19', 'taskset', '-c', '%d-%d' % (c, c + 7), 'timeout', '-k', '20', str(limit + 60), 'xvfb-run', '-a', '-n', '200', '-s', '-screen 0 1280x720x24', ROOT + '/pkg/bsp.sh']
    with open(d + '/out.txt', 'wb') as o: p = subprocess.Popen(cmd, env=env, stdout=o, stderr=subprocess.STDOUT, start_new_session=True, stdin=subprocess.DEVNULL)
    while p.poll() is None:
        time.sleep(3)
        if end is None and re.search(r'BAL %s (won|lost)' % mid, read(d + '/out.txt')): end = time.time(); open(d + '/endsize.txt', 'w').write(str(len(read(d + '/run/engine.log'))))
        if end and time.time() - end > 15:
            for s in (signal.SIGTERM, signal.SIGKILL):                # the flight's own session only
                try: os.killpg(p.pid, s); time.sleep(3)
                except ProcessLookupError: break
            p.wait(); break
    line = judge(d, mid, ' | %d s real' % (time.time() - t0)); subprocess.run('grep -ha "damage model: .* t .* -> x\|damage model: .* v .* fall" %s/run/*.log > %s/hits.txt' % (d, d), shell=True); subprocess.run(['rm', '-rf', d + '/save', d + '/state']); open(d + '/done.txt', 'w').write(line + '\n'); print(line, flush=True); lock.close()


if __name__ == '__main__':
    job, speed, runs = sys.argv[1], int(sys.argv[3]), int(sys.argv[4]); plays = dict(zip(sys.argv[5:], map(int, sys.argv[2].split(','))))
    T = [threading.Thread(target=fly, args=(job, m, n, plays[m], speed)) for n in range(1, runs + 1) for m in sys.argv[5:]]
    for t in T: t.start(); time.sleep(2)
    for t in T: t.join()
    open(job + '/finished', 'w').write('ok\n'); print('finished', flush=True)
