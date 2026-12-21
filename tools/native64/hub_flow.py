"""hub_flow.py - which machine code touches which object: types flow through the whole exe from known places (class tables, constructors, fixed pointers) over
registers, stack places, call arguments, answers, object fields and fixed words, until nothing new comes up.
   python -B tools/native64/hub_flow.py            writes out/hub/uses.tsv: CLASS OFFSET BYTES r|w|rw|a FUNCTION INSTRUCTION (one line per use whose object is known)
                                                   and out/hub/open.tsv: the same for displacements of 0x40 and more whose object is not known
What it cannot see: an object that comes out of a container node or through a computed address. Such a use is in open.tsv, never silently lost.
A class is named by its first class table (an object without one: by its constructor)."""
import collections, os, struct, sys
sys.path.insert(0, os.path.dirname(os.path.abspath(__file__)))
import hub_decode
ROOT = hub_decode.ROOT
NEW = {0xBF681B}                                   # operator new(bytes)
GAME = 0x4DDB90; THE_GAME = 0xE188A8              # the Game object and the fixed word that points to it
ROOTS = {'Entity': 0x925CE0, 'GameEntity': 0x928630, 'Unit': 0x81ED40, 'World': 0x4CB030, 'Game': GAME}
SAVED = ('ebx', 'esi', 'edi', 'ebp'); GONE = ('eax', 'ecx', 'edx')
MOST = 6                                           # a value that may be more kinds of object than this is a helper's argument: it says nothing
LOW = {'al': 'eax', 'ah': 'eax', 'ax': 'eax', 'bl': 'ebx', 'bh': 'ebx', 'bx': 'ebx', 'cl': 'ecx', 'ch': 'ecx', 'cx': 'ecx', 'dl': 'edx', 'dh': 'edx', 'dx': 'edx', 'si': 'esi', 'di': 'edi', 'bp': 'ebp'}
NONE = frozenset()

