"""eqpilot.py JUDGE EXE ROWS [N=20] [--list]   (env: EQ_MIN=instructions at least, EQ_MUTATE=1 self test, SEED, Z3_TIMEOUT s): pilot of bounded symbolic equivalence (z3) between the game's own machine code (x86-32, from EXE) and our
C++ body of the same row (x86-64, as g++ compiled it into the judge JUDGE). ROWS: lines "VA module GAME_CONV name" (the rows tables of the texts).
Only leaf rows: the exe code has no call, no x87/SSE, no indirect jump, at most 120 instructions; the C++ side may call functions of the judge that are
themselves leaf (followed, depth 4). Both sides start from the same symbolic state: registers EAX0..EDI0, guest memory M0 (an array, byte per address);
the C++ side reads the registers from the Cpu record (x32lift.h: eax..edi at +0..+1C) at a host address that cannot alias guest memory.
Proven = for all inputs: same eax (when our C++ sets it) and the same bytes at every guest address either side wrote, outside the exe's own stack
frame below the entry esp. Paths are explored up to 64 per side, loops are cut at 3 turns (a cut path makes the row UNKNOWN, never PROVEN).
Prints one line per row: VA name PROVEN|DIFF|UNKNOWN reason seconds; DIFF prints a model (the input that gives different results)."""
import sys, os, re, time, struct, subprocess, bisect
import z3, capstone
from capstone import x86_const as X

# ---------------------------------------------------------------- binaries
class PE:
    def __init__(s, p):
        b = open(p, 'rb').read(); s.b = b; o = struct.unpack_from('<I', b, 0x3C)[0]; n = struct.unpack_from('<H', b, o + 6)[0]; opt = struct.unpack_from('<H', b, o + 20)[0]
        s.base = struct.unpack_from('<I', b, o + 24 + 28)[0]; s.sec = []
        for i in range(n):
            q = o + 24 + opt + 40 * i; vs, va, rs, ro = struct.unpack_from('<IIII', b, q + 8); s.sec.append((s.base + va, max(vs, rs), ro, rs))
    def read(s, va, n):
        for a, sz, ro, rs in s.sec:
            if a <= va < a + sz: off = va - a; return s.b[ro + off: ro + min(off + n, rs)]
        return b''
SEGS = []; GREF = {}
class ELF:
    def __init__(s, p):
        b = open(p, 'rb').read(); s.b = b; ph, phn = struct.unpack_from('<Q', b, 0x20)[0], struct.unpack_from('<H', b, 0x38)[0]; s.seg = []
        for i in range(phn):
            t, fl, off, va, pa, fs, ms = struct.unpack_from('<IIQQQQQ', b, ph + 56 * i)
            if t == 1: s.seg.append((va, fs, off))
            if t == 1: SEGS.append((va, ms, fs, off, bool(fl & 2), b))   # every loaded segment of the judge, for C++ reads of host statics (load())
        s.sym = {}; s.addr = {}
        for l in subprocess.run(['nm', '-C', p], capture_output=True, text=True, errors='replace').stdout.splitlines():
            m = re.match(r'([0-9a-f]+) [tTwW] (.*)', l)
            if m: a = int(m[1], 16); s.sym.setdefault(m[2], a); s.addr.setdefault(a, m[2])
            d_ = re.match(r'([0-9a-f]+) [bBdDuV] .*\bg_([0-9A-F]{6,8})$', l)
            if d_: GREF[int(d_[1], 16)] = int(d_[2], 16)          # `inline T& g_ADDR = global<T>(ADDR)`: the reference holds the guest address (identity mapped)
        s.sorted = sorted(s.addr)
    def read(s, va, n):
        for a, sz, off in s.seg:
            if a <= va < a + sz: return s.b[off + va - a: off + min(va - a + n, sz)]
        return b''
    def name(s, a): return s.addr.get(a)

# ---------------------------------------------------------------- symbolic machine
BV = lambda v, n: z3.BitVecVal(v, n)
TURNS = int(os.environ.get('EQ_TURNS', '4'))   # a loop runs at most so many turns; inputs that need more are left out (bounded proof)
HOST = 0x600000000000              # the Cpu record and the host stack: far above 4 GB, so never a guest address
class Unsupported(Exception): pass
REG64 = {}
def regs_init(mode):
    pass
