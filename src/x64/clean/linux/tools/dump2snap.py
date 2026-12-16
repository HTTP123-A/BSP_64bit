"""dump2snap.py DUMP.dmp OUT.snp [list] : a full-memory minidump of the 32-bit game (WER LocalDumps, D:\\BSP_wer_dumps) -> a world snapshot in the
SNP1 format of capture_calls.cpp (snapshot=1; reader tools/faultsim/capture/snapread.py), so the Linux host (linux/snapshot.cpp) loads both alike.
Kept as the capture keeps it: committed, writable, not guarded pages below 0xE0000000, without the image's code (0x400000..0xE08000)."""
import struct, sys
def streams(b):
    n, d = struct.unpack_from('<II', b, 8)
    return {struct.unpack_from('<I', b, d + 12 * i)[0]: struct.unpack_from('<II', b, d + 12 * i + 4) for i in range(n)}
def main():
    b = open(sys.argv[1], 'rb').read()
    if b[:4] != b'MDMP': sys.exit('no minidump')
    s = streams(b)
    if 9 not in s or 16 not in s: sys.exit('needs Memory64List (9) and MemoryInfoList (16): a full-memory dump')
    _, at = s[16]; hs, es, ne = struct.unpack_from('<IIQ', b, at)
    prot = {}
    for i in range(ne):
        base, _, _, _, size, state, protect, typ = struct.unpack_from('<QQIIQIII', b, at + hs + es * i)
        prot[base & 0xFFFFFFFF] = (size, state, protect)      # a 32-bit process: addresses above 2 GB come sign-extended
    _, at = s[9]; nr, rva = struct.unpack_from('<QQ', b, at)
    ranges = []; off = rva
    for i in range(nr):
        a, n = struct.unpack_from('<QQ', b, at + 16 + 16 * i); ranges.append((a & 0xFFFFFFFF, n, off)); off += n
    W = 0x04 | 0x08 | 0x40 | 0x80
    info = sorted(prot.items())
    def protect_of(a):
        lo, hi = 0, len(info) - 1
        while lo <= hi:
            m = (lo + hi) // 2; base, (size, state, p) = info[m]
            if a < base: hi = m - 1
            elif a >= base + size: lo = m + 1
            else: return p
        return 0
    keep = []
    for a, n, o in ranges:
        p = protect_of(a)
        if a >= 0xE0000000 or not (p & 0xFF & W) or (p & 0x100) or (0x400000 <= a < 0xE08000): continue
        keep.append((a, n, o, p))
    if len(sys.argv) > 3:
        for a, n, o, p in keep: print('%08X\t%8X\t%X' % (a, n, p))
    total = sum(k[1] for k in keep)
    with open(sys.argv[2], 'wb') as f:
        f.write(struct.pack('<IIfI', 0x31504E53, 1, -1.0, 0))
        for a, n, o, p in keep: f.write(struct.pack('<IIII', 0x31474552, a, n, p)); f.write(b[o:o + n])
        f.write(struct.pack('<IIQ', 0x31444E45, len(keep), total))
    print('%d regions, %d MB -> %s' % (len(keep), total >> 20, sys.argv[2]))
main()
