"""call_targets.py - every address the linked program can call must have code (25.12.2026: the STOP "call of 00C2B50F: no C++ there" at the Apply button of the
options, and "call of 00BF5B81" at the end of the program after it).
rt.cpp x32::call() looks an address up in a table: an address nobody translated, or one whose translation was cut, stops the game at the moment somebody presses
the button. The link does not see it (the call carries a number), so this does, for both platforms (they link the same translation, out/k2gen, and the same rows):
  C1 translation  every CALLF / CALLD / TAILF / TAILD of a linked translated body names an address with code
                  the same for an address a body only hands on as a number (atexit(0xBF5B81): nothing calls that one directly)
  C2 own C++      every function of the game that our C++ names where it can call it (game::exe::fn::X or 0xADDRESS as an argument, or pushed) has code
  C3 pointers     a pointer in the exe's tables (.rdata, .data: class tables, throw tables, the math functions by the kind of their numbers) to the start of
                  a function nobody translated; one that was cut on purpose (K2 dead, guest off, retired network) is k2gen.py's proof and only counted
  C4 traps        a translated body with an instruction the translator does not know (x32::trap; the default arm of a jump table is none)
  C5 lost rows    a row of ours at an address the program has no entry for (neither the translation nor ours_table in runtime/rt.cpp): refused at the start
Code = a translated body that is still there, or a row of our C++ that is on (config/game/replace.ini, tools/checks/direct_targets.py).
A body whose own row is on never runs: its calls do not count. Known and accepted: tools/checks/call_targets.tsv (rule, address, reason); a line without its fault must go.
  python -B tools/checks/call_targets.py [--gen out/k2gen] [--exe out/bsp_guest.exe] [--selftest]     exit 1 = a fault"""
import argparse, collections, glob, os, re, struct, sys
R = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__)))).replace('\\', '/')
sys.path.insert(0, R + '/tools/checks'); sys.path.insert(0, R + '/src/x64/clean')
T0, T1 = 0x401000, 0xCE2137
LIBRARY = 0xBF5000                                                       # from here on the C library: its tables have single pointers
CUT = ('k2_dead_call', 'guest_off_call', 'retired_call(c, 0x')


def translation(gen):
    """bodies {va: {called address}}, cut {va}, traps {va: [addresses]}, landings {va}"""
    body, cut, traps, land, table, given = {}, set(), collections.defaultdict(list), set(), set(), collections.defaultdict(set)
    for f in sorted(glob.glob(gen + '/g_*.cpp')):
        cur = None
        for l in open(f, encoding='latin1'):
            m = re.match(r'(?:static )?void [fb]_([0-9A-F]{8})\(Cpu& c(?:, u32 resume_)?\) \{', l)
            if m:
                cur = int(m[1], 16)
                if 'k2_dead_call(' in l or 'guest_off_call(' in l or ' trap(c, ' in l: cut.add(cur); continue
                body.setdefault(cur, set())
            for m in re.finditer(r'\{0x([0-9A-F]{8})u, f_', l): table.add(int(m[1], 16))
            m = re.match(r'\{0x([0-9A-F]{8})u, 0x[0-9A-F]{8}u, \d', l)
            if m: land.add(int(m[1], 16))
            if cur is None: continue
            for m in re.finditer(r'\b(?:CALLF|TAILF)\(0x\w+, s_\w+, 0x(\w{8})u|\b(?:CALLD|TAILD)\(0x\w+, 0x(\w{8})u', l): body[cur].add(int(m[1] or m[2], 16)) if cur in body else None
            if 'switch' not in l and 'default:' not in l:
                for m in re.finditer(r'\btrap\(c, 0x(\w{8})u\)', l): traps[cur].append(int(m[1], 16))
            m = re.search(r'= (?:\(u32\)\()?0x([0-9a-f]{6,8})u\)?;', l)              # a number stored, pushed or put in a register
            if m and T0 <= int(m[1], 16) < T1 and cur in body: given[cur].add(int(m[1], 16))
    return {v: t for v, t in body.items() if v not in cut}, cut, traps, land, table, given