class State:
    def __init__(s, mode, regs, mem, host, pc):
        s.mode = mode; s.r = dict(regs); s.mem = mem; s.host = host; s.pc = pc; s.cond = []; s.flags = {}; s.wr = []; s.hwr = []; s.depth = 0; s.ret = []; s.turns = {}; s.setreg = set(); s.rd = []
    def copy(s):
        t = State(s.mode, s.r, s.mem, s.host, s.pc); t.cond = list(s.cond); t.flags = dict(s.flags); t.wr = list(s.wr); t.hwr = list(s.hwr); t.depth = s.depth; t.ret = list(s.ret); t.turns = dict(s.turns); t.setreg = set(s.setreg); t.rd = list(s.rd); return t
# register file: full 64-bit registers by name; sub-registers map onto them
FULL = {}
for f, subs in {'rax': ('eax', 'ax', 'al', 'ah'), 'rbx': ('ebx', 'bx', 'bl', 'bh'), 'rcx': ('ecx', 'cx', 'cl', 'ch'), 'rdx': ('edx', 'dx', 'dl', 'dh'),
                'rsi': ('esi', 'si', 'sil', None), 'rdi': ('edi', 'di', 'dil', None), 'rbp': ('ebp', 'bp', 'bpl', None), 'rsp': ('esp', 'sp', 'spl', None)}.items():
    FULL[f] = (f, 64, 0); FULL[subs[0]] = (f, 32, 0); FULL[subs[1]] = (f, 16, 0); FULL[subs[2]] = (f, 8, 0)
    if subs[3]: FULL[subs[3]] = (f, 8, 8)
for i in range(8, 16):
    FULL['r%d' % i] = ('r%d' % i, 64, 0); FULL['r%dd' % i] = ('r%d' % i, 32, 0); FULL['r%dw' % i] = ('r%d' % i, 16, 0); FULL['r%db' % i] = ('r%d' % i, 8, 0)
def rget(st, name):
    f, n, lo = FULL[name]; v = st.r[f]
    return z3.Extract(lo + n - 1, lo, v) if n < 64 or lo else v
def rset(st, name, val):
    f, n, lo = FULL[name]; old = st.r[f]; st.setreg.add(f)
    if n == 64: st.r[f] = val
    elif n == 32: st.r[f] = z3.ZeroExt(32, val) if st.mode == 64 else z3.Concat(z3.Extract(63, 32, old), val)
    elif lo == 8: st.r[f] = z3.Concat(z3.Extract(63, 16, old), val, z3.Extract(7, 0, old))
    else: st.r[f] = z3.Concat(z3.Extract(63, n, old), val)
def is_host(a):
    a = z3.simplify(a)
    if z3.is_bv_value(a): return a.as_long() >= (1 << 40)
    # a host address is HOST/rsp-based: test with the solver whether it can be below 4 GB (cheap: structural check on the constant part)
    s = str(a); return 'HOSTSP' in s or 'CPU' in s
