"""conv_check.py EXE TEXTDIR [TEXTDIR..] [--all] : calling convention of every call from our C++ into exe code against the callee's REAL convention
(fault sim B, after the lane C quit crash 0xBCCB20: zlib is __fastcall, call<> left edx out -> zalloc(0 items)).
The callee's convention is read from its machine code: registers among eax/ecx/edx read before they are written (push/pop and xor r,r do not count),
and ret N (stack bytes it pops). Calls checked:
  direct   the exe:: wrappers of the generated *_calls.h (call<>(VA, ecx, {..}) / callRegisters<>(VA, ecx, edx, {..}) / callWith<>(VA, {{&Cpu::r, ..}}, {..}))
  indirect call<>/callRegisters<> through a field that the texts set to a known function (field_20 = kFunction_BCCDA0) -> that function's convention
Rows: CERTAIN<TAB>kind<TAB>where<TAB>callee<TAB>detail. kinds: LOST-EDX, LOST-ECX, LOST-EAX (the callee reads a register the call does not give),
STACK (the callee pops N bytes, the call gives fewer words). Exit 1 when any row."""
import sys, os, re, struct, collections
import capstone
args = [a for a in sys.argv[1:] if not a.startswith('--')]
def load(path):
    B = open(path, 'rb').read(); pe = struct.unpack_from('<I', B, 0x3C)[0]; ns = struct.unpack_from('<H', B, pe + 6)[0]; oh = struct.unpack_from('<H', B, pe + 20)[0]
    base = struct.unpack_from('<I', B, pe + 24 + 28)[0]; secs = [struct.unpack_from('<8sIIII', B, pe + 24 + oh + 40 * i) for i in range(ns)]
    def read(va, n):
        r = va - base
        for _, vs, sva, rs, ro in secs:
            if sva <= r < sva + max(vs, rs): o = r - sva + ro; return B[o:o + n]
        return b''
    return read
read = load(args[0]) if args else None; md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
R32 = {'eax': ('eax', 'ax', 'al', 'ah'), 'ecx': ('ecx', 'cx', 'cl', 'ch'), 'edx': ('edx', 'dx', 'dl', 'dh')}
memo = {}
def conv(va):
    """registers read before written on the straight paths from the start (blocks followed through jumps, 400 instructions), bytes popped by ret"""
    if va in memo: return memo[va]
    used = set(); pops = None; seen = set(); work = [(va, frozenset())]; budget = 400
    while work and budget > 0:
        a, written = work.pop(); w = set(written)
        while budget > 0:
            if a in seen: break
            seen.add(a); code = read(a, 16); ins = next(md.disasm(code, a), None)
            if ins is None: break
            budget -= 1
            try: rd, wr = ins.regs_access()
            except capstone.CsError: rd, wr = [], []
            names_r = {ins.reg_name(x) for x in rd}; names_w = {ins.reg_name(x) for x in wr}
            if ins.mnemonic == 'pop' or (ins.mnemonic == 'push' and ins.op_str == 'ecx'): names_r = set()          # push ecx = room on the stack (MSVC); push edx/eax = an argument: a read
            if ins.mnemonic == 'lea' and re.fullmatch(r'(e\w\w), \[\1\]', ins.op_str): names_r = set(); names_w = set()   # lea r,[r] = nop
            if ins.mnemonic == 'or' and re.fullmatch(r'e\w\w, 0xffffffff', ins.op_str): names_r = set()      # or r,-1 = mov r,-1
            if ins.mnemonic in ('xor', 'sub', 'sbb') and len(ins.operands) == 2 and ins.op_str.split(', ')[0] == ins.op_str.split(', ')[-1]: names_r = set()
            for r, al in R32.items():
                if r not in w and names_r & set(al): used.add(r)
                if names_w & set(al): w.add(r)
            if ins.mnemonic == 'ret' or ins.mnemonic == 'retn':
                n = int(ins.op_str, 0) if ins.op_str else 0; pops = n if pops is None else max(pops, n); break
            if ins.mnemonic == 'call':
                w |= {'eax', 'ecx', 'edx'}; a = ins.address + ins.size; continue
            if ins.mnemonic == 'jmp':
                op = ins.operands[0]
                if op.type == capstone.x86.X86_OP_IMM: a = op.imm; continue
                break
            if ins.mnemonic.startswith('j') or ins.mnemonic.startswith('loop'):
                op = ins.operands[0]
                if op.type == capstone.x86.X86_OP_IMM: work.append((op.imm, frozenset(w)))
            if ins.mnemonic == 'int3': break
            a = ins.address + ins.size
    memo[va] = (used, pops); return memo[va]
def selftest():
    """--selftest: fixtures of the patterns that gave false rows (lane C 16.12: 27 of 41) and of real register arguments"""
    global read
    F = {0x1000: (bytes.fromhex('8d1231c0c3'), set()),            # lea edx,[edx] (a no-op MSVC pads with); xor eax,eax; ret  -> edx is NOT an argument
         0x2000: (bytes.fromhex('83c9ff89c8c3'), set()),          # or ecx,-1 (= mov ecx,-1); mov eax,ecx; ret               -> ecx is NOT an argument
         0x3000: (bytes.fromhex('89d0c3'), {'edx'}),              # mov eax,edx; ret                                          -> edx IS an argument
         0x4000: (bytes.fromhex('8d0989c8c3'), {'ecx'}),          # lea ecx,[ecx]; mov eax,ecx; ret                           -> ecx IS (the no-op does not write it)
         0x5000: (bytes.fromhex('5131d2c20800'), {'ecx'} - {'ecx'})}   # push ecx (room); xor edx,edx; ret 8                    -> nothing read
    read = lambda va, n: next((c[va - a:va - a + n] for a, (c, _) in F.items() if a <= va < a + len(c)), b'')
    bad = [('%X' % a, sorted(conv(a)[0]), sorted(want)) for a, (_, want) in F.items() if conv(a)[0] != want]
    print('selftest: %d fixtures, %s' % (len(F), 'all good' if not bad else 'WRONG ' + str(bad))); sys.exit(1 if bad else 0)