def own_calls(dead):
    """{address: 'file:line' of the first place} of our C++ that can call it. Not from a function that itself stands for one that K2 proved dead"""
    import direct_targets, exe_rows
    A = {n: v for n, v in exe_rows.names(R + '/src/x64/clean').items() if n.startswith('fn::')}
    out = {}
    word = re.compile(r'(EXE_ROW\(\s*)?\b(?:(?:::)?game::exe::|(?:::)?exe::)?(fn::(?:\w+::)*\w+)\b(\s*\+)?')
    args = re.compile(r'\b(?:enter|leaveTo|leaveToFrame|call\w*(?:<[^;()]*?>)?|library(?:<[^;()]*?>)?|gcall)\(\s*(?:c\s*,\s*)?(?:esp[^,]*,\s*|entry[^,]*,\s*)?(?:s32\(|u32\()?0x([0-9A-Fa-f]{6,8})u?\b(?!\s*\+)|\bpush\(c, 0x([0-9A-Fa-f]{6,8})u\)|\bword\w* = 0x([0-9A-Fa-f]{6,8})u;')
    into = re.compile(r'^(?:static )?void enter_([0-9A-Fa-f]{6,8})\(Cpu& c\)')
    for top in ('clean/own', 'clean/changes', 'boot', 'patches', 'imports'):
        for dp, _, fs in os.walk(R + '/src/x64/' + top):
            for n in fs:
                if not n.endswith(('.cpp', '.h', '.inc', '.inl')) or n == 'addresses.h' or n.startswith('k3_direct'): continue
                p = os.path.join(dp, n).replace('\\', '/'); t = open(p, encoding='utf-8', errors='replace').read()
                t = re.sub(r'//[^\n]*', '', re.sub(r'/\*.*?\*/', lambda m: '\n' * m[0].count('\n'), t, flags=re.S))
                off = False
                for k, l in enumerate(t.split('\n'), 1):
                    m = into.match(l)
                    if m: off = int(m[1], 16) in dead
                    elif l.startswith('}'): off = False
                    if off: continue
                    for m in word.finditer(l):
                        if m[1] or m[3] or m[2] not in A: continue
                        out.setdefault(A[m[2]], '%s:%d' % (p[len(R) + 1:], k))
                    for m in args.finditer(l):
                        v = int(m[1] or m[2] or m[3], 16)
                        if T0 <= v < T1: out.setdefault(v, '%s:%d' % (p[len(R) + 1:], k))
    return out


def rows_on():
    """{va: [module/name (file)]} of our rows that are on; hooked addresses count too (patches/HOOKS.tsv: C++ that stands in for the exe's code)"""
    import direct_targets, guest_off
    rows, before, done, hooks, modules, dead, k1 = guest_off.load()
    on = direct_targets.rule_of_start(); asks = sorted({(va, m, before.get(va, '')) for va in rows for m, n, f in rows[va]}); state = on(asks)
    return {va: ['%s/%s (%s)' % r for r in sorted(rows[va]) if state.get((va, r[0], before.get(va, '')))] for va in rows}, set(hooks)


def entries_of_ours():
    """addresses of ours_table in runtime/rt.cpp: functions only our C++ has"""
    t = open(R + '/src/x64/runtime/rt.cpp', encoding='utf-8', errors='replace').read(); m = re.search(r'ours_table\[\] = \{(.*?)\};', t, re.S)
    return {int(x, 16) for x in re.findall(r'\{0x([0-9A-Fa-f]+), only_ours', m[1])} if m else set()


def exe_pointers(path):
    d = open(path, 'rb').read(); p = struct.unpack_from('<I', d, 60)[0]; n = struct.unpack_from('<H', d, p + 6)[0]; o = p + 24 + struct.unpack_from('<H', d, p + 20)[0]; S = []
    for i in range(n):
        name, vs, va, rs, ra = struct.unpack_from('<8sIIII', d, o + 40 * i); S.append((name.rstrip(b'\0').decode(), 0x400000 + va, rs, ra))
    def at(v):
        for _, va, rs, ra in S:
            if va <= v < va + rs: return ra + v - va
    out = {}
    for name, va, rs, ra in S:
        if name not in ('.rdata', '.data'): continue
        for k in range(0, rs - 3, 4):
            v = struct.unpack_from('<I', d, ra + k)[0]
            if T0 <= v < T1: out.setdefault(v, []).append(va + k)
    return d, at, out


def known(path):
    out = {}
    for l in open(path, encoding='utf-8') if os.path.exists(path) else []:
        f = l.rstrip('\n').split('\t')
        if len(f) >= 3 and not l.startswith('#'): out[f[0], int(f[1], 16)] = f[2]
    return out


