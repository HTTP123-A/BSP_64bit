"""test_playing_linux.py - tools/build/playing_linux.py against fake /proc trees (no real process is read). Runs on Linux and Windows.
  python -B tools/build/test_playing_linux.py      -> "playing_linux test: N cases ok" (exit 0), else the failed cases (exit 1)
Each case is a small machine: big's desktop (Xorg + gnome-shell of uid 1000), an Xvfb :99 of another user, then the game processes of the case."""
import os, shutil, sys, tempfile
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import playing_linux as PL

HOME, ME = '/home/u', 1000
DESK = [dict(pid=10, cmd=['/usr/lib/xorg/Xorg', 'vt2', '-displayfd', '3'], comm='Xorg', uid=ME, env={}),
        dict(pid=11, cmd=['/usr/bin/gnome-shell'], comm='gnome-shell', uid=ME, env={'DISPLAY': ':1'}),
        dict(pid=12, cmd=['Xvfb', ':99', '-screen', '0', '1024x768x16'], comm='Xvfb', uid=1001, env=None)]
REAL, XVFB = {'DISPLAY': ':1'}, {'DISPLAY': ':99'}


def game(pid, cmd, env, exe=None, comm=None, uid=ME, cwd=HOME, state='S'):
    return dict(pid=pid, cmd=cmd, env=env, exe=exe or cmd[0], comm=comm or os.path.basename(cmd[0])[:15], uid=uid, cwd=cwd, state=state)


CASES = [  # (name, processes, expected exit, scan options)
    ('owner: installed bsp.sh -> bsp_native on the desktop', [game(100, [HOME + '/bsp_release/current/bin/bsp_native'], REAL, exe=HOME + '/bsp_release/L20.11/bin/bsp_native')], 0, {}),
    ('owner: bsp.sh started by bash', [game(101, ['/bin/bash', HOME + '/bsp_release/current/bsp.sh'], REAL, exe='/usr/bin/bash', comm='bsp.sh')], 0, {}),
    ('owner: Wayland session', [game(102, [HOME + '/bsp_release/current/bin/bsp_native'], {'WAYLAND_DISPLAY': 'wayland-0'})], 0, {}),
    ('owner: Wine bsp64.exe (argv0 is the Windows path)', [game(103, ['C:\\BSP\\game\\bsp64.exe', '-w'], REAL, exe='/usr/bin/wine64-preloader', comm='bsp64.exe')], 0, {}),
    ('owner: Steam / Proton, name cut by comm', [game(104, ['Z:\\home\\u\\.steam\\steam\\steamapps\\common\\Battlestations Pacific\\BattlestationsPacific.exe'], REAL,
                                                        exe='/home/u/.steam/steam/steamapps/common/Proton 8.0/files/bin/wine64-preloader', comm='Battlestations')], 0, {}),
    ('owner: environment cannot be read', [game(105, [HOME + '/bsp_release/current/bin/bsp_native'], None)], 0, {}),
    ('hidden: our run under Xvfb :99 from the same install', [game(110, [HOME + '/bsp_release/L20.11/bin/bsp_native'], XVFB)], 1, {}),
    ('hidden: no display (SDL offscreen)', [game(111, ['../bsp_boot_rows'], {'SDL_VIDEODRIVER': 'offscreen'}, exe=HOME + '/bsp_ci/agents/lxm1/bsp_boot_rows')], 1, {}),
    ('hidden: xvfb-run display of our own Xvfb', [dict(pid=112, cmd=['Xvfb', ':100', '-screen', '0', '1280x720x24'], comm='Xvfb', uid=ME, env={}),
                                                 game(113, [HOME + '/bsp_ci/agents/lxm1/release/L20.11/bsp.sh'], {'DISPLAY': ':100'}, exe='/usr/bin/bash', comm='bsp.sh')], 1, {}),
    ('hidden: a farm run on a real display (hidden folder)', [game(114, [HOME + '/bsp_farm/salvo55/bsp_native'], REAL)], 1, {}),
    ('hidden: a run whose working folder is an agent folder', [game(115, ['./bsp_native'], REAL, exe='/tmp/x/bsp_native', cwd=HOME + '/bsp_ci/agents/a/x64')], 1, {}),
    ('free: names only in text (bash -c, tail, grep)', [game(120, ['bash', '-c', 'pgrep bsp_native; tail -F bsp_native.log'], REAL, exe='/usr/bin/bash'),
                                                       game(121, ['tail', '-F', HOME + '/bsp_ci/agents/a/run/bsp_native.log'], REAL, exe='/usr/bin/tail')], 1, {}),
    ('free: another user without a desktop, environment unreadable', [game(122, ['/opt/x/bsp_native'], None, uid=1001)], 1, {}),
    ('free: a zombie', [game(123, [HOME + '/bsp_release/current/bin/bsp_native'], REAL, state='Z')], 1, {}),
    ('plant counts by default', [game(130, ['/tmp/pg/bsp_native', '600'], dict(REAL, BSP_PLAYGUARD_PLANT='1'))], 0, {}),
    ('plant ignored with --ignore-plants', [game(131, ['/tmp/pg/bsp_native', '600'], dict(REAL, BSP_PLAYGUARD_PLANT='1'))], 1, {'ignore_plants': True}),
    ('hidden_displays from the config', [game(132, [HOME + '/bsp_release/current/bin/bsp_native'], {'DISPLAY': ':7'})], 1, {'cfg': {'hidden_displays': [':7']}}),
    ('owner_folders win over hidden_folders', [game(133, [HOME + '/bsp_release/current/bin/bsp_native'], REAL, cwd=HOME + '/bsp_ci/agents/a')], 0, {}),
]


def write(root, p):
    d = os.path.join(root, str(p['pid'])); os.makedirs(d)
    open(os.path.join(d, 'cmdline'), 'wb').write(b'\0'.join(a.encode() for a in p['cmd']) + b'\0')
    open(os.path.join(d, 'comm'), 'w').write(p['comm'] + '\n')
    open(os.path.join(d, 'status'), 'w').write('Name:\t%s\nState:\t%s (x)\nUid:\t%d\t%d\t%d\t%d\n' % (p['comm'], p.get('state', 'S'), p['uid'], p['uid'], p['uid'], p['uid']))
    if p['env'] is not None: open(os.path.join(d, 'environ'), 'wb').write(b''.join(('%s=%s' % kv).encode() + b'\0' for kv in p['env'].items()))
    for k in ('exe', 'cwd'):
        if p.get(k): open(os.path.join(d, k), 'w').write(p[k])


def run(name, procs, want, o):
    root = tempfile.mkdtemp(prefix='pgproc_')
    try:
        for p in DESK + procs: write(root, p)
        cfg = PL.config(os.path.join(root, 'none.json'), HOME)
        cfg.update({k: v for k, v in o.get('cfg', {}).items()})
        v, owner, lines = PL.scan(root, HOME, cfg, o.get('ignore_plants', False), me=ME)
        return None if v == want else '%s: exit %d, wanted %d\n    %s' % (name, v, want, '\n    '.join(lines) or 'no game process seen')
    finally: shutil.rmtree(root, ignore_errors=True)


def main():
    bad = [b for b in (run(*c) for c in CASES) if b]
    # plant of the test itself: a detector that ignores the display (every game counts) must fail the hidden cases
    keep = PL.display_no; PL.display_no = lambda d: None
    caught = run(*CASES[6]) is not None; PL.display_no = keep
    if not caught: bad.append('plant not caught: a detector blind to Xvfb displays passed the hidden case')
    print('\n'.join(bad) or 'playing_linux test: %d cases ok, plant (no display check) caught' % len(CASES)); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
