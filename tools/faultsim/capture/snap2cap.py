"""snap2cap.py SNAP EXE RECIPES ROWS OUT.bin [--per N] [--depth D] [--report R.tsv]
Real-state replay (fault sim, 16.12 night, agent 5): start states for rows that have NO flight capture, made from an atomic world snapshot (SNP1,
capture_calls.cpp snapshot=1; reader snapread.py) and written as CAP1 records (heapguard/replay_part.cpp format) -> ORA_CAPTURE as usual, no judge change.

How `this` (ecx) and the arguments are found - only real objects of the snapshot, never made up:
  1. vtables of the exe (.rdata, MSVC RTTI: the word before a vtable points to a CompleteObjectLocator whose type descriptor is '.?AV..'):
     a row in a vtable slot -> its `this` = every live object of the snapshot whose word 0 (or a sub-object word) is that vtable.
  2. otherwise the call sites of the row (E8 rel32 in .text): the caller is disassembled from its start (recipes F lines) to the call, linearly, and every
     register / pushed word gets an expression: THIS (the caller's ecx at entry) | [global] | const | expr + off | [expr + off]. ecx and the pushes of the
     call then are such expressions; THIS is resolved by the caller's own class (step 1) or, again, by ITS callers (depth --depth, default 3).
  3. an expression is evaluated on the snapshot: [global] = the real word, THIS + off / [THIS + off] on every real object of the caller's class.
     A state is kept only when ecx is a readable non-image address (for thiscall rows) and pointer arguments the dict reads are readable.
Objects: everything ecx / the pointer arguments point to, 2 levels deep, 512 bytes each, 64 at most (as fs_dump), read from the snapshot.
Registers other than ecx are 0, x87 cw 0x007F (the game thread, PC24, as the flight captures), stack word 0 = the call site's return address.
Per row at most --per records (default 8), spread over different objects. --report: one line per row: va, how (vtable|site), records, why not.
Globals are NOT replayed (the judge keeps its made-up globals): a row whose behaviour depends on a global beyond ecx/arguments still sees made-up ones."""
import struct, sys, os, bisect, collections, argparse
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
from snapread import Snap
import capstone
from capstone import x86

IMG_LO, IMG_HI = 0x400000, 0x1270000

class PE:
    def __init__(s, path):
        B = open(path, 'rb').read(); s.B = B; pe = struct.unpack_from('<I', B, 0x3C)[0]; ns = struct.unpack_from('<H', B, pe + 6)[0]; oh = struct.unpack_from('<H', B, pe + 20)[0]
        s.base = struct.unpack_from('<I', B, pe + 24 + 28)[0]; s.S = []
        for i in range(ns):
            nm, vs, va, rs, ro = struct.unpack_from('<8sIIII', B, pe + 24 + oh + 40 * i); ch = struct.unpack_from('<I', B, pe + 24 + oh + 40 * i + 36)[0]
            s.S.append((nm.rstrip(b'\0').decode('latin1'), s.base + va, max(vs, rs), ro, rs, ch))
    def sec(s, name): return [x for x in s.S if x[0] == name]
    def rd(s, va, n):
        for nm, sva, sz, ro, rs, ch in s.S:
            if sva <= va < sva + sz: o = va - sva; return s.B[ro + o: ro + min(o + n, rs)] if o < rs else b''
        return b''

def load_recipes(path):          # F lines (split on ' ': [1] va [3] nargs [4] inputs [8] class id [10] own fields [13] globals [14] callees [-1] name), K classes
    F = {}; K = {}
    for l in open(path, encoding='latin1'):
        if l.startswith('F '):
            t = l.split(' ')
            try: F[int(t[1], 16)] = t
            except ValueError: pass
        elif l.startswith('K '):
            t = l.split(' ')
            try: K[int(t[1])] = (int(t[2], 16), t[3])
            except (ValueError, IndexError): pass
    F[-1] = K; return F

