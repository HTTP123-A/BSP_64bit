"""hub_decode.py - the machine code of the exe as short tuples, kept in out/hub/code.pickle. Used by hub_flow.py.
One function: (va, end, [(va, mnemonic, operands)]). Operand: ('r', register, bytes) / ('i', value) / ('m', base, index, scale, displacement, bytes, 'r'/'w'/'rw'/'a')."""
import hashlib, os, pickle, re, struct, sys
from concurrent.futures import ProcessPoolExecutor
ROOT = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')).replace('\\', '/')
EXE = next((p for p in (os.environ.get('BSP_GAME_EXE'), ROOT + '/assets/ref/bsp_hybrid.exe', 'C:/BSP/BSP_Source/assets/ref/bsp_hybrid.exe') if p and os.path.isfile(p)), None)
NAMES = ROOT + '/tools/lifter/names/bsp_names.tsv'

def sections(d):
    pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe + 6)[0]; oh = struct.unpack_from('<H', d, pe + 20)[0]; base = struct.unpack_from('<I', d, pe + 52)[0]
    for i in range(n):
        s = pe + 24 + oh + 40 * i; vs, va, rs, rp = struct.unpack_from('<IIII', d, s + 8)
        yield d[s:s + 8].rstrip(b'\0').decode(), base + va, d[rp:rp + rs]
def names():
    out = {}
    for l in open(NAMES, encoding='utf-8', errors='replace'):
        p = l.rstrip('\n').split('\t')
        if len(p) > 1 and re.fullmatch('[0-9a-fA-F]{6,8}', p[0]): out[int(p[0], 16)] = p[1]
    return out

def decode(job):
    """Linear from each known start. Behind int3 padding a new part begins (a function the names file does not have); a table of jump targets is stepped over."""
    import capstone
    from capstone import x86
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True; out = []
    for a, end, body in job:
        at = a; code = []; start = a; tables = {}
        while at < end:
            moved = False
            for x in md.disasm(body[at - a:], at):
                if x.address in tables or x.id == x86.X86_INS_INT3: break
                ops = []
                for o in x.operands:
                    if o.type == x86.X86_OP_REG: ops.append(('r', x.reg_name(o.reg), o.size))
                    elif o.type == x86.X86_OP_IMM: ops.append(('i', o.imm & 0xFFFFFFFF))
                    else:
                        how = 'a' if x.id == x86.X86_INS_LEA else ('r' if o.access & 1 else '') + ('w' if o.access & 2 else '') or 'r'
                        m = x.mnemonic
                        if m in WRITES and not ops: how = 'w'
                        if m in READS: how = 'r'
                        ops.append(('m', x.reg_name(o.mem.base) if o.mem.base else None, x.reg_name(o.mem.index) if o.mem.index else None, o.mem.scale, o.mem.disp if o.mem.base or o.mem.index else o.mem.disp & 0xFFFFFFFF, o.size, how))
                        if o.mem.index and not o.mem.base and a <= (o.mem.disp & 0xFFFFFFFF) < end: tables[o.mem.disp & 0xFFFFFFFF] = 1
                code.append((x.address, x.mnemonic, tuple(ops)))
                at = x.address + x.size; moved = True
            if at >= end: break
            if at in tables:                                              # words that point into this function, or the byte index in front of one
                while at + 4 <= end and a <= struct.unpack_from('<I', body, at - a)[0] < end: at += 4
                while at in tables and tables[at] == 1 and not a <= struct.unpack_from('<I', body.ljust(end - a + 4, b'\xcc'), at - a)[0] < end:
                    tables.pop(at)
                    nxt = min((t for t in tables if t > at), default=0)
                    stop = body.find(b'\xcc', at - a)
                    at = nxt or (a + stop if stop >= 0 else end)
                tables.pop(at, None)
            elif body[at - a] == 0xCC:
                while at < end and body[at - a] == 0xCC: at += 1
                if code: out.append((start, at, code)); code = []
                start = at
            elif not moved: at += 1
        if code: out.append((start, end, code))
    return out
WRITES = {'fst', 'fstp', 'fist', 'fistp', 'fisttp', 'fnstcw', 'movss', 'movaps', 'movups', 'movlps', 'movhps', 'movsd', 'movq', 'movd'}
READS = {'fld', 'fild', 'fadd', 'fsub', 'fmul', 'fdiv', 'fsubr', 'fdivr', 'fcom', 'fcomp', 'fldcw', 'fiadd', 'fimul', 'fidiv', 'fisub'}

def load():
    data = open(EXE, 'rb').read(); fn = names()
    key = hashlib.sha1(data + open(NAMES, 'rb').read() + open(__file__, 'rb').read()).hexdigest(); cache = ROOT + '/out/hub/code.pickle'
    if os.path.isfile(cache):
        with open(cache, 'rb') as f: k, code = pickle.load(f)
        if k == key: return data, fn, code
    secs = {n: (va, b) for n, va, b in sections(data)}; t0, text = secs['.text']
    st = sorted(a for a in fn if t0 <= a < t0 + len(text)); ends = st[1:] + [t0 + len(text)]
    jobs = [[] for _ in range(64)]
    for i, (a, e) in enumerate(zip(st, ends)): jobs[i * 64 // len(st)].append((a, e, text[a - t0:e - t0]))
    code = {}
    with ProcessPoolExecutor(4) as pool:
        for part in pool.map(decode, jobs):
            for a, e, c in part: code[a] = (e, c)
    os.makedirs(os.path.dirname(cache), exist_ok=True)
    with open(cache, 'wb') as f: pickle.dump((key, code), f, 4)
    return data, fn, code
if __name__ == '__main__': print(len(load()[2]), 'functions')
