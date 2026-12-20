r"""One command for a flight on win4060 (14/12/2026):  python fly_w4060.py staged_a96 [--ini bsp_ultra.ini] [--missions IJN31+IJN01] [--stay 60] [--tag PASS] [--script flight_entry.ps1] [--full]
Default = the quick flight (fast_lane\fly_quick.py, about 4 min, owner's pass rules); --full = the long one (fly_build.py).
Makes the plan from the staged folder and runs the normal fly_build.py (hash checks, waits for the MAIN_DLL_OK.txt line of this exact DLL + ini, black screen
check, picture sheet) with the queue pipeline\_side_win4060 instead of the inbox. Own local copy: hybrid\out\game_srcw. [loadprof] enabled is set to 0 in the copy.
Never writes an approval line. Ends by itself when the machine has been given back."""
import argparse, datetime, glob, hashlib, json, os, re, runpy, subprocess, sys, threading, time
A = r'C:\BSP\Battlestation Pacifics\MOD\tools\autotest'; os.chdir(A)
sys.path.insert(0, r'C:\BSP\Battlestation Pacifics\MOD\tools\bsptool'); import group_gate as G
a = argparse.ArgumentParser(); a.add_argument('dir'); a.add_argument('--ini', default='bsp_ultra.ini'); a.add_argument('--missions', default='IJN31+IJN01')
a.add_argument('--stay', type=int, default=60); a.add_argument('--tag', default='PASS'); a.add_argument('--script', default='flight_entry.ps1'); a.add_argument('--full', action='store_true'); o = a.parse_args()
OFF = os.path.join(G.PIPE, 'MACHINE_OFF_win4060.txt'); SIDE = os.path.join(G.PIPE, '_side_win4060'); os.makedirs(SIDE, exist_ok=True)
now = datetime.datetime.now()
if os.path.exists(OFF) or now >= datetime.datetime(2026, 12, 14, 6, 50): sys.exit('win4060 is closed: ' + (open(OFF).read() if os.path.exists(OFF) else 'after 06:50'))
D = os.path.join(G.PIPE, o.dir); md = lambda f: hashlib.md5(open(os.path.join(D, f), 'rb').read()).hexdigest().upper()[:8]
name = re.sub(r'^staged_', '', o.dir).upper() + 'W'; n = len(o.missions.split('+')); mins = 15 + 6 * n if o.full else 8 + 4 * n
extra = {f: md(f) for f in ('BSP.exe', 'bsp_entry.ini', 'dinput8.dll', 'au_inproc.dll', 'au_inproc64.dll', 'bsp_au64.exe', 'bsp_logic64.exe', 'bsp_r4host.exe') if os.path.exists(os.path.join(D, f))}
plan = {'dir': o.dir, 'dll': md('bsp_ultra.dll'), 'ok': [md('bsp_ultra.dll'), md(o.ini)], 'name': name, 'steps': [{'tag': o.tag, 'script': o.script, 'ini': o.ini, 'inimd5': md(o.ini),
        'machine': 'win4060', 'copy': 'game_srcw', 'missions': o.missions, 'stay': o.stay, 'prio': 700, 'must_not_log': ['REFUSED'], 'extra': extra,
        'set': [['crash', 'dump_dir', ''], ['loadprof', 'enabled', '0']]}]}
if not o.full: plan['quick'] = o.stay
pf = os.path.join(A, f'{name.lower()}_{o.tag.lower()}.json'); json.dump(plan, open(pf, 'w'), indent=1)
TI = G.INBOX; tpl = G.template
def template(x):
    i, G.INBOX = G.INBOX, TI
    try: return tpl(x)
    finally: G.INBOX = i
def put(s, dest):
    s.pop('needs_gpu_vendor', None); s['machines'] = ['win4060']; g = s['game_dir']
    g['script'], g['args'] = 'analysis/automation/scenarios/flight_w4060.ps1', f'-Script {o.script if o.full else "flight_quick.ps1"} ' + g['args']
    g['timeout_min'] = s['timeout_min'] = mins; g['sync_timeout_min'] = 20
    p = os.path.join(SIDE, s['package'].lower() + '.json'); json.dump(s, open(p + '.tmp', 'w'), indent=1); os.replace(p + '.tmp', p)
G.template, G.put, G.INBOX = template, put, SIDE
r = subprocess.run(['powershell', '-NoProfile', '-Command', "@(Get-CimInstance Win32_Process -Filter \"Name='python.exe'\" | ? { $_.CommandLine -like '*side_lane_w4060.py*' }).Count"], capture_output=True, text=True, creationflags=0x08000000)
if r.stdout.strip() == '0':
    q = subprocess.Popen([sys.executable, '-u', os.path.join(A, 'side_lane_w4060.py')], cwd=A, stdout=open(os.path.join(G.REP, 'side_lane_win4060.out'), 'a'), stderr=subprocess.STDOUT, creationflags=0x08000000 | 0x200); print('lane started, pid', q.pid, flush=True)
def closed():
    while not os.path.exists(OFF): time.sleep(10)
    time.sleep(240); print('win4060 was given back, flight not finished', flush=True); os._exit(3)
threading.Thread(target=closed, daemon=True).start()
sys.argv = ['fly_build.py', pf]; runpy.run_path(os.path.join(A, 'fly_build.py') if o.full else r'C:\BSP\Battlestation Pacifics\MOD\agents\claude_sub\fast_lane\fly_quick.py', run_name='__main__')