def check(T, own, on, hooks, exe, accepted, ours):
    """[fault], counts"""
    body, cut, traps, land, table, given = T; bad, n = [], collections.Counter(); active = {v for v, r in on.items() if r and (v in table or v in cut or v in body or v in ours)}
    code = set(body) | active | land | hooks; known_here = code | cut | table; d, at, ptr = exe
    why = lambda v: 'its translation was cut (out/k2gen: K2 dead, guest off or retired) and no row of ours is on' if v in cut or v in table else 'never translated'
    used = set()
    def fault(rule, va, text):
        if (rule, va) in accepted: used.add((rule, va)); n[rule + ' accepted'] += 1; return
        n[rule] += 1; bad.append('%s %08X %s' % (rule, va, text))
    def ends(v):                                                    # does a function end right before v (int3, nop, ret, ret n, jmp)? And v itself is no filler
        o = at(v); return o is not None and d[o] not in (0xCC, 0x90, 0) and (d[o - 1] in (0xCC, 0xC3) or d[o - 3] == 0xC2 and d[o - 1] == 0 or d[o - 5] == 0xE9 or v % 16 == 0 and d[o - 1] == 0x90)
    seen, handed = {}, {}
    for v in sorted(body):
        if v in active: continue                                   # our row runs, not this body
        n['bodies'] += 1
        for t in sorted(body[v]):
            n['calls'] += 1
            if t not in code: seen.setdefault(t, []).append(v)
        for t in given.get(v, ()):
            if t not in code and ends(t): handed.setdefault(t, []).append(v)
        if traps.get(v): fault('C4', v, 'the body stops at an instruction the translator does not know: ' + ' '.join('%08X' % x for x in traps[v][:6]))
    for t, by in sorted(seen.items()): fault('C1', t, 'called by %s: %s' % (' '.join('%08X' % x for x in by[:4]), why(t)))
    for t, by in sorted(handed.items()):
        if t not in seen: fault('C1', t, 'handed on as a number by %s: %s' % (' '.join('%08X' % x for x in by[:4]), why(t)))
    for t, where in sorted(own.items()):
        n['named in our C++'] += 1
        if t not in code and t not in seen and (t in known_here or ends(t)): fault('C2', t, 'called by %s: %s' % (where, why(t)))
    word = lambda a: struct.unpack_from('<I', d, at(a))[0] if at(a) is not None and at(a) + 4 <= len(d) else 0
    for v, places in sorted(ptr.items()):
        if v in code: continue
        if v in known_here: n['C3 cut on purpose'] += 1; continue
        if ends(v) and (v >= LIBRARY or any(word(a + 4 * k) in known_here for a in places for k in (-1, 1))): fault('C3', v, 'pointer at %08X: never translated' % places[0])
    for v, r in sorted(on.items()):
        if r and v not in table and v not in cut and v not in body and v not in ours and v not in land and v not in hooks: fault('C5', v, 'our row %s: no entry in the program, the start refuses it' % r[0])
    for r, v in sorted(set(accepted) - used): bad.append('%s %08X stands in call_targets.tsv and has no fault any more: take the line out' % (r, v))
    return bad, n


def main():
    a = argparse.ArgumentParser(); a.add_argument('--gen', default=R + '/out/k2gen'); a.add_argument('--exe', default=R + '/out/bsp_guest.exe'); a.add_argument('--selftest', action='store_true'); o = a.parse_args()
    if not os.path.exists(o.gen + '/g_table.cpp'): print('CALL_TARGETS SKIP: no translation in ' + o.gen + ' (the core step makes it)'); return 0
    T = translation(o.gen); dead = {int(l.split()[0], 16) for l in open(R + '/src/x64/k2/dead.txt') if re.match(r'[0-9A-F]{8} ', l)}
    own = own_calls(dead); on, hooks = rows_on(); exe = exe_pointers(o.exe); acc = known(R + '/tools/checks/call_targets.tsv'); ours = entries_of_ours()
    bad, n = check(T, own, on, hooks, exe, acc, ours)
    for b in bad: print('  ' + b)
    print('CALL_TARGETS %s: %d faults; %s' % ('FAIL' if bad else 'PASS', len(bad), ', '.join('%s %d' % x for x in sorted(n.items()))))
    if not o.selftest: return 1 if bad else 0
    miss = []; body, cut, traps, land, table, given = T; active = {v for v, r in on.items() if r}; no = lambda va: {v: r for v, r in on.items() if v != va}
    def plant(what, want, **k):
        x = dict(T=T, own=own, on=on, hooks=hooks, exe=exe, accepted=acc, ours=ours); x.update(k); new = [b for b in check(**x)[0] if b not in bad]
        hit = [b for b in new if b.startswith(want)]; print('  plant %s: %s' % (what, 'caught: ' + hit[0][:130] if hit else 'NOT CAUGHT')); hit or miss.append(what)
    plant('our row of _wsopen_helper off (L20.13)', 'C1 00C2B50F', on=no(0xC2BD1F))
    plant('our row of _Fac_tidy off (L20.13d)', 'C1 00BF5B81', on=no(0xBF5B81))
    plant('our row of _Locimp\'s destructor off (a class table)', 'C3 00BF5CA6', on=no(0xBF5CA6))
    plant('the entry of _Fac_tidy lost in rt.cpp', 'C5 00BF5B81', ours=ours - {0xBF5B81})
    v = next(v for v in sorted(body) if v not in active and body[v] - active - land - hooks and all(t in body for t in body[v])); t = sorted(body[v] - active - land - hooks)[0]
    plant('a body lost that %08X calls' % v, 'C1 %08X' % t, T=({x: y for x, y in body.items() if x != t}, cut, traps, land, table, given))
    t = next(t for t in sorted(own) if t in body and t not in active and t not in hooks and t not in land and not any(t in y for y in body.values()))
    plant('a body cut that only our C++ calls', 'C2 %08X' % t, T=({x: y for x, y in body.items() if x != t}, cut | {t}, traps, land, table, given))
    v = next(v for v in sorted(body) if v not in active); plant('an unknown instruction', 'C4 %08X' % v, T=(body, cut, {**traps, v: [v + 3]}, land, table, given))
    print('CALL_TARGETS SELFTEST %s' % ('FAIL: ' + ', '.join(miss) if miss else 'PASS')); return 1 if bad or miss else 0


if __name__ == '__main__': sys.exit(main())
