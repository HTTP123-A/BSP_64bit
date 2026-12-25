"""import_jumps.py - check: every row that stands for a one-instruction jump of the exe (jmp dword ptr [slot of the import table]) jumps through the slot
the exe has there, and the slot's name in src/game/exe/exe.tsv is the library function the exe's import directory asks for.
A wrong slot calls another library function with this one's arguments: nothing else notices it before the call.
Rows: own/shared/import_jumps.cpp and own/lanec_shared/import_thunks.cpp. Exe: BSP_GAME_EXE, assets/ref/bsp_hybrid.exe, or the exe of the frozen translation
("frozen_gen" in local.json; the same bytes there).
  python -B tools/checks/import_jumps.py       exit 1 = a fault; each run first proves itself with two planted faults (a wrong slot, a wrong name)"""
import json, os, re, struct, sys
from pathlib import Path
R = Path(__file__).resolve().parents[2]
OWN = R / 'src/x64/clean/own'
BASE = 0x400000


def exe_bytes():
    places = [os.environ.get('BSP_GAME_EXE'), R / 'assets/ref/bsp_hybrid.exe']
    if (R / 'local.json').exists():
        store = json.loads((R / 'local.json').read_text(encoding='utf-8-sig')).get('frozen_gen')
        if store: places.append(Path(store) / 'bsp_guest.exe')
    for p in places:
        if p and Path(p).exists(): return Path(p).read_bytes()
    sys.exit('import_jumps: no exe (set BSP_GAME_EXE)')


class Exe:
    def __init__(self, b):
        self.b = b; pe = self.u32(0x3C); count = self.u32(pe + 6) & 0xFFFF; at = pe + 24 + (self.u32(pe + 20) & 0xFFFF)
        self.sections = [(self.u32(o + 12), max(self.u32(o + 8), self.u32(o + 16)), self.u32(o + 20)) for o in range(at, at + 40 * count, 40)]
        self.imports = {}                                                  # slot address: (library, function or #ordinal)
        o = self.offset(self.u32(pe + 24 + 104))
        while self.u32(o + 12):
            library = self.text(self.u32(o + 12)).lower().rsplit('.', 1)[0]; k = 0; names = self.offset(self.u32(o) or self.u32(o + 16))
            while word := self.u32(names + 4 * k):
                self.imports[BASE + self.u32(o + 16) + 4 * k] = (library, '#%d' % (word & 0xFFFF) if word >> 31 else self.text(word + 2)); k += 1
            o += 20
    def u32(self, o): return struct.unpack_from('<I', self.b, o)[0]
    def offset(self, rva): return next(f + rva - v for v, size, f in self.sections if v <= rva < v + size)
    def text(self, rva): o = self.offset(rva); return self.b[o:self.b.index(b'\0', o)].decode()
    def slot(self, va):
        o = self.offset(va - BASE); return self.u32(o + 2) if self.b[o:o + 2] == b'\xff\x25' else None


def words(name): return {w for w in re.split(r'[^A-Za-z0-9]+|_', name) if w}


def rows():
    """(address of the jump, name of the slot, file)"""
    f = OWN / 'shared/import_jumps.cpp'
    for va, name, shown in re.findall(r'\{0x(\w+), "import_jumps", "(\w+)", jump<library::(\w+)>\}', f.read_text(encoding='utf-8')):
        yield int(va, 16), shown, f.name
        if name != shown: yield int(va, 16), name, f.name                  # the shown name must be right, too
    f = OWN / 'lanec_shared/import_thunks.cpp'
    for va, name in re.findall(r'void thunk_(\w+)\(Cpu& c\) \{[^\n]*var::import::(\w+)', f.read_text(encoding='utf-8')): yield int(va, 16), name, f.name


def slots():
    out = {}
    for line in (R / 'src/game/exe/exe.tsv').read_text(encoding='utf-8').splitlines():
        f = line.split('\t')
        if len(f) > 2 and f[2].startswith('import::'): out[f[2][8:]] = int(f[1], 16)
    return out


def faults(exe, rows, slots):
    bad = []; seen = set()
    for va, name, file in rows:
        have = exe.slot(va); want = slots.get(name)
        if have is None: bad.append('%s: %08X is no jump through the import table' % (file, va)); continue
        if want != have: bad.append('%s: %08X jumps through %08X in the exe, the row takes %s (%s)' % (file, va, have, name, '%08X' % want if want else 'not in exe.tsv')); continue
        library, function = exe.imports[have]
        tail = 'ordinal_' + function[1:] if function[0] == '#' else function
        if not name.startswith(re.sub(r'\W', '_', library)) or not (name.endswith(tail) or words(tail) <= words(name) or words(name) - words(library) <= words(tail)):
            bad.append('exe.tsv: import::%s at %08X is %s %s in the exe' % (name, have, library, function))
        seen.add(va)
    return bad, len(seen)


def main():
    exe = Exe(exe_bytes()); all_rows = list(rows()); names = slots()
    bad, count = faults(exe, all_rows, names)
    print('\n'.join(bad))
    va, name, file = all_rows[0]; other = next(n for _, n, _ in all_rows if names.get(n) != names.get(name))
    assert faults(exe, [(va, other, file)], names)[0], 'planted wrong slot not found'
    assert faults(exe, [(va, other, file)], {**names, other: names[name]})[0], 'planted wrong name not found'
    if count < 200: bad.append('only %d rows read' % count); print(bad[-1])
    print('import_jumps: %d jumps against the exe, 2 planted faults found%s' % (count, ': %d FAULTS' % len(bad) if bad else ', all right')); return 1 if bad else 0


if __name__ == '__main__': sys.exit(main())