class World:
    def __init__(s, snap, pe, rec):
        s.S, s.pe, s.rec = snap, pe, rec; s.K = rec.pop(-1, {}); s.starts = sorted(rec); s._vt = None; s._sites = None; s._objs = None; s.md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); s.md.detail = True
        t = [x for x in pe.S if x[0] == '.text'] or [x for x in pe.S if x[5] & 0x20000000][:1]; s.text = (t[0][1], t[0][1] + t[0][2])
    def u32(s, a):
        try: return s.S.u32(a)
        except KeyError: return None
    def readable(s, a, n=4):
        try: s.S.read(a, n); return True
        except KeyError: return False
    # ---- 1. vtables: RTTI names where the exe has them (few: 144 of the game's classes), else every .rdata table of function starts whose address the
    # code writes as an immediate (mov [reg+off], imm32 in constructors: C7 /0 id): the slots run while the words are function starts of recipes.txt
    def vtables(s):
        if s._vt is not None: return s._vt
        s._vt = {}; s.slot = collections.defaultdict(list); s.vtname = {}; fs = set(s.starts)
        ro = [x for x in s.pe.S if x[0] == '.rdata']; lo, hi = s.text; T = s.pe.rd(lo, hi - lo)
        cand = set()
        for nm, sva, sz, roff, rs, ch in ro:
            for k in range(len(T) - 6):
                if T[k] == 0xC7 and (T[k + 1] & 0x38) == 0:          # mov r/m32, imm32: imm at the end of the instruction (mod/rm + sib + disp)
                    md_, rm = T[k + 1] >> 6, T[k + 1] & 7; ln = 2 + (1 if rm == 4 and md_ != 3 else 0) + (1 if md_ == 1 else 4 if md_ == 2 or (md_ == 0 and rm == 5) else 0)
                    if k + ln + 4 <= len(T):
                        v = struct.unpack_from('<I', T, k + ln)[0]
                        if sva <= v < sva + sz and not (v & 3): cand.add(v)
        for v in cand:
            if struct.unpack_from('<I', s.pe.rd(v - 4, 4) or b'\0\0\0\0')[0] in fs: continue      # an interior view of a longer table (a sub-object's part of one vtable): not a start
            slots = []
            for i in range(512):
                w = struct.unpack_from('<I', s.pe.rd(v + 4 * i, 4) or b'\0\0\0\0')[0]
                if w not in fs: break
                slots.append(w)
            if not slots: continue
            col = struct.unpack_from('<I', s.pe.rd(v - 4, 4) or b'\0\0\0\0')[0]; name = ''
            c = s.pe.rd(col, 20)
            if len(c) == 20 and struct.unpack('<5I', c)[0] == 0:
                nb = s.pe.rd(struct.unpack('<5I', c)[3] + 8, 120).split(b'\0')[0]
                if nb.startswith(b'.?A'): name = nb.decode('latin1')
            s._vt[v] = (name, 0, slots); s.vtname[v] = name or 'vt_%X' % v
            for i, w in enumerate(slots): s.slot[w].append((v, i))
        return s._vt
    # ---- live objects of the snapshot whose word is vtable v (heap only)
    def objects_of(s, v):
        if s._objs is None:
            s._objs = collections.defaultdict(list); vt = s.vtables(); want = set(vt) | {k[0] for k in s.K.values() if k[0]}
            for b, n, p, off in s.S.R:
                if IMG_LO <= b < IMG_HI: continue
                s.S.f.seek(off); blob = s.S.f.read(n)
                for i, (w,) in enumerate(struct.iter_unpack('<I', blob[:n & ~3])):
                    if w in want: s._objs[w].append(b + 4 * i)
        return s._objs.get(v, [])
    # ---- 2. call sites
    def sites(s, va):
        if s._sites is None:
            s._sites = collections.defaultdict(list); lo, hi = s.text; B = s.pe.rd(lo, hi - lo); fs = set(s.starts); i = B.find(b'\xE8')
            while i >= 0 and i + 5 <= len(B):
                t = (lo + i + 5 + struct.unpack_from('<i', B, i + 1)[0]) & 0xFFFFFFFF
                if t in fs: s._sites[t].append(lo + i)
                i = B.find(b'\xE8', i + 1)
        return s._sites.get(va, [])
    def func_of(s, a):
        i = bisect.bisect_right(s.starts, a) - 1; return s.starts[i] if i >= 0 else None
    # symbolic run of the caller from its start to the call: returns (ecx expr, [arg1 expr, arg2 ...]) or None
    def at_call(s, f, site):
        if site - f > 0x4000: return None
        code = s.pe.rd(f, site - f + 5); R = {'ecx': ('T',)}; push = []
        RN = {x86.X86_REG_EAX: 'eax', x86.X86_REG_ECX: 'ecx', x86.X86_REG_EDX: 'edx', x86.X86_REG_EBX: 'ebx', x86.X86_REG_ESI: 'esi', x86.X86_REG_EDI: 'edi', x86.X86_REG_EBP: 'ebp', x86.X86_REG_ESP: 'esp'}
        def opval(op):
            if op.type == x86.X86_OP_REG: return R.get(RN.get(op.reg))
            if op.type == x86.X86_OP_IMM: return ('c', op.imm & 0xFFFFFFFF)
            if op.type == x86.X86_OP_MEM:
                m = op.mem
                if m.index != 0: return None
                if m.base == 0: return ('L', ('g', m.disp & 0xFFFFFFFF))
                b = R.get(RN.get(m.base))
                return ('L', ('+', b, m.disp)) if b else None
            return None
        for ins in s.md.disasm(code, f):
            if ins.address == site: return (R.get('ecx'), list(reversed(push)), dict(R))
            if ins.address > site: return None
            mn = ins.mnemonic; ops = ins.operands
            if mn == 'call': R = {k: v for k, v in R.items() if k not in ('eax', 'ecx', 'edx')}; push = []; continue
            if mn == 'push' and ops: push.append(opval(ops[0])); continue
            if mn == 'pop' and ops and ops[0].type == x86.X86_OP_REG: push and push.pop(); R.pop(RN.get(ops[0].reg), None); continue
            if mn == 'add' and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[0].reg == x86.X86_REG_ESP: push = push[:max(0, len(push) - (ops[1].imm // 4 if ops[1].type == x86.X86_OP_IMM else 99))]; continue
            if mn == 'sub' and len(ops) == 2 and ops[0].type == x86.X86_OP_REG and ops[0].reg == x86.X86_REG_ESP: continue
            if not ops or ops[0].type != x86.X86_OP_REG: continue
            dst = RN.get(ops[0].reg)
            if dst is None:   # sub-register write (cl, cx ..): the full register is unknown
                for k in list(R):
                    if ins.reg_name(ops[0].reg)[-1:] in 'lhx' and k[1] == ins.reg_name(ops[0].reg)[0]: R.pop(k, None)
                continue
            if mn == 'mov' and len(ops) == 2: v = opval(ops[1])
            elif mn == 'lea' and len(ops) == 2 and ops[1].type == x86.X86_OP_MEM and ops[1].mem.index == 0 and ops[1].mem.base:
                b = R.get(RN.get(ops[1].mem.base)); v = ('+', b, ops[1].mem.disp) if b else None
            elif mn in ('xor', 'sub') and len(ops) == 2 and ops[1].type == x86.X86_OP_REG and ops[1].reg == ops[0].reg: v = ('c', 0)
            elif mn == 'add' and len(ops) == 2 and ops[1].type == x86.X86_OP_IMM and R.get(dst): v = ('+', R[dst], ops[1].imm)
            elif mn in ('cmp', 'test', 'push'): continue
            else: v = None
            if v is None: R.pop(dst, None)
            else: R[dst] = v
        return None
    # ---- 3. evaluation on the snapshot
    def ev(s, e, this):
        if e is None: return None
        k = e[0]
        if k == 'T': return this
        if k == 'c': return e[1]
        if k == 'g': return e[1]
        if k == '+':
            b = s.ev(e[1], this); return None if b is None else (b + e[2]) & 0xFFFFFFFF
        if k == 'L':
            a = s.ev(e[1], this); return None if a is None else s.u32(a)
        return None
    def uses_this(s, e):
        return e is not None and (e[0] == 'T' or (e[0] in ('+', 'L') and s.uses_this(e[1])))
    # candidate `this` values for function f (real objects), depth-limited
    def thises(s, f, depth, cap=64, seen=None):
        seen = seen or set()
        if f in seen: return [], 'loop'
        seen = seen | {f}; vt = s.vtables()
        if f in s.slot:
            out = []
            for v, i in s.slot[f]:
                out += s.objects_of(v)
                if len(out) >= cap * 4: break
            if out: return out, 'vtable'
        out = s.by_class(f)
        if out: return out, 'class'
        if depth <= 0: return [], 'depth'
        out = []; how = 'no site'
        for site in s.sites(f)[:40]:
            c = s.func_of(site)
            if c is None: continue
            r = s.at_call(c, site)
            if not r or r[0] is None: continue
            e = r[0]
            if s.uses_this(e):
                base, h = s.thises(c, depth - 1, cap, seen)
                for t in base[:cap * 4]:
                    x = s.ev(e, t)
                    if x and s.heapaddr(x): out.append(x)
                how = 'site<' + h
            else:
                x = s.ev(e, None)
                if x and s.heapaddr(x): out.append(x); how = 'site:global'
            if len(out) >= cap * 4: break
        return out, how
    # ---- 1b. the class by the row's name (recipes: BSP_<Class>_<Method>): objects of every vtable that has a slot of that class (derived classes too),
    # kept when the row's own `this` fields fit (pointer fields 0 or readable, floats finite and < 1e7, the object readable up to its last field)
    @staticmethod
    def cls(name):
        n = name.strip(); n = n[4:] if n.startswith('BSP_') else n; return n.split('_', 1)[0] if '_' in n else None
    def by_class(s, f):
        if not hasattr(s, '_cv'):
            s._cv = collections.defaultdict(set); s._cvn = collections.Counter()
            for v, (nm, off, slots) in s.vtables().items():
                for w in slots:
                    t = s.rec.get(w)
                    c = s.cls(t[-1]) if t else None
                    if c and not c.startswith('Lua') and c not in ('Unknown', 'Fn', 'Sub', 'Func', 'Thunk'): s._cvn[(c, v)] += 1
            for (c, v), n in s._cvn.items():          # the class owns at least 2 slots of the table, or the most named ones: a base-class name in a derived table is not enough
                top = max((m for (c2, v2), m in s._cvn.items() if v2 == v), default=0)
                if n >= 2 or n == top: s._cv[c].add(v)
        t = s.rec.get(f); c = s.cls(t[-1]) if t else None
        k = s.K.get(int(t[8])) if t and len(t) > 8 and t[8].lstrip('-').isdigit() else None
        own = s.own(f)
        if k and k[0]:                       # recipes.txt K line: the class of `this` with its vtable
            out = [o for o in s.objects_of(k[0]) if s.fits(o, own)][:512]
            if out: return out
        if k: c = k[1]
        if not c or c not in s._cv: return []
        own = s.own(f); out = []
        for v in sorted(s._cv[c]):
            for o in s.objects_of(v):
                if s.fits(o, own): out.append(o)
                if len(out) >= 512: return out
        return out
    def own(s, f):
        t = s.rec.get(f); r = []
        if not t or len(t) < 11 or t[10] == '-': return r
        for x in t[10].split(','):
            x = x[:-1] if len(x) > 2 and x.endswith('w') and x[-2] in 'pfdbwi' else x
            try: r.append((int(x[:-1], 16), x[-1]))
            except ValueError: pass
        return r
    def fits(s, o, own):
        top = max([a for a, _ in own] + [0]) + 4
        if not s.readable(o, top): return False
        for a, k in own:
            w = s.u32(o + a)
            if k == 'p' and w and not (s.readable(w) and not (w & 3)): return False
            if k == 'f':
                x = struct.unpack('<f', struct.pack('<I', w))[0]
                if x != x or abs(x) > 1e7: return False
        return True
    def heapaddr(s, a): return a >= 0x10000 and not (a & 3) and not (IMG_LO <= a < IMG_HI) and s.readable(a, 16)
    # states (ecx, args, return address) for row va
    def states(s, va, nargs, need_ecx, depth, per, regs=()):
        # regs: the row's register inputs other than ecx (recipes inputs column, e.g. eax,edi / edx,esi): only a call site can give them
        st = []; why = ''; s.vtables()
        if need_ecx and not regs and (va in s.slot or s.by_class(va)):
            T, how = s.thises(va, depth); A = [0] * nargs; ret = 0
            for site in s.sites(va)[:60]:          # arguments: the first call site whose pushes need no `this` (constants, globals)
                c = s.func_of(site); r = s.at_call(c, site) if c else None
                if not r: continue
                av = [s.ev(a, None) if not s.uses_this(a) else None for a in (r[1] + [None] * nargs)[:nargs]]
                if all(v is not None for v in av): A = av; ret = site + 5; break
            for t in T: st.append(({'ecx': t}, A, ret))
            why = how
        if not st:
            for site in s.sites(va)[:60]:
                c = s.func_of(site); r = s.at_call(c, site) if c else None
                if not r: continue
                ecx_e, args, RR = r; args = (args + [None] * nargs)[:nargs]; RE = {g: RR.get(g) for g in regs}
                if any(e is None for e in RE.values()): continue
                bases = [None]
                if (need_ecx and s.uses_this(ecx_e)) or any(s.uses_this(a) for a in args) or any(s.uses_this(e) for e in RE.values()):
                    bases, h = s.thises(c, depth - 1); why = 'site<' + h
                for t in bases[:per * 8]:
                    ecx = s.ev(ecx_e, t) if need_ecx else 0
                    if need_ecx and not (ecx and s.heapaddr(ecx)): continue
                    av = [s.ev(a, t) for a in args]; rv = {g: s.ev(e, t) for g, e in RE.items()}
                    if any(v is None for v in av) or any(v is None for v in rv.values()): continue
                    rv['ecx'] = ecx; st.append((rv, av, site + 5))
                    if len(st) >= per * 8: break
                if len(st) >= per * 8: break
            why = why or ('no site' if not s.sites(va) else 'no resolvable state')
        # spread: distinct ecx first
        seen = set(); out = []
        for x in st:
            k = (tuple(sorted(x[0].items())), tuple(x[1]))
            if k in seen: continue
            seen.add(k); out.append(x)
        step = max(1, len(out) // per); out = out[::step][:per]
        return out, why
    # the globals the row and its callees (2 levels, 150 functions) follow (recipes: globals column): written in place by the replay (o4fs16+)
    def globals_of(s, va):
        G = set(); w = [(va, 0)]; seen = {va}
        for f, d in w:
            t = s.rec.get(f)
            if not t or len(t) < 15: continue
            if t[13] != '-':
                for part in t[13].split(';'):
                    try: G.add(int(part.split(':')[0], 16) & ~3)
                    except ValueError: pass
            if d < 2 and t[14] != '-':
                for c in t[14].split(','):
                    try: c = int(c, 16)
                    except ValueError: continue
                    if c not in seen and len(seen) < 150: seen.add(c); w.append((c, d + 1))
        return sorted(g for g in G if 0xE08000 <= g < IMG_HI and s.readable(g))
    def record(s, va, rg, args, ret, nobj=None, size=512, depth=None):
        nobj = nobj or s.nobj; depth = depth if depth is not None else s.odepth; ecx = rg.get('ecx') or 0
        regs = [rg.get(k) or 0 for k in ('eax', 'ecx', 'edx', 'ebx')] + [0x0019F000] + [rg.get(k) or 0 for k in ('ebp', 'esi', 'edi')]; stk = [ret] + [a & 0xFFFFFFFF for a in args]; stk += [0] * (32 - len(stk))
        if s.noobj: nobj = 0                  # --noobj: the judge runs with --dump of the same snapshot (snap2mdmp.py): every pointer is real memory already
        GL = [] if s.noobj else [(g, 4, s.S.read(g, 4)) for g in s.globals_of(va)]
        L = []; todo = [v for v in regs if v] + list(args) + [s.u32(g) for g, _, _ in GL]
        for lv in range(depth + 1):
            nx = []
            for p in todo:
                if len(L) >= nobj or p is None or p < 0x10000 or (p & 3) or IMG_LO <= p < IMG_HI or not s.readable(p, size): continue
                if any(a <= p < a + n for a, n, _ in L): continue
                b = s.S.read(p, size); L.append((p, size, b)); nx += [w for (w,) in struct.iter_unpack('<I', b)]
            todo = nx
        out = struct.pack('<III', 0x31504143, va, 1) + struct.pack('<8I', *regs) + struct.pack('<HH', 0x007F, len(L)) + struct.pack('<32I', *stk[:32])
        out = out[:12 + 32 + 2] + struct.pack('<H', len(L) + len(GL)) + out[12 + 32 + 4:]
        for a, n, b in L + GL: out += struct.pack('<II', a, n) + b
        return out, len(L)

def main():
    ap = argparse.ArgumentParser(); ap.add_argument('snap'); ap.add_argument('exe'); ap.add_argument('recipes'); ap.add_argument('rows'); ap.add_argument('out')
    ap.add_argument('--per', type=int, default=8); ap.add_argument('--objs', type=int, default=400); ap.add_argument('--odepth', type=int, default=4); ap.add_argument('--depth', type=int, default=3); ap.add_argument('--report'); ap.add_argument('--noobj', action='store_true')
    a = ap.parse_args()
    S = Snap(a.snap); pe = PE(a.exe); rec = load_recipes(a.recipes); W = World(S, pe, rec); W.nobj = a.objs; W.odepth = a.odepth; W.noobj = a.noobj
    rows = [int(l.split()[0], 16) for l in open(a.rows) if l.strip() and not l.startswith('#')]
    rep = open(a.report, 'w') if a.report else None; n_rec = 0
    with open(a.out, 'wb') as o:
        for va in rows:
            t = rec.get(va)
            if not t: rep and rep.write('%08X\tnone\t0\tno recipe\n' % va); continue
            nargs = int(t[3]) if t[3].isdigit() else 0; need_ecx = 'ecx' in t[4]
            if len(t) > 14 and 'B66C00' in t[14].split(','):          # a script binding: ecx = the lua_State, its arguments = values on the script stack; a snapshot has no call frame for it
                rep and rep.write('%08X\tlua\t0\t%s\t\n' % (va, t[-1].strip())); continue
            regs = [g for g in t[4].split(',') if g in ('eax', 'edx', 'ebx', 'esi', 'edi', 'ebp')]
            st, why = W.states(va, nargs, need_ecx, a.depth, a.per, regs)
            pa = set()
            if len(t) > 12 and t[12] != '-':
                for part in t[12].split(';'):
                    k = part.split(':')[0]
                    if k.isdigit(): pa.add(int(k))
            st = [x for x in st if all(i - 1 < len(x[1]) and W.heapaddr(x[1][i - 1]) for i in pa)]
            for rg, av, ret in st:
                b, no = W.record(va, rg, av, ret); o.write(b); n_rec += 1
            rep and rep.write('%08X\t%s\t%d\t%s\t%s\n' % (va, why, len(st), t[-1].strip(), ' '.join('%08X' % (x[0].get('ecx') or 0) for x in st[:4])))
            rep and rep.flush()
    print('%d rows, %d records -> %s' % (len(rows), n_rec, a.out))

if __name__ == '__main__': main()
