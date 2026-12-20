"""auto-test 11/12 (coordinator/L step 2): drive group-by-group enable copies on LG + laptop.
  python tools/campaign_matrix/step2_driver.py queue  camera_input app_core ...   -> STARTUPRAW_S2_<SEC>_<LG|LAP> specs
  python tools/campaign_matrix/step2_driver.py watch                              -> blocks until something new, prints it
State in pipeline/step2_state.json. A STARTUPRAW that ends with startupraw_alive=1, crashed=0 queues the 8-case gate
on the same machine (run gate_s2_<sec>); a finished gate is compared with GATE_BASE (run gate_20261211) by gate_compare."""
import glob, json, os, re, subprocess, sys, time

MOD = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
P = os.path.join(MOD, 'pipeline')
ST = os.path.join(P, 'step2_state.json')
MACH = {'LG': 'lggram', 'LAP': 'laptop'}
BASE_RUN = 'gate_20261211'


def state():
    return json.load(open(ST)) if os.path.exists(ST) else {'items': {}, 'order': []}


def save(s):
    json.dump(s, open(ST + '.tmp', 'w'), indent=1); os.replace(ST + '.tmp', ST)


def report(pkg):
    r = [f for f in glob.glob(os.path.join(P, 'reports', pkg + '_2*.md')) if 'r4host' not in f]
    return max(r, key=os.path.getmtime) if r else None


def queue(secs):
    s = state()
    tmpl = json.load(open(os.path.join(P, 'inbox', 'startupraw_6214.json')))
    for i, sec in enumerate(secs):
        for m, mach in MACH.items():
            pkg = f'STARTUPRAW_S2_{sec.upper()}_{m}'
            t = json.loads(json.dumps(tmpl))
            t.update(package=pkg, priority=24 - i, machines=[mach])
            t['game_dir']['src'] = f'hybrid/out/game_step2_{sec}'
            t['_note'] = f'auto-test 11/12 step 2: {sec} replace=1 on game_gate_6214 (6214DA7B), startup first'
            json.dump(t, open(os.path.join(P, 'inbox', f'startupraw_s2_{sec}_{m.lower()}.json'), 'w'), indent=1)
            s['items'][pkg] = {'sec': sec, 'm': m, 'kind': 'startup', 'reported': False, 'prio': 24 - i}
            s['order'].append(pkg)
    save(s)
    print('queued', len(secs) * 2, 'startup specs')


def startup_result(f):
    t = open(f, encoding='utf-8', errors='replace').read()
    alive = re.search(r'startupraw_alive=(\d)', t); crash = re.search(r'startupraw_crashed=(\d)', t)
    lines = [l.strip()[:300] for l in t.splitlines() if re.search(r'CRASH (AV|UNHANDLED)|module bases|dump written|crash_\d+_\d+\.dmp|STARTUPRAW done', l)]
    ok = bool(alive and alive.group(1) == '1' and crash and crash.group(1) == '0')
    return ok, t.splitlines()[0], lines[:12]


def queue_gate(it, pkg):
    sec, m = it['sec'], it['m']
    g = json.load(open(os.path.join(P, 'inbox', 'gate_6214_lg.json' if os.path.exists(os.path.join(P, 'inbox', 'gate_6214_lg.json')) else 'gate_base_lap.json')))
    for d in ('inbox', 'inbox/done'):
        c = sorted(glob.glob(os.path.join(P, d, '*gate_6214_lg.json')))
        if c:
            g = json.load(open(c[-1])); break
    gp = f'GATE_S2_{sec.upper()}_{m}'
    g.update(package=gp, priority=it['prio'] - 5, machines=[MACH[m]])
    g['game_dir']['src'] = f'hybrid/out/game_step2_{sec}'
    a = re.sub(r'-Run \S+', f'-Run gate_s2_{sec}', g['game_dir']['args'])
    g['game_dir']['args'] = re.sub(r'-Label \S+', f'-Label s2_{sec}', a)
    g['_note'] = f'auto-test 11/12 step 2: 8-case gate {sec} on {MACH[m]}, compare with GATE_BASE'
    json.dump(g, open(os.path.join(P, 'inbox', f'gate_s2_{sec}_{m.lower()}.json'), 'w'), indent=1)
    return gp


def compare(it):
    mach = MACH[it['m']]
    try:
        out = subprocess.run([sys.executable, os.path.join(MOD, 'tools', 'campaign_matrix', 'gate_compare.py'), '--base', BASE_RUN,
                              '--test', f"gate_s2_{it['sec']}", '--machine', mach,
                              '--html', os.path.join(MOD, 'analysis', 'campaign_matrix', f"gate_s2_{it['sec']}", f'compare_{mach}.html')],
                             capture_output=True, text=True, timeout=900).stdout
    except Exception as e:
        out = f'compare error {e}'
    return out


def watch():
    while True:
        s = state(); news = []
        for pkg in list(s['order']):
            it = s['items'][pkg]
            if it['reported']:
                continue
            f = report(pkg)
            if not f:
                continue
            it['reported'] = True
            if it['kind'] == 'startup':
                ok, head, lines = startup_result(f)
                msg = [f'== {pkg}: {"STARTS" if ok else "STARTUP FAIL"} | {head}', f'   report {f}'] + ['   ' + l for l in lines]
                if ok:   # L 11/12: a clean screen -> the 8-case gate on BOTH machines (promotion needs LG + laptop)
                    for m2 in MACH:
                        gp = f"GATE_S2_{it['sec'].upper()}_{m2}"
                        if gp in s['items']:
                            continue
                        it2 = dict(it, m=m2, prio=24)
                        queue_gate(it2, pkg)
                        s['items'][gp] = {'sec': it['sec'], 'm': m2, 'kind': 'gate', 'reported': False, 'prio': 19}
                        s['order'].append(gp); msg.append(f'   -> queued {gp}')
                news += msg
            else:
                t = open(f, encoding='utf-8', errors='replace').read()
                head = t.splitlines()[0]
                crash = [l.strip()[:300] for l in t.splitlines() if re.search(r'CRASH (AV|UNHANDLED)|module bases|crash_\d+_\d+\.dmp', l)][:10]
                news += [f'== {pkg}: {head}', f'   report {f}'] + ['   ' + l for l in compare(it).strip().splitlines()] + ['   ' + l for l in crash]
        save(s)
        pend = [p for p in s['order'] if not s['items'][p]['reported']]
        if news:
            print('\n'.join(news)); print(f'pending: {", ".join(pend) or "none"}'); return
        if not pend:
            print('nothing pending'); return
        time.sleep(60)


if __name__ == '__main__':
    if sys.argv[1] == 'queue':
        queue(sys.argv[2:])
    else:
        watch()
