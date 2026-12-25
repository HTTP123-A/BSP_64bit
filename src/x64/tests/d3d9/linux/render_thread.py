# render_thread.py [--plant] (lxparity 24.12) - render_thread=1 on Linux: the renderer runs beside the game on its own thread, as on Windows. A recorded
# stream of the Windows game (TRACE, 30 frames, 1.2 million records) goes through the Linux facade (d3d9_replay.cpp) twice, without and with that thread.
# The renderer must get the same bytes in the same order (closing drops the one frame that still waits, so the second stream is the beginning of the
# first), every frame but that one, and end when it is told to. Then the first frames once more under the thread sanitizer: no data race in d3d9/.
# exit 0 = holds, 1 = a fault, 2 = cannot run here (no trace, no DXVK headers). No game, no window, no graphics card. About 60 s; --plant 60 s more.
#   env: TRACE=<trace.rec>  DXVK=<dxvk-native prefix>  INC=<folder with png.h, when the system has none>  WORK=<folder for the builds>
import concurrent.futures as F, os, re, shutil, subprocess, sys, tempfile
H = os.path.dirname(os.path.abspath(__file__)); X = os.path.abspath(H + '/../../..'); R = os.path.abspath(X + '/../..'); HOME = os.path.expanduser('~')
TRACE = os.environ.get('TRACE', HOME + '/bsp_ci/agents/linuxhost/traces/trace.rec'); DXVK = os.environ.get('DXVK', HOME + '/bsp_native/dxvk-native'); INC = os.environ.get('INC', HOME + '/bsp_native/inc_extra')
RING = X + '/d3d9/ring.cpp'
TSAN = ['-fsanitize=thread', '--param', 'tsan-distinguish-volatile=1']
PLANTS = [('the newest records first', 'g_queue.push_back({g_buf', 'g_queue.push_front({g_buf'),
          ('a frame lost now and then', 'const double t = now(); if (!lost()) run(b.p, b.len, b.end);', 'const double t = now(); static int k; if (!lost() && ++k != 9) run(b.p, b.len, b.end);'),
          ('the buffer is not given away', 'g_buf = b.p; g_cap = b.cap; g_len = 0; SetEvent(g_evWork);', 'g_len = 0; SetEvent(g_evWork);'),
          ('the thread does not hear the end', 'while (!g_closing && !g_gone) {', 'while (!g_gone) {'),
          ('TSAN: the queue without its lock', 'std::lock_guard l(g_queueLock); g_waitingBytes += g_len;', 'g_waitingBytes += g_len;')]
def build(out, flags, only=None):
    """the facade, the test and the little runtime; only = (name, text): ring.cpp from this text, the other objects from the first build"""
    os.makedirs(out + '/i/clean', exist_ok=True); stage = out + '/i/clean/gen_src'
    if not os.path.exists(stage): sys.path.insert(0, R + '/tools/build'); import stage_bsp_src; stage_bsp_src.stage(R + '/out/bsp_src_stage'); os.symlink(R + '/out/bsp_src_stage', stage)
    inc = ['-include', X + '/d3d9/linux/d3d9_posix.h', '-include', X + '/clean/own/exe/addresses.h'] + ['-I' + p for p in (X + '/renderer/linux', DXVK + '/include/dxvk', X + '/clean', out + '/i', stage + '/modules/render_core', R + '/src/shared', X, INC, X + '/d3d9')]
    cc = ['g++', '-std=c++20', '-O1', '-g1', '-fno-strict-aliasing', '-fpermissive', '-w', '-DNOMINMAX'] + flags
    src = sorted(X + '/d3d9/' + f for f in os.listdir(X + '/d3d9') if f.endswith('.cpp')) + [X + '/renderer/linux/win_shim_impl.cpp', H + '/rt_stub.cpp', H + '/d3d9_replay.cpp'] + [H + '/tsan_fill.cpp'] * bool(flags); name = 'replay'
    if only:
        name = 'plant%d' % only[0]; ring = '%s/%s.cpp' % (out, name); open(ring, 'w').write(re.sub(r'#include "(\.\./|[\w]+\.h")', lambda m: '#include "' + X + ('/' if m[1] == '../' else '/d3d9/' + m[1]), only[1])); todo = [(ring, out + '/' + name + '.o')]
    else: todo = [(s, out + '/' + os.path.basename(s)[:-4] + '.o') for s in src]
    def one(t):
        for again in (1, 0):   # as linux/boot/cc_timeout.sh: a compiler that itself crashes is called once more and named; an error in the source is not
            r = subprocess.run(cc + inc + ['-c', t[0], '-o', t[1]], capture_output=True, text=True)
            if not (again and 'internal compiler error' in r.stderr): break
            print('g++ itself crashed at %s: once more' % os.path.basename(t[0]), flush=True)
        return r.returncode and '%s: %s' % (os.path.basename(t[0]), r.stderr[:900])
    with F.ThreadPoolExecutor(3) as ex: bad = [b for b in ex.map(one, todo) if b]
    objs = [out + '/' + os.path.basename(s)[:-4] + '.o' for s in src]; objs = [todo[0][1] if only and o.endswith('/ring.o') else o for o in objs]
    if not bad: r = subprocess.run(['g++'] + flags + ['-o', out + '/' + name] + objs + ['-lpthread', '-ldl'], capture_output=True, text=True); bad = r.returncode and [r.stderr[:900]]
    if bad: raise SystemExit('render_thread: compile FAIL ' + '\n'.join(bad))
    return out + '/' + name
