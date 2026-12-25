# run.py - what tools/linux_pkg/bsp.sh hands to the game, against the rule of the Windows launcher (src/x64/boot/launcher.cpp) (lxparity 24.12). Linux only.
#   python3 -B src/x64/clean/tests/lx_start/run.py [--plant]      exit 0 = all hold
# bsp.sh is really run (bash) in a stand-in package whose bsp_native notes what it was given (environment, open files) and does nothing else. The wanted
# files are made by launcher() below: launcher.cpp's ini() and lines, in Python. --plant: faults put into a copy of bsp.sh must each be caught.
import concurrent.futures, hashlib, os, re, shutil, signal, subprocess, sys, tempfile, time
HERE = os.path.dirname(os.path.abspath(__file__)); REPO = os.path.abspath(os.path.join(HERE, *['..'] * 5))
SH = open(os.path.join(REPO, 'tools/linux_pkg/bsp.sh'), encoding='utf-8').read()
NATIVE = '''#!/bin/bash
env | grep -E '^(G64|BSP|DXVK)_' > "$G64_HOME/env.txt"; pwd > "$G64_HOME/cwd.txt"; [ -z "$FAKE" ] || eval "$FAKE"
'''
DOC = 'user_folders/csidl_5/Battlestations-Pacific/options.txt'
SDL2 = '''#include <string.h>
static int M[2][4] = {{720, 193, 1280, 720}, {0, 0, 720, 1152}};
int SDL_Init(unsigned f) { return 0; } int SDL_GetNumVideoDisplays(void) { return 2; } const char* SDL_GetDisplayName(int i) { return i ? "SIDE" : "MAIN"; }
int SDL_GetDesktopDisplayMode(int i, int* m) { if (i < 0 || i > 1) return -1; m[1] = M[i][2]; m[2] = M[i][3]; return 0; }
int SDL_GetDisplayBounds(int i, int* r) { if (i < 0 || i > 1) return -1; memcpy(r, M[i], 16); return 0; }
'''
SELFTEST = '''import os, sys
print('SELFTEST RAN'); sys.exit(1 if os.environ.get('BAD') or sys.argv[1] != 'selftest' or not os.path.isdir(sys.argv[2]) else 0)
'''
PASS = ('same_sets', 'lose_frame', 'upscaler', 'upscaler_quality', 'post_sun', 'sun_glare', 'sun_rays', 'sun_sea')

def ini(text):                                             # launcher.cpp ini(): flat, last line wins, trimmed
    r = {}
    for l in text.lstrip('\ufeff').split('\n'):
        if not l or l[0] in ';[' or '=' not in l: continue
        k, v = l.split('=', 1); r[k.strip()] = v.strip()
    return r
def first(text, section='d3d9'):                           # GetPrivateProfileString: the section, the first line of a key
    r, s = {}, ''
    for l in text.splitlines():
        l = l.strip()
        if l[:1] == '[': s = l.strip('[]').lower()
        elif '=' in l and l[0] not in ';#' and s == section: r.setdefault(l.split('=', 1)[0].strip(), l.split('=', 1)[1].strip())
    return r