def load(st, a, n):
    a = z3.simplify(z3.ZeroExt(64 - a.size(), a) if a.size() < 64 else a); h = is_host(a); m = st.host if h else st.mem
    if not h and st.mode == 64:
        st.rd.append(a)
        # 16.12: the judge is linked at 0x70000000 (< 4 GB): a C++ read inside one of its segments is a HOST static, not guest memory. Read-only segment:
        # its bytes (constants); writable (.data/.bss, e.g. `inline T& g = global<T>(addr)` set at start): the value is unknown here -> UNKNOWN, never DIFF.
        c_ = z3.simplify(a)
        if z3.is_bv_value(c_):
            for va_, ms_, fs_, off_, w_, b_ in SEGS:
                if va_ <= c_.as_long() < va_ + ms_:
                    if w_ and n == 64 and c_.as_long() in GREF: return BV(GREF[c_.as_long()], 64)
                    if w_: raise Unsupported('C++ reads a host static at %X' % c_.as_long())
                    o_ = c_.as_long() - va_; raw = b_[off_ + o_: off_ + o_ + n // 8] if o_ + n // 8 <= fs_ else b''
                    if len(raw) == n // 8: return BV(int.from_bytes(raw, 'little'), n)
                    raise Unsupported('C++ reads past the file part of a segment')
    b = [m[a + i] for i in reversed(range(n // 8))]
    return z3.simplify(z3.Concat(*b) if len(b) > 1 else b[0])
def store(st, a, v):
    a = z3.simplify(z3.ZeroExt(64 - a.size(), a) if a.size() < 64 else a); h = is_host(a); n = v.size() // 8
    for i in range(n):
        b = z3.Extract(8 * i + 7, 8 * i, v)
        if h: st.host = z3.Store(st.host, a + i, b); st.hwr.append(a + i)
        else: st.mem = z3.Store(st.mem, a + i, b); st.wr.append(a + i)
def addr(st, op, ins):
    m = op.mem
    if m.segment != 0: raise Unsupported('segment')
    a = BV(m.disp & ((1 << 64) - 1), 64)          # disp sign-extended; a 32-bit exe address is computed in 64 bits (guest pointers do not wrap at 4 GB)
    if m.base != 0:
        bn = ins.reg_name(m.base)
        a = a + (BV(ins.address + ins.size, 64) if bn == 'rip' else ext(rget(st, bn), 64))
    if m.index != 0: a = a + ext(rget(st, ins.reg_name(m.index)), 64) * m.scale
    return a
def opget(st, ins, op):
    if op.type == X.X86_OP_REG: return rget(st, ins.reg_name(op.reg))
    if op.type == X.X86_OP_IMM: return BV(op.imm & ((1 << (op.size * 8)) - 1), op.size * 8)
    if op.type == X.X86_OP_MEM: return load(st, addr(st, op, ins), op.size * 8)
    raise Unsupported('operand')
def opset(st, ins, op, v):
    if op.type == X.X86_OP_REG: rset(st, ins.reg_name(op.reg), v)
    elif op.type == X.X86_OP_MEM: store(st, addr(st, op, ins), v)
    else: raise Unsupported('dest')
def setflags(st, kind, a, b, r):
    st.flags = {'k': kind, 'a': a, 'b': b, 'r': r}
def cond(st, cc):
    f = st.flags
    if not f: raise Unsupported('flags unknown')
    k, a, b, r = f['k'], f['a'], f['b'], f['r']; n = r.size(); zero = BV(0, n)
    ZF = r == zero; SF = r < 0 if True else None
    SF = z3.Extract(n - 1, n - 1, r) == 1
    if k == 'sub': CF = z3.ULT(a, b); OF = z3.And(z3.Extract(n-1, n-1, a) != z3.Extract(n-1, n-1, b), z3.Extract(n-1, n-1, r) != z3.Extract(n-1, n-1, a))
    elif k == 'add': CF = z3.ULT(r, a); OF = z3.And(z3.Extract(n-1, n-1, a) == z3.Extract(n-1, n-1, b), z3.Extract(n-1, n-1, r) != z3.Extract(n-1, n-1, a))
    elif k == 'logic': CF = z3.BoolVal(False); OF = z3.BoolVal(False)
    elif k == 'inc': CF = f['cf']; OF = r == BV(1 << (n - 1), n)
    elif k == 'dec': CF = f['cf']; OF = r == BV((1 << (n - 1)) - 1, n)
    else: raise Unsupported('flags ' + k)
    if CF is None: raise Unsupported('cf after inc/dec')
    T = {'o': OF, 'no': z3.Not(OF), 'b': CF, 'c': CF, 'nae': CF, 'ae': z3.Not(CF), 'nb': z3.Not(CF), 'nc': z3.Not(CF), 'e': ZF, 'z': ZF, 'ne': z3.Not(ZF), 'nz': z3.Not(ZF),
         'be': z3.Or(CF, ZF), 'na': z3.Or(CF, ZF), 'a': z3.And(z3.Not(CF), z3.Not(ZF)), 'nbe': z3.And(z3.Not(CF), z3.Not(ZF)), 's': SF, 'ns': z3.Not(SF),
         'l': SF != OF, 'nge': SF != OF, 'ge': SF == OF, 'nl': SF == OF, 'le': z3.Or(ZF, SF != OF), 'ng': z3.Or(ZF, SF != OF), 'g': z3.And(z3.Not(ZF), SF == OF), 'nle': z3.And(z3.Not(ZF), SF == OF)}
    if cc in ('p', 'np', 'pe', 'po'): raise Unsupported('parity')
    return T[cc]
def ext(v, n, signed=False):
    if v.size() == n: return v
    if v.size() > n: return z3.Extract(n - 1, 0, v)
    return (z3.SignExt if signed else z3.ZeroExt)(n - v.size(), v)

def run(code, mode, st, limit_paths=int(os.environ.get('EQ_PATHS', '256')), stop_ret_depth0=True, follow=None):
    """explore all paths from st.pc; returns [final states], cut (bool)"""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32 if mode == 32 else capstone.CS_MODE_64); md.detail = True
    work = [st]; done = []; cut = False; steps = 0
    while work:
        st = work.pop()
        while True:
            steps += 1
            if steps > 20000: raise Unsupported('too many steps')
            b = code(st.pc, 16); ins = next(md.disasm(b, st.pc), None)
            if ins is None: raise Unsupported('no code at %X' % st.pc)
            k = st.turns.get(st.pc, 0) + 1; st.turns[st.pc] = k
            if k > TURNS: cut = True; break
            m = ins.mnemonic; ops = ins.operands; nxt = ins.address + ins.size; W = mode
            sp = 'esp' if mode == 32 else 'rsp'
            def push(v): rset(st, sp, rget(st, sp) - W // 8); store(st, rget(st, sp), ext(v, W))
            def pop(): v = load(st, rget(st, sp), W); rset(st, sp, rget(st, sp) + W // 8); return v
            if m in ('endbr64', 'nop') or m.startswith('nop'): st.pc = nxt; continue
            if m == 'ret':
                if st.depth == 0: st.retn = ops[0].imm if ops else 0; done.append(st); break
                pop(); st.pc = st.ret.pop(); st.depth -= 1; rset(st, sp, rget(st, sp) + (ops[0].imm if ops else 0)); continue
            if m == 'call':
                if mode == 32 or ops[0].type != X.X86_OP_IMM or follow is None: raise Unsupported('call')
                t = ops[0].imm; why = follow(t)
                if why: raise Unsupported('call ' + why)
                if st.depth >= 4: raise Unsupported('deep')
                push(BV(nxt, 64)); st.ret.append(nxt); st.depth += 1; st.pc = t; continue
            if m == 'jmp':
                if ops[0].type != X.X86_OP_IMM:
                    raise Unsupported('indirect jmp')
                t = ops[0].imm
                if mode == 64 and follow is not None and follow(t) is None and t not in range(st.pc - 0x4000, st.pc + 0x4000):
                    raise Unsupported('tail call far')
                st.pc = t; continue
            if m.startswith('j') and ops and ops[0].type == X.X86_OP_IMM:
                c = z3.simplify(cond(st, m[1:])); t = ops[0].imm
                if z3.is_true(c): st.pc = t; continue
                if z3.is_false(c): st.pc = nxt; continue
                if len(done) + len(work) + 2 > limit_paths: raise Unsupported('paths')
                o = st.copy(); o.cond.append(c); o.pc = t; work.append(o); st.cond.append(z3.Not(c)); st.pc = nxt; continue
            st.pc = nxt
            if m in ('mov', 'movabs'):
                v = opget(st, ins, ops[1]); opset(st, ins, ops[0], ext(v, ops[0].size * 8))
            elif m in ('movzx', 'movsx', 'movsxd'):
                v = opget(st, ins, ops[1]); opset(st, ins, ops[0], ext(v, ops[0].size * 8, m != 'movzx'))
            elif m == 'lea':
                a = addr(st, ops[1], ins); opset(st, ins, ops[0], z3.Extract(ops[0].size * 8 - 1, 0, a))
            elif m in ('add', 'sub', 'cmp', 'and', 'or', 'xor', 'test', 'adc', 'sbb'):
                a = opget(st, ins, ops[0]); b = ext(opget(st, ins, ops[1]), a.size(), True)
                if m in ('adc', 'sbb'):
                    cf = z3.If(cond(st, 'b'), BV(1, a.size()), BV(0, a.size()))
                    r = a + b + cf if m == 'adc' else a - b - cf; opset(st, ins, ops[0], r); st.flags = {}; continue
                r = {'add': a + b, 'sub': a - b, 'cmp': a - b, 'and': a & b, 'or': a | b, 'xor': a ^ b, 'test': a & b}[m]
                if m not in ('cmp', 'test'): opset(st, ins, ops[0], r)
                setflags(st, 'add' if m == 'add' else 'sub' if m in ('sub', 'cmp') else 'logic', a, b, r)
            elif m in ('inc', 'dec'):
                a = opget(st, ins, ops[0]); r = a + 1 if m == 'inc' else a - 1; opset(st, ins, ops[0], r)
                cf = None
                try: cf = cond(st, 'b')
                except Unsupported: pass
                st.flags = {'k': m, 'a': a, 'b': BV(1, a.size()), 'r': r, 'cf': cf}
            elif m == 'neg':
                a = opget(st, ins, ops[0]); r = -a; opset(st, ins, ops[0], r); setflags(st, 'sub', BV(0, a.size()), a, r)
            elif m == 'not':
                opset(st, ins, ops[0], ~opget(st, ins, ops[0]))
            elif m in ('shl', 'sal', 'shr', 'sar', 'rol', 'ror'):
                a = opget(st, ins, ops[0]); n = a.size()
                c = ext(opget(st, ins, ops[1]), n) & (63 if n == 64 else 31) if len(ops) > 1 else BV(1, n)
                r = {'shl': a << c, 'sal': a << c, 'shr': z3.LShR(a, c), 'sar': a >> c, 'rol': z3.RotateLeft(a, c), 'ror': z3.RotateRight(a, c)}[m]
                opset(st, ins, ops[0], r)
                if m in ('rol', 'ror'): st.flags = {}
                else: st.flags = {'k': 'logic', 'a': a, 'b': a, 'r': r} if z3.is_bv_value(z3.simplify(c)) and z3.simplify(c).as_long() else st.flags
                if m in ('shl', 'sal', 'shr', 'sar'): st.flags = dict(st.flags, k='shift') if st.flags else {}
            elif m == 'imul':
                if len(ops) == 1: raise Unsupported('imul1')
                a = opget(st, ins, ops[1] if len(ops) == 3 else ops[0]); b = ext(opget(st, ins, ops[2] if len(ops) == 3 else ops[1]), a.size(), True)
                opset(st, ins, ops[0], a * b); st.flags = {}
            elif m in ('cdq', 'cdqe', 'cqo', 'cwde'):
                if m == 'cdq': rset(st, 'edx', z3.If(z3.Extract(31, 31, rget(st, 'eax')) == 1, BV(0xFFFFFFFF, 32), BV(0, 32)))
                elif m == 'cdqe': rset(st, 'rax', z3.SignExt(32, rget(st, 'eax')))
                elif m == 'cwde': rset(st, 'eax', z3.SignExt(16, rget(st, 'ax')))
                else: rset(st, 'rdx', z3.If(z3.Extract(63, 63, rget(st, 'rax')) == 1, BV((1 << 64) - 1, 64), BV(0, 64)))
            elif m.startswith('set'):
                opset(st, ins, ops[0], z3.If(cond(st, m[3:]), BV(1, 8), BV(0, 8)))
            elif m.startswith('cmov'):
                c = cond(st, m[4:]); opset(st, ins, ops[0], z3.If(c, opget(st, ins, ops[1]), opget(st, ins, ops[0])))
            elif m == 'push': push(opget(st, ins, ops[0]))
            elif m == 'pop': opset(st, ins, ops[0], pop())
            elif m == 'xchg':
                a = opget(st, ins, ops[0]); b = opget(st, ins, ops[1]); opset(st, ins, ops[0], b); opset(st, ins, ops[1], a)
            elif m == 'leave':
                bp = 'ebp' if mode == 32 else 'rbp'; rset(st, sp, rget(st, bp)); rset(st, bp, pop())
            elif m in ('bswap',):
                a = opget(st, ins, ops[0]); n = a.size(); opset(st, ins, ops[0], z3.Concat(*[z3.Extract(8 * i + 7, 8 * i, a) for i in range(n // 8)]))
            else:
                raise Unsupported(m)
            if st.flags and st.flags.get('k') == 'shift': st.flags = {}
    return done, cut

# ---------------------------------------------------------------- one row
def leaf_exe(pe, va):
    """the exe function is a leaf with plain integer code? -> None or the reason"""
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); seen = set(); todo = [va]; n = 0; leaf_exe.n = 0
    while todo:
        a = todo.pop()
        while a not in seen:
            seen.add(a); ins = next(md.disasm(pe.read(a, 16), a), None)
            if ins is None: return 'bad code'
            n += 1
            if n > 120: return 'long'
            m = ins.mnemonic
            if m == 'call': return 'call'
            if m.startswith('f') or any(r in ins.op_str for r in ('xmm', 'st(')): return 'float'
            if m in ('ret',): break
            leaf_exe.n = n
            if m == 'jmp':
                if 'ptr' in ins.op_str or not ins.op_str.startswith('0x'): return 'indirect'
                t = int(ins.op_str, 16)
                if abs(t - va) > 0x2000: return 'tail'
                a = t; continue
            if m.startswith('j'):
                if not ins.op_str.startswith('0x'): return 'indirect'
                todo.append(int(ins.op_str, 16))
            if m.startswith(('rep', 'movs', 'stos', 'lods', 'scas', 'cmps', 'int', 'div', 'idiv', 'mul', 'bt', 'bs', 'cpuid', 'rdtsc', 'lock')): return m
            a += ins.size
    return None

def prove(pe, elf, va, sym, timeout):
    t0 = time.time(); M0 = z3.Array('M0', z3.BitVecSort(64), z3.BitVecSort(8)); H0 = z3.Array('H0', z3.BitVecSort(64), z3.BitVecSort(8))
    names = ['eax', 'ecx', 'edx', 'ebx', 'esp', 'ebp', 'esi', 'edi']; R = {n: z3.BitVec(n.upper() + '0', 32) for n in names}
    # exe side
    regs = {f: z3.BitVecVal(0, 64) for f in ('rax rbx rcx rdx rsi rdi rbp rsp ' + ' '.join('r%d' % i for i in range(8, 16))).split()}
    for n in names: regs['r' + n[1:]] = z3.ZeroExt(32, R[n])
    RET = z3.BitVec('RETADDR', 32); mem = z3.Store(z3.Store(z3.Store(z3.Store(M0, z3.ZeroExt(32, R['esp']), z3.Extract(7, 0, RET)), z3.ZeroExt(32, R['esp']) + 1, z3.Extract(15, 8, RET)), z3.ZeroExt(32, R['esp']) + 2, z3.Extract(23, 16, RET)), z3.ZeroExt(32, R['esp']) + 3, z3.Extract(31, 24, RET))
    ex = State(32, regs, mem, H0, va)
    E, cutE = run(lambda a, n: pe.read(a, n), 32, ex)
    # C++ side: rdi = the Cpu record (host), registers stored there; guest memory the same M0 with the return address at esp
    CPU = BV(HOST, 64); host = H0
    for i, n in enumerate(names):
        for k in range(4): host = z3.Store(host, CPU + 4 * i + k, z3.Extract(8 * k + 7, 8 * k, R[n]))
    HSP = BV(HOST + 0x100000, 64)
    regs2 = {f: z3.BitVec('HOSTREG_' + f, 64) for f in regs}; regs2['rdi'] = CPU; regs2['rsp'] = HSP
    cp = State(64, regs2, mem, host, elf.sym[sym])
    def follow(t):
        nm = elf.name(t) or ''
        if re.search(r'x32::|::call|cur\(\)|pointed|operator new|malloc|free|memcpy|memset|strlen|abort|throw|printf|__cxa|_Unwind', nm): return 'runtime ' + nm[:60]
        return None
    C, cutC = run(lambda a, n: elf.read(a, n), 64, cp, follow=follow)
    if not E or not C: return 'UNKNOWN', 'no path ends within %d turns' % TURNS, time.time() - t0
    s = z3.Solver(); s.set('timeout', timeout * 1000)
    def merged(states, f):
        v = None
        for st in states:
            x = f(st); v = x if v is None else z3.If(z3.And(*st.cond) if st.cond else z3.BoolVal(True), x, v)
        return v
    sets_eax = any(load(st, CPU, 32) is not None and not z3.eq(z3.simplify(load(st, CPU, 32)), z3.simplify(R['eax'])) for st in C)
    goals = []
    width = 32
    if sets_eax:
        ce = merged(C, lambda st: load(st, CPU, 32))
        for w in (8, 16):
            q = z3.Solver(); q.set('timeout', 10000); q.add(z3.Extract(31, w, ce) != 0)
            if q.check() == z3.unsat: width = w; break
        goals.append(z3.Extract(width - 1, 0, merged(E, lambda st: rget(st, 'eax'))) != z3.Extract(width - 1, 0, ce))
    lo = z3.ZeroExt(32, R['esp']) - 0x10000; hi = z3.ZeroExt(32, R['esp']) + 4
    W = []
    for st in E + C:
        for a in st.wr:
            if not any(z3.eq(a, b) for b in W): W.append(a)
    if len(W) > 400: return 'UNKNOWN', 'too many writes', time.time() - t0
    mE = merged(E, lambda st: st.mem); mC = merged(C, lambda st: st.mem)
    for a in W: goals.append(z3.And(z3.Or(z3.ULT(a, lo), z3.UGE(a, z3.ZeroExt(32, R['esp']) + 0x40)), z3.Select(mE, a) != z3.Select(mC, a)))   # the exe's frame and argument slots are scratch
    if not goals: return ('PROVEN-BOUNDED' if cutE or cutC else 'PROVEN'), 'no effect on either side (void, nothing written)', time.time() - t0
    # inputs: the guest stack lies below 4 GB and above 64 KB, and is aligned (as the game's)
    s.add(z3.UGT(R['esp'], 0x20000), z3.ULT(R['esp'], 0xFFF00000), R['esp'] & 3 == 0)
    s.add(z3.Or(z3.ULE(R['esp'] + 0x40, 0x400000), z3.UGE(R['esp'], 0x1270000 + 0x10000)))   # 16.12: the stack frame is not inside the exe image (00B8E620 gave a false DIFF with ESP0 = the global it reads)
    # and the objects the function writes do not overlap its own arguments and frame (ESP0-64K .. ESP0+64): no buffer lies on its own call
    top = z3.ZeroExt(32, R['esp']) + 0x40
    for st in C:                  # our C++ reads and writes guest memory only through objects (arguments come from the Cpu record): no object lies on the call's own frame or arguments
        for a in st.wr + st.rd:
            d = z3.simplify(a - z3.ZeroExt(32, R['esp']))
            if a in st.rd and z3.is_bv_value(d) and 4 <= d.as_long() < 0x40 and d.as_long() % 4 == 0 and not any(z3.eq(a, w) for w in st.wr): continue   # the adapter reads an argument slot
            s.add(z3.Implies(z3.And(*st.cond) if st.cond else z3.BoolVal(True), z3.Or(z3.ULT(a, lo), z3.UGE(a, top))))
    if cutE or cutC:              # bounded: only inputs for which THE EXE ends within TURNS turns of every loop
        # 16.12: it was "both sides end" - that dropped every input where only our C++ runs longer, so a fill of bytes was "PROVEN-BOUNDED" equal to a copy of
        # 20-byte elements (0041C630 ~ 006BBF80 in the mutation self test: only first == last was left). Now: where the exe ends, our C++ must end too.
        done_ = lambda S_: z3.Or(*[z3.And(*st.cond) if st.cond else z3.BoolVal(True) for st in S_])
        s.add(done_(E))
        if cutC:
            s.push(); s.add(z3.Not(done_(C))); r0 = s.check(); s.pop()
            if r0 != z3.unsat: return 'UNKNOWN', 'bounded: inputs the exe ends within %d turns, our C++ not' % TURNS, time.time() - t0
        s.add(done_(C))
    if s.check() != z3.sat: return 'UNKNOWN', 'the assumptions leave no input (vacuous)', time.time() - t0      # checked after ALL assumptions (bounds too)
    s.add(z3.Or(*goals))
    r = s.check()
    if r == z3.unsat: return ('PROVEN-BOUNDED' if cutE or cutC else 'PROVEN'), ('loops <= %d turns, ' % TURNS if cutE or cutC else '') + 'eax %s, %d written bytes, %d+%d paths' % ('compared' if sets_eax else 'not set', len(W), len(E), len(C)), time.time() - t0
    if r == z3.sat:
        m = s.model(); ev = lambda x: m.eval(x, model_completion=True); what = ''
        if sets_eax and z3.is_true(ev(goals[0])): what = 'eax exe %s, C++ %s' % (ev(merged(E, lambda st: rget(st, 'eax'))), ev(ce))
        else:
            for a in W:
                if z3.is_true(ev(z3.Select(mE, a) != z3.Select(mC, a))) and z3.is_true(ev(z3.Or(z3.ULT(a, lo), z3.UGE(a, z3.ZeroExt(32, R['esp']) + 0x40)))):
                    what = 'byte at %X: exe %s, C++ %s' % (ev(a).as_long(), ev(z3.Select(mE, a)), ev(z3.Select(mC, a))); break
        return 'DIFF', what + ' | ' + ' '.join('%s=%X' % (n.upper() + '0', ev(R[n]).as_long()) for n in names) + ' | stack ' + ' '.join('%X' % ev(z3.Concat(*[M0[z3.ZeroExt(32, R['esp']) + 4 * i + k] for k in (3, 2, 1, 0)])).as_long() for i in range(1, 5)), time.time() - t0
    return 'UNKNOWN', 'solver: ' + str(s.reason_unknown()), time.time() - t0

def main(a):
    judge, exe, rows = a[:3]; N = int(a[3]) if len(a) > 3 and a[3].isdigit() else (10 ** 9 if len(a) > 3 and a[3] == 'all' else 20); only_list = '--list' in a
    pe = PE(exe); elf = ELF(judge); adapt = {}
    for nm in elf.sym:
        m = re.search(r'::adapt<\(x32::Conv\)\d, &game::(\w+)::\(anonymous namespace\)::(\w+)>', nm)
        if m: adapt.setdefault(m[2], []).append(nm)
    cand = []
    for l in open(rows):
        p = l.split()
        if len(p) < 4: continue
        va = int(p[0], 16); name = p[3]; why = leaf_exe(pe, va)
        if why or name not in adapt or len(adapt[name]) != 1 or leaf_exe.n < int(os.environ.get('EQ_MIN', '1')): continue
        cand.append((va, name, adapt[name][0]))
    if os.environ.get('EQ_VA'): want = {int(x, 16) for x in os.environ['EQ_VA'].split(',')}; cand = [x for x in cand if x[0] in want]
    print('# %d leaf rows with one C++ body in the judge' % len(cand), flush=True)
    if only_list: [print('%08X %s' % (v, n)) for v, n, _ in cand]; return
    import random; random.Random(int(os.environ.get('SEED', '1'))).shuffle(cand)
    T = time.time(); res = {}; pick = cand[:N]
    if os.environ.get('EQ_SHARD'): i_, n_ = map(int, os.environ['EQ_SHARD'].split('/')); pick = pick[i_::n_]          # EQ_SHARD=i/n: every n-th row from i (all leaf rows over several processes / hosts)
    if os.environ.get('EQ_MUTATE'):            # self test: the exe of one row against the C++ of the next one; a sound prover says DIFF (or UNKNOWN), never PROVEN
        pick = [(pick[i][0], pick[i][1] + '~' + pick[(i + 1) % len(pick)][1], pick[(i + 1) % len(pick)][2]) for i in range(len(pick))]
    for va, name, sym in pick:
        try: v, why, dt = prove(pe, elf, va, sym, int(os.environ.get('Z3_TIMEOUT', '60')))
        except Unsupported as e: v, why, dt = 'UNKNOWN', 'unsupported: %s' % e, 0
        except z3.Z3Exception as e:
            import traceback; v, why, dt = 'UNKNOWN', 'z3: %s' % str(e)[:80], 0
            if os.environ.get('EQ_DEBUG'): traceback.print_exc()
        res[v] = res.get(v, 0) + 1; print('%08X\t%s\t%s\t%s\t%.1f s' % (va, name, v, why, dt), flush=True)
    print('# %s in %.0f s' % (', '.join('%s %d' % kv for kv in sorted(res.items())), time.time() - T))
if __name__ == '__main__': main(sys.argv[1:])
