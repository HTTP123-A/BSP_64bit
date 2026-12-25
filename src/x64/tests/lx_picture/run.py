# run.py - what the Linux build lost between the menu and the picture (lxparity 24.12). Offline, no game, no display.
#   python -B src/x64/tests/lx_picture/run.py [--plant]      exit 0 = all hold. DXVK=<dxvk-native prefix> for the headers (default ~/bsp_native/dxvk-native)
# 1. paths:  no file name of d3d9/ and the renderer is put together with '\\' in code that Linux runs ("..\\boot.ini" is a file name there, not a folder). Every system.
# 2. pace:   the real d3d9/video_pace.cpp: frame cap / VSync of the menu are in <home>/boot.ini afterwards, other lines kept; refresh rate = the window's monitor.
#            the sizes the game may take are those of the monitor it opens on (d3d9/linux/d3d9_posix.h).
# 3. shim:   the window size with SDL 2.26, with Ubuntu 22.04's SDL 2.0.20 and without the Vulkan call; Scroll Lock; processor and memory numbers of the
#            performance panel, load of the graphics card; its letters; PNG files are packed and hold the same pixels.
# 4. panel:  the panel drawn by DXVK's Direct3D 11 without a window. Needs PANEL_DXVK=<folder of libdxvk_d3d11.so.0> and a Vulkan device, else SKIP.
# --plant: every fault goes back into a copy of the sources, one at a time, and must be caught.
import os, re, shutil, struct, subprocess, sys, tempfile, zlib
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(HERE)); SRC = os.path.dirname(X); WIN = os.name == 'nt'
DXVK = os.environ.get('DXVK') or os.path.expanduser('~/bsp_native/dxvk-native')
POSIX = 'd3d9/linux/d3d9_posix.h'; PACE, SHIM, SHIMH, PNG, PANEL = 'd3d9/video_pace.cpp', 'renderer/linux/win_shim_impl.cpp', 'renderer/linux/win_shim.h', 'renderer/linux/png_write.h', 'renderer/src/shared/perf_overlay.h'
def read(rel): return open(os.path.join(X, rel), encoding='utf-8', errors='surrogateescape', newline='').read()

# ---- 1. paths
NOT_FILES = ('Local\\\\', 'Global\\\\', '\\\\\\\\.\\\\', '\\\\GPU Engine', '\\\\Processor')   # names of Windows objects, not files
def linux_lines(text):
    """(number, line) of what is compiled on Linux, by #if _WIN32 / __linux__ / #else; other conditions count as compiled"""
    stack = []
    for i, l in enumerate(text.split('\n'), 1):
        s = l.strip(); m = re.match(r'#\s*(if|ifdef|ifndef|elif|else|endif)\b(.*)', s)
        if not m: 
            if all(stack): yield i, l
            continue
        k, c = m.group(1), m.group(2).split('//')[0]
        if k in ('if', 'ifdef', 'ifndef'):
            win, lin = '_WIN32' in c or '_MSC_VER' in c, '__linux__' in c; neg = k == 'ifndef' or '!defined' in c.replace(' ', '')
            stack.append(not win and not lin or neg == win); linux_lines.kind.append(win or lin)
        elif k == 'else' and linux_lines.kind[-1]: stack[-1] = not stack[-1]
        elif k == 'endif': stack.pop(); linux_lines.kind.pop()
linux_lines.kind = []
def strip_comment(l):   # a // outside of a string ends the line
    out = re.match(r'(?:"(?:[^"\\]|\\.)*"|\'(?:[^\'\\]|\\.)*\'|(?!//).)*', l); return out.group(0)
def path_faults(name, text):
    linux_lines.kind = []; bad = []
    for i, l in linux_lines(text):
        for s in re.findall(r'"((?:[^"\\]|\\.)*)"', strip_comment(l)):
            if ' ' not in s and not s.startswith(NOT_FILES) and re.search(r'\\\\[\w%.]|\.\.\\\\|^\\\\$', s) and not re.search(r'\\\\[dsw][+*]', s): bad.append('%s:%d "%s"' % (name, i, s))
    return bad
