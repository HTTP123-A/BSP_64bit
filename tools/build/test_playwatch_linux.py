#!/usr/bin/env python3
"""test_playwatch_linux.py - what may tools/build/playwatch_linux.py stop on big while the owner plays? Only our own hidden jobs.
  python -B tools/build/test_playwatch_linux.py [--plant]         fake /proc machines (no real process is read or signalled; Linux and Windows)
  python3 -B tools/build/test_playwatch_linux.py --live DIR       Linux, NOT on big: starts harmless sleepers in DIR + a test watcher (--test-dir DIR:
                                                                  it can only see processes of DIR; DIR outside ~/bsp_ci), checks real SIGSTOP / SIGCONT / nice / end
Fake machine: the owner logs in with the same user (uid 1000) as our ssh jobs, as on big. Every process of the list says whether it may be touched.
--plant: every rule of protector() is taken away in turn (and all at once): the cases must notice each one. Exit 0 = ok."""
import os, shutil, signal, subprocess, sys, tempfile, time
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import playing_linux as PL, playwatch_linux as PW

H, ME = '/home/u', 1000
APP = '0::/user.slice/user-1000.slice/user@1000.service/app.slice/'
SSH = '0::/user.slice/user-1000.slice/session-77.scope'
GDM = '0::/user.slice/user-1000.slice/session-873.scope'
REAL, XV = {'DISPLAY': ':1'}, {'DISPLAY': ':200'}
NO, STOP, NICE, END = 'never', 'stop', 'nice only', 'end'


def P(pid, want, cmd, env, comm=None, exe=None, cwd=H, cg=SSH, ppid=1, uid=ME):
    return dict(pid=pid, want=want, cmd=cmd, env=env, comm=(comm or os.path.basename(cmd[0]))[:15], exe=exe or cmd[0], cwd=cwd, cg=cg, ppid=ppid, uid=uid)


DESK = [P(10, NO, ['/usr/lib/xorg/Xorg', 'vt2'], {}, cg=GDM), P(11, NO, ['/usr/bin/gnome-shell'], REAL, cg=APP + 'org.gnome.Shell@x11.service'),
        P(12, NO, ['/usr/bin/sunshine'], REAL, cg=APP + 'app-dev.lizardbyte.app.Sunshine.service', cwd=H + '/bsp_ci'),
        P(13, NO, [H + '/bsp_ci/tools/login_helper'], {}, cg=GDM)]
GAME = [P(100, NO, ['/bin/bash', H + '/bsp_release/current/bsp.sh'], REAL, comm='bsp.sh', exe='/usr/bin/bash', cg=APP + 'app-gnome-bsp-100.scope', ppid=11),
        P(101, NO, [H + '/bsp_release/current/bin/bsp_native'], REAL, exe=H + '/bsp_release/L20.11/bin/bsp_native', cg=APP + 'app-gnome-bsp-100.scope', ppid=100, cwd=H + '/bsp_ci/game_data_b2011')]
JOBS = [P(200, STOP, [H + '/bsp_ci/agents/a/pkg/bin/bsp_native'], XV), P(201, STOP, ['Xvfb', ':200', '-screen', '0', '1280x720x24'], {}, exe='/usr/bin/Xvfb'),
        P(202, STOP, ['make', '-j14'], {}, exe='/usr/bin/make', cwd=H + '/bsp_ci/agents/a/x64'), P(203, NICE, ['bash', H + '/bsp_ci/agents/a/run.sh'], {}, exe='/usr/bin/bash'),
        P(204, STOP, [H + '/bsp_release/L20.11/bin/bsp_native'], {'SDL_VIDEODRIVER': 'offscreen'}), P(205, END, ['python3', '-u', H + '/bsp_ci/remote_cl.py'], {}, exe='/usr/bin/python3.10', comm='python3'),
        P(206, STOP, ['C:\\cl.exe', '/c'], {'WINEPREFIX': H + '/bsp_ci/wcroot/prefix'}, exe='/usr/bin/wine64-preloader', comm='cl.exe'),
        P(207, NO, ['/opt/x/run', H + '/bsp_ci/x'], {}, uid=1001), P(208, NO, ['python3', H + '/bsp_ci/playguard/playwatch_linux.py'], {}, exe='/usr/bin/python3.10', comm='python3'),
        P(209, NO, ['ssh', 'x'], {}, cwd=H + '/bsp_ci'), P(210, NO, ['tar', '-cf', '-', H + '/private_work/a'], {}, cwd=H + '/bsp_ci')]
