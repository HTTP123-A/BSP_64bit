"""snapread.py SNAP.bin [list | word ADDR | read ADDR LEN | ptr ADDR OFF [OFF..] | extract DIR] : the world snapshot of capture_calls.cpp (snapshot=1).
Format SNP1: u32 'SNP1', u32 version (1), float mission clock (s), u32 pid; regions u32 'REG1', u32 base, u32 length, u32 protect, bytes; end u32 'END1', u32 regions, u64 bytes.
  list             the regions (base, length, protect) and the mission clock
  word ADDR        the u32 at a guest address (globals: Game 0xE188A8, 0xF8BBF8, 0xE198C4, 0xF8753C)
  ptr ADDR O1 O2   follows pointers: [[ADDR]+O1]+O2 ... (e.g. ptr 4BEC00 4 1CB0 = the profile / difficulty word of the Linux host)
  extract DIR      one raw file per region, DIR/<base hex>.bin, and DIR/regions.tsv (base, length, protect): what a C/C++ loader maps back at its address
As a module: Snap(path).read(addr, n) / .u32(addr) for the replay and the Linux host tools."""
import struct, sys, os, bisect
class Snap:
    def __init__(s, path):
        s.f = open(path, 'rb'); h = s.f.read(16); m, v, s.clock, s.pid = struct.unpack('<IIfI', h)
        if m != 0x31504E53: raise ValueError('not a SNP1 snapshot')
        s.R = []                                                     # (base, length, protect, file offset)
        while True:
            t = s.f.read(4)
            if len(t) < 4: break
            k = struct.unpack('<I', t)[0]
            if k == 0x31474552: b, n, p = struct.unpack('<III', s.f.read(12)); s.R.append((b, n, p, s.f.tell())); s.f.seek(n, 1)
            elif k == 0x31444E45: s.regions, s.bytes = struct.unpack('<IQ', s.f.read(12)); break
            else: raise ValueError('bad record at %d' % (s.f.tell() - 4))
        s.R.sort(); s.bases = [r[0] for r in s.R]
    def read(s, a, n):
        out = b''
        while n > 0:
            i = bisect.bisect_right(s.bases, a) - 1
            if i < 0 or a >= s.R[i][0] + s.R[i][1]: raise KeyError('%08X not in the snapshot' % a)
            b, ln, _, off = s.R[i]; k = min(n, b + ln - a); s.f.seek(off + a - b); out += s.f.read(k); a += k; n -= k
        return out
    def u32(s, a): return struct.unpack('<I', s.read(a, 4))[0]
if __name__ == '__main__':
    S = Snap(sys.argv[1]); cmd = sys.argv[2] if len(sys.argv) > 2 else 'list'; a = sys.argv[3:]
    if cmd == 'list':
        print('mission clock %.1f s, pid %d, %d regions, %d MB' % (S.clock, S.pid, len(S.R), sum(r[1] for r in S.R) >> 20))
        for b, n, p, _ in S.R: print('%08X\t%8X\t%X' % (b, n, p))
    elif cmd == 'word': print('%08X' % S.u32(int(a[0], 16)))
    elif cmd == 'read': print(S.read(int(a[0], 16), int(a[1], 16)).hex())
    elif cmd == 'ptr':
        v = S.u32(int(a[0], 16)); print('[%s] = %08X' % (a[0], v))
        for o in a[1:]: v2 = S.u32(v + int(o, 16)); print('[%08X+%s] = %08X' % (v, o, v2)); v = v2
    elif cmd == 'extract':
        os.makedirs(a[0], exist_ok=True)
        with open(os.path.join(a[0], 'regions.tsv'), 'w') as t:
            for b, n, p, off in S.R: S.f.seek(off); open(os.path.join(a[0], '%08X.bin' % b), 'wb').write(S.f.read(n)); t.write('%08X\t%X\t%X\n' % (b, n, p))
        print('%d regions -> %s' % (len(S.R), a[0]))
