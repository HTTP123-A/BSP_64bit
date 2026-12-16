# exe_rets.py EXE VA...: the "ret N" of each function of the 32-bit exe (capstone, following jumps); pop_check.py uses it
import sys, struct, capstone
d = open(sys.argv[1], 'rb').read()
pe = struct.unpack_from('<I', d, 0x3C)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; opt = struct.unpack_from('<H', d, pe + 20)[0]
base = struct.unpack_from('<I', d, pe + 24 + 28)[0]; secs = pe + 24 + opt
def off(va):
    for i in range(n):
        s = secs + 40 * i; vs, va0, rs, ro = struct.unpack_from('<IIII', d, s + 8)
        if va0 <= va - base < va0 + max(vs, rs): return va - base - va0 + ro
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
for a in sys.argv[2:]:
    va = int(a, 16); seen = set(); todo = [va]; rets = set()
    while todo:
        p = todo.pop()
        if p in seen: continue
        seen.add(p); o = off(p)
        if o is None: continue
        for i in md.disasm(d[o:o + 4000], p):
            if i.mnemonic == 'ret': rets.add(int(i.op_str, 16) if i.op_str else 0); break
            if i.mnemonic.startswith('j'):
                try: todo.append(int(i.op_str, 16))
                except ValueError: pass
                if i.mnemonic == 'jmp': break
    print(a, 'ret', sorted(rets))
