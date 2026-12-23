# row_import_blocks.py - check (22.12, BF3A80 PhysicalDirectory_GetFileDate): a C++ row that hands a block of its own frame to a Win32 import
# which FILLS a known structure must give a block at least that large from the place it passes. BF3A80 passed  advance(&string2, 28)  of
#   struct { String part; u8 rest[40]; } string2_   (48 bytes)  to GetFileAttributesExA, which writes WIN32_FILE_ATTRIBUTE_DATA (36 bytes) there:
# 16 bytes past the block. On Windows that overwrote other locals unseen; on Linux (native boot) it overwrote saved registers (rbx) and the
# boot stopped. Same class: FindFirstFileA (WIN32_FIND_DATAA 320), GetSystemTime (SYSTEMTIME 16), FileTimeToSystemTime, GetFileTime, ...
# Scan: every  imported(kImport_<name>), <self>, {args}  in src/x64/clean (rows: own/, generated_*, lanes), for the out-parameters in OUT below.
# The argument is resolved inside its function: V / &V / &V.field_<hex> / &V[k] / advance(&V, n) with V declared as  T V{} / T V[n]{}  or as the
# .part of  struct { T part; u8 rest[n]; } W_  (T& V = W_.part). Sizes: base words, sizes of the static_assert(sizeof(T) == n) lines of the
# module headers and shared/, String = 8. A place that cannot be resolved is listed as "open" (not a failure).
#   python -B tools/checks/row_import_blocks.py             FAIL when a block is too small
#   python -B tools/checks/row_import_blocks.py --selftest  also the plant: BF3A80 with its old rest[40] must FAIL (CAUGHT)
import os, re, sys
R = os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..')); C = os.path.join(R, 'src', 'x64', 'clean')
# import -> {argument index: bytes the import writes there}
OUT = {
    'GetFileAttributesExA': {2: 36}, 'FindFirstFileA': {1: 320}, 'FindNextFileA': {1: 320},
    'GetSystemTime': {0: 16}, 'GetLocalTime': {0: 16}, 'GetSystemTimeAsFileTime': {0: 8},
    'FileTimeToSystemTime': {1: 16}, 'SystemTimeToFileTime': {1: 8}, 'FileTimeToLocalFileTime': {1: 8},
    'GetFileTime': {1: 8, 2: 8, 3: 8}, 'GetFileSizeEx': {1: 8}, 'QueryPerformanceCounter': {0: 8}, 'QueryPerformanceFrequency': {0: 8},
    'GetVersionExA': {0: 148}, 'GetStartupInfoA': {0: 68}, 'GlobalMemoryStatus': {0: 32}, 'GetTimeZoneInformation': {0: 172},
    'GetCPInfo': {1: 20}, 'GetDiskFreeSpaceExA': {1: 8, 2: 8, 3: 8}, 'GetOverlappedResult': {2: 4}, 'ReadFile': {3: 4}, 'WriteFile': {3: 4},
}
BASE = {'u8': 1, 's8': 1, 'char': 1, 'bool': 1, 'u16': 2, 's16': 2, 'u32': 4, 's32': 4, 'float': 4, 'int': 4, 'unsigned': 4, 'u64': 8, 's64': 8, 'double': 8, 'String': 8}
CALL = re.compile(r'imported\(kImport_(\w+)\)\s*,\s*[^,]+,\s*\{')
SIZE = re.compile(r'static_assert\(sizeof\((\w+)\)\s*==\s*(0x[0-9A-Fa-f]+|\d+)\)')

def sizes_of(folder):
    """static_assert sizes of the headers of one module folder and of own/shared"""
    s = dict(BASE)
    for d in (folder, os.path.join(C, 'own', 'shared')):
        for f in os.listdir(d) if os.path.isdir(d) else []:
            if f.endswith('.h'):
                for n, v in SIZE.findall(open(os.path.join(d, f), encoding='utf-8', errors='replace').read()): s.setdefault(n, int(v, 0))
    return s

def args_of(text, at):
    """the top-level arguments of the {...} that starts at text[at] == '{'"""
    depth, cur, out, i = 0, '', [], at
    while i < len(text):
        ch = text[i]
        if ch in '({[': depth += 1
        if ch in ')}]': depth -= 1
        if depth == 0: out.append(cur.strip()); return [a for a in out if a]
        if ch == ',' and depth == 1: out.append(cur.strip()); cur = ''
        elif not (depth == 1 and ch == '{' and i == at): cur += ch
        i += 1
    return out

