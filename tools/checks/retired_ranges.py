# retired_ranges.py - check (Step 2a S4, 20.12): the exe's fixed data that moved into a 64-bit owner has no user left, and a leftover user is stopped and named.
# tools/checks/retired_ranges.tsv lists every range that a step retired (address, bytes, name, step, the exe functions that used it, the plants). The rows of the owner call
# game::retire(address, bytes, name) (own/shared/retired_watch.h); here the same list is held against the machine code and against the stop mode of the watch.
#   python -B tools/checks/retired_ranges.py              the list against the exe: every function whose code holds an address of a retired range is a row of ours (a readable one)
#   python -B tools/checks/retired_ranges.py --selftest   that, then the stop mode (tests/native64/retired_range_test.cpp: neighbour passes, read and write stop), then the real code of each
#                                                         line with its page closed (tests/limits/curve_guards_test.cpp built with RETIRED_STRICT: the unplanted code must pass, a leftover
#                                                         taker must stop with exit 86 and name its function), then plants of the list itself. Each plant must be caught.
#   (tools/build/player.py runs "--selftest" in its names step.) MSVC on Windows (a pdb names the function), g++ -rdynamic on Linux (the mechanism test only).
# The judge does not close the pages: the exe's own code runs on them there, and the twin export writes them; its twin row (own/effects/curve_pool_twin.cpp) makes the exe's and the
# owner's bytes compare.
import os, re, shutil, struct, subprocess, sys
from concurrent.futures import ThreadPoolExecutor
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
CLEAN = R + '/src/x64/clean'; TEST = CLEAN + '/tests/native64/retired_range_test.cpp'; CURVES = CLEAN + '/tests/limits/curve_guards_test.cpp'
TSV = os.path.join(R, 'tools/checks/retired_ranges.tsv'); WORK = R + '/out/retired_ranges'
STOP = 86
JOBS = max(1, min(4, int(os.environ.get('BSP_CHECK_JOBS', '2'))))
EXE = next((p for p in (os.environ.get('BSP_GAME_EXE'), R + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe') if p and os.path.isfile(p)), None)

def lines(p): return [l.rstrip('\r\n').split('\t') for l in open(p, encoding='utf-8') if l.strip() and l[0] != '#']
def ranges():
    out = []
    for r in lines(TSV):
        users = [int(u.split('=')[0], 16) for u in r[4].split()]; dead = {int(u.split('=')[0], 16) for u in r[4].split() if u.endswith('=dead')}   # HEX=dead: nobody calls it any more
        out.append(dict(address=int(r[0], 16), bytes=int(r[1], 0), name=r[2], step=r[3], users=users, dead=dead, plant1=r[5], plant2=r[6]))
    return out

# ---- the machine code: every 4-byte word of the exe that lies in a range, and the function that holds it
def exe_hits(rs, names):
    d = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 24 + 28)[0]
    starts = sorted(a for a in names); import bisect
    # Find the high two bytes first. Keep overlapping and unaligned words.
    prefixes = {struct.pack('<H', hi) for r in rs
                for hi in range(max(0, r['address'] >> 16), min(65536, ((r['address'] + r['bytes'] - 1) >> 16) + 1))}
    out = []
    for i in range(n):
        s = pe + 24 + oh + 40 * i; sec = d[s:s + 8].rstrip(b'\0'); vs, va, raw, rp = struct.unpack_from('<IIII', d, s + 8)
        body = d[rp:rp + raw]
        offsets = []
        for prefix in prefixes:
            pos = body.find(prefix, 2)
            while pos >= 0:
                offsets.append(pos - 2)
                pos = body.find(prefix, pos + 1)
        for m in sorted(offsets):
            v = struct.unpack_from('<I', body, m)[0]
            for r in rs:
                if r['address'] <= v < r['address'] + r['bytes']:
                    at = base + va + m
                    if sec == b'.text': k = bisect.bisect_right(starts, at) - 1; out.append((r, 'code', starts[k] if k >= 0 else 0, at, v))
                    else: out.append((r, sec.decode(), 0, at, v))
    return out
def names_table():
    fn = {}
    for l in open(R + '/tools/lifter/names/bsp_names.tsv', encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 1 and re.fullmatch('(0x)?[0-9a-fA-F]{6,8}', p[0]): fn[int(p[0], 16)] = p[1]
    # The names file skips two wrappers after the return of RefcountedRelease.
    fn.update({0x924D20: 'takeWeakSlot', 0x924D30: 'giveWeakSlot'})
    return fn
def readable_rows():
    """VAs that a readable file of own/ registers as a row: { 0xVA, "module", ...  (folders generated_*, lanec_*, auto* are not readable)"""
    own = CLEAN + '/own'; found = set()
    for top, dirs, files in os.walk(own):
        rel = os.path.relpath(top, own).replace('\\', '/')
        if re.match(r'(generated_|lanec_|auto)', rel): dirs[:] = []; continue
        for f in files:
            if f.endswith(('.cpp', '.inc')):
                for l in open(os.path.join(top, f), encoding='utf-8', errors='replace'):
                    m = re.match(r'\s*(?:ROW\(|\{)\s*0x([0-9A-Fa-f]{6,8})\s*,\s*"', l)
                    if m: found.add(int(m.group(1), 16))
    return found
def scan(rs):
    fn = names_table()
    hits = exe_hits(rs, fn)
    callers = {dead: exe_hits([dict(address=dead, bytes=1)], fn) for r in rs for dead in r['dead']}
    return fn, readable_rows(), hits, callers

def check_list(rs, plant=None, evidence=None):
    """-> list of faults. plant: 'dropped user' / 'foreign row' for the plants of the check itself"""
    if not EXE: return ['retired_ranges: no exe (BSP_GAME_EXE or assets/ref/bsp_hybrid.exe)']
    bad = []; fn, rows, hits, callers = evidence or scan(rs)
    if plant == 'dropped user':
        changed = {id(r): dict(r, users=r['users'][1:]) for r in rs}
        rs = list(changed.values())
        hits = [(changed[id(r)], *rest) for r, *rest in hits]
    if plant == 'foreign row': rows = rows - {rs[0]['users'][0]}
    for r, kind, func, at, v in hits:
        if kind != 'code': bad.append('%s +%X: a word of the exe\'s %s (%08X holds %08X) points into the retired range' % (r['name'], v - r['address'], kind, at, v)); continue
        if func not in r['users']: bad.append('%s +%X: %08X %s (function %08X) holds its address and is not in retired_ranges.tsv' % (r['name'], v - r['address'], at, fn.get(func, '?'), func)); continue
        if func in r['dead']: continue
        if func not in rows: bad.append('%s: %08X %s uses it and has no readable row of ours (own/): the exe code would run on the retired range' % (r['name'], func, fn.get(func, '?')))
    hit = {func for r, kind, func, at, v in hits if kind == 'code'}
    for r in rs:                                                         # a function that is dead: the only words of the exe that hold ITS address lie in readable rows (the one that used to register it no longer does)
        for dead in r['dead']:
            for q, kind, func, at, v in callers[dead]:
                if kind != 'code' or func not in rows: bad.append('%s: %08X is called nowhere according to retired_ranges.tsv, but %08X (%s) holds its address' % (r['name'], dead, at, kind))
    for r in rs:
        for u in r['users']:
            if u not in hit: bad.append('%s: retired_ranges.tsv names %08X as a user, and its code holds no address of the range' % (r['name'], u))
    return bad

# ---- builds
def tools():
    if os.name == 'nt':
        sys.path.insert(0, R + '/tools/build'); import toolchain
        env = dict(os.environ); env.update(toolchain.env()); return 'cl', toolchain.tool('cl.exe'), toolchain.tool('link.exe'), env
    gpp = shutil.which('g++')
    return ('g++', gpp, None, dict(os.environ)) if gpp else (None, None, None, None)
def build(tag, sources, defines=(), includes=(), high=False, support=()):
    """-> (exe path or None, text). includes first: a planted copy of a file"""
    kind, cc, link, env = tools()
    if not kind: return None, 'no compiler (cl or g++) here'
    d = '%s/%s' % (WORK, tag); shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    inc = list(includes) + [CLEAN, R + '/src/x64']; objs = []
    def compile_one(i):
        s = sources[i]
        o = '%s/%d.o%s' % (d, i, 'bj' if kind == 'cl' else '')
        if kind == 'cl': cmd = [cc, '/nologo', '/c', '/O1', '/Zi', '/Fd' + d + '/compiler.pdb', '/FS', '/EHs', '/std:c++20', '/bigobj', '/fp:precise', '/w', '/FI' + CLEAN + '/pre_x64.h', '/DBSP_LIFT_PLAIN_COUNTER=1', '/DDCALL_ENABLE=0', '/DX64_PORT=1', '/D_CRT_SECURE_NO_WARNINGS'] + ['/D' + x for x in defines] + ['/I' + i for i in inc] + ['/Fo' + o, s]
        else: cmd = [cc, '-std=c++20', '-O1', '-w', '-fpermissive', '-fno-pie', '-include', CLEAN + '/linux/native/compat_gcc.h', '-include', CLEAN + '/pre_x64.h'] + ['-D' + x for x in defines] + ['-I' + i for i in inc + [CLEAN + '/linux/native/inc']] + ['-c', '-o', o, s]
        if kind == 'cl' and tag == 'real':
            cmd += [('/Yc' if i == 0 else '/Yu') + CLEAN + '/pre_x64.h', '/Fp' + d + '/pre.pch']
        r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
        if r.returncode: return None, 'does not compile: ' + s + '\n' + (r.stdout + r.stderr)[-2500:]
        return o, ''
    # Make the forced header once before starting the remaining compilers.
    first, why = compile_one(0)
    if not first: return None, why
    objs.append(first)
    with ThreadPoolExecutor(max_workers=JOBS) as pool:
        for obj, why in pool.map(compile_one, range(1, len(sources))):
            if not obj: return None, why
            objs.append(obj)
    objs.extend(support)
    exe = d + '/t.exe'
    if kind == 'cl':
        place = ['/DYNAMICBASE', '/HIGHENTROPYVA'] if high else []
        cmd = [link, '/nologo', '/DEBUG', '/PDB:' + d + '/t.pdb', '/OUT:' + exe, '/INCREMENTAL:NO'] + place + objs
    else: cmd = [cc, '-no-pie', '-rdynamic', '-o', exe] + objs + ['-lpthread', '-ldl']
    r = subprocess.run(cmd, env=env, cwd=d, capture_output=True, text=True, errors='replace')
    if r.returncode: return None, 'does not link\n' + (r.stdout + r.stderr)[-2500:]
    return exe, ''
def run(exe, args=()):
    r = subprocess.run([exe] + list(args), capture_output=True, text=True, errors='replace', cwd=os.path.dirname(exe), timeout=120)
    return r.returncode, r.stdout + r.stderr

# ---- the stop mode, and each line's real code with its page closed
def selftest_mode():
    bad = []
    exe, why = build('mode', [TEST, CLEAN + '/own/shared/retired_watch.cpp'], high=True)
    if not exe:
        if why.startswith('no compiler'): print('retired_ranges: ' + why); return []
        return ['stop mode test: ' + why]
    for mode, want_code, want in (('clean', 0, ['neighbour ok', 'nothing stopped']), ('read', STOP, ['retired test::pool', ' read by ', 'oldTaker']), ('write', STOP, ['retired test::pool', ' written by ', 'oldWriter'])):
        code, out = run(exe, [mode])
        if code != want_code or not all(w in out for w in want) or (mode == 'clean' and 'retired ' in out): bad.append('stop mode %s: exit %s, wanted %s and %s: %s' % (mode, code, want_code, want, out.strip()[-400:]))
        else: print('retired_ranges: stop mode %-5s ok (exit %d%s)' % (mode, code, ', ' + [l for l in out.splitlines() if l.startswith('retired test')][0][:110] if code == STOP else ''))
    return bad
def strict_curves(tag, includes=(), test=CURVES):
    # Both faults live in the test translation unit. Link the same support objects.
    sources = [test]
    support = []
    if tag == 'real':
        sources = [CLEAN + '/own/effects/particle_text.cpp', CLEAN + '/own/effects/curve_pool.cpp', CLEAN + '/own/shared/retired_watch.cpp', test]
    else:
        support = [WORK + '/real/%d.obj' % i for i in range(3)]
    return build(tag, sources, defines=('RETIRED_STRICT',), includes=includes, high=True, support=support)
def plant_taker():
    """curves.cpp with newCurve taking from the old pool in the exe's fixed data again (what the code did before S4), and the test built on that copy"""
    s = open(CLEAN + '/own/effects/curves.cpp', encoding='utf-8').read()
    a = '    auto* curve = static_cast<Curve*>(pool().take());'
    if s.count(a) != 1: return None
    d = WORK + '/plant1_src'; shutil.rmtree(d, ignore_errors=True); os.makedirs(d)
    open(d + '/curves.cpp', 'w', encoding='utf-8', newline='\n').write(s.replace(a, '    auto* curve = static_cast<Curve*>(global<Pool128x16>(exe::var::effects::curvePool).take());'))
    t = open(CURVES, encoding='utf-8').read().replace('#include "../../own/effects/curves.cpp"', '#include "%s/curves.cpp"' % d).replace('"../../own/shared/retired_watch.h"', '"own/shared/retired_watch.h"')
    open(d + '/curve_guards_test.cpp', 'w', encoding='utf-8', newline='\n').write(t)    # the copy finds curves.h, ../scene/pools.h ... through -I own/effects
    return d + '/curve_guards_test.cpp'
def selftest_real(rs):
    bad = []
    if os.name != 'nt': print('retired_ranges: the real code of the owners is built with MSVC only; not here'); return bad
    exe, why = strict_curves('real')
    if not exe: return ['the pools test with closed pages: ' + why]
    code, out = run(exe)
    if code != 0 or 'curve_guards: all right' not in out: bad.append('curves with the pool\'s page closed: exit %s: %s' % (code, out.strip()[-500:]))
    else: print('retired_ranges: curves and weak slots with F8D000 and 109C000 closed (exit 0): %s' % out.strip().splitlines()[-1])
    for r in rs:
        if r['name'] == 'shared::weakHandlePool':
            d = WORK + '/weak_src/own/shared'
            os.makedirs(d, exist_ok=True)
            src = open(CLEAN + '/own/shared/weak_owner.cpp', encoding='utf-8').read()
            take = 'WeakHandleOwner::get().pool.take()'
            if src.count(take) != 1: return bad + ['update the weak taker plant']
            # Keep the frame in the trace even when the compiler can tail-call take().
            src = src.replace('Slot* takeWeakSlot() { return', '__declspec(noinline) Slot* takeWeakSlot() { Slot* volatile result =')
            src = src.replace(take + ');', 'global<GuestPool>(weakPoolShell()).take()); return result;')
            with open(d + '/weak_owner.cpp', 'w', encoding='utf-8') as f: f.write(src)
            exe, why = strict_curves('weak_plant', [WORK + '/weak_src'])
            if not exe: return bad + [why]
            code, out = run(exe)
            if code != STOP or 'retired ' + r['name'] not in out or not re.search(r['plant1'], out):
                bad.append('weak taker not caught: exit %d: %s' % (code, out[-500:]))
            else: print('retired_ranges: weak taker exit 86: ' + next(l for l in out.splitlines() if l.startswith('retired '))[:240])
            continue
        if r['name'] != 'effects::curvePool': continue
        test = plant_taker()
        if not test: bad.append('plant 1: curves.cpp moved on, update the plant'); continue
        exe, why = strict_curves('plant1', [CLEAN + '/own/effects'], test)
        if not exe: bad.append('plant 1 (a taker left on the old pool): ' + why); continue
        code, out = run(exe)
        if code != STOP or 'retired %s' % r['name'] not in out or not re.search(r['plant1'], out): bad.append('plant 1 not caught: exit %s, wanted %d and /%s/: %s' % (code, STOP, r['plant1'], out.strip()[-600:]))
        else: print('retired_ranges: plant 1 caught: ' + [l for l in out.splitlines() if l.startswith('retired ')][0][:260])
    return bad
def selftest_list(rs, evidence):
    bad = []
    for plant, want in (('dropped user', 'is not in retired_ranges.tsv'), ('foreign row', 'has no readable row of ours')):
        faults = check_list(rs, plant, evidence)
        if not any(want in f for f in faults): bad.append('plant of the list not caught: ' + plant)
        else: print('retired_ranges: plant "%s" caught' % plant)
    return bad

def main(a):
    if a not in ([], ['--selftest']): print(open(__file__, encoding='utf-8').read().split('import')[0]); return 2
    rs = ranges(); evidence = scan(rs) if EXE else None
    bad = check_list(rs, evidence=evidence)
    print('retired_ranges: %d ranges, %d faults' % (len(rs), len(bad)))
    for b in bad: print('  ' + b)
    if a == ['--selftest'] and not bad:
        bad += selftest_list(rs, evidence) + selftest_mode() + selftest_real(rs)
        for b in bad: print('  ' + b)
        if not bad: print('retired_ranges selftest: ok')
    return 1 if bad else 0
if __name__ == '__main__': sys.exit(main(sys.argv[1:]))
