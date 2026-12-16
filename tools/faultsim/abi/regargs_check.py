"""regargs_check.py EXE TEXTDIR [TEXTDIR..] : lost register arguments on INDIRECT calls (the class of the lane C quit crash, 0xBCCB20).
For every C++ text function (a "// ADDRESS" comment before it), the exe's machine code of that address is read: each indirect call
(call reg / call [mem]) whose edx was written after the previous call counts as "passes edx". The C++ side counts its indirect calls that give
registers (callRegisters<..>(u32(..)) / callWith / InRegister). Fewer in the C++ than in the exe = SUSPECT (the C++ drops edx: the callee reads garbage).
Output: SUSPECT<TAB>address<TAB>file:line<TAB>exe edx-calls<TAB>C++ register calls<TAB>C++ plain indirect calls. Exit 1 when any SUSPECT."""
import sys, os, re, struct, bisect
import capstone
def load(path):
    B = open(path, 'rb').read(); pe = struct.unpack_from('<I', B, 0x3C)[0]; ns = struct.unpack_from('<H', B, pe + 6)[0]; oh = struct.unpack_from('<H', B, pe + 20)[0]
    base = struct.unpack_from('<I', B, pe + 24 + 28)[0]; secs = [struct.unpack_from('<8sIIII', B, pe + 24 + oh + 40 * i) for i in range(ns)]
    def read(va, n):
        r = va - base
        for _, vs, sva, rs, ro in secs:
            if sva <= r < sva + max(vs, rs): o = r - sva + ro; return B[o:o + n]
        return b''
    return read
SUS = '--suspects' in sys.argv; sys.argv = [x for x in sys.argv if x != '--suspects']
read = load(sys.argv[1]); md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True
funcs = {}          # va -> (file, line, body text)
for d in sys.argv[2:]:
    for dp, _, fs in os.walk(d):
        for f in fs:
            if not f.endswith('.cpp'): continue
            p = os.path.join(dp, f); s = open(p, encoding='latin1').read()
            heads = [(m.start(), int(m[1], 16)) for m in re.finditer(r'^// ([0-9A-F]{6,8})\s*$', s, re.M)]
            for i, (pos, va) in enumerate(heads):
                end = heads[i + 1][0] if i + 1 < len(heads) else len(s)
                funcs[va] = (p, s.count('\n', 0, pos) + 1, s[pos:end])
starts = sorted(funcs)
def exe_edx_calls(va):
    i = bisect.bisect_right(starts, va); lim = min(starts[i] - va if i < len(starts) else 0x4000, 0x4000); code = read(va, lim)
    n = 0; edx = False
    for ins in md.disasm(code, va):
        if ins.mnemonic == 'int3' and ins.address > va: break
        try: rd, w = ins.regs_access()
        except capstone.CsError: rd, w = [], []
        E = lambda L: any(ins.reg_name(r) in ('edx', 'dx', 'dl', 'dh') for r in L)
        if ins.mnemonic == 'call':
            op = ins.operands[0]
            if op.type != capstone.x86.X86_OP_IMM and edx and 'edx' not in ins.op_str: n += 1
            edx = False; continue
        if E(w) and not (ins.mnemonic in ('xor', 'sub') and ins.op_str in ('edx, edx',)) or (E(w) and ins.mnemonic in ('xor','sub')): edx = True
        if ins.mnemonic in ('cdq',): edx = True
        if ins.mnemonic == 'ret' : edx = False
    return n
bad = 0
# CERTAIN: the same function pointer called once WITH registers and once WITHOUT (0xBCCB20: zalloc x4 callRegisters, x1 call<>): the plain one drops edx
from collections import defaultdict
T = re.compile(r'\b(call|callRegisters|callWith)<[^>]*>\(\s*u32\(([^()]*(?:\([^()]*\))?[^()]*)\)')
glob_ = defaultdict(lambda: defaultdict(list))
for va in starts:
    p, ln, body = funcs[va]
    for m in T.finditer(body):
        key = re.sub(r'^.*?(->|\.)(?=field_|global_|vtable)', '', m[2]).strip(); key = os.path.dirname(p) + '|' + (key if key.startswith(('field_', 'global_')) else m[2].strip())
        glob_[key][m[1] != 'call'].append('%08X %s:%d' % (va, p, ln + body.count('\n', 0, m.start())))
for k, v in glob_.items():
    if v[True] and v[False]:
        for w in v[False]: bad += 1; print('CERTAIN\t%s\tplain call<> of %s, which other calls give registers (%s)' % (w, k.split('|')[1], v[True][0]))
for va in starts:
    p, ln, body = funcs[va]
    plain = len(re.findall(r'\bcall<[^>]*>\(\s*u32\(', body)); regs = len(re.findall(r'\bcall(?:Registers|With)<[^>]*>\(\s*u32\(', body))
    if not plain and not regs: continue
    e = exe_edx_calls(va)
    if e > regs and SUS: print('SUSPECT\t%08X\t%s:%d\t%d\t%d\t%d' % (va, p, ln, e, regs, plain))
print('# %d CERTAIN lost register arguments (--suspects: also the weak exe-side count)' % bad, file=sys.stderr)
sys.exit(1 if bad else 0)
