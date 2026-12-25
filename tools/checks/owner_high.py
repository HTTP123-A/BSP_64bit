# owner_high.py - check (Step 2a S2, 19.12): the memory of the native 64-bit owners (src/x64/clean/own/shared/handles.h) is never below 4 GB.
# Bug class: a native object whose pointer is cut to 32 bits (addressOf, u32(ptr), a 32-bit field) must never quietly hit a guest address. The owners' memory is
# therefore always above 4 GB, checked at the start and at every block, and in test builds (BSP_CHECK_ADDRESSES) the low 32 bits of every owner block are
# reserved with no access so the cut pointer faults. The release build logs the owner heap once; this check reads it back.
#   python -B tools/checks/owner_high.py log LOG...   grade guest64.log: exactly one "native64: owner heap at 0x<hex>" line, address >= 4 GB, no "owner memory stops" line
#                                                     (PASS / FAIL; the Lenovo tour calls it; a log without the line FAILS)
#   python -B tools/checks/owner_high.py unit         build + run src/x64/clean/tests/native64/owner_high_test.cpp (MSVC here, g++ where there is no cl), with and without BSP_CHECK_ADDRESSES
#   python -B tools/checks/owner_high.py --selftest   grader plants + wiring plant + unit test + the plants of the test (malloc owner, no reservation, no addressOf check; g++: a mapping for each owner): each must FAIL
#   The machine can be short of memory for a moment (compilers beside it). Then the test ends with 77 / "no memory", or cl says so: that is neither a pass nor a caught plant.
#   The case is run again after a pause, TRIES times in all; if it never gets the memory the check is red with "NO MEMORY ... not decided".
#   (tools/build/player.py runs "--selftest" in its names step)
import os, re, shutil, subprocess, sys, time
from concurrent.futures import ThreadPoolExecutor
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
CLEAN = R + '/src/x64/clean'; TEST = CLEAN + '/tests/native64/owner_high_test.cpp'
WORK = R + '/out/owner_high'
JOBS = max(1, min(4, int(os.environ.get('BSP_CHECK_JOBS', '2'))))
LINE = re.compile(r'native64: owner heap at 0x([0-9a-fA-F]{1,16})\s*$')
STOP = re.compile(r'native64: owner memory stops')

def grade(lines):
    """-> (verdict, reasons)"""
    seen = [int(m[1], 16) for m in (LINE.search(l) for l in lines) if m]
    bad = []
    if not seen: bad.append('no "native64: owner heap at 0x..." line in the log')
    if len(seen) > 1: bad.append('the owner heap line came %d times (once expected)' % len(seen))
    for a in seen:
        if a >> 32 == 0: bad.append('owner heap at 0x%x is below 4 GB' % a)
    for l in lines:
        if STOP.search(l): bad.append('owner memory stopped the program: ' + l.strip()[:200])
    return ('FAIL' if bad else 'PASS'), bad

# ---- build and run the unit test
def tools():
    if os.name == 'nt':
        sys.path.insert(0, R + '/tools/build'); import toolchain
        env = dict(os.environ); env.update(toolchain.env()); return 'cl', toolchain.tool('cl.exe'), env
    gpp = shutil.which('g++')
    return ('g++', gpp, dict(os.environ)) if gpp else (None, None, None)

NO_MEMORY = 77; TRIES = 6; PAUSE = 10
CL_MEMORY = re.compile(r'\bC1060\b|\bC1076\b|\bC3859\b|\bLNK1102\b|out of heap space|cannot allocate memory|out of memory', re.I)
class NoMemory(Exception): pass

def patiently(case, tag, wait=time.sleep):
    """run case() until it has a result of its own; no memory is never a result"""
    for left in range(TRIES - 1, -1, -1):
        code, out = case()
        if code != NO_MEMORY: return code, out
        if left: wait(PAUSE)
    raise NoMemory('%s: NO MEMORY in %d tries, not decided: %s' % (tag, TRIES, out.strip()[-200:]))

def build_run(tag, *rest):
    return patiently(lambda: build_run_once(tag, *rest), tag)