def path_files():
    for d in ('d3d9', 'renderer', 'renderer/src/host_dx11', 'renderer/src/host_dx11/lib', 'renderer/src/shared', 'renderer/linux', 'renderer/rt_vk'):
        p = os.path.join(X, d)
        for f in sorted(os.listdir(p)) if os.path.isdir(p) else []:
            if f.endswith(('.cpp', '.h', '.inl')): yield d + '/' + f
def paths(over={}): return sum((path_faults(f, over.get(f) or read(f)) for f in path_files()), [])

# ---- 2. - 4.
def build(work, over={}):
    """compiles the tests in <work>; over = {file: text}: these files are taken from the text (plants)"""
    x = os.path.join(work, 'x')   # renderer/linux as a copy (its files include each other by name), the rest of the tree by link
    if not os.path.exists(x): os.makedirs(x + '/renderer'); shutil.copytree(X + '/renderer/linux', x + '/renderer/linux'); os.symlink(X + '/clean', x + '/clean'); shutil.copytree(X + '/d3d9/linux', x + '/d3d9/linux'); shutil.copytree(X + '/renderer/src/shared', x + '/shared')
    at = lambda f: os.path.join(x, 'shared/perf_overlay.h' if f == PANEL else f) if f in over or 'linux' in f else os.path.join(X, f)
    for f, t in over.items(): open(at(f), 'w', encoding='utf-8', errors='surrogateescape', newline='').write(t)
    base = ['g++', '-O1', '-fpermissive', '-w', '-DNOMINMAX', '-I' + x, '-I' + x + '/renderer/linux', '-I' + DXVK + '/include/dxvk']; need = set(over) or {PACE, SHIM}; need |= {PACE} & {PACE if POSIX in need else ''}; jobs = []
    if need & {PACE}: jobs.append(('pace', base + ['-std=c++20', '-include', x + '/d3d9/linux/d3d9_posix.h', '-I' + X + '/d3d9', '-I' + SRC + '/shared', '-I' + X, '-I' + X + '/clean', HERE + '/pace_test.cpp', at(PACE), at(SHIM)]))
    if need & {SHIM, SHIMH, PNG, PANEL}: jobs.append(('shim', base + ['-std=c++17', '-include', 'win_shim.h', HERE + '/shim_test.cpp', at(SHIM)]))
    for name, cmd in jobs:
        r = subprocess.run(cmd + ['-o', os.path.join(work, name), '-ldl', '-lpthread'], capture_output=True, text=True)
        if r.returncode: raise SystemExit('lx_picture: compile FAIL %s\n%s' % (name, r.stderr[-3000:]))
    os.makedirs(work + '/nvml', exist_ok=True); subprocess.run(['gcc', '-shared', '-fPIC', '-w', '-o', work + '/nvml/libnvidia-ml.so.1', HERE + '/fake_nvml.c'], check=True)
    for d, flag in (('sdl_new', ['-DSDL_NEW']), ('sdl_2204', []), ('sdl_plain', ['-DSDL_PLAIN'])):
        os.makedirs(os.path.join(work, d), exist_ok=True); r = subprocess.run(['gcc', '-shared', '-fPIC', '-w', '-o', os.path.join(work, d, 'libSDL2-2.0.so.0')] + flag + [HERE + '/fake_sdl.c'], capture_output=True, text=True)
        if r.returncode: raise SystemExit('lx_picture: compile FAIL fake_sdl\n' + r.stderr)
def run(work, exe, *a, sdl='sdl_2204', env={}):
    e = {k: v for k, v in os.environ.items() if k not in ('BSP_REFRESH_HZ', 'DISPLAY', 'WAYLAND_DISPLAY')}; e.update(env, LD_LIBRARY_PATH=os.path.join(work, sdl) + (':' + env['LD_LIBRARY_PATH'] if 'LD_LIBRARY_PATH' in env else ''))
    r = subprocess.run([os.path.join(work, exe)] + [str(x) for x in a], capture_output=True, text=True, env=e, cwd=work, timeout=240); return r.returncode, r.stdout
