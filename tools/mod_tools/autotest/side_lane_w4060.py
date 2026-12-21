"""14/12/2026: lane for win4060 only, queue pipeline\\_side_win4060. Own process, changes nothing in the shared code: deadline and transport are set
in this process. Ends at 06:50 or when MACHINE_OFF_win4060.txt exists."""
import datetime, glob, json, os, shutil, subprocess, sys, time
_popen = subprocess.Popen.__init__
def _quiet(self, *a, **k):
    k['creationflags'] = (k.get('creationflags', 0) & ~0x18 | 0x200 if k.get('creationflags', 0) & 0x18 else k.get('creationflags', 0)) | subprocess.CREATE_NO_WINDOW   # DETACHED/NEW_CONSOLE would void NO_WINDOW (tools/build/nowin.py)
    _popen(self, *a, **k)
subprocess.Popen.__init__ = _quiet
import w4060_link as W
import bsppipeline as P
P.fix_user_env(); M = 'win4060'; D = datetime.datetime
P.MACHINE_UNTIL[M] = '2026-12-14T07:10:00'; LAST = D.fromisoformat('2026-12-14T06:50:00'); CLOSE = D.fromisoformat('2026-12-14T07:04:00')
side = os.path.join(P.PIPE, '_side_win4060'); os.makedirs(side, exist_ok=True); OFF = os.path.join(P.PIPE, f'MACHINE_OFF_{M}.txt')
def say(t):
    l = f'{time.strftime("%H:%M:%S")} [side {M}] {t}'; print(l, flush=True)
    with open(os.path.join(P.REPORTS, f'watch_{time.strftime("%Y%m%d")}.log'), 'a', encoding='utf-8') as f: f.write(l + '\n')
say(f'lane open, pid {os.getpid()}')
while True:
    if os.path.exists(OFF): say('MACHINE_OFF, lane closed'); break
    if D.now() >= LAST: say('06:50, lane closed'); break
    q = sorted(glob.glob(os.path.join(side, '*.json')), key=lambda p: (-json.load(open(p)).get('priority', 0), os.path.getmtime(p)))
    if not q: time.sleep(8); continue
    p = q[0]; s = P.load_spec(p); left = int((CLOSE - D.now()).total_seconds() // 60); need = int(s['game_dir'].get('timeout_min') or 30)
    if s.get('machines') != [M] or need > left:
        say(f'{s["package"]} refused: machines {s.get("machines")}, needs {need} min, {left} left'); r = 'failed'
    else:
        s['timeout_min'] = need; say(f'start {s["package"]}')
        try: r = P.process(s, False, say)
        except Exception as e: r = f'error {e!r}'
    say(f'{s["package"]}: {r}')
    if str(r).startswith('waiting') and os.path.exists(p): time.sleep(30); continue
    d = os.path.join(P.INBOX, 'done' if r == 'done' else 'failed'); os.makedirs(d, exist_ok=True)
    if os.path.exists(p): shutil.move(p, os.path.join(d, time.strftime('%Y%m%d_%H%M_') + os.path.basename(p)))
