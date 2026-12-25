"""run.py - quiet textures and buffers leave the low 4 GB a few at a time (d3d9/objects.cpp) with the end state of the old rule (all in one frame).
  python -B src/x64/clean/tests/quiet_memory/run.py [--time]      exit 0 = all hold, every plant caught. Windows (cl) and Linux (g++; DXVK=<prefix with include/dxvk/d3d9.h>)
1. the same story by both rules, 6 seeds: the state at the end is equal, no byte lost, nothing locked moves, at most 2 MB + one piece leave a frame (inside the test).
2. low memory short (G64_LOW_MB=200): equal after EVERY 60th frame: nothing waits then.  3. --time: 364 MB at once (one piece of 64 MB), the longest frame old and new.  4. the plants."""
import concurrent.futures, os, subprocess, sys
HERE = os.path.dirname(os.path.abspath(__file__)); C = os.path.dirname(os.path.dirname(HERE)); X = os.path.dirname(C); REPO = os.path.dirname(os.path.dirname(X))
OUT = os.path.join(REPO, 'out', 't', 'quiet_memory'); WIN = os.name == 'nt'; REAL = os.path.join(X, 'd3d9', 'objects.cpp')
DXVK = os.environ.get('DXVK', '/dev/shm/t2home/bsp_native/dxvk-pkg')
PLANTS = [('a released object stays in the list', 'if (waits) g_wait[waits - 1] = nullptr; ', ''),
          ('a texture is lost when the budget is used up', 'l.hi, l.bytes, budget, spent)) return;', 'l.hi, l.bytes, budget, spent)) { ++g_waitAt; return; }'),
          ('a moved object still counts as waiting', 'drop_copy(); o->waits = 0;', 'drop_copy();'),
          ('the last byte is not copied', 'budget - spent); memcpy(g_copy + g_copied, gp<u8>(mem) + g_copied, n);', 'budget - spent); memcpy(g_copy + g_copied, gp<u8>(mem) + g_copied, n - (g_copied + n == bytes));'),
          ('a copy that goes on starts at the front again', 'gp<u8>(mem) + g_copied, n)', 'gp<u8>(mem), n)'),
          ('the half copy of a released object is used for the next one', 'if (!o) { drop_copy(); continue; }', 'if (!o) continue;'),
          ('the half copy of an object locked in between is used for the next one', 'drop_copy(); o->waits = 0;', 'o->waits = 0;'),
          ('a locked buffer moves', 'if (is_due(b) && !move_piece(', 'if (b->mem && !move_piece('),
          ('textures locked while they waited move all the same', 'is_due(t)) for (auto& l : t->lv) if (l.mem && !l.locked && ', 't) for (auto& l : t->lv) if (l.mem && '),
          ('no budget', 'gpages_short() ? ~0ull : kMoveBytes', '~0ull'),
          ('short memory waits too', 'gpages_short() ? ~0ull : kMoveBytes', 'kMoveBytes')]

