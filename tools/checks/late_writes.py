# late_writes.py - check: a constructor that builds on the constructor of a type with a 64-bit owner writes no moved field of it any more after that call
# (the owner would keep the value of the base constructor). The machine code is followed from the top: which register holds the object plus what.
#   python -B tools/checks/late_writes.py [--lines] [--selftest]      --lines: an "other" line for twin_rows.tsv for every caller found clean
# "late" lines of twin_rows.tsv (TYPE VA late REASON) explain a write that the C++ body hands to the owner.
# "at(OFFSET)" in the reason of a root: its object lies there inside the record of the table.
import ctypes
if hasattr(ctypes, 'windll'): ctypes.windll.kernel32.SetErrorMode(3)
import re, sys
from pathlib import Path
import capstone
from capstone import x86
sys.path.insert(0, str(Path(__file__).resolve().parent))
import twin_rows

R = {x86.X86_REG_EAX, x86.X86_REG_ECX, x86.X86_REG_EDX, x86.X86_REG_EBX, x86.X86_REG_ESI, x86.X86_REG_EDI, x86.X86_REG_EBP}
SCRATCH = (x86.X86_REG_EAX, x86.X86_REG_ECX, x86.X86_REG_EDX)
md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32); md.detail = True


def follow(code, va, bases):
    """bases: address of a constructor -> [(offset of a moved word, its name)]. Returns (the moved words of what this one builds, late writes)."""
    held, moved, late = {x86.X86_REG_ECX: 0}, {}, []
    for i in md.disasm(code, va):
        op = i.operands
        if i.mnemonic in ('call', 'jmp'):
            if op and op[0].type == x86.X86_OP_IMM and op[0].imm in bases and x86.X86_REG_ECX in held:
                at = held[x86.X86_REG_ECX]
                moved.update({at + o: n for o, n in bases[op[0].imm]})
            if i.mnemonic == 'call':
                for r in SCRATCH: held.pop(r, None)
            continue
        if not op: continue
        to = op[0]
        if to.type == x86.X86_OP_MEM and (to.access & capstone.CS_AC_WRITE) and to.mem.base in held and not to.mem.index:
            for byte in range(to.size):
                at = held[to.mem.base] + to.mem.disp + byte
                if at in moved: late.append((i.address, at, moved[at])); break
        if to.type == x86.X86_OP_REG and to.reg in R and (to.access & capstone.CS_AC_WRITE):
            source = op[1] if len(op) > 1 else None
            value = None
            if i.mnemonic == 'mov' and source.type == x86.X86_OP_REG: value = held.get(source.reg)
            elif i.mnemonic == 'lea' and source.mem.base in held and not source.mem.index: value = held[source.mem.base] + source.mem.disp
            elif i.mnemonic == 'add' and source.type == x86.X86_OP_IMM and to.reg in held: value = held[to.reg] + source.imm
            if value is None: held.pop(to.reg, None)
            else: held[to.reg] = value
    return moved, late


def check(folder, image, plant=None):
    names, calls = twin_rows.edges(image); starts = sorted(names); stop = dict(zip(starts, starts[1:]))
    explained, roots = {}, {}
    for line in Path(twin_rows.__file__).with_suffix('.tsv').read_text(encoding='utf8').splitlines():
        part = line.split('\t')
        if len(part) == 4 and part[2] == 'late' and part[3].strip(): explained[part[0], int(part[1], 16)] = part[3]
        elif len(part) == 4 and line[0] != '#' and part[2] not in ('other', 'end'): roots.setdefault(part[0], {})[int(part[1], 16)] = int((re.search(r'at\((\w+)\)', part[3]) or [0, '0'])[1], 16)
    bad, clean, seen = [], [], 0
    for path in sorted(folder.glob('*.tsv')):
        kind, text = path.stem, path.read_text(encoding='utf8')
        rows = {int(a, 16): m for a, m in re.findall(r'^row\t(\w+)\t\w+\t(\w+)', text, re.M)}
        words = [(int(a, 16) + b, n) for a, size, n, rule in re.findall(r'^field\t(\w+)\t(\w+)\t(\S+)\t\S+\t(.*)', text, re.M) if not rule.startswith('ignore') for b in range(int(size, 16))]
        if not words: continue
        inner = roots.get(kind, {})
        bases = {va: [(o - inner.get(va, 0), n) for o, n in words] for va, m in rows.items() if m == 'make' or va in inner}; ends = {va for va, m in rows.items() if m == 'end'}
        pending = [p for va in list(bases) + list(ends) for p in calls[va]]; done = set()
        while pending:
            va = pending.pop(0)
            if va in rows or va in done: continue
            done.add(va); seen += 1
            code = bytearray(image[va - 0x400000:stop[va] - 0x400000])
            moved, late = follow(plant(kind, va, code, bases) if plant else bytes(code), va, bases)
            for at, offset, name in late:
                if (kind, va) not in explained: bad.append('%s: %08X %s writes +%X (%s) at %08X after the base is built' % (kind, va, names[va], offset, name, at))
            if moved: bases[va] = sorted(moved.items())
            if not late: clean.append((kind, va))
            pending += calls[va]
    return bad, clean, seen


if __name__ == '__main__':
    image = twin_rows.EXE.read_bytes()
    bad, clean, seen = check(twin_rows.TYPES, image)
    if '--lines' in sys.argv:
        for kind, va in sorted(clean): print('%s\t%X\tother\tBuilds or ends it through the rows of the type and writes none of its moved fields afterwards (late_writes.py).' % (kind, va))
        sys.exit(0)
    print('\n'.join(bad))
    print('late_writes: %d callers of constructors and destructors, %d late writes' % (seen, len(bad)))
    if '--selftest' in sys.argv and not bad:
        def plant(kind, va, code, bases):                                     # the brain's constructor sets the interval of the warnings once more, at its end
            if (kind, va) != ('WarningClock', 0x9F39C0): return bytes(code)
            at = code.rindex(bytes.fromhex('c7865c0b0000')) if bytes.fromhex('c7865c0b0000') in code else code.index(bytes.fromhex('c686b80b000001'))
            code[at:at + 7] = bytes.fromhex('c6863c0b000001'); return bytes(code)
        caught, _, _ = check(twin_rows.TYPES, image, plant)
        if not any('WarningClock: 009F39C0' in b for b in caught): bad.append('plant not caught'); print(bad[-1])
        else: print('late_writes selftest: ok (1 plant caught)')
    sys.exit(bool(bad))