class Flow:
    def __init__(self):
        self.data, self.fn, raw = hub_decode.load()
        self.secs = {n: (va, b) for n, va, b in hub_decode.sections(self.data)}
        called = {x[2][0][1] for e, c in raw.values() for x in c if x[1] == 'call' and x[2] and x[2][0][0] == 'i'}
        self.code = {}
        for a, (e, c) in raw.items():              # a call into the middle of a part starts a function of its own
            at = 0
            for i in range(1, len(c)):
                if c[i][0] in called: self.code[c[at][0]] = c[at:i]; at = i
            self.code[c[at][0]] = c[at:]
        self.next = {}
        order = sorted(self.code)
        for a, b in zip(order, order[1:]): self.next[a] = b
        self.tables(); self.pops = self.popped()
    def dword(self, va):
        for va0, b in (self.secs['.rdata'], self.secs['.data']):
            if va0 <= va and va + 4 <= va0 + len(b): return struct.unpack_from('<I', b, va - va0)[0]
        return None
    def tables(self):
        """every class table that code writes into an object: address -> its functions"""
        used = {o[1] for c in self.code.values() for x in c if x[1] == 'mov' and x[2][0][0] == 'm' for o in x[2][1:] if o[0] == 'i'}
        self.table = {}
        for t in sorted(used):
            f = []
            while self.dword(t + 4 * len(f)) in self.code and (not f or t + 4 * len(f) not in used): f.append(self.dword(t + 4 * len(f)))
            if f: self.table[t] = f
    def popped(self):
        pops = {}
        for a, c in self.code.items():
            for x in c:
                if x[1] == 'ret': pops[a] = x[2][0][1] if x[2] else 0; break
        for _ in range(3):
            for a, c in self.code.items():
                if a in pops: continue
                x = c[-1]
                if x[1] == 'jmp' and x[2] and x[2][0][0] == 'i' and x[2][0][1] in pops: pops[a] = pops[x[2][0][1]]
                elif self.next.get(a) in pops and x[1] not in ('jmp', 'ret'): pops[a] = pops[self.next[a]]
        return pops

    # ---- what is known so far
    def start(self):
        self.entry = collections.defaultdict(lambda: collections.defaultdict(set))   # function -> register or stack place -> objects (class, offset)
        self.answer = collections.defaultdict(set); self.field = collections.defaultdict(set)
        self.askers = collections.defaultdict(set); self.callers = collections.defaultdict(set)
        self.parent = {}; self.of_table = {}; self.seen_tables = collections.defaultdict(set); self.helper = set(); self.size = {}; self.game = GAME; self.fixed = set()
        self.dirty = set(self.code)
    def add(self, where, key, values, wake):
        have = where[key]
        if len(have) > MOST: return
        new = {v for v in values if v not in have and not any((k, v[1]) in have for k in self.family(v[0])[1:])}
        if not new: return
        have |= new
        if len(have) > MOST:                       # many kinds of one family: they count as what they have in common
            by = collections.defaultdict(set)
            for cl, off in have: by[off].add(cl)
            tops = {(self.common(cls), off) for off, cls in by.items()}
            have.clear(); have |= tops if len(tops) <= MOST and all(t for t, _ in tops) else {('?', i) for i in range(MOST + 1)}
        self.dirty |= wake() if callable(wake) else wake
    def known(self, s): return NONE if len(s) > MOST else frozenset(s)

    def walk(self, a, out=None):
        c = self.code[a]; entry = self.entry[a]
        regs = {r: self.known(v) for r, v in entry.items() if isinstance(r, str)}
        stack = {p: self.known(v) for p, v in entry.items() if isinstance(p, int)}
        esp = 0; frame = None; consts = {}; waiting = {}; alive = True; pushed = []
        inside = {x[0] for x in c}; alloc = {}
        def objects(r): return regs.get(r, NONE)
        def place(o):                              # a stack place of [esp+x] / [ebp+x], else None
            if o[1] == 'esp' and not o[2]: return esp + o[4]
            if o[1] == 'ebp' and frame is not None and not o[2]: return frame + o[4]
            return None
        def asked(o):
            p = place(o)
            if p is not None: return stack.get(p, NONE) if o[5] == 4 else NONE
            if o[1] is None and o[2] is None:
                self.askers[('g', o[4])].add(a); return self.known(self.field[('g', o[4])]) | (frozenset([(self.game, 0)]) if o[4] == THE_GAME else NONE)
            got = set()
            for cl, off in objects(o[1]) if o[1] else NONE:
                for k in self.family(cl):
                    self.askers[(k, off + o[4])].add(a); got |= self.known(self.field[(k, off + o[4])])
            return frozenset(got) if len(got) <= MOST else NONE
        def keep(o, v):
            p = place(o)
            if p is not None: stack[p] = v; return
            if not v: return
            if o[1] is None and o[2] is None: self.add(self.field, ('g', o[4]), v, lambda: self.askers[('g', o[4])]); return
            for cl, off in objects(o[1]) if o[1] else NONE: self.add(self.field, (cl, off + o[4]), v, lambda: self.askers[(cl, off + o[4])])
        for i, (va, m, ops) in enumerate(c):
            if va in waiting:
                r2, s2, e2, f2, k2 = waiting.pop(va)
                if not alive: regs, stack, esp, frame, consts = dict(r2), dict(s2), e2, f2, dict(k2)
                else:
                    for r in set(regs) | set(r2): regs[r] = objects(r) | r2.get(r, NONE)
                    for p in set(stack) | set(s2): stack[p] = stack.get(p, NONE) | s2.get(p, NONE)
                    consts = {r: v for r, v in consts.items() if k2.get(r) == v}
                alive = True
            elif not alive: regs, stack, consts, alive = {}, dict(stack), {}, True   # behind a jump back: what the stack held is still the best guess
            for o in ops:
                if o[0] != 'm' or m == 'nop': continue
                if out is not None and place(o) is None and o[1] is not None:
                    s = objects(o[1])
                    if s:
                        for cl, off in s: out[0].append((cl, off + o[4], o[5], o[6] + ('x' if o[2] else ''), a, va))
                    elif o[1] not in ('esp', 'ebp') or frame is None:
                        if o[4] >= 0x40: out[1].append((o[4], o[5], o[6], a, va))
            d = ops[0] if ops else None
            if m == 'mov':
                s = ops[1]; v = NONE
                if s[0] == 'r': v = objects(s[1]) if s[2] == 4 else NONE
                elif s[0] == 'm': v = asked(s)
                if d[0] == 'r':
                    r = LOW.get(d[1], d[1])
                    if d[1] == 'ebp' and s[0] == 'r' and s[1] == 'esp': frame = esp; regs.pop('ebp', None)
                    elif d[1] == 'esp' and s[0] == 'r' and s[1] == 'ebp' and frame is not None: esp = frame
                    else:
                        if r == 'ebp': frame = None
                        regs[r] = v; consts.pop(r, None); alloc.pop(r, None)
                        if s[0] == 'i': consts[r] = s[1]
                        elif s[0] == 'r' and s[1] in consts: consts[r] = consts[s[1]]
                        if s[0] == 'r' and s[1] in alloc: alloc[r] = alloc[s[1]]
                else:
                    if s[0] == 'i' and s[1] in self.table and d[5] == 4 and d[1]: self.class_table(a, objects(d[1]), d[4], s[1])
                    if d[5] == 4: keep(d, v)
            elif m == 'lea':
                s = ops[1]; p = place(s); regs[d[1]] = frozenset((cl, off + s[4]) for cl, off in objects(s[1])) if s[1] and not s[2] and p is None else NONE
                consts.pop(d[1], None)
                if d[1] == 'esp' and s[1] == 'esp' and not s[2]: esp += s[4]; regs.pop('esp', None)
                elif d[1] == 'esp' and s[1] == 'ebp' and frame is not None: esp = frame + s[4]; regs.pop('esp', None)
                elif d[1] == 'ebp': frame = None
            elif m == 'push':
                esp -= 4; stack[esp] = objects(d[1]) if d[0] == 'r' else asked(d) if d[0] == 'm' else NONE
                pushed.append((esp, consts.get(d[1]) if d[0] == 'r' else d[1] if d[0] == 'i' else None))
            elif m == 'pop':
                if d[0] == 'r':
                    regs[d[1]] = stack.get(esp, NONE)
                    if d[1] == 'ebp': frame = None
                    consts.pop(d[1], None)
                esp += 4
            elif m == 'leave':
                if frame is not None: esp = frame + 4; frame = None
            elif m in ('add', 'sub') and d[0] == 'r':
                s = ops[1]; k = s[1] if s[0] == 'i' else consts.get(s[1]) if s[0] == 'r' else None
                if k is not None and k >= 1 << 31: k -= 1 << 32
                if m == 'sub' and k is not None: k = -k
                if d[1] == 'esp':
                    if k is not None: esp += k
                elif k is None: regs[d[1]] = NONE if not (m == 'add' and s[0] == 'r' and objects(s[1])) else objects(s[1])
                else: regs[d[1]] = frozenset((cl, off + k) for cl, off in objects(d[1]))
                consts.pop(d[1], None)
            elif m in ('call', 'jmp') or m[0] == 'j' or m.startswith('loop'):
                to = d[1] if d and d[0] == 'i' else None
                if m == 'call' or (m == 'jmp' and to is not None and to not in inside):
                    tail = m == 'jmp'
                    if to in self.code: pops = self.pops.get(to, 0)
                    else:                          # through a class table: the arguments pushed since the last call go, as a class method or an import pops them
                        after = c[i + 1] if i + 1 < len(c) else None
                        pops = 0 if after and after[1] == 'add' and after[2][0][1:2] == ('esp',) else 4 * len(pushed)
                        later = [x for x in pushed if x[0] >= esp]; pops = min(pops, 4 * len(later))
                    got = NONE
                    if to in self.code:
                        self.callers[to].add(a); args = {}
                        if to not in NEW:
                            for r in GONE + (SAVED if tail else ()):
                                if objects(r): args[r] = objects(r)
                            for k in range(12):
                                v = stack.get(esp + 4 * k + (4 if tail else 0), NONE)
                                if v: args[4 * k + 4] = v
                            for k, v in args.items():
                                if k != 'ecx' or to not in self.fixed: self.add(self.entry[to], k, v, {to})
                        got = self.known(self.answer[to])
                        this = objects('ecx')
                        if this and to in (self.born if hasattr(self, 'born') else ()): pass
                        if out is None and len(this) == 1:
                            (cl, off), = this
                            if off == 0 and cl == a: self.calls_base.setdefault(a, []).append(to)
                    elif d and d[0] in 'rm' and out is None: self.by_table(d, regs, stack, esp, objects, a)
                    if tail:
                        self.add(self.answer, a, got, lambda: self.callers[a]); alive = False; continue
                    esp += pops; pushed = [x for x in pushed if x[0] >= esp + 0 and False]
                    for r in GONE: regs.pop(r, None); consts.pop(r, None); alloc.pop(r, None)
                    for p in [p for p in stack if p < esp]: del stack[p]
                    regs['eax'] = got
                else:
                    if to is not None and to in inside and to > va:
                        if to in waiting:
                            r2, s2, e2, f2, k2 = waiting[to]
                            for r, v in regs.items(): r2[r] = r2.get(r, NONE) | v
                            for p, v in stack.items(): s2[p] = s2.get(p, NONE) | v
                            waiting[to] = (r2, s2, e2, f2, {r: v for r, v in k2.items() if consts.get(r) == v})
                        else: waiting[to] = (dict(regs), dict(stack), esp, frame, dict(consts))
                    if m == 'jmp': alive = False
            elif m == 'ret':
                self.add(self.answer, a, objects('eax'), lambda: self.callers[a]); alive = False
                if out is not None and esp != 0: self.uneven.add(a)
            elif m == 'xchg' and ops[0][0] == ops[1][0] == 'r': regs[ops[0][1]], regs[ops[1][1]] = objects(ops[1][1]), objects(ops[0][1])
            elif m in ('cmp', 'test', 'nop') or m[0] == 'f' or not d: pass
            elif d[0] == 'r':
                r = LOW.get(d[1], d[1])
                if m == 'and' and r == 'esp': pass
                elif m == 'cmove' or m == 'cmovne': regs[r] = objects(r) | (objects(ops[1][1]) if ops[1][0] == 'r' else asked(ops[1]))
                elif m not in ('or',) or ops[1][0] != 'i': regs[r] = NONE
                if m == 'xor' and ops[1] == d: consts[r] = 0
                else: consts.pop(r, None)
            for r in [r for r, v in regs.items() if v and len(v) > MOST]: regs[r] = NONE
        if alive and a in self.next and c[-1][1] not in ('ret', 'jmp', 'int3'):    # runs on into the next part
            b = self.next[a]
            for r, v in regs.items():
                if v: self.add(self.entry[b], r, v, {b})
            self.callers[b].add(a); self.add(self.answer, a, self.known(self.answer[b]), lambda: self.callers[a])

    # ---- classes
    def family(self, cl):
        out = [cl]
        while cl in self.parent and self.parent[cl] not in out: cl = self.parent[cl]; out.append(cl)
        return out
    def class_table(self, a, objs, disp, t):
        """a constructor or destructor writes class table t at displacement disp of an object"""
        for cl, off in objs:
            if cl != a: continue
            if (off + disp, t) not in self.seen_tables[a]: self.seen_tables[a].add((off + disp, t))
    def by_table(self, d, regs, stack, esp, objects, a): pass

    def classes(self):
        """First round: every function that writes a class table into its own `this` makes or ends a class. The class is the FIRST place (+0) table; the base is the function called with the same this."""
        self.calls_base = {}; self.start(); self.parent = {}
        writers = [a for a, c in self.code.items() if any(x[1] == 'mov' and x[2][0][0] == 'm' and x[2][1][0] == 'i' and x[2][1][1] in self.table for x in c)]
        for a in writers:
            self.entry[a] = collections.defaultdict(set, ecx={(a, 0)}); self.walk(a)
        calls = self.calls_base; tabs = self.seen_tables
        self.ctor = {}                                                  # function -> class (its last table at +0)
        firsts = collections.defaultdict(list)
        for a in writers:
            mine = [t for off, t in tabs.get(a, ()) if off == 0]
            if not mine: continue
            seq = [x[2][1][1] for x in self.code[a] if x[1] == 'mov' and x[2][0][0] == 'm' and x[2][1][0] == 'i' and x[2][1][1] in mine]
            self.ctor[a] = seq
        ends = {a for a, seq in self.ctor.items() if self.is_end(a)}
        base = {}; places = collections.defaultdict(set)
        for a, seq in self.ctor.items():
            cl = seq[0] if a in ends else seq[-1]; firsts[cl].append(a)
            for off, t in tabs[a]:
                if off or t == cl: places[cl].add((off, t))
            chain = seq[1:] if a in ends else seq[-2::-1]
            prev = cl
            for t in chain:
                if t != prev: base.setdefault(prev, t); prev = t
            for to in calls.get(a, ()):
                if to in self.ctor and to != a:
                    t = self.ctor[to][0] if to in ends else self.ctor[to][-1]
                    if t != prev and t != cl: base.setdefault(prev, t)
        self.parent = {}
        for cl, b in base.items():
            x = b; n = 0
            while x in self.parent and n < 50: x = self.parent[x]; n += 1
            if x != cl: self.parent[cl] = b
        self.makers = firsts; self.places = places; self.ends = ends
        self.cls_of = {}
        for cl, fs in firsts.items():
            for f in fs: self.cls_of[f] = cl
    def is_end(self, a):
        n = self.fn.get(a, '').lower()
        return any(w in n for w in ('destr', 'dtor', 'delet', 'release', 'destroy'))
    def common(self, some):
        some = list(some); line = self.family(some[0])
        for s in some[1:]:
            f = set(self.family(s)); line = [x for x in line if x in f]
        return line[0] if line else None
    def run(self, say=False):
        self.classes()
        parent, places, makers, ctor = self.parent, self.places, self.makers, self.ctor
        self.start(); self.parent = parent; self.calls_base = {}
        game = self.cls_of.get(GAME, GAME); self.game = game
        for f, cl in self.cls_of.items(): self.entry[f]['ecx'] = {(cl, 0)}
        self.fixed = set(self.cls_of)
        holders = collections.defaultdict(set)                          # function of a class table -> (class, offset of the table in the object)
        for cl, ps in places.items():
            for off, t in ps:
                for f in self.table[t]: holders[f].add((cl, off))
        self.unsure = {}
        for f, hs in holders.items():
            offs = {}
            for cl, off in hs: offs.setdefault(off, set()).add(cl)
            self.fixed.add(f) if len(offs) == 1 and self.common(next(iter(offs.values()))) else None
            tops = {(self.common(cls), off) for off, cls in offs.items()}
            if len(tops) == 1 and None not in {t for t, _ in tops} and f not in self.cls_of: self.entry[f]['ecx'] |= tops
            elif f not in self.cls_of: self.unsure[f] = len(hs)
        self.narrow = True; rounds = 0
        while self.dirty and rounds < 60:
            todo = sorted(self.dirty); self.dirty = set(); rounds += 1
            for a in todo: self.walk(a)
            if say: print('round', rounds, len(todo), flush=True)
        self.uneven = set(); out = ([], [])
        for a in sorted(self.code): self.walk(a, out)
        return out
    def label(self, cl):
        if cl == GAME: return 'Game'
        f = min(self.makers.get(cl, [cl])); n = self.fn.get(f, '%X' % cl)
        return n.replace('BSP_', '')

if __name__ == '__main__':
    f = Flow(); known, other = f.run(say=True)
    os.makedirs(ROOT + '/out/hub', exist_ok=True)
    import pickle
    pickle.dump(dict(known=known, other=other, parent=f.parent, makers=dict(f.makers), places=dict(f.places), fn=f.fn, uneven=f.uneven, table=f.table, unsure=f.unsure, size=f.size, cls_of=f.cls_of, starts=sorted(f.code)), open(ROOT + '/out/hub/flow.pickle', 'wb'), 4)
    print(len(known), 'uses with a known object,', len(other), 'open;', len(f.makers), 'classes;', len(f.uneven), 'functions whose stack does not come out even')
