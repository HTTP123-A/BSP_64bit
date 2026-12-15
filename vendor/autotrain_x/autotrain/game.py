# game.py - one hidden run of boot.exe and what it says about it. Nothing is ever ended by force: a program that hangs gets its stop event, and when it does not leave, no further run starts.
import ctypes, ctypes.wintypes as W, glob, os, re, shutil, struct, subprocess, time
from common import HIDDEN, ROOT, TREE, Stop, owner_plays, read, run_lock, wait_until_free, write
import cache

SETTINGS = 'render_thread=1 packet=0 short_path=1 short_many=5'            # [d3d9] keys as package/start.cpp writes them (merge.py package_settings)
LOAD, STAND, LEAVE = 480, 200, 180                                          # seconds without news before a run counts as frozen: loading, in the mission, on the way out


def inputs(freeze):
    """run_lock.new_run takes these from the worktree of run_lock.py"""
    cache.copy_if_changed(freeze + '/bsp_guest.exe', ROOT + '/obj/bsp_guest.exe')
    from common import MAIN
    cache.copy_if_changed(MAIN + '/imports/films/bink64/bink64.dll', ROOT + '/imports/films/bink64/bink64.dll')


def processes(end):
    """process numbers whose program path ends with this text"""
    k = ctypes.WinDLL('kernel32')
    k.OpenProcess.restype = W.HANDLE
    ids = (W.DWORD * 8192)()
    n = W.DWORD()
    ctypes.WinDLL('psapi').EnumProcesses(ids, ctypes.sizeof(ids), ctypes.byref(n))
    out = []
    for pid in ids[:n.value // 4]:
        h = k.OpenProcess(0x1000, False, pid)
        if h:
            b, size = ctypes.create_unicode_buffer(1024), W.DWORD(1024)
            if k.QueryFullProcessImageNameW(W.HANDLE(h), 0, b, ctypes.byref(size)) and b.value.lower().endswith(end.lower()):
                out.append(pid)
            k.CloseHandle(W.HANDLE(h))
    return out


def picture_is_black(folder, since):
    """True when every picture taken in the mission is (nearly) one dark colour; None = no picture"""
    from PIL import Image, ImageStat
    seen = []
    for f in glob.glob(folder + '/frame_*.png'):
        if os.path.getmtime(f) > since:
            try:
                s = ImageStat.Stat(Image.open(f).convert('L').resize((160, 90)))
                seen.append(s.mean[0] < 6 or s.stddev[0] < 2)
            except OSError:
                pass
    return all(seen) if seen else None


def result(text):
    """numbers of the line MISSION RESULT"""
    m = re.search(r'MISSION RESULT (\S+): ([\d.]+) s game time in ([\d.]+) s real, (\d+) frames, frame time mean ([\d.]+) ms, worst 10 s ([\d.]+) ms, longest frame ([\d.]+) ms, entities now (\d+), most (\d+), player unit alive in (\d+)', text)
    return dict(mission=m[1], game=float(m[2]), real=float(m[3]), frames=int(m[4]), mean=float(m[5]), worst=float(m[6]), longest=float(m[7]), entities=int(m[8]), most=int(m[9]), player=int(m[10])) if m else {}


def play(say, label, freeze, switches, mission, seconds, visible=False, speed=2):
    """one mission; returns dict(ok, kind, why, functions, ...). kind: ok stop freeze end black folder"""
    inputs(freeze)
    while True:
        wait_until_free(say)
        try:
            with (run_lock.alone() if visible else run_lock.run()):
                if owner_plays():
                    continue
                out = _play(say, label, freeze, switches, mission, seconds, visible, speed)
        except SystemExit as e:                                             # run_lock: HOLD, or files in the game folders changed
            if 'HOLD' in str(e):
                continue
            if 'GAME FOLDER' not in str(e):
                raise
            out.update(ok=False, kind='folder', why=str(e)[:400])
        return out


def _play(say, label, freeze, switches, mission, seconds, visible, speed):
    shutil.rmtree(os.path.join(ROOT, 'obj', 'run', label), ignore_errors=True)
    more = dict(live=dict(sound=1, films=1, window=1)) if visible else {}
    exe = run_lock.new_run(label, exe=os.path.abspath(freeze + '/boot.exe'), picture=True, clean=True, switches=os.path.abspath(switches), mission=mission, play=seconds, speed=speed, end=2, dump=40,
                           shot_every=400, limit=int(LOAD + seconds * 8 + LEAVE), **more)
    folder = os.path.dirname(exe)
    live = folder + '/live.txt'
    settings = read(folder + '/boot/d3d9.ini')
    if visible and 'overlay=' not in settings:                              # the owner wants the line "build, speed, FPS, ms, CPU, GPU" in every visible run; a renderer that does not know it ignores it
        write(folder + '/boot/d3d9.ini', settings.rstrip('\n') + '\noverlay=1\noverlay_name=%s\n' % label)
    if os.path.abspath(freeze).startswith(os.path.abspath(ROOT + '/obj/trains')):   # the settings the package ships (package/start.cpp); the installed build keeps its own
        write(folder + '/boot/d3d9.ini', read(folder + '/boot/d3d9.ini').rstrip('\n') + '\n' + SETTINGS.replace(' ', '\n') + '\n')
    if os.environ.get('TRAIN_NO_LIMIT'):                                     # measuring: the game's own limit of 60 frames a second off
        os.makedirs(folder + '/game', exist_ok=True)
        with open(TREE + '/obj/pkg/BSP64/user/xlive_stub.ini', 'rb') as f, open(folder + '/game/xlive_stub.ini', 'wb') as g:
            g.write(re.sub(rb'(?m)^fps=\d+', b'fps=0', f.read()))
    start = news = time.time()
    loaded, last, why, stuck, text = None, '', '', [], ''
    with open(live, 'wb') as f:
        p = subprocess.Popen([exe], stdin=subprocess.DEVNULL, stdout=f, stderr=f, cwd=folder, creationflags=HIDDEN)
    while True:
        try:
            p.wait(2)
        except subprocess.TimeoutExpired:
            pass
        text = read(live)
        lines = re.findall(r'MISSION [^\n]*|QUIT[^\n]*', text)
        now = lines[-1] if lines else ''
        if now != last:
            last, news = now, time.time()
        if not loaded and 'MISSION loaded' in text:
            loaded = time.time()
        if p.returncode is not None:
            break
        limit = LEAVE if 'MISSION RESULT' in text else STAND if loaded else LOAD
        if time.time() - news > limit:
            why = 'no news for %d s after "%s"' % (limit, last[:80])
            for pid in processes('\\' + os.path.basename(exe)):
                run_lock.ask_end(pid)
            try:
                p.wait(60)
            except subprocess.TimeoutExpired:
                stuck = processes('\\' + os.path.basename(exe))
            break
    time.sleep(1)
    if stuck:
        raise Stop('STUCK: %s, processes %s did not leave 60 s after the stop event; not ended by force. No further run.' % (label, stuck))
    return judge(read(live), mission, seconds, label, p.returncode, why, picture_is_black(folder, loaded or start), round(time.time() - start))


def judge(text, mission, seconds, label, code, why, black, took):
    """what the log of one run says. why = it had to be asked to leave; black = result of picture_is_black"""
    r = result(text)
    stop = re.search(r'STOP:[^\n]*', text)
    names = re.search(r'\]\s+clean:([^\n]*)', text)
    functions = re.findall(r'([0-9A-F]{8})=([^/\s]+)/(\S+)', names[1]) if names else []
    out = dict(mission=mission, seconds=seconds, label=label, code=code, took=took, functions=functions, result=r, pictures=black is not None)
    if stop:
        kind, why = 'stop', stop[0][:300]
    elif why:
        kind = 'freeze'
    elif not r or 'MISSION real exit' not in text or code:
        kind, why = 'end', 'exit code %s, %s' % (code, 'no result line' if not r else 'result there, way out wrong')
    elif black:
        kind, why = 'black', 'every picture of the mission is dark'
    else:
        kind = 'ok'
    out.update(ok=kind == 'ok', kind=kind, why=why)
    return out
