"""rewrite_prompt.py - a prompt for a readable rewrite of generated functions (an outside model writes, lane E reviews and judges every one).

python -B tools/build/rewrite_prompt.py --target own/<folder>/<file>.cpp --module <module> --style own/<folder>/<sample>.cpp VA [VA ...] > prompt.txt
Run the model with the working folder src/x64/clean (it reads the files named in the prompt); its answer is a proposal only.
"""
import argparse, glob, os, re, struct, sys

ROOT = os.path.dirname(os.path.dirname(os.path.dirname(os.path.abspath(__file__))))
CLEAN = ROOT + '/src/x64/clean'
EXE = 'C:/BSP/BSP_Source/out/ref/bsp_hybrid.exe'


def find_generated(va):
    for path in glob.glob(CLEAN + '/own/generated_*/*.cpp') + glob.glob(CLEAN + '/own/lanec_*/*.cpp'):
        text = open(path, encoding='utf-8', errors='replace').read()
        m = re.search(r'^// %s\n' % va, text, re.M)
        if not m:
            continue
        end = re.compile(r'^(// [0-9A-F]{6}$|x32::Rep )', re.M).search(text, m.end())
        body = text[m.start():end.start() if end else len(text)].rstrip()
        head = next((l for l in body.splitlines() if l and not l.startswith('//')), '')
        name = (re.search(r'([A-Za-z_][A-Za-z0-9_]*)\(', head) or [None, '?'])[1]
        rows = [l.strip() for l in text.splitlines() if re.search(r'k3a_00%s\b' % va, l) or ('x32::Rep' not in l and re.search(r'GAME_[A-Z]+\(%s\)' % re.escape(name), l))]
        return os.path.relpath(path, CLEAN).replace('\\', '/'), body, sorted(set(rows))
    return None, None, []


def disassembly(va, limit=0x400):
    try:
        import capstone
    except ImportError:
        return '(capstone missing)'
    d = open(EXE, 'rb').read()
    pe = struct.unpack_from('<I', d, 0x3C)[0]
    ns = struct.unpack_from('<H', d, pe + 6)[0]
    oh = struct.unpack_from('<H', d, pe + 20)[0]
    a = int(va, 16)
    for i in range(ns):
        _, vs, sva, rs, ro = struct.unpack_from('<8sIIII', d, pe + 24 + oh + 40 * i)
        r = a - 0x400000
        if sva <= r < sva + max(vs, rs):
            o = r - sva + ro
            break
    else:
        return '(not in the exe)'
    md = capstone.Cs(capstone.CS_ARCH_X86, capstone.CS_MODE_32)
    out = []
    for ins in md.disasm(d[o:o + limit], a):
        out.append('%X %s %s' % (ins.address, ins.mnemonic, ins.op_str))
        if ins.mnemonic == 'int3':
            break
    return '\n'.join(out)


RULES = """Rules (all of them matter; the result is judged against the exe by a fault-simulation judge, case by case):
1. Do exactly what the exe does: same calls to the game's functions in the same order with the same arguments, same memory written,
   same result. Call the game's own callees (call / callVirtual / callRegisters / callFloat from own/shared/game.h, with names from
   own/exe/addresses.h - namespace game::exe::fn / var). Do not invent checks, early returns or clamps the exe does not have.
2. Floats: the exe uses x87. Keep its precision: sums and products it keeps on the x87 stack are computed in double and rounded to
   float only where the exe stores a float (fstp dword). Keep constants exact (read the exe's constant if unsure). No fused multiply-add.
3. Structures: name the fields you use with readable names in a small struct (offsets as the generated types.h has them), with
   static_assert(offsetof(...)) for each named field. Reuse an existing readable struct of the target folder if one fits.
4. No new hexadecimal numbers for addresses: use names from own/exe/addresses.h; if a needed name is missing, say so at the end.
   Offsets inside structs may be hex. Decimal for counts.
5. Style of the target folder (read the style sample): short readable names, a one-line comment above each function saying what
   it does in game terms, the exe address in a comment ("// 7DCDD0"), English, no "auto-generated" wording.
6. Rows: give the row line(s) for the target module, e.g. {0x7DCDD0, "MODULE", "name", GAME_MEMBER(name)} (thiscall = GAME_MEMBER,
   stdcall/cdecl = GAME_STDCALL, fastcall with edx = GAME_REGISTERS), and if the generated text defines a K3 direct target
   (extern "C" const x32::Fn k3a_00XXXXXX ...), the same line pointing at the new function.
7. Answer with ONE C++ code block (the structs, the functions, the rows) and after it at most 10 lines of notes: anything unsure,
   any exe behaviour that looks like a bug but was kept, any name missing in addresses.h. Do not write files."""


def main():
    ap = argparse.ArgumentParser()
    ap.add_argument('--target', required=True)
    ap.add_argument('--module', required=True)
    ap.add_argument('--style', action='append', default=[])
    ap.add_argument('vas', nargs='+')
    a = ap.parse_args()
    parts = ['You rewrite machine-made C++ of the game Battlestations: Pacific (a 32-bit Windows program, run here as C++ in a 64-bit '
             'process; the game\'s objects stay in its 32-bit memory, so pointers to them are Ref<T> / 32-bit words) as readable C++.',
             'The working folder is src/x64/clean. Read: own/shared/game.h (how to call the game, global<T>, Ref<T>), '
             'own/shared/vectors.h (Vec3, Matrix), the style sample(s) %s, and the generated files named below with their *_types.h and '
             '*_calls.h (the generated helpers exe::Xxx are names of game functions: look them up in own/exe/addresses.h).' % ', '.join(a.style),
             'Target: file %s, module "%s".' % (a.target, a.module), RULES]
    for va in a.vas:
        va = va.upper().lstrip('0').rjust(6, '0')
        path, body, rows = find_generated(va)
        parts.append('=== function %s (generated file %s)\n```cpp\n%s\n```\nits rows in the generated file:\n%s\n=== the exe at %s (32-bit x86):\n```\n%s\n```' % (
            va, path, body or '(not found)', '\n'.join(rows) or '(none)', va, disassembly(va)))
    sys.stdout.write('\n\n'.join(parts) + '\n')


if __name__ == '__main__':
    main()