def build_run_once(tag, defines=(), includes=(), linkflags=(), nopie=False):
    """-> (exit code, output) of the test built into WORK/tag; includes come first (a planted copy of a header)"""
    kind, exe, env = tools()
    if not kind: return None, 'no compiler (cl or g++) here'
    d = '%s/%s' % (WORK, tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    inc = list(includes) + [CLEAN, R + '/src/x64']
    if kind == 'cl':
        cmd = [exe, '/nologo', '/EHsc', '/std:c++20', '/O1', '/Fe:' + d + '/t.exe', '/Fo:' + d + '/t.obj'] + ['/D' + x for x in defines] + ['/I' + i for i in inc] + [TEST]
        if linkflags: cmd += ['/link'] + list(linkflags)
    else:
        cmd = [exe, '-std=c++20', '-O1', '-pthread', '-o', d + '/t'] + ['-D' + x for x in defines] + ['-I' + i for i in inc + [CLEAN + '/linux/native/inc']] + ([ '-no-pie'] if nopie else []) + [TEST]
    c = subprocess.run(cmd, capture_output=True, text=True, errors='replace', env=env, cwd=d)
    if c.returncode and CL_MEMORY.search(c.stdout + c.stderr): return NO_MEMORY, (c.stdout + c.stderr)[-300:]
    if c.returncode: return 2, 'build failed: ' + (c.stdout + c.stderr)[-1200:]
    run = [d + ('/t.exe' if kind == 'cl' else '/t')]
    r = subprocess.run(run, capture_output=True, text=True, errors='replace', cwd=d, timeout=300)
    return r.returncode, (r.stdout + r.stderr)

def builds(cases):
    tools()  # Prepare the compiler environment before starting workers.
    with ThreadPoolExecutor(max_workers=JOBS) as pool:
        pending = [pool.submit(build_run, *case) for case in cases]
        return [job.result() for job in pending]

def unit():
    bad = 0
    cases = [('plain', ()), ('checked', ('BSP_CHECK_ADDRESSES',))]
    if tools()[0] == 'g++': cases += [('game', GAME), ('guarded', GUARDED)]
    for (tag, defs), (code, out) in zip(cases, builds(cases)):
        print('owner_high_test (%s): %s' % (tag, out.strip().splitlines()[-1] if out.strip() else '(no output)'))
        for l in out.splitlines():
            if l.startswith('mappings:'): print('  ' + l)
        if code is None: print(out); return 1
        if code: bad += 1; print(out[-1500:])
    return 1 if bad else 0

# ---- plants: a header copy with one fault, the test must FAIL (and say why)
def planted_header(tag, change):
    d = '%s/plant_%s' % (WORK, tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/own/shared')
    s = open(CLEAN + '/own/shared/handles.h', encoding='utf-8').read(); t = change(s)
    assert t != s, 'plant %s changed nothing (handles.h moved on: update the plant)' % tag
    shutil.copy(CLEAN + '/own/shared/word_watch.h', d + '/own/shared')
    open(d + '/own/shared/handles.h', 'w', encoding='utf-8').write(t); return d

def plant1(s):          # ownerAllocate takes malloc (and nothing checks it)
    a = s.index('inline void* ownerAllocate')
    body = 'inline void* ownerAllocate(std::size_t bytes) { void* block = std::malloc(bytes); if (!block) throw std::bad_alloc(); return block; }\n'
    release = 'inline void ownerRelease(void* block) { std::free(block); }\n'
    s = s[:a] + body + release + s[s.index('inline std::uintptr_t ownerHeapStart'):]
    return s.replace('(void)ownerHeap();', 'ownerFirstBlock() = reinterpret_cast<std::uintptr_t>(std::malloc(16));')

def plant_floor(s):
    return s.replace('&param, 1);', 'nullptr, 0);')

def plant3(s):
    return s.replace('    ownerReserveBand();', '    /* missing band */', 1)

def plant_low(s):
    a = s.index('    static const auto low =')
    return s[:a] + s[s.index('}', a):]

GAME = ('BSP_LINUX_BOOT',)                                                    # the Linux game (rows.mk without SAN)
GUARDED = ('BSP_CHECK_ADDRESSES', 'BSP_LINUX_BOOT')                           # a Linux test build without the address sanitizer: size classes, in regions that a cut pointer misses
def plant_keep(s): return s.replace('ownerRegionEnds(void* at, std::size_t bytes) { munmap(at, bytes); }', 'ownerRegionEnds(void*, std::size_t) {}')   # Linux: the region of a large block is never given back
def plant_region(s): return s.replace('    return ownerCheckedPage(bytes);', '    return mmap(nullptr, bytes, PROT_READ | PROT_WRITE, MAP_PRIVATE | MAP_ANONYMOUS, -1, 0);')
def plant_pages(s): return s.replace(' || !defined(BSP_LINUX_BOOT)', ' || defined(BSP_LINUX_BOOT)')
def plant_twice(s): return s.replace('        cache.head[bin] = p->next;\n', '')      # a block of the cache is given out again and again

def wiring(main, handles):
    """-> list of what is missing in boot/main.cpp and handles.h"""
    miss = ['boot/main.cpp lost "%s": the release build would not log the owner heap (the Lenovo grader would FAIL)' % n for n in ('game::ownerSink()', 'game::ownerHeapStart()', 'gstop(nullptr, "%s", text)') if n not in main]
    miss += ['handles.h lost "%s"' % n for n in ('ownerAbove4GB(probe)', 'ownerStop("heap block is below 4 GB", block);', 'ownerStop("owner page is below 4 GB", block);', 'native64: owner heap at 0x%llx', 'ownerCheckedPage(bytes + 16)', 'BSP_CHECK_ADDRESSES') if n not in handles]
    return miss

def selftest():
    # 1. the grader
    good = ['[  0.1 t1] boot', '[  0.1 t1] native64: owner heap at 0x208f4ed0860']
    assert grade(good)[0] == 'PASS', grade(good)
    plants = {'line missing': good[:1], 'below 4 GB': [good[1].replace('0x208f4ed0860', '0x7ff0000')], 'twice': good + good[1:], 'malformed': [good[1] + 'oops'],
              'stop line': good + ['[ 0.2 t1] native64: owner memory stops: heap block is below 4 GB (block at 0000000012340000)']}
    for name, lines in plants.items(): assert grade(lines)[0] == 'FAIL', 'planted "%s" was not caught' % name
    print('owner_high selftest: grader ok (%d planted logs fail)' % len(plants))
    # 2. wiring: boot/main.cpp starts the owner memory and routes its log + stop to glog / gstop; handles.h keeps its checks
    main = open(R + '/src/x64/boot/main.cpp', encoding='utf-8', errors='replace').read(); handles = open(CLEAN + '/own/shared/handles.h', encoding='utf-8').read()
    assert not wiring(main, handles), wiring(main, handles)
    assert wiring(main.replace('game::ownerHeapStart();', ''), handles), 'planted "main.cpp does not start the owner heap" was not caught'
    assert wiring(main.replace('game::ownerSink() =', 'int unused ='), handles), 'planted "no sink" was not caught'
    assert wiring(main, handles.replace('ownerStop("heap block is below 4 GB", block);', '')), 'planted "no check of a later block" was not caught'
    print('owner_high selftest: wiring ok (boot/main.cpp + handles.h; 3 planted breaks fail)')
    # 3. the unit test passes, and each planted fault makes it fail
    kind = tools()[0]
    if not kind: print('no compiler'); return 1
    if unit(): return 1
    # 3a. no memory is its own result: a bad_alloc in a thread ends with 77 and its name; it is tried again, and never taken for a pass or for a caught plant
    starved = subprocess.run([WORK + '/plain/t' + ('.exe' if kind == 'cl' else ''), 'no-memory'], capture_output=True, text=True, errors='replace', timeout=60)
    assert starved.returncode == NO_MEMORY and 'stopped: no memory' in starved.stdout, 'planted "no memory" gave exit %s: %s' % (starved.returncode, starved.stdout[-300:])
    answers = iter([(NO_MEMORY, ''), (NO_MEMORY, ''), (1, 'FAIL x')]); waits = []
    assert patiently(lambda: next(answers), 'x', waits.append) == (1, 'FAIL x') and len(waits) == 2
    try: patiently(lambda: (NO_MEMORY, 'stopped: no memory'), 'x', waits.append)
    except NoMemory: pass
    else: raise AssertionError('a test that never got memory was taken for a result')
    print('owner_high selftest: no memory is its own result (exit %d, tried again, red at the end)' % NO_MEMORY)
    nopie = kind == 'g++'; lowflags = ['/LARGEADDRESSAWARE:NO'] if kind == 'cl' else []
    cases = [('malloc owner (plant 1)', plant1, (), lowflags, nopie), ('no band (plant 3)', plant3, ('BSP_CHECK_ADDRESSES',), [], False), ('no low guard (plant 3b)', plant_low, ('BSP_CHECK_ADDRESSES',), [], False)]
    if kind == 'cl': cases.append(('no address requirement', plant_floor, (), [], False))
    if kind == 'g++': cases += [('regions anywhere', plant_region, GUARDED, [], False), ('a mapping for each owner', plant_pages, GUARDED, [], False), ('a block given twice', plant_twice, GAME, [], False), ('large region kept', plant_keep, GAME, [], False)]
    jobs = [('planted_' + change.__name__, defs, [planted_header(change.__name__, change)], link, np)
            for name, change, defs, link, np in cases]
    # plant 2: addressOf without its check (hot.h copy): the abort test fails
    hot = open(CLEAN + '/own/hot.h', encoding='utf-8').read()
    d = '%s/plant_noaddr' % WORK; shutil.rmtree(d, ignore_errors=True); os.makedirs(d + '/own')
    t = hot.replace('if (at >> 32) [[unlikely]] addressAbove4GB(object);', '').replace('#include "../clean.h"', '#include "%s/clean.h"' % CLEAN)
    assert t != hot; open(d + '/own/hot.h', 'w', encoding='utf-8').write(t)
    results = builds(jobs + [('planted_noaddr', ('BSP_CHECK_ADDRESSES',), [d])])
    for (name, change, defs, link, np), (code, out) in zip(cases, results):
        expected = {plant1: 'FAIL owner block below 4 GB', plant_floor: 'FAIL missing 8 GB requirement',
                    plant3: 'FAIL 4-8 GB guard writable', plant_low: 'FAIL truncated pointer writable',
                    plant_region: 'FAIL outside truncated pointer guard', plant_pages: 'the game ends at 65530', plant_keep: 'FAIL large region retained', plant_twice: 'FAIL a block was written by another'}[change]
        assert (code == 1 or code < 0 and change is plant_twice) and expected in out, 'planted "%s" was not caught by the unit test: exit %s\n%s' % (name, code, out[-800:])
        print('owner_high selftest: %s -> test fails: %s' % (name, [l for l in out.splitlines() if expected in l][0][:200]))
    code, out = results[-1]
    assert code not in (None, 2) and code != 0 and 'did not abort' in out, 'planted "addressOf without the check" was not caught: exit %s\n%s' % (code, out[-800:])
    print('owner_high selftest: addressOf without its check (plant 2) -> test fails: %s' % [l for l in out.splitlines() if 'FAIL' in l][0][:200])
    print('owner_high selftest: ok')
    return 0

def main():
    a = sys.argv[1:]
    try:
        if a == ['--selftest']: return selftest()
        if a == ['unit']: return unit()
    except NoMemory as e: print('owner_high: ' + str(e)); return 1
    if a[:1] == ['log'] and len(a) > 1:
        lines = []
        for p in a[1:]:
            try: lines += open(p, encoding='latin1').read().splitlines()
            except OSError: pass
        v, why = grade(lines)
        for w in why: print('  BAD', w)
        print('VERDICT owner_heap: %s' % v); return 0 if v == 'PASS' else 1
    print('usage: owner_high.py unit | --selftest | log LOG...'); return 2
if __name__ == '__main__':
    sys.exit(main())