def pace(work):
    bad = []; home = os.path.join(work, 'home'); shutil.rmtree(home, ignore_errors=True); os.makedirs(home); ini = home + '/boot.ini'
    code, out = run(work, 'pace', home + '/', 120, 0)      # a player who changes the frame cap first: there is no boot.ini yet
    got = open(ini).read() if os.path.exists(ini) else None
    if got != '[video]\nfps_cap=120\nvsync=0\n': bad.append('no boot.ini at first: afterwards %r, folder %s' % (got, sorted(os.listdir(home))))
    open(ini, 'w').write('perf_overlay=1\n[video]\nfps_cap=60\nvsync=1\nmsaa=2\n'); run(work, 'pace', home + '/', 75, 2); got = open(ini).read()
    if got != 'perf_overlay=1\n[video]\nfps_cap=75\nvsync=2\nmsaa=2\n': bad.append('boot.ini with other lines: %r' % got)
    if sorted(os.listdir(home)) != ['boot.ini']: bad.append('files left beside boot.ini: %s' % sorted(os.listdir(home)))
    if 'refresh 144\nrates 144 120 60' not in out: bad.append('the window is on the 144 Hz monitor: ' + ' | '.join(out.split('\n')[-4:]))
    return bad
USUAL = {(800, 600), (1024, 768), (1280, 720), (1280, 1024), (1366, 768), (1600, 900), (1920, 1080), (1920, 1200), (2560, 1080), (2560, 1440), (3440, 1440), (3840, 2160)}
def modes(work):
    """the size bsp.sh writes for the monitor of monitor= has to be a size of the card, else the game takes 640 x 480 (8D8190)"""
    bad = []
    for monitor, size, side in ((None, '1920x1080', 0), (0, '1920x1080', 1), (1, '2400x3840', 1), (1, '2560x1440', 0), (7, '1920x1080', 1)):
        code, out = run(work, 'pace', 'modes', 0, 0, env=dict(({'FAKE_SIDE': '1'} if side else {}), **({} if monitor is None else {'MONITOR': str(monitor)}))); l = out.split()
        if code or l[:2] != ['now', size] or size not in l[2:]: bad.append('monitor %s: the screen is %s, %s in the list; wanted %s' % (monitor, l[1:2], 'it is' if size in l[2:] else 'it is not', size))
        if monitor != 1 and '2400x3840' in l: bad.append('monitor %s: the size of the other monitor is offered' % monitor)
    # menu 25.12: on a monitor nothing larger than it is offered (facade.cpp sets d3d9p_fitMonitor); hidden runs and a system without SDL's modes keep every usual size
    for what, env, most, usual, read_ in (('1080p', {'FIT': '1'}, (1920, 1080), 7, '1'), ('1440p', {'FIT': '1', 'MONITOR': '1'}, (2560, 1440), 10, '1'), ('upright 4K', {'FIT': '1', 'MONITOR': '1', 'FAKE_SIDE': '1'}, (2400, 3840), 8, '1'),
                                          ('hidden run', {}, (3840, 2160), 12, '0'), ('no modes', {'FIT': '1', 'NO_SDL': '1'}, (3840, 2160), 12, '0')):
        code, out = run(work, 'pace', 'modes', 0, 0, env=env); l = out.split(); read = ' '.join(l[-1:]); s = sorted({tuple(map(int, x.split('x'))) for x in l[2:-2]})
        if code or read != read_ or max((w for w, _ in s), default=0) != most[0] or max((h for _, h in s), default=0) != most[1] or len([x for x in s if x in USUAL]) != usual: bad.append('%s: read %s, %d usual sizes, offered %s' % (what, read, len([x for x in s if x in USUAL]), s))
    return bad
