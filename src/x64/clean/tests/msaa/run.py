# run.py - Anti-aliasing of Options > Graphics reaches the renderer: no launcher file or template may lower it (lxmsaa 23.12). Windows (cl) and Linux (g++).
#   python -B src/x64/clean/tests/msaa/run.py      exit 0 = all hold
# 1. msaa_test.cpp: the rule of renderer/src/host_dx11/msaa_use.h.  2. the sites that use it.  3. tools/linux_pkg/bsp.sh really run (bash) in a stand-in
# package with a bsp_native that does nothing: the d3d9.ini and options.txt it leaves are given to the rule. Plants: msaa=1 back in bsp.sh, "Antialias 0"
# back in its options.txt, no move of the old options.txt: each must be caught. Without bash (Windows PC without Git) part 3 says SKIP.
import hashlib, os, re, shutil, subprocess, sys, tempfile
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(os.path.dirname(C)))
WIN = os.name == 'nt'
def read(rel): return open(os.path.join(REPO, rel), encoding='latin1').read()
SITES = [('src/x64/d3d9/ring.cpp', ['bsp::msaa::launcherCap(cfg("msaa", -1), g_allOpt, g_userOpt)']),
         ('src/x64/renderer/src/host_dx11/bsp_r4host.cpp', ['H->hostPresenting = 0; msaaStart();', 'msaaReport(r.msaa, rb ? rb->samples : 1);', 'bsp::msaa::samples(msaaAsk(d3d9Type)']),
         ('src/x64/renderer/src/host_dx11/lib/bsp_r4lib_impl.inl', ['H->hostPresenting = 0; msaaStart();']),
         ('src/x64/boot/launcher.cpp', ['bsp::options_start::text(old, m.dmPelsWidth, m.dmPelsHeight, file(']),   # the first options.txt of a Windows player: tests/mem_review/options_start_test.cpp
         ('src/x64/clean/own/menu/options/video_page.cpp', ['x32::ring::host_word(34)'])]
OLD = 'Language englishauthentic\r\nResolution 1280 720\r\nAntialias %s\r\nClouds 1\r\n'

def build():
    out = os.path.join(C, 'obj', 't', 'msaa'); os.makedirs(out, exist_ok=True); src = os.path.join(HERE, 'msaa_test.cpp'); exe = os.path.join(out, 'msaa_test.exe' if WIN else 'msaa_test')
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O1', '/EHsc', '/std:c++20', '/W3', '/D_CRT_SECURE_NO_WARNINGS', '/Fo' + out + '\\', '/Fe' + exe, src], env=toolchain.env(), capture_output=True, cwd=out)
    else: r = subprocess.run(['g++', '-std=c++20', '-O1', '-Wall', '-o', exe, src], capture_output=True)
    if r.returncode: print((r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]); return None
    return exe

def bash():
    if not WIN: return shutil.which('bash')
    for p in (r'C:\Program Files\Git\usr\bin\bash.exe', os.path.join(os.path.dirname(os.path.dirname(shutil.which('git') or '')), 'usr', 'bin', 'bash.exe')):
        if os.path.exists(p): return p                       # never System32\bash.exe (WSL)

