# 2026-12-03: disassemble BattlestationsPacific.exe from the file (no dump needed). Usage: bsp_dis.py <hexVA> <count> [hexVA count ...]
import sys, struct, capstone
EXE = r'C:\Program Files (x86)\Steam\steamapps\common\Battlestations Pacific\BattlestationsPacific.exe'
b = open(EXE, 'rb').read(); pe = struct.unpack_from('<I', b, 0x3c)[0]; ns = struct.unpack_from('<H', b, pe + 6)[0]; opt = struct.unpack_from('<H', b, pe + 20)[0]
base = struct.unpack_from('<I', b, pe + 52)[0]; secs = []
for i in range(ns):
    o = pe + 24 + opt + 40 * i; vs, va, rs, ra = struct.unpack_from('<IIII', b, o + 8); secs.append((va, max(vs, rs), ra))
def off(v):
    r = v - base
    for va, sz, ra in secs:
        if va <= r < va + sz: return ra + r - va
    raise Exception('bad va %x' % v)
def string_at(v):
    try:
        o = off(v); e = b.index(b'\0', o)
        s = b[o:e]
        if 2 <= len(s) < 80 and all(32 <= c < 127 for c in s): return s.decode()
    except Exception: pass
    return None
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
a = sys.argv[1:]
for k in range(0, len(a), 2):
    v = int(a[k], 16); n = int(a[k + 1]); o = off(v)
    for ins in md.disasm(b[o:o + n * 15], v):
        n -= 1
        if n < 0: break
        cm = ''
        for t in ins.op_str.replace('[', ' ').replace(']', ' ').replace(',', ' ').split():
            if t.startswith('0x') and len(t) >= 8:
                s = string_at(int(t, 16))
                if s: cm = '  ; "%s"' % s
        print('%08x  %-6s %s%s' % (ins.address, ins.mnemonic, ins.op_str, cm))
    print('----')