CASES = [  # (name, processes besides the desktop and our jobs)
    ('the installed game, started from the desktop', GAME),
    ('terminal and editor of the owner standing in our folders', GAME + [
        P(110, NO, ['bash'], REAL, exe='/usr/bin/bash', cwd=H + '/bsp_ci', cg=APP + 'app-org.gnome.Terminal.slice/vte-spawn-1.scope'),
        P(111, NO, ['/usr/bin/gedit', H + '/bsp_ci/notes.txt'], REAL, cg=SSH), P(112, NO, ['/usr/bin/nautilus', H + '/bsp_ci'], {'WAYLAND_DISPLAY': 'wayland-0', 'DISPLAY': ':200'}),
        P(113, NO, ['less', H + '/bsp_ci/a.log'], {}, exe='/usr/bin/less', cg=APP + 'app-org.gnome.Terminal.slice/vte-spawn-1.scope')]),
    ('a train package started by the owner from our folder, beside the installed game', GAME + [P(115, NO, [H + '/bsp_ci/agents/train1/pkg/bin/bsp_native'], REAL)]),
    ('the game started over ssh with DISPLAY=:1: its parents and children', [
        P(120, NO, ['bash', H + '/bsp_ci/start_owner.sh'], {}, exe='/usr/bin/bash'), P(121, NO, [H + '/bsp_release/current/bin/bsp_native'], REAL, ppid=120),
        P(122, NO, [H + '/bsp_ci/thirdparty/overlay'], {}, ppid=121)]),
    ('the Wine game: the wineserver a hidden job of the same prefix had started', [
        P(130, NO, ['C:\\BSP\\bsp64.exe'], dict(REAL, WINEPREFIX=H + '/bsp_ci/wine/pfx'), exe='/usr/bin/wine64-preloader', comm='bsp64.exe'),
        P(131, NO, [H + '/bsp_ci/wine/bin/wineserver'], dict(XV, WINEPREFIX=H + '/bsp_ci/wine/pfx/')), P(132, STOP, [H + '/bsp_ci/wine/bin/wineserver'], dict(XV, WINEPREFIX=H + '/bsp_ci/wine/pfx2'))]),
    ('flatpak program: DISPLAY :99 is the real display renamed, a test Xvfb :99 runs', GAME + [
        P(140, NO, ['Xvfb', ':99'], {}, uid=1001, exe='/usr/bin/Xvfb'), P(141, NO, ['/app/bin/viewer'], {'DISPLAY': ':99.0', 'container': 'flatpak'}, cwd=H + '/bsp_ci')]),
    ('unreadable processes', GAME + [P(150, NO, [H + '/bsp_ci/agents/a/tool'], None), P(151, NO, [H + '/bsp_ci/agents/a/tool'], {}, cg='')]),
]


def write(root, p):
    d = os.path.join(root, str(p['pid'])); os.makedirs(d)
    w = lambda n, t: open(os.path.join(d, n), 'wb').write(t.encode())
    w('cmdline', '\0'.join(p['cmd']) + '\0'); w('comm', p['comm'] + '\n'); w('cgroup', p['cg'] + '\n'); w('exe', p['exe']); w('cwd', p['cwd'])
    w('status', 'Name:\t%s\nState:\tS (x)\nUid:\t%d\t%d\n' % (p['comm'], p['uid'], p['uid']))
    w('stat', '%d (%s) S %d 1 1 0 -1 %s\n' % (p['pid'], p['comm'], p['ppid'], ' '.join(['0'] * 13 + [str(5000 + p['pid'])] + ['0'] * 5)))
    if p['env'] is not None: w('environ', ''.join('%s=%s\0' % kv for kv in p['env'].items()))


READ = {}


def machine(name, procs):
    """the fake machine as playing_linux.Proc objects, read once from a fake /proc folder (the plants use them again)"""
    if name not in READ:
        root = tempfile.mkdtemp(prefix='pwproc_')
        try:
            for p in procs: write(root, p)
            READ[name] = PL.all_procs(root)
            for p in READ[name]: p.env()
        finally: shutil.rmtree(root, ignore_errors=True)
    return READ[name]


def run(name, extra):
    bad = []; procs = DESK + JOBS + extra; have = machine(name, procs); cfg = dict(PL.config(os.path.join(H, 'none.json'), H), never_dirs=['private_work'])
    if len(have) != len(procs): bad.append('%s: %d processes read, %d written' % (name, len(have), len(procs)))
    if PL.scan(None, H, cfg, True, ME, have)[0] != 0: bad.append('%s: the owner is not seen' % name)
    keep = PL.all_procs; PL.all_procs = lambda root='/proc': have
    try: got = {p.pid: END if k == 'worker' else STOP if heavy else NICE for p, heavy, k in PW.select(None, 'fake', ME, H, cfg)}
    finally: PL.all_procs = keep
    for p in procs:
        g = got.get(p['pid'], NO)
        if g != p['want']: bad.append('%s: %d %s: %s, wanted %s' % (name, p['pid'], ' '.join(p['cmd'])[:70], g, p['want']))
    return bad


def fake():
    bad = [b for c in CASES for b in run(*c)]
    print('\n'.join(bad) or 'playwatch test: %d machines, %d processes: only our own jobs are touched' % (len(CASES), sum(len(DESK + JOBS + c[1]) for c in CASES)))
    return bad