def start(exe, sh, launcher, options=None, moved=False, user=None, boot=None):
    """bsp.sh (text) started once over the player's files; the samples and the reason"""
    with tempfile.TemporaryDirectory() as t:
        t = t.replace('\\', '/'); w = lambda p, s, m='w': (os.makedirs(os.path.dirname(t + '/' + p), exist_ok=True), open(t + '/' + p, m, newline='').write(s))
        w('pkg/bsp.sh', launcher); w('pkg/MANIFEST.tsv', 'x\n'); w('pkg/bin/bsp_native', '#!/bin/bash\nexit 0\n'); os.chmod(t + '/pkg/bin/bsp_native', 0o755)
        for f in ('PATCHES.tsv', 'clean/replace.ini', 'bsp_guest.exe'): w('pkg/game/' + f, 'x\n')
        w('data/scripts/x', ''); w('state/bsp/selftest_ok_' + hashlib.sha256(b'x\n').hexdigest()[:16], '')
        o = 'save/user_folders/csidl_5/Battlestations-Pacific/options.txt'
        if options: w(o, options)
        if moved: w('save/antialias_by_player', '')
        if user: w('run/boot/bsp_user.ini', user)
        if boot: w('run/boot.ini', boot)
        env = {k: v for k, v in os.environ.items() if not k.startswith(('G64_', 'BSP_', 'DXVK_'))}
        env.update(XDG_DATA_HOME=t + '/state', BSP_GAME_DIR=t + '/data', BSP_RUN_DIR=t + '/run', BSP_SAVE_DIR=t + '/save')
        if WIN: env['PATH'] = os.path.dirname(sh) + os.pathsep + env['PATH']
        r = subprocess.run([sh, t + '/pkg/bsp.sh'], env=env, capture_output=True, text=True, stdin=subprocess.DEVNULL)
        if r.returncode or not os.path.exists(t + '/run/d3d9.ini'): return 'bsp.sh failed: ' + (r.stdout + r.stderr)[-300:]
        ini = dict(l.split('=', 1) for l in reversed(open(t + '/run/d3d9.ini').read().splitlines()) if '=' in l)     # reversed: the first line of a key wins, as GetPrivateProfileString
        aa = re.search(r'^Antialias (\d+)\r?$', open(t + '/' + o, newline='').read(), re.M)
        shipped = re.search(r'^    OPT="([^"]*)"', launcher, re.M).group(1)
        return subprocess.run([exe, 'use', ini.get('msaa', '-1'), ini['options'], shipped, aa.group(1) if aa else '0'], capture_output=True, text=True).stdout.strip()

def main():
    bad = ['%s: lost "%s"' % (f, w) for f, want in SITES for w in want if w not in read(f)]
    exe = build()
    if not exe: return 1
    r = subprocess.run([exe], capture_output=True, text=True); print(r.stdout.strip())
    if r.returncode: bad.append('msaa_test')
    sh = bash()
    if not sh: print('SKIP: no bash, bsp.sh not run')
    else:
        B = read('tools/linux_pkg/bsp.sh').replace('\r\n', '\n'); menu = lambda k: '[render]\r\n' + k
        CASES = [('new player', 'x4', {}), ('options.txt of the old launcher', 'x4', dict(options=OLD % 0)), ('the old file, menu MSAA 2x', 'x2', dict(options=OLD % 0, user=menu('msaa=2\r\n'))),
                 ('menu FXAA', 'x1', dict(user=menu('aa=1\r\nmsaa=1\r\n'))), ('menu MSAA 2x', 'x2', dict(user=menu('msaa=2\r\n'))), ('menu MSAA 8x', 'x8', dict(user=menu('msaa=8\r\n'))),
                 ('Off in the game\'s Video page', 'x1', dict(options=OLD % 0, moved=True)), ('4 in the game\'s Video page, menu 8x', 'x4', dict(options=OLD % 4, moved=True, user=menu('msaa=8\r\n'))),
                 ('the player\'s msaa=1 in boot.ini', 'x1', dict(boot='msaa=1\r\n')), ('boot.ini msaa=4 with the overlay, menu 8x', 'x8', dict(boot='perf_overlay=1\r\nmsaa=4\r\n', user=menu('msaa=8\r\n')))]
        wrong = lambda text, only=None: [(n, want, got) for n, want, kw in CASES if only in (None, n) for got in [start(exe, sh, text, **kw)] if got.split(' ')[0] != want]
        for n, want, got in wrong(B): bad.append('bsp.sh, %s: want %s, got %s' % (n, want, got))
        def plant(name, only, old, new):   # only: the case that must see it (each start of bsp.sh costs 15 s on the busy Windows PC)
            if B.count(old) != 1: bad.append('plant %s: its place is gone from bsp.sh' % name); return
            w = wrong(B.replace(old, new), only); print('plant %s: %s' % (name, 'caught by "%s": %s' % (w[0][0], w[0][2]) if w else 'NOT caught'))
            if not w: bad.append('plant %s not caught' % name)
        plant('msaa=1 in d3d9.ini', 'new player', 'put analysis "', 'put msaa 1; put analysis "'); plant('Antialias 0 in the first options.txt', 'new player', 'Antialias 8\\r\\n', 'Antialias 0\\r\\n')
        plant('the old options.txt not moved', CASES[1][0], '[ ! -f "$AABY" ]; then sed', 'false; then sed'); plant('moved at every start', CASES[6][0], '[ ! -f "$AABY" ]; then sed', 'true; then sed')
        print('bsp.sh: %d player cases' % len(CASES))
    for b in bad: print('FAIL', b)
    print('MSAA CHECK', 'FAIL' if bad else 'PASS'); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
