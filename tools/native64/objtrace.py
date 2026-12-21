"""objtrace.py - follows pointers to objects of the exe through its machine code (21/12): which object does a register hold where a moved word is read or written?
fieldscan.py knows only displacements, so a user outside the code range of a class was judged by its name; the menu buttons of B10.105 died of that (00AA87B0 read the mouse).
Here a pointer starts at a constructor, goes on into callees (ecx, edx, stack), returns, class tables, globals and fields of other followed objects. A value is (type, offset into the object).
What it cannot see: pointers kept in lists / vectors or in fields of objects that are not followed. Those stores are listed as "kept" (trace().kept), so that a list can be named by hand (path).
"""
import bisect, collections, struct
from capstone import *; from capstone.x86 import *
CAP = 300; GPR = {X86_REG_EAX, X86_REG_EBX, X86_REG_ECX, X86_REG_EDX, X86_REG_ESI, X86_REG_EDI, X86_REG_EBP}
NONE = frozenset()
KEEPFLAGS = {X86_INS_MOV, X86_INS_MOVSS, X86_INS_MOVAPS, X86_INS_MOVUPS, X86_INS_MOVDQA, X86_INS_MOVDQU, X86_INS_MOVSD, X86_INS_MOVQ, X86_INS_MOVD, X86_INS_LEA, X86_INS_FLD, X86_INS_FST, X86_INS_FSTP, X86_INS_FXCH, X86_INS_FILD, X86_INS_NOP, X86_INS_MOVZX, X86_INS_MOVSX}
JCC = {X86_INS_JA, X86_INS_JAE, X86_INS_JB, X86_INS_JBE, X86_INS_JE, X86_INS_JG, X86_INS_JGE, X86_INS_JL, X86_INS_JLE, X86_INS_JNE, X86_INS_JNO, X86_INS_JNP, X86_INS_JNS, X86_INS_JO, X86_INS_JP, X86_INS_JS}
MANYT = '*many*'; MANYE = (MANYT, 0); MANY = frozenset({MANYE})                          # more than CAP objects: absorbs every join; each use through it is reported (owned_trace: type "many")
def join(o, v):
    """o | v, but a set past CAP becomes MANY instead of being dropped: every value only grows, so the order of the work does not decide what is seen (21.12; offsets kept per constructor
    were tried: past CAP they had to be "anywhere in the object", 700 to 830 uses at an unknown word, worse than one line per function)"""
    if not v or v <= o: return o
    u = o | v
    return MANY if len(u) > CAP or MANYE in u else u
def shift(r, k):
    """the objects of r, k bytes further; MANY stays MANY"""
    return MANY if MANYE in r else frozenset((t, d+k) for t, d in r if -0x3000 < d+k < 0x6000)
