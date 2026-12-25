# run.py - runtime/async_log.h (the log goes through a ring in memory, one thread writes) on this system: every case in a process of its own, its files read afterwards.
#   python -B src/x64/tests/async_log/run.py [--case word] [--header file] [--out dir] [--no-plants] [--san thread|address]     exit 0 = all hold. A minute, on Windows two more for the compiler.
# order: 8 threads, 0 .. 8192 characters, \n inside: every line once, whole, in the order of its thread, exact bytes for Lf, CrLf and Raw; also while others flush.
# block: every write takes 300 ms: no put waits, no write on a game thread.   full: lines in the file + "N lines dropped" = lines put, for each file.
# crash, stop, hang, normal: the last lines stand in the file, also when the writer hangs in a write.   stuck: a thread stopped in put holds the log for 1 s, no longer (wake: two
# threads, 1 s each at most, and they come back later).
# pipe: a console nobody reads stops neither the file nor the end.   early: a line of a static object, before main.
# stop first: two threads end the program, one is overtaken; whoever is back first ends it, every line is there.   edge: one free place, a line of two; a line over 8192.
# crash again: the flush of the crash path faults too (not under the thread sanitizer: it blocks signals inside a handler, so the second fault ends the program).
# takeover: flushes overtake slow writes while the game goes on: lines may stand twice, none is missing or torn.
# Plants: the old way (fprintf + fflush on the game's thread), a crash and a STOP without flush, and planted copies of async_log.h (PLANTS); one that is missed = exit 1.
import concurrent.futures, os, re, shutil, subprocess, sys, tempfile, threading, time
HERE = os.path.dirname(os.path.abspath(__file__)); X = os.path.dirname(os.path.dirname(HERE)); REPO = os.path.dirname(os.path.dirname(X)); WIN = os.name == 'nt'
arg = lambda n, d=None: sys.argv[sys.argv.index(n) + 1] if n in sys.argv else d
HEADER = os.path.abspath(arg('--header', os.path.join(X, 'runtime', 'async_log.h'))); SAN = arg('--san'); ONLY = arg('--case')
SLOW = 10 if SAN else 1                                                      # a sanitizer makes everything slower: its run is for its reports, not for the times
# name -> (case that must fail, [(text in async_log.h, planted text)])
PLANTS = {
    'every opening takes a new place': ('reopen', [('!strcmp(g.sink[k].name, name)', 'false')]),
    **({} if WIN else {'the writer thread does not start with much static thread memory': ('hang', [('if (pthread_create(&t, &at, fn, nullptr)) { pthread_attr_setstacksize(&at, 0x800000);', 'if (pthread_create(&t, &at, fn, nullptr)) { return;')])}),
    'part of a line goes into the last free place': ('edge', [('if (at + n - tail > kSlots) {', 'if (at - tail >= kSlots) {')]),
    'a line that is too long is lost': ('edge', [('if (len > kMaxLine) len = kMaxLine;', 'if (len > kMaxLine) return false;')]),
    'a flush that was overtaken comes back before the rest is written': ('stop first', [('if (t > at) { at = t; continue; }', 'if (t > at) break;')]),
    'a fault inside the flush of a crash': ('crash again hang', [('__except (EXCEPTION_EXECUTE_HANDLER) { flush(0); }', '__except (EXCEPTION_EXECUTE_HANDLER) {}')] if WIN else [('SA_ONSTACK | SA_NODEFER', 'SA_ONSTACK')]),
    'a full ring overwrites': ('full', [('if (at + n - tail > kSlots) {', 'if (false) {')]),
    'every slot of a stopped line waits its own second': ('stuck', [('if (at >= w.to) {', 'if (at >= w.to || (w.to = head, false)) {'), ('++g.broken; written_to(at + 1); return true;', '++g.broken; w.to = 0; written_to(at + 1); return true;')]),
    'the rest of a line without its beginning is written': ('stuck wake', [('if (!left) continue; --left;', '')]),
    'two flushes share one buffer': ('stop two', [('Out& o = g_out[2 + b];', 'Out& o = g_out[2];')]),
    'a writer that was overtaken writes used slots': ('takeover', [('if (disk ? g.tail.fetch_add(0) > from : g.head.fetch_add(0) > from + kSlots) return false;', '')]),
    'the ring is cleared by a constructor': ('early', [('inline State& g = ', 'inline const bool g_wipe = [] { std::memset(g_mem, 0, sizeof g_mem); return true; }(); inline State& g = ')]),
    'the console is written before the caller may leave': ('pipe', [('if (n) { if (!emit(at, n, true, o)) continue; at += n; }', 'if (n) { if (!emit(at, n, true, o)) continue; emit(at, n, false, o); at += n; }')]),
}
def build(out, name, std, header, san=SAN):
    exe = os.path.join(out, name + ('.exe' if WIN else '')); d = '-DALOG_H="%s"' % header.replace('\\', '/'); src = os.path.join(HERE, 'async_log_test.cpp')
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import locks, toolchain
        with locks.compiler_slot(): r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/EHsc', '/MT', '/W4', '/D_CRT_SECURE_NO_WARNINGS', '/std:c++%d' % std, d, src, '/Fo' + exe[:-4] + '.obj', '/Fe' + exe], env=toolchain.env(), capture_output=True, cwd=out, creationflags=0x08004000)
    else: r = subprocess.run(['nice', '-n', '10', 'g++', '-std=c++%d' % std, '-O2', '-g1', '-Wall', '-Wextra', '-Wno-misleading-indentation', '-Wno-infinite-recursion', '-Wno-dangling-else', '-pthread', *(['-fsanitize=' + san] if san else []), d, src, '-o', exe], capture_output=True)
    said = (r.stdout + r.stderr).decode('utf-8', 'replace')
    if r.returncode: sys.exit('ASYNC_LOG FAIL: %s does not compile\n%s' % (name, said[-3000:]))
    if 'async_log.h' in said and 'warning' in said: print('compiler (%s): %s' % (name, said[:1500]))
    return exe