def compile_(name, objects):
    d = os.path.join(OUT, name); os.makedirs(d, exist_ok=True); exe = os.path.join(d, 'test.exe'); inc = '/' .join(objects.split(os.sep)); src = os.path.join(HERE, 'quiet_memory_test.cpp'); mem = os.path.join(X, 'runtime', 'mem.cpp')
    if WIN:
        sys.path.insert(0, os.path.join(REPO, 'tools', 'build')); import toolchain
        r = subprocess.run([toolchain.tool('cl.exe'), '/nologo', '/O2', '/EHsc', '/std:c++20', '/w', '/utf-8', '/DNOMINMAX', '/DOBJECTS_CPP="%s"' % inc, '/I' + os.path.join(X, 'd3d9'), '/I' + os.path.join(X, 'runtime'), '/I' + C, '/I' + X,
                            '/Fo' + d + os.sep, '/Fe' + exe, src, mem], env=toolchain.env(), capture_output=True, cwd=d)
    else:
        r = subprocess.run(['g++', '-std=c++20', '-O2', '-g1', '-w', '-pthread', '-include', C + '/linux/native/compat_gcc.h', '-I' + C + '/linux/boot/inc', '-I' + X + '/runtime', '-c', mem, '-o', d + '/mem.o'], capture_output=True)
        if not r.returncode: r = subprocess.run(['g++', '-std=c++20', '-O2', '-g1', '-fno-strict-aliasing', '-fpermissive', '-w', '-DNOMINMAX', '-pthread', '-no-pie', '-DOBJECTS_CPP="%s"' % inc, '-include', X + '/d3d9/linux/d3d9_posix.h', '-I' + X + '/renderer/linux', '-I' + DXVK + '/include/dxvk',
                                                 '-I' + X + '/d3d9', '-I' + C, '-I' + X, src, d + '/mem.o', '-o', exe, '-ldl'], capture_output=True)
    if r.returncode: sys.exit('%s does not compile:\n%s' % (name, (r.stdout + r.stderr).decode('utf-8', 'replace')[-3000:]))
    return exe

def fly(exe, rule, seed, low=None):
    env = dict(os.environ); env.pop('G64_LOW_MB', None)
    if low: env['G64_LOW_MB'] = str(low)
    try: r = subprocess.run([exe, rule, str(seed)], env=env, capture_output=True, text=True, errors='replace', timeout=300)
    except subprocess.TimeoutExpired: return 9, ['FAULT no end']
    return r.returncode, r.stdout.splitlines()
pick = lambda lines, what: [l for l in lines if l.startswith(what)]

def judge(exe, seeds):
    """what is wrong with this program against the old rule; None = nothing"""
    for s in seeds:
        for low in (None, 200):
            (a, x), (b, y) = fly(exe, 'old', s, low), fly(exe, 'new', s, low); where = 'seed %d%s: ' % (s, ', low memory short' if low else '')
            if a or b: return where + (pick(x + y, 'FAULT') or ['exit %d / %d' % (a, b)])[0]
            for what in ('state', 'frame') if low else ('state',):
                p, q = pick(x, what), pick(y, what)
                if not p: return where + 'no ' + what
                if p != q: return where + 'differs: ' + next(('old "%s" new "%s"' % (i, j) for i, j in zip(p, q) if i != j), 'length')
    return None

def main():
    exe = compile_('real', REAL); bad = 0
    if '--time' in sys.argv:
        for rule in ('old', 'new'): print('\n'.join(pick(fly(exe, rule, 'time')[1], 'time')))
    with concurrent.futures.ThreadPoolExecutor(3 if WIN else 8) as pool:
        for s, r in zip(range(1, 7), pool.map(lambda s: judge(exe, [s]), range(1, 7))): print('story %d: %s' % (s, r or 'the old and the new rule end alike')); bad += bool(r)
        n = pick(fly(exe, 'new', 1)[1], 'state'); m = [int(pick(fly(exe, r, 1)[1], 'most')[0].split()[1]) for r in ('old', 'new')]; print('  %d pieces compared; most bytes moved in a frame: old %d, new %d' % (len(n), *m))
        text = open(REAL, encoding='utf-8').read().replace('\r\n', '\n')
        def plant(ip):
            i, (what, old, new) = ip
            if text.count(old) != 1: return what, None, 'its text is there %d times' % text.count(old)
            p = os.path.join(OUT, 'plant%d.cpp' % i); open(p, 'w', encoding='utf-8').write(text.replace(old, new)); return what, judge(compile_('plant%d' % i, p), range(1, 7)), ''
        for what, r, why in pool.map(plant, enumerate(PLANTS)): print('plant "%s": %s' % (what, 'caught (%s)' % r[:110] if r else 'NOT CAUGHT ' + why)); bad += not r
    print('QUIET MEMORY %s' % ('FAILED' if bad else 'PASS (%d plants caught)' % len(PLANTS))); return 1 if bad else 0

if __name__ == '__main__': sys.exit(main())
