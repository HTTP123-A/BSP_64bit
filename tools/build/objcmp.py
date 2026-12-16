# objcmp.py - compare COFF objects (.obj, also /bigobj) section by section, with relocations, after normalising what may differ between machines and runs:
#   the header time stamp (/Brepro: a hash of the object), and the anonymous-namespace hash ?A0x<8 hex> in symbol names (machine-dependent in MSVC 14.44,
#   and the precompiled header symbol in .drectve; .chks64 (section checksums) is not compared. 17/12 proof: same cl, same paths, same text -> other ?A0x on another PC). Everything else (code, data, relocations, symbol values/sections/types) must be equal.
#   python -B tools/build/objcmp.py A.obj B.obj            exit 0 = equal after normalising, 1 = differ (first differences printed)
#   python -B tools/build/objcmp.py --dirs DIR_A DIR_B     every *.obj present in both; exit 1 if any differs or DIR_B misses one (fail closed)
import os, re, struct, sys
ANON = re.compile(rb'\?A0x[0-9a-f]{8}|(?<=_PchSym_@00@)\w+')     # + the precompiled header's symbol (named after the .pch file)
def parse(b):
    """(sections [(name, flags, data, relocs)], symbols [(name, value, section, type, class)]) of a COFF object, normal or bigobj"""
    if b[:4] == b'\0\0\xff\xff' and struct.unpack_from('<H', b, 4)[0] >= 2:               # ANON_OBJECT_HEADER_BIGOBJ
        nsec, symp, nsym = struct.unpack_from('<III', b, 44); sh = 56; symsize = 20; big = True
    else:
        nsec, symp, nsym = struct.unpack_from('<H', b, 2)[0], *struct.unpack_from('<II', b, 8); sh = 20 + struct.unpack_from('<H', b, 16)[0]; symsize = 18; big = False
    strtab = symp + nsym * symsize
    def name(raw):
        if raw[:4] == b'\0\0\0\0': o = struct.unpack_from('<I', raw, 4)[0]; return b[strtab + o:b.index(b'\0', strtab + o)]
        return raw.rstrip(b'\0')
    syms = []; i = 0
    while i < nsym:
        e = symp + i * symsize; raw = b[e:e + 8]
        if big: val, sec, typ, cls, aux = struct.unpack_from('<IiHBB', b, e + 8)
        else: val, sec, typ, cls, aux = struct.unpack_from('<IhHBB', b, e + 8)
        syms.append((ANON.sub(b'?A0x', name(raw)), val, sec, typ, cls, b[e + symsize:e + symsize * (1 + aux)])); i += 1 + aux
    secs = []
    for k in range(nsec):
        h = sh + 40 * k; nm, vs, va, rs, rp, lp, nr, nl, fl = struct.unpack_from('<8sIIIIIHHI', b, h)
        if nm[:1] == b'/': nm = b[strtab + int(nm[1:].rstrip(b'\0')):].split(b'\0')[0]
        data = b[rp:rp + rs] if rp else b''
        relocs = [struct.unpack_from('<IIH', b, lp + 10 * j) for j in range(nr)]
        secs.append((nm.rstrip(b'\0'), fl, ANON.sub(b'?A0x', data), relocs))            # .debug$S / .drectve may carry the name too
    return secs, syms
def compare(pa, pb):
    a, b = open(pa, 'rb').read(), open(pb, 'rb').read()
    if a == b: return []
    (sa, ya), (sb, yb) = parse(a), parse(b); out = []
    if len(sa) != len(sb): return ['section count %d vs %d' % (len(sa), len(sb))]
    for k, (x, y) in enumerate(zip(sa, sb)):
        if x[2] != y[2] and x[0] == b'.debug$S' and len(x[2]) == len(y[2]):           # S_OBJNAME signature / compiler record: allowed only there,
            d = [i for i in range(len(x[2])) if x[2][i] != y[2][i]]                    # only inside the first 64-byte S_OBJNAME/S_COMPILE3 area
            if all(i < 0x60 for i in d): continue
        if x[0] == b'.chks64': continue                                              # checksums of the sections compared here
        if x != y: out.append('section %d %s differs (%s)' % (k + 1, x[0].decode('latin1'), 'relocs' if x[3] != y[3] else 'data' if x[2] != y[2] else 'header'))
    if ya != yb: out.append('symbols differ (%d vs %d), first: %r' % (len(ya), len(yb), next(((p, q) for p, q in zip(ya, yb) if p != q), None)))
    return out
if __name__ == '__main__':
    a = sys.argv[1:]
    if a[0] == '--dirs':
        A, B = a[1], a[2]; names = sorted(f for f in os.listdir(A) if f.endswith('.obj')); bad = 0
        for f in names:
            if not os.path.exists(B + '/' + f): print('MISSING', f); bad += 1; continue
            d = compare(A + '/' + f, B + '/' + f)
            if d: bad += 1; print('DIFFER', f, '; '.join(d)[:300])
        print('objcmp: %d objects, %d differ or missing' % (len(names), bad)); sys.exit(1 if bad or not names else 0)
    d = compare(a[0], a[1]); print('\n'.join(d) or 'equal after normalising'); sys.exit(1 if d else 0)