# Windows: the renderer's units are compiled with r4session.h, which puts their variables into .r4b / .r4d; a renderer reset puts those back. The ring must not lie there.
def outlives_reset(out, name, header):
    import locks, toolchain
    src = os.path.join(out, name + '.cpp'); open(src, 'w').write('static int g_mine, g_set = 1;\n#include "%s"\nstatic int g_after, g_two = 2; int* use(int i) { static int* const a[] = {&g_mine, &g_set, &g_after, &g_two}; x32::alog::put(1, "x", 1); return a[i]; }\n' % header.replace('\\', '/'))
    with locks.compiler_slot(): c = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/c', '/O2', '/EHsc', '/MT', '/D_CRT_SECURE_NO_WARNINGS', '/std:c++17', '/FI' + os.path.join(X, 'renderer', 'r4session.h'), src, '/Fo' + src[:-4] + '.obj'], env=toolchain.env(), capture_output=True, cwd=out, creationflags=0x08004000)
    if c.returncode: return 'does not compile: ' + c.stdout.decode('utf-8', 'replace')[-600:]
    d = subprocess.run([toolchain.tool('dumpbin.exe'), '/nologo', '/headers', '/symbols', src[:-4] + '.obj'], env=toolchain.env(), capture_output=True, creationflags=0x08004000).stdout.decode('utf-8', 'replace')
    names = dict(re.findall(r'SECTION HEADER #([0-9A-F]+)\s+(\S+) name', d)); at = {s: names.get(n.lstrip('0')) for n, s in re.findall(r'SECT([0-9A-F]+)\s.*?\|\s(\S+)', d)}
    ours = {s: v for s, v in at.items() if '@alog@x32@@3' in s}; mine = [v for s, v in at.items() if re.fullmatch(r'\?g_(mine|after)@@3HA|g_(mine|after)', s)]
    if not any('g_mem' in s for s in ours): return 'g_mem is not in the object'
    bad = ['%s in %s' % (s, v) for s, v in ours.items() if (v or '').startswith('.r4')]; bad += ['a constructor: ' + s for s in at if 'alog' in s and 'initializer$' in s]
    if mine and set(mine) != {'.r4b'}: bad.append("the renderer's own variables are not in .r4b any more: %s" % mine)
    return '; '.join(bad) if bad else (None, '%d variables of the ring, none in .r4b / .r4d' % len(ours))