class Exe:
    def __init__(self, path, starts, pops):
        d = self.d = open(path, 'rb').read(); pe = struct.unpack_from('<I', d, 0x3c)[0]; n = struct.unpack_from('<H', d, pe+6)[0]; oh = struct.unpack_from('<H', d, pe+20)[0]; self.base = struct.unpack_from('<I', d, pe+52)[0]
        self.sec = [struct.unpack_from('<IIII', d, pe+24+oh+40*i+8) for i in range(n)]
        vs, va, rs, rp = self.sec[0]; self.t0 = self.base+va; self.t1 = self.t0+min(vs, rs); self.st = sorted(a for a in starts if self.t0 <= a < self.t1); self.isfn = set(self.st)
        self.md = Cs(CS_ARCH_X86, CS_MODE_32); self.md.detail = True; self.pops = pops; self.fn = {}; self.tab = {}; self.lp = {}
    def raw(self, v, n):
        for vs, va, rs, rp in self.sec:
            if self.base+va <= v < self.base+va+rs: return self.d[rp+v-self.base-va:rp+v-self.base-va+n]
        return b''
    def heads(self):                                                         # every address of the data that stands as a number in the code
        if not hasattr(self, 'hd'):
            c = self.raw(self.t0, self.t1-self.t0); lo, hi = self.sec[1][1]+self.base, self.sec[1][1]+self.base+self.sec[1][0]
            self.hd = {w for k in range(4) for (w,) in struct.iter_unpack('<I', c[k:k+(len(c)-k)//4*4]) if lo <= w < hi}
        return self.hd
    def table(self, v):                                                      # the functions of a class table
        if v not in self.tab:
            out = []
            while len(out) < 300 and not (out and v+4*len(out) in self.heads()):     # tables lie one behind the other: the next one begins where the code names an address
                w = self.raw(v+4*len(out), 4)
                if len(w) < 4 or struct.unpack('<I', w)[0] not in self.isfn: break
                out.append(struct.unpack('<I', w)[0])
            self.tab[v] = out
        return self.tab[v]
    def blocks(self, a):                                                     # decoded once per function: {block: [(addr, id, ops, size)]}, with the successors
        if a in self.fn: return self.fn[a]
        e = self.st[bisect.bisect_right(self.st, a)] if a < self.st[-1] else self.t1
        ins = {}; todo = [a]; lead = {a}; succ = {}
        while todo:
            p = todo.pop()
            while a <= p < e and p not in ins:
                g = next(self.md.disasm(self.raw(p, 16), p, 1), None)
                if not g: break
                ops = [(o.type, o.reg if o.type == X86_OP_REG else o.imm & 0xFFFFFFFF if o.type == X86_OP_IMM else (o.mem.base, o.mem.index, o.mem.disp, o.mem.scale), o.size, o.access) for o in g.operands]
                ins[p] = (p, g.id, ops, g.size); q = p+g.size
                j = X86_GRP_JUMP in g.groups; tgt = ops[0][1] if j and ops and ops[0][0] == X86_OP_IMM else None
                if j and tgt is None and g.id == X86_INS_JMP and ops[0][0] == X86_OP_MEM and not ops[0][1][0]:      # a switch: its table
                    ts = []; w = ops[0][1][2] & 0xFFFFFFFF
                    while len(ts) < 400:
                        x = self.raw(w+4*len(ts), 4)
                        if len(x) < 4 or not a <= struct.unpack('<I', x)[0] < e: break
                        ts.append(struct.unpack('<I', x)[0])
                    succ[p] = ts; lead |= set(ts); todo += ts; break
                if j:
                    s = [tgt] if tgt is not None and a <= tgt < e else []
                    if g.id != X86_INS_JMP: s.append(q)
                    succ[p] = s; lead |= set(s); todo += s; break
                if g.id in (X86_INS_RET, X86_INS_INT3): succ[p] = []; break
                p = q
        out = {}
        for l in lead:
            if l not in ins: continue
            b = []; p = l
            while p in ins:
                b.append(ins[p])
                if p in succ: s = succ[p]; break
                p += ins[p][3]
                if p in lead: s = [p]; break
            else: s = []
            out[l] = (b, s)
        self.fn[a] = out; return out

    def loops(self, a):
        """{step instruction: (head of the outermost bounded loop, register, step, most steps)} of the bounded loops of a function (21.12). A loop = a jump back to a block at or before
        it; its bound = a counter compared with a constant right before the jump that ends or repeats the loop (add/inc + cmp N), or counted down to zero from a constant (mov N .. sub 1/dec + jns/jne/jg).
        A pointer register stepped in the loop (add R, imm / lea R, [R+imm]) is at most 'most steps' steps past what it held when the loop was entered; an offset only reached beyond is not a use."""
        if a in self.lp: return self.lp[a]
        bl = self.blocks(a); ins = sorted((i for b in bl.values() for i in b[0]), key=lambda i: i[0]); at = {i[0]: k for k, i in enumerate(ins)}
        loops = []
        for l, (b, s) in bl.items():
            if not b: continue
            last = b[-1][0]
            for h in s:
                if h <= last and h in bl: loops.append((h, last + b[-1][3]))
        bound = {}
        for h, end in set(loops):
            body = [i for i in ins if h <= i[0] < end]; best = None
            steps = {}                                                         # registers stepped in this loop: {reg: step}
            for (p, i, ops, sz) in body:
                if ops and ops[0][0] == X86_OP_REG and i == X86_INS_ADD and len(ops) == 2 and ops[1][0] == X86_OP_IMM: steps[ops[0][1]] = ops[1][1] - (1 << 32 if ops[1][1] >> 31 else 0)
            for k, (p, i, ops, sz) in enumerate(body):
                q = k + 1
                while q < len(body) and body[q][1] in KEEPFLAGS: q += 1    # moves and x87 loads/stores between the compare and its jump leave the flags alone
                nxt = body[q] if q < len(body) else None
                if not nxt or nxt[1] not in JCC: continue
                tg = nxt[2][0][1] if nxt[2] and nxt[2][0][0] == X86_OP_IMM else None
                if tg is None or not (tg == h or not h <= tg < end): continue
                if i == X86_INS_CMP and len(ops) == 2 and ops[0][0] == X86_OP_REG and ops[1][0] == X86_OP_IMM and 0 < ops[1][1] <= 100000 and nxt[1] in (X86_INS_JL, X86_INS_JB, X86_INS_JNE, X86_INS_JGE, X86_INS_JAE, X86_INS_JE):
                    c = ops[0][1]
                    ks = [1 if j[1] == X86_INS_INC else j[2][1][1] for j in body if j[2] and j[2][0][0] == X86_OP_REG and j[2][0][1] == c and (j[1] == X86_INS_INC or (j[1] == X86_INS_ADD and j[2][1][0] == X86_OP_IMM and 0 < j[2][1][1] < 0x10000))]
                    if len(ks) == 1:                                           # counted up by k from 0 or more: at most N/k rounds
                        n = -(-ops[1][1] // ks[0]); best = n if best is None else min(best, n)
                    elif not ks:                                               # an index made from a stepped pointer: lea c, [A + S] with S stepped by k (A + S starts at 0 or more)
                        for j in body[:k]:
                            if j[1] == X86_INS_LEA and j[2][0][1] == c and not j[2][1][1][2]:
                                st_ = steps.get(j[2][1][1][0]) or steps.get(j[2][1][1][1])
                                if st_ and st_ > 0: n = -(-ops[1][1] // st_); best = n if best is None else min(best, n)
                if i in (X86_INS_SUB, X86_INS_DEC) and ops[0][0] == X86_OP_REG and (i == X86_INS_DEC or (ops[1][0] == X86_OP_IMM and ops[1][1] == 1)) and nxt[1] in (X86_INS_JNS, X86_INS_JNE, X86_INS_JG) and tg == h:
                    c = ops[0][1]; n = None
                    for q in reversed(ins[:at.get(h, 0)]):
                        if q[1] == X86_INS_MOV and q[2][0][0] == X86_OP_REG and q[2][0][1] == c:
                            if q[2][1][0] == X86_OP_IMM and 0 < q[2][1][1] <= 100000: n = q[2][1][1] + (1 if nxt[1] == X86_INS_JNS else 0)
                            break
                        if any(o[0] == X86_OP_REG and o[1] == c and o[3] & CS_AC_WRITE for o in q[2]) or q[1] in (X86_INS_CALL,): break
                    if n is not None: best = n if best is None else min(best, n)
            bound[h, end] = best
        out = {}
        for p, i, ops, sz in ins:
            if not ops or ops[0][0] != X86_OP_REG or ops[0][1] not in GPR: continue
            r = ops[0][1]
            if i == X86_INS_ADD and ops[1][0] == X86_OP_IMM: st = ops[1][1] - (1 << 32 if ops[1][1] >> 31 else 0)
            elif i == X86_INS_LEA and ops[1][1][0] == r and not ops[1][1][1]: st = ops[1][1][2]
            else: continue
            if st == 0: continue
            chain = sorted((lp for lp in bound if lp[0] <= p < lp[1]), key=lambda lp: lp[1] - lp[0]); most = 1; head = None
            for lp in chain:
                if bound[lp] is None: break
                most *= bound[lp]; head = lp
            if head is not None and len(chain) and chain[0] in bound and bound[chain[0]] is not None: out[p] = (head, r, st, most)
        self.lp[a] = out; return out

class Cut(Exception): pass
class Trace:
    def __init__(self, exe, only=None):
        self.x = exe; self.par = collections.defaultdict(dict); self.ret = {}; self.glob = {}; self.fld = {}; self.callers = collections.defaultdict(set); self.users = collections.defaultdict(set)
        self.todo = collections.deque(); self.inq = set(); self.acc = {}; self.kept = collections.defaultdict(set); self.ctor = {}; self.path = {}; self.seenv = set(); self.why = {}; self.entry = collections.defaultdict(frozenset)
        self.watch = None; self.steps = 0; self.limit = None
    def push(self, f):
        if f in self.x.isfn and f not in self.inq: self.inq.add(f); self.todo.append(f)
    def give(self, f, slot, v, why=None):
        v = frozenset(v)
        if not v or f not in self.x.isfn: return
        o = self.par[f].get(slot, NONE); n = join(o, v)
        if n != o:
            for w in n-o:
                if why is not None and ((f, slot, w) not in self.why or why < self.why[f, slot, w]): self.why[f, slot, w] = why       # the smallest reason: the same in every order
            self.par[f][slot] = n; self.push(f)
    def note(self, store, key, v):
        o = store.get(key, NONE); n = join(o, v)
        if n != o:
            store[key] = n
            for f in self.users[key]: self.push(f)
    def within(self, f, loop, reg, st, most, v):
        if not v or MANYE in v: return v
        E = self.entry[f, loop[0], loop[1], reg]
        if MANYE in E: return v
        ok = collections.defaultdict(set)
        for t, e in E: ok[t].add(e)
        return frozenset((t, d) for t, d in v if any((d - e) % st == 0 and 0 <= (d - e) // st <= most for e in ok.get(t, ())))
    def bounded(self, f, p, v):
        """v (after the step at p) without the offsets a bounded loop cannot reach: (t, d) stays when d = e + k * step, 1 <= k <= most, for an (t, e) that the pointer held at loop entry"""
        lp = self.x.loops(f).get(p)
        if not lp or not v or MANYE in v: return v
        (h, end), reg, st, most = lp; E = self.entry[f, h, end, reg]
        if MANYE in E: return v
        ok = collections.defaultdict(set)
        for t, e in E: ok[t].add(e)
        return frozenset((t, d) for t, d in v if any((d - e) % st == 0 and 1 <= (d - e) // st <= most for e in ok.get(t, ())))
    def run(self):
        while self.todo: f = self.todo.popleft(); self.inq.discard(f); self.one(f)
    def load(self, f, obs, disp):                                            # what a word of a followed object holds
        r = NONE
        for t, d in sorted(obs, key=repr):
            if t == MANYT: continue                                          # a word of one of many objects: its use is reported, what it holds is not followed
            self.users[t, d+disp].add(f); r = join(r, self.fld.get((t, d+disp), NONE) | self.path.get((t, d+disp), NONE))
        return r
    def one(self, f):
        bl = self.x.blocks(f); par = self.par[f]; st = {f: ({X86_REG_ECX: par.get('ecx', NONE), X86_REG_EDX: par.get('edx', NONE)}, 0, {4+4*i: par[i] for i in par if isinstance(i, int)})}
        rec = self.watch is None or f in self.watch                          # the uses are kept only for the watched functions (hit_types: the hit functions)
        wl = [f]; acc = set(); ret = NONE; self.mark = None                  # no limit of visits: a block is visited again only when what reaches it grew, and values only grow
        while wl:
            b = wl.pop()
            if b not in bl: continue
            self.steps += len(bl[b][0])                                     # the instructions followed: the work of a trace
            if self.limit is not None and self.steps > self.limit: raise Cut(f)  # hit_types: a flow cut short sees less than there is, so none of its hits is settled
            regs, sp, mem = st[b]; regs = dict(regs); mem = dict(mem)
            for (p, i, ops, size) in bl[b][0]:
                def slot(m): return sp+m[2] if m[0] == X86_REG_ESP and not m[1] else (regs[X86_REG_EBP][1]+m[2] if isinstance(regs.get(X86_REG_EBP), tuple) and m[0] == X86_REG_EBP and not m[1] else None)
                def val(o):
                    k, v = o[0], o[1]
                    if k == X86_OP_REG: r = regs.get(v, NONE); return r if isinstance(r, frozenset) else NONE
                    if k == X86_OP_MEM and o[2] == 4:
                        s = slot(v)
                        if s is not None: return mem.get(s, NONE)
                        if not v[0] and not v[1]: g = v[2] & 0xFFFFFFFF; self.users[g].add(f); return self.glob.get(g, NONE) if g > 0xFFFF else NONE     # fs:[0] is no global
                        r = regs.get(v[0], NONE)
                        if isinstance(r, frozenset) and not v[1]: return self.load(f, r, v[2])
                    return NONE
                if i != X86_INS_LEA and rec:
                    for o in ops:
                        if o[0] == X86_OP_MEM and slot(o[1]) is None:
                            for rg in (o[1][0], o[1][1]):
                                r = regs.get(rg, NONE)
                                if isinstance(r, frozenset):
                                    for t, d in r: acc.add((t, d+o[1][2], o[2], 'w' if o[3] & CS_AC_WRITE else 'r', p, bool(o[1][1])))
                if i == X86_INS_PUSH: v = val(ops[0]); sp -= 4; mem[sp] = v
                elif i == X86_INS_POP:
                    v = mem.get(sp, NONE); sp += 4
                    if ops[0][0] == X86_OP_REG: regs[ops[0][1]] = v
                elif i == X86_INS_LEAVE:
                    if isinstance(regs.get(X86_REG_EBP), tuple): sp = regs[X86_REG_EBP][1]+4
                    regs[X86_REG_EBP] = NONE
                elif i in (X86_INS_MOV, X86_INS_MOVSS, X86_INS_CMOVE, X86_INS_CMOVNE) and len(ops) == 2:
                    a, c = ops
                    if a[0] == X86_OP_REG and a[1] in GPR:
                        if c[0] == X86_OP_REG and c[1] == X86_REG_ESP: regs[a[1]] = ('sp', sp)
                        elif a[1] == X86_REG_EBP and c[0] == X86_OP_REG and isinstance(regs.get(c[1]), tuple): regs[a[1]] = regs[c[1]]
                        else: regs[a[1]] = join(val(c), regs.get(a[1], NONE) if i != X86_INS_MOV and isinstance(regs.get(a[1], NONE), frozenset) else NONE)
                    elif a[0] == X86_OP_REG and a[1] == X86_REG_ESP and c[0] == X86_OP_REG and isinstance(regs.get(c[1]), tuple): sp = regs[c[1]][1]
                    elif a[0] == X86_OP_MEM and a[2] == 4:
                        v = val(c); s = slot(a[1]); m = a[1]
                        if s is not None: mem[s] = v
                        elif not m[0] and not m[1]:
                            if v and m[2] & 0xFFFFFFFF > 0xFFFF: self.note(self.glob, m[2] & 0xFFFFFFFF, v)
                        else:
                            r = regs.get(m[0], NONE); r = r if isinstance(r, frozenset) else NONE
                            if c[0] == X86_OP_IMM and r and not m[1] and self.x.table(c[1]):                        # a class table: its functions get this object
                                for t, d in r:
                                    if (c[1], t, d+m[2]) in self.seenv: continue
                                    self.seenv.add((c[1], t, d+m[2]))
                                    for g in self.x.table(c[1]): self.give(g, 'ecx', {(t, d+m[2])}, 'table %X' % c[1])
                            if v:
                                if r and not m[1]:
                                    for t, d in r:
                                        if t != MANYT: self.note(self.fld, (t, d+m[2]), v)
                                else:
                                    for t, d in v: self.kept[t, d].add((f, p, m[2]))
                elif i == X86_INS_LEA and ops[0][0] == X86_OP_REG:
                    m = ops[1][1]; s = slot(m); r = regs.get(m[0], NONE)
                    if s is not None and ops[0][1] == X86_REG_ESP: sp = s
                    elif s is not None: regs[ops[0][1]] = NONE
                    else: regs[ops[0][1]] = self.bounded(f, p, shift(r, m[2])) if isinstance(r, frozenset) and not m[1] else NONE
                elif i in (X86_INS_ADD, X86_INS_SUB) and ops[0][0] == X86_OP_REG:
                    if ops[0][1] == X86_REG_ESP:
                        if ops[1][0] == X86_OP_IMM: k = ops[1][1] - (1 << 32 if ops[1][1] >> 31 else 0); sp += k if i == X86_INS_ADD else -k
                    elif ops[0][1] in GPR:
                        r = regs.get(ops[0][1], NONE)
                        if ops[1][0] == X86_OP_IMM and isinstance(r, frozenset):
                            k = ops[1][1] - (1 << 32 if ops[1][1] >> 31 else 0); k = k if i == X86_INS_ADD else -k; regs[ops[0][1]] = self.bounded(f, p, shift(r, k))
                        else: regs[ops[0][1]] = NONE
                elif i == X86_INS_CALL:
                    o = ops[0]; tg = []
                    if o[0] == X86_OP_IMM: tg = [o[1]]
                    args = {'ecx': val((X86_OP_REG, X86_REG_ECX, 4, 0)), 'edx': val((X86_OP_REG, X86_REG_EDX, 4, 0))}
                    for k in range(8): args[k] = mem.get(sp+4*k, NONE)
                    r = NONE
                    for g in tg:
                        self.callers[g].add(f)
                        for k, v in args.items():
                            if v: self.give(g, k, v, '%08X' % p)
                        r = join(r, self.ret.get(g, NONE))
                        if g in self.ctor: r = join(r, self.ctor[g])
                    n = self.x.pops.get(tg[0], 0) if tg else None
                    if n is None:                                             # through a pointer: takes what lies there down to the saved registers; only the pushes since the last call count
                        n = max(0, pushed-sp) if (pushed := self.mark) is not None and pushed >= sp else 0
                    sp += n
                    for q in (X86_REG_EAX, X86_REG_ECX, X86_REG_EDX): regs[q] = NONE
                    regs[X86_REG_EAX] = r; self.mark = sp
                elif i == X86_INS_RET: v = regs.get(X86_REG_EAX, NONE); ret = join(ret, v if isinstance(v, frozenset) else NONE)
                elif i == X86_INS_JMP and ops[0][0] == X86_OP_IMM and ops[0][1] in self.x.isfn and ops[0][1] != f:                                          # a tail call
                    g = ops[0][1]; self.callers[g].add(f)
                    for k in ('ecx', 'edx'): self.give(g, k, val((X86_OP_REG, X86_REG_ECX if k == 'ecx' else X86_REG_EDX, 4, 0)), '%08X' % p)
                    for k in range(8): self.give(g, k, mem.get(sp+4+4*k, NONE), '%08X' % p)
                    ret = join(ret, self.ret.get(g, NONE) | self.ctor.get(g, NONE))
                elif i not in (X86_INS_CMP, X86_INS_TEST) and ops and ops[0][0] == X86_OP_REG and ops[0][1] in GPR and ops[0][3] & CS_AC_WRITE: regs[ops[0][1]] = NONE
                if i in (X86_INS_PUSH,) and self.mark is None: self.mark = sp+4
            for s in bl[b][1]:
                back = {}
                for (h, end), reg, st_, most in self.x.loops(f).values():
                    if s != h or not isinstance(regs.get(reg), frozenset): continue
                    if not h <= b < end: self.entry[f, h, end, reg] = join(self.entry[f, h, end, reg], regs[reg])   # what the pointer holds when the loop is entered
                    else: back[reg] = self.within(f, (h, end), reg, st_, most - 1, regs[reg])   # into the next round: at most most-1 steps; the last step leaves the loop
                if back: regs = {**regs, **back}
                if s not in st: st[s] = (dict(regs), sp, dict(mem)); wl.append(s)
                else:
                    R, S, M = st[s]; ch = False
                    for k, v in regs.items():
                        o = R.get(k, NONE)
                        if isinstance(v, frozenset) and isinstance(o, frozenset) and not v <= o: R[k] = join(o, v); ch = True
                    for k, v in mem.items():
                        o = M.get(k, NONE)
                        if v and not v <= o: M[k] = join(o, v); ch = True
                    if ch: wl.append(s)
        self.acc.setdefault(f, set()).update(acc)                               # what an earlier visit saw stays (in place: a copy per visit was quadratic)
        if not ret <= self.ret.get(f, NONE):
            self.ret[f] = join(self.ret.get(f, NONE), ret)
            for g in self.callers[f]: self.push(g)
    mark = None
