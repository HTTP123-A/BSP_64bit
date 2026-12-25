# run.py - the renderer's thread (d3d9/ring.cpp, render_thread=1) under ThreadSanitizer: render_thread_test.cpp with the real ring.cpp, every scenario; the stream the renderer
# is given with render_thread=1 must be the one with 0; then planted copies of ring.cpp, each of which must be caught.
#   python3 -B src/x64/clean/tests/render_thread/run.py [ring.cpp]      Linux (g++; DXVK=<dxvk-native prefix>, default ~/bsp_native/dxvk-pkg); no game, no GPU, about a minute
import functools, os, re, subprocess, sys, tempfile
from concurrent.futures import ThreadPoolExecutor
print = functools.partial(print, flush=True)
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(os.path.dirname(HERE))); D = os.path.join(X, 'd3d9')
if not sys.platform.startswith('linux'): print('render_thread: SKIP, needs Linux (ThreadSanitizer); run it on the build host'); sys.exit(0)
DXVK = os.environ.get('DXVK') or os.path.expanduser('~/bsp_native/dxvk-pkg')
RING = os.path.abspath(sys.argv[1]) if len(sys.argv) > 1 else os.path.join(D, 'ring.cpp')
SCENARIOS = ['stream', 'loader', 'restart', 'close', 'noinit', 'wake']
# fault -> (scenario that shows it, [(text in ring.cpp, planted text)])
PLANTS = {
    'a batch is used again before the renderer is done': ('stream', [('const double t = now(); double present = 0; if (!lost(b.frame)', '{ std::lock_guard l(g_queueLock); if (b.p) g_free.push_back({b.p, 0, b.cap}); } const double t = now(); double present = 0; if (!lost(b.frame)'),
                                                                ('if ((keep = b.p && g_free.size() < 4)) g_free.push_back({b.p, 0, b.cap});', 'keep = true;')]),
    'a batch is handed over without the lock': ('stream', [('{ std::lock_guard l(g_queueLock); g_waitingBytes += g_len;', '{ g_waitingBytes += g_len;')]),
    "the game's thread calls the renderer itself": ('stream', [('if (g_worker) g_sync = word; else r4_sync(word);', 'r4_sync(word);')]),
    'a note is recorded without the lock of the facade': ('loader', [('static void note(const std::string& t) { gfx::Lock l; ', 'static void note(const std::string& t) { ')]),
    'a finished batch wakes nobody': ('wake', [('g_doneCv.notify_all(); SetEvent(g_evDone); if (!keep)', 'SetEvent(g_evDone); if (!keep)')]),
}
work = tempfile.mkdtemp(prefix='render_thread_')
def build(name, ring):
    exe = os.path.join(work, name)
    r = subprocess.run(['g++', '-std=c++20', '-O1', '-g', '-fsanitize=thread', '-fno-strict-aliasing', '-fpermissive', '-w', '-DNOMINMAX', '-DRING="%s"' % ring, '-include', os.path.join(D, 'linux', 'd3d9_posix.h'),
                        '-I' + os.path.join(X, 'renderer', 'linux'), '-I' + DXVK + '/include/dxvk', '-I' + D, os.path.join(HERE, 'render_thread_test.cpp'), os.path.join(X, 'renderer', 'linux', 'win_shim_impl.cpp'), '-o', exe, '-ldl', '-lpthread'],
                       capture_output=True, text=True)
    if r.returncode: print(r.stderr[:4000]); sys.exit('render_thread: %s does not build' % name)
    return exe
def fly(exe, scenario, threaded, seed):                  # -> (good, last line, first complaint)
    try: r = subprocess.run(['setarch', '-R', exe, scenario, str(threaded), str(seed)], capture_output=True, text=True, timeout=40, env=dict(os.environ, TSAN_OPTIONS='halt_on_error=0 exitcode=66'))
    except subprocess.TimeoutExpired: return False, '', 'no end within 40 s'
    why = re.findall(r'WARNING: ThreadSanitizer: [^\n]*|FAULT [^\n]*|SUMMARY: [^\n]*', r.stderr)
    return r.returncode == 0 and not why, (r.stdout.strip().splitlines() or ['exit %d' % r.returncode])[-1], '; '.join(dict.fromkeys(why)) if why else 'exit %d' % r.returncode
text = open(RING, encoding='utf-8', newline='').read()
def planted(i):
    fault, (scenario, changes) = list(PLANTS.items())[i]; t = text
    for good, bad in changes:
        assert t.count(good) == 1, 'plant %r: its line is not in ring.cpp any more: %s' % (fault, good)
        t = t.replace(good, bad)
    f = os.path.join(work, 'plant%d.cpp' % i); open(f, 'w', encoding='utf-8', newline='').write(t); exe = build('plant%d' % i, f)
    for seed in range(1, 13):                            # a race shows by chance: with two cores three seeds were not enough
        ok, line, why = fly(exe, scenario, 1, seed)
        if not ok: return fault, why
    return fault, None
os.makedirs('/tmp/render_thread', exist_ok=True); bad = 0
with ThreadPoolExecutor(8) as pool:
    plants = [pool.submit(planted, i) for i in range(len(PLANTS))] if len(sys.argv) < 2 else []
    exe = build('real', RING); runs = {(s, t, seed): pool.submit(fly, exe, s, t, seed) for s in SCENARIOS for t in ((0, 1) if s in ('stream', 'close', 'noinit') else (1,)) for seed in (1, 2)}
    streams = {}
    for (s, t, seed), f in runs.items():
        ok, line, why = f.result(); print('%-6s %s%s' % ('ok' if ok else 'FAILED', line, '' if ok else '  <- ' + why)); bad += not ok
        if s == 'stream': m = re.search(r'stream (\w+)', line); streams.setdefault(seed, []).append(m and m.group(1))
    for seed, v in streams.items():
        same = len(v) == 2 and v[0] and v[0] == v[1]; bad += not same; print('%-6s seed %d: the renderer is given the same bytes with render_thread=0 and 1' % ('ok' if same else 'FAILED', seed))
    for f in plants: fault, why = f.result(); bad += why is None; print('plant %-52s %s' % (fault, 'caught (%s)' % why[:200] if why else 'MISSED'))
print('render_thread: %s, %d plants' % ('FAILED (%d)' % bad if bad else 'OK', len(plants))); sys.exit(1 if bad else 0)