REPORTS = []; KNOWN = []
def known(p): KNOWN.append(p)
def child(exe, f, words, kill=None, stdout='read', env=None, sec=60):       # -> exit code, stderr, stdout, (time of the kill, seconds it took)
    cmd = ([] if WIN else ['nice', '-n', '10'] + (['setarch', '-R'] if SAN == 'thread' else [])) + [exe, words[0], f, *words[1:]]; t = time.time()
    p = subprocess.Popen(cmd, stdout=subprocess.PIPE, stderr=subprocess.PIPE, env=dict(os.environ, TSAN_OPTIONS='exitcode=0:handle_segv=0:handle_abort=0:handle_sigfpe=0:handle_sigbus=0:handle_sigill=0:use_sigaltstack=0', ASAN_OPTIONS='exitcode=99:detect_leaks=0:handle_segv=0:handle_abort=0:use_sigaltstack=0', **(env or {})), creationflags=0x08000000 if WIN else 0)
    err = []; reader = threading.Thread(target=lambda: err.extend(iter(p.stderr.readline, b'')), daemon=True); reader.start(); at = 0; out = b''
    if kill is not None:
        end = time.time() + sec
        while not any(b'ready' in e for e in err) and time.time() < end and p.poll() is None: time.sleep(.005)
        time.sleep(kill); at = time.time(); p.kill()
    try:
        if stdout == 'read': out = p.stdout.read() if kill is None else b''
        rc = p.wait(sec)
    except subprocess.TimeoutExpired: p.kill(); p.wait(); rc = 'no end within %d s' % sec
    reader.join(5); p.stdout.close(); e = b''.join(err).decode('utf-8', 'replace')
    if SAN == 'thread':                                                     # deliberate: emit copies slots that may be used again meanwhile, then looks at tail or head and throws the copy away
        parts = re.split(r'(?m)^={18}$', e); e = '\n'.join(p for p in parts if not (re.search(r'#0 [^\n]*alog::(emit|Out::text)', p) and re.search(r'#0 [^\n]*(alog::put|memcpy)', p) and not known(p)))
    if SAN and 'WARNING: ThreadSanitizer' in e or SAN and 'ERROR: AddressSanitizer' in e: REPORTS.append((' '.join(words), e))
    return rc, e, out, (at, time.time() - t)
def read(f): return open(f, 'rb').read() if os.path.exists(f) else b''
def numbered(data, n, last=(), twice=False):                               # "line 000000" .. n - 1, whole and in order, then the lines of `last`; twice: a batch may stand there again (a flush took over)
    if data and not data.endswith(b'\n'): return 'the file ends in the middle of a line: %r' % data[-60:]
    want = 0; seen = set(); L = data.split(b'\n')[:-1]
    for i, l in enumerate(L):
        m = re.fullmatch(rb'line (\d{6})', l)
        if not m:
            if l in last: seen.add(l); continue
            return 'line %d is foreign or torn: %r' % (i, l[:80])
        k = int(m[1])
        if k == want: want += 1
        elif k > want or not twice: return 'line %d of the file is number %d, %d should come' % (i, k, want)
    if want != n: return '%d of %d lines, the last ones are missing' % (want, n)
    missing = [l for l in last if l not in seen]; return 'missing: %r' % missing[0] if missing else None
def number(text, word): m = re.search(word + r' (-?[\d.]+)', text); return float(m[1]) if m else float('nan')

