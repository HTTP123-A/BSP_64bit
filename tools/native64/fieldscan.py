"""fieldscan.py EXE NAMES.tsv SIZE [OFFSET ...] : every function of the exe whose code uses a displacement inside an object of SIZE bytes, per offset (capstone, 32-bit).
Rare displacements name the hidden users of a field; small ones (< 0x80) are noise unless the function already belongs to the class. With OFFSETs (hex) only those.
Output: OFFSET <TAB> VA <TAB> r|w|a <TAB> NAME
20/12: EBP counts as an object register, too, unless the function makes a frame with it (push ebp; mov ebp, esp). The first version left EBP out and missed B9F0A0,
which keeps the sea in EBP: +498, +49C and +60C were called "owned", moved out of the shell, and the game stopped when the sea was drawn.
21/12 (A1 flight USN03): with OFFSETs, negative ones count too: a method on a second base of the object (a unit's tick part at +310) reaches a word W as [this + W - 0x310]."""
import sys, re, struct
from capstone import *; from capstone.x86 import *
def users(exe, names, size, only=None, ranges=None, sites=None):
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
        # Keep all function boundaries, but only decode functions the caller examines.
        if ranges is not None and not any(lo <= a < hi for lo, hi in ranges): continue
        e = st[i+1] if i+1 < len(st) else t0+len(code); body = code[a-t0:e-t0]
        if only and not any(struct.pack('<I', o & 0xFFFFFFFF) in body if not -0x80 <= o <= 0x7F else True for o in only): continue   # a disp8 (-0x80..0x7F) is one byte: no quick test
        # Behind the padding (int3) of a named function lie functions without a name: each is looked at for itself (21/12: 84DA40, which writes +3E of a squadron's orders, was hidden).
        starts = [0] + [m.end() for m in re.finditer(b'\xcc{2,}(?=[^\xcc])|(?<=[\xc3\xeb])\xcc(?=[^\xcc])', body) if (a + m.end()) % 16 == 0]
        for at, stop in zip(starts, starts[1:] + [len(body)]):
            if at:
                if exe not in memo: memo[exe] = referenced(d, code, t0)
                if a + at not in memo[exe]: continue                            # the compiler put the copy of an inline function here that nobody calls
            out += found(md, body[at:stop], a + at, size, only, fn[a] if not at else '%s +%X' % (fn[a], at), sites)
    return out
memo = {}
def referenced(d, code, t0):
    # every address that a call or jump of the code, or a word of the file, may mean
    out = {t0 + m.start() + 5 + struct.unpack_from('<i', code, m.start() + 1)[0] for m in re.finditer(b'(?=[\xe8\xe9])', code) if m.start() + 5 <= len(code)}
    for shift in range(4): out.update(v for v in struct.unpack_from('<%dI' % ((len(d) - shift) // 4), d, shift) if t0 <= v < t0 + len(code))
    return out
def found(md, body, a, size, only, name, sites=None):
        frame = b'\x8b\xec' in body[:24] or b'\x89\xe5' in body[:24]; seen = set()
        for x in md.disasm(body, a):
            if x.id == X86_INS_INT3: break
            for o in x.operands:
                if o.type == X86_OP_MEM and o.mem.base not in (0, X86_REG_ESP) and not (o.mem.base == X86_REG_EBP and frame) and (o.mem.disp in only if only else 0 <= o.mem.disp < size):
                    if sites is not None: sites.setdefault((o.mem.disp, a), set()).add((x.address, bool(o.mem.index)))
                    seen.add((o.mem.disp, 'w' if o.access & CS_AC_WRITE else 'a' if x.id == X86_INS_LEA else 'r', x.reg_name(o.mem.base)))
        return [(off, a, rw, reg, name) for off, rw, reg in sorted(seen)]
if __name__ == '__main__':
    for off, a, rw, reg, name in users(sys.argv[1], sys.argv[2], int(sys.argv[3], 16), {int(v, 16) for v in sys.argv[4:]}): print('%s\t%08X\t%s\t%s\t%s' % ('%X' % off if off >= 0 else '-%X' % -off, a, rw, reg, name))
