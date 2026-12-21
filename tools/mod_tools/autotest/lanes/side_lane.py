"""auto-test 12/12: run laptop specs now in a side process (the watcher's pass has no laptop worker until it restarts).
Specs are moved out of the inbox into pipeline\\_side_<m> first, so the watcher never takes them too."""
import glob, json, os, shutil, sys, time
import subprocess
# coordinator 12/12: windows kept popping up on the user's screen on main -> every child of this lane gets CREATE_NO_WINDOW
_popen = subprocess.Popen.__init__
def _quiet(self, *a, **k):
    k['creationflags'] = (k.get('creationflags', 0) & ~0x18 | 0x200 if k.get('creationflags', 0) & 0x18 else k.get('creationflags', 0)) | subprocess.CREATE_NO_WINDOW   # DETACHED/NEW_CONSOLE would void NO_WINDOW (tools/build/nowin.py)
    _popen(self, *a, **k)
subprocess.Popen.__init__ = _quiet
sys.path.insert(0, r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool')
import bsppipeline as P
P.fix_user_env()
m = sys.argv[1]
side = os.path.join(P.PIPE, f'_side_{m}')
def say(t):
    line = f'{time.strftime("%H:%M:%S")} [side {m}] {t}'
    print(line, flush=True)
    with open(os.path.join(P.REPORTS, f'watch_{time.strftime("%Y%m%d")}.log'), 'a', encoding='utf-8') as f:
        f.write(line + '\n')
# coordinator 12/12: an empty queue is often momentary (a driver puts the next spec seconds later) -> stay alive and poll;
# exit only after LINGER s with nothing to do (3 specs were stranded in _side_laptop by an early exit)
LINGER = 4 * 3600
def disk_free():
    if m != 'laptop':
        return None   # LG has only C:, checked by bsppipeline.MIN_C_FREE_GB
    try:
        import bspsync
        o = [l for l in bspsync.T.make_target(m)._remote("(Get-PSDrive D).Free\n'@@OK'") if l.strip().isdigit()]
        return int(o[0]) / 2**30 if o else None
    except Exception:
        return None
idle0 = None
while True:
    specs = sorted(glob.glob(os.path.join(side, '*.json')), key=lambda p: -json.load(open(p)).get('priority', 0))
    if not specs:
        if idle0 is None:
            idle0 = time.time(); say('side lane empty, waiting for specs')
        if time.time() - idle0 > LINGER:
            say('side lane idle 4 h, exit'); break
        time.sleep(20); continue
    if os.path.exists(os.path.join(side, 'PAUSE.txt')):   # 12/12: disk work between runs; nothing starts while this file exists
        time.sleep(5); continue
    fr = disk_free()
    if fr is not None and fr < 15:   # coordinator 12/12: full WER dumps can fill D: -> warn < 15 GB, start nothing < 10 GB
        msg = f'INFRA: laptop D: free {fr:.1f} GB' + (' < 10: no run started (queue held)' if fr < 10 else ' < 15: warning')
        say(msg)
        with open(os.path.join(P.PIPE, f'INFRA_DISK_{m}_D.txt'), 'w', encoding='utf-8') as f:
            f.write(time.strftime('%Y-%m-%d %H:%M:%S ') + msg + '\n')
        if fr < 10:
            time.sleep(300); continue
    idle0 = None
    p = specs[0]
    s = P.load_spec(p)
    say(f'start {s["package"]} (prio {s.get("priority")})')
    try:
        r = P.process(s, False, say)
    except Exception as e:
        r = f'error {e!r}'
    say(f'{s["package"]}: {r}')
    if str(r).startswith('waiting') and os.path.exists(p):   # 13/12: machine busy for a moment -> keep the spec, try again
        time.sleep(30); continue
    d = os.path.join(P.INBOX, 'done' if r == 'done' else 'failed')
    os.makedirs(d, exist_ok=True)
    if os.path.exists(p):
        shutil.move(p, os.path.join(d, time.strftime('%Y%m%d_%H%M_') + os.path.basename(p)))
