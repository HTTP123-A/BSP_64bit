#!/usr/bin/env python3
"""asan_sweep_a40.py - memguard: every mission headless on the A40 with the ASan + UBSan player (asan_a40.sh pkg_asan), many at once.
   python3 -I asan_sweep_a40.py TAG PKG DATA PLAY_S LIST OUT [JOBS] [GPUS]
Extends ng2's sweep (~/ultra_out/sweep_20261223/tools sweep.py, fly1.sh, results.py: same flight through the package's bsp.sh, same mission list
and verdicts) with the sanitizers: ASAN_OPTIONS / UBSAN_OPTIONS log into each flight's folder; the game's own SIGSEGV handler stays (guest faults
are guest exceptions: handle_segv=0); every place is reported once and the flight goes on (halt_on_error=0, asan_a40.sh builds with
-fsanitize-recover=address), so one flight names all it reaches; the verdict is ASAN with the first report and the number of places.
Xvfb from display :200 (xvfb-run -a -n 200; never :99: Moonlight maps the desktop there). nice 19, one CPU slice and one idle GPU per flight.
Out: OUT/<TAG>/<MISSION>/ (out.txt, run/guest64.log, san.<pid> = the sanitizers' reports, rc.txt), OUT/<TAG>/results.tsv (one line per mission) at the end and
every 5 min: mission, verdict, first fault line, first frame of ours, UBSan places, game s, wall s.
verdict: ASAN | RESULT | ENDED_LOST | STOP_LUA | CRASH | STOP | HANG | EXIT | RUNNING"""
import glob, os, re, signal, subprocess, sys, threading, time
TAG, PKG, DATA, PLAY, LIST, OUT = sys.argv[1:7]
JOBS = int(sys.argv[7]) if len(sys.argv) > 7 else 24
GPUS = sys.argv[8].split(',') if len(sys.argv) > 8 else None
STALL = 600                                                           # no log growth for this long = HANG (ASan flights are 2-3x slower)
D = os.path.join(OUT, TAG); os.makedirs(D, exist_ok=True)
ids = [l.split()[0] for l in open(LIST) if l.strip() and not l.startswith('#')]
smi = subprocess.run(['nvidia-smi', '--query-gpu=index,uuid,utilization.gpu,memory.used', '--format=csv,noheader,nounits'], capture_output=True, text=True).stdout.splitlines()
cards = [[x.strip() for x in l.split(',')] for l in smi]
if GPUS: cards = [c for c in cards if c[0] in GPUS]
else: cards = sorted(cards, key=lambda c: (int(c[2]), int(c[3])))[:2]                       # the two idlest cards
UUID = [c[1].replace('GPU-', '').replace('-', '') for c in cards]
lock = threading.Lock(); slots = list(range(JOBS)); running = {}
# one report file for both (san.<pid>): the sanitizers share it, and UBSAN_OPTIONS' log_path would win over ASAN_OPTIONS' (24.12: the first ASan
# report of IJN01 was in ubsan.<pid>)
ASAN = 'halt_on_error=0:handle_segv=0:handle_sigbus=0:handle_sigfpe=0:handle_abort=0:allow_user_segv_handler=1:detect_leaks=0:quarantine_size_mb=64:malloc_context_size=12:log_path=%s/san:suppressions=' + os.path.join(os.path.dirname(os.path.abspath(__file__)), 'asan_supp.txt')
UBSAN = 'print_stacktrace=1:report_error_type=1:log_path=%s/san'


def size(p):
    try: return os.stat(p).st_size
    except OSError: return 0