def png_size(work, w, h):
    f = work + '/p.png'; run(work, 'shim', 'png', f, w, h); d = open(f, 'rb').read(); raw = open(f + '.raw', 'rb').read(); at = 8; z = b''
    while at < len(d):
        n, k = struct.unpack('>I4s', d[at:at + 8]); body = d[at + 8:at + 8 + n]
        if struct.unpack('>I', d[at + 8 + n:at + 12 + n])[0] != zlib.crc32(k + body): return 'crc of ' + k.decode()
        z += body if k == b'IDAT' else b''; at += 12 + n
    s = zlib.decompress(z); n = w * 4; up = bytearray(n)
    for y in range(h):
        k = s[y * (n + 1)]; row = bytearray(s[y * (n + 1) + 1:(y + 1) * (n + 1)])
        for i in range(n):
            l = row[i - 4] if i > 3 else 0; u = up[i]; c = up[i - 4] if i > 3 else 0
            if k == 4: p = l + u - c; pa, pb, pc = abs(p - l), abs(p - u), abs(p - c); v = l if pa <= pb and pa <= pc else u if pb <= pc else c
            else: v = (0, l, u, (l + u) // 2)[k]
            row[i] = row[i] + v & 255
        want = bytearray(raw[y * n:(y + 1) * n]); want[0::4], want[2::4] = want[2::4], want[0::4]
        if row != want: return 'row %d differs' % y
        up = row
    return len(d) / (w * h * 4.0)
def shim(work):
    bad = []
    for sdl, want in (('sdl_new', 'size 1 2560 1440'), ('sdl_2204', 'size 1 1920 1080'), ('sdl_plain', 'size 1 1280 720')):
        code, out = run(work, 'shim', 'size', sdl=sdl)
        if code or want not in out: bad.append('window size, %s: %s, want %s' % (sdl, out.strip().split('\n')[-1], want))
    for c in (['keys'], ['counters'], ['font', 11], ['font', 16], ['font', 22], ['font', 40]):
        code, out = run(work, 'shim', *c); bad += ['%s: %s' % (c, l) for l in out.split('\n') if l.startswith('BAD')] or (['%s: exit %d' % (c, code)] if code else [])
        if c[0] == 'font' and 'cell %d %d' % {11: (9, 15), 16: (9, 15), 22: (10, 20), 40: (20, 40)}[c[1]] not in out: bad.append('%s: %s' % (c, out.split('\n')[0]))
    drm = work + '/drm'
    for i, dev, pct in ((0, '0x1638', 5), (1, '0x73df', 88)):   # a laptop: the processor's graphics and the real card
        os.makedirs('%s/card%d/device' % (drm, i), exist_ok=True)
        for f, v in (('device', dev), ('gpu_busy_percent', pct)): open('%s/card%d/device/%s' % (drm, i, f), 'w').write('%s\n' % v)
    for name, dev, want in (('AMD Radeon RX 6700 XT', '73df', 88), ('AMD Radeon Graphics', '1638', 5), ('Intel UHD', '9a60', -1), ('NVIDIA Second', '73df', 63), ('NVIDIA First', '73df', 17)):
        code, out = run(work, 'shim', 'busy', name, dev, drm, sdl='nvml')
        if out.strip() != 'busy %d' % want: bad.append('load of the graphics card %s: %s, want %d' % (name, out.strip(), want))
    p = png_size(work, 320, 200)
    if isinstance(p, str) or p > 0.6: bad.append('PNG file: %s of the raw size (stored = 1.0)' % p)
    return bad
def panel(work, say=True):
    d = os.environ.get('PANEL_DXVK')
    if not d: say and print('SKIP panel drawn by Direct3D 11: no PANEL_DXVK'); return []
    code, out = run(work, 'shim', 'panel', work + '/panel.png', env={'DXVK_WSI_DRIVER': 'SDL2', 'DXVK_LOG_LEVEL': 'none', 'LD_LIBRARY_PATH': d}); say and print(out.strip())
    return ['panel: ' + l for l in out.split('\n') if l.startswith('BAD')] or ([] if not code and ('ok letters' in out or 'SKIP' in out) else ['panel: exit %d' % code])

def once(over, what):
    with tempfile.TemporaryDirectory(dir=os.environ.get('TMP') or None) as w: build(w, over); return what(w)
def edit(rel, a, b):
    t = read(rel)
    if t.count(a) != 1: raise SystemExit('lx_picture: plant text is %d times in %s: %s' % (t.count(a), rel, a))
    return {rel: t.replace(a, b)}
def plants():
    yield 'boot.ini named with a backslash', lambda: once(edit(PACE, 'player_root("boot.ini");\n', 'home() + "..\\\\boot.ini";\n'), pace)
    yield 'no boot.ini, no setting', lambda: once(edit(PACE, '#if defined(_WIN32)\n    if (!in) return false;\n#endif', '    if (!in) return false;'), pace)
    yield 'refresh rate of the first monitor', lambda: once(edit(PACE, 'return i > 0 ? i : 0;', 'return 0;'), pace)
    yield 'sizes of the first monitor only (until 25.12)', lambda: once(edit(POSIX, 'd3d9p_wanted() > 0 && d3d9p_wanted() < n() ? d3d9p_wanted() : 0', 'false ? 1 : 0'), modes)
    yield 'a monitor that is not there', lambda: once(edit(POSIX, 'd3d9p_wanted() > 0 && d3d9p_wanted() < n() ? d3d9p_wanted() : 0', 'true ? d3d9p_wanted() : 0'), modes)
    yield 'sizes larger than the monitor offered (until 25.12)', lambda: once(edit(POSIX, 'if ((!d3d9p_fitMonitor() || !fromSdl || (s.first <= mostW && s.second <= mostH)) && ', 'if ('), modes)
    yield 'cut without knowing the monitor', lambda: once(edit(POSIX, '!d3d9p_fitMonitor() || !fromSdl || ', ''), modes)
    yield 'SDL looked for once only', lambda: once(edit(PACE, 'static std::atomic<void*> lib{nullptr}; if (!lib.load()) lib = dlopen("libSDL2-2.0.so.0", RTLD_LAZY | RTLD_NOLOAD);', 'static std::atomic<void*> lib{dlopen("libSDL2-2.0.so.0", RTLD_LAZY | RTLD_NOLOAD)};'), pace)
    yield 'window size with SDL 2.26 only', lambda: once(edit(SHIM, '"SDL_GetWindowSizeInPixels", "SDL_Vulkan_GetDrawableSize", "SDL_GetWindowSize"', '"SDL_GetWindowSizeInPixels"'), shim)
    yield 'no Scroll Lock', lambda: once(edit(SHIM, 'k[kScanScrollLock] ?', 'k[0] ?'), shim)
    yield 'no processor time of the game', lambda: once(edit(SHIM, '*out = sum; return TRUE;', 'return FALSE;'), shim)
    yield 'load of the first card', lambda: once(edit(SHIM, 'if (id == device) return busy;', 'return busy;'), shim)
    yield 'PNG files not packed', lambda: once(edit(PNG, 'dlopen("libz.so.1"', 'dlopen("libz.so.none"'), shim)
    yield 'PNG filter written wrong', lambda: once(edit(PNG, 'kind[3] = {1, 2, 4}', 'kind[3] = {2, 1, 4}'), shim)
    if os.environ.get('PANEL_DXVK'): yield 'panel without letters', lambda: once(edit(PANEL, 'perfovfont::Atlas l = perfovfont::make(', 'if (px) return false; perfovfont::Atlas l = perfovfont::make('), lambda w: panel(w, False))
def path_plants():
    yield 'out_path("..\\\\boot.ini") in ring.cpp', lambda: paths(edit('d3d9/ring.cpp', 'player_root("boot.ini")', 'out_path("..\\\\boot.ini")'))
    yield 'dump picture named with a backslash', lambda: paths(edit('renderer/src/host_dx11/bsp_r4host.cpp', '"%s%c%06u_', '"%s\\\\%06u_'))

def main():
    ready = not WIN and os.path.exists(DXVK + '/include/dxvk/d3d11.h'); bad = paths()
    print('paths: %d files, %d with a backslash name on Linux' % (len(list(path_files())), len(bad)))
    if ready:
        with tempfile.TemporaryDirectory(dir=os.environ.get('TMP') or None) as w: build(w); bad += pace(w) + modes(w) + shim(w) + panel(w)
    else: print('SKIP pace, shim, panel: ' + ('Linux only' if WIN else 'no DXVK headers (%s)' % DXVK))
    if '--plant' in sys.argv:
        for name, f in list(path_plants()) + (list(plants()) if ready else []):
            r = f(); print('plant %-40s %s' % (name, 'CAUGHT (%s)' % r[0][:110] if r else 'MISSED'))
            if not r: bad.append('plant missed: ' + name)
    for b in bad: print('BAD ' + b)
    print('lx_picture: %s' % ('FAIL (%d)' % len(bad) if bad else 'ok')); return 1 if bad else 0
if __name__ == '__main__': sys.exit(main())