def made(t, i):                                                             # the same line as made() in async_log_test.cpp
    x = (t * 7919 + i * 104729 + 1) & 0xFFFFFFFF
    def nxt():
        nonlocal x; x = (x * 1664525 + 1013904223) & 0xFFFFFFFF; return x >> 8
    kind = nxt() % 20; n = 0 if kind == 0 else 1 + nxt() % 23 if kind < 4 else 24 + nxt() % 260 if kind < 17 else 24 + nxt() % 2000 if kind < 19 else 24 + nxt() % 8169
    n = {7: 8192, 8: 236, 9: 237, 10: 472}.get(i % 400, n)
    if n < 24: return bytes([97 + t]) * n
    b = bytearray(b'<%d,%d,%d>' % (t, i, n))
    while len(b) < n: c = nxt(); b.append(10 if c % 40 == 0 else 65 + c % 26)
    return bytes(b)
def order(exe, f, words):
    rc, err, _, _ = child(exe, f, ['order', *words]); N = 800
    if rc or 'refused 0' not in err: return 'exit %s, %s' % (rc, err.strip()[-300:])
    lf = read(f + '.lf'); at = 0; want = [[made(t, i) for i in range(N)] for t in range(8)]; next_ = [0] * 8; zeros = 0; inOrder = []
    while at < len(lf):
        c = lf[at]
        if c == 10: zeros += 1; inOrder.append(b''); at += 1; continue
        t = c - 97 if 97 <= c < 105 else int(lf[at + 1:at + 2]) if c == 60 and lf[at + 1:at + 2].isdigit() else 99
        if t > 7: return 'a torn line at byte %d: %r' % (at, lf[at:at + 60])
        while next_[t] < N and not want[t][next_[t]]: next_[t] += 1; zeros -= 1   # its empty lines came before; which of the empty ones they are nobody can say
        if next_[t] == N: return 'thread %d has a line too many: %r' % (t, lf[at:at + 60])
        w = want[t][next_[t]]
        if lf[at:at + len(w) + 1] != w + b'\n': return 'thread %d, line %d of %d characters is lost, torn or out of order: %r' % (t, next_[t], len(w), lf[at:at + 60])
        next_[t] += 1; at += len(w) + 1; inOrder.append(w)
        if zeros < 0: return 'an empty line of thread %d is missing or late' % t
    for t in range(8): zeros -= sum(1 for w in want[t][next_[t]:] if not w); next_[t] += sum(1 for w in want[t][next_[t]:] if not w)
    if zeros or next_ != [N] * 8: return 'lines per thread %s of %d, empty lines off by %d' % (next_, N, zeros)
    if read(f + '.crlf') != b''.join(w.replace(b'\n', b'\r\n') + b'\r\n' for w in inOrder): return 'CrLf: not the same bytes'
    if read(f + '.raw') != b''.join(inOrder): return 'Raw: not the same bytes'
    return None, '%d lines, %d bytes' % (8 * N, len(lf))
def full(exe, f, words):
    rc, err, _, _ = child(exe, f, ['full']); m = re.search(r'a (\d+) (\d+) b (\d+) (\d+) broken (\d+)', err); said = []
    if rc or not m: return 'exit %s, %s' % (rc, err.strip()[-300:])
    for name, put, no, end in (('.a', int(m[1]), int(m[2]), b'\n'), ('.b', int(m[3]), int(m[4]), b'\r\n')):
        L = read(f + name).split(end)[:-1]; told = whole = 0; last = [-1] * 4
        for l in L:
            d = re.fullmatch(rb'log: (\d+) lines dropped here, the ring was full', l)
            if d: told += int(d[1]); continue
            h = re.match(rb'<(\d),(\d+),(\d+)>', l)
            if not h or len(l) != int(h[3]) or l[h.end():].strip(bytes([65 + int(h[2]) % 26])): return '%s: a torn line %r' % (name, l[:80])
            if int(h[2]) <= last[int(h[1])]: return '%s: thread %s out of order' % (name, h[1])
            last[int(h[1])] = int(h[2]); whole += 1
        if whole + told != put or told != no: return '%s: %d lines + %d told as dropped, %d put, %d refused, broken %s' % (name, whole, told, put, no, m[5])
        said.append('%d + %d dropped = %d' % (whole, told, put))
    return (None, '; '.join(said)) if int(m[2]) else 'the ring was never full: nothing shown'
