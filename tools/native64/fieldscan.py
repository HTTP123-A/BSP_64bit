"""fieldscan.py EXE NAMES.tsv SIZE [OFFSET ...] : every function of the exe whose code uses a displacement inside an object of SIZE bytes, per offset (capstone, 32-bit).
Rare displacements name the hidden users of a field; small ones (< 0x80) are noise unless the function already belongs to the class. With OFFSETs (hex) only those.
Output: OFFSET <TAB> VA <TAB> r|w|a <TAB> NAME
20/12: EBP counts as an object register, too, unless the function makes a frame with it (push ebp; mov ebp, esp). The first version left EBP out and missed B9F0A0,
which keeps the sea in EBP: +498, +49C and +60C were called "owned", moved out of the shell, and the game stopped when the sea was drawn."""
import sys, re, struct
from capstone import *; from capstone.x86 import *
def users(exe, names, size, only=None):
    d = open(exe, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe+6)[0]; oh = struct.unpack_from('<H', d, pe+20)[0]; base = struct.unpack_from('<I', d, pe+24+28)[0]
    for i in range(n):
        s = pe+24+oh+40*i; nm = d[s:s+8].rstrip(b'\0'); vs, va, rs, rp = struct.unpack_from('<IIII', d, s+8)
        if nm == b'.text': t0, code = base+va, d[rp:rp+rs]
    fn = {}
    for l in open(names, encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 1 and re.fullmatch('(0x)?[0-9a-fA-F]{6,8}', p[0]): fn[int(p[0], 16)] = p[1]
    st = sorted(a for a in fn if t0 <= a < t0+len(code)); md = Cs(CS_ARCH_X86, CS_MODE_32); md.detail = True; out = []
    for i, a in enumerate(st):
        e = st[i+1] if i+1 < len(st) else t0+len(code); body = code[a-t0:e-t0]
        if only and not any(struct.pack('<I', o) in body if o > 0x7F else True for o in only): continue
        frame = b'\x8b\xec' in body[:24] or b'\x89\xe5' in body[:24]; seen = set()
        for x in md.disasm(body, a):
            if x.id == X86_INS_INT3: break
            for o in x.operands:
                if o.type == X86_OP_MEM and o.mem.base not in (0, X86_REG_ESP) and not (o.mem.base == X86_REG_EBP and frame) and 0 <= o.mem.disp < size and (not only or o.mem.disp in only):
                    seen.add((o.mem.disp, 'w' if o.access & CS_AC_WRITE else 'a' if x.id == X86_INS_LEA else 'r', x.reg_name(o.mem.base)))
        out += [(off, a, rw, reg, fn[a]) for off, rw, reg in sorted(seen)]
    return out
if __name__ == '__main__':
    for off, a, rw, reg, name in users(sys.argv[1], sys.argv[2], int(sys.argv[3], 16), {int(v, 16) for v in sys.argv[4:]}): print('%X\t%08X\t%s\t%s\t%s' % (off, a, rw, reg, name))
