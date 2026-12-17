# k3ptr.py OUTDIR : K3_BYPASS offline (17/12 lane B, after B10.66 flew 4 K3_BYPASS that k3audit's module check passed).
# The register test (regtest.exe, linked /FIXED from the build's own objects) writes OUTDIR/reg/out_fn.txt: va, the Fn the dispatcher holds after
# replace_install, row name. This reads the value of every k3a_<VA> (the pointer the direct C++ -> C++ calls use) straight out of regtest.exe
# (address from regtest.map) and lists every target whose pointer is not the dispatcher's Fn. Prints the list; exit 1 if any (OUTDIR/k3ptr_bad.txt).
import os, re, struct, sys
O = sys.argv[1].replace('\\', '/'); R = O + '/reg' if os.path.exists(O + '/reg/out_fn.txt') else O
exe = open(O + '/regtest.exe', 'rb').read()
pe = struct.unpack_from('<I', exe, 0x3C)[0]; nsec = struct.unpack_from('<H', exe, pe + 6)[0]; opt = struct.unpack_from('<H', exe, pe + 20)[0]
base = struct.unpack_from('<Q', exe, pe + 24 + 24)[0]; secs = []
for i in range(nsec):
    o = pe + 24 + opt + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', exe, o + 8); secs.append((va, max(vs, rs), rp, rs))
def read_ptr(v):
    rva = v - base
    for va, size, rp, rs in secs:
        if va <= rva < va + size: return struct.unpack_from('<Q', exe, rp + rva - va)[0] if rva - va + 8 <= rs else 0
    return None
k3a = {m[1]: int(m[2], 16) for m in re.finditer(r'\s\d{4}:[0-9a-f]+\s+k3a_([0-9A-F]{8})\s+([0-9a-f]{16})', open(O + '/regtest.map').read())}
fn = {}
for l in open(R + '/out_fn.txt'):
    p = l.rstrip('\n').split('\t')
    if len(p) >= 2: fn[p[0]] = (int(p[1], 16), p[2] if len(p) > 2 else '')
bad, same, nullp, norow = [], 0, 0, 0
for a, v in sorted(k3a.items()):
    p = read_ptr(v)
    if not p: nullp += 1; continue                 # stand-in (regtest_rtk3.cpp: runtime units) or relocated data: not judged here
    if a not in fn: norow += 1; continue           # no row at that address in the register test (hook/wrap/runtime REPLACE: owners.py judges those)
    if p == fn[a][0] or p - base == fn[a][0]: same += 1
    else: bad.append('%s direct %X, dispatcher %X (%s)' % (a, p, fn[a][0], fn[a][1]))
open(O + '/k3ptr_bad.txt', 'w').write(''.join(b + '\n' for b in bad))
print('k3ptr: %d K3 pointers, %d equal the dispatcher, %d differ, %d stand-ins, %d without a row' % (len(k3a), same, len(bad), nullp, norow))
for b in bad[:30]: print('  K3_BYPASS ' + b)
sys.exit(1 if bad else 0)