def best(n, once):                                                          # other programs can only make a time longer, a fault is there every time: the best of n
    for k in range(1 if threading.current_thread().name.startswith('plant') else n):
        r = once()
        if not isinstance(r, str): return r
    return r
def block(exe, f, words):
    def once():
        rc, err, _, _ = child(exe, f, ['block', *words]); v = {k: number(err, k) for k in ('lines', 'put_ms', 'control_ms', 'waits', 'on_frame')}
        if rc or v['lines'] != v['lines']: return 'exit %s, %s' % (rc, err.strip()[-300:])
        text = 'longest put %.3f ms (the same loop without the log %.3f ms), %d waits, %d writes on a game thread' % (v['put_ms'], v['control_ms'], v['waits'], v['on_frame'])
        # 5 ms: far over a copy (microseconds) and what an interrupt takes, far under a write (300 ms). Longer only counts as the machine's when the loop without the log shows the same.
        if v['on_frame'] or v['waits'] > 2 * SLOW or v['put_ms'] > max(5 * SLOW, 2 * v['control_ms']) or v['put_ms'] > 150: return text
        return numbered(read(f), int(v['lines'])) or (None, text)
    return best(3, once)
def crash(exe, f, words):
    how = words[0]; rc, err, _, (_, took) = child(exe, f, ['crash', *words])
    if rc in (0, 90, 91, 92) or isinstance(rc, str): return 'the crash did not end it: exit %s' % rc
    last = [b'thread %d' % k for k in range(8)] if how == 'many' else []; data = read(f); n = 500 if how == 'many' else 1000
    bad = numbered(data, n, last, twice='slow' in words or how in ('many', 'writer'))
    if how == 'many' and bad and bad.startswith('missing') and b'thread ' in data: bad = None   # the first one that is through ends the program
    return bad or (None, 'exit %s after %.1f s' % (hex(rc & 0xFFFFFFFF) if WIN else rc, took))
def stop(exe, f, words):
    rc, err, _, (_, took) = child(exe, f, ['stop', *words])
    if rc != 3: return 'exit %s, %s' % (rc, err[-300:])
    return numbered(read(f), 9000 if 'first' in words else 1000, [] if 'first' in words else [b'thread 0', b'thread 1'] if 'two' in words else [b'STOP: planted'], twice=True) or (None, 'exit 3 after %.1f s' % took)
def hang(exe, f, words):
    if 'live' not in words: child(exe, f, ['hang'], kill=1.0); return numbered(read(f), 1000) or (None, 'killed after 1 s, whole')
    def once():
        at = child(exe, f, ['hang', 'live'], kill=1.0)[3][0]; T = [float(x) for x in re.findall(rb'at ([\d.]+)\n', read(f))]
        if not T: return 'no line of the spinning thread'
        gap = at * 1000 - T[-1]; return 'the last line in the file was %.0f ms old when the process was killed' % gap if gap > 200 * SLOW else (None, 'last line %.0f ms before the kill, %d lines' % (gap, len(T)))
    return best(3, once)
def stuck(exe, f, words):
    def once():
        rc, err, _, _ = child(exe, f, ['stuck', *words]); d, no, broken = (number(err, k) for k in ('delay_ms', 'refused', 'broken'))
        if rc or d != d: return 'exit %s, %s' % (rc, err.strip()[-300:])
        if d > (2700 if 'wake' in words else 1700) * SLOW: return 'the log stood still for %.0f ms' % d
        if 'wake' in words and no != 2: return 'a thread that came back wrote into slots that were given up (refused %d of 2)' % no
        L = read(f).split(b'\n')
        if L.count(b'MARK') != 1: return 'MARK: %d times' % L.count(b'MARK')
        L.remove(b'MARK')
        return numbered(b'\n'.join(L), 40400) or (None, 'the log went on after %.0f ms, %d slots left out' % (d, broken))
    return best(3, once)
def pipe(exe, f, words):
    rc, err, _, (_, took) = child(exe, f, ['pipe'], stdout='nobody', sec=10 * SLOW)
    if rc != 3: return 'exit %s, %s' % (rc, err.strip()[-300:])
    return numbered(read(f), 41000, [b'STOP: planted']) or ('%d lines dropped' % number(err, 'dropped') if number(err, 'dropped') else (None, 'the end took %.0f ms' % number(err, 'end_ms')))