def fly(m, slot):
    d = os.path.join(D, m); subprocess.run(['rm', '-rf', d]); os.makedirs(d + '/run'); os.makedirs(d + '/save/user_folders/csidl_5/Battlestations-Pacific')
    open(d + '/save/user_folders/csidl_5/Battlestations-Pacific/options.txt', 'w').write('Language englishauthentic\r\nFullscreen 0\r\nResolution 640 360\r\nVsync 0\r\nShaderModel 2\r\nAntialias 0\r\nClouds 1\r\nFoliage 1\r\nShadow 1\r\nReflection 1\r\nTextureDetail 2\r\nObjectDetail 2\r\nSoundEnabled 1\r\nFirewall 0\r\nHardwareReported 1\r\n')
    env = {k: v for k, v in os.environ.items() if k not in ('G64_GUEST', 'G64_INI', 'G64_BASE', 'G64_OVERLAY', 'G64_D3D9_INI', 'DISPLAY', 'WAYLAND_DISPLAY')}
    t = int(PLAY)
    env.update(BSP_GAME_DIR=DATA, BSP_OFFSCREEN='1', SDL_AUDIODRIVER='dummy', SDL_VIDEODRIVER='x11', VK_ICD_FILENAMES='/usr/share/vulkan/icd.d/nvidia_icd.json',
               DXVK_FILTER_DEVICE_UUID=UUID[slot % len(UUID)], DXVK_LOG_LEVEL='warn', DXVK_LOG_PATH=d, CUDA_VISIBLE_DEVICES='', G64_LIVE_window='0', G64_LIVE_films='0',
               G64_LIVE_sound='0', XDG_DATA_HOME=d + '/state', BSP_RUN_DIR=d + '/run', BSP_SAVE_DIR=d + '/save', G64_LIMIT=str(t * 5 + 900), G64_ARGS='skipLogos',
               G64_TEST='mission=%s;play=%d;end=1' % (m, t), ASAN_OPTIONS=ASAN % d + (':' + os.environ['MG_ASAN_EXTRA'] if os.environ.get('MG_ASAN_EXTRA') else ''), UBSAN_OPTIONS=UBSAN % d)   # MG_ASAN_EXTRA: e.g. detect_stack_use_after_return=1 (names the frame of a dangling stack object)
    c = (slot * 4) % 112
    cmd = ['nice', '-n', '19', 'taskset', '-c', '%d-%d' % (c, c + 3), 'timeout', '-k', '30', str(t * 6 + 1500), 'xvfb-run', '-a', '-n', '200', '-s', '-screen 0 1280x720x24', PKG + '/bsp.sh']
    t0 = time.time()
    with open(d + '/out.txt', 'wb') as o: p = subprocess.Popen(cmd, env=env, stdout=o, stderr=subprocess.STDOUT, start_new_session=True, stdin=subprocess.DEVNULL)
    last, tl, hang = -1, time.time(), False
    while p.poll() is None:
        time.sleep(5)
        s = size(d + '/out.txt') + size(d + '/run/guest64.log')
        if s != last: last, tl = s, time.time()
        elif time.time() - tl > STALL:
            hang = True; open(d + '/HANG', 'w').write('no log line for %d s\n' % STALL)
            try: os.killpg(p.pid, signal.SIGTERM); time.sleep(5); os.killpg(p.pid, signal.SIGKILL)
            except ProcessLookupError: pass
            p.wait(); break
    open(d + '/rc.txt', 'w').write('rc=%s sec=%d\n' % (p.returncode, time.time() - t0))
    with lock:
        running.pop(m, None); slots.append(slot); slots.sort()
        print(time.strftime('%H:%M:%S'), TAG, m, p.returncode, 'HANG' if hang else '', verdict(d)[0], flush=True)


OURS = re.compile(r'#\d+ 0x[0-9a-f]+ in (\S+) (\S*(?:/clean/|/runtime/|/eh/|/imports/|/gen/|/boot/)\S*)')


def verdict(d):
    t = open(d + '/out.txt', encoding='latin-1').read() if os.path.exists(d + '/out.txt') else ''
    g = open(d + '/run/guest64.log', encoding='latin-1').read() if os.path.exists(d + '/run/guest64.log') else ''
    rc = open(d + '/rc.txt').read() if os.path.exists(d + '/rc.txt') else ''
    a = u = ''.join(open(f, encoding='latin-1').read() for f in sorted(glob.glob(d + '/san.*')))
    first = place = ''
    e = re.search(r'ERROR: AddressSanitizer: (.*)', a)
    if e:
        first = '%d places; ' % len(re.findall(r'ERROR: AddressSanitizer', a)) + e[1][:160]; acc = re.search(r'(READ|WRITE) of size \d+ at 0x[0-9a-f]+', a); first += (' | ' + acc[0]) if acc else ''
        f = OURS.search(a); place = '%s %s' % (f[1], f[2].split('/x64/')[-1]) if f else ''
    ub = sorted(set(re.findall(r'(\S+:\d+:\d+): runtime error: ([^\n]{0,100})', u)))
    s = re.search(r'STOP: (.*)', t + g)
    r = re.search(r'MISSION RESULT \S+: (\d+) s game time', t)
    pl = re.findall(r'MISSION played ([\d.]+) s game time', t)
    if e: v = 'ASAN'
    elif os.path.exists(d + '/HANG'): v = 'HANG'
    elif s: v = 'STOP_LUA' if 'ua' in s[1] and 'code C0' not in s[1] else 'CRASH' if re.search(r'guest fault|host code', t + g) else 'STOP'
    elif r: v = 'RESULT'
    elif 'MISSION prompt open' in t: v = 'ENDED_LOST'
    elif not rc: v = 'RUNNING'
    else: v = 'EXIT'
    if not first and s: first = 'STOP: ' + s[1][:160]
    return v, first, place, '; '.join('%s %s' % x for x in ub[:3]) + (' (+%d)' % (len(ub) - 3) if len(ub) > 3 else ''), len(ub), (r[1] if r else pl[-1] if pl else ''), (re.search(r'sec=(\d+)', rc) or [0, ''])[1]


def table():
    rows = ['mission\tverdict\tfirst_fault\tour_frame\tubsan_first\tubsan_places\tgame_s\twall_s']
    for m in ids:
        d = os.path.join(D, m)
        if os.path.isdir(d): rows.append('\t'.join([m] + [str(x) for x in verdict(d)]))
    open(D + '/results.tsv', 'w').write('\n'.join(rows) + '\n')


def main():
    print(time.strftime('%H:%M:%S'), 'sweep', TAG, len(ids), 'missions,', JOBS, 'at once, cards', [c[0] for c in cards], flush=True)
    todo = list(ids); last = time.time()
    while todo or running:
        with lock: free = slots.pop(0) if slots and todo else None
        if free is not None:
            m = todo.pop(0); running[m] = free; threading.Thread(target=fly, args=(m, free), daemon=True).start(); time.sleep(3); continue
        time.sleep(5)
        if time.time() - last > 300: table(); last = time.time()
    table(); print(time.strftime('%H:%M:%S'), 'all done', flush=True)


if __name__ == '__main__':
    main()