def place(arg):
    """(variable, offset) of an argument, None when it is no local block"""
    a = arg.strip()
    m = re.fullmatch(r'advance\(\s*&?(\w+)\s*,\s*(0x[0-9A-Fa-f]+|\d+)\s*\)', a)
    if m: return m.group(1), int(m.group(2), 0)
    m = re.fullmatch(r'&(\w+)\.field_([0-9A-Fa-f]+)', a)
    if m: return m.group(1), int(m.group(2), 16)
    m = re.fullmatch(r'&(\w+)\[(\d+)\]', a)
    if m: return m.group(1), ('index', int(m.group(2)))
    m = re.fullmatch(r'&?(\w+)', a)
    if m and not a[0].isdigit(): return m.group(1), 0
    return None

def block(body, var, sizes):
    """bytes of the local block var (element size for arrays), from its declaration in the function body before the call; None = unknown"""
    m = re.search(r'(\w+)&\s+' + var + r'\s*=\s*(\w+)\.part\s*;', body)
    if m:
        w = re.search(r'struct\s*\{\s*(\w+)\s+part\s*;\s*u8\s+rest\[(0x[0-9A-Fa-f]+|\d+)\]\s*;\s*\}\s*' + m.group(2) + r'\b', body)
        if w and w.group(1) in sizes: return sizes[w.group(1)] + int(w.group(2), 0), None
        return None, None
    for m in re.finditer(r'(?:^|[;{}\n])\s*(?:const\s+)?(\w+)\s+' + var + r'\s*(\[(0x[0-9A-Fa-f]+|\d+)\])?\s*(\{\}|;|=)', body):
        t = m.group(1)
        if t not in sizes: return None, None
        n = int(m.group(3), 0) if m.group(3) else 1
        return sizes[t] * n, sizes[t]
    return None, None

def scan(override=None):
    bad, ok, open_ = [], 0, []
    for root, _, files in os.walk(C):
        if os.sep + 'gen_src' in root or os.sep + 'tests' in root: continue
        sizes = None
        for f in files:
            if not f.endswith('.cpp'): continue
            p = os.path.join(root, f); rel = os.path.relpath(p, R).replace('\\', '/')
            text = override.get(rel) if override and rel in override else open(p, encoding='utf-8', errors='replace').read()
            for m in CALL.finditer(text):
                need = OUT.get(m.group(1))
                if not need: continue
                if sizes is None: sizes = sizes_of(root)
                args = args_of(text, m.end() - 1)
                start = max(text.rfind('\n}', 0, m.start()), 0); body = text[start:m.start()]   # the function so far
                line = text.count('\n', 0, m.start()) + 1
                for k, n in need.items():
                    if k >= len(args): continue
                    pl = place(args[k])
                    if not pl: continue
                    var, off = pl
                    size, elem = block(body, var, sizes)
                    if isinstance(off, tuple): off = off[1] * (elem or 0) if elem else None
                    where = '%s:%d %s arg %d %s' % (rel, line, m.group(1), k, args[k])
                    if size is None or off is None: open_.append(where); continue
                    if off + n > size: bad.append('%s: writes %d bytes at +%d of a %d-byte block (%d past its end)' % (where, n, off, size, off + n - size))
                    else: ok += 1
    return bad, ok, open_

def main():
    bad, ok, open_ = scan()
    for b in bad: print('TOO SMALL', b)
    for o in open_: print('open (not resolved):', o)
    print('row_import_blocks: %d places ok, %d too small, %d open' % (ok, len(bad), len(open_)))
    r = 1 if bad else 0
    if '--selftest' in sys.argv:
        rel = 'src/x64/clean/own/generated_scene/xmixedbf3a80r_01.cpp'
        t = open(os.path.join(R, rel), encoding='utf-8').read(); planted = re.sub(r'u8 rest\[56\]; \} string2_', 'u8 rest[40]; } string2_', t)
        pbad, _, _ = scan({rel: planted})
        caught = planted != t and any('xmixedbf3a80r_01.cpp' in b and 'GetFileAttributesExA' in b for b in pbad)
        print('row_import_blocks plant (BF3A80 rest[40]):', 'CAUGHT' if caught else 'MISSED'); r = r or (0 if caught else 1)
    print('row_import_blocks:', 'FAIL' if r else 'ok'); return r

if __name__ == '__main__': sys.exit(main())