def edge(exe, f, words):
    rc = child(exe, f, ['edge'])[0]; data = read(f); note, long = b'log: 1 lines dropped here, the ring was full\n', b'x' * 8192 + b'\n'
    if rc or data.count(note) != 1 or not data.endswith(long): return 'exit %s, told %d times, long line %s' % (rc, data.count(note), data.endswith(long))
    return numbered(data.replace(note, b'')[:-len(long)], 16384) or (None, 'refused as a whole, the last place is good; 8193 characters are cut')
def takeover(exe, f, words):
    rc, err, _, _ = child(exe, f, ['takeover'])
    if rc or number(err, 'back') < 10: return 'exit %s, %s' % (rc, err[-300:])
    n = int(number(err, 'lines')); twice = []
    for e in ('.a', '.b'):
        data = re.sub(rb'(?m)^line (\d{6})(x*)$', lambda m: b'line ' + m[1] if len(m[2]) == int(m[1]) * 37 % 700 else m[0], read(f + e)); twice.append(data.count(b'\n') - n)
        if why := numbered(data, n, twice=True): return e + ': ' + why
    return None, '%d lines, %d and %d of them stand there twice' % (n, *twice)
def normal(exe, f, words):
    rc, err, out, _ = child(exe, f, ['normal', *words])
    if rc: return 'exit %s, %s' % (rc, err[-300:])
    return numbered(read(f), 3200, twice='slow' in words) or (None if 'hang' in words else numbered(out.replace(b'\r\n', b'\n'), 3200)) or (None, 'file%s whole' % ('' if 'hang' in words else ' and console'))
def reopen(exe, f, words): rc = child(exe, f, ['reopen'])[0]; return 'exit %s' % rc if rc else numbered(read(f), 40) or (None, 'whole')
def early(exe, f, words): rc = child(exe, f, ['early'], env={'ALOG_EARLY': f})[0]; return 'exit %s' % rc if rc else numbered(read(f), 20) or (None, 'whole')
JUDGE = dict(order=order, edge=edge, full=full, block=block, crash=crash, stop=stop, hang=hang, stuck=stuck, pipe=pipe, takeover=takeover, normal=normal, early=early, reopen=reopen)
CASES = ['edge', 'order', 'order flushes', 'full', 'pipe', 'takeover', 'normal slow', 'normal hang', 'early', 'reopen', 'stop', 'stop slow', 'stop hang', 'stop two', 'stop first', 'hang'] + \
        ['crash ' + k for k in (*(() if SAN == 'thread' else ('again hang',)), 'null', 'null slow', 'null hang', 'abort', 'abort hang', 'terminate', 'throw', 'stack', 'put', 'many', 'many hang', 'writer')] + (['crash fastfail'] if WIN else [])