def plants():
    """each protection off in turn"""
    keep = PW.protector; names = ['cannot be read', "the owner's game, its parents", '(WAYLAND_DISPLAY)', '(DISPLAY)', 'started by the desktop', 'a flatpak program', 'shares the Wine prefix', '']
    missed = []
    for n in names:
        def off(*a, _n=n):
            f = keep(*a); return lambda p: None if (f(p) or '').find(_n) >= 0 else f(p)
        PW.protector = off; caught = [b for c in CASES for b in run(*c)]; PW.protector = keep
        print('plant: rule "%s" off -> %s' % (n or 'all rules', 'caught: ' + caught[0] if caught else 'NOT CAUGHT'))
        if not caught: missed.append(n)
    print('%d plants, %d caught' % (len(names), len(names) - len(missed))); return missed


def live(d):
    d = os.path.realpath(d); shutil.rmtree(d, ignore_errors=True); jobs = d + '/jobs'; os.makedirs(jobs); os.makedirs(d + '/desk')
    if os.path.isdir(os.path.expanduser('~/bsp_ci/playguard')): print('refused: this is big (the owner\'s machine)'); return ['big']
    if PL.under(d, PL.config()['hidden_folders']): print('refused: %s is one of the hidden folders, the fake owner game would not count there' % d); return ['folder']
    here = os.path.dirname(os.path.abspath(__file__)); kids = {}; bad = []
    base = {k: v for k, v in os.environ.items() if k not in ('DISPLAY', 'WAYLAND_DISPLAY')}
    def start(name, path, env, args=('600',)):
        os.makedirs(os.path.dirname(path), exist_ok=True)
        if not os.path.exists(path): shutil.copy('/bin/sleep', path)
        kids[name] = subprocess.Popen([path] + list(args), env=dict(base, **env), cwd=os.path.dirname(path), stdin=subprocess.DEVNULL); return kids[name]
    def st(name): return PW.stat_of(kids[name].pid)[0]
    def ni(name): return os.getpriority(os.PRIO_PROCESS, kids[name].pid)
    def check(what, ok):
        print('  %s %s' % ('ok  ' if ok else 'FAIL', what)); ok or bad.append(what)
    def until(f, s=8):
        t = time.time()
        while time.time() - t < s:
            if f(): return True
            time.sleep(0.2)
        return False
    watch = lambda: subprocess.Popen([sys.executable, '-B', here + '/playwatch_linux.py', '--test-dir', d, '--interval', '0.5'], stdin=subprocess.DEVNULL)
    w = None
    try:
        start('job', jobs + '/crunch', {}); start('hidden game', jobs + '/bsp_native', {}); start('editor', d + '/desk/editor', {'DISPLAY': ':0'})
        w = watch(); time.sleep(2.5)
        check('nobody plays: the job runs, nice unchanged', st('job') == 'S' and ni('job') < 19)
        start('owner game', d + '/desk/bsp_native', {'DISPLAY': ':0', 'BSP_PLAYGUARD_PLANT': '1'})
        check('owner plays: job and hidden game stopped', until(lambda: st('job') == 'T' and st('hidden game') == 'T'))
        check('job reniced to 19', ni('job') == 19); time.sleep(1.5)
        check("the owner's game runs, nice unchanged", st('owner game') == 'S' and ni('owner game') < 19)
        check("the owner's editor (real display, in the watched folder) runs, nice unchanged", st('editor') == 'S' and ni('editor') < 19)
        w.kill(); w.wait(); start('late job', jobs + '/late', {}); w = watch()
        check('watcher killed (-9) and started again: still stopped, a new job is stopped too', until(lambda: st('late job') == 'T') and st('job') == 'T')
        kids['owner game'].kill(); kids['owner game'].wait()
        check('play ended: everything resumed', until(lambda: st('job') == st('hidden game') == st('late job') == 'S'))
        os.kill(kids['job'].pid, signal.SIGSTOP); start('owner game', d + '/desk/bsp_native', {'WAYLAND_DISPLAY': 'wayland-0', 'BSP_PLAYGUARD_PLANT': '1'})
        was = until(lambda: st('late job') == 'T'); w.terminate(); w.wait()
        check('SIGTERM of the watcher resumes what it stopped, not what someone else had stopped', was and until(lambda: st('late job') == 'S') and st('job') == 'T')
    finally:
        if w and w.poll() is None: w.terminate(); w.wait()
        for k in kids.values():
            if k.poll() is None: k.kill(); k.wait()
    print(open(d + '/.watch/watch.log').read()); shutil.rmtree(d, ignore_errors=True)
    print('playwatch live test: %s' % ('ok' if not bad else 'FAILED: ' + '; '.join(bad))); return bad


if __name__ == '__main__':
    a = sys.argv[1:]
    if '--live' in a: sys.exit(1 if live(a[a.index('--live') + 1]) else 0)
    r = fake()
    if '--plant' in a: r += plants()
    sys.exit(1 if r else 0)
