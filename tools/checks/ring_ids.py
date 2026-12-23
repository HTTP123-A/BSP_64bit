# ring_ids.py - check: every record op (OP_*) and every renderer capability bit (kHostCap*) on the ring between the game and the renderer is unique.
# Bug class (B20.8 integrator, 22.12): feature lanes pick their op / bit by hand from a comment listing "the taken ones"; two lanes took the same.
#   vsea OP_SEA_SCENE 0x1B3 = OP_HOST_STATE (traces), vsea kHostCapSeaScene 256 = vflak kHostCapSplashFoam 256.
#   C1 no two different OP_* names share a value (the Op enum of r4_ipc.h counted from 0, plus every constexpr OP_* in src/shared and src/x64)
#   C2 no two different kHostCap* names share a value; every kHostCap* is one bit (kHostCapsIndex is an index, not a bit: skipped)
#   The same name defined twice with the same value (src/shared and its src/x64 copy) is one entry.
#   python -B tools/checks/ring_ids.py [--selftest]      --selftest: the real tree passes, then plants (a duplicate op, a duplicate bit,
#                                                         a two-bit capability) must fail
import os, re, sys, glob, collections
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
DIRS = ('src/shared', 'src/x64')
RESERVED = {0x20}   # kHostCapParticles draft 1 (particle_packet.h): not reused


def sources():
    out = {}
    for d in DIRS:
        for ext in ('h', 'inl', 'cpp', 'hlsli'):
            for f in glob.glob(os.path.join(R, d, '**', '*.' + ext), recursive=True):
                p = f.replace('\\', '/')
                if '/obj/' in p or '/out/' in p: continue
                try: s = open(f, encoding='utf-8', errors='replace').read()
                except OSError: continue
                if 'OP_' in s or 'kHostCap' in s: out[os.path.relpath(f, R).replace('\\', '/')] = s
    return out


def enum_ops(s):
    """values of the members of 'enum Op : uint16_t { ... }' (implicit numbering)"""
    m = re.search(r'enum\s+Op\s*:\s*uint16_t\s*\{(.*?)\}', s, re.S)
    if not m: return {}
    vals, n = {}, 0
    for line in m.group(1).split('\n'):
        line = line.split('//')[0]
        for part in line.split(','):
            mm = re.match(r'\s*(OP_\w+)\s*(?:=\s*(0x[0-9A-Fa-f]+|\d+))?\s*$', part)
            if not mm: continue
            if mm.group(2): n = int(mm.group(2), 0)
            vals[mm.group(1)] = n; n += 1
    vals.pop('OP_COUNT', None)
    return vals


def collect(src):
    ops, caps = collections.defaultdict(set), collections.defaultdict(set)
    where = {}
    for f, s in src.items():
        for name, v in enum_ops(s).items(): ops[v].add(name); where.setdefault(name, f)
        for m in re.finditer(r'constexpr\s+(?:uint16_t|uint32_t|int|unsigned)\s+(OP_\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)', s):
            ops[int(m.group(2), 0)].add(m.group(1)); where.setdefault(m.group(1), f)
        for m in re.finditer(r'constexpr\s+(?:uint32_t|uint64_t|int|unsigned)\s+(kHostCap\w+)\s*=\s*(0x[0-9A-Fa-f]+|\d+)', s):
            if m.group(1) == 'kHostCapsIndex': continue
            caps[int(m.group(2), 0)].add(m.group(1)); where.setdefault(m.group(1), f)
    return ops, caps, where


def check(src):
    ops, caps, where = collect(src)
    bad = []
    for v, names in sorted(ops.items()):
        if len(names) > 1: bad.append('C1 op 0x%X taken by %s' % (v, ', '.join('%s (%s)' % (n, where[n]) for n in sorted(names))))
    for v, names in sorted(caps.items()):
        if len(names) > 1: bad.append('C2 capability bit 0x%X taken by %s' % (v, ', '.join('%s (%s)' % (n, where[n]) for n in sorted(names))))
        if v == 0 or v & (v - 1): bad.append('C2 capability %s = 0x%X is not one bit' % (', '.join(sorted(names)), v))
    return bad, len(ops), len(caps), ops, caps


def main():
    src = sources()
    bad, nops, ncaps, ops, caps = check(src)
    for b in bad: print('ring_ids: FAIL ' + b)
    if bad: return 1
    print('ring_ids: %d ops, %d capability bits, all unique (free bits: %s)' % (nops, ncaps, ', '.join(hex(1 << i) for i in range(20) if (1 << i) not in caps and (1 << i) not in RESERVED)[:120]))
    if '--selftest' not in sys.argv: return 0
    f = next(f for f, s in src.items() if 'OP_SEA_SCENE' in s and 'constexpr' in s)
    plants = [
        ('duplicate op', {f + '#p': 'constexpr uint16_t OP_PLANT_DUP = 0x%X;' % max(v for v in ops if v >= 0x100)}),
        ('duplicate capability bit', {f + '#p': 'constexpr uint32_t kHostCapPlantDup = %d;' % min(caps)}),
        ('two-bit capability', {f + '#p': 'constexpr uint32_t kHostCapPlantTwo = 0x%X;' % (1 << 30 | 1 << 29)}),
    ]
    missed = 0
    for name, extra in plants:
        b = check({**src, **extra})[0]
        print('ring_ids: plant %-26s -> %s' % (name, 'caught' if b else 'MISSED'))
        missed += not b
    if missed: return 1
    print('ring_ids: %d plants caught' % len(plants))
    return 0


if __name__ == '__main__':
    sys.exit(main())