if '--selftest' in sys.argv: selftest()
def words(s):          # top-level items of a {..} list
    s = s.strip()
    if not s.startswith('{'): return 0
    d = 0; n = 0; cur = ''
    for ch in s[1:]:
        if ch in '({[': d += 1
        if ch in ')}]':
            if d == 0: break
            d -= 1
        if ch == ',' and d == 0: n += 1; cur = ''
        else: cur += ch
    return n + (1 if cur.strip() else 0)
CALL = re.compile(r'\b(call|callRegisters|callWith)(?:<[^;(]*?>)?\(\s*(0x[0-9A-Fa-f]+|u32\(([^()]*(?:\([^()]*\))?[^()]*)\))\s*,(.*)$')
def given(kind, rest):          # registers given, stack words given
    if kind == 'callWith':
        regs = set(re.findall(r'&Cpu::(e[a-d]x)', rest)); m = re.search(r'\}\s*\}\s*,\s*(\{.*)$', rest) or re.search(r'\},\s*(\{.*)$', rest); return regs, words(m[1]) if m else 0
    parts = []; d = 0; cur = ''
    for ch in rest:
        if ch in '({[': d += 1
        if ch in ')}]':
            if d == 0: parts.append(cur); break
            d -= 1
        if ch == ',' and d == 0: parts.append(cur); cur = ''
        else: cur += ch
    parts = [p.strip() for p in parts]; regs = set(); i = 0
    if parts and not parts[0].startswith('{'): regs.add('ecx') if parts[0] not in ('0', '0u') else None; i = 1
    if kind == 'callRegisters' and len(parts) > i and not parts[i].startswith('{'): regs.add('edx'); i += 1
    st = next((p for p in parts[i:] if p.startswith('{')), '')
    return regs, words(st)
rows = []
glob_fields = collections.defaultdict(set)          # field -> functions it is set to anywhere: used where the folder itself never sets it, if only one
for d in args[1:]:
    for dp, _, fs in os.walk(d):
        for f in fs:
            if f.endswith(('.cpp', '.h')):
                for m in re.finditer(r'->\s*(field_\w+)\s*=\s*kFunction_([0-9A-F]{6,8})\b', open(os.path.join(dp, f), encoding='latin1').read()): glob_fields[m[1]].add(int(m[2], 16))
for d in args[1:]:
    for dp, _, fs in os.walk(d):
        texts = {f: open(os.path.join(dp, f), encoding='latin1').read() for f in fs if f.endswith(('.cpp', '.h'))}
        fields = {}
        for f, s in texts.items():
            for m in re.finditer(r'->\s*(field_\w+)\s*=\s*kFunction_([0-9A-F]{6,8})\b', s): fields[m[1]] = int(m[2], 16)
        for f, s in texts.items():
            alias = {m[1]: m[2] for m in re.finditer(r'\b(\w+)\s*=\s*[\w.>-]*?(?:->|\.)(field_\w+)\s*;', s)}          # const s32 value_24 = self->field_24;
            for ln, line in enumerate(s.split('\n'), 1):
                if 'call' not in line: continue
                for m in CALL.finditer(line):
                    kind, tgt = m[1], m[2]
                    if tgt.startswith('0x'): va = int(tgt, 16); how = 'direct'
                    else:
                        fm = re.search(r'(field_\w+)\s*$', m[3].strip()) or (re.match(r'^()(\w+)$', alias.get(m[3].strip(), '')) and re.search(r'(field_\w+)$', alias[m[3].strip()])); va = fields.get(fm[1]) if fm else None; how = 'through %s' % (fm[1] if fm else m[3])
                        if va is None and fm and len(glob_fields.get(fm[1], ())) == 1: va = next(iter(glob_fields[fm[1]])); how += ' (set to %08X in another folder: LIKELY)' % va
                        if va is None: continue
                    if not 0x401000 <= va < 0xCE1000: continue          # 0xCE1000..: caves of the patches, not exe functions
                    regs, n = given(kind, m[4]); used, pops = conv(va)
                    where = '%s:%d' % (os.path.join(dp, f), ln)
                    for r in sorted(used - regs - {'eax'} if kind != 'callWith' else used - regs):
                        rows.append(('CERTAIN', 'LOST-' + r.upper(), where, '%08X' % va, '%s %s: the callee reads %s before writing it, the call does not give it' % (kind, how, r)))
                    if pops and pops // 4 > n:
                        rows.append(('CERTAIN', 'STACK', where, '%08X' % va, '%s %s: the callee pops %d bytes (ret %d), the call gives %d words' % (kind, how, pops, pops, n)))
for r in rows: print('\t'.join(r))
print('# conv_check: %d rows, %d callees read' % (len(rows), len(memo)), file=sys.stderr)
sys.exit(1 if rows else 0)