class Stand:
    """a stand-in package with the player's folders"""
    def __init__(self, text, boot=None, options=None, user=None, ultra=(), moved=False, at='lx_start_'):
        self.t = t = tempfile.mkdtemp(prefix=at); self.run = t + '/run'; self.save = t + '/save'
        self.put('pkg/bsp.sh', text); self.put('pkg/MANIFEST.tsv', 'x\n'); self.put('pkg/bin/bsp_native', NATIVE); os.chmod(t + '/pkg/bin/bsp_native', 0o755)
        for f in ('PATCHES.tsv', 'bsp_guest.exe', 'bsp_ultra.ini'): self.put('pkg/game/' + f, 'x\n')
        self.put('pkg/game/clean/replace.ini', '; package\r\nall=1\r\n[flags]\r\nflags_gpu=0\r\nflags_quality=2\r\n')
        self.put('data/scripts/x', ''); self.put('state/bsp/selftest_ok_' + hashlib.sha256(b'x\n').hexdigest()[:16], '')
        if boot is not None: self.put('run/boot.ini', boot)
        if options is not None: self.put('save/' + DOC, options)
        if user: self.put('run/boot/bsp_user.ini', user)
        if moved: self.put('save/screen_by_player', ''); self.put('save/antialias_by_player', '')
        for u in ultra: self.put(u, 'mine\n')
    def put(self, p, s): os.makedirs(os.path.dirname(self.t + '/' + p), exist_ok=True); open(self.t + '/' + p, 'w', newline='').write(s)
    def read(self, p):
        try: return open(self.t + '/' + p, encoding='utf-8', errors='replace', newline='').read()
        except OSError: return ''
    def env(self, more):
        e = {k: v for k, v in os.environ.items() if not k.startswith(('G64_', 'BSP_', 'DXVK_', 'SDL_')) and k not in ('DISPLAY', 'WAYLAND_DISPLAY')}
        e.update(XDG_DATA_HOME=self.t + '/state', BSP_GAME_DIR=self.t + '/data', BSP_RUN_DIR=self.run, BSP_SAVE_DIR=self.save, SDL_VIDEODRIVER='dummy'); e.update(more); return {k: v for k, v in e.items() if v is not None}
    def start(self, *args, **more):
        p = subprocess.Popen(['bash', self.t + '/pkg/bsp.sh', *args], env=self.env(more), stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True, stdin=subprocess.DEVNULL, start_new_session=True)
        try: self.out = p.communicate(timeout=60)[0]
        except subprocess.TimeoutExpired: os.killpg(p.pid, signal.SIGKILL); p.wait(); self.end(); raise      # a game that hangs ends with its test: each plant run left one looping for good
        self.code = p.returncode; self.d3d9 = self.read('run/d3d9.ini'); self.got = dict(l.split('=', 1) for l in self.read('run/env.txt').splitlines() if '=' in l); return self
    def end(self): subprocess.run(['chmod', '-R', 'u+w', self.t]); shutil.rmtree(self.t, ignore_errors=True)

def launcher(boot):
    """live.ini, d3d9.ini [d3d9] / [video] of launcher.cpp for this boot.ini (without the keys written only on one side: see tools/checks/lx_parity.tsv)"""
    k = ini(boot); get = lambda n, d: k.get(n) or d
    live = {'own_folders': '1'}
    for n in ('window', 'input', 'pad', 'sound', 'films', 'posted'): live[n] = get(n, '0' if n == 'posted' else '1')
    if live['sound'] == '0': live['sound'] = '2'
    vs = get('vsync', get('sync', '1')); d = {'renderer': get('renderer', '2'), 'sync': '0' if vs == '0' else '1', 'render_thread': get('render_thread', '1'), 'packet': get('packet', '0')}
    d.update({n: k[n] for n in PASS if n in k})
    return live, d, {'fps_cap': get('fps_cap', '60'), 'vsync': vs}

def live_ini(s): r = ini(s.read('run/boot/live.ini')); r.pop('monitor', None); return r   # monitor= only Linux writes (lx_parity.tsv): the case monitors() looks at it

