import ctypes
if hasattr(ctypes, 'windll'):
    ctypes.windll.kernel32.SetErrorMode(3)

import os
import re
import sys
from pathlib import Path
from collections import defaultdict
import capstone

ROOT = Path(__file__).resolve().parents[2]
TYPES = ROOT / 'tools/native64/types'
EXE = Path(os.environ.get('BSP_GAME_EXE', ROOT / 'assets/ref/bsp_hybrid.exe'))
sys.path.insert(0, str(TYPES.parent))
import marshal_gen

LIFE = re.compile(r'construct|destruct|destroy|copy|clone|assign|delet|(?:^|_)ctor|(?:^|_)dtor', re.I)


def edges(image):
    # The reference image maps .text at its file offset.
    names = {}
    for line in (ROOT / 'tools/lifter/names/bsp_names.tsv').read_text(encoding='utf8').splitlines():
        va, name, *_ = line.split('\t')
        names[int(va, 16)] = name
    starts = sorted(names)
    calls = defaultdict(set)
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    for va, stop in zip(starts, starts[1:]):
        if not LIFE.search(names[va]):
            continue
        for pc, _, op, arg in md.disasm_lite(image[va-0x400000:stop-0x400000], va):
            if op in ('call', 'jmp') and arg.startswith('0x'):
                target = int(arg, 16)
                if target != va:
                    calls[target].add(va)
    return names, calls


def check(folder, image):
    names, calls = edges(image)
    expected = defaultdict(dict)
    exceptions = {}
    for line in Path(__file__).with_suffix('.tsv').read_text(encoding='utf8').splitlines():
        if not line or line.startswith('#'):
            continue
        kind, address, mode, reason = line.split('\t')
        va = int(address, 16)
        if not reason.strip():
            raise ValueError(line)
        if mode in ('other', 'late'):
            exceptions[kind, va] = reason
        else:
            expected[kind][va] = mode
    errors = []
    for path in folder.glob('*.tsv'):
        kind = path.stem
        rows = {int(a, 16): m for a, m in re.findall(r'^row\t(\w+)\t\w+\t(\w+)', path.read_text(encoding='utf8'), re.M)}
        required = expected.pop(kind, {})
        if not rows and re.search(r'^class\t', path.read_text(encoding='utf8'), re.M):
            continue                                                      # a part with a class line still in the shell (Sighting): no owner, no twin yet
        if not required:
            errors.append(kind + ': no reviewed type roots')
        pending = list(set(required) | {v for v, m in rows.items() if m in ('make', 'end')})
        seen = set()
        while pending:
            va = pending.pop()
            if va in seen:
                continue
            seen.add(va)
            for parent in calls[va]:
                if (kind, parent) not in exceptions:
                    required.setdefault(parent, None)
                    pending.append(parent)
        for va, mode in required.items():
            if va not in rows or mode and mode != rows[va]:
                errors.append('%s %08X %s needs twin %s' % (kind, va, names.get(va, '?'), mode or 'row'))
    errors.extend('missing type ' + t for t in expected)
    return errors


if __name__ == '__main__':
    errors = check(TYPES, EXE.read_bytes()) + marshal_gen.gen(False)
    for error in errors:
        print(error)
    print('twin_rows: %d errors' % len(errors))
    sys.exit(bool(errors))