ALONE = ['block', 'hang live', 'stuck', 'stuck wake']                        # these measure times: one after the other, nothing else of ours beside them
OLD = [('the old way: fprintf + fflush on the game thread', 'block plant'), ('a crash without flush', 'crash null slow plant'), ('abort without flush', 'crash abort slow plant'), ('a STOP without flush', 'stop slow plant')]
def main():
    ram = tempfile.mkdtemp(prefix='async_log_', dir='/dev/shm') if '--out' not in sys.argv and os.access('/dev/shm', os.W_OK) else None   # a full disk stands still for seconds by itself
    out = os.path.abspath(arg('--out')) if '--out' in sys.argv else tempfile.mkdtemp(prefix='async_log_'); os.makedirs(out, exist_ok=True); bad = []; t0 = time.time(); caught = 0
    def go(exe, case, tag=''):
        w = case.split(); f = os.path.join(ram or out, re.sub(r'\W+', '_', tag + case) + '.log'); r = JUDGE[w[0]](exe, f, w[1:])
        if not isinstance(r, str) or tag[:1] == 'p' or w[-1] == 'plant':       # what failed stays with --out
            for e in ('', '.a', '.b', '.lf', '.crlf', '.raw'): os.path.exists(f + e) and os.remove(f + e)
        return r
    def tell(case, r): ok = not isinstance(r, str); print('%5.1f s %-22s %s' % (time.time() - t0, case, 'ok    ' + (r[1] if r else '') if ok else 'FAIL  ' + r), flush=True); ok or bad.append(case)
    try:
        plants = [] if '--no-plants' in sys.argv or SAN else list(PLANTS.items()); text = open(HEADER, encoding='utf-8', newline='').read(); todo = [('t20', 20, HEADER), ('t17', 17, HEADER)]
        for i, (name, (case, changes)) in enumerate(plants):
            t = text
            for a, b in changes:
                if t.count(a) != 1: sys.exit('ASYNC_LOG FAIL: the place of plant "%s" is not in async_log.h any more: %s' % (name, a))
                t = t.replace(a, b)
            h = os.path.join(out, 'plant%d.h' % i); open(h, 'w', encoding='utf-8', newline='').write(t); todo.append(('plant%d' % i, 20, h))
        with concurrent.futures.ThreadPoolExecutor(1 if WIN else 4) as pool: exe = dict(zip([t[0] for t in todo], pool.map(lambda t: build(out, *t), todo)))
        built = time.time() - t0; want = lambda c: not ONLY or c.startswith(ONLY)
        if WIN and want('reset'):
            tell('reset', outlives_reset(out, 'reset', HEADER)); h = os.path.join(out, 'plant_reset.h'); pushed = '#pragma bss_seg(push, alog, ".bss")'
            if text.count(pushed) != 1: bad.append('reset plant')
            open(h, 'w', encoding='utf-8', newline='').write(text.replace(pushed, '#pragma bss_seg(push, alog)')); p = outlives_reset(out, 'plant_reset', h)
            print('        plant: the ring lies in the renderer\'s sections: %s' % ('CAUGHT' if isinstance(p, str) and 'in .r4b' in p else 'MISSED %s' % (p,))); isinstance(p, str) and 'in .r4b' in p or bad.append('plant reset')
        for c in filter(want, ALONE): tell(c, go(exe['t20'], c))
        with concurrent.futures.ThreadPoolExecutor(6) as pool:
            jobs = [(c, pool.submit(go, exe['t20'], c)) for c in CASES if want(c)] + [(c + ' (C++17)', pool.submit(go, exe['t17'], c, 't17')) for c in ('order', 'early', 'crash null') if want(c)]
            for c, j in jobs: tell(c, j.result())
        if '--no-plants' not in sys.argv and not SAN and not ONLY:
            if bad: print('plants not run: async_log.h as it is does not pass')   # every plant would look caught
            else:
                with concurrent.futures.ThreadPoolExecutor(6, 'plant') as pool:
                    jobs = [(n, pool.submit(go, exe['t20'], c)) for n, c in OLD] + [(n, pool.submit(go, exe['plant%d' % i], c, 'p%d' % i)) for i, (n, (c, _)) in enumerate(plants)]
                    for n, j in jobs:
                        r = j.result(); hit = isinstance(r, str); caught += hit; print('plant %-52s %s' % (n, 'CAUGHT: ' + r[:130] if hit else 'MISSED')); hit or bad.append('plant: ' + n)
        for words, e in REPORTS: print('--- sanitizer, case %s\n%s' % (words, e[:6000]))
    finally:
        if not arg('--out'): shutil.rmtree(out, ignore_errors=True)
        if ram: shutil.rmtree(ram, ignore_errors=True)
    print('ASYNC_LOG %s, %d plants caught, %.0f s (%.0f s of them compiling)%s' % ('FAIL: ' + ', '.join(bad) if bad else 'PASS', caught, time.time() - t0, built, ', %d sanitizer reports, %d of the deliberate race in emit' % (len(REPORTS), len(KNOWN)) if SAN else '')); return 1 if bad or REPORTS else 0
if __name__ == '__main__': sys.exit(main())