def cases(text, only=None):
    """[(case, what is wrong)]"""
    bad = []; todo = []
    def case(f): todo.append(f); return f
    def same(name, boot):
        s = Stand(text, boot=boot).start(); live, d, v = launcher(boot); g = first(s.d3d9); w = []
        if s.code: w.append('exit %d %s' % (s.code, s.out[-200:]))
        if live_ini(s) != live: w.append('live.ini %s, the launcher %s' % (live_ini(s), live))
        for n in d:
            if g.get(n) != d[n]: w.append('[d3d9] %s=%s, the launcher %s' % (n, g.get(n), d[n]))
        for n in PASS:
            if n not in d and n in g: w.append('[d3d9] %s=%s, not in boot.ini' % (n, g[n]))
        if first(s.d3d9, 'video') != v: w.append('[video] %s, the launcher %s' % (first(s.d3d9, 'video'), v))
        s.end(); return ['%s: %s' % (name, x) for x in w]
    BOOTS = {'empty boot.ini': '', 'all off': 'window=0\r\ninput=0\r\npad=0\r\nsound=0\r\nfilms=0\r\nsync=0\r\n', 'blanks, CR, BOM': '\ufeffsound = 0 \r\n  films=0\r\n; pad=0\r\n[video]\r\n fps_cap = 144\t\r\nvsync=2\r\n',
             'last line wins, no end of line': 'fps_cap=75\nvsync=0\nfps_cap=120\nvsync=1', 'an empty value is the default': 'render_thread=\nsound=\nfps_cap=\nvsync=\nsync=0\n', 'odd lines': 'no sign\n=5\na]b=1\n$(touch x)=`touch y`\nrenderer=2\n',
             'renderer keys': 'render_thread=0\npacket=1\nshort_path=2\nshort_many=0\nupscaler=fsr2\nupscaler_quality=quality\npost_sun=0\nsun_glare=0.5\nsun_rays=0\nsun_sea=1\nsame_sets=1\nlose_frame=900\n'}
    for n, b in BOOTS.items(): todo.append(lambda n=n, b=b: same(n, b))
    @case
    def new_player():
        s = Stand(text); s.put('pkg/BUILD.txt', 'tree 5ff487a0d8cd\ngen 1\n'); s.start(); w = []; live = live_ini(s); o = s.read('save/' + DOC); want = launcher(s.read('run/boot.ini')); mode = desktop()
        if not s.read('run/boot.ini'): w.append('no boot.ini made')
        if s.read('run/build.txt') != 'pkg 5ff487a0\n': w.append('build.txt for the overlay: %r' % s.read('run/build.txt'))
        if (live, first(s.d3d9, 'video')) != (want[0], want[2]) or live.get('sound') != '1' or live.get('films') != '1': w.append('sound / films / VSync are not on: %s %s' % (live, first(s.d3d9, 'video')))
        if 'Fullscreen 1\r\n' not in o or 'Resolution %s\r\n' % mode not in o: w.append('options.txt is not full screen in the desktop size %s: %r' % (mode, o[:90]))
        s.put('save/' + DOC, o.replace('Fullscreen 1', 'Fullscreen 0').replace('Resolution ' + mode, 'Resolution 1280 720')); s.start()
        if 'Fullscreen 0' not in s.read('save/' + DOC): w.append('the window the player picked is taken away at the next start')
        os.remove(s.save + '/' + DOC); s.start(); again = s.read('save/' + DOC)      # the player deletes options.txt to begin anew: as at the first start
        if again != o: w.append('options.txt deleted: the new one is %r, at the first start %r' % (again[:80], o[:80]))
        s.end(); return ['new player: ' + x for x in w]
    @case
    def empty_options():                                   # 0 bytes (a crash, the disk was full): bsp.sh begins anew as without the file; handed to the game it was 640 x 480, no anti-aliasing
        w = []; mode = desktop(); s = Stand(text).start(); o = s.read('save/' + DOC); s.end()
        for name, more, marks in (('new', {}, False), ('later', {}, True), ('hidden', dict(BSP_OFFSCREEN='1'), False)):
            s = Stand(text, options='', moved=marks).start(**more); got = s.read('save/' + DOC); want = o if not more else o.replace('Fullscreen 1', 'Fullscreen 0').replace('Resolution ' + mode, 'Resolution 1280 720')
            if got != want: w.append('%s: %r, without the file %r' % (name, got[:60], want[:60]))
            s.end()
        s = Stand(text); s.put('save/' + DOC, ''); os.remove(s.save + '/' + DOC); os.symlink('/dev/full', s.save + '/' + DOC + '.new'); s.start()   # no room for the file: none at all, the game then makes its own
        if s.code or os.path.lexists(s.save + '/' + DOC): w.append('disk full: exit %s, options.txt is there' % s.code)   # not read: /dev/full never ends
        s.end(); return ['empty options.txt: ' + x for x in w]
    @case
    def first_ever():                                      # nothing of the player there yet: no XDG_DATA_HOME, blanks and an accent in every path, the package read-only, the self-test for the first time
        w = []; s = Stand(text, at='lx start \u00e4 '); shutil.rmtree(s.t + '/state'); s.put('pkg/check/bsppkg.py', SELFTEST); tree = sorted(os.listdir(s.t + '/pkg'))
        for d, _, fs in os.walk(s.t + '/pkg'):
            for f in fs: os.chmod(d + '/' + f, 0o555)
            os.chmod(d, 0o555)
        home = s.t + '/my home'; os.mkdir(home); H = dict(HOME=home, XDG_DATA_HOME=None, BSP_RUN_DIR=None, BSP_SAVE_DIR=None, BSP_GAME_DIR=None); me = home + '/.local/share/bsp'
        def tested(): return s.out.count('SELFTEST RAN')
        s.start(**H)
        if s.code != 1 or 'no game folder' not in s.out or me + '/bsp.conf' not in s.out: w.append('without a game folder: exit %s %r' % (s.code, s.out[-200:]))
        if tested() != 1: w.append('the first start ran the self-test %d times' % tested())
        s.put('my home/.local/share/bsp/bsp.conf', 'game_dir=' + s.t + '/data\n'); s.start(**H); got = dict(l.split('=', 1) for l in s.read('my home/.local/share/bsp/run/env.txt').splitlines() if '=' in l)
        want = dict(G64_HOME=me + '/run/', G64_GUEST=s.t + '/pkg/game/bsp_guest.exe', G64_INI=s.t + '/pkg/game/bsp_ultra.ini', G64_BASE=s.t + '/data', G64_OVERLAY=me + '/save')
        if s.code or {k: got.get(k) for k in want} != want: w.append('exit %s, the game got %s' % (s.code, {k: got.get(k) for k in want}))
        if tested(): w.append('the self-test runs again at the second start')
        if first(s.read('my home/.local/share/bsp/run/d3d9.ini')).get('analysis') != s.t + '/pkg/game/analysis': w.append('analysis= %s' % first(s.read('my home/.local/share/bsp/run/d3d9.ini')).get('analysis'))
        if 'Fullscreen 1\r\nResolution %s\r\n' % desktop() not in s.read('my home/.local/share/bsp/save/' + DOC): w.append('options.txt %r' % s.read('my home/.local/share/bsp/save/' + DOC)[:90])
        for m in ('antialias_by_player', 'screen_by_player'):
            if not os.path.exists(me + '/save/' + m): w.append('no ' + m)
        s.start(**H)
        if s.code: w.append('the start after it: exit %s %r' % (s.code, s.out[-200:]))
        if sorted(os.listdir(s.t + '/pkg')) != tree: w.append('something was written into the package: %s' % os.listdir(s.t + '/pkg'))
        shutil.rmtree(me); s.start(BAD='1', **H)
        if s.code != 1 or 'self-test found problems' not in s.out or os.path.exists(me): w.append('a failed self-test: exit %s, %s' % (s.code, os.path.exists(me)))
        s.end(); return ['first start ever: ' + x for x in w]
    @case
    def who():
        w = []; auto = '[signin]\r\nmode=auto\r\n'; own = '[signin]\r\nmode=auto\r\nname=Ann\r\n'
        for more, old, want in (({}, None, ''), ({}, auto, ''), ({}, own, own), (dict(BSP_OFFSCREEN='1'), None, auto), (dict(G64_TEST='x'), None, auto), (dict(G64_INPUT='x'), None, auto)):
            s = Stand(text)
            if old: s.put('save/xlive_stub.ini', old)
            s.start(**more)
            if s.read('save/xlive_stub.ini') != want: w.append('%s, file before %r: now %r' % (more or 'player', old, s.read('save/xlive_stub.ini')))
            s.end()
        return ['who plays: ' + x for x in w]
    @case
    def old_player():
        w = []; mode = desktop(); old = 'Language x\r\nFullscreen %s\r\nResolution %s\r\nAntialias 8\r\n'
        for f, r, want in (('0', '1280 720', ('1', mode)), ('0', '1600 900', ('0', '1600 900')), ('1', '1280 720', ('1', '1280 720'))):
            s = Stand(text, options=old % (f, r)).start()
            if s.read('save/' + DOC) != old % want: w.append('Fullscreen %s, %s became %r' % (f, r, s.read('save/' + DOC)))
            s.end()
        return ['old options.txt: ' + x for x in w]
    @case
    def hidden():
        w = []
        for more in (dict(BSP_OFFSCREEN='1'), dict(G64_LIVE_window='0')):
            s = Stand(text, boot='sound=1\nfilms=1\nvsync=1\nfps_cap=60\n').start(**more); live = ini(s.read('run/boot/live.ini'))
            if [live.get(n) for n in ('window', 'sound', 'films')] != ['0'] * 3: w.append('%s: live.ini %s' % (more, live))
            if first(s.d3d9).get('sync') != '0' or first(s.d3d9, 'video'): w.append('%s: a hidden run waits for the display' % more)
            if first(s.d3d9).get('offscreen') != more.get('BSP_OFFSCREEN', '0'): w.append('offscreen')
            if 'Resolution 1280 720' not in s.read('save/' + DOC) or 'Fullscreen 0' not in s.read('save/' + DOC): w.append('options.txt of a hidden run changed')
            if os.path.exists(s.save + '/screen_by_player'): w.append('a hidden run spends the one move of the screen mode')
            s.end()
        return ['hidden run: ' + x for x in w]
    @case
    def extra():
        s = Stand(text, boot='msaa=2\nupscaler=taa\n').start(BSP_D3D9_EXTRA=r'upscaler=fsr1\nshot_clock=5\n[video]\nfps_cap=0', BSP_RENDER_OPTIONS='rt=off'); g = first(s.d3d9); w = []
        if (g.get('upscaler'), g.get('shot_clock'), g.get('msaa')) != ('fsr1', '5', '2'): w.append('BSP_D3D9_EXTRA does not win: %s' % g)
        if first(s.d3d9, 'video') != {'fps_cap': '0'}: w.append('[video] of BSP_D3D9_EXTRA: %s' % first(s.d3d9, 'video'))
        if not g.get('options', '').endswith(',rt=off'): w.append('BSP_RENDER_OPTIONS lost')
        s.end(); return ['extra: ' + x for x in w]
    @case
    def options_line():
        s = Stand(text, boot='options=lean=2,msaa=2\n', user='[render]\r\naniso=4\r\n').start(); g = first(s.d3d9).get('options'); s.end()
        return [] if g == 'lean=2,msaa=2' else ['options= of boot.ini replaces the built-in ones and the menu (ring.cpp): got %s' % g]
    @case
    def switches():
        s = Stand(text, boot='less_draws=0\nflags_gpu=1\nflags_quality=3\nargs=skipLogos  skipTitle\nlimit=77\n').start(); r = s.read('run/clean/replace.ini'); w = []
        if '\r\nless_draws=0\r\n' not in r or not r.endswith('[flags]\r\nflags_gpu=1\r\nflags_quality=3\r\n') or r.count('flags_gpu=') != 2: w.append('replace.ini %r' % r[-120:])
        if s.got.get('G64_ARGS') != 'skipLogos  skipTitle' or s.got.get('G64_LIMIT') != '77': w.append('args / limit: %s %s' % (s.got.get('G64_ARGS'), s.got.get('G64_LIMIT')))
        s.start('one', 'two', G64_LIMIT='5')
        if (s.got.get('G64_ARGS'), s.got.get('G64_LIMIT')) != ('one two', '5'): w.append('the command line does not win')
        if s.read('run/clean/replace.ini').count('flags_gpu=') != 2: w.append('replace.ini grows at every start')
        s.end(); return ['switches: ' + x for x in w]
    @case
    def language():                                        # bsp_ultra.ini [loc] language= is the language of a new player (Windows: no Language line, the game takes the first of its list)
        w = []
        for name, t, want in (('none', '[loc]\r\n; language=x\r\nlanguage=\r\n[turnloss]\r\nlanguage=no\r\n', 'englishauthentic'), ('bsp_vi', '[a]\r\nlanguage=no\r\n[LOC]\r\nLanguage = bsp_vi \r\nlanguage=bsp_th\r\n[b]\r\n', 'bsp_vi')):
            for at, options in (('save', None), ('data', None), ('pkg/game', None), ('save', 'Language german\r\nAntialias 8\r\n')):
                s = Stand(text, options=options); s.put(at + '/bsp_ultra.ini', t); s.start(); got = re.findall(r'^Language (.*)\r$', s.read('save/' + DOC), re.M); s.end()
                if got != ['german' if options else want]: w.append('%s in %s: %s' % (name, at, got))
        return ['language: ' + x for x in w]
    @case
    def ultra():
        w = []
        for files, want in (((), '/pkg/game/bsp_ultra.ini'), (('data/BSP_Ultra.ini',), '/data/BSP_Ultra.ini'), (('data/bsp_ultra.ini', 'save/bsp_ultra.ini'), '/save/bsp_ultra.ini')):
            s = Stand(text, ultra=files).start()
            if s.got.get('G64_INI') != s.t + want: w.append('%s -> %s' % (files, s.got.get('G64_INI')))
            s.end()
        return ['bsp_ultra.ini: ' + x for x in w]
    @case
    def twice():
        s = Stand(text); w = []; p = subprocess.Popen(['bash', s.t + '/pkg/bsp.sh'], env=s.env(dict(FAKE='touch $G64_HOME/up; exec sleep 20')), stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
        for _ in range(100):
            if os.path.exists(s.run + '/up'): break
            time.sleep(0.05)
        a = s.start()
        if a.code != 1 or 'already running' not in a.out: w.append('a second start is not refused: exit %s %s' % (a.code, a.out[-100:]))
        t = time.time(); p.send_signal(signal.SIGTERM); c = p.wait(20)
        if c != 143 or time.time() - t > 5: w.append('SIGTERM to bsp.sh does not reach the game: exit %s after %.1f s' % (c, time.time() - t))
        if s.start().code: w.append('refused although the game is gone')
        s.end(); return ['two starts: ' + x for x in w]
    @case
    def locked():
        w = []
        if os.geteuid() == 0: print('SKIP part: root may write everywhere'); return []
        for p in ('save', 'run/boot'):
            s = Stand(text); s.put('save/user_folders/x', ''); os.makedirs(s.run + '/boot', exist_ok=True); os.chmod(s.t + '/' + p, 0o555); s.start(); os.chmod(s.t + '/' + p, 0o755)
            if s.code != 1 or 'cannot write into' not in s.out or s.got: w.append('%s: exit %s, said %r, the game was started: %s' % (p, s.code, s.out[-120:], bool(s.got)))
            s.end()
        return ['a folder nobody may write in: ' + x for x in w]
    @case
    def errors():
        w = []; stop = 'echo "[ 1.0 t1] STOP: missing game file: x.lan" > guest64.log; exit 3'
        for fake, code, say in (('exit 0', 0, ''), ('exit 98', 98, ''), (stop, 3, 'missing game file: x.lan'), ('kill -SEGV $$', 139, 'code 139'), ('echo "ring: the renderer did not start" > guest64.log; trap "exit 98" TERM; sleep 0.1; while :; do sleep 0.1; done', 1, 'Vulkan')):
            s = Stand(text).start(FAKE=fake); told = s.read('run/start.txt')
            if s.code != code or bool(say) != bool(told) or say not in told or say not in s.out: w.append('"%s": exit %s (want %s), said %r' % (fake[:40], s.code, code, told[:100]))
            s.end()
        return ['how it ended: ' + x for x in w]
    @case
    def logs():
        s = Stand(text); w = []
        for i in range(6): s.start(FAKE='echo run%d > guest64.log; echo out%d' % (i, i))
        for f, m in (('guest64.log', 'run'), ('out.txt', 'out')):
            got = [s.read('run/' + f + e).strip() for e in ('', '.previous1', '.previous2', '.previous3', '.previous4', '.previous5')]
            if got != [m + str(5 - i) for i in range(5)] + ['']: w.append('%s: %s' % (f, got))
        s.start(FAKE='echo hello', G64_TEST='x')
        if 'hello' not in s.out: w.append('a test run lost its stdout')
        s.end(); return ['logs: ' + x for x in w]
    @case
    def monitors():                                        # two of them (SDL2 above), the main one not at 0,0: --monitor, boot.ini's line, a number that is not there, the size of each
        if not shutil.which('gcc'): print('SKIP part: no gcc, no two monitors'); return []
        s = Stand(text, boot='window=1\r\nfilms=1\r\n[video]\r\nfps_cap=75\r\n'); s.put('xr/s.c', SDL2); subprocess.run(['gcc', '-shared', '-fPIC', '-o', s.t + '/xr/libSDL2-2.0.so.0', s.t + '/xr/s.c'], check=True); w = []; L = dict(LD_LIBRARY_PATH=s.t + '/xr')
        def now(name, mon, size, *args):
            s.start(*args, **L); live = ini(s.read('run/boot/live.ini')).get('monitor'); res = re.findall(r'^Resolution (.*)\r$', s.read('save/' + DOC), re.M)
            if live != mon or res != [size]: w.append('%s: monitor %s, %s; wanted %s, %s' % (name, live, res, mon, size))
            if 'MONITOR %s ' % mon not in s.out or sum('<- the game' in l for l in s.out.splitlines()) != 1: w.append('%s: the list of monitors: %r' % (name, s.out[-200:]))
            if args[2:] and s.got.get('G64_ARGS') != ' '.join(args[2:]): w.append('%s: the arguments after --monitor: %r' % (name, s.got.get('G64_ARGS')))
        now('an old boot.ini', '0', '1280 720'); b = s.read('run/boot.ini')
        if b.count('monitor=0') != 1 or b.index('monitor=0') > b.index('[video]') or 'fps_cap=75' not in b: w.append('the line in an old boot.ini: %r' % b)
        now('--monitor 1', '1', '720 1152', '--monitor', '1', 'skipLogos'); now('back', '0', '1280 720')
        s.put('save/' + DOC, s.read('save/' + DOC).replace('Resolution 1280 720', 'Resolution 1024 768')); now('the size picked by the player', '0', '1024 768'); now('--monitor=1', '1', '720 1152', '--monitor=1'); now('back to the picked size', '0', '1024 768')
        now('a number that is not there', '0', '1024 768', '--monitor', '7')
        if 'monitor 7 is not there' not in s.out: w.append('nothing said about monitor 7: %r' % s.out[-200:])
        s.put('run/boot.ini', s.read('run/boot.ini').replace('monitor=0', 'monitor=1')); now('boot.ini monitor=1', '1', '720 1152')
        s.end(); return ['monitors: ' + x for x in w]
    with concurrent.futures.ThreadPoolExecutor(3) as pool:
        for r in pool.map(lambda f: f(), [f for f in todo if only is None or getattr(f, '__name__', '') in only]): bad += r
    return bad, len(todo)

def desktop():
    r = subprocess.run([sys.executable, '-I', '-c', 'import ctypes as c\ns=c.CDLL("libSDL2-2.0.so.0");m=(c.c_int*8)()\ns.SDL_Init(32);s.SDL_GetDesktopDisplayMode(0,m);print(m[1],m[2])'], env=dict(os.environ, SDL_VIDEODRIVER='dummy'), capture_output=True, text=True); return r.stdout.strip()

PLANTS = [('the monitor is not handed to the game (until 25.12)', 'echo "monitor=$MON"', ':', ['monitors']), ('a wrong monitor number goes through', 'the main one (0)"; MON=0', 'the main one (0)"', ['monitors']), ('the size of the other monitor', 'NEW="${NEW:-$MSIZE}"', 'NEW="$NOW"', ['monitors']),
          ('live.ini not written: no sound, no films (until 24.12)', '> "$RUN/boot/live.ini"', '> /dev/null', ['new_player', '<lambda>']), ('sound=0 stays 0', 'G=2', 'G=0', ['<lambda>']),
          ('the game waits for the renderer (until 24.12)', 'get render_thread 1', 'get render_thread 0', ['<lambda>']), ('every draw offered to a packet nobody opens (until 24.12)', 'put packet "$G"', ':', ['<lambda>']),
          ('no profile screen (until 24.12)', '&& rm -f "$STUB"', '&& true', ['who']), ('a test run waits at the profile screen', '[ -z "$G64_TEST$G64_INPUT" ]', 'true', ['who']),
          ('no [video]', "if [ $PLAYER = 1 ] && ! grep -q '^\\[video", "if false && ! grep -q '^\\[video", ['new_player']), ('sound in a hidden run', '0window|0sound|0films) G=0', '0window) G=0', ['hidden']),
          ('a hidden run waits for the display', '[ $PLAYER = 1 ] || VS=0', ':', ['hidden']), ('a small window again', 'FULL=1; SIZE="$MSIZE"', 'FULL=0', ['new_player']),
          ('options.txt deleted: a small window (until 25.12)', 'FULL=1; SIZE="$MSIZE"', '[ -f "$SCBY" ] || { FULL=1; SIZE="$MSIZE"; }', ['new_player']),
          ('the screen mode reset at every start', 'if [ ! -f "$SCBY" ]; then', 'if true; then', ['new_player']), ('the first line of a key wins', '&& K["$k"]="$T"', '&& K["$k"]="${K["$k"]-$T}"', ['<lambda>']),
          ('BSP_D3D9_EXTRA loses', 'put() { grep -q "^$1=" <<< "$EX" ||', 'put() {', ['extra']), ('the package\'s bsp_ultra.ini always', 'G64_INI="${INI:-$ROOT/game/bsp_ultra.ini}"', 'G64_INI="$ROOT/game/bsp_ultra.ini"', ['ultra']),
          ('flags_gpu lost', 'for n in flags_gpu flags_quality; do', 'for n in flags_quality; do', ['switches']), ('args lost', 'export G64_ARGS="${K[args]}"', ':', ['switches']),
          ('an empty options.txt goes to the game (until 25.12)', '[ -s "$OPTS" ] || rm -f "$OPTS"', ':', ['empty_options']),
          ('a cut options.txt when the disk is full (until 25.12)', '> "$OPTS.new" 2>/dev/null && mv -f "$OPTS.new" "$OPTS" || rm -f "$OPTS.new"', '> "$OPTS.new"; mv -f "$OPTS.new" "$OPTS"', ['empty_options']),
          ('a read-only package stops the second start (until 25.12)', 'cp -f --no-preserve=mode "$ROOT/game/PATCHES.tsv"', 'cp "$ROOT/game/PATCHES.tsv"', ['first_ever']),
          ('the self-test at every start', '&& : > "$MARK"', '', ['first_ever']), ('a blank in the path of the package', '"$ROOT/bin/bsp_native" > out.txt', '$ROOT/bin/bsp_native > out.txt', ['first_ever']),
          ('[loc] language= says nothing to a new player (until 25.12)', "printf 'Language '\"${LOC:-englishauthentic}\"", "printf 'Language '\"englishauthentic\"", ['language']),
          ('a locked save folder says nothing (until 25.12)', '[ -z "$NOW" ] ||', 'true ||', ['locked']), ('no lock', '! flock -n 9', 'false', ['twice']), ('SIGTERM stays with bsp.sh', "trap 'kill -TERM $P 2>/dev/null' TERM INT HUP", "trap ':' TERM INT HUP", ['twice']),
          ('a STOP says nothing', '| tee start.txt >&2', '> /dev/null', ['errors']), ('a black screen stays', "'the renderer did not start|no renderer linked'", "'zzz'", ['errors']), ('one old log only', 'for i in 3 2 1; do', 'for i in 1; do', ['logs'])]
def main():
    if os.name == 'nt' or not shutil.which('bash'): print('SKIP: lx_start needs Linux'); return 0
    if not desktop(): print('SKIP part: no libSDL2, the desktop size cannot be asked')
    bad, n = cases(SH)
    if '--plant' in sys.argv:
        def plant(p):                                      # mostly waiting: a few at once
            name, old, new, only = p
            if SH.count(old) != 1: return name, None
            try: return name, cases(SH.replace(old, new), only)[0]
            except subprocess.TimeoutExpired: return name, ['the start hangs']
        with concurrent.futures.ThreadPoolExecutor(5) as pool:
            for name, w in pool.map(plant, PLANTS):
                print('plant %-52s %s' % (name[:52], 'its place is gone from bsp.sh' if w is None else 'caught: ' + w[0][:110] if w else 'NOT caught'))
                if not w: bad.append('plant "%s" not caught' % name)
    for b in bad: print('FAIL', b)
    print('LX_START', 'FAIL' if bad else 'PASS', '%d cases, %d plants' % (n, len(PLANTS) if '--plant' in sys.argv else 0)); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
