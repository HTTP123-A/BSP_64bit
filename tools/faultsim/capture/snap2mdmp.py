"""snap2mdmp.py SNAP.bin OUT.dmp : an atomic world snapshot (SNP1) as a minimal minidump (one MemoryListStream), for the judge's existing
`--dump FILE.dmp` (rt.cpp load_dump): every guest page of the snapshot is loaded at its real address (tracked = restored after each case), except
where the judge keeps its own memory (TEB/STACK/HEAP/ARENA, its program) and the image code. Real-state replay (16.12 night, agent 5): CAP1 records
from snap2cap.py give `this`/arguments as guarded copies; every pointer they hold that was not copied now reaches the real object, and every global
is the real one (no made-up world under the state)."""
import struct, sys, os
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from snapread import Snap

def main(src, dst):
    S = Snap(src); R = [r for r in S.R if not (0x400000 <= r[0] < 0xE08000)]          # image code: the judge has the same file
    hdr = 32; dirsz = 12; ml = 4 + 16 * len(R); data0 = hdr + dirsz + ml
    with open(dst, 'wb') as o:
        o.write(struct.pack('<4sIIIIIQ', b'MDMP', 0xA793, 1, hdr, 0, 0, 0))
        o.write(struct.pack('<III', 5, ml, hdr + dirsz))
        o.write(struct.pack('<I', len(R))); off = data0
        for b, n, p, fo in R: o.write(struct.pack('<QII', b, n, off)); off += n
        if off >= 1 << 32: raise SystemExit('too big for 32-bit offsets')
        for b, n, p, fo in R:
            S.f.seek(fo); left = n
            while left: k = min(left, 1 << 24); o.write(S.f.read(k)); left -= k
    print('%d regions, %d MB -> %s' % (len(R), (off - data0) >> 20, dst))

if __name__ == '__main__': main(sys.argv[1], sys.argv[2])