def play(exe, frames, thread, pipe=None):
    """starts the test in its own folder; -> (process, folder)"""
    d = tempfile.mkdtemp(dir=os.path.dirname(exe)); env = dict(os.environ, L4_THREAD=str(thread), TSAN_OPTIONS='exitcode=66 report_thread_leaks=0'); env.pop('G64_D3D9_INI', None)
    calm = ['setarch', 'x86_64', '-R'] if '/tsan/' in exe else []       # gcc 11's thread sanitizer does not start with the address layout of newer kernels
    return subprocess.Popen(['timeout', '300' if calm else '100'] + calm + [exe, TRACE, pipe or '/dev/null', str(frames), d + '/log.txt'], cwd=d, env=env, stdout=open(d + '/out.txt', 'w'), stderr=open(d + '/err.txt', 'w')), d
def pair(exe, frames, seconds=''):
    d = tempfile.mkdtemp(dir=os.path.dirname(exe)); a, b = d + '/a', d + '/b'; os.mkfifo(a); os.mkfifo(b); bad = []
    c = subprocess.Popen(['cmp', a, b], stdout=subprocess.PIPE, stderr=subprocess.STDOUT, text=True); p = [play(exe, frames, 0, a), play(exe, frames, 1, b)]
    said = c.communicate()[0].strip()
    for (q, w), mode in zip(p, ('without', 'with')):                # the stream of a broken run may end early: its partner then gets a closed pipe
        rc = q.wait(); log = open(w + '/log.txt').read(); out = open(w + '/out.txt').read()
        if mode == 'with' and rc: bad.append('with the thread: exit %d %s' % (rc, open(w + '/err.txt').read()[:200]))
        if mode == 'with' and 'renderer closed after' not in log: bad.append('the renderer did not close: ' + ' '.join(re.findall(r'ring: (?:renderer .*|thread .*waits.*)', log))[:200])
        if mode == 'with': n = re.search(r'op frame_end +in +(\d+) out +(\d+)', out); lost = int(n[1]) - int(n[2]) if n else 99
    if said and 'EOF on ' + b not in said: bad.insert(0, 'the records differ: ' + said.replace(d + '/', ''))
    if not bad and lost > 1: bad.append('%d of %d frames did not reach the renderer' % (lost, frames))
    return bad, said.replace(d + '/', '')
def races(exe):
    q, w = play(exe, 2, 1); rc = q.wait(); t = open(w + '/err.txt').read(); r = [m for m in re.findall(r'SUMMARY: ThreadSanitizer: .*', t)]
    return ['thread sanitizer: ' + x.replace(X, '')[32:220] for x in sorted(set(r))] if r else ['the run under the thread sanitizer ended with %d: %s' % (rc, t[:200])] if rc else []
def main():
    if os.name == 'nt': print('render_thread: SKIP (Linux only)'); return 0
    for p, what in ((TRACE, 'the recorded stream (TRACE)'), (DXVK + '/include/dxvk/d3d9.h', 'the DXVK headers (DXVK)')):
        if not os.path.isfile(p): print('render_thread: INFRA, not here: %s %s' % (what, p)); return 2
    root = os.environ.get('WORK') or tempfile.mkdtemp(prefix='render_thread_'); fail = 0
    try:
        plain, tsan = build(root + '/plain', []), build(root + '/tsan', TSAN); 
        with F.ThreadPoolExecutor(2) as ex: a, b = ex.submit(pair, plain, 30), ex.submit(races, tsan)
        bad, said = a.result(); bad += b.result(); fail += len(bad)
        for x in bad: print('FAIL', x)
        if '--plant' in sys.argv and not bad:
            text = open(RING).read()
            for i, (name, old, new) in enumerate(PLANTS):
                if text.count(old) != 1: print('plant %s: its place is gone' % name); fail += 1; continue
                t = 'TSAN' in name; exe = build(root + ('/tsan' if t else '/plain'), TSAN if t else [], (i, text.replace(old, new))); got = races(exe) if t else pair(exe, 14)[0]
                print('plant %-36s %s' % (name, 'CAUGHT: ' + got[0][:150] if got else 'NOT caught')); fail += not got
        print('RENDER_THREAD', 'FAIL' if fail else 'PASS (%s)' % (said or 'the same bytes')); return 1 if fail else 0
    finally:
        if not os.environ.get('WORK'): shutil.rmtree(root, ignore_errors=True)
if __name__ == '__main__': sys.exit(main())
