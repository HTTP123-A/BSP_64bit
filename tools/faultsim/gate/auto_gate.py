"""auto_gate.py [--loop] [--once B10.NN] : the fault-sim pre-flight runs by itself on every new package (16.12 fault-sim agent 4; owner: the sim is the
main gate, the Lenovo only flies 5-10 min per build). Reads lane B's g2_status.txt for package lines ("B10.NN packaged ... <tree>_wt ... <9-hex rev>"),
and for each package not yet gated: gate.py --tree C:\\BSP\\<tree>_wt --rev <rev> --switches <pkg>\\BSP64\\bin\\clean\\replace.ini (FAST: changed rows + open
rows against the installed build, see fastlist.py; on the judge machine, judge_host.py). Posts ONE line to g2_status.txt:
  [fault-sim gate B10.NN hh:mm] PASS|FAIL (steps) wall N s, NEW rows ..., report faultsim_data\\gate\\g_<rev>.txt
Done builds: faultsim_data\\gate\\auto_done.txt (delete a line to gate it again). --loop: checks every 5 min; pid in faultsim_data\\gate\\auto_gate.pid (a second
--loop refuses while it lives); stop = create faultsim_data\\gate\\auto_gate.STOP (checked every 5 min, removed on exit) or kill the pid. Runs on WINDOWS: gate.py needs the
local trees (git archive, abi_check) and g2_status.txt; the judge machine only runs the shards. Start detached: see FAULT_SIM_PLAN.md "auto_gate"."""
_OPS = (__import__('os').environ.get('BSP_OPS_ROOT') or ('C:/BSP/ops' if __import__('os').path.isdir('C:/BSP/ops/agents') else 'C:/BSP/Battlestation Pacifics/MOD'))   # agent state root (MOD consolidate 19/12); old MOD\agents is a junction to <ops>/agents
import os, re, sys, time, subprocess
HERE = os.path.dirname(os.path.abspath(__file__)); sys.path.insert(0, HERE); SUB = _OPS + r'\agents\sub'
ST = SUB + r'\g2_status.txt'; DONE = SUB + r'\faultsim_data\gate\auto_done.txt'
import judge_host
HOSTS = os.environ.get('GATE_HOSTS') or 'local:%d' % judge_host.threads()
def packages():
    out = {}
    for l in open(ST, encoding='utf-8', errors='replace'):
        if not re.search(r'packag', l, re.I) or 'never packaged' in l: continue
        m = re.search(r'\b(B10\.\d+)\b', l); t = re.search(r'(\w+_wt)', l); r = re.search(r'\b([0-9a-f]{9})\b', l)
        if m and t and r: out[m.group(1)] = (t.group(1), r.group(1))
    # 18.12 faultsim2: lane B's lines since B10.62 read '=== dd.mm hh:mm LANE B: B10.NN INSTALLED (... merged into main <9-hex>)': nothing matched, B10.62..B10.84 were never gated.
    # Safety net behind the pack_player.py hook (gate_on_pack.py): the first 9-hex word after 'main ' / 'branch ... =' counts as the revision (tree BSP_Source); done.txt dedupes by label.
    for l in open(ST, encoding='utf-8', errors='replace'):
        m = re.search(r'LANE B: (B10\.\d+) INSTALLED\b', l)
        if m and m.group(1) not in out:
            r = re.search(r'\bmain ([0-9a-f]{9})\b', l) or re.search(r'\b([0-9a-f]{9})\b', l[m.end():])
            if r: out[m.group(1)] = ('BSP_Source', r.group(1))
    return out
def done(): return set(l.split()[0] for l in open(DONE, encoding='utf-8') if l.strip()) if os.path.exists(DONE) else set()
def post(line):
    with open(ST, 'a', encoding='utf-8') as f: f.write(line + '\n')
    print(line, flush=True)
LOCK = SUB + r'\faultsim_data\gate\gate_run.lock'
def take_lock(b):
    # 18.12 faultsim2: one gate at a time (the hook of pack_player.py and the --loop poller can both ask); a lock whose pid is dead is stale
    while True:
        try:
            fd = os.open(LOCK, os.O_CREAT | os.O_EXCL | os.O_WRONLY); os.write(fd, ('%d %s %s\n' % (os.getpid(), b, time.strftime('%H:%M'))).encode()); os.close(fd); return
        except FileExistsError:
            try: old = int(open(LOCK).read().split()[0])
            except Exception: old = 0
            if not old or not alive(old):
                try: os.replace(LOCK, LOCK + '.stale')
                except OSError: pass
                continue
            time.sleep(30)
def gate(b, tree, rev):
    import playing_wait; playing_wait.wait_not_playing('gate ' + b)
    take_lock(b)
    try: gate1(b, tree, rev)
    finally:
        try: os.remove(LOCK)
        except OSError: pass
def gate1(b, tree, rev):
    T = tree if os.path.isabs(tree) else 'C:\\BSP\\' + tree; sw = os.path.join(T, 'out', 'package', b, 'BSP64', 'bin', 'clean', 'replace.ini'); t0 = time.time()
    if not os.path.exists(sw): sw = None
    cmd = [sys.executable, '-B', os.path.join(HERE, 'gate.py'), '--tree', T, '--rev', rev, '--hosts', HOSTS] + (['--switches', sw] if sw else [])
    r = subprocess.run(cmd, capture_output=True, text=True, errors='replace')
    head = next((l for l in r.stdout.splitlines() if l.startswith('fault sim gate')), (r.stdout.strip().splitlines() or ['no output'])[-1])
    rp = os.path.join(SUB, 'faultsim_data', 'gate', 'g_%s.txt' % rev)
    verdict = 'PASS' if r.returncode == 0 else 'INFRA' if r.returncode == 2 else 'FAIL'
    if r.returncode not in (0, 1, 2) or not os.path.exists(rp) or time.time() - os.path.getmtime(rp) > time.time() - t0 + 60:   # 16.12 agent 6: no fresh report = the gate tools broke, never a game FAIL
        verdict = 'INFRA'; open(rp[:-4] + '.err.txt', 'w', encoding='utf-8').write('exit %s\nstdout tail:\n%s\nstderr:\n%s\n' % (r.returncode, r.stdout[-3000:], r.stderr[-3000:]))
        head = 'NOT RUN: the gate wrote no report (exit %s): %s' % (r.returncode, (r.stderr.strip().splitlines() or ['?'])[-1][:200])
    steps = re.search(r': (PASS|FAIL \([^)]*\))', head); nr = re.search(r'NOT RUN.*?(?=, wall |$)', head)   # 25.12: 'INFRA' stays the word of auto_done.txt; people read NOT RUN, which parts and why
    u3 = next((l for l in r.stdout.splitlines() if l.startswith('U3')), '')
    new = re.search(r'(\d+) NEW rows[^:(]*(?::([^()]*))?', u3)
    post('[fault-sim gate %s %s] %s%s%s wall %.0f s%s, report faultsim_data\\gate\\g_%s.txt' % (b, time.strftime('%H:%M'), 'NOT RUN' if verdict == 'INFRA' else verdict,
         (' ' + steps.group(1)[4:]) if steps and verdict == 'FAIL' else '', ' ' + (nr.group()[8:] if verdict == 'INFRA' else '+ ' + nr.group()).strip() if nr else '', time.time() - t0, (', U3 NEW rows %s%s' % (new.group(1), (':' + new.group(2)[:120]) if new.group(2) else '')) if new else '', rev))
    with open(DONE, 'a', encoding='utf-8') as f: f.write('%s %s %s %s\n' % (b, rev, verdict, time.strftime('%Y-%m-%d_%H:%M')))
def once(only=None):
    d = done()
    for b, (tree, rev) in sorted(packages().items(), key=lambda x: int(x[0].split('.')[1])):
        if (only and b != only) or (not only and b in d): continue
        gate(b, tree, rev)
PID = SUB + r'\faultsim_data\gate\auto_gate.pid'; STOP = SUB + r'\faultsim_data\gate\auto_gate.STOP'
def alive(pid):
    r = subprocess.run(['tasklist', '/FI', 'PID eq %d' % pid, '/NH'], capture_output=True, text=True, errors='replace').stdout
    return str(pid) in r and 'python' in r.lower()
if __name__ == '__main__':
    sys.path.insert(0, HERE); import playing_wait; playing_wait.idle_priority()
    if '--loop' in sys.argv:
        if os.path.exists(PID):
            try: old = int(open(PID).read().split()[0])
            except Exception: old = 0
            if old and old != os.getpid() and alive(old): print('auto_gate: already running as pid %d' % old); sys.exit(0)
        open(PID, 'w').write('%d %s\n' % (os.getpid(), time.strftime('%Y-%m-%d_%H:%M')))
    if '--once' in sys.argv: once(sys.argv[sys.argv.index('--once') + 1]); sys.exit(0)
    if not os.path.exists(DONE):   # first start: everything already posted counts as gated (no backlog of old builds)
        with open(DONE, 'w', encoding='utf-8') as f: f.write(''.join('%s %s seeded %s\n' % (b, r, time.strftime('%Y-%m-%d_%H:%M')) for b, (t, r) in packages().items()))
    while True:
        print('%s check' % time.strftime('%H:%M'), flush=True); once()
        if '--loop' not in sys.argv: break
        time.sleep(300)
        if os.path.exists(STOP):
            os.remove(STOP); os.path.exists(PID) and os.remove(PID); print('auto_gate: stopped by %s' % STOP, flush=True); break
